#include"Enemy/RedEnemy/RedEnemy.h"
#include"Enemy/BlueEnemy/BlueEnemy.h"
#include"Enemy/PinkEnemy/PinkEnemy.h"
#include"Enemy/YellowEnemy/YellowEnemy.h"
#include"Enemy/TEST/TESTENEMY.h"
#include"EnemyManager/EnemyManager.h"
#include"GameManager/GameManager.h"
#include"Interface/IGameManager.h"
#include"Interface/IActor.h"
#include"Collision/HitConfi/CollisionManager.h"

// EnemyManager クラスのコンストラクタ
// プレイヤーを引数として受け取り、各敵キャラクターを初期化します。
EnemyManager::EnemyManager(IActor* player)
    : redEnemy(new RedEnemy(player))             // 赤の敵を初期化
    , blueEnemy(new BlueEnemy(player, redEnemy)) // 青の敵を初期化（赤の敵も参照）
    , pinkEnemy(new PinkEnemy(player))           // 桃の敵を初期化
    , yellowEnemy(new YellowEnemy(player))       // 黄の敵を初期化
    , target(player)                             // プレイヤーをターゲットとして設定
    , iGame()                                    // GameManager のインスタンスを初期化
    , bIsinitialized(false)                      // 初期化フラグ
    , mConsecutiveHits(1)                        // 連続ヒット回数
{
    printf("EnemyManager initialization completed\n");
}

// EnemyManager のデストラクタ
// 動的に確保したメモリを解放します。
EnemyManager::~EnemyManager()
{
    // メモリの解放は Reset() または Term() で行うべき
}

// 初期化処理
void EnemyManager::Init()
{
    iGame = GameManager::GetInstance();  // GameManager のインスタンスを取得
    // 敵キャラクターをリストにまとめる
    mEnemyList.push_back(redEnemy);
    mEnemyList.push_back(pinkEnemy);
    mEnemyList.push_back(blueEnemy);
    mEnemyList.push_back(yellowEnemy);

    // 各敵キャラクターの初期化
    for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
    {
        mEnemyList[idx]->Init();
    }

    bIsinitialized = true;  // 初期化フラグを true に設定
}

// 更新処理
void EnemyManager::Update()
{
    ChangeEnemyStatus();  // 敵キャラクターの状態を変更
    HitTarget();          // プレイヤーとの衝突判定
    // 各敵キャラクターの更新
    for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
    {
        mEnemyList[idx]->Update();
    }
}

// 描画処理
void EnemyManager::Render()
{
    if (bIsinitialized)
    {
        // 敵キャラクターを画面に描画
        for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
        {
            mEnemyList[idx]->Render();
        }
    }
}

// 終了処理
void EnemyManager::Term()
{
    // 各敵キャラクターの終了処理
    for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
    {
        mEnemyList[idx]->Term();
    }
}

// リセット処理
void EnemyManager::Reset()
{
    if (bIsinitialized)
    {
        Term();  // 終了処理

        // 敵キャラクターのメモリ解放
        for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
        {
            if (mEnemyList[idx]) delete mEnemyList[idx];
        }

        // リストを空にする
        while ((int)mEnemyList.size() > 0)
        {
            mEnemyList.erase(mEnemyList.begin());
        }

        // 敵キャラクターを再初期化
        redEnemy = new RedEnemy(target);
        blueEnemy = new BlueEnemy(target, redEnemy);
        pinkEnemy = new PinkEnemy(target);
        yellowEnemy = new YellowEnemy(target);

        bIsinitialized = false;  // 初期化フラグを false に設定
    }
}

// 敵キャラクターの状態を変更する処理
void EnemyManager::ChangeEnemyStatus()
{
    bool IsRest = false;  // 敵が休憩中かどうかのフラグ

    // エサの数に応じて敵キャラクターを排出
    EnemySorties();

    // プレイヤーがパワータイム中かどうか
    if (iGame->IsPowerTime())
    {
        // 初回の逃走を処理（パワータイムの開始時に敵を逃がす）
        if (iGame->IsFirstEscape())
        {
            return;  // すでに逃げた場合は何もしない
        }

        // 自宅待機、死亡、逃避中には敵を逃がさない
        for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
        {
            if ((mEnemyList[idx]->GetStatus() != EnemyStatus::stayHome) &&
                (mEnemyList[idx]->GetStatus() != EnemyStatus::dead) &&
                (mEnemyList[idx]->GetStatus() != EnemyStatus::escape))
            {
                mEnemyList[idx]->SetStatus(EnemyStatus::escape);  // 逃げる状態にする
            }
        }
        iGame->SetFirstEscape(true);  // 初回逃走フラグを設定
        return;
    }
    else
    {
        iGame->SetFirstEscape(false);  // パワータイム後に初回逃走フラグをリセット
        mConsecutiveHits = 1;  // 連続ヒット数をリセット
    }

    // 時間経過に応じて敵の休憩または攻撃を切り替え
    if (iGame->GetTime() <= 54.f)
    {
        float timer = iGame->GetTime();
        do
        {
            IsRest = !IsRest;
            if (IsRest)
            {
                timer -= 7.f;  // 休憩時間
            }
            else
            {
                timer -= 20.f;  // 攻撃時間
            }
        } while (timer > 0);
    }
    else
    {
        float timer = iGame->GetTime() - 54.f;
        do
        {
            IsRest = !IsRest;
            if (IsRest)
            {
                timer -= 5.f;  // 休憩時間
            }
            else
            {
                timer -= 20.f;  // 攻撃時間
            }
        } while (timer >= 0);
    }

    // 休憩状態か攻撃状態かを設定
    if (IsRest)
    {
        // 休憩状態にする
        for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
        {
            if ((mEnemyList[idx]->GetStatus() != EnemyStatus::stayHome) &&
                (mEnemyList[idx]->GetStatus() != EnemyStatus::dead))
            {
                mEnemyList[idx]->SetStatus(EnemyStatus::rest);
                mEnemyList[idx]->SetMoveSpeed(NORMAL_SPEED);  // 移動速度を設定
            }
        }
    }
    else
    {
        // 攻撃状態にする
        for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
        {
            if (mEnemyList[idx]->GetStatus() != EnemyStatus::stayHome &&
                mEnemyList[idx]->GetStatus() != EnemyStatus::dead)
            {
                mEnemyList[idx]->SetStatus(EnemyStatus::tracking);
                mEnemyList[idx]->SetMoveSpeed(NORMAL_SPEED);  // 移動速度を設定
            }
        }
    }
}

// 敵キャラクターの排出処理
void EnemyManager::EnemySorties()
{
    // 赤・桃の敵を排出
    if (!redEnemy->IsStarted())
        redEnemy->SetStatus(EnemyStatus::rest);
    if (!pinkEnemy->IsStarted())
        pinkEnemy->SetStatus(EnemyStatus::rest);

    // 青の敵
    if (30 <= iGame->GetfoodManager()->GetDots())
    {
        if (!blueEnemy->IsStarted())
            blueEnemy->SetStatus(EnemyStatus::rest);
    }

    // 黄の敵
    if (90 <= iGame->GetfoodManager()->GetDots())
    {
        if (!yellowEnemy->IsStarted())
            yellowEnemy->SetStatus(EnemyStatus::rest);
    }
}

// プレイヤーとの衝突判定
void EnemyManager::HitTarget()
{
    // ゲームが終了している場合は何もしない
    if (iGame->GetGameStatus() == gameOver) return;

    // 敵キャラクターとプレイヤーの衝突判定
    for (int idx = 0; idx < (int)mEnemyList.size(); ++idx)
    {
        if (CollisionManager::GetInstance()->IsColliding(mEnemyList[idx]->GetCollision(), target->GetCollision()))
        {
            // 逃げている敵に衝突した場合はダメージを与える
            if (mEnemyList[idx]->GetStatus() == EnemyStatus::escape)
            {
                iGame->HitStop();  // 時間停止
                mEnemyList[idx]->HitPlayer(mConsecutiveHits);  // プレイヤーにダメージ
                ++mConsecutiveHits;  // 連続ヒット数を増加
            }
            else if (mEnemyList[idx]->GetStatus() != EnemyStatus::dead)
            {
                // 逃げていない敵に衝突した場合はゲームオーバー
                iGame->SetGameStatus(miss);
            }
        }
    }
}