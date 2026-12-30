#include	"../h/ResultState.h"
#include	"../h/TitleState.h"
#include	"../h/ChoiceStageState.h"

#include	"../Iwasaki/Collision/Collision.h"

#include	"../Matsunaga/SoundManager/SoundManager.h"

ResultState::ResultState(bool flag, bool sound_flag, int result_screen, double speed)
	: m_resultFlag(flag), m_alpha_speed(speed), m_alpha(255) {
	if (result_screen != NULL) m_screen = result_screen;

	if (sound_flag) {
		if (!m_resultFlag) {
			SoundManager::PlayBGM(SoundManager::SoundID::GameOver);
			SoundManager::SetBGMVolume(200);
		}
	}
}

StateBase* ResultState::Draw() {
	if (m_resultFlag) {
		m_system.BackGround_Show(); //背景の表示

		//場所の初期化
		m_image[RESULT::WIN_BACKGROUND].ExDraw_Scale(m_image_pos[RESULT::WIN_BACKGROUND], m_image_scale[RESULT::WIN_BACKGROUND]);
		Vector2 s = m_image[RESULT::LOSE_BACKGROUND].Get_ImageGraphSize() * m_image_scale[RESULT::LOSE_BACKGROUND];
		m_image_pos[RESULT::CHOICESTAGE] = Vector2(Window::GetSize().x / 2, s.y * 0.3666666);
		m_image_pos[RESULT::RETRY] = Vector2(Window::GetSize().x / 2, s.y * 0.5888888);
		m_image_pos[RESULT::NEXTSTAGE] = Vector2(Window::GetSize().x / 2, s.y * 0.8);

		//表示
		m_image[RESULT::CHOICESTAGE].ExDraw_Scale(m_image_pos[RESULT::CHOICESTAGE], m_image_scale[RESULT::CHOICESTAGE]);
		m_image[RESULT::RETRY].ExDraw_Scale(m_image_pos[RESULT::RETRY], m_image_scale[RESULT::RETRY]);
		m_image[RESULT::NEXTSTAGE].ExDraw_Scale(m_image_pos[RESULT::NEXTSTAGE], m_image_scale[RESULT::NEXTSTAGE]);

		//それぞれのボタンの当たり判定と、当たっているボタンを明るくする。
		//また、左クリックしたらそれに応じた動きとなる。
		if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::CHOICESTAGE],
			m_image[RESULT::CHOICESTAGE].Get_ImageGraphSize() * m_image_scale[RESULT::CHOICESTAGE])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::CHOICESTAGE].ExDraw_Scale(m_image_pos[RESULT::CHOICESTAGE], m_image_scale[RESULT::CHOICESTAGE]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) return new ChoiceStageState(m_system.GetBackGround(), new ResultState(m_resultFlag, false));
		}
		else if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::RETRY],
			m_image[RESULT::RETRY].Get_ImageGraphSize() * m_image_scale[RESULT::RETRY])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::RETRY].ExDraw_Scale(m_image_pos[RESULT::RETRY], m_image_scale[RESULT::RETRY]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) {
				SoundManager::StopBGM();

				return new GameState;
			}
		}
		else if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::NEXTSTAGE],
			m_image[RESULT::NEXTSTAGE].Get_ImageGraphSize() * m_image_scale[RESULT::NEXTSTAGE])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::NEXTSTAGE].ExDraw_Scale(m_image_pos[RESULT::NEXTSTAGE], m_image_scale[RESULT::NEXTSTAGE]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) {
				System::SetCurrentStage(System::GetCurrentStage() + 1);

				SoundManager::StopBGM();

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
		m_system.BackGround_Show(); //背景の表示

		m_image[RESULT::LOSE_BACKGROUND].ExDraw_Scale(m_image_pos[RESULT::LOSE_BACKGROUND], m_image_scale[RESULT::LOSE_BACKGROUND]);

		//場所の初期化
		Vector2 s = m_image[RESULT::LOSE_BACKGROUND].Get_ImageGraphSize() * m_image_scale[RESULT::LOSE_BACKGROUND];
		m_image_pos[RESULT::CHOICESTAGE] = Vector2(Window::GetSize().x / 2, s.y * 0.43);
		m_image_pos[RESULT::RETRY] = Vector2(Window::GetSize().x / 2, s.y * 0.77777);

		//表示
		m_image[RESULT::CHOICESTAGE].ExDraw_Scale(m_image_pos[RESULT::CHOICESTAGE], m_image_scale[RESULT::CHOICESTAGE]);
		m_image[RESULT::RETRY].ExDraw_Scale(m_image_pos[RESULT::RETRY], m_image_scale[RESULT::RETRY]);

		//それぞれのボタンの当たり判定と、当たっているボタンを明るくする。
		//また、左クリックしたらそれに応じた動きとなる。
		if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::CHOICESTAGE],
			m_image[RESULT::CHOICESTAGE].Get_ImageGraphSize() * m_image_scale[RESULT::CHOICESTAGE])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::CHOICESTAGE].ExDraw_Scale(m_image_pos[RESULT::CHOICESTAGE], m_image_scale[RESULT::CHOICESTAGE]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) return new ChoiceStageState(m_system.GetBackGround(), new ResultState(m_resultFlag, false));
		}
		else if (Collision::PointAndRect(m_player.GetPos(), m_image_pos[RESULT::RETRY],
			m_image[RESULT::RETRY].Get_ImageGraphSize() * m_image_scale[RESULT::RETRY])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[RESULT::RETRY].ExDraw_Scale(m_image_pos[RESULT::RETRY], m_image_scale[RESULT::RETRY]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) {
				SoundManager::StopBGM();

				return new GameState;
			}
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