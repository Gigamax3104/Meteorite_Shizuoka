#pragma once
#include "../../Matsunaga/Vector/Vector.h"
#include "../../Matsunaga/Meteorite/Meteorite.h"

#include    "../Window.h"
#include "../Time/Time.h"

#include <vector>
#include    <memory>
#include <string>
#include <functional>

class Turret; // 前方宣言
class Meteorite;

struct MeteorSpawnInfo {
	double angleDeg = 0.0;
	double distance = 300.0;
	double speed = 55.0;
	int radius = 30;
};

struct TimedMeteorSpawnInfo {
	double spawnTimeSec = 0.0; // ステージ開始からの経過時間（秒）
	MeteorSpawnInfo meteor;
};

struct StageConfig {
	std::string bgFileName;
	double limitTime = 120.0;
	double maxLimitTime = 0.0;
	std::vector<MeteorSpawnInfo> meteors;
	std::vector<TimedMeteorSpawnInfo> timedMeteors;
};

class System {
private:
	std::vector<std::unique_ptr<Meteorite>> meteors;  // 隕石の保管
	std::vector<TimedMeteorSpawnInfo> pendingMeteorSpawns; // 時間経過待ちの隕石予約
	double stageElapsedTime = 0.0;   // 現ステージ開始からの経過時間（秒）
	Turret* turret = nullptr;        // 砲台のポインタ
	double limitTime = 60.0;         // 現在の残り制限時間
	double maxLimitTime = 60.0;      // 最大制限時間（上限）
	bool isTimeUp = false;           // タイムアップしたかどうかのフラグ
	bool hasInitialized = false;     // 初期化済みフラグ
	int bgHandle = -1;               // 現在の背景画像ハンドル
	std::string currentBgFileName;   // 現在読み込んでいる背景ファイル名
	static int currentStage;            // 現在のステージ番号
	bool prevKeyL = false;           // 前フレームのLキー押下状態
	bool pendingStage2 = false;      // フレーム末尾でステージ2へ切り替える予約
	std::function<void(size_t)> onStageChanged; // ステージ切替・隕石追加時に新しい隕石数を通知するコールバック

	bool stage1Cleared = false;      // ステージ1クリア済みフラグ
	bool stage2Cleared = false;      // ステージ2クリア済みフラグ
	std::string progressFilePath = "progress.txt"; // 進行状況セーブ用テキストファイル

	void CreateDefaultMeteors();     // デフォルト固定隕石生成
	void CreateMeteorsFromConfig(const StageConfig& config); // 読み込みデータから隕石生成
	void SpawnDueMeteors();          // 経過時間に応じた予約隕石の生成
	void LoadBackgroundFile(const std::string& fileName);  // 指定背景画像の読み込み
	void ReleaseBackground();        // 背景画像の解放
	bool LoadStageFromFile(const std::string& filePath, StageConfig& outConfig); // テキスト読込
	void ApplyStageConfig(
		int stageNumber,
		const std::string& filePath,
		const std::string& fallbackBg,
		double fallbackLimitTime,
		bool useDefaultMeteorsOnFallback); // ステージ設定の読込・適用共通処理
	void SwitchToStage2();           // 2ステージ目への切り替え（stage2.txt読込）
	void ApplyPendingStageTransition(); // 予約されたステージ切り替えを実行

public:
	System();                        // コンストラクタ
	~System();                       // デストラクタ

	void Init();                     // 初期化
	void Update();                   // アップデート
	void LoadStage();                // ステージ読み込み

	// 進行状況の読み込み・保存・更新・参照
	bool LoadProgress(const std::string& filePath = "progress.txt");
	bool SaveProgress(const std::string& filePath = "progress.txt") const;
	void MarkStageCleared(int stageNumber);
	void MarkCurrentStageCleared();
	bool IsStageCleared(int stageNumber) const;

	// ステージ切替時（隕石再生成時）の通知先を設定
	void SetOnStageChanged(std::function<void(size_t)> callback) { onStageChanged = std::move(callback); }

	// 隕石全体を取得するゲッター
	std::vector<std::unique_ptr<Meteorite>>& GetMeteorite() { return meteors; }

	// 砲台をセットするセッター
	void SetTurret(Turret* t) { turret = t; }

	// 制限時間が0になったかどうかを外に教えるゲッター
	bool IsTimeUp() const { return isTimeUp; }

	// 残り制限時間を取得するゲッター
	double GetLimitTime() const { return limitTime; }

	int GetBackGround() const { return bgHandle != -1 ? bgHandle : NULL; }

    void BackGround_Show() {
        if (bgHandle != -1) DrawExtendGraph(0, 0, Window::GetSize().x, Window::GetSize().y, bgHandle, FALSE);
    }
  
	// 最大制限時間を取得するゲッター
	double GetMaxLimitTime() const { return maxLimitTime; }

	// 現在のステージ番号を取得するゲッター
	static int GetCurrentStage(){ return currentStage; }

	static void SetCurrentStage(int stage) { currentStage = stage; }
};