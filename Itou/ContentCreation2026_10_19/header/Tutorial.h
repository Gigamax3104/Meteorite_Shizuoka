#pragma once

#include "../../../Matsunaga/Vector/Vector.h"
#include "Turret.h"
#include <cmath>
#include "Dxlib.h"
#include	"../../../Iwasaki/Time/Time.h"

const int SUPPORT_UI_SIZE_X = 40;
const int SUPPORT_UI_SIZE_Y = 40;

enum TeachPhase{
	phaze_none,
	phaze_teach_move,
	phaze_teach_shoot,
	phaze_teach_hit,
	phaze_null_terminate//境界チェックの為のフェーズ、必ずこれが終端であるようにすること
};

class Tutorial {
private:
	TeachPhase teach_phase;
	bool is_move_right_completed;//右移動のチュートリアルが完了したか管理するフラグ
	bool is_move_left_completed;//左移動のチュートリアルが完了したか管理するフラグ
	bool recieve_is_turret_shoot_success;//タレットが射撃成功したか受け取るフラグ
	
	double support_ui_left_move_draw_range;//タレットの座標から、左移動の補助UIをどれだけの距離で描画するか決定する変数
	double support_ui_right_move_draw_range;//タレットの座標から、右移動の補助UIをどれだけの距離で描画するか決定する変数

	int support_ui_move_left_handle;//左移動の補助UIの画像描画ハンドル
	int support_ui_move_right_handle;//右移動の補助UIの画像描画ハンドル
	int how_much_shoot_success;//何回射撃に成功したか、数える変数
	int shoot_success_num;//何回射撃に成功すれば良いのか、決定する変数
	int move_complete_seconds;//合計何秒移動すれば良いのか、決定する変数

	Vector2 support_ui_left_move;//左移動の補助UIの座標
	Vector2 support_ui_right_move;//右移動の補助Uiの座標

	double check_move_left_time;
	double check_move_right_time;
public:
	Tutorial();
	void InitTutorial();//チュートリアル全体を初期化
	void LoadSupportUI();//移動方向の表示
	void TutorialManager(Turret object);//チュートリアルのマネージャー
	void SetTutorialPhaze(int whitch);//チュートリアルのフェーズを初期化
	void TeachMove();//移動を説明する
	void TeachShoot();//射撃を説明する
	void TeachHit();//移動、射撃、命中までの流れを説明する

	void CheckMove();//移動ができているか確認する

	bool CheckShoot(Turret object);//射撃に成功しているか確認する

	bool CheckProgress(double target_value,double border);//指定秒数を超過しているかチェックする

	void SetSupportUIPosition(Vector2 turret_position,double turret_degree);//プレイヤーの移動方向を示すUIの位置を決定する

	void DrawUIMoveSupport(double turret_degree,Vector2 turret_position);//プレイヤーの移動方向を示すUIを描画する
	void 
};
