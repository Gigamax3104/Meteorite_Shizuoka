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
    int imgExplosionFire = -1;
    int imgFlash = -1;
    int imgSmoke = -1;      // 追加：黒煙用
    int imgCrossFlare = -1; // 追加：十字フレア用

    // 誘爆用の小爆発を起こす内部関数
    void SpawnSubExplosion(Vector3 pos, float scale)
    {
        // 小閃光
        Particle flash{};
        flash.position = pos;
        flash.size = 120.0f * scale;
        flash.alpha = 255;
        flash.life = flash.maxLife = 6;
        flash.type = 4;
        flash.isActive = true;
        particles.push_back(flash);

        // 爆炎
        for (int i = 0; i < 8; ++i)
        {
            Particle fire{};
            fire.position = pos;
            float theta = GetRand(360) * DX_PI_F / 180.0f;
            float phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            float speed = (1.5f + GetRand(30) * 0.1f) * scale;

            fire.velocity = Vector3
            (
                std::cosf(phi) * std::cosf(theta) * speed,
                std::sinf(phi) * speed + 1.0f,
                std::cosf(phi) * std::sinf(theta) * speed
            );
            fire.size = (25.0f + GetRand(25)) * scale;
            fire.angle = GetRand(360) * DX_PI_F / 180.0f;
            fire.rotSpeed = (GetRand(20) - 10) * 0.02f;
            fire.alpha = 240;
            fire.life = fire.maxLife = 25 + GetRand(15);
            fire.type = 3;
            fire.isActive = true;
            particles.push_back(fire);
        }

        // 追加の火花
        for (int i = 0; i < 15; ++i)
        {
            Particle s{};
            s.position = pos;
            float theta = GetRand(360) * DX_PI_F / 180.0f;
            float phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            float speed = (6.0f + GetRand(100) * 0.1f) * scale;

            s.velocity = Vector3
            (
                std::cosf(phi) * std::cosf(theta) * speed,
                std::sinf(phi) * speed,
                std::cosf(phi) * std::sinf(theta) * speed
            );
            s.size = (5.0f + GetRand(8)) * scale;
            s.alpha = 255;
            s.life = s.maxLife = 15 + GetRand(15);
            s.type = 2;
            s.isActive = true;
            particles.push_back(s);
        }
    }

    void SpawnMeteoriteExplosion(Vector3 centerPos)
    {
        // 大量生成するため余裕をもって予約（誘爆分も含めて約350個）
        particles.reserve(particles.size() + 350);

        // 0. 画面を覆う超巨大閃光（フラッシュ）＋十字レンズフレア
        {
            Particle flash{};
            flash.position = centerPos;
            flash.size = 320.0f; // 超巨大
            flash.alpha = 255;
            flash.life = flash.maxLife = 10;
            flash.type = 4;
            flash.isActive = true;
            particles.push_back(flash);

            // 十字フレア（angleをマイナスにして区別）
            Particle flare{};
            flare.position = centerPos;
            flare.size = 450.0f; // 画面を横切る光
            flare.angle = -1.0f; // 十字フレア判定用フラグ
            flare.alpha = 255;
            flare.life = flare.maxLife = 12;
            flare.type = 4;
            flare.isActive = true;
            particles.push_back(flare);
        }

        // 1. 三重の衝撃波（超高速・高速・中速）
        for (int i = 0; i < 3; ++i)
        {
            Particle wave{};
            wave.position = centerPos;
            wave.size = 10.0f + i * 15.0f;
            wave.alpha = 255;
            wave.life = wave.maxLife = 20 + i * 8;
            wave.type = 1;
            wave.rotSpeed = 38.0f - i * 10.0f; // 1つ目は猛スピードで広がる
            wave.isActive = true;
            particles.push_back(wave);
        }

        // 2. 黒煙の土台（光を引き立てるための濃い煙）を35個生成
        for (int i = 0; i < 35; ++i)
        {
            Particle smoke{};
            smoke.position = centerPos;
            float theta = GetRand(360) * DX_PI_F / 180.0f;
            float phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            float speed = 1.5f + GetRand(60) * 0.1f;

            smoke.velocity = Vector3
            (
                std::cosf(phi) * std::cosf(theta) * speed,
                std::sinf(phi) * speed + 2.0f, // 煙は上へ昇る
                std::cosf(phi) * std::sinf(theta) * speed
            );
            smoke.size = 45.0f + static_cast<float>(GetRand(40));
            smoke.angle = GetRand(360) * DX_PI_F / 180.0f;
            smoke.rotSpeed = (GetRand(20) - 10) * 0.01f;
            smoke.alpha = 200;
            smoke.life = smoke.maxLife = 50 + GetRand(30); // 長く残る
            smoke.type = 5;
            smoke.isActive = true;
            particles.push_back(smoke);
        }

        // 3. 爆炎（モクモク広がる灼熱の炎）を45個生成
        for (int i = 0; i < 45; ++i)
        {
            Particle fire{};
            fire.position = centerPos;
            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = 1.0f + GetRand(70) * 0.1f;

            fire.velocity = Vector3
            (
                std::cosf(phi) * std::cosf(theta) * speed,
                std::sinf(phi) * speed + 2.0f,
                std::cosf(phi) * std::sinf(theta) * speed
            );
            fire.size = 35.0f + static_cast<float>(GetRand(40));
            fire.angle = GetRand(360) * DX_PI_F / 180.0f;
            fire.rotSpeed = (GetRand(30) - 15) * 0.015f;
            fire.alpha = 255;
            fire.life = fire.maxLife = 30 + GetRand(25);
            fire.type = 3;
            fire.isActive = true;
            particles.push_back(fire);
        }

        // 4. 岩の破片を45個に増量（大小・超高速破片を混在）
        for (int i = 0; i < 45; ++i)
        {
            Particle p{};
            p.position = centerPos;
            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = 5.0f + GetRand(160) * 0.1f; // 最大21.0fの超高速破片

            p.velocity.x = std::cosf(phi) * std::cosf(theta) * speed;
            p.velocity.y = std::sinf(phi) * speed + 8.0f; // 高く吹き飛ぶ
            p.velocity.z = std::cosf(phi) * std::sinf(theta) * speed;

            p.size = 12.0f + static_cast<double>(GetRand(28));
            p.angle = GetRand(360) * DX_PI_F / 180.0f;
            p.rotSpeed = (GetRand(60) - 30) * 0.03f;
            p.alpha = 255;
            p.life = p.maxLife = 50 + GetRand(30);
            p.type = 0;
            p.isActive = true;
            particles.push_back(p);
        }

        // 5. 火花（光の粒子）を100個に爆増
        for (int i = 0; i < 100; ++i)
        {
            Particle s{};
            s.position = centerPos;
            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = 8.0f + GetRand(220) * 0.1f; // 超広範囲に飛び散る

            s.velocity = Vector3
            (
                std::cosf(phi) * std::cosf(theta) * speed,
                std::sinf(phi) * speed,
                std::cosf(phi) * std::sinf(theta) * speed
            );
            s.size = 6.0f + static_cast<double>(GetRand(14));
            s.alpha = 255;
            s.life = s.maxLife = 20 + GetRand(25);
            s.type = 2;
            s.isActive = true;
            particles.push_back(s);
        }

        // 6. 時間差の「連鎖誘爆（サブ爆発の種）」を4個仕込む
        for (int i = 0; i < 4; ++i)
        {
            Particle seed{};
            // 中心から少しズレた位置に配置
            seed.position = Vector3
            (
                centerPos.x + (GetRand(80) - 40),
                centerPos.y + (GetRand(80) - 40),
                centerPos.z + (GetRand(80) - 40)
            );
            seed.velocity = Vector3::zero;
            seed.life = seed.maxLife = 4 + i * 4; // 4F, 8F, 12F, 16F後に順次炸裂！
            seed.type = 6;
            seed.isActive = true;
            particles.push_back(seed);
        }
    }

    void UpdateParticles()
    {
        // ループ中に誘爆で要素が追加される可能性があるためインデックスで回す
        size_t currentCount = particles.size();
        for (size_t i = 0; i < currentCount; ++i)
        {
            Particle& p = particles[i];
            if (!p.isActive)
            {
                continue;
            }

            --p.life;
            if (p.life <= 0)
            {
                // 誘爆の種(type 6)は寿命が尽きた瞬間に小爆発を起こす！
                if (p.type == 6)
                {
                    SpawnSubExplosion(p.position, 0.7f);
                }
                p.isActive = false;
                continue;
            }

            double lifeRatio = static_cast<float>(p.life) / p.maxLife;

            if (p.type == 6) // 誘爆待機中は何もしない
            {
                continue;
            }
            else if (p.type == 1) // 衝撃波
            {
                p.size += p.rotSpeed;
                p.alpha = 255.0f * (lifeRatio * lifeRatio);
            }
            else if (p.type == 4) // 閃光・十字フレア
            {
                p.size += (p.angle < 0.0f) ? 25.0f : 18.0f;
                p.alpha = 255.0f * lifeRatio;
            }
            else if (p.type == 3) // 爆炎
            {
                p.position += p.velocity;
                p.velocity *= 0.90f;
                p.size += 3.2f; // 大きく膨張
                p.angle += p.rotSpeed;
                p.alpha = 255.0f * lifeRatio;
            }
            else if (p.type == 5) // 黒煙
            {
                p.position += p.velocity;
                p.velocity *= 0.93f;
                p.size += 2.2f;
                p.angle += p.rotSpeed;
                p.alpha = 200.0f * lifeRatio;
            }
            else // 岩(0) と 火花(2)
            {
                p.position += p.velocity;
                if (p.type == 0)
                {
                    p.velocity.y -= 0.40f; // 重力落下
                    p.angle += p.rotSpeed;

                    // 大きな岩は飛びながら煙の尾（トレイル）を落とす
                    if (p.size > 22.0f && p.life % 3 == 0)
                    {
                        Particle trail{};
                        trail.position = p.position;
                        trail.size = p.size * 0.7f;
                        trail.alpha = 140;
                        trail.life = trail.maxLife = 15;
                        trail.type = 5; // 小さな黒煙
                        trail.isActive = true;
                        particles.push_back(trail);
                    }
                }
                else
                {
                    p.velocity *= 0.93f;
                }
                if (p.life < 15)
                {
                    p.alpha = 255.0f * (p.life / 15.0f);
                }
            }
        }
        particles.erase
        (
            std::remove_if(particles.begin(), particles.end(),
                [](const Particle& p) { return !p.isActive; }),
            particles.end()
        );
    }
    void DrawParticles()
    {
        if (particles.empty())
        {
            return;
        }

        if (imgRockFragment == -1)
        {
            int prevScreen = GetDrawScreen();
            // 1. 岩の破片（ゴツゴツした多面体＋ハイライト）
            imgRockFragment = MakeScreen(32, 32, TRUE);
            SetDrawScreen(imgRockFragment);
            DrawTriangle(16, 1, 31, 14, 22, 31, GetColor(100, 75, 60), TRUE);
            DrawTriangle(16, 1, 22, 31, 3, 24, GetColor(70, 50, 40), TRUE);
            DrawTriangle(16, 1, 3, 24, 5, 7, GetColor(160, 120, 95), TRUE);
            DrawTriangle(14, 8, 22, 14, 16, 20, GetColor(255, 140, 50), TRUE); // 赤熱した亀裂
            // 2. 衝撃波（極太グラデーションリング）
            imgShockwave = MakeScreen(256, 256, TRUE);
            SetDrawScreen(imgShockwave);
            for (int r = 90; r <= 125; r += 2) 
            {
                int bright = 255 - std::abs(108 - r) * 14;
                bright = (bright < 0) ? 0 : bright;
                DrawCircle(128, 128, r, GetColor(bright * 3 / 4, bright * 7 / 8, bright), FALSE, 3);
            }
            // 3. 火花（強烈な芯のある光の玉）
            imgSpark = MakeScreen(32, 32, TRUE);
            SetDrawScreen(imgSpark);
            DrawCircle(16, 16, 15, GetColor(255, 80, 0), TRUE); // GetColor(0, 100, 255) // 外側
            DrawCircle(16, 16, 10, GetColor(255, 180, 40), TRUE); // GetColor(80, 200, 255) // 内側
            DrawCircle(16, 16, 5, GetColor(255, 255, 255), TRUE);
            // 4. 爆炎（中心が白熱し外側が深紅の炎）
            imgExplosionFire = MakeScreen(64, 64, TRUE);
            SetDrawScreen(imgExplosionFire);
            for (int r = 30; r > 0; r -= 2) 
            {
                int g = 40 + (30 - r) * 7;
                int b = (30 - r) * 4;
                int safeG = (g > 255) ? 255 : g;
                int safeB = (b > 255) ? 255 : b;
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 45);
                DrawCircle(32, 32, r, GetColor(255, safeG, safeB), TRUE); // ( safeB, safeG, 255) 青色
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            // 5. 閃光（超輝度フレア）
            imgFlash = MakeScreen(128, 128, TRUE);
            SetDrawScreen(imgFlash);
            for (int r = 62; r > 0; r -= 2) 
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 35);
                DrawCircle(64, 64, r, GetColor(255, 245, 210), TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            // 6. 黒煙（コントラスト用の暗灰〜黒）
            imgSmoke = MakeScreen(64, 64, TRUE);
            SetDrawScreen(imgSmoke);
            for (int r = 30; r > 0; r -= 2) 
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 30);
                DrawCircle(32, 32, r, GetColor(35, 30, 30), TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            // 7. 十字レンズフレア（キラーンと伸びる光の筋）
            imgCrossFlare = MakeScreen(256, 256, TRUE);
            SetDrawScreen(imgCrossFlare);
            for (int i = 0; i < 12; ++i) 
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 40);
                // 横ライン
                DrawBox(0, 128 - (12 - i), 256, 128 + (12 - i), GetColor(255, 230, 180), TRUE);
                // 縦ライン
                DrawBox(128 - (12 - i) / 2, 32, 128 + (12 - i) / 2, 224, GetColor(255, 230, 180), TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            SetDrawScreen(prevScreen);
        }
        SetUseZBuffer3D(TRUE);
        SetWriteZBuffer3D(FALSE);
        // 【描画順1】黒煙（一番奥の背景として敷くことで手前の炎を強烈に目立たせる）
        for (const auto& p : particles)
        {
            if (!p.isActive || p.type != 5)
            {
                continue;
            }
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(p.alpha));
            VECTOR pos = VGet(p.position.x, p.position.y, p.position.z);
            DrawBillboard3D(pos, 0.5f, 0.5f, p.size, p.angle, imgSmoke, TRUE);
        }
        // 【描画順2】岩の破片（通常ブレンド）
        for (const auto& p : particles)
        {
            if (!p.isActive || p.type != 0)
            {
                continue;
            }
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(p.alpha));
            VECTOR pos = VGet(p.position.x, p.position.y, p.position.z);
            DrawBillboard3D(pos, 0.5f, 0.5f, p.size, p.angle, imgRockFragment, TRUE);
        }
        // 【描画順3】爆炎・衝撃波・火花・閃光・十字フレア（加算ブレンドで一気に発光！）
        for (const auto& p : particles)
        {
            if (!p.isActive || p.type == 0 || p.type == 5 || p.type == 6) continue;
            int img = imgSpark;
            double drawAngle = p.angle;
            if (p.type == 1)
            {
                img = imgShockwave;
            }
            else if (p.type == 3)
            {
                img = imgExplosionFire;
            }
            else if (p.type == 4) 
            {
                if (p.angle < 0.0f) 
                {
                    img = imgCrossFlare;
                    drawAngle = 0.0f; // 十字フレアは回転させず水平垂直にキメる
                }
                else 
                {
                    img = imgFlash;
                }
            }
            SetDrawBlendMode(DX_BLENDMODE_ADD, static_cast<int>(p.alpha));
            VECTOR pos = VGet(p.position.x, p.position.y, p.position.z);
            DrawBillboard3D(pos, 0.5f, 0.5f, p.size, drawAngle, img, TRUE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        SetWriteZBuffer3D(TRUE);
    }
}