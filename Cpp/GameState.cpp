#include	"../h/ErrorMessage.h"
#include	"../h/ResultState.h"
#include	"../h/GameState.h"

#include	"../Matsunaga/Meteorite/Effect/MeteoriteEffect.h"
#include	"../Matsunaga/Debug/Debug.h"
#include	"../Matsunaga/SoundManager/SoundManager.h"

#include	"../Iwasaki/Time/Time.h"
#include	"../Iwasaki/Collision/Collision.h"
#include	"../Iwasaki/Window.h"

using namespace std;

GameState::GameState()
	: m_count_font(CreateFontToHandle(NULL, 150, 7, DX_FONTTYPE_EDGE, -1, 8)){
	m_system.LoadProgress();
}

//砲台の処理をひとまとめに
void GameState::TurretOperate(bool shot_flag, Tutorial* tutorial) {
	m_turret.InputTurretPosition(); //プレイヤーの入力処理による移動
	
	m_turret.TurretBrokenProcessTime(); //砲台が怯んだ時に修正するまでの時間を進める
	m_turret.TurretReloadProcessTime(); //砲台が修正した時からの時間を進める

	if(shot_flag) m_turret.InputTurretShoot(tutorial); //プレイヤーの入力処理による弾発射
	m_turret.UpdateTurretPosition(Window::GetSize()); //砲台と弾の移動更新

	m_turret.RenderTurretAndTurretCenterPoint(); //砲台と弾の描画処理

	m_turret.RenderTurret(); //砲台の描画
}

void GameState::Enter() {
	m_system.Init(); //システムの初期化
	m_time.Init(Vector2(Window::GetSize().x / 2, 100), Vector2(0.8, 0.5)); //時間のUIの初期化

	m_hps.clear(); //隕石のHPを一旦削除
	m_hps.reserve(64); 

	//隕石の数によるHPの個数制限と初期化
	m_system.SetOnStageChanged([this](size_t meteorCount) {
		const size_t oldSize = m_hps.size();
		m_hps.resize(meteorCount);

		auto& currentMeteors = m_system.GetMeteorite();
		for (size_t i = oldSize; i < m_hps.size() && i < currentMeteors.size(); ++i) {
			Vector2 p = currentMeteors[i]->Position();
			m_hps[i].Init(Vector2(p.x, p.y - currentMeteors[i]->Radius() * 2), Vector2(0.2, 0.2));
		}
	});
	m_turret.InitTurretPosition(Window::GetSize() / 2); //砲台の位置の初期化

	m_earth.Initialize(Window::GetSize() / 2, 50.0, 8); //地球の初期化
	m_hp.Init(Vector2(m_earth.GetPos().x, m_earth.GetPos().y - 80), Vector2(0.3, 0.3)); //地球のHPのUIの初期化

	m_turret.InitTurretGraphicHandle();

	//もし、ステージ1を選んだらチュートリアルをセットする
	if (System::GetCurrentStage() == 1) {
		m_tutorial.InitTutorial();
		m_tutorial.SetSupportUIPosition(m_turret.GiveTurretPosition(), m_turret.GiveTurretDegree());

		SoundManager::PlayBGM(SoundManager::SoundID::Tutorial);
		SoundManager::SetBGMVolume(150);

		m_tutorial_meteorite = new Meteorite(0.0, 30.0, Meteorite::Type::Normal, m_earth.GetPos());
	}
}

StateBase* GameState::Loop() {
	if (System::GetCurrentStage() == 1 && m_tutorial.GetPhase() != TeachPhase::phaze_null_terminate && !m_tutorialSkip_flag) {
		m_system.BackGround_Show(); //背景描画

		m_earth.Update(); //地球の更新

		TurretOperate(true, &m_tutorial); //砲台の処理

		m_tutorial.TutorialManager();

		//もし、チュートリアルの進み具合が隕石を壊すところまできたら、隕石を3秒毎に生成。
		if (m_tutorial.GetPhase() == TeachPhase::phaze_teach_hit) {
			m_tutorial_meteorite->Update();
			m_tutorial_meteorite->Draw();

			if(m_create_meteorite_time > 0.0) m_create_meteorite_time -= Time::delta_time;
			else if(m_create_meteorite_time < 0.0){
				m_tutorial_meteorite = new Meteorite(double(90.0 * m_tutorial.GetHitSuccessNum()), 30.0, Meteorite::Type::Normal, m_earth.GetPos());
				m_create_meteorite_time = 0.0;
			}

			if (Collision::CircleAndCircle(m_earth.GetPos(), m_earth.GetBarrierRadius(), m_tutorial_meteorite->Position(), m_tutorial_meteorite->Radius())) {
				m_create_meteorite_time = 1.0;

				m_tutorial_meteorite->Destroy();
				if (m_tutorial_meteorite != nullptr) delete m_tutorial_meteorite;
			}

			for (auto ammo = m_turret.GiveAmmo().begin(); ammo != m_turret.GiveAmmo().end();) {
				if (Collision::CircleAndCircle(ammo->Position(), ammo->Radius(), m_tutorial_meteorite->Position(), m_tutorial_meteorite->Radius())) {
					ammo->DestroyAmmo();
					ammo = m_turret.GiveAmmo().erase(ammo);

					m_tutorial_meteorite->Destroy();
					if(m_tutorial_meteorite != nullptr) delete m_tutorial_meteorite;

					m_tutorial.SetHitSuccessNum();

					m_create_meteorite_time = 1.0;
					break;
				}
				else ammo++;
			}

			MeteoriteEffect::UpdateParticles();
			MeteoriteEffect::DrawParticles();
		}

		SetFontSize(40);
		DrawString(Window::GetSize().x - GetFontSize() * 18, Window::GetSize().y - GetFontSize(), "チュートリアルスキップ : ENTERキー", 0xffffff);
		SetFontSize(20);

		//チュートリアルスキップ
		if (m_turret.GiveInput().GetKeyDown(KEY_INPUT_RETURN)) {
			m_tutorialSkip_flag = true;

			SoundManager::SetBGMVolume(0, 2.0);
		}

		if(m_tutorial.GetPhase() == TeachPhase::phaze_null_terminate) SoundManager::SetBGMVolume(0, 2.0);
		return this;
	}

	//最初のカウントダウン
	if (m_count > 0) {
		m_system.BackGround_Show(); //背景描画

		m_earth.Update(); //地球の更新
		m_hp.Update(double(m_earth.GetHp()) / double(m_earth.GetMaxHp())); //地球のHPのUIの更新

		TurretOperate(false);

		DrawStringToHandle(Window::GetSize().x / 2 - 40, Window::GetSize().y / 2 - 75, std::to_string(int(m_count + 1)).c_str(), 0xffff00, m_count_font, 0x000000);

		m_count -= Time::delta_time;
		if (m_count <= 0) {
			m_count = 0;

			SoundManager::PlayBGM(static_cast<SoundManager::SoundID>(System::GetCurrentStage()));
			SoundManager::SetBGMVolume(80);
		}

		return this;
	}
	else {
		//この時点で地球のHPが0であればゲームオーバーとなる
		if (m_earth.GetHp() <= 0) {

			m_system.BackGround_Show(); //背景描画

			m_earth.Update(); //地球(破壊)の更新

			if (m_earth.IsDestroyed()) {
				int screen = MakeGraph(Window::GetSize().x, Window::GetSize().y); //リザルト画面で背景描画するための画面作成
				GetDrawScreenGraph(0, 0, Window::GetSize().x, Window::GetSize().y, screen); //↑を実際にコピー
				DrawBox(0, 0, Window::GetSize().x, Window::GetSize().y, 0x000000, TRUE); //フェードインするための疑似的な黒い画面
				return new ResultState(false, screen, 0.4);
			}

			SoundManager::SetBGMVolume(0, 0.5);

			return this;
		}

		m_system.Update(); //システムの更新

		m_time.Update((m_system.GetMaxLimitTime() - m_system.GetLimitTime()) / m_system.GetMaxLimitTime()); //時間のUIの更新

		std::vector<std::unique_ptr<Meteorite>>& meteorites = m_system.GetMeteorite(); //隕石の取得

		m_earth.Update(); //地球の更新
		m_hp.Update(double(m_earth.GetHp()) / double(m_earth.GetMaxHp())); //地球のHPのUIの更新

		for (auto meteoriteIt = meteorites.begin(); meteoriteIt != meteorites.end(); ) {
			//地球と隕石の当たり判定
			if (Collision::CircleAndCircle(m_earth.GetPos(), m_earth.GetBarrierRadius(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius())) {
				//隕石の数を減らすため、HPの位置を一時的に移動
				size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
				for (int i = index; i < m_hps.size() - 1; i++) m_hps[i].Set(m_hps[i + 1].GetPos());

				//地球に隕石が与えるダメージ分くらう
				m_earth.OnHit((*meteoriteIt)->GetDamage(), (*meteoriteIt)->Position());

				//隕石の消滅
				meteoriteIt = meteorites.erase(meteoriteIt);

				//隕石のHPの数を減らす
				m_hps.resize(meteorites.size());
			}
			else
			{
				//それぞれの隕石のHPのUIの位置を設定し直しする。また、それを描画。
				size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
				if (index == 0) {
					int a = 0;
				}
				m_hps[index].Set(Vector2((*meteoriteIt)->Position().x, (*meteoriteIt)->Position().y - (*meteoriteIt)->Radius() * 2));
				m_hps[index].Update(double((*meteoriteIt)->GetHp()) / double((*meteoriteIt)->GetMaxHp()));

				meteoriteIt++;
			}
		}

		for (auto meteoriteIt = meteorites.begin(); meteoriteIt != meteorites.end(); ) {
			//砲台と隕石の当たり判定
			if (Collision::CircleAndCircle(m_turret.GiveTurretPosition(), m_turret.GetTurretHitRadius(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius())) {
				m_turret.SetTurretBroken();

				size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
				for (int i = index; i < m_hps.size() - 1; i++) m_hps[i].Set(m_hps[i + 1].GetPos());
				//隕石の消滅
				meteoriteIt = meteorites.erase(meteoriteIt);

				//隕石のHPの数を減らす
				m_hps.resize(meteorites.size());
			}
			else
			{
				meteoriteIt++;
			}
		}

		TurretOperate(true);

		std::vector<Ammo>& ammos = m_turret.GiveAmmo(); //弾の取得

		for (auto ammo = ammos.begin(); ammo != ammos.end(); )
		{
			bool isCollision = false;

			for (auto meteoriteIt = meteorites.begin(); meteoriteIt != meteorites.end(); )
			{
				//弾と隕石の当たり判定
				if (Collision::CircleAndCircle((ammo)->Position(), (ammo)->Radius(), (*meteoriteIt)->Position(), (*meteoriteIt)->Radius()))
				{
					(*meteoriteIt)->TakeDamage();

					if ((*meteoriteIt)->GetHp() == 0) {
						//隕石の数を減らすため、HPの位置を一時的に移動
						size_t index = size_t(std::distance(meteorites.begin(), meteoriteIt));
						for (int i = index; i < m_hps.size() - 1; i++) m_hps[i].Set(m_hps[i + 1].GetPos());

						//隕石の消滅
						(*meteoriteIt)->Destroy();
						meteoriteIt = meteorites.erase(meteoriteIt);

						//隕石のHPの数を減らす
						m_hps.resize(meteorites.size());
					}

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

			if (!isCollision) ammo++;

		}

		//隕石を破壊した時のエフェクトの描画
		MeteoriteEffect::UpdateParticles();
		MeteoriteEffect::DrawParticles();


		//この時に制限時間が0秒になったらクリアとなる
		if (m_system.IsTimeUp()) {
			SoundManager::SetBGMVolume(0, 0.8);

			SetDrawBlendMode(DX_BLENDMODE_ALPHA, m_blackout_time);
			DrawBox(0, 0, Window::GetSize().x, Window::GetSize().y, 0xffffff, TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			m_blackout_time += 255 / 0.6 * Time::delta_time;
			if (m_blackout_time > 255) {
				m_system.MarkCurrentStageCleared();
				return new ResultState(true, NULL, 0.6);
			}
		}

		return this;
	}
}

void GameState::Exit() {
	MeteoriteEffect::ClearAll();

	if (m_tutorial_meteorite != nullptr) {
		delete m_tutorial_meteorite;
		m_tutorial_meteorite = nullptr;
	}
}