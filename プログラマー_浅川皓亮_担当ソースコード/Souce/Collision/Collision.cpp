#include"Collision/Collision.h"
#include <stdio.h>
Collision::Collision(const Vector2f& pos, bool setTrigger)
	:min(0.0f, 0.0f)
	, max(0.0f, 0.0f)
	, actorOldPos(0.0f, 0.0f)
	, isTrigger(setTrigger)
{
	//当たり判定のサイズ
	Vector2f m{ 16.f,16.f };
	//最小値(右下)の設定
	min = pos - m;
	//最大値(左上)の設定
	max = pos + m;
	//中心座標の設定
	actorOldPos = pos;
}

Collision::Collision(const Vector2f& pos, bool setTrigger, Vector2f size)
	:min(0.0f, 0.0f)
	, max(0.0f, 0.0f)
	, actorOldPos(0.0f, 0.0f)
	, isTrigger(setTrigger)
	, mCollisionSize(size)
{
	min = pos - mCollisionSize /2 ;
	max = pos + mCollisionSize /2 ;
	actorOldPos = pos;
}


void Collision::SetPosition(const Vector2f& actPos)
{
	//差を算出
	Vector2f posDiff = actPos - actorOldPos;
	min = min + posDiff;
	max = max + posDiff;
	//座標の更新
	actorOldPos = actPos;
}

void Collision::SetCollisionSize(Vector2f size)
{
	mCollisionSize = size / 2;
}

