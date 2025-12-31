#include"GameManager/GameManager.h"
#include"EnemyManager/EnemyManager.h"
#include"ScoreManager/ScoreManager.h"
#include"UIManager/UIManager.h"
#include"Interface/IMap.h"
#include "Interface/IFoodManager.h"

#include"Map/Map.h"
#include"AppDef.h"

// シングルトンインスタンスの初期化
GameManager* GameManager::g_instance = nullptr;

// コンストラクタ
GameManager::GameManager()
	:_map()  // マップの初期化
	, mStatus(idle)  // 初期状態はidle
	, player(new Player)  // プレイヤーオブジェクトの初期化
	, imap()  // IMapインターフェースの初期化
	, time(0.f)  // ゲーム時間の初期化
	, mReadyTimer(0)  // 準備タイマーの初期化
	, mClearTimer(0)  // クリアタイマーの初期化
	, mDeadTimer(0)  // 死亡タイマーの初期化
	, mClearMonoColorCounter(0)  // モノクロカウンターの初期化
	, mMonoColorCountFlag(false)  // モノクロカウントフラグの初期化
	, mPlayerLifes(1)  // 残機の初期値は1
	, _enemyManager(new EnemyManager(player))  // 敵マネージャの初期化
	, _foodManager(new DotMng(player))  // 食べ物マネージャの初期化
	, _scoreManager(new ScoreManager)  // スコアマネージャの初期化
	, _UIManager(new UIManager)  // UIマネージャの初期化
	, AddScoreFunc()  // スコア追加用の関数の初期化
	, bIsPowerTime(false)  // パワータイムフラグの初期化
{
	// スコア追加用の関数を設定
	AddScoreFunc = [this](int _score) { GameManager::AddScore(_score); };
}

// デストラクタ
GameManager::~GameManager()
{
	// 解放処理があればここで行う
}

void GameManager::GenerateInstance() {
	// シングルトンインスタンスが存在しない場合のみ生成
	if (g_instance != nullptr) { return; }
	g_instance = new GameManager();
}

void GameManager::DestroyInstance() {
	// シングルトンインスタンスを削除
	APP_SAFE_DELETE(g_instance);
}

// シングルトンインスタンスを取得
GameManager* GameManager::GetInstance() {
	return g_instance;
}

// ゲームの初期化処理
void GameManager::Init()
{
	_map.Init(player);  // マップ初期化
	_foodManager->Init();  // 食べ物管理の初期化
	_scoreManager->Init();  // スコア管理の初期化
	_UIManager->Init();  // UI管理の初期化
}

// ゲームの更新処理
void GameManager::Update()
{
	// ゲーム開始前の入力待ち
	if (mStatus == idle)
	{
		_UIManager->Update();  // UIの更新
		for (int i = 0; i < 256; i++)
		{
			// キー入力があればゲーム開始
			if (Input_I->IsKeyDown(i))
			{
				mStatus = ready;
				break;
			}
		}
	}

	// ゲーム準備状態
	if (mStatus == ready)
	{
		_map.SetMapColorMonotone(false);  // モノクロではなくする
		_UIManager->Update();  // UIの更新
		// 一定数の「準備完了」カウントを超えたら次の状態に
		if (_UIManager->Get1ReadyCount() >= 3)
		{
			mStatus = ready2;
		}
	}

	// ゲーム準備状態2
	if (mStatus == ready2)
	{
		mReadyTimer += Time_I->GetDeltaTime();  // タイマー更新
		_UIManager->Update();  // UIの更新
		_scoreManager->Update();  // スコアの更新

		// タイマーが一定時間経過したら次の状態へ
		if (mReadyTimer >= 1)
		{
			mStatus = ready3;
			mReadyTimer = 0;
			_enemyManager->Init();  // 敵の初期化
			player->Init();  // プレイヤーの初期化
			mPlayerLifes--;  // 残機を1減らす
		}
	}

	// ゲーム準備状態3
	if (mStatus == ready3)
	{
		mReadyTimer += Time_I->GetDeltaTime();  // タイマー更新
		_UIManager->Update();  // UIの更新
		_scoreManager->Update();  // スコアの更新

		// タイマーが一定時間経過したらゲーム開始
		if (mReadyTimer >= 1)
		{
			mStatus = play;
			mReadyTimer = 0;
		}
	}

	// ゲーム進行中
	if (mStatus == play)
	{
		if (hitStopTimer <= 0.f)  // ヒットストップが終了した場合
		{
			// 食べ物が全て消化されたらクリア状態に
			if (_foodManager->GetDotLeft() <= 0)
			{
				mStatus = clear;
			}

			_map.Update();  // マップの更新
			_foodManager->Update();  // 食べ物管理の更新
			player->Update();  // プレイヤーの更新

			// パワータイム中かどうかを確認
			(player->GetPlayerStatus() == PlayerStatus::PowerTime) ?
				bIsPowerTime = true : bIsPowerTime = false;

			// パワータイムでない場合は時間を進める
			if (!bIsPowerTime) {
				AddTime();
			}

			_scoreManager->Update();  // スコアの更新
			_enemyManager->Update();  // 敵の更新
			_UIManager->Update();  // UIの更新
		}
		else
		{
			// ヒットストップタイマーを減らす
			hitStopTimer -= Time_I->GetDeltaTime();
		}
	}

	// プレイヤーが死亡した場合
	if (mStatus == miss)
	{
		mDeadTimer += Time_I->GetDeltaTime();  // 死亡タイマー更新
		// 一定時間経過したらリセット処理
		if (mDeadTimer >= 1.f)
		{
			_enemyManager->Reset();  // 敵のリセット
			player->SetStatus(PlayerStatus::Dead);  // プレイヤーの状態を死亡に
			player->Update();  // プレイヤーの更新
		}

		// 死亡後、リトライ処理
		if (mDeadTimer >= 2.5f)
		{
			time = 0;
			mReadyTimer = 0;
			_foodManager->ResetCount();  // 食べ物のカウントリセット
			if (mPlayerLifes > 0)
			{
				mStatus = ready2;  // 次の準備状態に
			}
			else if (mPlayerLifes <= 0)
			{
				mStatus == gameOver;  // ゲームオーバー
			}
			mDeadTimer = 0;
		}
	}

	// ゲームオーバー状態
	if (mStatus == gameOver)
	{
		_scoreManager->Update();  // スコア更新
		_UIManager->Update();  // UI更新
		mDeadTimer += Time_I->GetDeltaTime();  // 死亡タイマー更新
		// 一定時間経過後にキー入力でリセット
		if (mDeadTimer >= 2.f)
		{
			for (int i = 0; i < 256; i++)
			{
				if (Input_I->IsKeyDown(i))
				{
					mStatus = idle;  // ゲーム開始前の状態に戻す
					break;
				}
			}
		}
	}

	// クリア状態
	if (mStatus == clear)
	{
		mClearTimer += Time_I->GetDeltaTime();  // クリアタイマー更新
		// タイマーが一定時間経過したらキー入力で次の状態に
		if (mClearTimer > 2.5f)
		{
			if (mClearTimer - 3.f > 0.5f)
			{
				if (mClearMonoColorCounter >= 4)
				{
					for (int i = 0; i < 256; i++)
					{
						if (Input_I->IsKeyDown(i))
						{
							// クリア後のリセット処理
							mStatus = idle;
							mClearTimer = 0;
							time = 0;
							mClearMonoColorCounter = 0;
							_map.SetMapColorMonotone(false);
							_foodManager->Reset();
							_scoreManager->Reset();
							_UIManager->Reset();
							mPlayerLifes = 3;
							return;
						}
					}

				}
				else if (!mMonoColorCountFlag)
				{
					_enemyManager->Reset();  // 敵のリセット
					_map.SetMapColorMonotone(true);  // モノクロに設定
					++mClearMonoColorCounter;  // モノクロカウント増加
					mMonoColorCountFlag = true;
					mClearTimer = 3.f;
				}
				else if (mMonoColorCountFlag)
				{
					_map.SetMapColorMonotone(false);  // モノクロ解除
					mMonoColorCountFlag = false;
					mClearTimer = 3.f;
				}

			}
		}
	}
}

// 描画処理
void GameManager::Render()
{
	_map.Render();  // マップの描画
	_scoreManager->Render();  // スコアの描画
	_UIManager->Render();  // UIの描画

	// ゲームオーバー時は食べ物やプレイヤーの描画を行わない
	if (mStatus == gameOver) return;

	_foodManager->Render();  // 食べ物の描画
	player->Render();  // プレイヤーの描画
	_enemyManager->Render();  // 敵の描画
}

// 終了処理
void GameManager::Term()
{
	_map.Term();  // マップの終了処理
	player->Term();  // プレイヤーの終了処理
	_foodManager->Term();  // 食べ物管理の終了処理
	_scoreManager->Term();  // スコア管理の終了処理
	_enemyManager->Term();  // 敵管理の終了処理

	// メモリ解放
	APP_SAFE_DELETE(_foodManager);
	APP_SAFE_DELETE(_scoreManager);
	APP_SAFE_DELETE(_UIManager);
	APP_SAFE_DELETE(_enemyManager);
}

// ゲームステータスを設定
void  GameManager::SetGameStatus(GameStatus _st)
{
	mStatus = _st;
}

// マップを取得
IMap* GameManager::GetMap()
{
	if (!imap)
	{
		imap = &_map;
	}

	return imap;
}

// 食べ物管理を取得
IFoodManager* GameManager::GetfoodManager()
{
	if (!ifoodManager)
	{
		ifoodManager = _foodManager;
	}

	return ifoodManager;
}

// スコアを追加
void GameManager::AddScore(int _score)
{
	_scoreManager->AddScore(_score);
}