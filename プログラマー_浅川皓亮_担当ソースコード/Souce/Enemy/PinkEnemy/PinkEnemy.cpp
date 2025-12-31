#include"Enemy/PinkEnemy/PinkEnemy.h"
#include"GameManager/GameManager.h"
#include"Player/Player.h"

PinkEnemy::PinkEnemy(IActor* player)
{
	mPosition = { 224.0f, -280.f };
	mTarget = player;
}

PinkEnemy::~PinkEnemy()
{

}

void PinkEnemy::Init()
{
	Enemy::Init();
	mSprite.SetPosition(mPosition);

	mSprite.SetTexCoord(
		0.25f,
		0.125f,
		SPRITE_SIZE / 256.f,
		SPRITE_SIZE / 256.f);

	//スプライトセル（セル1枚のTexCoordとPivot情報）
	//Pivotは{0.5,0.5}がセルの中心の扱いとなる
	//上に向かうアニメーションセル
	const SpriteCell upCells[] = {
		//TexCoord(左、上、幅、高さ） ,  Pivot(左下が{0.0,0.0f}、右上が{0.0,1.0f}、中央が{0.5f,0.5f}
		{{0.0f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.125f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.0f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
	};

	//上に向かうアニメーションセル
	const SpriteCell rightCells[] = {
		//TexCoord(左、上、幅、高さ） ,  Pivot(左下が{0.0,0.0f}、右上が{0.0,1.0f}、中央が{0.5f,0.5f}
		{{0.25f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.375f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.25f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
	};

	//上に向かうアニメーションセル
	const SpriteCell leftCells[] = {
		//TexCoord(左、上、幅、高さ） ,  Pivot(左下が{0.0,0.0f}、右上が{0.0,1.0f}、中央が{0.5f,0.5f}
		{{0.5f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.625f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.5f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
	};

	//上に向かうアニメーションセル
	const SpriteCell downCells[] = {
		//TexCoord(左、上、幅、高さ） ,  Pivot(左下が{0.0,0.0f}、右上が{0.0,1.0f}、中央が{0.5f,0.5f}
		{{0.75f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.875f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
		{{0.75f,0.125f,SPRITE_SIZE / 256.f,SPRITE_SIZE / 256.f},{0.5f,0.5f}},
	};

	//キーフレームアニメーション情報をまとめるクラス
	Animation upAnim;
	Animation rightAnim;
	Animation leftAnim;
	Animation downAnim;

	//スプライトセルの配列からキーフレームアニメーションデータを作る
	//第一引数：Animationクラスの変数
	//第二引数:アニメーションの名前
	//第三引数:キーフレームの数
	//第四引数:アニメーション【全体】の時間（この時間をキーフレーム数で等分してアニメが進行します）
	//第五引数:ループするか否か
	//第六引数:アニメするパラメータ情報の配列

	//キーフレームの数
#ifndef ANIM_KEYFRAME
#define ANIM_KEYFRAME 3
#endif // !ANIM_KEYFRAME

	//アニメーション【全体】の時間
#ifndef ANIM_PLAYTIME
#define ANIM_PLAYTIME 30.f/60.f		//2フレームに一回キーフレームを切り替え
#endif // !ANIM_KEYFRAME

	CreateAnimationSpriteCell(upAnim, "Up", ANIM_KEYFRAME, ANIM_PLAYTIME, true, upCells);
	CreateAnimationSpriteCell(rightAnim, "Right", ANIM_KEYFRAME, ANIM_PLAYTIME, true, rightCells);
	CreateAnimationSpriteCell(leftAnim, "Left", ANIM_KEYFRAME, ANIM_PLAYTIME, true, leftCells);
	CreateAnimationSpriteCell(downAnim, "Down", ANIM_KEYFRAME, ANIM_PLAYTIME, true, downCells);


	//作ったアニメ情報をスプライトに追加する
	mSprite.AddAnimation(upAnim);
	mSprite.AddAnimation(rightAnim);
	mSprite.AddAnimation(leftAnim);
	mSprite.AddAnimation(downAnim);

	mTargetLastPos = mTarget->GetPosition();
	Node myNode = { mPosition };

	IGameManager* iGame = GameManager::GetInstance();
	for (int y = 0; y < (iGame->GetMap()->Getheigth() / 2); ++y)
	{
		for (int x = 0; x < (iGame->GetMap()->Getwidth() / 2); ++x)
		{
			if (!iGame->GetMap()->IsWall(iGame->GetMap()->GetWorldCoordinates(y, x)) && iGame->GetMap()->GetMapData(y, x) != 60)
			{
					mRestPosition.push_back(iGame->GetMap()->GetWorldCoordinates(y, x));
			}
		}
	}
	printf("PINKEnemy initialization completed\n");
}



void PinkEnemy::Update()
{
	if (!IsActive())
		return;
	SetRoute();

	if (mPosition.y == -280.f &&
		(mPosition.x <= 88.f || mPosition.x >= 360.f))
	{
		mStatus = EnemyStatus::warp;
		DebugLog("warp");
		mMoveSpeed = WARP_SPEED;
	}

	MoveMent();

	//プレイヤー(目標座標)の再設定
	mTargetLastPos = GameManager::GetInstance()->GetMap()->GetCenterOfCell(mTarget->GetPosition());
}

void PinkEnemy::TrackingSearch()
{
	Vector2f targetPos{};
	//条件1 : プレイヤーが移動していること
//条件2 : X軸　Y軸がマスの真ん中に来ていること
	if (mTargetLastPos != GameManager::GetInstance()->GetMap()->GetCenterOfCell(mTarget->GetPosition()) || mRoute.size() == 0)
	{
		targetPos = mTargetLastPos;

		switch (mTarget->GetTransform().GetCurrentStats())
		{
		case MoveStats::up:
			targetPos = { targetPos.x , targetPos.y + (MAPTILE_HEIGHT * 3) };
			break;
		case MoveStats::down:
			targetPos = { targetPos.x , targetPos.y - (MAPTILE_HEIGHT * 3) };
			break;
		case MoveStats::left:
			targetPos = { targetPos.x - (MAPTILE_WIDTH * 3) , targetPos.y };
			break;
		case MoveStats::right:
			targetPos = { targetPos.x + (MAPTILE_WIDTH * 3) , targetPos.y };
			break;
		}

		//ルートをクリア
		mRoute.clear();
		//自身の座標を探索するノードを作成
		Node myNode = { GameManager::GetInstance()->GetMap()->GetCenterOfCell(mPosition) };
		//ルート探索
		Astar::GetInstance()->GetRoute(myNode, mRoute, mPosition, targetPos,0);
	}
}
