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

	// ベースモデルが未読み込みなら念のため読み込む
	if (baseModelHandle == -1)
	{
		LoadModel();
	}

	if (baseModelHandle != -1)
	{
		modelHandle = MV1DuplicateModel(baseModelHandle);
		float scale = static_cast<float>(radius) * 50.0f;
		MV1SetScale(modelHandle, VGet(scale, scale, scale));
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

		MV1SetScale(modelHandle, VGet(1.0f, 1.0f, 1.0f)); // 一旦等倍に戻す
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
