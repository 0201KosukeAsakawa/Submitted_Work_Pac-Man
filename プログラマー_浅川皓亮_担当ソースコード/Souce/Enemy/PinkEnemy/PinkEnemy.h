#pragma once
#include"Enemy/Enemy.h"

class PinkEnemy :public Enemy
{
public:
	PinkEnemy(IActor* player);
	~PinkEnemy();
public:
	void Init();
	void Update();

private:
	void TrackingSearch()override;
	
};