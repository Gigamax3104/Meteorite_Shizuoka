#include "../header/Tutorial.h"


Tutorial::Tutorial() :
	teach_phase(phaze_none), support_ui_left_move(0.0, 0.0),
	support_ui_right_move(0.0, 0.0), support_ui_left_move_draw_range(50.0),
	support_ui_move_left_handle(0), support_ui_move_right_handle(0),
	support_ui_right_move_draw_range(50.0), check_move_left_time(0.0), check_move_right_time(0.0),
	is_move_right_completed(false), is_move_left_completed(false), how_much_shoot_success(0),
	shoot_success_num(0), move_complete_seconds(1.0)
{}

void Tutorial::InitTutorial() {
	LoadSupportUI();
	SetTutorialPhaze(phaze_teach_move);
}

void Tutorial::LoadSupportUI() {
	support_ui_move_left_handle = LoadGraph("SupportUIMoveLeft.png");
	support_ui_move_right_handle = LoadGraph("SupportUIMoveRight.png");
}

void Tutorial::TutorialManager(Turret object) {
	switch (teach_phase) {
	case phaze_none:
		break;
	case phaze_teach_move:
		TeachMove();
		CheckMove();
		is_move_right_completed = CheckProgress(check_move_left_time, move_complete_seconds);
		is_move_left_completed = CheckProgress(check_move_right_time, move_complete_seconds);
		if (is_move_left_completed && is_move_right_completed) {
			SetTutorialPhaze(phaze_teach_shoot);
		}
		break;
	case phaze_teach_shoot:
		TeachShoot();
		CheckShoot(object);
		break;
	case phaze_teach_hit:
		TeachHit();
		break;
	case phaze_null_terminate:
		break;
	default:
		break;
	}
}

void Tutorial::SetTutorialPhaze(int whitch) {
	if (whitch > 0 || whitch > phaze_null_terminate) {
		return;
	}
	teach_phase = (TeachPhase)whitch;
}

void Tutorial::TeachMove() {

}

void Tutorial::TeachShoot() {

}

void Tutorial::TeachHit() {

}

void Tutorial::CheckMove() {
	if (CheckHitKey(KEY_INPUT_D)) {
		check_move_right_time += 1 * Time::delta_time;
	}
	else {
		check_move_right_time = 0;
	}
	if (CheckHitKey(KEY_INPUT_A)) {
		check_move_left_time += 1 * Time::delta_time;
	}
	else {
		check_move_left_time = 0;
	}
}

bool Tutorial::CheckShoot(Turret object) {
	recieve_is_turret_shoot_success = object.GetTurretShootSuccess();
	++how_much_shoot_success;
	object.SetTurretShootSuccessFlagDown();
	if (how_much_shoot_success >= shoot_success_num) {
		return true;
	}
	else {
		return false;
	}
}

bool Tutorial::CheckProgress(double target_value, double border) {
	if (target_value >= border) {
		return true;
	}
	else {
		return false;
	}
}

void Tutorial::SetSupportUIPosition(Vector2 turret_position, double turret_degree) {
	support_ui_left_move.x = turret_position.x + cos((-45.0 - turret_degree) / 180 * 3.141592) * support_ui_left_move_draw_range;
	support_ui_left_move.y = turret_position.y - cos((-45.0 + 90.0 - turret_degree) / 180 * 3.141592) * support_ui_left_move_draw_range;
	support_ui_right_move.x = turret_position.x + cos((45.0 - turret_degree) / 180 * 3.141592) * support_ui_right_move_draw_range;
	support_ui_right_move.y = turret_position.y - cos((45.0 + 90.0 - turret_degree) / 180 * 3.141592) * support_ui_right_move_draw_range;

}

void Tutorial::DrawUIMoveSupport(double turret_degree, Vector2 turret_position) {
	DrawRotaGraph2(support_ui_left_move.x, support_ui_left_move.y, (SUPPORT_UI_SIZE_X / 2), (SUPPORT_UI_SIZE_Y / 2), 1.0, (-turret_degree + 90) / 180 * 3.141592, support_ui_move_left_handle, TRUE, 0, 0);
	DrawRotaGraph2(support_ui_right_move.x, support_ui_right_move.y, (SUPPORT_UI_SIZE_X / 2), (SUPPORT_UI_SIZE_Y / 2), 1.0, (-turret_degree + 90) / 180 * 3.141592, support_ui_move_right_handle, TRUE, 0, 0);
	DrawFormatString(100, 100, 0xffffff, "%d", teach_phase);
}