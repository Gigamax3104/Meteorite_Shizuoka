#include "DxLib.h"
#include "Meteorite.h"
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
			speed = 55;
			this->hp = 3;
			break;
		case Type::Normal:
			speed = 55;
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

	// まずモデルの読み込みと複製を行う
	if (baseModelHandle == -1)
	{
		LoadModel();
	}

	// 球体描画の色(デバッグ用)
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

		// モデル複製後に回転を計算・適用する
		double dx = earthPosition.x - position.x;
		double dy = earthPosition.y - position.y;

		double offset = -90.0f;

		rotation.z = atan2f(dx, dy) + (offset * (DX_PI / 180.0f));

		// モデルの回転を設定
		MV1SetRotationXYZ(modelHandle, VGet(0.0f, 0.0f, rotation.z));
	}
}

Meteorite::~Meteorite()
{
	// 複製した個体用モデルの解放
	if (modelHandle != -1)
	{
		MV1DeleteModel(modelHandle);
		modelHandle = -1;
	}
}



void Meteorite::Update()
{
	//移動処理
	position += direction * speed * Time::delta_time;

	// 回転速度
	double spinSpeed = 90 * DX_PI / 180.0f;
	rotation.x += spinSpeed * Time::delta_time;

	// 2πを超えたら戻す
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

		// モデルのポリゴン数を取得（0なら空のデータ）
		int meshNum = MV1GetMeshNum(modelHandle);

		// ポリゴンの裏表を無視して両面描画にする（裏返って見えない現象の対策）
		for (int i = 0; i < meshNum; i++)
		{
			MV1SetMeshBackCulling(modelHandle, i, DX_CULLING_NONE);
		}

		// 不透明度を強制的に100%にする（透明設定になっている現象の対策）
		MV1SetOpacityRate(modelHandle, 1.0f);

		// ライティングを切って真っ黒になるのを防ぐ
		SetUseLighting(FALSE);

		MV1SetPosition(modelHandle, VGet(drawPos3D.x, drawPos3D.y, drawPos3D.z));
		MV1DrawModel(modelHandle);

		SetUseLighting(TRUE);

		// 画面左上にデバッグ情報を表示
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
	if (hp < 0)
	{
		hp = 0;
	}
}

void Meteorite::Destroy()
{
	Vector3 drawPos3D = Convert2DTo3DSimple(position);
	MeteoriteEffect::SpawnMeteoriteExplosion(drawPos3D, type);
}
