#include"CollisionManager.h"
#include "AppDef.h"
#include "GameObject/Act/Actor.h"
#include"Collision/Collision.h"
#include"iostream"

CollisionManager::CollisionManager()
	:actorlist({}) {}

CollisionManager::~CollisionManager()
{

}

CollisionManager* CollisionManager::g_instance = nullptr;


void CollisionManager::GenerateInstance() {
	if (g_instance != nullptr) { return; }
	g_instance = new CollisionManager();
}


void CollisionManager::DestroyInstance() {
	APP_SAFE_DELETE(g_instance);
}

CollisionManager* CollisionManager::GetInstance() {
	return g_instance;
}

void CollisionManager::SetActor(Actor* actor)
{
	actorlist.push_back(actor);
}

void CollisionManager::ResetActor()
{
	actorlist.clear();
}


bool CollisionManager::IsColliding(Collision lef, Collision rig)
{
	if ((lef.GetMin().x > rig.GetMax().x))
	{
		return false;
	}

	if (lef.GetMax().x < rig.GetMin().x)
	{
		return false;
	}

	if (lef.GetMin().y > rig.GetMax().y)
	{
		return false;
	}

	if (lef.GetMax().y < rig.GetMin().y)
	{
		return false;
	}

	return true;
}
