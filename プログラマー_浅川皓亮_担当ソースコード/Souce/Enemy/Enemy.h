#pragma once
#include"GameObject/Act/Actor.h"
#include<vector>
#include"RouteSearch/AStar/AStarAlgorithm.h"
#include"Map/Map.h"

#define SPRITE_SIZE 32.0f
#define NORMAL_SPEED 2.f * 15.f / 16.f
#define FAST_SPEED 2.f
#define RETURN_SPEED 16.f
#define ESCAPE_SPEED NORMAL_SPEED * 10.f / 16.f

enum class EnemyStatus
{
	rest,
	tracking,
	dead,
	escape,
	stayHome,
	warp
};

class Enemy :public Actor
{

public:
	Enemy();
	virtual ~Enemy();
public:
	//初期化
	virtual void Init();
	//実行
	virtual void Update() = 0;
	//外部からの状態の設定
	void SetStatus(EnemyStatus _st) {
		mStatus = _st; 
		bIsStarted = true;
	}
	//状態の取得
	EnemyStatus GetStatus() const{ return mStatus; }
	//
	void SetMoveSpeed(float _sp) { mMoveSpeed = _sp; }
	//プレイヤーと当たった時の処理
	void HitPlayer(int consecutive);
	//
	bool IsStarted() const { return bIsStarted; }
protected:
	//移動
	void MoveMent();
	//ルート検索
	void SetRoute();


	//Rest時の探索
	void RestSearch();
	//Dead時の探索
	void DeadSearch();
	//Escape時の探索
	void EscapeSearch();
	//Tracking時の探索
	virtual void TrackingSearch(){}

private:
	void EnemyAnimation(Vector2f tPos);
protected:
	//追いかける対象
	IActor* mTarget;
	//対象の最後の座標
	Vector2f mTargetLastPos;
	//移動するルートを保存する vector
	std::vector<Node> mRoute;
	//敵の移動状態
	EnemyStatus mStatus;
	//休憩
	std::vector<Vector2f> mRestPosition;
	//自宅
	Vector2f mHomePosition;
private:
	std::function<void(int)> AddScoreCallback;
	//追跡可能か
	bool isTracking;
	//ヤラレタときのスコア
	int mScore;
	//
	Vector2f mPrevDir;
	//
	bool bIsStarted;

};