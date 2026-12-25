#include "DxLib.h"
#include "System.h"

#include "../../Itou/ContentCreation2026_10_19/header/Ammo.h"
#include "../../Itou/ContentCreation2026_10_19/header/Turret.h"

#include <cmath>
#include <fstream>
#include <sstream>
#include<algorithm>

int System::currentStage;


namespace {
	// 画面の中心座標（砲台・中心位置）
	constexpr double CENTER_X = 512.0;
	constexpr double CENTER_Y = 360.0;
	constexpr double PI = 3.14159265358979323846;

	// 固定の隕石データ：{ 角度(度), 砲台(中心)からの距離 }
	constexpr double METEOR_SPAWN_TABLE[][2] = {
		{ 0.0, 300.0 },
		{ 45.0, 400.0 },
		{ 90.0, 500.0 },
		{ 135.0, 550.0 },
		{ 180.0, 600.0 },
		{ 225.0, 650.0 },
		{ 270.0, 700.0 },
		{ 315.0, 750.0 },
	};

	// デバッグ確認用：先頭隕石の生成時座標
	Vector2 debugInitPos0(0.0, 0.0);

	// 前後の空白や改行（\r）を取り除くヘルパー
	std::string Trim(const std::string& str) {
		const std::string whitespace = " \t\r\n";
		const size_t start = str.find_first_not_of(whitespace);
		if (start == std::string::npos) {
			return "";
		}
		const size_t end = str.find_last_not_of(whitespace);
		return str.substr(start, end - start + 1);
	}

	std::unique_ptr<Meteorite> MakeMeteoriteFromInfo(const MeteorSpawnInfo& info) {
		//const double radian = info.angleDeg * PI / 180.0;
		//Vector2 spawnPos;
		//spawnPos.x = CENTER_X + std::cos(radian) * info.distance;
		//spawnPos.y = CENTER_Y + std::sin(radian) * info.distance;
		//const Vector2 centerPos(CENTER_X, CENTER_Y);
		return std::make_unique<Meteorite>(info.angleDeg, info.radius, Meteorite::Type::Hard, Vector2(CENTER_X, CENTER_Y));
	}
}

// コンストラクタ
System::System() {
	turret = nullptr;
	stageElapsedTime = 0.0;
	limitTime = 60.0;
	maxLimitTime = 60.0;
	isTimeUp = false;
	hasInitialized = false;
	bgHandle = -1;
	currentBgFileName.clear();
	prevKeyL = false;
	pendingStage2 = false;
	onStageChanged = nullptr;
	stage1Cleared = false;
	stage2Cleared = false;
	progressFilePath = "progress.txt";
}

// デストラクタ
System::~System() {
	ReleaseBackground();
}

void System::LoadBackgroundFile(const std::string& fileName) {
	if (fileName.empty()) {
		return;
	}

	// 同じ背景画像なら再読み込みしない
	if (bgHandle != -1 && currentBgFileName == fileName) {
		return;
	}

	ReleaseBackground();
	bgHandle = LoadGraph(fileName.c_str());
	if (bgHandle != -1) {
		currentBgFileName = fileName;
	}
}

void System::ReleaseBackground() {
	if (bgHandle != -1) {
		DeleteGraph(bgHandle);
		bgHandle = -1;
	}
	currentBgFileName.clear();
}

bool System::LoadStageFromFile(const std::string& filePath, StageConfig& outConfig) {
	std::ifstream ifs(filePath);
	if (!ifs.is_open()) {
		return false;
	}

	StageConfig parsed;
	std::string line;

	while (std::getline(ifs, line)) {
		std::string trimmed = Trim(line);
		if (trimmed.empty() || trimmed[0] == '#') {
			continue;
		}

		// 行末の # 以降をコメントとして除外
		const size_t commentPos = trimmed.find('#');
		if (commentPos != std::string::npos) {
			trimmed = Trim(trimmed.substr(0, commentPos));
			if (trimmed.empty()) {
				continue;
			}
		}

		if (trimmed.rfind("bg=", 0) == 0) {
			parsed.bgFileName = Trim(trimmed.substr(3));
		}
		else if (trimmed.rfind("limit_time=", 0) == 0) {
			try {
				parsed.limitTime = std::stod(Trim(trimmed.substr(11)));
			}
			catch (...) {
			}
		}
		else if (trimmed.rfind("max_limit_time=", 0) == 0) {
			try {
				parsed.maxLimitTime = std::stod(Trim(trimmed.substr(15)));
			}
			catch (...) {
			}
		}
		else if (trimmed.rfind("spawn_at=", 0) == 0) {
			// 書式: spawn_at=経過時間(秒), 角度, 距離, 速度, 半径
			std::string body = trimmed.substr(9);
			std::replace(body.begin(), body.end(), ',', ' ');
			std::istringstream iss(body);

			TimedMeteorSpawnInfo timedInfo;
			if (iss >> timedInfo.spawnTimeSec >> timedInfo.meteor.angleDeg >> timedInfo.meteor.distance) {
				if (!(iss >> timedInfo.meteor.speed)) {
					timedInfo.meteor.speed = 55.0;
				}
				if (!(iss >> timedInfo.meteor.radius)) {
					timedInfo.meteor.radius = 30;
				}
				parsed.timedMeteors.push_back(timedInfo);
			}
		}
		else if (trimmed.rfind("meteor=", 0) == 0) {
			// 書式: meteor=角度, 距離, 速度, 半径
			std::string body = trimmed.substr(7);
			std::replace(body.begin(), body.end(), ',', ' ');
			std::istringstream iss(body);

			MeteorSpawnInfo info;
			if (iss >> info.angleDeg >> info.distance) {
				if (!(iss >> info.speed)) {
					info.speed = 55.0;
				}
				if (!(iss >> info.radius)) {
					info.radius = 30;
				}
				parsed.meteors.push_back(info);
			}
		}
	}

	const bool hasAnyData =
		!parsed.bgFileName.empty() ||
		!parsed.meteors.empty() ||
		!parsed.timedMeteors.empty();

	if (!hasAnyData) {
		return false;
	}

	outConfig = std::move(parsed);
	return true;
}

bool System::LoadProgress(const std::string& filePath) {
	stage1Cleared = false;
	stage2Cleared = false;

	std::ifstream ifs(filePath);
	if (!ifs.is_open()) {
		return false;
	}

	std::string line;
	while (std::getline(ifs, line)) {
		std::string trimmed = Trim(line);
		if (trimmed.empty() || trimmed[0] == '#') {
			continue;
		}

		// 行末の # 以降をコメントとして除外
		const size_t commentPos = trimmed.find('#');
		if (commentPos != std::string::npos) {
			trimmed = Trim(trimmed.substr(0, commentPos));
			if (trimmed.empty()) {
				continue;
			}
		}

		if (trimmed.rfind("stage1_cleared=", 0) == 0) {
			const std::string val = Trim(trimmed.substr(15));
			stage1Cleared = (val == "1" || val == "true" || val == "TRUE");
		}
		else if (trimmed.rfind("stage2_cleared=", 0) == 0) {
			const std::string val = Trim(trimmed.substr(15));
			stage2Cleared = (val == "1" || val == "true" || val == "TRUE");
		}
	}

	return true;
}

bool System::SaveProgress(const std::string& filePath) const {
	std::ofstream ofs(filePath, std::ios::out | std::ios::trunc);
	if (!ofs.is_open()) {
		return false;
	}

	ofs << "# ステージクリア進行状況 (0: 未クリア, 1: クリア済み)\n";
	ofs << "stage1_cleared=" << (stage1Cleared ? 1 : 0) << "\n";
	ofs << "stage2_cleared=" << (stage2Cleared ? 1 : 0) << "\n";
	return true;
}

void System::MarkStageCleared(int stageNumber) {
	if (stageNumber == 1) {
		stage1Cleared = true;
	}
	else if (stageNumber == 2) {
		stage2Cleared = true;
	}
	else {
		return;
	}

	SaveProgress(progressFilePath);
}

void System::MarkCurrentStageCleared() {
	MarkStageCleared(currentStage);
}

bool System::IsStageCleared(int stageNumber) const {
	if (stageNumber == 1) {
		return stage1Cleared;
	}
	if (stageNumber == 2) {
		return stage2Cleared;
	}
	return false;
}

void System::CreateDefaultMeteors() {
	meteors.clear();

	const int meteorCount = static_cast<int>(sizeof(METEOR_SPAWN_TABLE) / sizeof(METEOR_SPAWN_TABLE[0]));
	meteors.reserve(meteorCount);

	const double fixedSpeed = 55.0;
	const int meteorRadius = 30;
	const Vector2 centerPos(CENTER_X, CENTER_Y);

	for (int i = 0; i < meteorCount; ++i) {
		const double degree = METEOR_SPAWN_TABLE[i][0];
		const double distance = METEOR_SPAWN_TABLE[i][1];
		const double radian = degree * PI / 180.0;

		Vector2 spawnPos;
		spawnPos.x = CENTER_X + std::cos(radian) * distance;
		spawnPos.y = CENTER_Y + std::sin(radian) * distance;

		if (i == 0) {
			debugInitPos0 = spawnPos;
		}

		meteors.push_back(std::make_unique<Meteorite>(degree, meteorRadius, Meteorite::Type::Normal, centerPos));
	}
}

void System::CreateMeteorsFromConfig(const StageConfig& config) {
	meteors.clear();
	meteors.reserve(config.meteors.size());

	for (size_t i = 0; i < config.meteors.size(); ++i) {
		const auto& info = config.meteors[i];
		if (i == 0) {
			const double radian = info.angleDeg * PI / 180.0;
			debugInitPos0 = Vector2(
				CENTER_X + std::cos(radian) * info.distance,
				CENTER_Y + std::sin(radian) * info.distance
			);
		}
		meteors.push_back(MakeMeteoriteFromInfo(info));
	}
}

void System::SpawnDueMeteors() {
	if (pendingMeteorSpawns.empty()) {
		return;
	}

	bool spawnedAny = false;
	std::vector<TimedMeteorSpawnInfo> remaining;
	remaining.reserve(pendingMeteorSpawns.size());

	for (const auto& entry : pendingMeteorSpawns) {
		if (stageElapsedTime >= entry.spawnTimeSec) {
			if (meteors.empty()) {
				const double radian = entry.meteor.angleDeg * PI / 180.0;
				debugInitPos0 = Vector2(
					CENTER_X + std::cos(radian) * entry.meteor.distance,
					CENTER_Y + std::sin(radian) * entry.meteor.distance
				);
			}
			meteors.push_back(MakeMeteoriteFromInfo(entry.meteor));
			spawnedAny = true;
		}
		else {
			remaining.push_back(entry);
		}
	}

	pendingMeteorSpawns = std::move(remaining);

	if (spawnedAny && onStageChanged) {
		onStageChanged(meteors.size());
	}
}

void System::ApplyStageConfig(
	int stageNumber,
	const std::string& filePath,
	const std::string& fallbackBg,
	double fallbackLimitTime,
	bool useDefaultMeteorsOnFallback)
{
	currentStage = stageNumber;
	isTimeUp = false;
	stageElapsedTime = 0.0;
	pendingMeteorSpawns.clear();

	StageConfig config;
	const bool loaded = LoadStageFromFile(filePath, config);

	if (loaded) {
		if (!config.bgFileName.empty()) {
			LoadBackgroundFile(config.bgFileName);
		}
		else {
			LoadBackgroundFile(fallbackBg);
		}

		const double nextLimit = (config.limitTime > 0.0) ? config.limitTime : fallbackLimitTime;
		double nextMax = (config.maxLimitTime > 0.0) ? config.maxLimitTime : nextLimit;
		if (nextMax < nextLimit) {
			nextMax = nextLimit;
		}

		maxLimitTime = nextMax;
		limitTime = (std::min)(nextLimit, maxLimitTime);

		if (!config.meteors.empty()) {
			CreateMeteorsFromConfig(config);
		}
		else if (!config.timedMeteors.empty()) {
			meteors.clear();
		}
		else if (useDefaultMeteorsOnFallback) {
			CreateDefaultMeteors();
		}
		else {
			meteors.clear();
		}

		pendingMeteorSpawns = config.timedMeteors;
	}
	else {
		// ファイルが未作成・空の場合のフォールバック
		maxLimitTime = fallbackLimitTime;
		limitTime = maxLimitTime;
		LoadBackgroundFile(fallbackBg);

		if (useDefaultMeteorsOnFallback) {
			CreateDefaultMeteors();
		}
		else {
			meteors.clear();
		}
	}

	if (onStageChanged) {
		onStageChanged(meteors.size());
	}
}

void System::SwitchToStage2() {
	ApplyStageConfig(
		2,
		"stage2.txt",
		"charlvera-planets-5923806.jpg",
		120.0,
		false
	);
}

void System::ApplyPendingStageTransition() {
	if (!pendingStage2) {
		return;
	}
	pendingStage2 = false;

	if (currentStage != 2) {
		SwitchToStage2();
	}
}

void System::Init() {
	Time::Update();
	limitTime = 15.0;
	isTimeUp = false;
	LoadProgress(progressFilePath);
	hasInitialized = true;
	prevKeyL = false;
	pendingStage2 = false;
	ApplyStageConfig(currentStage, "stage" + std::to_string(currentStage) + ".txt", "Starry-sky-in-space3.jpg", 15.0, true);
}

void System::LoadStage() {
	Time::Update();
	LoadProgress(progressFilePath);
	hasInitialized = true;
	prevKeyL = false;
	pendingStage2 = false;
	ApplyStageConfig(currentStage, "stage" + std::to_string(currentStage) + ".txt", "Starry-sky-in-space3.jpg", 60.0, true);
}

void System::Update() {
	if (!hasInitialized) {
		Time::Update();
		LoadProgress(progressFilePath);
		hasInitialized = true;
		currentStage = 1;
		pendingStage2 = false;
		ApplyStageConfig(currentStage, "stage" + std::to_string(currentStage) + ".txt", "Starry-sky-in-space3.jpg", 60.0, true);
	}

	// --- Lキー押下は即座に配列を入れ替えず予約だけ立てる ---
	bool nowKeyL = (CheckHitKey(KEY_INPUT_L) == 1);
	if (nowKeyL && !prevKeyL) {
		if (currentStage != 2) {
			pendingStage2 = true;
		}
	}
	prevKeyL = nowKeyL;

	// --- 0. 背景の描画（一番奥） ---
	if (bgHandle != -1) {
		// 画面サイズに合わせて描画（必要なら実際の画面サイズに調整）
		DrawExtendGraph(0, 0, Window::GetSize().x, Window::GetSize().y, bgHandle, FALSE);
	}

	// 確認用表示（不要になったら消してください）
	DrawFormatString(50, 20, GetColor(200, 220, 255), "STAGE: %d (Lキーで2へ)", currentStage);

	// 1・2ステージ目で隕石更新・描画と制限時間管理を動かす
	if (currentStage == 1 || currentStage == 2) {
		// --- 1. 時間管理と経過時間に応じた隕石生成 ---
		double deltaTime = Time::delta_time;
		double clampedDelta = deltaTime;
		if (clampedDelta < 0.0) {
			clampedDelta = 0.0;
		}
		if (clampedDelta > 0.1) {
			clampedDelta = 0.1;
		}

		if (!isTimeUp) {
			stageElapsedTime += clampedDelta;
			SpawnDueMeteors();

			limitTime -= clampedDelta;

			if (limitTime > maxLimitTime) {
				limitTime = maxLimitTime;
			}

			if (limitTime <= 0.0) {
				limitTime = 0.0;
				isTimeUp = true;
				MarkCurrentStageCleared(); // タイムアップになった瞬間に自動でテキスト保存
			}
		}

		// --- 2. 隕石の更新と描画 ---
		const double savedDeltaTime = Time::delta_time;
		Time::delta_time = clampedDelta;

		for (auto meteoriteIt = meteors.begin(); meteoriteIt != meteors.end(); ++meteoriteIt) {
			(*meteoriteIt)->Update();
			(*meteoriteIt)->Draw();
		}

		Time::delta_time = savedDeltaTime;

		// --- 3. 弾のゲッター取得 ---
		if (turret != nullptr) {
			std::vector<Ammo>& ammoList = turret->GiveAmmo();
			(void)ammoList;
		}

		// --- 4. 残り時間の画面表示 ---
		int displayTime = (int)limitTime;
		DrawFormatString(50, 50, GetColor(255, 255, 255), "残り時間: %d秒", displayTime);
	}

	// フレームの最後に予約されたステージ切り替えを反映する
	ApplyPendingStageTransition();
}