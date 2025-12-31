#pragma once
#include <Lib/Math/Vector.h>
#include<vector>
#include"Map/Map.h"

using namespace Lib::Math;

//マップ座標保存用構造体
struct MapCoord
{
	int y;
	int x;
};

class IGameManager;
class IMap;

class BFS
{
public:
	BFS();
	~BFS();

public:
	//ルートの検索
	bool RouteCheck(std::vector<Vector2f>& _routelist, Vector2f searcherPosition, Vector2f targetPosition);

public:
	//シングルトン用
	static BFS* GetInstance();
	static void GenerateInstance();
	static void DestroyInstance();

private:
	static BFS* g_instance;

private:
	//マップアクセス用
	IGameManager* iGame;
	IMap* imap;

	//前回のマップ座標保存用二次元配列
	MapCoord mPrevious[36][28];
};