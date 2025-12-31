#pragma once
#include"Enemy/Enemy.h"

class RedEnemy : public Enemy
{
public:
	RedEnemy(IActor* player);
	~RedEnemy();
public:
	void Init();
	void Update();
private:
	void TrackingSearch()override;
};