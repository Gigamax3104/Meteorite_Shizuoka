#include "../header/Ammo.h"
#include "../header/Turret.h"
#include	"../../../Iwasaki/Time/Time.h"
#include	"../../../Iwasaki/Window.h"
#include <cmath>
#include "Dxlib.h"
//クラス名、関数名はアッパーキャメルケース、変数名はローワースネークケース、ただし、グローバル変数はアッパースネークケース
//弾に関するクラス定義

/////////////////////////////////////////////////////////////////////
//コンストラクタ
Ammo::Ammo() : position_(0.0, 0.0), degree_(0.0), flag_(true),
last_summon_ammo_id_(0), speed_(1.0), summon_span_(14.0), radius_(10.0) ,ammo_graphic_handle(0){}

Ammo::Ammo(Vector2 position, double degree) : position_(position), degree_(degree), flag_(true),
last_summon_ammo_id_(0), speed_(100.0), summon_span_(14.0), radius_(10.0),ammo_graphic_handle(0) {}
/////////////////////////////////////////////////////////////////////

//弾の座標を更新する
void Ammo::SetAmmoPosition() {
	if (flag_) {
		double v1 = cos(degree_ / 180 * 3.141592) * speed_ * Time::delta_time;
		double v2 = sin(degree_ / 180 * 3.141592) * speed_ * Time::delta_time;
		position_.x += v1;
		position_.y -= v2;
	}
}

//void Ammo::RenderAmmo() {
//	//弾の描画
//	if (flag_) DrawCircle(position_.x, position_.y, radius_, 0x0000ff, true);
//}

void Ammo::GiveAmmoInfo(double* x, double* y, double* radius, bool* flag) {
	*x = position_.x;
	*y = position_.y;
	*radius = radius_;
	*flag = flag_;
}

void Ammo::GiveAmmoInfo(Vector2* position, double* radius, bool* flag) {
	*position = position_;
	*radius = radius_;
	*flag = flag_;
}

void Ammo::AmmoAreaDestroy() {
	if (position_.x < 0 || position_.x > Window::GetSize().x
		|| position_.y < 0 || position_.y > Window::GetSize().y) {
		flag_ = false;
	}
}

void Ammo::InitAmmoGraphicHandle() {
	ammo_graphic_handle = LoadGraph("Ammo.png");
}

void Ammo::RenderAmmo() {
	DrawRotaGraph(position_.x, position_.y, 0.2, (-degree_ + 90) / 180 * 3.141592, ammo_graphic_handle, TRUE, FALSE);
}