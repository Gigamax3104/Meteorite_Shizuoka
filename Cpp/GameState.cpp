#include	"../h/ErrorMessage.h"
#include	"../h/ResultState.h"
#include	"../h/GameState.h"

#include	"../Matsunaga/Meteorite/Effect/MeteoriteEffect.h"

#include	"../Iwasaki/Time/Time.h"
#include	"../Iwasaki/Collision/Collision.h"
#include	"../Iwasaki/Window.h"

//#include	"../Matsunaga/Debug/Debug.h"





using namespace std;

void GameState::Enter() {
	m_system.Init(); //システムの初期化



	/////////////////////////////////////////////


	m_hps.clear();
	m_hps.reserve(64);


	m_system.SetOnStageChanged([this](size_t meteorCount) {
		const size_t oldSize = m_hps.size();
		m_hps.resize(meteorCount);

		auto& currentMeteors = m_system.GetMeteorite();
		for (size_t i = oldSize; i < m_hps.size() && i < currentMeteors.size(); ++i) {
			Vector2 p = currentMeteors[i]->Position();
			m_hps[i].Init(Vector2(p.x, p.y - currentMeteors[i]->Radius() * 2), Vector2(0.2, 0.2));
		}
		});
	

	/////////////////////////////////////////////////////////////
	
	m_time.Init(Vector2(Window::GetSize().x / 2, 100), Vector2(1.5, 0.8)); //時間のUIの初期化

	//隕石のHPのUIの数を確保
	m_hps.resize(m_system.GetMeteorite().size());
	for (int i = 0; i < m_hps.size(); i++) {
		//隕石の位置を取得し、上にHPを表示するよう初期化
		Vector2 p = m_system.GetMeteorite()[i]->Position();
		m_hps[i].Init(Vector2(p.x, p.y - m_system.GetMeteorite()[i]->Radius() * 2), Vector2(0.2, 0.2));
	}
  
	m_turret.InitTurretPosition(Window::GetSize() / 2); //砲台の位置の初期化

	m_earth.Initialize(Vector2(Window::GetSize() / 2), 50.0, 8); //地球の初期化
	m_hp.Init(Vector2(m_earth.GetPos().x, m_earth.GetPos().y - 80), Vector2(0.3, 0.3)); //地球のHPのUIの初期化

	m_turret.InitTurretGraphicHandle();
}

StateBase* GameState::Loop() {
	Time::Update(); //プレイ中の時間の更新

	


	m_system.Update(); //システムの更新
	if (m_system.IsTimeUp()) return new ResultState(true); //この時に制限時間が0秒になったらクリアとなる

	m_time.Update((300.0 - m_system.GetLimitTime()) / 300.0); //時間のUIの更新

	m_earth.Update(); //地球の更新
	m_hp.Update(double(m_earth.GetHp()) / 8.0); //地球のHPのUIの更新

	std::vector<std::unique_ptr<Meteorite>>& meteorites = m_system.GetMeteorite(); //隕石の取得

	for (auto meteoriteIt = meteorites.begin(); meteoriteIt != meteorites.end(); ) {
		//地球と隕石の当たり判定
		if (Collision::CircleAndCircle(m_earth.GetPos(), m_earth.GetSize(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius())) {
			//隕石の数を減らすため、HPの位置を一時的に移動
			size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
			for (int i = index; i < m_hps.size() - 1; i++) m_hps[i].Set(m_hps[i + 1].GetPos());

			//地球に隕石が与えるダメージ分くらう
			m_earth.OnHit((*meteoriteIt)->GetDamage());

			//隕石の消滅
			meteoriteIt = meteorites.erase(meteoriteIt);

			//隕石のHPの数を減らす
			m_hps.resize(meteorites.size());

			//この時点で地球のHPが0であればゲームオーバーとなる
			if (m_earth.IsDestroyed()) return new ResultState(false);
		}
		else
		{
			//それぞれの隕石のHPのUIの位置を設定し直しする。また、それを描画。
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
		//砲台と隕石の当たり判定
		if (Collision::CircleAndCircle(m_turret.GiveTurretPosition(), m_turret.GetTurretHitRadius(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius())) {
			m_turret.SetTurretBroken(); break; //砲台が怯む
		}
		else
		{
			meteoriteIt++;
		}
	}

	m_turret.TurretBrokenProcessTime(); //砲台が怯んだ時に修正するまでの時間を進める
	m_turret.TurretReloadProcessTime(); //砲台が修正した時からの時間を進める

	m_turret.InputTurretShoot(); //プレイヤーの入力処理による弾発射
	m_turret.UpdateTurretPosition(Window::GetSize()); //砲台と弾の移動更新
	m_turret.RenderTurretAndTurretCenterPoint(); //砲台と弾の描画処理

	m_turret.RenderTurret(); //砲台の描画
	std::vector<Ammo>& ammos = m_turret.GiveAmmo(); //弾の取得

	for (auto ammo = ammos.begin(); ammo != ammos.end(); )
	{
		bool isCollision = false;

		for (auto meteoriteIt = meteorites.begin(); meteoriteIt != meteorites.end(); )
		{
			//弾と隕石の当たり判定
			if (Collision::CircleAndCircle((ammo)->Position(), (ammo)->Radius(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius()))
			{
				//隕石の数を減らすため、HPの位置を一時的に移動
				size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
				for (int i = index; i < m_hps.size() - 1; i++) m_hps[i].Set(m_hps[i + 1].GetPos());

				//隕石の消滅
				(*meteoriteIt)->Destroy();
				meteoriteIt = meteorites.erase(meteoriteIt);

				//隕石のHPの数を減らす
				m_hps.resize(meteorites.size());

				//弾の消滅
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
			//画面外の弾の消滅
			ammo->AmmoAreaDestroy();
			if (!ammo->Flag()) { ammo = ammos.erase(ammo); continue; }

			ammo++;
		}
	}
	
	//隕石を破壊した時のエフェクトの描画
	MeteoriteEffect::UpdateParticles();
	MeteoriteEffect::DrawParticles();

	if (m_turret.GiveInput().GetKeyDown(KEY_INPUT_RETURN)) return new ResultState(false);
	else if (m_turret.GiveInput().GetKeyDown(KEY_INPUT_ESCAPE)) exit(EXIT_FAILURE);

	return this;
}

void GameState::Exit() {

}