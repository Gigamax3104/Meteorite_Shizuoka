#include "DxLib.h"
#include "MeteoriteEffect.h"
#include <cmath>
#include <algorithm>

namespace MeteoriteEffect
{
    std::vector<Particle> particles;
    int imgRockFragment = -1;
    int imgShockwave = -1;
    int imgSpark = -1;

    void SpawnMeteoriteExplosion(Vector3 centerPos)
    {
        // メモリ再確保を減らすため事前予約（1回の爆発で51個追加）
        particles.reserve(particles.size() + 51);

        // 1. 衝撃波の生成
        Particle wave{};
        wave.position = centerPos;
        wave.velocity = Vector3::zero;
        wave.size = 10.0f;
        wave.angle = 0.0f;
        wave.rotSpeed = 0.0f;
        wave.alpha = 255;
        wave.life = wave.maxLife = 20;
        wave.type = 1;
        wave.isActive = true;
        particles.push_back(wave);

        // 2. 岩の破片を20個生成
        for (int i = 0; i < 20; ++i)
        {
            Particle p{};
            p.position = centerPos;

            double theta = GetRand(360) * DX_PI_F / 180.0f; // 水平方向の飛び散り角度(0〜360度)をラジアンに変換
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f; // 垂直方向の飛び散り角度(-90〜90度)をラジアンに変換
            double speed = 3.0f + GetRand(50) * 0.1f; // 飛び散る初速を 3.0 〜 8.0 の間でランダム決定

            p.velocity.x = std::cosf(phi) * std::cosf(theta) * speed;
            p.velocity.y = std::sinf(phi) * speed - 4.0f; // 2D基準なのでマイナスで上へ跳ねる

            // UpdateParticles 内（岩の破片の重力）
            if (p.type == 0) 
            {
                //p.velocity.y += 0.25f; // 2D基準なのでプラスで下へ落ちる
                p.angle += p.rotSpeed;
            }
            p.velocity.z = std::cosf(phi) * std::sinf(theta) * speed;

            p.size = 15.0f + static_cast<float>(GetRand(15));
            p.angle = GetRand(360) * DX_PI_F / 180.0f;
            p.rotSpeed = (GetRand(20) - 10) * 0.02f;
            p.alpha = 255;
            p.life = p.maxLife = 40 + GetRand(20);
            p.type = 0;
            p.isActive = true;
            particles.push_back(p);
        }

        // 3. 火花（加算ブレンド用）を30個生成
        for (int i = 0; i < 30; ++i)
        {
            Particle s{};
            s.position = centerPos;

            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = 5.0f + GetRand(80) * 0.1f;

            s.velocity = Vector3(
                std::cosf(phi) * std::cosf(theta) * speed,
                std::sinf(phi) * speed,
                std::cosf(phi) * std::sinf(theta) * speed
            );
            s.size = 8.0f + (double)(GetRand(8));
            s.angle = 0.0f;
            s.rotSpeed = 0.0f;
            s.alpha = 255;
            s.life = s.maxLife = 15 + GetRand(15);
            s.type = 2;
            s.isActive = true;
            particles.push_back(s);
        }
    }

    void UpdateParticles()
    {
        for (auto& p : particles) 
        {
            if (!p.isActive) continue;

            --p.life;
            if (p.life <= 0) 
            {
                p.isActive = false;
                continue;
            }

            if (p.type == 1) 
            {
                // 衝撃波は急拡大してフェードアウト
                p.size += 12.0f;
                p.alpha = (255.0f * (((float)p.life) / p.maxLife));
            }
            else 
            {
                p.position += p.velocity;
                if (p.type == 0) 
                {
                    //p.velocity.y += 0.25f; // 重力落下
                    p.angle += p.rotSpeed;
                }
                else {
                    p.velocity *= 0.98f; // floatで空気抵抗減速
                }

                if (p.life < 15) 
                {
                    p.alpha = 255.0f * p.life / 15.0f;
                }
            }
        }

        // 寿命が尽きたパーティクルを配列から削除（肥大化防止）
        particles.erase(
            std::remove_if(particles.begin(), particles.end(),
                [](const Particle& p) { return !p.isActive; }),
            particles.end()
        );
    }

    void DrawParticles()
    {
        if (particles.empty()) return;

        // 初回のみ仮画像を生成
        if (imgRockFragment == -1)
        {
            int prevScreen = GetDrawScreen();
            imgRockFragment = MakeScreen(32, 32, TRUE);
            SetDrawScreen(imgRockFragment);
            DrawBox(4, 4, 28, 28, GetColor(130, 100, 80), TRUE);

            imgShockwave = MakeScreen(128, 128, TRUE);
            SetDrawScreen(imgShockwave);
            DrawCircle(64, 64, 60, GetColor(200, 220, 255), FALSE, 4);

            imgSpark = MakeScreen(32, 32, TRUE);
            SetDrawScreen(imgSpark);
            DrawCircle(16, 16, 12, GetColor(255, 140, 30), TRUE);
            SetDrawScreen(prevScreen);
        }

        SetUseZBuffer3D(TRUE);
        SetWriteZBuffer3D(FALSE);

        // ★2D座標(X, Y) + 奥行き(Z) を 3Dワールド座標に変換するラムダ式
        auto ToWorldPos = [](const Vector3& pos2D) -> VECTOR
            {
            // Z値(0.0f〜1.0f)で奥行きを指定。他の3Dモデルの奥行き(Z)に合わせて調整する
            // 例: 0.5f 付近がカメラとファーの中間あたり（モデルのZ位置に合わせて微調整）
            VECTOR screenPos = VGet(pos2D.x, pos2D.y, 0.5f);
            VECTOR worldPos = ConvScreenPosToWorldPos(screenPos);
            // Z方向の飛び散り（奥・手前への広がり）を加算
            worldPos.z += pos2D.z;
            return worldPos;
            };

        // 1. 岩の破片（通常ブレンド）
        for (const auto& p : particles)
        {
            if (!p.isActive || p.type != 0)
            {
                continue;
            }
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, p.alpha);
            VECTOR pos = VGet(p.position.x, p.position.y, p.position.z);
            DrawBillboard3D(pos, 0.5f, 0.5f, p.size, p.angle, imgRockFragment, TRUE);
        }

        // 2. 衝撃波・火花（加算ブレンド）
        for (const auto& p : particles) 
        {
            if (!p.isActive || p.type == 0)
            {
                continue;
            }
            int img = (p.type == 1) ? imgShockwave : imgSpark;
            SetDrawBlendMode(DX_BLENDMODE_ADD, p.alpha);
            VECTOR pos = VGet(p.position.x, p.position.y, p.position.z);
            DrawBillboard3D(pos, 0.5f, 0.5f, p.size, 0.0f, img, TRUE);
        }

        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        SetWriteZBuffer3D(TRUE);
    }


}
