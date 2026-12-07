#include	<cmath>

#include	"../h/HPBar.h"
#include	"../Iwasaki/Window.h"

using namespace std;

void HPBar::Init(const Vector2& pos, const Vector2& scale) {
	m_pos = pos;
	m_scale = scale;

	m_image[HP::BACK].SetImage("../Image/HPBar_Window-transparent.png");
	m_image[HP::MAIN].SetImage("../Image/HPBar-transparent.png");
}

void HPBar::Update(double hp_rate) {
	//後ろ部分は、
	//X⇒後ろ部分の画像のXのサイズ×大きさの半分を今の位置のXから引いたもの
	//の、変更を加えた位置と大きさを与えて描画
	m_image[HP::BACK].ExDraw_Scale(Vector2(m_pos.x -(m_image[HP::BACK].Get_H_ImageGraphSize().x * m_scale.x) / 2, m_pos.y), m_scale);

	//前部分は、
	//X⇒(後ろ部分の画像のXのサイズ×大きさの半分を今の位置のXから引いたもの) ÷ 前部分の画像のXのサイズ × HPの割合
	//Y⇒(後ろ部分の画像のYのサイズ×大きさの半分を今の位置のYから引いたもの) ÷ 前部分の画像のYのサイズ
	//を、大きさとして考え、
	//後ろ部分と同じ位置と、考えた大きさを与えて描画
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