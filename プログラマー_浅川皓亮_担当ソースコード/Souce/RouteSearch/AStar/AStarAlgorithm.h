#pragma once
#include <Lib/Math/Vector.h>
#include<vector>
#include"Map/Map.h"

using namespace Lib::Math;

//探索する際に出すノード
struct Node
{
	//探索する位置
	Vector2f pos;
	//スタートした位置から探索する位置までに移動する歩数
	int diffStart;
	//探索位置からゴールまでの移動する歩数
	int diffGoal;
	//各歩数の合計値
	int cost;
	//既に検索してあるか
	bool isConfirmed;
	//現在の位置を探索した探索元
	Node* _node;

	//コストは基準値として高く初期化すること
	Node(const Vector2f position)
		:pos(position)
		, diffStart(100)
		, diffGoal(100)
		, cost(100)
		, isConfirmed(false)
		, _node(nullptr)
	{

	}
};

class IGameManager;
class IMap;

class Astar
{
private:
	Astar();
	~Astar();

public:
	//ルートの検索
	bool GetRoute(Node _ch, std::vector<Node>& _routelist, Vector2f searcherPosition, Vector2f targetPosition,int _startCost);

public:
	static Astar* GetInstance();
	static void GenerateInstance();
	static void DestroyInstance();

private:
	//ノードのコストを設定
	bool SetCost(Node* _ch , Vector2f position, Vector2f targetPosition, int _startCost);
	//ルートの設定
	void SetRoute(Node& _ch, std::vector<Node>& _route);

private:
	//ノードの探索対象を保存する vector
	std::vector<Node*> mNodeList;
	static Astar* g_instance;
};