#pragma once
#include <vector>
#include"GameManager/GameManager.h"
class Actor;
class Collision;

class CollisionManager
{
public:
	CollisionManager();
	~CollisionManager();

public:
	void SetActor(Actor* actor);

	bool IsColliding(Collision lef, Collision rig);
	void ResetActor();

public:
	static CollisionManager* GetInstance();
	static void GenerateInstance();
	static void DestroyInstance();

private:
	std::vector<Actor*> actorlist;
	static CollisionManager* g_instance;
};