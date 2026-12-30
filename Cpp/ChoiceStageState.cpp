#include	"../h/TitleState.h"
#include	"../h/ChoiceStageState.h"
#include	"../h/GameState.h"

#include	"../Iwasaki/Window.h"
#include	"../Iwasaki/Collision/Collision.h"

#include	"../Matsunaga/SoundManager/SoundManager.h"

#include	"DxLib.h"

ChoiceStageState::ChoiceStageState(int screen, StateBase* state)
	: m_before_state(state),m_font(CreateFontToHandle(NULL, 40, 4, DX_FONTTYPE_EDGE, -1, 3))
{ if (screen != NULL) m_screen = screen; }

void ChoiceStageState::Enter() {
	m_system.Init();

	m_image[STAGE::BACKGROUND].SetImage("../Image/Stage_BackGround.png");
	m_image_pos[STAGE::BACKGROUND] = Window::GetSize() / 2; //後ろに表示するボックスを中央に配置

	for (int i = STAGE::STAGE_1; i < STAGE::STAGE_SIZE; i++) {
		//ステージを選択できるボックスを左から順にそのボックスの大きさに応じてずらしていく。
		Vector2 p = Vector2(0, Window::GetSize().y / 2);
		if (i != STAGE::STAGE_1) for (int j = STAGE::STAGE_1; j < i; j++) p.x += m_image[j].Get_ImageGraphSize().x * m_image_scale[j].x;

		m_image[i].SetImage("../Image/Stage_" + std::to_string(i) + ".png");
		m_image_pos[i] = Vector2(p.x + m_image[i].Get_H_ImageGraphSize().x * m_image_scale[i].x + 10, p.y);
	}
}

StateBase* ChoiceStageState::Loop() {
	m_player.Update(); //プレイヤーの更新(主にマウス処理)
	m_player.GetInput().Update();//プレイヤーの更新(主に入力処理)

	//Xキー or バックスペースキーを入力するとタイトル画面へ戻る。
	if (m_player.GetInput().GetKeyDown(KEY_INPUT_X) || m_player.GetInput().GetKeyDown(KEY_INPUT_BACK))
		return m_before_state;

	//背景描画(ここでタイトル画面をそのまま表示するようにする)
	DrawExtendGraph(0, 0, Window::GetSize().x, Window::GetSize().y, m_screen, FALSE);

	//後ろ部分を少し透明にする
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 130);
	m_image[STAGE::BACKGROUND].ExDraw_LimitAndScale(
		m_image_pos[STAGE::BACKGROUND],
		Window::GetSize() / 2
		+ Vector2(m_image[STAGE::BACKGROUND].Get_ImageGraphSize().x * m_image_scale[STAGE::BACKGROUND].x / 2, m_image[STAGE::BACKGROUND].Get_ImageGraphSize().y * m_image_scale[STAGE::BACKGROUND].y / 2),
		m_image_scale[STAGE::BACKGROUND]);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	for (int i = STAGE::STAGE_1; i < STAGE::STAGE_SIZE; i++) {
		//ステージ1がクリアされているかのフラグ取得
		bool flag = !m_system.IsStageCleared(i - 1);
		if (i == STAGE::STAGE_1 && flag) flag = false;

		//クリアされていないところは黒い(ステージ1が未クリアの場合はステージ1を明るくさせる)
		if (flag) SetDrawBlendMode(DX_BLENDMODE_SUB, 255);
		m_image[i].ExDraw_Scale(m_image_pos[i], m_image_scale[i]);
		if (flag) SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		//それぞれにマウスカーソルを当てると明るくなる(未クリア以外のみ)
		//そこで左クリックするとゲーム画面へと移行する
		if (!flag && Collision::PointAndRect(m_player.GetPos(), m_image_pos[i], m_image[i].Get_ImageGraphSize() * m_image_scale[i])) {
			SetDrawBlendMode(DX_BLENDMODE_ADD, 100);
			m_image[i].ExDraw_Scale(m_image_pos[i], m_image_scale[i]);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			if (((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)) {
				System::SetCurrentStage(i);

				SoundManager::StopBGM();

				return new GameState;
			}

		}
	}

	DrawStringToHandle(10, 15, "戻る : Xキー or BackSpaceキー", 0x000000, m_font, 0xffffff);
	return this;
}