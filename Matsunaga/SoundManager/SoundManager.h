#pragma once
namespace SoundManager
{
	enum class SoundID
	{
		// ここに音を入れていく
		Title,
		Stage1BGM,
		Stage2BGM,
		Tutorial,
		MeteoriteDamage,
		MeteoriteDestroy,
		TurretShot,
		EarthShieldBreak,
		EarthDestroy,
		GameOver,
		Count
	};

	void Init(); // 初期化(音のロード)
	void Update(); // フェードをさせるのに必要なアップデート関数
	void PlaySE(SoundID id); // 効果音を鳴らす関数
	void PlayBGM(SoundID id); // BGMを鳴らす関数
	void StopBGM(); // 現在再生しているBGMを止める関数

	void SetBGMVolume(int volumeTarget, double duration = 0); // 現在再生しているBGMの音量を少しずつ下げる関数
}