#include	"../h/TitleState.h"
#include	"../h/ChoiceStageState.h"
#include	"../h/GameState.h"

#include	"../Iwasaki/Window.h"
#include	"../Iwasaki/Collision/Collision.h"

#include	"DxLib.h"

ChoiceStageState::ChoiceStageState(int title_screen) { if (title_screen != NULL) m_screen = title_screen; }

void ChoiceStageState::Enter() {
	m_image[STAGE::BACKGROUND].SetImage("../Image/Stage_BackGround.png");
	m_image_pos[STAGE::BACKGROUND] = Window::GetSize() / 2;

	for (int i = STAGE::STAGE_1; i < STAGE::STAGE_SIZE; i++) {
		Vector2 p = Vector2(0, Window::GetSize().y / 2);
		if (i != STAGE::STAGE_1) for (int j = STAGE::STAGE_1; j < i; j++) p.x += m_image[j].Get_ImageGraphSize().x * m_image_scale[j].x;

		m_image[i].SetImage("../Image/Stage_" + std::to_string(i) + ".png");
		m_image_pos[i] = Vector2(p.x + m_image[i].Get_H_ImageGraphSize().x * m_image_scale[i].x + 10, p.y);
	}
}

StateBase* ChoiceStageState::Loop() {
	m_player.Update();
	m_player.GetInput().Update();
	if (m_player.GetInput().GetKeyDown(KEY_INPUT_ESCAPE) || m_player.GetInput().GetKeyDown(KEY_INPUT_BACK))
		return new TitleState;

	DrawGraph(0, 0, m_screen, FALSE);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 130);
	m_image[STAGE::BACKGROUND].ExDraw_LimitAndScale(
		m_image_pos[STAGE::BACKGROUND],
		Window::GetSize() / 2
		+ Vector2(m_image[STAGE::BACKGROUND].Get_ImageGraphSize().x * m_image_scale[STAGE::BACKGROUND].x / 2, m_image[STAGE::BACKGROUND].Get_ImageGraphSize().y * m_image_scale[STAGE::BACKGROUND].y / 2),
		m_image_scale[STAGE::BACKGROUND]);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	for(int i = STAGE::STAGE_1; i < STAGE::STAGE_SIZE; i++)
	m_image[i].ExDraw_Scale(m_image_pos[i], m_image_scale[i]);

	if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[STAGE::STAGE_1], m_image[STAGE::STAGE_1].Get_ImageGraphSize() * m_image_scale[STAGE::STAGE_1])) {
		SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
		m_image[STAGE::STAGE_1].ExDraw_Scale(m_image_pos[STAGE::STAGE_1], m_image_scale[STAGE::STAGE_1]);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) return new GameState;
	}

	return this;
}