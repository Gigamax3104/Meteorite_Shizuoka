#include	<cmath>

#include	"../h/HPBar.h"
#include	"../Iwasaki/Window.h"

using namespace std;

void HPBar::Init(const Vector2& pos, const Vector2& scale) {
	m_pos = pos;
	m_scale = scale;

	m_image[HP::BACK].SetImage("../HPBar_Window-transparent.png");
	m_image[HP::MAIN].SetImage("../HPBar-transparent.png");
}

void HPBar::Update(double hp_rate) {
	m_image[HP::BACK].ExDraw_Scale(Vector2(m_pos.x -(m_image[HP::BACK].Get_H_ImageGraphSize().x * m_scale.x) / 2, m_pos.y), m_scale);

	Vector2 size
	 = Vector2((m_image[HP::BACK].Get_ImageGraphSize().x * m_scale.x) / m_image[HP::MAIN].Get_ImageGraphSize().x * hp_rate,
		(m_image[HP::BACK].Get_ImageGraphSize().y * m_scale.y) / m_image[HP::MAIN].Get_ImageGraphSize().y);

	m_image[HP::MAIN].ExDraw_Scale(Vector2(m_pos.x - (m_image[HP::BACK].Get_H_ImageGraphSize().x * m_scale.x) / 2, m_pos.y), size);
}

void HPBar::Ex_Update(const Vector2& target_pos, double hp_rate) {
	double angle = atan2(abs(m_pos.x - target_pos.x), abs(m_pos.y - target_pos.y));

	m_image[HP::BACK].ExDraw_Scale_Angle(Vector2(m_pos.x - (m_image[HP::BACK].Get_H_ImageGraphSize().x * m_scale.x) / 2, m_pos.y), m_scale, angle);

	Vector2 size
		= Vector2((m_image[HP::BACK].Get_ImageGraphSize().x * m_scale.x) / m_image[HP::MAIN].Get_ImageGraphSize().x * hp_rate,
			(m_image[HP::BACK].Get_ImageGraphSize().y * m_scale.y) / m_image[HP::MAIN].Get_ImageGraphSize().y);

	m_image[HP::MAIN].ExDraw_Scale_Angle(Vector2(m_pos.x - (m_image[HP::BACK].Get_H_ImageGraphSize().x * m_scale.x) / 2, m_pos.y), size, angle);
}