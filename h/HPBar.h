#pragma once
#include	"GraphicData.h"

class HPBar {
public:
	void Init(const Vector2& pos, const Vector2& scale);
	void Update(double hp_rate);
	void Ex_Update(const Vector2& target_pos, double hp_rate);

	void Set(const Vector2& pos) { m_pos = pos; }

	const Vector2& GetPos() const { return m_pos; }
private:
	const enum HP{ BACK, MAIN, HP_SIZE };

	Vector2 m_pos;
	Vector2 m_scale;

	Image m_image[HP::HP_SIZE];
};