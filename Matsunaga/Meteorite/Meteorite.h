#pragma once
#include "../Transform/Transform.h"

class Meteorite
{

	
public:
	enum SpeedType
	{
		Slow = 1,
		Normal,
		Fast
	};


	Meteorite(double angle, int radius, Vector2 earthPosition, SpeedType type, int hp);
	~Meteorite();
	void Update();
	void Draw();
	void Destroy();
	// ゲーム開始時などに1回だけ呼ぶ初期化・解放関数
	static void LoadModel();
	static void DeleteBaseModel();
	//追加・変更部分
	int Radius() const { return radius; } /*半径の取得*/
	Vector2 Position() const { return Vector2(transform.position.x, transform.position.y); } /*位置の取得*/
	int GetHp() const
	{
		return hp;
	}
	int GetMaxHp() const
	{
		return maxHp;
	}
	int GetDamage() const;

private:
	static int baseModelHandle;
	int modelHandle = -1;
	
	Transform transform;
	Vector2 position2d;
	Vector2 direction;
	double angleFromEarth;
	SpeedType type;
	double speed;
	int radius;
	int attackDamage = 1;
	int hp = 1;
	int maxHp;
};