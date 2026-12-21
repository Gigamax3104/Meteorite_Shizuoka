#pragma once
namespace SoundManager
{
	enum class SoundID
	{
		// ここに音を入れていく
		MeteoriteDestroy,
		TurretShot,
		EarthShieldBreak,
		EarthDestroy,
		Count
	};

	void Init(); // 初期化(音のロード)
	void PlaySE(SoundID id); // 効果音を鳴らす関数
	void PlayBGM(SoundID id); // BGMを鳴らす関数
	void StopBGM(); // 現在再生しているBGMを止める関数
}