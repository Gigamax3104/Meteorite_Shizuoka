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

Meteorite::Meteorite(Vector2 pos, double speed, int radius, Vector2 earthPosition)
{
	position = pos;
	this->speed = speed;
	this->radius = radius;
	Vector2 distance = earthPosition - position;
	direction = distance.Normalized();

	// 1. まずモデルの読み込みと複製を行う
	if (baseModelHandle == -1)
	{
		LoadModel();
	}

	if (baseModelHandle != -1)
	{
		modelHandle = MV1DuplicateModel(baseModelHandle);
		double scale = radius * 0.01f;
		MV1SetScale(modelHandle, VGet(scale, scale, scale));

		// 2. モデル複製後に回転を計算・適用する
		double dx = earthPosition.x - position.x;
		double dy = earthPosition.y - position.y;

		double offset = -90.0f;

		angle.z = atan2f(dx, dy) + (offset * (DX_PI / 180.0f));

		// モデルの回転を設定（Z軸回転）
		MV1SetRotationXYZ(modelHandle, VGet(0.0f, 0.0f, angle.z));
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

	// 回転速度（例：1秒間に180度 = DX_PI_F ラジアン回転させる場合）
	double spinSpeed = 90 * DX_PI / 180.0f;
	angle.x += spinSpeed * Time::delta_time;

	// 2πを超えたら戻す（オーバーフロー防止）
	if (angle.x > DX_TWO_PI)
	{
		angle.x -= DX_TWO_PI;
	}
	MV1SetRotationXYZ(modelHandle, VGet(angle.x, 0.0f, angle.z));
}

void Meteorite::Draw()
{
	Vector3 drawPos3D = Convert2DTo3DSimple(position);

	if (modelHandle != -1)
	{
		// ① まず元の位置に赤い球体を出して、座標が画面内にあるか再確認
		DrawSphere3D(VGet(drawPos3D.x, drawPos3D.y, drawPos3D.z), radius, 16, GetColor(255, 0, 0), GetColor(50, 0, 0), true);

		// ② モデルのポリゴン数を取得（0なら空のデータ）
		int meshNum = MV1GetMeshNum(modelHandle);

		// ③ ポリゴンの裏表を無視して両面描画にする（裏返って見えない現象の対策）
		for (int i = 0; i < meshNum; i++)
		{
			MV1SetMeshBackCulling(modelHandle, i, DX_CULLING_NONE);
		}

		// ④ 不透明度を強制的に100%にする（透明設定になっている現象の対策）
		MV1SetOpacityRate(modelHandle, 1.0f);

		// ⑤ ライティングを切って真っ黒になるのを防ぐ
		SetUseLighting(FALSE);

		MV1SetPosition(modelHandle, VGet(drawPos3D.x, drawPos3D.y, drawPos3D.z));
		MV1DrawModel(modelHandle);

		SetUseLighting(TRUE);

		// 画面左上にデバッグ情報を表示
		DrawFormatString(10, 10, GetColor(255, 255, 255), "MeshNum: %d / Pos: %.1f, %.1f, %.1f", meshNum, drawPos3D.x, drawPos3D.y, drawPos3D.z);
	}
}

int Meteorite::GetDamage() const
{
	return attackDamage;
}

void Meteorite::Destroy()
{
	Vector3 drawPos3D = Convert2DTo3DSimple(position);
	MeteoriteEffect::SpawnMeteoriteExplosion(drawPos3D);
}
