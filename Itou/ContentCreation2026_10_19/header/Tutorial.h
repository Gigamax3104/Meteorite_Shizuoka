#pragma once

#include "../../../Iwasaki/Time/Time.h"

#include "../../../Matsunaga/Vector/Vector.h"

#include <cmath>
#include "Dxlib.h"

const int SUPPORT_UI_SIZE_X = 40;
const int SUPPORT_UI_SIZE_Y = 40;

enum TeachPhase {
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
	bool is_shoot_tutorial_completed;//射撃のチュートリアルが完了したかを確認するフラグ
	bool is_phaze_changing;//チュートリアルのフェーズ変更を行うか、管理するフラグ
	bool is_hit_tutorial_completed;//命中のチュートリアルが完了したか管理するフラグ
	int how_much_shoot_success_to_complete;//何回射撃に成功すれば良いのか、決定する変数
	int shoot_success_num;//何回射撃に成功したか、数える変数
	int move_complete_seconds;//合計何秒移動すれば良いのか、決定する変数
	int hit_success_num;//命中に成功した回数をカウント、加算形式で行う
	int how_much_hit_success_to_complete;//何回命中に成功すれば良いのか、決定する変数
	int draw_width_move_left_message;//左移動のチュートリアルの進捗を確認するUIの一部の長さ
	int draw_width_move_right_message;//右移動のチュートリアルの進捗を確認するUIの一部の長さ
	int draw_width_move_message;//左右移動のチュートリアルを行っていることを表示するUIの長さ
	int draw_width_shoot_progress_message;//射撃のチュートリアルの進捗を表示するUIの一部の長さ
	int draw_width_shoot_message;//射撃のチュートリアルを行っていることを表示するUIの長さ
	int draw_width_hit_message;//命中のチュートリアルを行っていることを表示するUIの長さ
	int draw_width_hit_progress_message;//何回命中させたのか進捗を表示するUIの一部の長さ

	int support_ui_move_left_handle;//左移動の補助UIの画像描画ハンドル
	int support_ui_move_right_handle;//右移動の補助UIの画像描画ハンドル

	Vector2 support_ui_left_move;//左移動の補助UIの座標
	Vector2 support_ui_right_move;//右移動の補助Uiの座標
	Vector2 draw_position_progress_message;//チュートリアルの進捗を表記する座標
	Vector2 draw_tutorial_teach_position;//チュートリアルの操作説明を表示する座標

	double check_move_left_time;//左移動が連続何秒間行われたか保存する変数
	double check_move_right_time;//右移動が連続何秒間行われたか保存する変数
	double phaze_change_wait_progress_time;//チュートリアルのフェーズ変更の待機時間を計測する変数
	double phaze_change_time;//何秒でチュートリアルのフェーズ変更を行うか、決定する変数
	double support_ui_left_move_draw_range;//タレットの座標から、左移動の補助UIをどれだけの距離で描画するか決定する変数
	double support_ui_right_move_draw_range;//タレットの座標から、右移動の補助UIをどれだけの距離で描画するか決定する変数
public:
	Tutorial();
	void InitTutorial();//チュートリアル全体を初期化
	void InitupportUI();//移動方向の表示
	void TutorialManager();//チュートリアルのマネージャー
	void SetTutorialPhaze(int whitch);//チュートリアルのフェーズを初期化
	void TeachMove();//移動を説明する
	void TeachShoot();//射撃を説明する
	void TeachHit();//移動、射撃、命中までの流れを説明する

	void SetShootSuccessNum();//射撃成功回数を加算するセッター

	void CheckMove();//移動ができているか確認する

	bool CheckProgress(double target_value, double border);//指定秒数を超過しているかチェックする

	void SetSupportUIPosition(Vector2 turret_position, double turret_degree);//プレイヤーの移動方向を示すUIの位置を決定する

	void DrawUIMoveSupport(double turret_degree, Vector2 turret_position);//プレイヤーの移動方向を示すUIを描画する

	void ShowMoveProgress();//左右移動に関係する進捗の表示
	void InitTutorialValue();//チュートリアルに使う変数全てを初期化する
	void ShowShootProgress();//射撃に関する進捗の表示
	void ShowHitProgress();//命中に関する進捗の表示
	void SetHitSuccessNum();//命中数をカウントするセッター

	int GetHitSuccessNum() const { return hit_success_num; }

	TeachPhase GetPhase() const { return teach_phase; } //フェーズの取得
};
