#include"RouteSearch/BFS/BFS.h"
#include"GameObject/GameObject.h"
#include "AppDef.h"
#include"GameManager/GameManager.h"
#include <deque>

BFS* BFS::g_instance = nullptr;

//シングルトン用
void BFS::GenerateInstance() {
	if (g_instance != nullptr) { return; }
	g_instance = new BFS();
}

void BFS::DestroyInstance() {
	APP_SAFE_DELETE(g_instance);
}

BFS* BFS::GetInstance() {
	return g_instance;
}

//コンストラクタ＆デストラクタ
BFS::BFS()
{
	printf("BFSAlgorithm initialization completed\n");
	iGame = GameManager::GetInstance();
	imap = iGame->GetMap();
}
BFS::~BFS()
{

}

//ルート検索用BFSアルゴリズム
//引数１：Enemy自身の経路座標リスト（Vector2f型）
//引数２：Enemy自身の座標
//引数３：目標地点の座標
bool BFS::RouteCheck(std::vector<Vector2f>& _routelist, Vector2f searcherPosition, Vector2f targetPosition)
{
	//座標をマスの中心点に補正
	searcherPosition = GameManager::GetInstance()->GetMap()->GetCenterOfCell(searcherPosition);
	targetPosition = GameManager::GetInstance()->GetMap()->GetCenterOfCell(targetPosition);
	
	//開始地点と目標地点の情報を作成
	MapCoord startCoord = { imap->GetMapYCoordinates(searcherPosition.y) ,imap->GetMapXCoordinates(searcherPosition.x) };
	MapCoord endCoord = { imap->GetMapYCoordinates(targetPosition.y) ,imap->GetMapXCoordinates(targetPosition.x) };
	
	//検索待機列を作成
	std::deque<MapCoord> searchQueue;

	//開始位置の座標を列の前に置く
	searchQueue.push_back(startCoord);

	//前回の座標配列を初期化
	for (int i = 0; i < 36; i++)
	{
		for (int j = 0; j < 28; j++)
		{
			mPrevious[i][j] = { -1,-1 };
		}
	}

	//開始位置の前回座標を自分自身にする
	mPrevious[startCoord.y][startCoord.x] = startCoord;

	//今通行可能のルートの数
	int routeCnt = 1;

	//上下左右補正用
	MapCoord checkNextCoord[4] = { {-1,0},{0,1},{1,0},{0,-1} };

	//検索待機列の一番前が目標地点になるまで繰り返す
	while (searchQueue.front().y != endCoord.y || searchQueue.front().x != endCoord.x)
	{
		//検索開始

		//検索元を待機列の一番前の座標に設定
		MapCoord CurrentCoord = searchQueue.front();
		searchQueue.pop_front();	//待機列から除外
		
		//4方向検索
		for (int i = 0; i < 4; i++)
		{
			//方向設定
			MapCoord NextCoord = {
				CurrentCoord.y + checkNextCoord[i].y,
				CurrentCoord.x + checkNextCoord[i].x
			};

			//画面外に行ったらスキップ
			if (NextCoord.y < 0 || NextCoord.y > 35 || NextCoord.x < 0 || NextCoord.x > 27) continue;
			//壁だったら、あるいは検索済の場合もスキップ
			if ((imap->GetMapData(NextCoord.y, NextCoord.x) < 35) || (mPrevious[NextCoord.y][NextCoord.x].y != -1)) continue;

			//経路数+１
			routeCnt++;

			//検索場所が通行可能な場合
			//その地点を待機列の最後尾に入れる
			searchQueue.push_back(NextCoord);
			
			//検索地点の経路を今の地点にする
			mPrevious[NextCoord.y][NextCoord.x] = CurrentCoord;
		}
		//経路数-1
		routeCnt--;
		
		//もし到達できなかったらfalse返す
		if (routeCnt <= 0) return false;
	}

	//ルート作成

	//最初に目標地点をルートリストに入れる
	_routelist.insert(_routelist.begin(), targetPosition);

	//開始地点の一歩前まで
	while (
		mPrevious[imap->GetMapYCoordinates(_routelist.front().y)]
		[imap->GetMapXCoordinates(_routelist.front().x)].y != startCoord.y
		||
		mPrevious[imap->GetMapYCoordinates(_routelist.front().y)]
		[imap->GetMapXCoordinates(_routelist.front().x)].x != startCoord.x
		)
	{
		//今のマスの一歩前のマスを座標転換
		Vector2f prevPos{
			imap->GetWorldCoordinates(
				mPrevious[imap->GetMapYCoordinates(_routelist.front().y)][imap->GetMapXCoordinates(_routelist.front().x)].y
				,mPrevious[imap->GetMapYCoordinates(_routelist.front().y)][imap->GetMapXCoordinates(_routelist.front().x)].x
			)
		};

		//その座標をルートリストに入れる
		_routelist.insert(_routelist.begin(), prevPos);
	}
	return true;
}