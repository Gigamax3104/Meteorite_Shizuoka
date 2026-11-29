#include "DxLib.h"
#include "Meteorite.h"
#include "../../Iwasaki/Time/Time.h"
#include "Effect/MeteoriteEffect.h"

#include <vector>

Meteorite::Meteorite(Vector2 pos, double speed, int radius, Vector2 earthPosition)
{
	position = pos;
	this->speed = speed;
	this->radius = radius;
	Vector2 distance = earthPosition - position;
	direction = distance.Normalized();
}

Meteorite::~Meteorite()
{
	
}
void Meteorite::Update()
{
	//移動処理
	position += direction * speed * Time::delta_time;
}

void Meteorite::Draw()
{
	Vector3 drawPos3D = Convert2DTo3D(position);
	//DrawCircle(position.x, position.y, radius, 0xff0000, true);
	DrawSphere3D(VGet(drawPos3D.x, drawPos3D.y, drawPos3D.z), radius, 16, GetColor(255, 0, 0), GetColor(50, 0, 0), true);
}

int Meteorite::GetDamage() const
{
	return attackDamage;
}

void Meteorite::Destroy()
{
	Vector3 drawPos3D = Convert2DTo3D(position);
	MEffect::SpawnMeteorExplosion(drawPos3D);
}
