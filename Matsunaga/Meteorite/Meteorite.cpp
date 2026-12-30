#include "DxLib.h"
#include "Meteorite.h"
#include	"../SoundManager/SoundManager.h"
#include "../../Iwasaki/Time/Time.h"
#include "Effect/MeteoriteEffect.h"
#include <vector>

int Meteorite::baseModelHandle = -1;
void Meteorite::LoadModel()
{
	if (baseModelHandle == -1)
	{
		baseModelHandle = MV1LoadModel("Matsunaga/Meteorite/Meteorite.mv1");
	}
}
void Meteorite::DeleteBaseModel()
{
	if (baseModelHandle != -1)
	{
		MV1DeleteModel(baseModelHandle);
		baseModelHandle = -1;

	}
}

Meteorite::Meteorite(double angle, int radius, Type type, Vector2 earthPosition, int hp)
{
	this->angleFromEarth = angle;
	this->radius = radius;
	this->type = type;
	
	if (hp == -1)
	{
		switch (type)
		{
		case Type::Hard:
			speed = 60;
			this->hp = 3;
			break;
		case Type::Normal:
			speed = 60;
			this->hp = 1;
			break;
		case Type::Fast:
			speed = 80;
			this->hp = 1;
			break;
		}
	}

	maxHp = this->hp;

	double angleRadian = angleFromEarth * (DX_PI / 180.0);
	position.x = earthPosition.x + std::cos(angleRadian) * 700;
	position.y = earthPosition.y + std::sin(angleRadian) * 700;

	Vector2 distance = earthPosition - position;
	direction = distance.Normalized();

	// 縺ｾ縺壹Δ繝・Ν縺ｮ隱ｭ縺ｿ霎ｼ縺ｿ縺ｨ隍・｣ｽ繧定｡後≧
	if (baseModelHandle == -1)
	{
		LoadModel();
	}

	// 逅・ｽ捺緒逕ｻ縺ｮ濶ｲ(繝・ヰ繝・げ逕ｨ)
	switch (this->type)
	{
	case Hard:
		sphereColor = 0xff0000;
		break;
	case Normal:
		sphereColor = 0xff5500;
		break;
	case Fast:
		sphereColor = 0x0000ff;
	}
	if (baseModelHandle != -1)
	{
		modelHandle = MV1DuplicateModel(baseModelHandle);
		double scale = radius * 0.01f;
		MV1SetScale(modelHandle, VGet(scale, scale, scale));

		// 繝｢繝・Ν隍・｣ｽ蠕後↓蝗櫁ｻ｢繧定ｨ育ｮ励・驕ｩ逕ｨ縺吶ｋ
		double dx = earthPosition.x - position.x;
		double dy = earthPosition.y - position.y;

		double offset = -90.0f;

		rotation.z = atan2f(dx, dy) + (offset * (DX_PI / 180.0f));

		// 繝｢繝・Ν縺ｮ蝗櫁ｻ｢繧定ｨｭ螳・
		MV1SetRotationXYZ(modelHandle, VGet(0.0f, 0.0f, rotation.z));
	}
}

Meteorite::~Meteorite()
{
	// 隍・｣ｽ縺励◆蛟倶ｽ鍋畑繝｢繝・Ν縺ｮ隗｣謾ｾ
	if (modelHandle != -1)
	{
		MV1DeleteModel(modelHandle);
		modelHandle = -1;
	}
}



void Meteorite::Update()
{
	//遘ｻ蜍募・逅・
	position += direction * speed * Time::delta_time;

	// 蝗櫁ｻ｢騾溷ｺｦ
	double spinSpeed = 90 * DX_PI / 180.0f;
	rotation.x += spinSpeed * Time::delta_time;

	// 2ﾏ繧定ｶ・∴縺溘ｉ謌ｻ縺・
	if (rotation.x > DX_TWO_PI)
	{
		rotation.x -= DX_TWO_PI;
	}
	MV1SetRotationXYZ(modelHandle, VGet(rotation.x, 0.0f, rotation.z));
}

void Meteorite::Draw()
{
	Vector3 drawPos3D = Convert2DTo3DSimple(position);

	if (modelHandle != -1)
	{
		DrawSphere3D(VGet(drawPos3D.x, drawPos3D.y, drawPos3D.z), radius, 16, sphereColor, GetColor(0, 0, 0), true);

		// 繝｢繝・Ν縺ｮ繝昴Μ繧ｴ繝ｳ謨ｰ繧貞叙蠕暦ｼ・縺ｪ繧臥ｩｺ縺ｮ繝・・繧ｿ・・
		int meshNum = MV1GetMeshNum(modelHandle);

		// 繝昴Μ繧ｴ繝ｳ縺ｮ陬剰｡ｨ繧堤┌隕悶＠縺ｦ荳｡髱｢謠冗判縺ｫ縺吶ｋ・郁｣剰ｿ斐▲縺ｦ隕九∴縺ｪ縺・樟雎｡縺ｮ蟇ｾ遲厄ｼ・
		for (int i = 0; i < meshNum; i++)
		{
			MV1SetMeshBackCulling(modelHandle, i, DX_CULLING_NONE);
		}

		// 荳埼乗・蠎ｦ繧貞ｼｷ蛻ｶ逧・↓100%縺ｫ縺吶ｋ・磯乗・險ｭ螳壹↓縺ｪ縺｣縺ｦ縺・ｋ迴ｾ雎｡縺ｮ蟇ｾ遲厄ｼ・
		MV1SetOpacityRate(modelHandle, 1.0f);

		// 繝ｩ繧､繝・ぅ繝ｳ繧ｰ繧貞・縺｣縺ｦ逵溘▲鮟偵↓縺ｪ繧九・繧帝亟縺・
		SetUseLighting(FALSE);

		MV1SetPosition(modelHandle, VGet(drawPos3D.x, drawPos3D.y, drawPos3D.z));
		MV1DrawModel(modelHandle);

		SetUseLighting(TRUE);

		// 逕ｻ髱｢蟾ｦ荳翫↓繝・ヰ繝・げ諠・ｱ繧定｡ｨ遉ｺ
		//DrawFormatString(10, 10, GetColor(255, 255, 255), "MeshNum: %d / Pos: %.1f, %.1f, %.1f", meshNum, drawPos3D.x, drawPos3D.y, drawPos3D.z);
	}
}

int Meteorite::GetDamage() const
{
	return attackDamage;
}

void Meteorite::TakeDamage(int value)
{
	hp -= value;
	if (hp <= 0)
	{
		hp = 0;
	}
	else {
		SoundManager::PlaySE(SoundManager::SoundID::MeteoriteDamage);
	}
}

void Meteorite::Destroy()
{
	Vector3 drawPos3D = Convert2DTo3DSimple(position);
	MeteoriteEffect::SpawnMeteoriteExplosion(drawPos3D, type);

	SoundManager::PlaySE(SoundManager::SoundID::MeteoriteDestroy);
}
