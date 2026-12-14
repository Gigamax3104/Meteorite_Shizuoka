#include	"../h/TitleState.h"
#include	"../h/ChoiceStageState.h"

#include	"../Iwasaki/Time/Time.h"

void TitleState::Enter() {
	m_system.LoadBackground();

	m_earth.Initialize(Vector2(Window::GetSize().x / 2, -100), Window::GetSize().x / 2.5, 0, 0.0f);

	m_turret.InitTurretPosition(Vector2(m_earth.GetPos().x, Window::GetSize().y));
	m_turret.InitTurretGraphicHandle();
}

StateBase* TitleState::Loop() {
	Time::Update();
	m_time += Time::delta_time;

	m_system.BackGround_Show();

	m_earth.Update();

	if (int(m_time) % 2 == 0) {
		SetFontSize(100);
		DrawString(Window::GetSize().x / 2 - GetFontSize() / 2 * 10, Window::GetSize().y / 2, "Press To Enter or Z", 0xDDDDDD);
		SetFontSize(20);
	}

	m_turret.InputTurretPosition();
	m_turret.TurretBrokenProcessTime(); //砲台が怯んだ時に修正するまでの時間を進める
	m_turret.TurretReloadProcessTime(); //砲台が修正した時からの時間を進める

	m_turret.InputTurretShoot(); //プレイヤーの入力処理による弾発射
	m_turret.UpdateTurretPosition(Window::GetSize()); //砲台と弾の移動更新
	m_turret.RenderTurretAndTurretCenterPoint(); //砲台と弾の描画処理

	m_turret.RenderTurret(); //砲台の描画

	if (m_turret.GiveInput().GetKeyDown(KEY_INPUT_RETURN) || m_turret.GiveInput().GetKeyDown(KEY_INPUT_Z)) {
		int scene;
		scene = MakeGraph(Window::GetSize().x, Window::GetSize().y);
		GetDrawScreenGraph(0, 0, Window::GetSize().x, Window::GetSize().y, scene);
		return new ChoiceStageState(scene);
	}


	return this;
}

void TitleState::Exit() {
	m_system.ReleaseBackground();
}