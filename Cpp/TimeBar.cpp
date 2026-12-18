#include	"../h/TimeBar.h"

void TimeBar::Init(const Vector2& pos, const Vector2& scale) {
	m_pos = pos;
	m_scale = scale;

	m_image[TIME::BACK].SetImage("../Image/HPBar_Window-transparent.png");
	m_image[TIME::MAIN].SetImage("../Image/HPBar-transparent.png");
	m_image[TIME::STAR].SetImage("../Image/Star-transparent.png");
}

void TimeBar::Update(double elapsed_time) {
	m_image[TIME::BACK].ExDraw_Scale(m_pos, m_scale); //後ろ部分の描画

	//経過時間によって左から徐々に描画されるようにする
	Vector2 size
		= Vector2((m_image[TIME::BACK].Get_ImageGraphSize().x * m_scale.x) / m_image[TIME::MAIN].Get_ImageGraphSize().x * elapsed_time,
			(m_image[TIME::BACK].Get_ImageGraphSize().y * m_scale.y) / m_image[TIME::MAIN].Get_ImageGraphSize().y);

	//前部分の描画
	m_image[TIME::MAIN].ExDraw_Scale(m_pos - m_image[TIME::BACK].Get_H_ImageGraphSize() * m_scale, size, PIVOT_LEFT);
}