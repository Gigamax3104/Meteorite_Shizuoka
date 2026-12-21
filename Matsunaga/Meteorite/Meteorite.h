#pragma once
#include "../Vector/Vector.h"

class Meteorite
{

	
public:
	enum Type
	{
		Hard = 1,
		Normal,
		Fast
	};


	Meteorite(double angle, int radius, Type type, Vector2 earthPosition, int hp = -1);
	~Meteorite();
	void Update();
	void Draw();
	void Destroy();
	// ゲーム開始時などに1回だけ呼ぶ初期化・解放関数
	static void LoadModel();
	static void DeleteBaseModel();
	//追加・変更部分
	int Radius() const { return radius; } /*半径の取得*/
	Vector2 Position() const { return position; } /*位置の取得*/
	int GetHp() const
	{
		return hp;
	}
	int GetMaxHp() const
	{
		return maxHp;
	}
	int GetDamage() const;

	void TakeDamage(int value = 1);

private:
	static int baseModelHandle;
	int modelHandle = -1;
	
	Vector2 position;
	Vector3 rotation;
	Vector2 direction;
	double angleFromEarth;
	Type type;
	double speed = 0;
	int radius;
	int attackDamage = 1;
	int hp = 1;
	int maxHp;

	unsigned int sphereColor = 0xffffff;
};