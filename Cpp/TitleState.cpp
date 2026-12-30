#include	"../h/TitleState.h"
#include	"../h/ChoiceStageState.h"

#include	"../Iwasaki/Time/Time.h"

#include	"../Matsunaga/SoundManager/SoundManager.h"
void TitleState::Enter() {
	m_system.Init(); //システムの初期化

	m_earth.Initialize(Vector2(Window::GetSize().x / 2, -100), Window::GetSize().x / 2.5, 0); //地球の初期化

	//砲台の初期化
	m_turret.InitTurretPosition(Vector2(m_earth.GetPos().x, Window::GetSize().y), m_earth.GetSize()); 
	m_turret.InitTurretGraphicHandle();

	SoundManager::PlayBGM(SoundManager::SoundID::Title);
}

StateBase* TitleState::Loop() {
	m_time += Time::delta_time; //実行中の時間の更新

	m_system.BackGround_Show(); //背景描画

	m_earth.Update(); //地球の更新

	if (int(m_time) % 2 == 0) {
		SetFontSize(50);
		DrawString(Window::GetSize().x / 2 - GetFontSize() / 2 * 11, Window::GetSize().y / 2, "左クリックしてスタート", 0xDDDDDD);
		SetFontSize(20);
	}

	m_turret.InputTurretPosition(); //入力による位置変化
	m_turret.TurretBrokenProcessTime(); //砲台が怯んだ時に修正するまでの時間を進める
	m_turret.TurretReloadProcessTime(); //砲台が修正した時からの時間を進める

	m_turret.InputTurretShoot(nullptr); //プレイヤーの入力処理による弾発射
	m_turret.UpdateTurretPosition(Window::GetSize()); //砲台と弾の移動更新
	m_turret.RenderTurretAndTurretCenterPoint(); //砲台と弾の描画処理

	m_turret.RenderTurret(); //砲台の描画

	//エンターキー or Zキー or マウスの左ボタンを押すと選択画面へ移行する
	if ((GetMouseInput() & MOUSE_INPUT_LEFT)) {
		int scene;
		scene = MakeGraph(Window::GetSize().x, Window::GetSize().y);
		GetDrawScreenGraph(0, 0, Window::GetSize().x, Window::GetSize().y, scene);
		return new ChoiceStageState(scene, new TitleState);
	}

	return this;
}

void TitleState::Exit() {
	SoundManager::StopBGM();
}