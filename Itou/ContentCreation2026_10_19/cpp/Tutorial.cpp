#include "../header/Tutorial.h"


const char* TUTORIAL_MESSAGE[] = {
	"右への移動",//0
	"左への移動",
	"射撃",
	"隕石へ命中させるチュートリアル",
	"完了！",
	"左右移動のチュートリアル",//5
	"左右移動はAキーとDキーで行います",
	"Aキーで反時計回りに動きます",
	"Dキーで時計回りに動きます",
	"射撃のチュートリアル",
	"スペースキーで射撃できます",//10
	"再装填にかかる時間は3秒です",
	"撃破回数",
	"A、Dキーで移動し、スペースキーで隕石へ攻撃してください！",
	"弾は真っ直ぐ飛びます！"//14
};

Tutorial::Tutorial() :
	teach_phase(phaze_none), support_ui_left_move(0.0, 0.0),
	support_ui_right_move(0.0, 0.0), support_ui_left_move_draw_range(0.0),
	support_ui_move_left_handle(0), support_ui_move_right_handle(0),
	support_ui_right_move_draw_range(0.0), check_move_left_time(0.0), check_move_right_time(0.0),
	is_move_right_completed(false), is_move_left_completed(false), how_much_shoot_success_to_complete(0),
	shoot_success_num(0), move_complete_seconds(0.0), is_shoot_tutorial_completed(false),
	draw_width_move_left_message(0), draw_width_move_right_message(0),
	phaze_change_wait_progress_time(0.0), phaze_change_time(0.0), is_phaze_changing(false),
	draw_position_progress_message(0, 0), draw_width_move_message(0), draw_tutorial_teach_position(0, 0),
	draw_width_shoot_progress_message(0), draw_width_shoot_message(0), hit_success_num(0),
	how_much_hit_success_to_complete(0), draw_width_hit_progress_message(0)
{}

void Tutorial::InitTutorial() {
	InitupportUI();
	SetTutorialPhaze(phaze_teach_move);
	InitTutorialValue();
}

void Tutorial::InitupportUI() {
	support_ui_left_move_draw_range = 50.0;
	support_ui_right_move_draw_range = 50.0;
	support_ui_move_left_handle = LoadGraph("SupportUIMoveLeft.png");
	support_ui_move_right_handle = LoadGraph("SupportUIMoveRight.png");
}

void Tutorial::TutorialManager() {
	switch (teach_phase) {
	case phaze_none:
		break;
	case phaze_teach_move:
		TeachMove();
		CheckMove();

		is_move_left_completed = CheckProgress(check_move_left_time, move_complete_seconds);
		is_move_right_completed = CheckProgress(check_move_right_time, move_complete_seconds);

		if (is_move_left_completed && is_move_right_completed) {
			SetTutorialPhaze(phaze_teach_shoot);
		}

		ShowMoveProgress();
		break;
	case phaze_teach_shoot:
		TeachShoot();

		is_shoot_tutorial_completed = CheckProgress(shoot_success_num, how_much_shoot_success_to_complete);
		if (is_shoot_tutorial_completed) SetTutorialPhaze(phaze_teach_hit);

		ShowShootProgress();
		break;
	case phaze_teach_hit:
		TeachHit();

		ShowHitProgress();
		is_hit_tutorial_completed = CheckProgress(hit_success_num, how_much_hit_success_to_complete);
		if (is_hit_tutorial_completed) SetTutorialPhaze(phaze_null_terminate);
		break;
	case phaze_null_terminate:
		break;
	default:
		break;
	}

}

void Tutorial::SetTutorialPhaze(int whitch) {
	if (whitch <= 0 || whitch > phaze_null_terminate) {
		return;
	}
	is_phaze_changing = true;
	if (is_phaze_changing) {
		phaze_change_wait_progress_time += Time::delta_time;
	}
	if (is_phaze_changing && (phaze_change_wait_progress_time >= phaze_change_time)) {
		teach_phase = (TeachPhase)whitch;
		is_phaze_changing = false;
		phaze_change_wait_progress_time = 0;
	}
}

void Tutorial::TeachMove() {
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 0, 0xffffff, "%s", TUTORIAL_MESSAGE[5]);
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 1, 0xffffff, "%s", TUTORIAL_MESSAGE[6]);
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 2, 0xffffff, "%s", TUTORIAL_MESSAGE[7]);
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 3, 0xffffff, "%s", TUTORIAL_MESSAGE[8]);
}

void Tutorial::TeachShoot() {
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 0, 0xffffff, "%s", TUTORIAL_MESSAGE[9]);
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 1, 0xffffff, "%s", TUTORIAL_MESSAGE[10]);
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 2, 0xffffff, "%s", TUTORIAL_MESSAGE[11]);
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 3, 0xffffff, "%s", TUTORIAL_MESSAGE[14]);
}

void Tutorial::TeachHit() {
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 0, 0xffffff, "%s", TUTORIAL_MESSAGE[3]);
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 1, 0xffffff, "%s", TUTORIAL_MESSAGE[13]);
	DrawFormatString(draw_tutorial_teach_position.x, draw_tutorial_teach_position.y + GetFontSize() * 2, 0xffffff, "%s", TUTORIAL_MESSAGE[14]);
}

void Tutorial::CheckMove() {
	if (!is_move_right_completed) {
		if (CheckHitKey(KEY_INPUT_D)) {
			check_move_right_time += 1 * Time::delta_time;
		}
		else {
			check_move_right_time = 0;
		}
	}
	if (!is_move_left_completed) {
		if (CheckHitKey(KEY_INPUT_A)) {
			check_move_left_time += 1 * Time::delta_time;
		}
		else {
			check_move_left_time = 0;
		}
	}

}


void Tutorial::SetShootSuccessNum() { ++shoot_success_num; }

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
}



void Tutorial::ShowMoveProgress() {
	//何のチュートリアルを行っているか、表示する
	DrawFormatString(draw_position_progress_message.x, draw_position_progress_message.y, 0xffffff, "%s", TUTORIAL_MESSAGE[5]);
	if (is_move_left_completed && is_move_right_completed) {
		draw_width_move_message = GetDrawFormatStringWidth("%s", TUTORIAL_MESSAGE[5]);
		DrawFormatString(draw_position_progress_message.x + draw_width_move_message + GetFontSize(), draw_position_progress_message.y, 0xffffff, "%s", TUTORIAL_MESSAGE[4]);
	}

	//右移動のチュートリアルの進捗を確認する
	DrawFormatString(draw_position_progress_message.x, draw_position_progress_message.y + GetFontSize(), 0xffffff, "%s", TUTORIAL_MESSAGE[0]);
	draw_width_move_right_message = GetDrawFormatStringWidth("%s", TUTORIAL_MESSAGE[0]);
	if (is_move_right_completed) {
		DrawFormatString(draw_position_progress_message.x + draw_width_move_right_message + GetFontSize(), draw_position_progress_message.y + GetFontSize(), 0xffffff, "%s", TUTORIAL_MESSAGE[4]);
	}
	else {
		DrawFormatString(draw_position_progress_message.x + draw_width_move_right_message + GetFontSize(), draw_position_progress_message.y + GetFontSize(), 0xffffff, "%.1f s / %d s", check_move_right_time, move_complete_seconds);
	}

	//左移動のチュートリアルの進捗を確認する
	DrawFormatString(draw_position_progress_message.x, draw_position_progress_message.y + GetFontSize() * 2, 0xffffff, "%s", TUTORIAL_MESSAGE[1]);
	draw_width_move_left_message = GetDrawFormatStringWidth("%s", TUTORIAL_MESSAGE[0]);
	if (is_move_left_completed) {
		DrawFormatString(draw_position_progress_message.x + draw_width_move_left_message + GetFontSize(), draw_position_progress_message.y + GetFontSize() * 2, 0xffffff, "%s", TUTORIAL_MESSAGE[4]);
	}
	else {
		DrawFormatString(draw_position_progress_message.x + draw_width_move_left_message + GetFontSize(), draw_position_progress_message.y + GetFontSize() * 2, 0xffffff, "%.1f s / %d s", check_move_left_time, move_complete_seconds);
	}
}

void Tutorial::InitTutorialValue() {
	check_move_left_time = 0.0;
	check_move_right_time = 0.0;
	is_move_right_completed = false;
	is_move_left_completed = false;
	how_much_shoot_success_to_complete = 3;
	shoot_success_num = 0;
	move_complete_seconds = 1.0;
	is_shoot_tutorial_completed = false;
	phaze_change_wait_progress_time = 0.0;
	phaze_change_time = 2.0;
	is_phaze_changing = false;
	draw_position_progress_message = Vector2(150, 185);
	how_much_hit_success_to_complete = 4;
	hit_success_num = 0;
	draw_tutorial_teach_position = Vector2(150, 450);
	is_hit_tutorial_completed = false;
}

void Tutorial::ShowShootProgress() {
	DrawFormatString(draw_position_progress_message.x, draw_position_progress_message.y, 0xffffff, "%s", TUTORIAL_MESSAGE[9]);
	if (is_shoot_tutorial_completed) {
		draw_width_shoot_message = GetDrawFormatStringWidth("%s", TUTORIAL_MESSAGE[9]);
		DrawFormatString(draw_position_progress_message.x + draw_width_shoot_message + GetFontSize(), draw_position_progress_message.y, 0xffffff, "%s", TUTORIAL_MESSAGE[4]);
	}
	DrawFormatString(draw_position_progress_message.x, draw_position_progress_message.y + GetFontSize(), 0xffffff, "%s", TUTORIAL_MESSAGE[2]);
	draw_width_shoot_progress_message = GetDrawFormatStringWidth("%s", TUTORIAL_MESSAGE[2]);
	if (is_shoot_tutorial_completed) {
		DrawFormatString(draw_position_progress_message.x + draw_width_shoot_progress_message + GetFontSize(), draw_position_progress_message.y + GetFontSize(), 0xffffff, "%s", TUTORIAL_MESSAGE[4]);
	}
	else {
		DrawFormatString(draw_position_progress_message.x + draw_width_shoot_progress_message + GetFontSize(), draw_position_progress_message.y + GetFontSize(), 0xffffff, "%d 回 / %d 回", shoot_success_num, how_much_shoot_success_to_complete);
	}
}

void Tutorial::ShowHitProgress() {
	//何のチュートリアルを行っているか表示する
	DrawFormatString(draw_position_progress_message.x, draw_position_progress_message.y, 0xffffff, "%s", TUTORIAL_MESSAGE[3]);
	if (is_hit_tutorial_completed) {
		draw_width_hit_message = GetDrawFormatStringWidth("%s", TUTORIAL_MESSAGE[3]);
		DrawFormatString(draw_position_progress_message.x + draw_width_hit_message, draw_position_progress_message.y, 0xffffff, "%s", TUTORIAL_MESSAGE[4]);
	}

	//命中のチュートリアルの進捗を表示する
	DrawFormatString(draw_position_progress_message.x, draw_position_progress_message.y + GetFontSize(), 0xffffff, "%s", TUTORIAL_MESSAGE[12]);
	draw_width_hit_progress_message = GetDrawFormatStringWidth("%s", TUTORIAL_MESSAGE[12]);
	if (is_hit_tutorial_completed) {
		DrawFormatString(draw_position_progress_message.x + draw_width_hit_progress_message + GetFontSize(), draw_position_progress_message.y + GetFontSize(), 0xffffff, "%s", TUTORIAL_MESSAGE[4]);
	}
	else {
		DrawFormatString(draw_position_progress_message.x + draw_width_hit_progress_message + GetFontSize(), draw_position_progress_message.y + GetFontSize(), 0xffffff, "%d 回 / %d 回", hit_success_num, how_much_hit_success_to_complete);
	}
}


//発射回数を進める
void Tutorial::SetHitSuccessNum() { ++hit_success_num; }