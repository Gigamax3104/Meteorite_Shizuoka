#pragma once
#include	"StateBase.h"

#include	"../Iwasaki/meteorite-master/System.h"

#include	"../Itou/ContentCreation2026_10_19/header/Turret.h"

#include	"../Kihara/earth-master/Earth.h"

class TitleState : public StateBase {
public:
	void Enter() override;
	StateBase* Loop() override;
	void Exit() override;

private:
	double m_time = 0.0;

	Turret m_turret;
	Earth m_earth;
	System m_system;
};