#pragma once
#include	"GameState.h"
#include	"GraphicData.h"

class ResultState : public StateBase {
public:
	ResultState() {}
	ResultState(bool flag, int result_screen, double speed) : m_resultFlag(flag), m_screen(result_screen), m_alpha_speed(speed), m_alpha(255){}

	void Enter() override;
	StateBase* Loop() override;
	void Exit() override;

private:
	int m_alpha = 0;
	double m_alpha_speed = 0;

	int m_screen = NULL;

	bool m_resultFlag = true;

	enum RESULT { WIN_BACKGROUND, LOSE_BACKGROUND, CHOICESTAGE, RETRY, NEXTSTAGE, RESULT_SIZE };

	Vector2 m_image_pos[RESULT::RESULT_SIZE] {};

	Vector2 m_image_scale[RESULT::RESULT_SIZE]{ Vector2(0.35, 0.35), Vector2(0.35, 0.35), Vector2(0.2, 0.2), Vector2(0.2, 0.2), Vector2(0.2, 0.2) };

	Image m_image[RESULT::RESULT_SIZE];

	StateBase* Draw();
};