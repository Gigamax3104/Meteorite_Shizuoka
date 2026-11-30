#pragma once
#include	"GraphicData.h"

class TimeBar {
public:
	void Init(const Vector2& pos, const Vector2& scale);
	void Update(double elapsed_time);

	void Set(const Vector2& pos) { m_pos = pos; }

	const Vector2& GetPos() const { return m_pos; }
private:
	const enum TIME { BACK, MAIN, STAR, TIME_SIZE };

	Vector2 m_pos;
	Vector2 m_scale;

	Image m_image[TIME::TIME_SIZE];
};