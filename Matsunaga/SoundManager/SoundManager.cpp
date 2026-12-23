#include "SoundManager.h"
#include "DxLib.h"

namespace
{
	int soundHandles[static_cast<int>(SoundManager::SoundID::Count)];
	int currentBgmHandle = -1;
	int seVolume = 255;
	int bgmVolume = 255;
}

namespace SoundManager
{
	void Init()
	{
		// すべて-1で初期化
		currentBgmHandle = -1;
		for (int i = 0; i < static_cast<int>(SoundID::Count); i++)
		{
			soundHandles[i] = -1;
		}
		soundHandles[static_cast<int>(SoundID::MeteoriteDestroy)] = LoadSoundMem("Matsunaga/Sounds/MeteoriteDestroy1.mp3");
		soundHandles[static_cast<int>(SoundID::TurretShot)] = LoadSoundMem("Matsunaga/Sounds/TurretShot2.wav");
		soundHandles[static_cast<int>(SoundID::EarthShieldBreak)] = LoadSoundMem("Matsunaga/Sounds/EarthShieldCollision2.wav");

		soundHandles[static_cast<int>(SoundID::EarthDestroy)] = LoadSoundMem("Matsunaga/Sounds/EarthDestroy.wav");
		// soundHandles[static_cast<int>(SoundID::)] = LoadSoundMem("../Sounds/");
	}

	void PlaySE(SoundID id)
	{
		int handle = soundHandles[static_cast<int>(id)];
		if (handle != -1)
		{
			PlaySoundMem(handle, DX_PLAYTYPE_BACK, TRUE);
		}
	}

	void PlayBGM(SoundID id)
	{
		StopBGM();
		int handle = soundHandles[static_cast<int>(id)];
		if (currentBgmHandle == handle && CheckSoundMem(currentBgmHandle)) // 同じBgmがすでに鳴っている場合は何もしない
		{
			return;
		}
		if (handle != -1)
		{
			PlaySoundMem(handle, DX_PLAYTYPE_LOOP, TRUE);
			currentBgmHandle = handle;
		}
	}

	void StopBGM()
	{
		if (currentBgmHandle != -1)
		{
			StopSoundMem(currentBgmHandle);
			currentBgmHandle = -1;
		}
	}
	


}