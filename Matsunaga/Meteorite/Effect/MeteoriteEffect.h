#pragma once
#include "../../Vector/Vector.h"
#include <vector>
#include <cmath>

// フルAI(仮実装、自作で作るために勉強中)
namespace MEffect
{
    // パーティクル（破片・煙・衝撃波）の構造体
    struct Particle
    {
        Vector3 pos;      // 3D座標 (X, Y, Z)
        Vector3 vel;      // 速度ベクトル
        float size;      // 描画サイズ
        float angle;     // 回転角
        float rotSpeed;  // 回転速度
        int alpha;       // 透明度 (0~255)
        int life;        // 残り生存フレーム
        int maxLife;     // 最大生存フレーム
        int type;        // 0:岩の破片, 1:衝撃波, 2:火花
        bool isActive;
    };

    extern std::vector<Particle> particles;
    extern int imgRockFragment;
    extern int imgShockwave;
    extern int imgSpark;


	void SpawnMeteorExplosion(Vector3 centerPos);
	void UpdateParticles();
	void DrawParticles();
}