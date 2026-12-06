#pragma once
#include "../../Vector/Vector.h"
#include <vector>
#include <cmath>
#include "../Meteorite.h"

// AI使用(仮実装、自作で作るために勉強中)
namespace MeteoriteEffect
{
    // パーティクル（破片・煙・衝撃波）の構造体
    struct Particle
    {
        Vector3 position;      // 3D座標 (X, Y, Z)
        Vector3 velocity;      // 速度ベクトル
        double size;      // 描画サイズ
        double angle;     // 回転角
        double rotSpeed;  // 回転速度
        int alpha;       // 透明度 (0~255)
        int life;        // 残り生存フレーム
        int maxLife;     // 最大生存フレーム
        int type;        // 0:岩の破片, 1:衝撃波, 2:火花
        bool isActive;
        Meteorite::SpeedType speedType;
    };

    extern std::vector<Particle> particles;
    extern int imgRockFragment;
    extern int imgShockwave;
    extern int imgSpark;


	void SpawnMeteoriteExplosion(Vector3 pos, double scale, Meteorite::SpeedType speedType); // 隕石が破壊されたときに呼び出す関数
	void UpdateParticles(); // ゲーム中に毎フレーム呼び出す関数
	void DrawParticles();  // 表示用関数(これも毎フレーム)
    void ClearAll();
}