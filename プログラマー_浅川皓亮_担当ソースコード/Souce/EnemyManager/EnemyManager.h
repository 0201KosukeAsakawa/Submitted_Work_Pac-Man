#pragma once
#include<vector>

class Enemy;
class IGameManager;
class IActor;

class EnemyManager
{
public:
	EnemyManager(IActor* player);
	~EnemyManager();

public:
	void Init();
	void Update();
	void Render();
	void Term();
	
	void Reset();
private:
	void ChangeEnemyStatus();
	void EnemySorties();
	void HitTarget();

private:
	Enemy* redEnemy;
	Enemy* blueEnemy;
	Enemy* pinkEnemy;
	Enemy* yellowEnemy;
	IActor* target;

	std::vector<Enemy*>mEnemyList;
	IGameManager* iGame;

	bool bIsinitialized;
	int mConsecutiveHits;
};