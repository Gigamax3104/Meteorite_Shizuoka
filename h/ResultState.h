#pragma once
#include	"GameState.h"
#include	"GraphicData.h"

#include	"../Iwasaki/meteorite-master/System.h"

class ResultState : public StateBase {
public:
	ResultState() {}
	ResultState(bool flag, int result_screen = NULL, double speed = 0.0) : m_resultFlag(flag), m_alpha_speed(speed), m_alpha(255) { if (result_screen != NULL) m_screen = result_screen; }

	void Enter() override;
	StateBase* Loop() override;
	void Exit() override;

private:
	int m_alpha = 0; //透明度管理
	double m_alpha_speed = 0; //透明にする速さ

	int m_screen = NULL; //背景

	bool m_resultFlag = true; //ゲームクリア or ゲームオーバー

	enum RESULT { WIN_BACKGROUND, LOSE_BACKGROUND, CHOICESTAGE, RETRY, NEXTSTAGE, RESULT_SIZE };

	Vector2 m_image_pos[RESULT::RESULT_SIZE] {};

	Vector2 m_image_scale[RESULT::RESULT_SIZE]{ Vector2(0.35, 0.35), Vector2(0.35, 0.35), Vector2(0.2, 0.2), Vector2(0.2, 0.2), Vector2(0.2, 0.2) };

	Image m_image[RESULT::RESULT_SIZE];

	StateBase* Draw();

	System m_system;
};