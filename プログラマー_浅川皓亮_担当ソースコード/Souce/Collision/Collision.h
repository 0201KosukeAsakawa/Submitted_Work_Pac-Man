#pragma once
#include <Lib/Math/Vector.h>
using namespace Lib::Math;
class Collision
{
public:
	Collision(const Vector2f& pos, bool setTrigger);
	Collision(const Vector2f& pos, bool setTrigger, Vector2f size);
	~Collision() = default;

	//Colliderの移動
	void SetPosition(const Vector2f& actPos);
	//サイズの設定
	void SetCollisionSize(Vector2f size);
	//当たり判定を取るかを返す
	bool GetIsTrigger() { return isTrigger; }
	//最小値を返す
	const Vector2f GetMin() const { return min; }
	//最大値を返す
	const Vector2f GetMax() const { return max; }
private:
	//当たり判定を取るか
	bool isTrigger;
	//最大値
	Vector2f max;
	//最小値
	Vector2f min;
	//Colliderの座標
	Vector2f actorOldPos;
	//Colliderのサイズ
	Vector2f mCollisionSize;

};