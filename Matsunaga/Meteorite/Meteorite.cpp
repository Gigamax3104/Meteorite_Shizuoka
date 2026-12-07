#include "DxLib.h"
#include "Meteorite.h"
#include "../../Iwasaki/Time/Time.h"
#include "Effect/MeteoriteEffect.h"
#include "../Matrix/Matrix.h"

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

Meteorite::Meteorite(double angle, int radius, Vector2 earthPosition, SpeedType type, int hp)
{
	this->angleFromEarth = angle;
	this->radius = radius;
	this->type = type;
	this->hp = hp;
	maxHp = hp;
	speed = (type * 1.5) * 5;

	double angleRadian = angleFromEarth * (DX_PI / 180.0);
	position2d.x = earthPosition.x + std::cos(angleRadian) * 300;
	position2d.y = earthPosition.y + std::sin(angleRadian) * 300;

	Vector2 distance = earthPosition - position2d;
	direction = distance.Normalized();

	// モデルの読み込みと複製
	if (baseModelHandle == -1)
	{
		LoadModel();
	}

	if (baseModelHandle != -1)
	{
		modelHandle = MV1DuplicateModel(baseModelHandle);
	}

	// Transform に初期のスケール・回転・座標を設定
	float scale = static_cast<float>(radius * 0.01f);
	transform.scale = Vector3(scale, scale, scale);

	double dx = earthPosition.x - position2d.x;
	double dy = earthPosition.y - position2d.y;
	double offset = -90.0f;
	float rotZ = static_cast<float>(atan2f(dx, dy) + (offset * (DX_PI / 180.0f)));
	transform.rotation = Vector3(0.0f, 0.0f, rotZ);

	transform.position = Convert2DTo3DSimple(position2d);
}

Meteorite::~Meteorite()
{
	if (modelHandle != -1)
	{
		MV1DeleteModel(modelHandle);
		modelHandle = -1;
	}
}

void Meteorite::Update()
{
	// 2D上の移動処理
	position2d += direction * speed * Time::delta_time;

	// 3D座標を Transform に同期
	transform.position = Convert2DTo3DSimple(position2d);

	// 回転速度
	float spinSpeed = static_cast<float>(90.0 * DX_PI / 180.0);
	transform.rotation.x += spinSpeed * Time::delta_time;

	// 2πを超えたら戻す
	if (transform.rotation.x > DX_TWO_PI)
	{
		transform.rotation.x -= static_cast<float>(DX_TWO_PI);
	}
}

void Meteorite::Draw()
{
	if (modelHandle != -1)
	{
		// Transform からワールド座標を取得してデバッグ球を描画
		Vector3 worldPos = transform.GetWorldPosition();
		DrawSphere3D(VGet(worldPos.x, worldPos.y, worldPos.z), radius, 16, GetColor(255, 0, 0), GetColor(50, 0, 0), true);

		int meshNum = MV1GetMeshNum(modelHandle);
		for (int i = 0; i < meshNum; i++)
		{
			MV1SetMeshBackCulling(modelHandle, i, DX_CULLING_NONE);
		}

		MV1SetOpacityRate(modelHandle, 1.0f);
		SetUseLighting(FALSE);

		// スケール・回転・移動をまとめた行列をモデルに一括適用
		MV1SetMatrix(modelHandle, transform.GetWorldMatrix().ToDxLib());
		MV1DrawModel(modelHandle);

		SetUseLighting(TRUE);
	}
}

int Meteorite::GetDamage() const
{
	return attackDamage;
}

void Meteorite::Destroy()
{
	// エフェクト発生位置も Transform から取得可能
	MeteoriteEffect::SpawnMeteoriteExplosion(transform.GetWorldPosition(), 1, type);
}
