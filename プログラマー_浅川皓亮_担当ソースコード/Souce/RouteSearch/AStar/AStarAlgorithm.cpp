#include"RouteSearch/AStar/AStarAlgorithm.h"
#include"GameObject/GameObject.h"
#include "AppDef.h"
#include"GameManager/GameManager.h"

Astar* Astar::g_instance = nullptr;


void Astar::GenerateInstance() {
	if (g_instance != nullptr) { return; }
	g_instance = new Astar();
}


void Astar::DestroyInstance() {
	APP_SAFE_DELETE(g_instance);
}

Astar* Astar::GetInstance() {
	return g_instance;
}

Astar::Astar()
	:mNodeList({})
{
	printf("AStarAlgorithm initialization completed\n");
}
Astar::~Astar()
{

}

bool Astar::GetRoute(Node currentNode, std::vector<Node>& routeList ,  Vector2f searcherPosition ,Vector2f targetPosition , int _startCost)
{
	IMap* imap = GameManager::GetInstance()->GetMap();

	//最初のみ
	if (mNodeList.size() == 0)
	{
		//コストの設定
		SetCost(&currentNode,searcherPosition, targetPosition, _startCost);
		//探索
		currentNode.isConfirmed = true;
		//配列に追加
		mNodeList.push_back(&currentNode);
		if (currentNode.diffGoal == 0)
		{
			//最短距離の設定
			SetRoute(currentNode, routeList);
			//検索に使用したvectorを解放
			mNodeList.clear();
			//再起を終了
			return true;
		}
	}

	//contが最小の構造体を取得
	Node* minNode = &currentNode;

	//チェックする座標の取得
	Vector2f nodePos = currentNode.pos;
	//検索：上
	Node up{ imap->GetCenterOfCell( Vector2f{nodePos.x , nodePos.y + MAPTILE_HEIGHT}) };
	bool isOneWay = false;
	//探索位置X
	int checkposX = imap->GetMapXCoordinates(up.pos.x);
	//探索位置Y
	int checkposY = imap->GetMapYCoordinates(up.pos.y);
	//一方通行ならアクセラレータ
	if (imap->GetMapData(checkposY, checkposX) == 38 || imap->GetMapData(checkposY, checkposX) == 45)
	{
		isOneWay = true;
	}
		

	//コストの設定
	if (!isOneWay && SetCost(&up, searcherPosition, targetPosition, _startCost))
	{
		//upに引数 currentNode の情報を設定
		up._node = minNode;
	}
	//検索：下
	Node down{ imap->GetCenterOfCell(Vector2f{nodePos.x , nodePos.y - MAPTILE_HEIGHT} )};
	//コストの設定
	if (SetCost(&down, searcherPosition, targetPosition, _startCost))
	{
		//downに引数 currentNode の情報を設定
		down._node = minNode;
	}
	//検索：右
	Node right{ imap->GetCenterOfCell(Vector2f{nodePos.x + MAPTILE_WIDTH , nodePos.y }) };
	if (imap->GetCenterOfCell(searcherPosition).x >= 440.f && imap->IsWarpPoint(searcherPosition))
	{
		right.pos = imap->GetWorldCoordinates(17, 0);
	}
	//コストの設定
	if (SetCost(&right, searcherPosition, targetPosition, _startCost))
	{
		//rightに引数 currentNode の情報を設定
		right._node = minNode;
	}
	//羂索：左
	Node left{ imap->GetCenterOfCell(Vector2f{nodePos.x - MAPTILE_WIDTH , nodePos.y }) };
	//コストの設定
	if (imap->GetCenterOfCell(searcherPosition).x <= 8.f && imap->IsWarpPoint(searcherPosition))
	{
		left.pos = imap->GetWorldCoordinates(17, 27);
	}
	if (SetCost(&left, searcherPosition, targetPosition, _startCost))
	{
		//leftに引数 currentNode の情報を設定
		left._node = minNode;
	}
	//全てノードが探索済み
	bool isConfirmedAll = true;
	//コストの最低値
	int min = INT32_MAX;

	//NodeListのサイズ分回す
	for (int idx = 0; idx < mNodeList.size(); ++idx)
	{
		//条件1 : コストが比べるコストより小さい
		//条件2 : そのノードがまだ探索されていない
		if (min >= mNodeList[idx]->cost && !mNodeList[idx]->isConfirmed)
		{
			//最小値の更新
			minNode = mNodeList[idx];
			min = minNode->cost;
		}
		//一つでも探索済みでなければOK
		if (!mNodeList[idx]->isConfirmed)
		{
			isConfirmedAll = false;
		}
	}

	//すべて探索済みなら終了
	if (isConfirmedAll)
	{
		//ゴールまでの最小値
		int goalMin = INT32_MAX;
		//サイズ分
		for (int idx = 0; idx < mNodeList.size(); ++idx)
		{
			//条件1 : ゴールとの距離が比べる距離より小さい
			if (goalMin >= mNodeList[idx]->diffGoal)
			{
				//最小値の更新
				minNode = mNodeList[idx];
				goalMin = minNode->diffGoal;
			}
		}
		//最短距離の設定
		SetRoute(*minNode, routeList);
		//検索に使用したvectorを解放
		mNodeList.clear();
		return false;
	}

	//ノードをチェック済みに設定
	minNode->isConfirmed = true;

	//ゴールとの座標の差が0なら目標地点に到達
	if (minNode->diffGoal == 0)
	{
		//最短距離の設定
		SetRoute(*minNode , routeList);
		//検索に使用したvectorを解放
		mNodeList.clear();
		//再起を終了
		return true;
	}
	//まだPlayerに到達していないなら再起
	return GetRoute(*minNode , routeList , searcherPosition, targetPosition, ++_startCost);
}

bool Astar::SetCost(Node* currentNode, Vector2f searcherPosition, Vector2f targetPosition, int _startCost)
{
	IMap* imap = GameManager::GetInstance()->GetMap();

	//Xの番地を保存
	int tileX = (int)(currentNode->pos.x / MAPTILE_WIDTH);
	//Y番地を保存する変数
	int tileY = (int)(abs(currentNode->pos.y / MAPTILE_HEIGHT));

	if (tileX <= 0)
	{
		currentNode->pos.x = imap->GetWorldCoordinates(18, imap->Getwidth() - 1).x;
		for (int i = 0; i < mNodeList.size(); ++i)
		{
			//既にその座標が探索済みならtrueに変化
			if (mNodeList[i]->pos == currentNode->pos)
			{
				return false;
			}
		}
	}

	else if (tileX > imap->Getwidth())
	{
		currentNode->pos.x = imap->GetWorldCoordinates(18, 0).x;
		for (int i = 0; i < mNodeList.size(); ++i)
		{
			//既にその座標が探索済みならtrueに変化
			if (mNodeList[i]->pos == currentNode->pos)
			{
				return false;
			}
		}
	}

	//画面外なら終了
	if (tileY >= imap->Getheigth())
	{
		return false;
	}

	//探索先が壁なら終了
	if (imap->IsWall(currentNode->pos))
	{
		return false;
	}

	//スタートからどれだけ進んだか
	currentNode->diffStart = _startCost;

	int targetX = (int)(targetPosition.x / MAPTILE_WIDTH);
	int nodeX = (int)(currentNode->pos.x / MAPTILE_WIDTH);
	int targetY = (int)(targetPosition.y / MAPTILE_HEIGHT);
	int nodeY = (int)(currentNode->pos.y / MAPTILE_HEIGHT);

	//ここからゴールまでどれだけ進むか
	currentNode->diffGoal = { abs(targetX - nodeX) + abs(targetY - nodeY) };
	
	//合計の移動コストを計算
	currentNode->cost = currentNode->diffStart + currentNode->diffGoal;

	
	for (int i = 0; i < mNodeList.size(); ++i)
	{
		//既にその座標が探索済みならtrueに変化
		if (mNodeList[i]->pos == currentNode->pos)
		{
			return false;
		}
	}

	//未探索ならvectorに追加
	mNodeList.push_back(currentNode);
	return true;

}


void Astar::SetRoute(Node& currentNode , std::vector<Node>& route)
{
	//引数のcurrentNodeに次のノードが登録されているなら実行
	if (currentNode._node)
	{
		//ルートに設定
		route.push_back(currentNode);
		//次のノードを設定
		SetRoute(*currentNode._node , route);
	}
	else
	{
		//今回が末尾為終了
		//ルートをすべて逆順に変更
		std::reverse(route.begin(), route.end());
	}
}