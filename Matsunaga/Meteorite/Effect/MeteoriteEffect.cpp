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
    int imgSmoke = -1;
    int imgCrossFlare = -1;

    // 誘爆用の小爆発を起こす内部関数（colorTypeを引き継ぐ）
    void SpawnSubExplosion(Vector3 pos, float scale, Meteorite::Type effectType)
    {
        // 小閃光
        Particle flash{};
        flash.position = pos;
        flash.size = 120.0f * scale;
        flash.alpha = 255;
        flash.life = flash.maxLife = 6;
        flash.type = 4;
        flash.effectType = effectType;
        flash.isActive = true;
        particles.push_back(flash);

        // 爆炎
        for (int i = 0; i < 8; i++)
        {
            Particle fire{};
            fire.position = pos;
            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = (1.5f + GetRand(30) * 0.1f) * scale;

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
            fire.effectType = effectType;
            fire.isActive = true;
            particles.push_back(fire);
        }

        // 追加の火花
        for (int i = 0; i < 15; i++)
        {
            Particle s{};
            s.position = pos;
            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = (6.0f + GetRand(100) * 0.1f) * scale;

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
            s.effectType = effectType;
            s.isActive = true;
            particles.push_back(s);
        }
    }

    void SpawnMeteoriteExplosion(Vector3 centerPos, Meteorite::Type effectType)
    {
        if (particles.size() > 800)
        {
            return;
        }
        particles.reserve(particles.size() + 350);

        // 0. 画面を覆う超巨大閃光（フラッシュ）＋十字レンズフレア
        {
            Particle flash{};
            flash.position = centerPos;
            flash.size = 320.0f;
            flash.alpha = 255;
            flash.life = flash.maxLife = 10;
            flash.type = 4;
            flash.effectType = effectType;
            flash.isActive = true;
            particles.push_back(flash);

            Particle flare{};
            flare.position = centerPos;
            flare.size = 450.0f;
            flare.angle = -1.0f;
            flare.alpha = 255;
            flare.life = flare.maxLife = 12;
            flare.type = 4;
            flare.effectType = effectType;
            flare.isActive = true;
            particles.push_back(flare);
        }

        // 1. 三重の衝撃波
        for (int i = 0; i < 3; ++i)
        {
            Particle wave{};
            wave.position = centerPos;
            wave.size = 10.0f + i * 15.0f;
            wave.alpha = 255;
            wave.life = wave.maxLife = 20 + i * 8;
            wave.type = 1;
            wave.rotSpeed = 38.0f - i * 10.0f;
            wave.effectType = effectType;
            wave.isActive = true;
            particles.push_back(wave);
        }

        // 2. 黒煙の土台（色は共通）
        for (int i = 0; i < 40; ++i)
        {
            Particle smoke{};
            smoke.position = centerPos;
            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = 1.5f + GetRand(60) * 0.1f;

            smoke.velocity = Vector3
            (
                std::cosf(phi) * std::cosf(theta) * speed,
                std::sinf(phi) * speed + 2.0f,
                std::cosf(phi) * std::sinf(theta) * speed
            );
            smoke.size = 45.0f + static_cast<double>(GetRand(40));
            smoke.angle = GetRand(360) * DX_PI_F / 180.0f;
            smoke.rotSpeed = (GetRand(20) - 10) * 0.01f;
            smoke.alpha = 200;
            smoke.life = smoke.maxLife = 50 + GetRand(30);
            smoke.type = 5;
            smoke.effectType = effectType;
            smoke.isActive = true;
            particles.push_back(smoke);
        }

        // 3. 爆炎
        for (int i = 0; i < 60; ++i)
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
            fire.effectType = effectType;
            fire.isActive = true;
            particles.push_back(fire);
        }

        // 4. 岩の破片
        for (int i = 0; i < 20; ++i)
        {
            Particle p{};
            p.position = centerPos;
            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = 5.0f + GetRand(160) * 0.1f;

            p.velocity.x = std::cosf(phi) * std::cosf(theta) * speed;
            p.velocity.y = std::sinf(phi) * speed + 8.0f;
            p.velocity.z = std::cosf(phi) * std::sinf(theta) * speed;

            p.size = 12.0f + static_cast<double>(GetRand(28));
            p.angle = GetRand(360) * DX_PI_F / 180.0f;
            p.rotSpeed = (GetRand(60) - 30) * 0.03f;
            p.alpha = 255;
            p.life = p.maxLife = 50 + GetRand(30);
            p.type = 0;
            p.effectType = effectType;
            p.isActive = true;
            particles.push_back(p);
        }

        // 5. 火花
        for (int i = 0; i < 100; ++i)
        {
            Particle s{};
            s.position = centerPos;
            double theta = GetRand(360) * DX_PI_F / 180.0f;
            double phi = (GetRand(180) - 90) * DX_PI_F / 180.0f;
            double speed = 8.0f + GetRand(220) * 0.1f;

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
            s.effectType = effectType;
            s.isActive = true;
            particles.push_back(s);
        }

        // 6. 時間差の連鎖誘爆
        for (int i = 0; i < 4; ++i)
        {
            Particle seed{};
            seed.position = Vector3
            (
                centerPos.x + (GetRand(80) - 40),
                centerPos.y + (GetRand(80) - 40),
                centerPos.z + (GetRand(80) - 40)
            );
            seed.velocity = Vector3::zero;
            seed.life = seed.maxLife = 4 + i * 4;
            seed.type = 6;
            seed.effectType = effectType; // 誘爆にも色を引き継ぐ
            seed.isActive = true;
            particles.push_back(seed);
        }
    }

    void UpdateParticles()
    {
        size_t currentCount = particles.size();
        for (size_t i = 0; i < currentCount; ++i)
        {
            Particle& p = particles[i];
            if (!p.isActive) continue;

            --p.life;
            if (p.life <= 0)
            {
                if (p.type == 6)
                {
                    SpawnSubExplosion(p.position, 0.7f, p.effectType);
                }
                p.isActive = false;
                continue;
            }

            double lifeRatio = static_cast<double>(p.life) / p.maxLife;

            if (p.type == 6)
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
                p.size += 3.2f;
                p.angle += p.rotSpeed;
                p.alpha = 255.0f * lifeRatio;
            }
            else if (p.type == 5) // 黒煙
            {
                p.position += p.velocity;
                p.velocity *= 0.93f;
                p.size += 2.2f;
                p.angle += p.rotSpeed;
                p.alpha = 230.0f * lifeRatio;
            }
            else // 岩(0) と 火花(2)
            {
                p.position += p.velocity;
                if (p.type == 0)
                {
                    p.velocity.y -= 0.40f;
                    p.angle += p.rotSpeed;

                    if (p.size > 30.0f && p.life % 6 == 0)
                    {
                        Particle trail{};
                        trail.position = p.position;
                        trail.size = p.size * 0.7f;
                        trail.alpha = 140;
                        trail.life = trail.maxLife = 10;
                        trail.type = 5;
                        trail.effectType = p.effectType;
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
        if (particles.empty()) return;
        // 初回のみテクスチャ生成（発光パーツは白ベースで作ってSetDrawBrightで染める）
        if (imgRockFragment == -1)
        {
            int prevScreen = GetDrawScreen();
            // 1. 岩の破片（固有色）
            imgRockFragment = MakeScreen(32, 32, TRUE);
            SetDrawScreen(imgRockFragment);
            //ClearDrawScreen();
            DrawTriangle(16, 1, 31, 14, 22, 31, GetColor(100, 75, 60), TRUE);
            DrawTriangle(16, 1, 22, 31, 3, 24, GetColor(70, 50, 40), TRUE);
            DrawTriangle(16, 1, 3, 24, 5, 7, GetColor(160, 120, 95), TRUE);
            DrawTriangle(14, 8, 22, 14, 16, 20, GetColor(255, 140, 50), TRUE);
            // 2. 衝撃波（白ベース）
            imgShockwave = MakeScreen(128, 128, TRUE);
            SetDrawScreen(imgShockwave);
            //ClearDrawScreen();
            for (int r = 45; r <= 62; r += 2)
            {
                int bright = 255 - std::abs(108 - r) * 14;
                bright = (bright < 0) ? 0 : bright;
                DrawCircle(64, 64, r, GetColor(bright, bright, bright), FALSE, 3);
            }
            // 3. 火花（白ベース）
            imgSpark = MakeScreen(32, 32, TRUE);
            SetDrawScreen(imgSpark);
            //ClearDrawScreen();
            DrawCircle(16, 16, 15, GetColor(130, 130, 130), TRUE);
            DrawCircle(16, 16, 10, GetColor(210, 210, 210), TRUE);
            DrawCircle(16, 16, 5, GetColor(255, 255, 255), TRUE);
            // 4. 爆炎（白ベース）
            imgExplosionFire = MakeScreen(32, 32, TRUE);
            SetDrawScreen(imgExplosionFire);
            //ClearDrawScreen();
            for (int r = 30; r > 0; r -= 2)
            {
                int lum = 70 + (30 - r) * 6;
                if (lum > 255) lum = 255;
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 45);
                DrawCircle(32, 32, r, GetColor(lum, lum, lum), TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            // 5. 閃光（白ベース）
            imgFlash = MakeScreen(64, 64, TRUE);
            SetDrawScreen(imgFlash);
            //ClearDrawScreen();
            for (int r = 62; r > 0; r -= 2)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 35);
                DrawCircle(64, 64, r, GetColor(255, 255, 255), TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            // 6. 黒煙（固有色）
            imgSmoke = MakeScreen(64, 64, TRUE);
            SetDrawScreen(imgSmoke);
            //ClearDrawScreen();
            for (int r = 30; r > 0; r -= 2)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 30);
                DrawCircle(32, 32, r, GetColor(35, 30, 30), TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            // 7. 十字レンズフレア（白ベース）
            imgCrossFlare = MakeScreen(128, 128, TRUE);
            SetDrawScreen(imgCrossFlare);
            //ClearDrawScreen();
            for (int i = 0; i < 12; ++i)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 40);
                DrawBox(0, 128 - (12 - i), 256, 128 + (12 - i), GetColor(255, 255, 255), TRUE);
                DrawBox(128 - (12 - i) / 2, 32, 128 + (12 - i) / 2, 224, GetColor(255, 255, 255), TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            SetDrawScreen(prevScreen);
        }
        SetUseZBuffer3D(TRUE);
        SetWriteZBuffer3D(FALSE);
        SetDrawBright(255, 255, 255);
        // 【描画順1】黒煙
        for (const auto& p : particles)
        {
            if (!p.isActive || p.type != 5) continue;
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(p.alpha));
            VECTOR pos = VGet(p.position.x, p.position.y, p.position.z);
            DrawBillboard3D(pos, 0.5f, 0.5f, p.size, p.angle, imgSmoke, TRUE);
        }
        // 【描画順2】岩の破片
        for (const auto& p : particles)
        {
            if (!p.isActive || p.type != 0) continue;
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(p.alpha));
            VECTOR pos = VGet(p.position.x, p.position.y, p.position.z);
            DrawBillboard3D(pos, 0.5f, 0.5f, p.size, p.angle, imgRockFragment, TRUE);
        }
        // 【描画順3】爆炎・衝撃波・火花・閃光・十字フレア（種類ごとに色分け）
        Meteorite::Type currentSpeedType = static_cast<Meteorite::Type>(-1);
        int currentAlpha = -1;

        for (const auto& p : particles)
        {
            if (!p.isActive || p.type == 0 || p.type == 5 || p.type == 6) continue;

            // 色が変わった時だけ SetDrawBright を呼ぶ
            if (p.effectType != currentSpeedType)
            {
                currentSpeedType = p.effectType;
                switch (p.effectType)
                {
                case Meteorite::Type::Hard:   SetDrawBright(255, 45, 35);  break;
                case Meteorite::Type::Normal: SetDrawBright(255, 165, 50); break;
                case Meteorite::Type::Fast:   SetDrawBright(50, 175, 255); break;
                }
            }

            // 透明度が変わった時だけ SetDrawBlendMode を呼ぶ
            int alpha = static_cast<int>(p.alpha);
            if (alpha != currentAlpha)
            {
                currentAlpha = alpha;
                SetDrawBlendMode(DX_BLENDMODE_ADD, alpha);
            }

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
                    drawAngle = 0.0f;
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
        // 描画ステートを必ず元に戻す（他の3Dモデルへの影響防止）
        SetDrawBright(255, 255, 255);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        SetWriteZBuffer3D(TRUE);
    }


    void ClearAll()
    {
        particles.clear();
    }
}
