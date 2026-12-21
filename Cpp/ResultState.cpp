#include	"../h/ResultState.h"
#include	"../h/TitleState.h"
#include	"../h/ChoiceStageState.h"

#include	"../Iwasaki/Collision/Collision.h"

StateBase* ResultState::Draw() {
	if (m_resultFlag) {
		m_system.BackGround_Show();

		m_image[RESULT::WIN_BACKGROUND].ExDraw_Scale(m_image_pos[RESULT::WIN_BACKGROUND], m_image_scale[RESULT::WIN_BACKGROUND]);
		Vector2 s = m_image[RESULT::LOSE_BACKGROUND].Get_ImageGraphSize() * m_image_scale[RESULT::LOSE_BACKGROUND];
		m_image_pos[RESULT::CHOICESTAGE] = Vector2(Window::GetSize().x / 2, s.y * 0.3666666);
		m_image_pos[RESULT::RETRY] = Vector2(Window::GetSize().x / 2, s.y * 0.5888888);
		m_image_pos[RESULT::NEXTSTAGE] = Vector2(Window::GetSize().x / 2, s.y * 0.8);

		m_image[RESULT::CHOICESTAGE].ExDraw_Scale(m_image_pos[RESULT::CHOICESTAGE], m_image_scale[RESULT::CHOICESTAGE]);
		m_image[RESULT::RETRY].ExDraw_Scale(m_image_pos[RESULT::RETRY], m_image_scale[RESULT::RETRY]);
		m_image[RESULT::NEXTSTAGE].ExDraw_Scale(m_image_pos[RESULT::NEXTSTAGE], m_image_scale[RESULT::NEXTSTAGE]);

		if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::CHOICESTAGE],
			m_image[RESULT::CHOICESTAGE].Get_ImageGraphSize() * m_image_scale[RESULT::CHOICESTAGE])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::CHOICESTAGE].ExDraw_Scale(m_image_pos[RESULT::CHOICESTAGE], m_image_scale[RESULT::CHOICESTAGE]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) return new ChoiceStageState(m_screen, new ResultState(m_resultFlag));
		}
		else if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::RETRY],
			m_image[RESULT::RETRY].Get_ImageGraphSize() * m_image_scale[RESULT::RETRY])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::RETRY].ExDraw_Scale(m_image_pos[RESULT::RETRY], m_image_scale[RESULT::RETRY]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) return new GameState;
		}
		else if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::NEXTSTAGE],
			m_image[RESULT::NEXTSTAGE].Get_ImageGraphSize() * m_image_scale[RESULT::NEXTSTAGE])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::NEXTSTAGE].ExDraw_Scale(m_image_pos[RESULT::NEXTSTAGE], m_image_scale[RESULT::NEXTSTAGE]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) {
				System::SetCurrentStage(System::GetCurrentStage() + 1);
				return new GameState;
			}
		}

		if (m_alpha_speed != 0) {
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_alpha);
			DrawBox(0, 0, Window::GetSize().x, Window::GetSize().y, 0xffffff, TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			if (m_alpha > 0) {
				m_alpha -= 255 / m_alpha_speed * Time::delta_time;
				if (m_alpha < 0) m_alpha = 0;
			}
		}
	}
	else {
		if(m_alpha != 255) DrawGraph(0, 0, m_screen, FALSE);
		else m_system.BackGround_Show();

		m_image[RESULT::LOSE_BACKGROUND].ExDraw_Scale(m_image_pos[RESULT::LOSE_BACKGROUND], m_image_scale[RESULT::LOSE_BACKGROUND]);

		Vector2 s = m_image[RESULT::LOSE_BACKGROUND].Get_ImageGraphSize() * m_image_scale[RESULT::LOSE_BACKGROUND];
		m_image_pos[RESULT::CHOICESTAGE] = Vector2(Window::GetSize().x / 2, s.y * 0.43);
		m_image_pos[RESULT::RETRY] = Vector2(Window::GetSize().x / 2, s.y * 0.77777);

		m_image[RESULT::CHOICESTAGE].ExDraw_Scale(m_image_pos[RESULT::CHOICESTAGE], m_image_scale[RESULT::CHOICESTAGE]);
		m_image[RESULT::RETRY].ExDraw_Scale(m_image_pos[RESULT::RETRY], m_image_scale[RESULT::RETRY]);

		if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::CHOICESTAGE],
			m_image[RESULT::CHOICESTAGE].Get_ImageGraphSize() * m_image_scale[RESULT::CHOICESTAGE])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::CHOICESTAGE].ExDraw_Scale(m_image_pos[RESULT::CHOICESTAGE], m_image_scale[RESULT::CHOICESTAGE]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) return new ChoiceStageState(m_screen, new ResultState(m_resultFlag));
		}
		else if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::RETRY],
			m_image[RESULT::RETRY].Get_ImageGraphSize() * m_image_scale[RESULT::RETRY])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::RETRY].ExDraw_Scale(m_image_pos[RESULT::RETRY], m_image_scale[RESULT::RETRY]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) return new GameState;
		}

		if (m_alpha_speed != 0) {
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_alpha);
			DrawBox(0, 0, Window::GetSize().x, Window::GetSize().y, 0x000000, TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			if (m_alpha > 0) {
				m_alpha -= 255 / m_alpha_speed * Time::delta_time;
				if (m_alpha < 0) m_alpha = 0;
			}
		}
	}

	return this;
}

void ResultState::Enter() {
	m_image[RESULT::WIN_BACKGROUND].SetImage("../Image/GameClear.png");
	m_image_pos[RESULT::WIN_BACKGROUND] = Window::GetSize() / 2;

	m_image[RESULT::LOSE_BACKGROUND].SetImage("../Image/GameOver.png");
	m_image_pos[RESULT::LOSE_BACKGROUND] = Window::GetSize() / 2;

	m_image[RESULT::CHOICESTAGE].SetImage("../Image/ChoiceStage.png");
	m_image[RESULT::RETRY].SetImage("../Image/Retry.png");
	m_image[RESULT::NEXTSTAGE].SetImage("../Image/NextStage.png");

	m_system.Init();
}

StateBase* ResultState::Loop() {
	m_player.Update();

	return Draw();
}

void ResultState::Exit() {

}