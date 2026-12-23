#include "Earth.h"

#include    "../../Matsunaga/SoundManager/SoundManager.h"

#include <cmath>
#include <map>
#include <utility>

// ========================================
// 共通処理 
// ========================================
namespace {

    float Clamp(float x, float lo = 0, float hi = 1) {
        return x < lo ? lo : (x > hi ? hi : x);
    }

    int Alpha(float x) {
        return static_cast<int>(Clamp(x, 0, 255));
    }

    float Random(float lo, float hi) {
        return lo + (hi - lo) * GetRand(10000) / 10000.0f;
    }

    void Blend(int a) {
        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            Alpha(static_cast<float>(a))
        );
    }

    void Normal() {
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }

    int I(float x) {
        return static_cast<int>(x);
    }
}

// ========================================
// コンストラクタ
// ========================================
Earth::Earth()
    : m_pos{ 0.0, 0.0 },
    m_size(0),
    m_hp(5) {
}

// ========================================
// デストラクタ
// ========================================
Earth::~Earth() {

    if (m_earthTex != -1)
        DeleteGraph(m_earthTex);

    if (m_glowTex != -1)
        DeleteGraph(m_glowTex);
}

// ========================================
// 初期化
// ========================================
void Earth::Initialize(Vector2 pos, double size, int hp) {

    m_pos = pos;
    m_size = size;
    m_maxHp = hp > 0 ? hp : 1;
    m_hp = m_maxHp;

    if (m_earthTex != -1)
        DeleteGraph(m_earthTex);

    if (m_glowTex != -1)
        DeleteGraph(m_glowTex);

    // 地球画像
    m_earthTex = LoadGraph("world_map5.jpg");
    m_glowTex = LoadGraph("world_map5_glow.png");

    if (m_earthTex == -1)
        printfDx("Earth texture load failed\n");

    if (m_glowTex == -1)
        printfDx("Glow texture load failed\n");

    m_rotation = 0;
    m_glowStartTime = GetNowCount();

    m_isDestroying = false;
    m_destroyEffectEnd = false;
    m_destroyStartTime = 0;
    m_destroyTime = 0;

    // エフェクトの初期化
    m_barrierCracks.clear();
    m_lavaCracks.clear();
    m_hits.clear();

    m_glass.clear();
    m_rocks.clear();
    m_sparks.clear();
    m_crustFragments.clear();
    m_rockFragments.clear();
    m_crustSeeds.clear();
    m_explosionPlasma.clear();
    m_explosionWaves.clear();
    m_barrierRipples.clear();
    m_impactParticles.clear();
    m_barrierArcs.clear();
    m_barrierShards.clear();
    m_barrierCollapseParticles.clear();
    m_barrierCollapseArcs.clear();
    m_barrierCollapseDirection = VGet(1, 0, 0);
    GenerateBarrierCells();
}

// ========================================
// ゲッター
// ========================================
Vector2 Earth::GetPos() const {
    return m_pos;
}

double Earth::GetSize() const {
    return m_size;
}

double Earth::GetBarrierRadius() const {
    return m_size + m_barrierOffset;
}

int Earth::GetHp() const {
    return m_hp;
}

int Earth::GetMaxHp() const {
    return m_maxHp;
}

bool Earth::IsDestroyed() const {
    return m_destroyEffectEnd;
}

// ========================================
// 毎フレームの更新
// ========================================
void Earth::Update() {

    // 崩壊演出終了
    if (m_destroyEffectEnd)
        return;

    const int now = GetNowCount();
    UpdateImpactEffects(now);

    // 崩壊演出中
    if (m_isDestroying) {

        m_destroyTime =
            (GetNowCount() - m_destroyStartTime) / 1000.0f;

        // 設定時間で演出終了
        if (m_destroyTime >= m_destroyDuration) {

            m_isDestroying = false;
            m_destroyEffectEnd = true;

            return;
        }

        if (m_destroyTime >= 1.5f && !m_soundPlay_flag) {
            SoundManager::PlaySE(SoundManager::SoundID::EarthDestroy);
            m_soundPlay_flag = true;
        }

        if (m_destroyTime >= 4.0f && !m_soundPlay2_flag) {
            SoundManager::PlaySE(SoundManager::SoundID::EarthDestroy);
            m_soundPlay2_flag = true;
        }

        DrawDestroyEffect();
        if (m_destroyTime < 1.2f) {
            DrawImpactParticles(now);
            DrawImpactFlash(now);
        }
        return;
    }

    // 通常時の自転
    m_rotation -= 0.01f;

    DrawGlowingEarth();
    DrawBarrier();
    DrawCracks(m_barrierCracks, false);
    DrawHits();
    DrawBarrierGrid(now);
    DrawBarrierRipples(now);
    DrawBarrierArcs(now);
    DrawImpactParticles(now);
    DrawImpactFlash(now);
}

// ========================================
// 地球の自転・発光
// ========================================
void Earth::DrawGlowingEarth() {

    VECTOR center = VGet(
        float(m_pos.x),
        float(m_pos.y),
        0
    );

    SetUseLighting(TRUE);
    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

    DrawTexturedSphere(
        center,
        float(m_size),
        32,
        m_earthTex,
        m_rotation
    );

    // 発光テクスチャ
    if (m_glowTex != -1) {

        SetUseLighting(FALSE);
        SetWriteZBuffer3D(FALSE);

        float glow =
            127.5f + 127.5f *
            sinf((GetNowCount() - m_glowStartTime) * 0.004f);

        Blend(Alpha(glow));

        DrawTexturedSphere(
            center,
            float(m_size) + 0.5f,
            32,
            m_glowTex,
            m_rotation
        );
    }

    Normal();

    SetUseLighting(TRUE);
    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);
}

// ========================================
// エネルギーバリア
// ========================================
void Earth::DrawBarrier() {

    VECTOR screenPos = ConvWorldPosToScreenPos(VGet(float(m_pos.x), float(m_pos.y), 0.0));
    
    int x = I(screenPos.x);
    int y = I(screenPos.y);

    int radius = I(float(m_size) + m_barrierOffset);

    float time =
        (GetNowCount() - m_glowStartTime) / 1000.0f;

    float hpRate = float(m_hp) / m_maxHp;

    float alpha = 160 + 40 * sinf(time * 2);

    // HP半分以下
    if (hpRate <= 0.5f)
        alpha += 50 * sinf(time * 20);

    // HP25%以下
    if (hpRate <= 0.25f)
        alpha += 70 * sinf(time * 35);

    int barrierAlpha = Alpha(alpha);

    // バリア内部の発光
    Blend(12);

    DrawCircle(
        x, y, radius,
        GetBarrierColor(),
        TRUE
    );

    // バリア外側の光
    for (int i = 6; i > 0; --i) {

        Blend(barrierAlpha / (i * 4));

        DrawCircle(
            x, y, radius + i,
            GetBarrierColor(),
            FALSE
        );
    }

    // バリア本体
    Blend(barrierAlpha);

    for (int i = 0; i < m_barrierThickness; ++i) {

        DrawCircle(
            x, y, radius - i,
            GetBarrierColor(),
            FALSE
        );
    }

    Blend(barrierAlpha / 2);

    DrawCircle(
        x, y, radius,
        GetBarrierColor(),
        FALSE
    );

    Normal();
}

// ========================================
// 亀裂の生成
// ========================================
void Earth::CreateCracks(
    std::vector<Crack>& cracks,
    float angle,
    float radius,
    int count,
    int time
) {

    Vector2 origin(
        m_pos.x + cosf(angle) * radius,
        m_pos.y + sinf(angle) * radius
    );

    // 亀裂が円の外に出ないようにする
    auto clip = [&](Vector2 p) {

        float x = float(p.x - m_pos.x);
        float y = float(p.y - m_pos.y);

        float distance = sqrtf(x * x + y * y);

        if (distance > radius && distance > 0) {

            p.x = m_pos.x + x * radius / distance;
            p.y = m_pos.y + y * radius / distance;
        }

        return p;
        };

    for (int i = 0; i < count; ++i) {

        Vector2 p = origin;

        float a =
            angle + DX_PI_F - 1.25f +
            2.5f * i / (count > 1 ? count - 1 : 1);

        int segments = 3 + GetRand(3);

        for (int j = 0; j < segments; ++j) {

            a += Random(-0.7f, 0.7f);

            float length =
                radius * Random(0.10f, 0.23f);

            Vector2 q = clip(Vector2(
                p.x + cosf(a) * length,
                p.y + sinf(a) * length
            ));

            cracks.push_back({
                p,
                q,
                time,
                j * 0.035f
                });

            // 亀裂の枝分かれ
            if (j > 0 && GetRand(99) < 45) {

                float branchAngle =
                    a + (GetRand(1) ? 1.0f : -1.0f);

                Vector2 end = clip(Vector2(
                    q.x + cosf(branchAngle) * length * 0.8f,
                    q.y + sinf(branchAngle) * length * 0.8f
                ));

                cracks.push_back({
                    q,
                    end,
                    time,
                    j * 0.035f + 0.06f
                    });
            }

            p = q;
        }
    }
}

// ========================================
// 亀裂の描画
// ========================================
void Earth::DrawCracks(
    const std::vector<Crack>& cracks,
    bool lava,
    float scale,
    float dx,
    float dy
) {

    int now = GetNowCount();

    for (const auto& crack : cracks) {

        float time =
            (now - crack.time) / 1000.0f - crack.delay;

        if (time < 0)
            continue;

        float progress =
            Clamp(time / (lava ? 0.18f : 0.06f));

        int x = I(float(crack.a.x) + dx);
        int y = I(float(crack.a.y) + dy);

        int endX = I(float(
            crack.a.x +
            (crack.b.x - crack.a.x) * progress
            ) + dx);

        int endY = I(float(
            crack.a.y +
            (crack.b.y - crack.a.y) * progress
            ) + dy);

        int alpha = Alpha(
            (110 + 145 * (1 - Clamp(time / 0.35f))) *
            scale
        );

        // 地球表面の溶岩亀裂
        if (lava) {

            Normal();

            DrawLine(
                x, y, endX, endY,
                GetColor(35, 8, 3), 5
            );

            Blend(alpha / 2);

            DrawLine(
                x, y, endX, endY,
                GetColor(255, 35, 0), 4
            );

            Blend(alpha);

            DrawLine(
                x, y, endX, endY,
                GetColor(255, 180, 35), 2
            );
        }

        // バリアの亀裂
        else {

            Blend(alpha / 3);

            DrawLine(
                x, y, endX, endY,
                GetColor(30, 150, 255), 4
            );

            Blend(alpha);

            DrawLine(
                x, y, endX, endY,
                GetColor(210, 245, 255), 1
            );
        }
    }

    Normal();
}

// ========================================
// 被弾処理（ダメージのみ）
// ========================================
void Earth::OnHit(int damage) {

    float angle = Random(0, DX_TWO_PI_F);

    OnHit(
        damage,
        Vector2(
            m_pos.x + cosf(angle) * m_size,
            m_pos.y + sinf(angle) * m_size
        )
    );
}

// ========================================
// 被弾処理（ダメージ・座標）
// ========================================
void Earth::OnHit(
    int damage,
    Vector2 meteoritePos
) {

    if (m_isDestroying ||
        m_destroyEffectEnd ||
        damage <= 0)
        return;

    int actualDamage =
        damage > m_hp ? m_hp : damage;

    m_hp -= actualDamage;

    float angle = atan2f(
        float(meteoritePos.y - m_pos.y),
        float(meteoritePos.x - m_pos.x)
    );

    float radius =
        float(m_size) + m_barrierOffset;

    int now = GetNowCount();

    int count =
        3 + I(4 * (1 - float(m_hp) / m_maxHp))
        + actualDamage - 1;

    if (count > 12)
        count = 12;

    CreateCracks(
        m_barrierCracks,
        angle,
        radius,
        count,
        now
    );

    m_hits.push_back({

        Vector2(
            m_pos.x + cosf(angle) * radius,
            m_pos.y + sinf(angle) * radius
        ),

        angle,
        now
        });

    m_barrierCollapseDirection = VGet(cosf(angle), sinf(angle), 0);
    CreateImpactEffects(angle, actualDamage, now);

    SoundManager::PlaySE(SoundManager::SoundID::EarthShieldBreak);

    // HPが0になったら崩壊開始
    if (m_hp <= 0) {
        StartDestroyEffect();
    }
}

// ========================================
// 被弾エフェクト
// ========================================
void Earth::DrawHits() {

    int now = GetNowCount();

    for (auto it = m_hits.begin();
        it != m_hits.end();) {

        float time =
            (now - it->time) / 1000.0f;

        if (time >= 0.6f) {

            it = m_hits.erase(it);
            continue;
        }

        float progress = Clamp(time / 0.6f);

        int x = I(float(it->pos.x));
        int y = I(float(it->pos.y));

        Blend(Alpha(255 * (1 - progress)));

        int radius = I(4 + 15 * progress);

        DrawCircle(
            x, y, radius,
            GetColor(30, 150, 255),
            TRUE
        );

        DrawCircle(
            x, y, radius / 2 + 1,
            GetColor(230, 250, 255),
            TRUE
        );

        DrawCircle(
            x, y, I(3 + 35 * progress),
            GetColor(100, 210, 255),
            FALSE
        );

        // 被弾時の火花
        for (int i = 0; i < 20; ++i) {

            float angle =
                it->angle - DX_PI_F / 2 +
                DX_PI_F * i / 19;

            float distance =
                time * (40 + i % 7 * 20);

            int px = x + I(cosf(angle) * distance);
            int py = y + I(sinf(angle) * distance);

            DrawLine(
                px - I(cosf(angle) * 5),
                py - I(sinf(angle) * 5),
                px,
                py,
                GetColor(150, 230, 255),
                2
            );
        }

        ++it;
    }

    Normal();
}

// ========================================
// パーティクル生成
// ========================================
void Earth::MakeParticles(
    std::vector<Particle>& particles,
    int count,
    float speed,
    float size
) {

    particles.clear();
    particles.reserve(count);

    for (int i = 0; i < count; ++i) {

        particles.push_back({

            Random(0, DX_TWO_PI_F),

            Random(speed * 0.25f, speed),

            Random(size * 0.25f, size),

            Random(-8, 8),

            Random(0, 0.25f)
            });
    }
}

// ========================================
// パーティクル描画
// kind 0 : バリア破片
// kind 1 : 岩石
// kind 2 : 火の粉
// ========================================
void Earth::DrawParticles(
    const std::vector<Particle>& particles,
    float time,
    float duration,
    float radius,
    int kind
) {

    for (const auto& particle : particles) {

        float age = time - particle.delay;

        if (age < 0 || age >= duration)
            continue;

        float progress = Clamp(age / duration);

        float distance =
            radius +
            particle.speed * age *
            (1 - 0.35f * progress);

        float x =
            float(m_pos.x) +
            cosf(particle.angle) * distance;

        float y =
            float(m_pos.y) +
            sinf(particle.angle) * distance;

        float size =
            particle.size * (1 - 0.65f * progress);

        float angle =
            particle.angle + particle.spin * age;

        int alpha =
            Alpha(255 * (1 - progress));

        // 火の粉
        if (kind == 2) {

            Blend(alpha);

            DrawLine(
                I(x - cosf(particle.angle) * size * 4),
                I(y - sinf(particle.angle) * size * 4),
                I(x),
                I(y),
                GetColor(255, 110, 20),
                1
            );

            DrawCircle(
                I(x),
                I(y),
                I(size) + 1,
                GetColor(255, 220, 100),
                TRUE
            );

            continue;
        }

        // 不規則な三角形の破片
        int x1 = I(x + cosf(angle) * size);
        int y1 = I(y + sinf(angle) * size);

        int x2 = I(
            x + cosf(angle + 2.0f) * size * 0.7f
        );

        int y2 = I(
            y + sinf(angle + 2.0f) * size * 0.7f
        );

        int x3 = I(
            x + cosf(angle + 4.3f) * size
        );

        int y3 = I(
            y + sinf(angle + 4.3f) * size
        );

        // バリアのガラス状破片
        if (kind == 0) {

            Blend(alpha / 3);

            DrawTriangle(
                x1, y1, x2, y2, x3, y3,
                GetColor(40, 160, 255),
                TRUE
            );

            Blend(alpha);

            DrawTriangle(
                x1, y1, x2, y2, x3, y3,
                GetColor(200, 245, 255),
                FALSE
            );
        }

        // 地球の岩石破片
        else {

            SetDrawBlendMode(
                DX_BLENDMODE_ALPHA,
                alpha
            );

            DrawTriangle(
                x1, y1, x2, y2, x3, y3,
                GetColor(85, 48, 35),
                TRUE
            );

            Blend(alpha);

            DrawLine(
                x1, y1, x2, y2,
                GetColor(255, 100, 20),
                1
            );
        }
    }

    Normal();
}

// ========================================
// 地球内部の核
// ========================================
void Earth::DrawCore(
    float x,
    float y,
    float radius,
    float power
) {

    power = Clamp(power);

    if (radius < 1)
        return;

    // 核の周囲の発光
    for (int i = 12; i >= 1; --i) {

        Blend(Alpha(12 * power));

        DrawCircle(
            I(x),
            I(y),
            I(radius + i * 3),
            GetColor(255, 55, 0),
            TRUE
        );
    }

    // 赤色の外核
    Blend(Alpha(230 * power));

    DrawCircle(
        I(x),
        I(y),
        I(radius),
        GetColor(255, 70, 5),
        TRUE
    );

    // オレンジ色の内核
    DrawCircle(
        I(x),
        I(y),
        I(radius * 0.7f),
        GetColor(255, 155, 25),
        TRUE
    );

    // 白熱した中心部分
    DrawCircle(
        I(x),
        I(y),
        I(radius * 0.35f),
        GetColor(255, 250, 190),
        TRUE
    );

    Normal();
}

// ========================================
// 衝撃波
// ========================================
void Earth::DrawShock(
    float radius,
    int alpha,
    unsigned int color
) {

    Blend(alpha);

    for (int i = 0; i < 3; ++i) {

        DrawCircle(
            I(float(m_pos.x)),
            I(float(m_pos.y)),
            I(radius) + i,
            color,
            FALSE
        );
    }

    Normal();
}

// ========================================
// 地球崩壊開始
// ========================================
void Earth::StartDestroyEffect() {

    m_isDestroying = true;
    m_destroyEffectEnd = false;

    m_destroyStartTime = GetNowCount();
    m_destroyTime = 0;

    m_lavaCracks.clear();

    // 地球表面の溶岩亀裂を生成
    for (int i = 0; i < 7; ++i) {

        CreateCracks(
            m_lavaCracks,
            i * DX_TWO_PI_F / 7,
            float(m_size),
            3,
            m_destroyStartTime + I(m_barrierCollapseDuration * 1000) + i * 170
        );
    }

    // バリアの微細破片
    MakeParticles(
        m_glass,
        m_glassCount,
        210,
        9
    );

    // 岩石の破片：300個
    MakeParticles(
        m_rocks,
        m_rockCount,
        260,
        13
    );

    // 火の粉
    MakeParticles(
        m_sparks,
        m_sparkCount,
        340,
        3
    );

    // 地殻の分割点と立体岩石を準備する
    GenerateCrustSeeds();
    GenerateRockFragments();
    GenerateExplosionEffects();
    GenerateBarrierCollapseEffects();
    // 地殻メッシュは自転停止後に生成する
    m_crustFragments.clear();
}

// ========================================
// 地球崩壊演出
// ========================================
// ========================================
// 通常の3D球体描画
// ========================================
void Earth::DrawTexturedSphere(
    VECTOR center,
    float radius,
    int divNum,
    int grHandle,
    float rotY
) {

    DrawShell(
        center,
        radius,
        divNum,
        grHandle,
        rotY,
        0
    );
}

// ========================================
// 3D球体・地殻分離描画
// ========================================
void Earth::DrawShell(
    VECTOR center,
    float radius,
    int divisions,
    int texture,
    float rotation,
    float separation
) {

    if (texture == -1 ||
        divisions < 1 ||
        divisions > 64)
        return;

    // マテリアル設定
    MATERIALPARAM material = {};

    material.Diffuse =
        GetColorF(1, 1, 1, 1);

    material.Specular =
        GetColorF(0.2f, 0.2f, 0.2f, 1);

    material.Ambient =
        GetColorF(0.3f, 0.3f, 0.3f, 1);

    material.Emissive =
        GetColorF(0, 0, 0, 0);

    material.Power = 10;

    SetMaterialParam(material);

    // 頂点とインデックスをまとめて管理
    std::vector<VERTEX3D> vertices;
    std::vector<unsigned short> indices;

    vertices.reserve(
        divisions * divisions * 8
    );

    indices.reserve(
        divisions * divisions * 12
    );

    for (int i = 0; i < divisions; ++i) {

        for (int j = 0; j < divisions * 2; ++j) {

            float v1 = float(i) / divisions;
            float v2 = float(i + 1) / divisions;

            float u1 =
                float(j) / (divisions * 2);

            float u2 =
                float(j + 1) / (divisions * 2);

            float theta =
                DX_PI_F * (v1 + v2) * 0.5f;

            float phi =
                DX_TWO_PI_F * (u1 + u2) *
                0.5f + rotation;

            // 地殻の分離方向
            VECTOR direction = VGet(

                sinf(theta) * cosf(phi),

                cosf(theta),

                sinf(theta) * sinf(phi)
            );

            // 破片ごとに分離距離を変える
            float variation =
                0.65f +
                0.35f * sinf(float(i * 19 + j * 37));

            VECTOR offset = VScale(
                direction,
                separation * variation
            );

            float uv[4][2] = {

                { u1, v1 },
                { u2, v1 },
                { u1, v2 },
                { u2, v2 }
            };

            unsigned short base =
                static_cast<unsigned short>(
                    vertices.size()
                    );

            // ポリゴンの頂点を生成
            for (int k = 0; k < 4; ++k) {

                float th =
                    DX_PI_F * uv[k][1];

                float ph =
                    DX_TWO_PI_F * uv[k][0] +
                    rotation;

                VECTOR normal = VGet(

                    sinf(th) * cosf(ph),

                    cosf(th),

                    sinf(th) * sinf(ph)
                );

                VERTEX3D vertex = {};

                vertex.pos = VAdd(
                    VAdd(
                        center,
                        VScale(normal, radius)
                    ),
                    offset
                );

                vertex.norm = normal;

                vertex.dif =
                    GetColorU8(255, 255, 255, 255);

                vertex.spc =
                    GetColorU8(0, 0, 0, 0);

                vertex.u = uv[k][0];
                vertex.v = uv[k][1];

                vertices.push_back(vertex);
            }

            unsigned short local[6] = {

                0, 1, 2,
                2, 1, 3
            };

            for (int k = 0; k < 6; ++k) {

                indices.push_back(
                    static_cast<unsigned short>(
                        base + local[k]
                        )
                );
            }
        }
    }

    // 全ポリゴンをまとめて描画
    DrawPolygonIndexed3D(

        vertices.data(),

        static_cast<int>(vertices.size()),

        indices.data(),

        static_cast<int>(indices.size() / 3),

        texture,

        TRUE
    );
}

// 3Dメッシュ生成用の補助関数
// 3D mesh helpers
namespace {
    // 外積：面の法線や回転計算に使用する
    VECTOR Cross(VECTOR a, VECTOR b) { return VGet(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
    // 内積：方向の近さや回転計算に使用する
    float Dot(VECTOR a, VECTOR b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    // ベクトルを単位ベクトルに変換する
    VECTOR Unit(VECTOR a) { float l = sqrtf(Dot(a, a));return l > 0.00001f ? VScale(a, 1 / l) : VGet(0, 1, 0); }
    // 座標・法線・UV・色を持つ頂点を生成する
    VERTEX3D Vertex(VECTOR p, VECTOR n, float u, float v, int r, int g, int b) { VERTEX3D a = {};a.pos = p;a.norm = n;a.u = u;a.v = v;a.dif = GetColorU8(r, g, b, 255);a.spc = GetColorU8(0, 0, 0, 0);return a; }
    // 三角形の頂点とインデックスを追加する
    void Tri(std::vector<VERTEX3D>& v, std::vector<unsigned short>& idx, VERTEX3D a, VERTEX3D b, VERTEX3D c) { unsigned short k = static_cast<unsigned short>(v.size());v.push_back(a);v.push_back(b);v.push_back(c);idx.push_back(k);idx.push_back(k + 1);idx.push_back(k + 2); }
    // 頂点とインデックスを使ってメッシュを描画する
    void Mesh(std::vector<VERTEX3D>& v, std::vector<unsigned short>& i, int tex) { if (!v.empty() && !i.empty())DrawPolygonIndexed3D(v.data(), int(v.size()), i.data(), int(i.size() / 3), tex, TRUE); }
}

// 崩壊演出中かどうかを取得する
bool Earth::IsDestroying() const { return m_isDestroying; }

// 崩壊開始からの経過秒数を取得する
float Earth::GetDestroyTime() const { return m_destroyTime; }

// 球面座標を3D座標へ変換する
VECTOR Earth::GetSpherePosition(float theta, float phi, float radius) const { return VGet(radius * sinf(theta) * cosf(phi), radius * cosf(theta), radius * sinf(theta) * sinf(phi)); }

// ロドリゲスの回転公式で任意の軸を中心に回転する
VECTOR Earth::RotateAroundAxis(VECTOR p, VECTOR axis, float a) const { axis = Unit(axis);return VAdd(VAdd(VScale(p, cosf(a)), VScale(Cross(axis, p), sinf(a))), VScale(axis, Dot(axis, p) * (1 - cosf(a)))); }

// 破片の中心を基準に回転し、移動量を加える
VECTOR Earth::TransformFragmentVertex(VECTOR p, VECTOR center, VECTOR movement, VECTOR axis, float a) const { return VAdd(VAdd(center, movement), RotateAroundAxis(VSub(p, center), axis, a)); }

// 地殻の分割基準点を球面上に分散させる
void Earth::GenerateCrustSeeds() {
    m_crustSeeds.clear();
    for (int i = 0;i < m_crustCount;++i) { float y = 1 - 2 * (i + .5f) / m_crustCount;float a = i * 2.399963f + Random(-.25f, .25f);float r = sqrtf(1 - y * y);CrustSeed s = {};s.direction = Unit(VGet(r * cosf(a), y, r * sinf(a)));s.delay = Random(0, .55f);s.speed = Random(.7f, 1.5f);s.thickness = m_crustThickness * Random(.75f, 1.25f);m_crustSeeds.push_back(s); }
}

// 内積が最大の基準点を選び、最も近い領域を取得する
int Earth::FindNearestCrustSeed(VECTOR d) const { int best = 0;float score = -2;for (int i = 0;i<int(m_crustSeeds.size());++i) { float q = Dot(d, m_crustSeeds[i].direction);if (q > score) { score = q;best = i; } }return best; }

// 球体の三角形を近い基準点ごとにまとめ、不規則な地殻を生成する
void Earth::GenerateCrustFragments() {
    m_crustFragments.clear();m_crustFragments.resize(m_crustSeeds.size());float r = float(m_size);int n = m_crustDivisions;
    // 各地殻の中心・速度・回転軸・厚み・開始遅延を設定する
    for (int i = 0;i<int(m_crustFragments.size());++i) { auto& f = m_crustFragments[i];auto& s = m_crustSeeds[i];f.id = i;f.direction = s.direction;f.center = VScale(s.direction, r);f.velocity = VScale(s.direction, r * s.speed);f.rotationAxis = Unit(VGet(Random(-1, 1), Random(-1, 1), Random(-1, 1)));f.rotationSpeed = Random(-1.5f, 1.5f);f.thickness = s.thickness * r;f.delay = s.delay;f.separationSpeed = s.speed;f.size = r;f.heat = Random(.6f, 1); }
    for (int i = 0;i < n;++i)for (int j = 0;j < 2 * n;++j) {
        // 緯度と経度からUV座標を計算する
        float uv[4][2] = { { float(j) / (2 * n),float(i) / n },{ float(j + 1) / (2 * n),float(i) / n },{ float(j) / (2 * n),float(i + 1) / n },{ float(j + 1) / (2 * n),float(i + 1) / n } };VERTEX3D v[4];
        // 地球の自転角度を反映した表面頂点を生成する
        for (int k = 0;k < 4;++k) { VECTOR d = GetSpherePosition(uv[k][1] * DX_PI_F, uv[k][0] * DX_TWO_PI_F + m_rotation, 1);v[k] = Vertex(VScale(d, r), d, uv[k][0], uv[k][1], 255, 255, 255); }
        int ids[2][3] = { { 0,1,2 },{ 2,1,3 } };
        // 三角形の平均方向から所属する地殻を決める
        for (auto& t : ids) { VECTOR d = Unit(VAdd(VAdd(v[t[0]].norm, v[t[1]].norm), v[t[2]].norm));auto& f = m_crustFragments[FindNearestCrustSeed(d)];Tri(f.outerVertices, f.outerIndices, v[t[0]], v[t[1]], v[t[2]]); }
    }
    // 各地殻に裏面と側面を追加する
    for (auto& f : m_crustFragments)BuildCrustThickness(f);
}

// 地殻の厚み生成：外面・内面・境界の側面を構築する
void Earth::BuildCrustThickness(CrustFragment& f) {
    // 経度の継ぎ目も含めて同一頂点を識別し、境界辺だけを閉じる。
    // 同じ位置の頂点を識別し、共有する辺を調べる
    using Key = std::pair<int, int>;std::map<Key, std::pair<int, std::pair<int, int>>> edges;std::map<std::pair<int, std::pair<int, int>>, int> ids;std::vector<int> weld;
    for (auto& v : f.outerVertices) { auto p = v.pos;auto key = std::make_pair(int(roundf(p.x * 1000)), std::make_pair(int(roundf(p.y * 1000)), int(roundf(p.z * 1000))));int id = int(ids.size());auto result = ids.emplace(key, id);weld.push_back(result.first->second); }
    // 法線の逆方向に厚み分だけ移動して内側の頂点を作る
    auto inner = [&](VERTEX3D v) {v.pos = VSub(v.pos, VScale(v.norm, f.thickness));v.norm = VScale(v.norm, -1);v.dif = GetColorU8(150, 48, 12, 255);return v;};
    // 内面を生成し、各辺の出現回数を記録する
    for (int i = 0;i<int(f.outerVertices.size());i += 3) { auto a = f.outerVertices[i], b = f.outerVertices[i + 1], c = f.outerVertices[i + 2];Tri(f.innerVertices, f.innerIndices, inner(c), inner(b), inner(a));for (int k = 0;k < 3;++k) { int x = i + k, y = i + (k + 1) % 3;int u = weld[x], v = weld[y];if (u == v)continue;Key key = u < v ? Key(u, v) : Key(v, u);auto& e = edges[key];++e.first;e.second = { x,y }; } }
    // 1回だけ出現する境界辺に側面を作る
    for (auto& e : edges) { if (e.second.first != 1)continue;auto a = f.outerVertices[e.second.second.first], b = f.outerVertices[e.second.second.second], c = inner(a), d = inner(b);VECTOR n = Unit(Cross(VSub(b.pos, a.pos), VSub(c.pos, a.pos)));a.norm = b.norm = c.norm = d.norm = n;a.dif = b.dif = GetColorU8(85, 38, 20, 255);c.dif = d.dif = GetColorU8(255, 100, 15, 255);Tri(f.sideVertices, f.sideIndices, b, a, c);Tri(f.sideVertices, f.sideIndices, b, c, d); }
}

// 3D地殻描画：破片ごとに時間差をつけて移動・回転させる
void Earth::DrawCrustFragments(float time, float separation, float heat) {
    VECTOR origin = VGet(float(m_pos.x), float(m_pos.y), 0);Normal();SetUseZBuffer3D(TRUE);SetWriteZBuffer3D(TRUE);
    // 遅延時間を差し引いて破片の移動量と回転角を計算する
    for (auto& f : m_crustFragments) {
        float age = Clamp(time - f.delay, 0, 5);float a = f.rotationSpeed * age * .6f;VECTOR move = VAdd(origin, VScale(f.velocity, age * separation));
        // 頂点と法線を変換し、内面には赤熱色を設定する
        auto draw = [&](const std::vector<VERTEX3D>& src, std::vector<unsigned short>& idx, int tex, bool hot) {auto v = src;for (auto& p : v) { p.pos = TransformFragmentVertex(p.pos, f.center, move, f.rotationAxis, a);p.norm = RotateAroundAxis(p.norm, f.rotationAxis, a);if (hot && tex != -1)p.dif = GetColorU8(255, Alpha(45 + heat * f.heat * 125), 20, 255); }SetUseLighting(hot ? FALSE : TRUE);Mesh(v, idx, tex);};
        // 外面は地球画像、内面と側面は頂点色で描画する
        draw(f.outerVertices, f.outerIndices, m_earthTex, false);draw(f.innerVertices, f.innerIndices, -1, true);draw(f.sideVertices, f.sideIndices, -1, true);
    }SetUseLighting(TRUE);
}

// 立体岩石を生成し、位置・速度・回転軸・寿命を設定する
void Earth::GenerateRockFragments() { m_rockFragments.clear();for (int i = 0;i < m_rockFragmentCount;++i) { RockFragment f = {};VECTOR d = Unit(VGet(Random(-1, 1), Random(-1, 1), Random(-1, 1)));f.position = VScale(d, float(m_size) * Random(.65f, 1));f.velocity = VScale(d, Random(25, 120));f.rotationAxis = Unit(VGet(Random(-1, 1), Random(-1, 1), Random(-1, 1)));f.rotationSpeed = Random(-5, 5);f.size = Random(2, 8);f.delay = Random(0, .8f);f.heat = Random(.3f, 1);f.lifeTime = Random(3.5f, 7.5f);BuildRockMesh(f);m_rockFragments.push_back(f); } }

// 8面体の頂点をランダムに変形させて岩石の形を作る
void Earth::BuildRockMesh(RockFragment& f) { VECTOR p[6] = { VGet(1,0,0),VGet(-1,0,0),VGet(0,1,0),VGet(0,-1,0),VGet(0,0,1),VGet(0,0,-1) };for (auto& v : p)v = VScale(v, f.size * Random(.6f, 1.4f));int faces[8][3] = { { 0,2,4 },{ 4,2,1 },{ 1,2,5 },{ 5,2,0 },{ 4,3,0 },{ 1,3,4 },{ 5,3,1 },{ 0,3,5 } };for (auto& t : faces) { VECTOR a = p[t[0]], b = p[t[1]], c = p[t[2]], n = Unit(Cross(VSub(b, a), VSub(c, a)));Tri(f.vertices, f.indices, Vertex(a, n, 0, 0, 100, 55, 30), Vertex(b, n, 0, 0, 160, 75, 30), Vertex(c, n, 0, 0, 85, 45, 25)); } }

// 立体岩石を回転・移動・縮小させて描画する
void Earth::DrawRockFragments(float time) { Normal();SetUseLighting(TRUE);SetUseZBuffer3D(TRUE);SetWriteZBuffer3D(TRUE);for (auto& f : m_rockFragments) { float age = time - f.delay;if (age < 0 || age >= f.lifeTime)continue;auto v = f.vertices;VECTOR pos = VAdd(VGet(float(m_pos.x), float(m_pos.y), 0), VAdd(f.position, VScale(f.velocity, age)));for (auto& p : v) { p.pos = VAdd(pos, RotateAroundAxis(VScale(p.pos, 1 - .6f * age / f.lifeTime), f.rotationAxis, age * f.rotationSpeed));p.norm = RotateAroundAxis(p.norm, f.rotationAxis, age * f.rotationSpeed); }Mesh(v, f.indices, -1); } }

// 照明を無効にして単色の3D球体を描画する（intensityは現状未使用）
void Earth::DrawEmissiveSphere(VECTOR center, float radius, int divisions, unsigned int color, float intensity) { SetUseLighting(FALSE);SetUseZBuffer3D(TRUE);SetWriteZBuffer3D(TRUE);Normal();DrawSphere3D(center, radius, divisions, color, GetColor(0, 0, 0), TRUE);SetUseLighting(TRUE); }

// マントルの色を熱量に応じて変える
void Earth::DrawMantle(VECTOR c, float r, float h) { DrawEmissiveSphere(c, r, 24, GetColor(Alpha(150 + 105 * h), Alpha(30 + 75 * h), 8), h); }

// 外核を橙色の球体で表現する
void Earth::DrawOuterCore(VECTOR c, float r, float h) { DrawEmissiveSphere(c, r, 24, GetColor(255, Alpha(100 + 100 * h), 30), h); }

// 内核を白熱した色の球体で表現する
void Earth::DrawInnerCore(VECTOR c, float r, float h) { DrawEmissiveSphere(c, r, 24, GetColor(255, 245, 170), h); }

// 分離の進行度に応じて内部の球体を段階的に切り替える
void Earth::DrawEarthInterior(VECTOR c, float time, float separation, float heat) { float r = float(m_size);float p = Clamp(separation);if (p < .65f)DrawMantle(c, r * m_mantleRadius * (1 - p * .55f), heat);else if (p < .9f)DrawOuterCore(c, r * m_outerCoreRadius * (1 - (p - .65f)), heat);else DrawInnerCore(c, r * m_innerCoreRadius * (1 + heat), heat); }

// 溶岩亀裂の発光を描画する
void Earth::DrawMagmaGlow(float time, float power) { DrawCracks(m_lavaCracks, true, power); }

// 16方向にエネルギー光線を描画する
void Earth::DrawEnergyRays(float time, float power) { Blend(Alpha(160 * power));for (int i = 0;i < 16;++i) { float a = i * DX_TWO_PI_F / 16 + time * .1f;float len = float(m_size) * (1 + power * (2 + i % 3));DrawLine(I(float(m_pos.x)), I(float(m_pos.y)), I(float(m_pos.x) + cosf(a) * len), I(float(m_pos.y) + sinf(a) * len), GetColor(255, 210, 100), 2); }Normal(); }

// 時間差をつけて9個の爆発光を描画する
void Earth::DrawChainExplosions(float time) { for (int i = 0;i < 9;++i) { float a = time - i * .075f;if (a >= 0 && a < .65f) { float d = float(m_size) * (.4f + i % 3 * .45f), angle = i * 2.39996f;DrawCore(float(m_pos.x) + cosf(angle) * d, float(m_pos.y) + sinf(angle) * d, 8 + a * 55, (1 - a / .65f) * .7f); } } }

// 画面全体に加算合成で閃光を重ねる
void Earth::DrawScreenFlash(float power) { int w = 0, h = 0;GetDrawScreenSize(&w, &h);Blend(Alpha(230 * Clamp(power)));DrawBox(0, 0, w, h, GetColor(255, 245, 225), TRUE);Normal(); }

// 黒い矩形の透明度を上げて暗転する
void Earth::DrawFadeOut(float p) { int w = 0, h = 0;GetDrawScreenSize(&w, &h);SetDrawBlendMode(DX_BLENDMODE_ALPHA, Alpha(255 * Clamp(p)));DrawBox(0, 0, w, h, GetColor(0, 0, 0), TRUE);Normal(); }

// 第1段階（0～2秒）：バリア粉砕・衝撃波・閃光
void Earth::DrawBarrierCollapse(float t) {
    m_rotation -= .005f;
    DrawGlowingEarth();
    DrawRemainingBarrierCells(t);
    DrawBarrierShards(t);
    DrawBarrierOverload(t);
    DrawBarrierCollapseArcs(t);
    DrawBarrierCollapseParticles(t);
    DrawBarrierCollapseWaves(t);
    if (t >= m_barrierFractureStart)
        DrawParticles(m_glass, t - m_barrierFractureStart, 1.0f, float(m_size) + m_barrierOffset, 0);
    DrawHits();
    DrawScreenFlash(.45f * (1 - Clamp(fabsf(t - m_barrierFractureStart) / .12f)));
}

// 第2段階（2～3.5秒）：地球の振動と溶岩亀裂
void Earth::DrawCrustCracking(float t) { float p = Clamp(t / 1.5f), dx = sinf(t * 60) * p * 8, dy = cosf(t * 73) * p * 8;m_rotation -= 0.006f * (1 - p);SetUseLighting(TRUE);SetUseZBuffer3D(TRUE);SetWriteZBuffer3D(TRUE);DrawTexturedSphere(VGet(float(m_pos.x) + dx, float(m_pos.y) + dy, 0), float(m_size), 32, m_earthTex, m_rotation);DrawCracks(m_lavaCracks, true, .65f + .35f * p, dx, dy); }

// 第3段階（3.5～5秒）：地殻の剥離と内部の露出
void Earth::DrawCrustSeparation(float t) { if (m_crustFragments.empty()) GenerateCrustFragments();float p = Clamp(t / 1.5f);DrawEarthInterior(VGet(float(m_pos.x), float(m_pos.y), 0), t, p, .7f);DrawCrustFragments(t, 1, .7f);DrawRockFragments(t);DrawParticles(m_rocks, t, 2.5f, float(m_size) * .7f, 1); }

// 第4段階（5～6秒）：核の発光とエネルギー光線
void Earth::DrawCoreOverload(float t) { if (m_crustFragments.empty()) GenerateCrustFragments();float p = Clamp(t);DrawEarthInterior(VGet(float(m_pos.x), float(m_pos.y), 0), t, 1, p);DrawCrustFragments(t + 1.5f, 1, .7f + .3f * p);DrawRockFragments(t + 1.5f);DrawEnergyRays(t, p);DrawCore(float(m_pos.x), float(m_pos.y), float(m_size) * (.25f + p * .45f), p); }

// 第5段階（6～8秒）：大爆発・多重衝撃波・破片飛散
void Earth::DrawPlanetExplosion(float t) {
    DrawExplosionAfterglow(t);
    DrawExplosionDebris(t);
    DrawExplosionFireball(t);
    DrawExplosionPlasma(t);
    DrawExplosionWaves(t);
    DrawParticles(m_sparks, t, 3.5f, float(m_size) * 0.6f, 2);
    if (t < m_explosionFlashDuration)
        DrawScreenFlash(1 - Clamp(t / m_explosionFlashDuration));
}

// 第6段階（8～11秒）：爆発の残りと暗転
void Earth::DrawAftermath(float t) {
    DrawPlanetExplosion(t + m_explosionDuration);
    float absoluteTime = t + m_explosionStart + m_explosionDuration;
    DrawFadeOut((absoluteTime - m_explosionFadeStart) / (m_destroyDuration - m_explosionFadeStart));
}

// 経過時間に応じて6段階の崩壊演出を切り替える
void Earth::DrawDestroyEffect() {
    float t = m_destroyTime;
    if (t < m_barrierCollapseDuration) DrawBarrierCollapse(t);
    else if (t < m_barrierCollapseDuration + 1.5f) DrawCrustCracking(t - m_barrierCollapseDuration);
    else if (t < m_barrierCollapseDuration + 3) DrawCrustSeparation(t - m_barrierCollapseDuration - 1.5f);
    else if (t < m_explosionStart) DrawCoreOverload(t - m_barrierCollapseDuration - 3);
    else if (t < m_explosionStart + m_explosionDuration) DrawPlanetExplosion(t - m_explosionStart);
    else DrawAftermath(t - m_explosionStart - m_explosionDuration);
}


// ========================================
// 球面に投影する六角形のエネルギーセル
// 正面半球を平面六角格子から球面へ投影する
// ========================================
void Earth::GenerateBarrierCells() {
    m_barrierCells.clear();
    const float step = 1.0f / (m_barrierGridDetail > 0 ? m_barrierGridDetail : 1);
    for (int row = -2 * m_barrierGridDetail; row <= 2 * m_barrierGridDetail; ++row) {
        for (int col = -2 * m_barrierGridDetail; col <= 2 * m_barrierGridDetail; ++col) {
            float x = (col + (row % 2 != 0 ? .5f : 0)) * step * 1.73205f;
            float y = row * step * 1.5f;
            if (x * x + y * y >= 1) continue;
            BarrierCell cell;
            cell.center = VGet(x, y, -sqrtf(1 - x * x - y * y));
            for (int k = 0;k < 6;++k) {
                float a = DX_TWO_PI_F * k / 6 + DX_PI_F / 6;
                float u = x + cosf(a) * step, v = y + sinf(a) * step;
                float d = sqrtf(u * u + v * v);
                if (d > .999f) { u *= .999f / d;v *= .999f / d; }
                cell.corners.push_back(VGet(u, v, -sqrtf(Clamp(1 - u * u - v * v))));
            }
            m_barrierCells.push_back(cell);
        }
    }
}

// 耐久値に応じて青から赤へ変化させる
unsigned int Earth::GetBarrierColor() const {
    float hp = float(m_hp) / m_maxHp;
    if (hp > .75f) return GetColor(65, 175, 255);
    if (hp > .5f) return GetColor(145, 220, 255);
    if (hp > .25f) return GetColor(255, 195, 55);
    return GetColor(255, 65, 40);
}

// 衝突点から伝わる波の角距離を計算し、局所的に半径を変える
float Earth::GetBarrierDisplacement(VECTOR direction, int now) const {
    float displacement = 0;
    for (const auto& ripple : m_barrierRipples) {
        float age = (now - ripple.startTime) / 1000.0f;
        if (age < 0 || age >= m_rippleDuration) continue;
        float distance = acosf(Clamp(Dot(direction, ripple.direction), -1, 1));
        float offset = distance - age * 4.5f;
        displacement += m_barrierDeformAmount * ripple.strength * (1 - age / m_rippleDuration) * expf(-offset * offset * 18) * cosf(offset * 12);
    }
    return Clamp(displacement, -m_barrierDeformAmount, m_barrierDeformAmount);
}

// 球面の六角格子を画面へ投影。衝突付近ほど明るく描く
void Earth::DrawBarrierGrid(int now) {
    float radius = float(m_size) + m_barrierOffset;
    for (const auto& cell : m_barrierCells) {
        float light = 0;
        for (const auto& ripple : m_barrierRipples) {
            float age = (now - ripple.startTime) / 1000.0f;
            float d = acosf(Clamp(Dot(cell.center, ripple.direction), -1, 1)) - age * 4.5f;
            light += expf(-d * d * 20) * Clamp(1 - age / m_rippleDuration) * ripple.strength;
        }
        Blend(Alpha(15 + light * 180));
        for (std::size_t k = 0;k < cell.corners.size();++k) {
            VECTOR a = cell.corners[k], b = cell.corners[(k + 1) % cell.corners.size()];
            float ra = radius + GetBarrierDisplacement(a, now), rb = radius + GetBarrierDisplacement(b, now);
            DrawLine(I(float(m_pos.x) + a.x * ra), I(float(m_pos.y) + a.y * ra), I(float(m_pos.x) + b.x * rb), I(float(m_pos.y) + b.y * rb), GetBarrierColor(), 1);
        }
    }
    Normal();
}

// 衝突方向を軸にした球面上の円を波紋として描く
void Earth::DrawBarrierRipples(int now) {
    for (const auto& ripple : m_barrierRipples) {
        float age = (now - ripple.startTime) / 1000.0f;
        float angle = age * 3.8f;
        if (age < 0 || age >= m_rippleDuration || angle >= DX_PI_F)continue;
        VECTOR d = ripple.direction, u = Unit(Cross(d, VGet(0, 0, 1))), v = Unit(Cross(d, u));
        Blend(Alpha(230 * (1 - age / m_rippleDuration) * ripple.strength));
        VECTOR previous = {}; bool visible = false;
        for (int i = 0;i <= 64;++i) {
            float a = DX_TWO_PI_F * i / 64;
            VECTOR q = VAdd(VScale(d, cosf(angle)), VScale(VAdd(VScale(u, cosf(a)), VScale(v, sinf(a))), sinf(angle)));
            float r = float(m_size) + m_barrierOffset + GetBarrierDisplacement(q, now);
            VECTOR p = VScale(q, r);
            if (i > 0 && visible && q.z <= 0) DrawLine(I(float(m_pos.x) + previous.x), I(float(m_pos.y) + previous.y), I(float(m_pos.x) + p.x), I(float(m_pos.y) + p.y), GetColor(190, 235, 255), 2);
            previous = p;visible = q.z <= 0;
        }
    }
    Normal();
}

// 被弾時に一度だけ乱数を使用し、破片と放電の形を固定する
void Earth::CreateImpactEffects(float angle, int damage, int now) {
    VECTOR d = VGet(cosf(angle), sinf(angle), 0);
    float radius = float(m_size) + m_barrierOffset;
    float strength = Clamp(.65f + .18f * damage, 0, 1.5f);
    m_barrierRipples.push_back({ d,now,strength });
    for (int i = 0;i < m_impactRockCount + m_impactSparkCount;++i) {
        ImpactParticle p = {};p.isSpark = i >= m_impactRockCount;
        p.position = VScale(d, radius);
        float a = angle + Random(-1.45f, 1.45f), speed = Random(35, p.isSpark ? 240 : 125);
        p.velocity = VGet(cosf(a) * speed, sinf(a) * speed, Random(-30, 30));
        p.rotationAxis = Unit(VGet(Random(-1, 1), Random(-1, 1), Random(-1, 1)));
        p.rotationSpeed = Random(-9, 9);p.size = p.isSpark ? Random(1, 2) : Random(2, 7);
        p.heat = Random(.5f, 1);p.lifeTime = Random(.25f, m_impactDuration);p.startTime = now;
        m_impactParticles.push_back(p);
    }
    for (int i = 0;i < m_impactArcCount;++i) {
        BarrierArc arc = {};arc.startTime = now;arc.lifeTime = Random(.15f, .55f);arc.strength = strength;
        for (int j = 0;j <= 8;++j) {
            float a = angle + (i % 2 ? 1 : -1) * j * .075f + Random(-.04f, .04f);
            float z = -sinf(j * .15f) * Random(.1f, .5f);
            arc.points.push_back(Unit(VGet(cosf(a), sinf(a), z)));
        }
        m_barrierArcs.push_back(arc);
    }
}

// 青白い放電を球面に沿って描く
void Earth::DrawBarrierArcs(int now) {
    for (const auto& arc : m_barrierArcs) {
        float age = (now - arc.startTime) / 1000.0f;
        if (age < 0 || age >= arc.lifeTime)continue;
        float alpha = 220 * (1 - age / arc.lifeTime) * arc.strength;
        for (std::size_t j = 1;j < arc.points.size();++j) {
            VECTOR a = arc.points[j - 1], b = arc.points[j];
            float ra = float(m_size) + m_barrierOffset + GetBarrierDisplacement(a, now), rb = float(m_size) + m_barrierOffset + GetBarrierDisplacement(b, now);
            int x = I(float(m_pos.x) + a.x * ra), y = I(float(m_pos.y) + a.y * ra), xx = I(float(m_pos.x) + b.x * rb), yy = I(float(m_pos.y) + b.y * rb);
            Blend(Alpha(alpha * .3f));DrawLine(x, y, xx, yy, GetBarrierColor(), 4);
            Blend(Alpha(alpha));DrawLine(x, y, xx, yy, GetColor(225, 245, 255), 1);
        }
    }
    Normal();
}

// 岩石は回転する不規則な三角形、火花は速度方向の残光として描画
void Earth::DrawImpactParticles(int now) {
    for (const auto& p : m_impactParticles) {
        float age = (now - p.startTime) / 1000.0f;
        if (age < 0 || age >= p.lifeTime)continue;
        float fade = 1 - age / p.lifeTime;
        VECTOR q = VAdd(p.position, VScale(p.velocity, age * (1 - .2f * age)));
        float x = float(m_pos.x) + q.x, y = float(m_pos.y) + q.y;
        if (p.isSpark) {
            Blend(Alpha(230 * fade));
            DrawLine(I(x - p.velocity.x * .045f), I(y - p.velocity.y * .045f), I(x), I(y), GetColor(255, 125, 35), 2);
            DrawCircle(I(x), I(y), I(p.size), GetColor(255, 240, 170), TRUE);
        }
        else {
            VECTOR a = RotateAroundAxis(VGet(p.size, 0, 0), p.rotationAxis, age * p.rotationSpeed);
            VECTOR b = RotateAroundAxis(VGet(-p.size * .6f, p.size * .7f, 0), p.rotationAxis, age * p.rotationSpeed);
            VECTOR c = RotateAroundAxis(VGet(-p.size * .4f, -p.size * .8f, p.size * .3f), p.rotationAxis, age * p.rotationSpeed);
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, Alpha(255 * fade));
            DrawTriangle(I(x + a.x), I(y + a.y), I(x + b.x), I(y + b.y), I(x + c.x), I(y + c.y), GetColor(75, 45, 35), TRUE);
            Blend(Alpha(240 * fade * p.heat));
            DrawLine(I(x + a.x), I(y + a.y), I(x + b.x), I(y + b.y), GetColor(255, 100, 25), 2);
        }
    }
    Normal();
}

// 衝突点だけを白熱させ、短時間で消す
void Earth::DrawImpactFlash(int now) {
    for (const auto& ripple : m_barrierRipples) {
        float age = (now - ripple.startTime) / 1000.0f;
        if (age < 0 || age >= .22f)continue;
        float fade = 1 - age / .22f, r = float(m_size) + m_barrierOffset;
        int x = I(float(m_pos.x) + ripple.direction.x * r), y = I(float(m_pos.y) + ripple.direction.y * r);
        for (int i = 5;i >= 1;--i) { Blend(Alpha(35 * fade * ripple.strength));DrawCircle(x, y, I((3 + age * 35) * i), GetColor(80, 175, 255), TRUE); }
        Blend(Alpha(255 * fade));DrawCircle(x, y, I(4 + age * 12), GetColor(255, 250, 225), TRUE);
    }
    Normal();
}

// 寿命を過ぎたデータを削除してメモリの増加を防止
void Earth::UpdateImpactEffects(int now) {
    for (auto it = m_barrierRipples.begin();it != m_barrierRipples.end();) { if ((now - it->startTime) / 1000.0f >= m_rippleDuration)it = m_barrierRipples.erase(it);else ++it; }
    for (auto it = m_impactParticles.begin();it != m_impactParticles.end();) { if ((now - it->startTime) / 1000.0f >= it->lifeTime)it = m_impactParticles.erase(it);else ++it; }
    for (auto it = m_barrierArcs.begin();it != m_barrierArcs.end();) { if ((now - it->startTime) / 1000.0f >= it->lifeTime)it = m_barrierArcs.erase(it);else ++it; }
}

// ========================================
// 大爆発：球面方向にプラズマと衝撃波を生成
// ========================================
void Earth::GenerateExplosionEffects() {
    m_explosionPlasma.clear();
    m_explosionWaves.clear();
    for (int i = 0;i < m_explosionPlasmaCount;++i) {
        ExplosionPlasma p = {};
        float y = Random(-1, 1), a = Random(0, DX_TWO_PI_F);
        float r = sqrtf(1 - y * y);
        p.direction = VGet(r * cosf(a), y, r * sinf(a));
        p.speed = Random(35, 180); p.size = Random(4, 16);
        p.delay = Random(0, .45f); p.lifeTime = Random(.8f, 2.8f);
        p.phase = Random(0, DX_TWO_PI_F);
        m_explosionPlasma.push_back(p);
    }
    for (int i = 0;i < m_explosionWaveCount;++i) {
        ExplosionWave w = {};
        w.delay = i * .19f; w.speed = 220 - i * 25; w.lifeTime = 2.1f;
        w.thickness = 3 + i; m_explosionWaves.push_back(w);
    }
}

// 共有カメラを変更せず、爆発の描画中心だけを振動させる
VECTOR Earth::GetExplosionShake(float t) const {
    float a = m_explosionShakeAmount * expf(-4 * t);
    return VGet(sinf(t * 83) * a, cosf(t * 97) * a, 0);
}

// 不規則な球面メッシュを膨張させる白熱火球
void Earth::DrawExplosionFireball(float t) {
    if (t < 0 || t >= 1.65f) return;
    float fade = 1 - Clamp(t / 1.65f), r = float(m_size) * .35f + 145 * t;
    VECTOR c = VAdd(VGet(float(m_pos.x), float(m_pos.y), 0), GetExplosionShake(t));
    const int n = 16;
    std::vector<VERTEX3D> v; std::vector<unsigned short> idx;
    for (int i = 0;i <= n;++i) for (int j = 0;j <= 2 * n;++j) {
        float th = DX_PI_F * i / n, ph = DX_TWO_PI_F * j / (2 * n);
        VECTOR d = GetSpherePosition(th, ph, 1);
        float noise = 1 + .13f * sinf(9 * d.x + 7 * d.y + t * 9) * cosf(11 * d.z - t * 6);
        v.push_back(Vertex(VAdd(c, VScale(d, r * noise)), d, 0, 0, 255, Alpha(85 + 165 * fade), Alpha(25 + 190 * fade * fade)));
    }
    for (int i = 0;i < n;++i) for (int j = 0;j < 2 * n;++j) {
        unsigned short a = static_cast<unsigned short>(i * (2 * n + 1) + j), b = a + 2 * n + 1;
        idx.insert(idx.end(), { a,static_cast<unsigned short>(a + 1),b,b,static_cast<unsigned short>(a + 1),static_cast<unsigned short>(b + 1) });
    }
    SetUseLighting(FALSE); SetUseZBuffer3D(TRUE); SetWriteZBuffer3D(FALSE);
    Blend(Alpha(210 * fade)); Mesh(v, idx, -1);
    Normal(); SetWriteZBuffer3D(TRUE); SetUseLighting(TRUE);
}

// プラズマ：球面方向の粒子を画面へ投影し、残光を重ねる
void Earth::DrawExplosionPlasma(float t) {
    VECTOR shake = GetExplosionShake(t);
    for (const auto& p : m_explosionPlasma) {
        float age = t - p.delay; if (age < 0 || age >= p.lifeTime) continue;
        float q = age / p.lifeTime, d = float(m_size) * .25f + p.speed * age;
        float x = float(m_pos.x) + shake.x + p.direction.x * d;
        float y = float(m_pos.y) + shake.y + p.direction.y * d;
        float r = p.size * (.6f + q) * (1 + .15f * sinf(p.phase + age * 12));
        for (int k = 3;k >= 1;--k) {
            Blend(Alpha(35 * (1 - q) / k));
            DrawCircle(I(x), I(y), I(r * k) + 1, GetColor(255, Alpha(90 + 120 * (1 - q)), 35), TRUE);
        }
        Blend(Alpha(180 * (1 - q) * (1 - q)));
        DrawCircle(I(x), I(y), I(r) + 1, GetColor(255, 230, 160), TRUE);
    }
    Normal();
}

// 球状衝撃波の輪郭を画面上の円として投影する
void Earth::DrawExplosionWaves(float t) {
    for (const auto& w : m_explosionWaves) {
        float age = t - w.delay; if (age < 0 || age >= w.lifeTime) continue;
        float q = age / w.lifeTime, r = float(m_size) + w.speed * age;
        for (int k = 0;k < I(w.thickness);++k) {
            Blend(Alpha(105 * (1 - q) * (1 - q) / (1 + k)));
            DrawCircle(I(float(m_pos.x)), I(float(m_pos.y)), I(r) + k, GetColor(255, 190, 105), FALSE);
        }
    }
    Normal();
}

// 爆発後の広がる淡い光
void Earth::DrawExplosionAfterglow(float t) {
    if (t < 0 || t >= 4) return;
    float fade = expf(-1.6f * t);
    for (int i = 12;i > 0;--i) {
        Blend(Alpha(9 * fade));
        DrawCircle(I(float(m_pos.x)), I(float(m_pos.y)), I(float(m_size) + t * 65 + i * 9), GetColor(255, 75, 12), TRUE);
    }
    Normal();
}

// 冷却に合わせて白熱色から暗い岩石色へ変化
unsigned int Earth::GetDebrisHeatColor(float heat) const {
    heat = Clamp(heat);
    return GetColor(Alpha(55 + 200 * heat), Alpha(42 + 200 * heat * heat), Alpha(35 + 185 * heat * heat * heat));
}

// 地殻の分離位置から連続して岩石を飛散させる
void Earth::DrawExplosionDebris(float t) {
    if (m_crustFragments.empty()) GenerateCrustFragments();
    DrawCrustFragments(t + 2.5f, 1 + .35f * t, 1 - Clamp(t / 4));
    Normal(); SetUseLighting(FALSE); SetUseZBuffer3D(TRUE); SetWriteZBuffer3D(TRUE);
    VECTOR origin = VGet(float(m_pos.x), float(m_pos.y), 0);
    for (auto& f : m_rockFragments) {
        float age = t + 2.5f - f.delay;
        if (age < 0) continue;
        // 爆発前に寿命を迎えた岩石を再出現させない
        if (2.5f - f.delay >= f.lifeTime) continue;
        float heat = f.heat * expf(-1.5f * t);
        unsigned int color = GetDebrisHeatColor(heat);
        VECTOR pos = VAdd(origin, VAdd(f.position, VScale(f.velocity, age + 1.1f * t)));
        auto v = f.vertices;
        float scale = 1 - .6f * Clamp((2.5f - f.delay) / f.lifeTime);
        for (auto& p : v) {
            p.pos = VAdd(pos, RotateAroundAxis(VScale(p.pos, scale), f.rotationAxis, age * f.rotationSpeed));
            p.norm = RotateAroundAxis(p.norm, f.rotationAxis, age * f.rotationSpeed);
            p.dif = GetColorU8((color >> 16) & 255, (color >> 8) & 255, color & 255, 255);
        }
        Mesh(v, f.indices, -1);
    }
    SetUseLighting(TRUE);
}


// ========================================
// バリア連鎖崩壊：最後の衝突点から球面上を伝播
// ========================================
float Earth::GetBarrierBreakDelay(VECTOR direction) const {
    float distance = acosf(Clamp(Dot(Unit(direction), m_barrierCollapseDirection), -1, 1));
    return m_barrierFractureStart + (m_barrierDissolveStart - m_barrierFractureStart) * distance / DX_PI_F;
}

// 六角セルの表面・裏面・側面を作り、厚みを持たせる
void Earth::BuildBarrierShardMesh(BarrierShard& shard, const BarrierCell& cell) {
    float r = float(m_size) + m_barrierOffset;
    VECTOR c = shard.center;
    auto point = [&](VECTOR d, float depth) {return VSub(VScale(d, r - depth), c);};
    auto vertex = [&](VECTOR p, VECTOR n) {return Vertex(p, n, 0, 0, 100, 210, 255);};
    for (size_t k = 0;k < cell.corners.size();++k) {
        VECTOR a = cell.corners[k], b = cell.corners[(k + 1) % cell.corners.size()];
        VECTOR p = point(a, 0), q = point(b, 0), u = point(a, m_barrierShardThickness), v = point(b, m_barrierShardThickness);
        Tri(shard.vertices, shard.indices, vertex(VGet(0, 0, 0), cell.center), vertex(p, a), vertex(q, b));
        VECTOR n = VScale(cell.center, -1);
        Tri(shard.vertices, shard.indices, vertex(point(cell.center, m_barrierShardThickness), n), vertex(v, n), vertex(u, n));
        n = Unit(Cross(VSub(q, p), VSub(u, p)));
        Tri(shard.vertices, shard.indices, vertex(p, n), vertex(u, n), vertex(q, n));
        Tri(shard.vertices, shard.indices, vertex(q, n), vertex(u, n), vertex(v, n));
    }
}

// 崩壊開始時に乱数を確定し、毎フレーム形状が変わるのを防ぐ
void Earth::GenerateBarrierCollapseEffects() {
    m_barrierShards.clear();m_barrierCollapseParticles.clear();m_barrierCollapseArcs.clear();
    float r = float(m_size) + m_barrierOffset;
    // 通常時の六角格子を前後半球へ展開する
    for (int side = 0;side < 2;++side) for (auto cell : m_barrierCells) {
        if (int(m_barrierShards.size()) >= m_barrierShardCount) break;
        if (side) { cell.center.z = -cell.center.z;for (auto& p : cell.corners)p.z = -p.z; }
        BarrierShard f = {};f.center = VScale(cell.center, r);
        f.velocity = VScale(cell.center, Random(65, 180));
        f.rotationAxis = Unit(VGet(Random(-1, 1), Random(-1, 1), Random(-1, 1)));
        f.rotationSpeed = Random(-9, 9);f.delay = GetBarrierBreakDelay(cell.center);
        f.lifeTime = Random(.55f, 1.2f);f.strength = Random(.5f, 1);
        BuildBarrierShardMesh(f, cell);m_barrierShards.push_back(f);
    }
    // 光粒子とプラズマは球面から外向きに飛散する
    for (int i = 0;i < m_barrierEnergyCount + m_barrierCollapsePlasmaCount;++i) {
        VECTOR d = Unit(VGet(Random(-1, 1), Random(-1, 1), Random(-1, 1)));
        BarrierEnergyParticle p = {};p.plasma = i >= m_barrierEnergyCount;
        p.position = VScale(d, r);p.velocity = VScale(d, Random(45, 250));
        p.size = p.plasma ? Random(3, 9) : Random(.7f, 2.2f);p.delay = GetBarrierBreakDelay(d) + Random(0, .15f);
        p.lifeTime = Random(.3f, 1.0f);p.phase = Random(0, DX_TWO_PI_F);m_barrierCollapseParticles.push_back(p);
    }
    // 放電の折れ線を球面上に固定する
    for (int i = 0;i < m_barrierCollapseArcCount;++i) {
        BarrierCollapseArc a = {};float angle = Random(0, DX_TWO_PI_F);
        a.delay = m_barrierOverloadStart + Random(0, .65f);a.lifeTime = Random(.15f, .45f);a.strength = Random(.5f, 1);
        for (int k = 0;k < 9;++k) { float q = angle + k * .075f + Random(-.045f, .045f);a.points.push_back(VGet(cosf(q) * r * Random(.94f, 1.06f), sinf(q) * r * Random(.94f, 1.06f), 0)); }
        m_barrierCollapseArcs.push_back(a);
    }
}

// 剥離前のセルのみ描画する（衝突地点から順番に消える）
void Earth::DrawRemainingBarrierCells(float t) {
    float r = float(m_size) + m_barrierOffset;
    for (const auto& cell : m_barrierCells) {
        float delay = GetBarrierBreakDelay(cell.center);if (t >= delay)continue;
        float hot = Clamp(1 - (delay - t) / .35f);
        Blend(Alpha(40 + 180 * hot));
        for (size_t k = 0;k < cell.corners.size();++k) {
            VECTOR a = cell.corners[k], b = cell.corners[(k + 1) % cell.corners.size()];
            float ra = r + 2 * hot * sinf(t * 50 + a.x * 8), rb = r + 2 * hot * sinf(t * 50 + b.x * 8);
            DrawLine(I(float(m_pos.x) + a.x * ra), I(float(m_pos.y) + a.y * ra), I(float(m_pos.x) + b.x * rb), I(float(m_pos.y) + b.y * rb), GetColor(Alpha(100 + 155 * hot), 210, 255), hot > .7f ? 2 : 1);
        }
    }Normal();
}

// 暴走時の外周発光
void Earth::DrawBarrierOverload(float t) {
    if (t >= m_barrierDissolveStart)return;
    float p = Clamp(t / m_barrierOverloadStart) * (1 - Clamp((t - m_barrierFractureStart) / (m_barrierDissolveStart - m_barrierFractureStart)));
    float r = float(m_size) + m_barrierOffset;
    for (int i = 5;i >= 0;--i) { Blend(Alpha((60 + 40 * sinf(t * 48)) * p / (i + 1)));DrawCircle(I(float(m_pos.x)), I(float(m_pos.y)), I(r + i + 2 * sinf(t * 40)), GetColor(100, 210, 255), FALSE); }Normal();
}

// 厚み付きの立体セルを個別に回転・飛散させる
void Earth::DrawBarrierShards(float t) {
    VECTOR origin = VGet(float(m_pos.x), float(m_pos.y), 0);
    SetUseLighting(FALSE);SetUseZBuffer3D(TRUE);SetWriteZBuffer3D(FALSE);
    for (auto& f : m_barrierShards) {
        float age = t - f.delay;if (age < 0 || age >= f.lifeTime)continue;
        float fade = (1 - age / f.lifeTime) * (1 - Clamp((t - m_barrierDissolveStart) / (m_barrierCollapseDuration - m_barrierDissolveStart)));
        VECTOR c = VAdd(origin, VAdd(f.center, VScale(f.velocity, age)));auto v = f.vertices;
        for (auto& p : v) { p.pos = VAdd(c, RotateAroundAxis(p.pos, f.rotationAxis, age * f.rotationSpeed));p.norm = RotateAroundAxis(p.norm, f.rotationAxis, age * f.rotationSpeed); }
        Blend(Alpha(180 * fade * f.strength));Mesh(v, f.indices, -1);
    }Normal();SetWriteZBuffer3D(TRUE);SetUseLighting(TRUE);
}

// エネルギー粒子：速度方向に残光を描く
void Earth::DrawBarrierCollapseParticles(float t) {
    for (const auto& p : m_barrierCollapseParticles) {
        float age = t - p.delay;if (age < 0 || age >= p.lifeTime)continue;
        float fade = (1 - age / p.lifeTime) * (1 - Clamp((t - m_barrierDissolveStart) / (m_barrierCollapseDuration - m_barrierDissolveStart)));
        VECTOR q = VAdd(p.position, VScale(p.velocity, age));float x = float(m_pos.x) + q.x, y = float(m_pos.y) + q.y;
        Blend(Alpha(130 * fade));DrawLine(I(x - p.velocity.x * .035f), I(y - p.velocity.y * .035f), I(x), I(y), GetColor(65, 175, 255), 1);
        if (p.plasma) { Blend(Alpha(35 * fade));DrawCircle(I(x), I(y), I(p.size * 2) + 1, GetColor(40, 140, 255), TRUE); }
        Blend(Alpha(220 * fade));DrawCircle(I(x), I(y), I(p.size) + 1, GetColor(180, 240, 255), TRUE);
    }Normal();
}

// 放電：太い青色の外光と細い白色の中心線
void Earth::DrawBarrierCollapseArcs(float t) {
    for (const auto& a : m_barrierCollapseArcs) {
        float age = t - a.delay;if (age < 0 || age >= a.lifeTime)continue;float fade = (1 - age / a.lifeTime) * a.strength;
        for (size_t k = 1;k < a.points.size();++k) {
            VECTOR p = a.points[k - 1], q = a.points[k];int x = I(float(m_pos.x) + p.x), y = I(float(m_pos.y) + p.y), u = I(float(m_pos.x) + q.x), v = I(float(m_pos.y) + q.y);
            Blend(Alpha(75 * fade));DrawLine(x, y, u, v, GetColor(30, 130, 255), 5);Blend(Alpha(255 * fade));DrawLine(x, y, u, v, GetColor(210, 250, 255), 1);
        }
    }Normal();
}

// 時間差で広がる多重衝撃波
void Earth::DrawBarrierCollapseWaves(float t) {
    for (int i = 0;i < m_barrierCollapseWaveCount;++i) {
        float age = t - m_barrierFractureStart - i * .09f;if (age < 0 || age >= .65f)continue;
        DrawShock(float(m_size) + m_barrierOffset + age * (180 - i * 12), Alpha(180 * (1 - age / .65f)), GetColor(110, 220, 255));
    }
}
