#pragma once
#include"Enemy/Enemy.h"

class RedEnemy;

class BlueEnemy :public Enemy
{
public:
	BlueEnemy(IActor* player, Enemy* red);
	~BlueEnemy();
public:
	void Init();
	void Update();

private:
	void TrackingSearch()override;
private:
	//追跡が可能か
	bool isTracking;
	//対象の座標
	Vector2f mRedLastPos;
	//対象になる赤敵
	Enemy* mRed;
};