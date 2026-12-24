#pragma once
#include	"StateBase.h"
#include	"HPBar.h"
#include	"TimeBar.h"

#include	"../Itou/ContentCreation2026_10_19/header/Turret.h"
#include	"../Itou/ContentCreation2026_10_19/header/Ammo.h"
#include	"../Itou/ContentCreation2026_10_19/header/Tutorial.h"

#include	"../Kihara/earth-master/Earth.h"

#include	"../Iwasaki/meteorite-master/System.h"

class GameState : public StateBase {
public:
	GameState();

	void Enter() override;
	StateBase* Loop() override;
	void Exit() override;

private:
	int m_blackout_time = 0; //フェードアウト時間

	double m_count = 2.99; //カウントダウン
	int m_count_font = NULL; //カウントダウンのフォント

	bool m_tutorialSkip_flag = false; //チュートリアルスキップのフラグメント
	double m_create_meteorite_time = 0; //隕石の生成時間の管理
	std::vector<std::unique_ptr<Meteorite>> m_tutorial_meteorite; //チュートリアル用の隕石

	Turret m_turret; //砲台

	Earth m_earth; //地球

	System m_system; //システム

	HPBar m_hp;
	std::vector<HPBar> m_hps;

	TimeBar m_time;

	Tutorial m_tutorial;

	void TurretOperate(bool shot_flag = true, Tutorial* tutorial = nullptr); //砲台の処理
};