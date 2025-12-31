#include"Collision/HitConfi/CollisionManager.h"
#include"Enemy.h"
#include"Map/Map.h"

Enemy::Enemy()
	: Actor(ActorTag::Enemy, true)  // Actor の Enemy タグで初期化
	, mTarget()
	, mRoute()
	, mStatus(EnemyStatus::stayHome)  // 初期ステータスは「自宅待機」
	, isTracking(false)
	, mScore(0)
	, mHomePosition{ 224.0f, -280.f }  // 自宅位置（リスポーン地点）
	, bIsStarted(false)
{
}

Enemy::~Enemy()
{
	; // 特に解放処理なし
}

void Enemy::Init()
{
	SetActive(true);  // 有効化

	// テクスチャ読み込みと初期設定
	mTexture.Load("Images/monster_atlas.png");
	mSprite.Init();
	mSprite.SetPriority(100);
	mSprite.SetTexture(mTexture);
	mSprite.SetSize(SPRITE_SIZE, SPRITE_SIZE);

	// エスケープアニメーション定義
	const SpriteCell escapeCells[] = {
		// テクスチャ座標とピボット位置
		{{0.0f,0.5f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.125f,0.5f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.0f,0.5f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
	};

	// タイムアップ時のエスケープアニメーション
	const SpriteCell escapeTimesUpCells[] = {
		{{0.0f,0.5f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.125f,0.5f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.25f,0.5f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.375f,0.5f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.0f,0.5f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
	};

	// アニメーション定数設定（フレーム数・再生時間）
#ifndef ANIM_KEYFRAME
#define ANIM_KEYFRAME 3
#endif
#ifndef ANIM_PLAYTIME
#define ANIM_PLAYTIME 30.f/60.f  // 2フレーム毎に切り替え
#endif

	// アニメーションの作成と登録
	Animation escapeAnim, escapeTimesUpAnim;
	CreateAnimationSpriteCell(escapeAnim, "Escape", ANIM_KEYFRAME, ANIM_PLAYTIME, true, escapeCells);
	CreateAnimationSpriteCell(escapeTimesUpAnim, "EscapeTimesUp", ANIM_KEYFRAME, ANIM_PLAYTIME, true, escapeTimesUpCells);

	mSprite.AddAnimation(escapeAnim);
	mSprite.AddAnimation(escapeTimesUpAnim);

	// スコア加算関数を取得
	srand((unsigned int)time(NULL));
	IGameManager* iGame = GameManager::GetInstance();
	AddScoreCallback = iGame->GetAddScoreFunc();
}


void Enemy::HitPlayer(int consecutive)
{
	if (mStatus != EnemyStatus::escape)
		return;  // エスケープ状態でない場合は無効

	AddScoreCallback(200 * consecutive);  // スコア加算
	mStatus = EnemyStatus::dead;  // 敵の状態を死亡に設定
}


void Enemy::MoveMent()
{
	if (mStatus == EnemyStatus::warp)
	{
		// ワープ中：ルート通過点に到達したら次のポイントへ
		if (mRoute.size() > 0 && mPosition == mRoute[0].pos)
		{
			mRoute.erase(mRoute.begin());
		}

		// 左にワープ
		if (mPrevDir.x < 0)
		{
			mPosition.x -= mMoveSpeed;
			if ((mPosition.x <= -8.f))
			{
				mPosition.x = (28.f * 16.f + 8.f);  // 右端にループ
				if (mRoute.size() > 0)mRoute.erase(mRoute.begin());
			}
		}
		// 右にワープ
		else if (mPrevDir.x > 0)
		{
			mPosition.x += mMoveSpeed;
			if (mPosition.x >= (28.f * 16.f + 8.f))
			{
				mPosition.x = -8.f;  // 左端にループ
				if (mRoute.size() > 0)mRoute.erase(mRoute.begin());
			}
		}

		// ワープゾーン脱出
		if (mPosition.x > 8.f && mPosition.x < 440.f)
		{
			mStatus = EnemyStatus::tracking;
			mMoveSpeed = NORMAL_SPEED;
		}

		EnemyAnimation(mPrevDir);  // アニメ更新
		mSprite.SetPosition(mPosition);
		mSprite.Update();
		mCollision.SetPosition(mPosition);
	}
	// 通常の移動処理
	else if (mRoute.size() >= 1)
	{
		// 移動ベクトルの計算
		Vector2f v = mRoute[0].pos - mPosition;

		if (v.GetLength() >= MOVE_SPEED) {
			// 斜め移動を防止し、中心点に矯正
			if (v.GetNormal().x != 0 && v.GetNormal().y != 0)
			{
				Vector2f corrPos = GameManager::GetInstance()->GetMap()->GetCenterOfCell(mPosition.x, mPosition.y);
				if (corrPos != mRoute[0].pos)
				{
					mRoute.insert(mRoute.begin(), corrPos);
				}
				v = mRoute[0].pos - mPosition;
			}
			mPosition += v.GetNormal() * MOVE_SPEED;

			// マップ端を超えた場合の折り返し処理
			if (mPosition.x < -(SPRITE_SIZE / 2.f))
			{
				mPosition.x = 28.f * MAPTILE_WIDTH + SPRITE_SIZE / 2.f;
			}
			else if (mPosition.x > 28.f * MAPTILE_WIDTH + SPRITE_SIZE / 2.f)
			{
				mPosition.x = -(SPRITE_SIZE / 2.f);
			}
		}
		else {
			// 到達したら座標補正し次のルートへ
			mPosition = GameManager::GetInstance()->GetMap()->GetCenterOfCell(mRoute[0].pos);
			if (!mRoute.empty())
				mRoute.erase(mRoute.begin());

			if (mRoute.size() == 0)
				SetRoute();  // 新ルート生成
		}

		// 向き更新
		if (v.GetNormal().x != 0 || v.GetNormal().y != 0)
			mPrevDir = v.GetNormal();

		EnemyAnimation(v);
		mSprite.SetPosition(mPosition);
		mSprite.Update();
		mCollision.SetPosition(mPosition);
	}
}


void Enemy::SetRoute()
{
	switch (mStatus)
	{
	case EnemyStatus::rest:
		RestSearch();
		break;
	case EnemyStatus::tracking:
		TrackingSearch();
		break;
	case EnemyStatus::stayHome:
		break;
	case EnemyStatus::dead:
		DeadSearch();
		break;
	case EnemyStatus::escape:
		EscapeSearch();
		break;
	}
}


void Enemy::RestSearch()
{
	Vector2f targetPos{};

	// ルートが空のときのみ再探索
	if (mRoute.size() == 0)
	{
		mRoute.clear();  // 念のためクリア（冗長だが保険的に）

		// ランダムに休憩ポイントを取得
		targetPos = mRestPosition[rand() % mRestPosition.size()];

		// 自分の現在位置からノードを生成
		Node myNode = { mPosition };

		// A* アルゴリズムを用いてルートを取得
		Astar::GetInstance()->GetRoute(myNode, mRoute, mPosition, targetPos, 0);
	}
}

void Enemy::DeadSearch()
{
	Vector2f targetPos{};
	mMoveSpeed = RETURN_SPEED;  // 死亡中の移動速度に設定

	// すでにあるルートのゴールが home でないなら再計算
	if (mRoute.size() != 0 && mRoute.back().pos != mHomePosition)
	{
		mRoute.clear();
	}

	if (mRoute.size() == 0)
	{
		mRoute.clear();  // 念のため再クリア
		targetPos = mHomePosition;

		Node myNode = { mPosition };

		Astar::GetInstance()->GetRoute(myNode, mRoute, mPosition, targetPos, 0);

		// 万が一ルートが生成されなかった場合、即復活扱い
		if (mRoute.size() == 0)
		{
			mStatus = EnemyStatus::rest;
			mMoveSpeed = NORMAL_SPEED;
		}
	}
}


void Enemy::EscapeSearch()
{
	IMap* iMap = GameManager::GetInstance()->GetMap();

	// 初回のみ逃走速度とルート設定
	if (mMoveSpeed != ESCAPE_SPEED)
	{
		mRoute.clear();
		// 現在位置のセル中心をスタート地点に設定
		mRoute.push_back(iMap->GetCenterOfCell(mPosition));

		Vector2f PrevPos = iMap->GetCenterOfCell(mPosition);
		Vector2f newPos = PrevPos + (-1 * mPrevDir) * 16.f;  // 逆方向へ

		// 壁またはワープポイントにぶつかるまで直進
		if (mPrevDir.GetLength() > 0)
		{
			while (!iMap->IsWall(newPos) && (!iMap->IsWarpPoint(newPos)))
			{
				PrevPos = newPos;
				newPos += (-1 * mPrevDir) * 16.f;
			}
		}

		// もし進んだ距離があるなら、そこをルートに追加
		if (PrevPos != iMap->GetCenterOfCell(mPosition))
		{
			mRoute.push_back(PrevPos);
		}
		mMoveSpeed = ESCAPE_SPEED;  // 逃走モードに切り替え
	}
	else
	{
		// 移動完了後、次の逃走方向をランダムに決定
		if (mRoute.size() == 0)
		{
			Vector2f PrevPos = iMap->GetCenterOfCell(mPosition);
			Vector2f newDir;
			int randNum = rand() % 2;

			// 現在の移動方向が縦なら、左右どちらかに逃げる
			if (mPrevDir.x == 0)
				newDir = (randNum == 1) ? Vector2f{ 1, 0 } : Vector2f{ -1, 0 };
			else  // 横なら上下どちらかに逃げる
				newDir = (randNum == 1) ? Vector2f{ 0, 1 } : Vector2f{ 0, -1 };

			Vector2f newPos = PrevPos + newDir * 16.f;

			// 最初の方向が壁なら逆方向に変更
			if (iMap->IsWall(newPos))
			{
				newDir *= -1;
				newPos = PrevPos + newDir * 16.f;
			}

			// 壁にぶつかるまで直進
			while (!iMap->IsWall(newPos))
			{
				PrevPos = newPos;
				newPos += newDir * 16.f;
			}

			mRoute.push_back(PrevPos);  // 逃走先をルートに追加
		}
	}
}


void Enemy::EnemyAnimation(Vector2f tPos)
{
	IGameManager* igame = GameManager::GetInstance();
	static string animName = "Right";       // 現在のアニメーション名
	static string compareName = "Right";    // 切り替え判定用

	mSprite.PauseAnimation(false);  // 停止しない限り毎フレーム動かす

	// 現在の再生アニメ名を取得
	if (mSprite.GetAnimationName()) {
		animName.assign(mSprite.GetAnimationName());
	}

	switch (mStatus)
	{
	case EnemyStatus::rest:
	case EnemyStatus::tracking:
		// 移動方向からアニメ名を決定
		if (tPos.y > 0)       compareName = "Up";
		else if (tPos.y < 0)  compareName = "Down";
		else if (tPos.x < 0)  compareName = "Left";
		else if (tPos.x > 0)  compareName = "Right";

		// アニメが違う場合だけ再生を切り替え
		if (animName != compareName)
			mSprite.PlayAnimation(compareName);
		break;

	case EnemyStatus::dead:
		// 死亡中はアニメーションを停止し、静止フレームを表示
		mSprite.StopAnimation();
		if (tPos.y > 0)
			mSprite.SetTexCoord(0.5f, 0.5f, 0.125f, 0.125f);
		else if (tPos.y < 0)
			mSprite.SetTexCoord(0.875f, 0.5f, 0.125f, 0.125f);
		else if (tPos.x < 0)
			mSprite.SetTexCoord(0.75f, 0.5f, 0.125f, 0.125f);
		else if (tPos.x > 0)
			mSprite.SetTexCoord(0.625f, 0.5f, 0.125f, 0.125f);

		mSprite.SetPivot(Pivot::Center);  // 中心を原点に
		break;

	case EnemyStatus::escape:
		// 時間切れかどうかでアニメ切り替え
		compareName = igame->IsHalfTime() ? "EscapeTimesUp" : "Escape";
		if (animName != compareName)
			mSprite.PlayAnimation(compareName);
		break;

	case EnemyStatus::stayHome:
		// 自宅待機中はアニメなし
		break;

	default:
		break;
	}
}