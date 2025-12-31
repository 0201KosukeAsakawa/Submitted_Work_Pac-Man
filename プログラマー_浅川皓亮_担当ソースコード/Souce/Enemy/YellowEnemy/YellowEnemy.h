#pragma once
#include"Enemy/Enemy.h"

class YellowEnemy : public Enemy
{
public:
	YellowEnemy(IActor* player);
	~YellowEnemy();
public:
	void Init();
	void Update();
private:
	void TrackingSearch()override;
private:
	std::vector<Vector2f>mRandamPosition;
};