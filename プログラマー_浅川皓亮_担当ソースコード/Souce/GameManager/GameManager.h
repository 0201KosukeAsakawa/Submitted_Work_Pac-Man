#pragma once
#include"Interface/IGameManager.h"
#include"Map/Map.h"
#include "Player/Player.h"
#include "Dot/DotMng.h"
#include <Fwk/Framework.h>

class IMap;
class EnemyManager;
class ScoreManager;
class IFoodManager;
class UIManager;

// ゲームの進行を管理するクラス
// ゲーム全体の状態を管理し、シングルトンパターンを使ってインスタンスを生成・破棄します。
class GameManager : public IGameManager
{
public:
    // コンストラクタ
    GameManager();

    // デストラクタ
    ~GameManager();

public:
    // シングルトンインスタンスの取得
    static GameManager* GetInstance();

    // シングルトンインスタンスの生成
    static void GenerateInstance();

    // シングルトンインスタンスの破棄
    static void DestroyInstance();

public:
    // ゲームの初期化処理
    void Init();

    // ゲームの更新処理
    void Update();

    // ゲームの描画処理
    void Render();

    // ゲーム終了時のリソース解放処理
    void Term();

    // ゲームステータスを設定
    void SetGameStatus(GameStatus) override;

    // ヒットストップタイマーを設定（衝突時の動作停止）
    void HitStop() { hitStopTimer = 0.5f; }

    // マップの取得
    IMap* GetMap() override;

    // 食べ物管理の取得
    IFoodManager* GetfoodManager() override;

    // ゲームの現在のステータスを取得
    GameStatus GetGameStatus() const { return mStatus; }

    // 半分の時間を設定（例えば、パワータイムなど）
    void SetHalfTime(bool b) override { bIsHalfTime = b; }

private:
    // ゲーム内の経過時間を更新
    void AddTime() { time += Time_I->GetDeltaTime(); }

    // プレイヤーのパワータイムを設定
    void SetPlayerPowerTime() {
        player->ResetTimer();
        player->SetPowerTime();
    }

    // スコアを加算
    void AddScore(int _score);

    // ゲームの経過時間を取得
    float GetTime() override { return time; }

    // スコアを加算するための関数を取得
    std::function<void(int)> GetAddScoreFunc() override { return AddScoreFunc; }

    // パワータイム中かどうかを確認
    bool IsPowerTime() const { return bIsPowerTime; }

    // 半分の時間かどうかを確認
    bool IsHalfTime() const { return bIsHalfTime; }

    // 最初の逃げの状態かどうかを確認
    bool IsFirstEscape() const { return isFirstEscape; }

    // 残機数を取得
    int GetPlayerLifes() const { return mPlayerLifes; }

    // 最初の逃げの状態を設定
    void SetFirstEscape(bool ret) { isFirstEscape = ret; }

private:
    // ゲーム内での経過時間
    float time;

    // ヒットストップタイマー（衝突後の動き停止時間）
    float hitStopTimer;

    // 準備状態のタイマー
    float mReadyTimer;

    // クリア状態のタイマー
    float mClearTimer;

    // 死亡時のタイマー
    float mDeadTimer;

    // クリア時のモノクロカウント
    int mClearMonoColorCounter;

    // モノクロ表示を切り替えるフラグ
    bool mMonoColorCountFlag;

    // 最初の逃げを確認するフラグ
    bool isFirstEscape;

    // マップオブジェクト
    Map _map;

    // マップインターフェース
    IMap* imap;

    // プレイヤーオブジェクト
    Player* player;

    // 残機数
    int mPlayerLifes;

    // 敵管理オブジェクト
    EnemyManager* _enemyManager;

    // 食べ物管理オブジェクト
    DotMng* _foodManager;

    // 食べ物管理インターフェース
    IFoodManager* ifoodManager;

    // スコア管理オブジェクト
    ScoreManager* _scoreManager;

    // UI管理オブジェクト
    UIManager* _UIManager;

    // ゲームの現在のステータス
    GameStatus mStatus;

    // シングルトンインスタンス
    static GameManager* g_instance;

    // パワータイムフラグ
    bool bIsPowerTime;

    // 半分時間フラグ
    bool bIsHalfTime;

    // スコア加算関数
    std::function<void(int)> AddScoreFunc;
};