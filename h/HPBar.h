#pragma once
#include	"GraphicData.h"

class HPBar {
public:
	void Init(const Vector2& pos, const Vector2& scale); //初期化
	void Update(double hp_rate); //更新(通常)
	void Ex_Update(const Vector2& target_pos, double hp_rate); //更新(回転に応じた描画専用)

	void Set(const Vector2& pos) { m_pos = pos; } //位置の設定

	const Vector2& GetPos() const { return m_pos; } //位置の取得
private:
	const enum HP{ BACK, MAIN, HP_SIZE };

	Vector2 m_pos;
	Vector2 m_scale;

	Image m_image[HP::HP_SIZE]; //HPのUIである後ろ部分と前部分
};