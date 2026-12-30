#include "SoundManager.h"
#include "DxLib.h"
#include "../../Iwasaki/Time/Time.h"
#include <algorithm>

namespace
{
	int soundHandles[static_cast<int>(SoundManager::SoundID::Count)];
	int currentBgmHandle = -1;
	double seVolume = 255;
	double bgmVolume = 255;
	double targetVolume = 0;
	double fadeSpeed = 0;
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

		soundHandles[static_cast<int>(SoundID::Title)] = LoadSoundMem("Matsunaga/Sounds/TitleBGM.wav");

		soundHandles[static_cast<int>(SoundID::Stage1BGM)] = LoadSoundMem("Matsunaga/Sounds/Stage1.mp3");
		soundHandles[static_cast<int>(SoundID::Stage2BGM)] = LoadSoundMem("Matsunaga/Sounds/Stage2.mp3");
		soundHandles[static_cast<int>(SoundID::Tutorial)] = LoadSoundMem("Matsunaga/Sounds/TutorialBGM.wav");

		soundHandles[static_cast<int>(SoundID::MeteoriteDamage)] = LoadSoundMem("Matsunaga/Sounds/MeteoriteDamage.wav");
		soundHandles[static_cast<int>(SoundID::MeteoriteDestroy)] = LoadSoundMem("Matsunaga/Sounds/MeteoriteDestroy1.mp3");

		soundHandles[static_cast<int>(SoundID::TurretShot)] = LoadSoundMem("Matsunaga/Sounds/TurretShot2.wav");

		soundHandles[static_cast<int>(SoundID::EarthShieldBreak)] = LoadSoundMem("Matsunaga/Sounds/EarthShieldCollision2.wav");
		soundHandles[static_cast<int>(SoundID::EarthDestroy)] = LoadSoundMem("Matsunaga/Sounds/EarthDestroy.wav");

		soundHandles[static_cast<int>(SoundID::GameOver)] = LoadSoundMem("Matsunaga/Sounds/GameOver.mp3");
		// soundHandles[static_cast<int>(SoundID::)] = LoadSoundMem("../Sounds/");
	}

	void Update()
	{
		if (currentBgmHandle == -1 || bgmVolume == targetVolume)
		{
			return;
		}
		bgmVolume += fadeSpeed * Time::delta_time;
		if ((fadeSpeed < 0.0 && bgmVolume <= targetVolume) || (fadeSpeed > 0.0 && bgmVolume >= targetVolume))
		{
			bgmVolume = targetVolume;
			fadeSpeed = 0.0;
		}

		ChangeVolumeSoundMem(static_cast<int>(bgmVolume), currentBgmHandle);

		if (bgmVolume <= 0.0)
		{
			StopBGM();
			fadeSpeed = 0.0;
			bgmVolume = targetVolume;
		}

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
	
	void SetBGMVolume(int target, double duration)
	{
		targetVolume = static_cast<double>(std::clamp(target, 0, 255));

		if (duration <= 0.0)
		{
			bgmVolume = targetVolume;
			fadeSpeed = 0.0;
			if (currentBgmHandle != -1)
			{
				ChangeVolumeSoundMem(bgmVolume, currentBgmHandle);
			}
		}
		else
		{
			fadeSpeed = (targetVolume - bgmVolume) / duration;
		}
	}
}