#pragma once
#include	"StateBase.h"
#include	"GraphicData.h"

#include	"../Iwasaki/meteorite-master/System.h"

class ChoiceStageState : public StateBase{
public:
	ChoiceStageState(int screen = NULL,StateBase* state = nullptr);

	void Enter() override;
	StateBase* Loop() override;
	void Exit() override { if (m_screen != -1 && m_screen != NULL) DeleteGraph(m_screen); }

private:
	int m_screen = NULL; //背景

	int m_font = NULL; //戻るボタンのフォント

	enum STAGE { BACKGROUND, STAGE_1, STAGE_2, STAGE_3, STAGE_4, STAGE_5, STAGE_SIZE };

	Vector2 m_image_scale[STAGE::STAGE_SIZE] { Vector2(0.5, 0.36), Vector2(0.1, 0.1), Vector2(0.1, 0.1), Vector2(0.1, 0.1), Vector2(0.1, 0.1), Vector2(0.1, 0.1) };

	Vector2 m_image_pos[STAGE::STAGE_SIZE]{};

	Image m_image[STAGE_SIZE];

	System m_system;

	StateBase* m_before_state;
};