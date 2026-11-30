#include	"../h/ErrorMessage.h"
#include	"../h/ResultState.h"
#include	"../h/GameState.h"

#include	"../Matsunaga/Meteorite/Effect/MeteoriteEffect.h"

#include	"../Iwasaki/Time/Time.h"
#include	"../Iwasaki/Collision/Collision.h"
#include	"../Iwasaki/Window.h"

//2026/11/28修正部分
//#include	"../Matsunaga/Debug/Debug.h"

using namespace std;

void GameState::Enter() {
	m_system.Init(); //システムの初期化
	m_time.Init(Vector2(Window::GetSize().x / 2, 100), Vector2(1.5, 0.8));

	m_hps.resize(m_system.GetMeteorite().size());
	for (int i = 0; i < m_hps.size(); i++) {
		Vector2 p = m_system.GetMeteorite()[i]->Position();
		m_hps[i].Init(Vector2(p.x, p.y - m_system.GetMeteorite()[i]->Radius() * 2), Vector2(0.2, 0.2));
	}
  
	m_turret.InitTurretPosition(Window::GetSize() / 2); //砲台の位置の初期化
	m_earth.Initialize(Vector2(Window::GetSize() / 2), 50.0, 8);
	m_hp.Init(Vector2(m_earth.GetPos().x, m_earth.GetPos().y - 80), Vector2(0.3, 0.3));
	//2026/11/28修正部分
	//Debug::AddString("Turret_Pos", [this]() { return m_turret.GiveTurretPosition(); }, 0xffffff, 0, "Turret", 1, true, true);
	//2026/11/28修正部分
	//Debug::AddString("Window_Pos", [this]() { return m_window.GetSize();}, 0xffffff, 0, "Window", 0, true, true);

	//2026/11/28追加部分
	m_turret.InitTurretGraphicHandle();
}

StateBase* GameState::Loop() {
	//2026/11/28修正部分
	//Debug::Draw(Input::GetDebugValue());

	Time::Update();

	m_system.Update(); //システムの更新
	if (m_system.IsTimeUp()) return new ResultState(true);
	m_time.Update((300.0 - m_system.GetLimitTime()) / 300.0);

	m_earth.Update();
	m_hp.Update(double(m_earth.GetHp()) / 8.0);

	std::vector<std::unique_ptr<Meteorite>>& meteorites = m_system.GetMeteorite(); //隕石の取得

	for (auto meteoriteIt = meteorites.begin(); meteoriteIt != meteorites.end(); ) {
		if (Collision::CircleAndCircle(m_earth.GetPos(), m_earth.GetSize(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius())) {
			size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
			for (int i = index; i < m_hps.size() - 1; i++) m_hps[i].Set(m_hps[i + 1].GetPos());

			m_earth.OnHit((*meteoriteIt)->GetDamage());
			meteoriteIt = meteorites.erase(meteoriteIt);

			m_hps.resize(meteorites.size());
			if (m_earth.IsDestroyed()) return new ResultState(false);
		}
		else
		{
			size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
			if (index == 0) {
				int a = 0;
			}
			m_hps[index].Set(Vector2((*meteoriteIt)->Position().x, (*meteoriteIt)->Position().y - (*meteoriteIt)->Radius() * 2));

			m_hps[index].Update(1.0);

			meteoriteIt++;
		}
	}
	m_turret.InputTurretPosition(); //プレイヤーの入力処理による移動

	for (auto meteoriteIt = meteorites.begin(); meteoriteIt != meteorites.end(); ) {
		if (Collision::CircleAndCircle(m_turret.GiveTurretPosition(), m_turret.GetTurretHitRadius(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius())) {
			m_turret.SetTurretBroken(); break;
		}
		else
		{
			meteoriteIt++;
		}
	}

	m_turret.TurretBrokenProcessTime();
	m_turret.TurretReloadProcessTime();

	m_turret.InputTurretShoot(); //プレイヤーの入力処理による弾発射
	m_turret.UpdateTurretPosition(Window::GetSize()); //砲台と弾の移動更新
	m_turret.RenderTurretAndTurretCenterPoint(); //砲台と弾の描画処理
	//2026/11/28追加部分
	m_turret.RenderTurret();
	std::vector<Ammo>& ammos = m_turret.GiveAmmo(); //弾の取得

	for (auto ammo = ammos.begin(); ammo != ammos.end(); )
	{
		bool isCollision = false;

		for (auto meteoriteIt = meteorites.begin(); meteoriteIt != meteorites.end(); )
		{
			//弾と隕石の当たり判定
			if (Collision::CircleAndCircle((ammo)->Position(), (ammo)->Radius(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius()))
			{
				size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
				for (int i = index; i < m_hps.size() - 1; i++) m_hps[i].Set(m_hps[i + 1].GetPos());

				(*meteoriteIt)->Destroy();
				meteoriteIt = meteorites.erase(meteoriteIt);
				m_hps.resize(meteorites.size());

				ammo->DestroyAmmo();
				ammo = ammos.erase(ammo);

				isCollision = true;

				break;
			}
			else
			{
				meteoriteIt++;
			}
		}

		if (!isCollision)
		{
			ammo->AmmoAreaDestroy();
			if (!ammo->Flag()) { ammo = ammos.erase(ammo); continue; }

			ammo++;
		}
	}
	
	MeteoriteEffect::UpdateParticles();
	MeteoriteEffect::DrawParticles();

	if (m_turret.GiveInput().GetKeyDown(KEY_INPUT_RETURN)) return new ResultState(false);
	else if (m_turret.GiveInput().GetKeyDown(KEY_INPUT_ESCAPE)) exit(EXIT_FAILURE);

	return this;
}

void GameState::Exit() {

}