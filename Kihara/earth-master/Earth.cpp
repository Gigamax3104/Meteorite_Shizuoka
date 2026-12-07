#include "Earth.h"
#include "DxLib.h"
#include <cmath>

// =========================================
// 補助関数
// =========================================

namespace {

    // 数値の範囲を制限
    float ClampFloat(
        float value,
        float minValue,
        float maxValue
    ) {

        if (value < minValue) {
            return minValue;
        }

        if (value > maxValue) {
            return maxValue;
        }

        return value;
    }

    // 透明度を0～255に制限
    int ClampAlpha(float alpha) {

        return static_cast<int>(
            ClampFloat(alpha, 0.0f, 255.0f)
            );
    }
}

// =========================================
// コンストラクタ
// =========================================

Earth::Earth()
    : m_pos{ 0.0, 0.0 },
    m_size(0.0),
    m_hp(5) {
}

// =========================================
// デストラクタ
// =========================================

Earth::~Earth() {

    // 地球画像の解放
    if (m_earthTex != -1) {

        DeleteGraph(m_earthTex);
    }

    // 発光画像の解放
    if (m_glowTex != -1) {

        DeleteGraph(m_glowTex);
    }
}

// =========================================
// 初期化
// =========================================

void Earth::Initialize(
    Vector2 pos,
    double size,
    int hp
) {

    // 地球の基本情報
    m_pos = pos;
    m_size = size;

    m_maxHp = hp > 0 ? hp : 1;
    m_hp = m_maxHp;

    // 使用済み画像の解放
    if (m_earthTex != -1) {

        DeleteGraph(m_earthTex);
    }

    if (m_glowTex != -1) {

        DeleteGraph(m_glowTex);
    }

    // 地球の通常画像
    m_earthTex = LoadGraph("world_map5.jpg");

    // 地球の発光画像
    m_glowTex = LoadGraph("world_map5_glow.png");

    // 画像読み込み確認
    if (m_earthTex == -1) {

        printfDx(
            "地球画像を読み込めませんでした\n"
        );
    }

    if (m_glowTex == -1) {

        printfDx(
            "発光画像を読み込めませんでした\n"
        );
    }

    // 地球の回転角度
    m_rotation = 0.0f;

    // 発光開始時刻
    m_glowStartTime = GetNowCount();

    // バリアの初期化
    m_barrierCracks.clear();

    m_barrierFragments.clear();

    // 衝突エフェクトの初期化
    m_hitEffects.clear();

    // 崩壊演出の初期化
    m_isDestroying = false;

    m_destroyEffectEnd = false;

    m_destroyStartTime = 0;

    m_destroyTime = 0.0f;
}

// =========================================
// 毎フレームの更新処理
// =========================================

void Earth::Update() {

    // 崩壊演出終了後
    if (m_destroyEffectEnd) {

        return;
    }

    // 地球の崩壊演出中
    if (m_isDestroying) {

        UpdateDestroyEffect();

        DrawDestroyEffect();

        return;
    }

    // 地球の自転
    m_rotation -= 0.01f;

    // 地球の描画
    DrawGlowingEarth();

    // バリアの描画
    DrawBarrier();

    // バリアの亀裂の描画
    DrawBarrierCracks();

    // 衝突エフェクトの更新
    UpdateHitEffects();

    // 衝突エフェクトの描画
    DrawHitEffects();
}

// =========================================
// 地球の情報取得
// =========================================

Vector2 Earth::GetPos() const {

    return m_pos;
}

double Earth::GetSize() const {

    return m_size;
}

int Earth::GetHp() const {

    return m_hp;
}

// =========================================
// 発光する地球の描画
// =========================================

void Earth::DrawGlowingEarth() {

    // 画像が読み込めていない場合
    if (m_earthTex == -1) {

        return;
    }

    // 発光用の経過時間
    float glowTime =
        (GetNowCount() - m_glowStartTime)
        / 1000.0f;

    // 地球表面の発光
    int glowAlpha = ClampAlpha(
        127.5f +
        sinf(glowTime * 4.0f) * 127.5f
    );

    // 地球の中心座標
    VECTOR center = VGet(
        static_cast<float>(m_pos.x),
        static_cast<float>(m_pos.y),
        0.0f
    );

    // 通常の地球を描画
    SetUseLighting(TRUE);

    SetUseZBuffer3D(TRUE);

    SetWriteZBuffer3D(TRUE);

    DrawTexturedSphere(
        center,
        static_cast<float>(m_size),
        32,
        m_earthTex,
        m_rotation
    );

    // 発光専用画像を重ねる
    if (m_glowTex != -1) {

        SetUseLighting(FALSE);

        SetUseZBuffer3D(TRUE);

        SetWriteZBuffer3D(FALSE);

        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            glowAlpha
        );

        DrawTexturedSphere(
            center,
            static_cast<float>(m_size) + 0.5f,
            32,
            m_glowTex,
            m_rotation
        );
    }

    // 描画設定を戻す
    SetDrawBlendMode(
        DX_BLENDMODE_NOBLEND,
        0
    );

    SetUseLighting(TRUE);

    SetUseZBuffer3D(TRUE);

    SetWriteZBuffer3D(TRUE);
}

// =========================================
// エネルギーバリアの描画
// =========================================

void Earth::DrawBarrier() {

    if (m_hp <= 0) {

        return;
    }

    // 地球の中心座標
    int x = static_cast<int>(m_pos.x);

    int y = static_cast<int>(m_pos.y);

    // バリアの半径
    int radius = static_cast<int>(
        m_size + m_barrierOffset
        );

    // 発光用の時間
    float time =
        (GetNowCount() - m_glowStartTime)
        / 1000.0f;

    // HPの残量割合
    float hpRate =
        static_cast<float>(m_hp)
        / m_maxHp;

    // 通常時の発光
    float alpha =
        160.0f + sinf(time * 2.0f) * 40.0f;

    // HPが少ないほど発光が不安定になる
    if (hpRate <= 0.5f) {

        alpha += sinf(time * 20.0f) * 50.0f;
    }

    if (hpRate <= 0.25f) {

        alpha += sinf(time * 35.0f) * 70.0f;
    }

    int barrierAlpha = ClampAlpha(alpha);

    // =====================================
    // バリア内部の薄い青色
    // =====================================

    SetDrawBlendMode(
        DX_BLENDMODE_ADD,
        12
    );

    DrawCircle(
        x,
        y,
        radius,
        GetColor(40, 140, 255),
        TRUE
    );

    // =====================================
    // バリア外側の淡い発光
    // =====================================

    for (int i = 6; i > 0; i--) {

        int glowAlpha =
            barrierAlpha / (i * 4);

        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            glowAlpha
        );

        DrawCircle(
            x,
            y,
            radius + i,
            GetColor(50, 150, 255),
            FALSE
        );
    }

    // =====================================
    // バリア本体
    // =====================================

    SetDrawBlendMode(
        DX_BLENDMODE_ADD,
        barrierAlpha
    );

    for (int i = 0; i < m_barrierThickness; i++) {

        DrawCircle(
            x,
            y,
            radius - i,
            GetColor(100, 210, 255),
            FALSE
        );
    }

    // =====================================
    // バリアの白い輪郭
    // =====================================

    SetDrawBlendMode(
        DX_BLENDMODE_ADD,
        barrierAlpha / 2
    );

    DrawCircle(
        x,
        y,
        radius,
        GetColor(220, 250, 255),
        FALSE
    );

    // 通常描画に戻す
    SetDrawBlendMode(
        DX_BLENDMODE_NOBLEND,
        0
    );
}

// =========================================
// 通常の被弾処理
// =========================================

void Earth::OnHit(int damage) {

    // 隕石座標が渡されていない場合
    // 仮の衝突方向をランダムに設定

    float angle =
        GetRand(359) * DX_PI_F / 180.0f;

    Vector2 temporaryPos(
        m_pos.x + cosf(angle) * m_size,
        m_pos.y + sinf(angle) * m_size
    );

    OnHit(damage, temporaryPos);
}

// =========================================
// 隕石の座標付き被弾処理
// =========================================

void Earth::OnHit(
    int damage,
    Vector2 meteoritePos
) {

    // 崩壊中・崩壊終了後は処理しない
    if (m_isDestroying || m_destroyEffectEnd) {

        return;
    }

    // ダメージが0以下の場合
    if (damage <= 0) {

        return;
    }

    // 実際に減少するHP
    int actualDamage =
        damage > m_hp ? m_hp : damage;

    // 地球のHPを減らす
    m_hp -= actualDamage;

    // バリアに亀裂を生成
    CreateBarrierCrack(
        meteoritePos,
        actualDamage
    );

    // 衝突エフェクトを生成
    CreateHitEffect(meteoritePos);

    // HPが0になった場合
    if (m_hp <= 0) {

        m_hp = 0;

        // バリアの粉砕と地球崩壊
        StartDestroyEffect();
    }
}

// =========================================
// バリアの亀裂を生成
// =========================================

void Earth::CreateBarrierCrack(
    Vector2 meteoritePos,
    int damage
) {

    // バリアの半径
    float radius =
        static_cast<float>(m_size)
        + m_barrierOffset;

    // 衝突方向
    float dx = static_cast<float>(
        meteoritePos.x - m_pos.x
        );

    float dy = static_cast<float>(
        meteoritePos.y - m_pos.y
        );

    float direction = atan2f(dy, dx);

    // バリア表面の衝突地点
    Vector2 hitPos(
        m_pos.x + cosf(direction) * radius,
        m_pos.y + sinf(direction) * radius
    );

    // HPが減るほど亀裂を増やす
    float damageRate =
        1.0f -
        static_cast<float>(m_hp) / m_maxHp;

    // 亀裂の本数
    int crackCount =
        3 + static_cast<int>(damageRate * 4.0f);

    // ダメージが大きい場合は本数を追加
    crackCount += damage - 1;

    // 最大本数
    if (crackCount > 12) {

        crackCount = 12;
    }

    int nowTime = GetNowCount();

    // =====================================
    // 衝突地点から亀裂を伸ばす
    // =====================================

    for (int i = 0; i < crackCount; i++) {

        Vector2 currentPos = hitPos;

        // 地球の内側へ向かう方向
        float crackAngle =
            direction + DX_PI_F;

        // 亀裂を扇状に広げる
        crackAngle +=
            -1.25f +
            2.5f * i / (crackCount - 1);

        // 亀裂の分割数
        int segmentCount = 3 + GetRand(3);

        for (int j = 0; j < segmentCount; j++) {

            // ギザギザになるように角度を変える
            crackAngle +=
                (GetRand(80) - 40)
                * DX_PI_F / 180.0f;

            // 亀裂の長さ
            float length =
                radius * 0.10f
                + GetRand(5);

            length *=
                1.0f + damageRate * 0.6f;

            // 次の亀裂の座標
            Vector2 nextPos(
                currentPos.x
                + cosf(crackAngle) * length,

                currentPos.y
                + sinf(crackAngle) * length
            );

            // =================================
            // バリアの外側にはみ出さない処理
            // =================================

            float bx = static_cast<float>(
                nextPos.x - m_pos.x
                );

            float by = static_cast<float>(
                nextPos.y - m_pos.y
                );

            float distance = sqrtf(
                bx * bx + by * by
            );

            if (distance > radius) {

                bx = bx / distance * radius;

                by = by / distance * radius;

                nextPos.x = m_pos.x + bx;

                nextPos.y = m_pos.y + by;
            }

            // 亀裂を登録
            BarrierCrack crack;

            crack.start = currentPos;

            crack.end = nextPos;

            crack.startTime = nowTime;

            // 少しずつ亀裂が伸びる
            crack.delay = j * 0.035f;

            m_barrierCracks.push_back(crack);

            // =================================
            // 亀裂の枝分かれ
            // =================================

            if (j > 0 && GetRand(100) < 45) {

                float branchAngle =
                    crackAngle
                    + (GetRand(1) == 0
                        ? -1.0f : 1.0f);

                float branchLength =
                    length * 0.8f;

                Vector2 branchEnd(
                    nextPos.x
                    + cosf(branchAngle)
                    * branchLength,

                    nextPos.y
                    + sinf(branchAngle)
                    * branchLength
                );

                // 枝分かれもバリア内に収める
                float branchX =
                    static_cast<float>(
                        branchEnd.x - m_pos.x
                        );

                float branchY =
                    static_cast<float>(
                        branchEnd.y - m_pos.y
                        );

                float branchDistance = sqrtf(
                    branchX * branchX
                    + branchY * branchY
                );

                if (branchDistance > radius) {

                    branchEnd.x =
                        m_pos.x
                        + branchX
                        / branchDistance * radius;

                    branchEnd.y =
                        m_pos.y
                        + branchY
                        / branchDistance * radius;
                }

                BarrierCrack branch;

                branch.start = nextPos;

                branch.end = branchEnd;

                branch.startTime = nowTime;

                branch.delay =
                    j * 0.035f + 0.04f;

                m_barrierCracks.push_back(branch);
            }

            // 次の亀裂の開始位置
            currentPos = nextPos;
        }
    }
}

// =========================================
// バリアの亀裂を描画
// =========================================

void Earth::DrawBarrierCracks() {

    int nowTime = GetNowCount();

    for (const auto& crack : m_barrierCracks) {

        // 亀裂の発生からの経過時間
        float elapsedTime =
            (nowTime - crack.startTime)
            / 1000.0f;

        elapsedTime -= crack.delay;

        // まだ亀裂を描画しない
        if (elapsedTime < 0.0f) {

            continue;
        }

        // 亀裂が伸びる速度
        float progress = ClampFloat(
            elapsedTime / 0.06f,
            0.0f,
            1.0f
        );

        // 亀裂の現在の終点
        int endX = static_cast<int>(
            crack.start.x
            + (crack.end.x - crack.start.x)
            * progress
            );

        int endY = static_cast<int>(
            crack.start.y
            + (crack.end.y - crack.start.y)
            * progress
            );

        int startX =
            static_cast<int>(crack.start.x);

        int startY =
            static_cast<int>(crack.start.y);

        // 発生直後は強く発光
        int alpha = ClampAlpha(
            110.0f
            + 145.0f
            * (1.0f - ClampFloat(
                elapsedTime / 0.35f,
                0.0f,
                1.0f
            ))
        );

        // =================================
        // 亀裂の外側の青い発光
        // =================================

        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            alpha / 3
        );

        DrawLine(
            startX,
            startY,
            endX,
            endY,
            GetColor(30, 150, 255),
            4
        );

        // =================================
        // 亀裂の中心の白い線
        // =================================

        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            alpha
        );

        DrawLine(
            startX,
            startY,
            endX,
            endY,
            GetColor(210, 245, 255),
            1
        );
    }

    // 通常描画に戻す
    SetDrawBlendMode(
        DX_BLENDMODE_NOBLEND,
        0
    );
}

// =========================================
// 隕石衝突エフェクトの生成
// =========================================

void Earth::CreateHitEffect(
    Vector2 meteoritePos
) {

    float dx = static_cast<float>(
        meteoritePos.x - m_pos.x
        );

    float dy = static_cast<float>(
        meteoritePos.y - m_pos.y
        );

    float direction = atan2f(dy, dx);

    // バリアの半径
    float radius =
        static_cast<float>(m_size)
        + m_barrierOffset;

    // バリア表面の衝突地点
    Vector2 hitPos(
        m_pos.x + cosf(direction) * radius,
        m_pos.y + sinf(direction) * radius
    );

    HitEffect effect;

    effect.position = hitPos;

    effect.direction = direction;

    effect.startTime = GetNowCount();

    m_hitEffects.push_back(effect);
}

// =========================================
// 衝突エフェクトの更新
// =========================================

void Earth::UpdateHitEffects() {

    int nowTime = GetNowCount();

    for (
        auto it = m_hitEffects.begin();
        it != m_hitEffects.end();
        ) {

        float elapsedTime =
            (nowTime - it->startTime)
            / 1000.0f;

        // 0.6秒経過したら削除
        if (elapsedTime >= 0.6f) {

            it = m_hitEffects.erase(it);
        }
        else {

            it++;
        }
    }
}

// =========================================
// バリア衝突エフェクトの描画
// =========================================

void Earth::DrawHitEffects() {

    int nowTime = GetNowCount();

    for (const auto& effect : m_hitEffects) {

        float elapsedTime =
            (nowTime - effect.startTime)
            / 1000.0f;

        float progress = ClampFloat(
            elapsedTime / 0.6f,
            0.0f,
            1.0f
        );

        int alpha = ClampAlpha(
            255.0f * (1.0f - progress)
        );

        int x = static_cast<int>(
            effect.position.x
            );

        int y = static_cast<int>(
            effect.position.y
            );

        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            alpha
        );

        // =================================
        // 衝突地点の青白い閃光
        // =================================

        int flashRadius = static_cast<int>(
            4.0f + progress * 15.0f
            );

        DrawCircle(
            x,
            y,
            flashRadius,
            GetColor(30, 150, 255),
            TRUE
        );

        DrawCircle(
            x,
            y,
            flashRadius / 2 + 1,
            GetColor(230, 250, 255),
            TRUE
        );

        // =================================
        // 青白い衝撃波
        // =================================

        int shockRadius = static_cast<int>(
            3.0f + progress * 35.0f
            );

        DrawCircle(
            x,
            y,
            shockRadius,
            GetColor(100, 210, 255),
            FALSE
        );

        DrawCircle(
            x,
            y,
            shockRadius + 1,
            GetColor(180, 240, 255),
            FALSE
        );

        // =================================
        // エネルギーの火花
        // =================================

        const int particleCount = 20;

        for (int i = 0; i < particleCount; i++) {

            float angle =
                effect.direction
                - DX_PI_F / 2.0f
                + DX_PI_F * i
                / (particleCount - 1);

            float speed =
                40.0f + (i % 7) * 20.0f;

            float distance =
                elapsedTime * speed;

            int px = x + static_cast<int>(
                cosf(angle) * distance
                );

            int py = y + static_cast<int>(
                sinf(angle) * distance
                );

            // 火花の尾
            int tailX = px - static_cast<int>(
                cosf(angle) * 5.0f
                );

            int tailY = py - static_cast<int>(
                sinf(angle) * 5.0f
                );

            DrawLine(
                tailX,
                tailY,
                px,
                py,
                GetColor(100, 200, 255),
                2
            );

            DrawCircle(
                px,
                py,
                1,
                GetColor(230, 250, 255),
                TRUE
            );
        }
    }

    SetDrawBlendMode(
        DX_BLENDMODE_NOBLEND,
        0
    );
}

// =========================================
// バリアの破片を生成
// =========================================

void Earth::CreateBarrierFragments() {

    m_barrierFragments.clear();

    const int fragmentCount = 64;

    for (int i = 0; i < fragmentCount; i++) {

        BarrierFragment fragment;

        // 破片の飛散方向
        fragment.angle =
            DX_TWO_PI_F * i / fragmentCount;

        // 破片の移動速度
        fragment.speed =
            50.0f + GetRand(150);

        // 破片の大きさ
        fragment.size =
            3.0f + GetRand(7);

        // 破片の初期回転
        fragment.rotation =
            GetRand(359)
            * DX_PI_F / 180.0f;

        // 破片の回転速度
        fragment.rotationSpeed =
            (GetRand(800) - 400)
            / 100.0f;

        m_barrierFragments.push_back(fragment);
    }
}

// =========================================
// バリアの破片を描画
// =========================================

void Earth::DrawBarrierFragments() {

    // 粉砕演出は最初の1秒間
    if (m_destroyTime >= 1.0f) {

        return;
    }

    float progress = ClampFloat(
        m_destroyTime,
        0.0f,
        1.0f
    );

    int alpha = ClampAlpha(
        255.0f * (1.0f - progress)
    );

    float radius =
        static_cast<float>(m_size)
        + m_barrierOffset;

    // =====================================
    // ガラスのような破片を描画
    // =====================================

    for (const auto& fragment
        : m_barrierFragments) {

        // 破片の移動距離
        float distance =
            radius
            + fragment.speed * m_destroyTime;

        // 破片の中心座標
        float x =
            static_cast<float>(m_pos.x)
            + cosf(fragment.angle) * distance;

        float y =
            static_cast<float>(m_pos.y)
            + sinf(fragment.angle) * distance;

        // 破片の回転
        float rotation =
            fragment.rotation
            + fragment.rotationSpeed
            * m_destroyTime;

        // 破片の大きさ
        float size =
            fragment.size
            * (1.0f - progress * 0.5f);

        // 三角形の頂点
        int x1 = static_cast<int>(
            x + cosf(rotation) * size
            );

        int y1 = static_cast<int>(
            y + sinf(rotation) * size
            );

        int x2 = static_cast<int>(
            x + cosf(rotation + 2.1f)
            * size * 0.7f
            );

        int y2 = static_cast<int>(
            y + sinf(rotation + 2.1f)
            * size * 0.7f
            );

        int x3 = static_cast<int>(
            x + cosf(rotation + 4.2f)
            * size
            );

        int y3 = static_cast<int>(
            y + sinf(rotation + 4.2f)
            * size
            );

        // 破片の内部
        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            alpha / 3
        );

        DrawTriangle(
            x1, y1,
            x2, y2,
            x3, y3,
            GetColor(40, 160, 255),
            TRUE
        );

        // 破片の輪郭
        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            alpha
        );

        DrawTriangle(
            x1, y1,
            x2, y2,
            x3, y3,
            GetColor(200, 245, 255),
            FALSE
        );
    }

    // =====================================
    // バリア粉砕時の衝撃波
    // =====================================

    int shockRadius = static_cast<int>(
        radius + progress * 130.0f
        );

    SetDrawBlendMode(
        DX_BLENDMODE_ADD,
        alpha
    );

    DrawCircle(
        static_cast<int>(m_pos.x),
        static_cast<int>(m_pos.y),
        shockRadius,
        GetColor(150, 220, 255),
        FALSE
    );

    // 通常描画に戻す
    SetDrawBlendMode(
        DX_BLENDMODE_NOBLEND,
        0
    );
}

// =========================================
// 地球の崩壊演出開始
// =========================================

void Earth::StartDestroyEffect() {

    m_isDestroying = true;

    m_destroyEffectEnd = false;

    m_destroyStartTime = GetNowCount();

    m_destroyTime = 0.0f;

    // バリアの破片を生成
    CreateBarrierFragments();

    // バリアの亀裂を削除
    m_barrierCracks.clear();
}

// =========================================
// 地球の崩壊演出更新
// =========================================

void Earth::UpdateDestroyEffect() {

    m_destroyTime =
        (GetNowCount() - m_destroyStartTime)
        / 1000.0f;

    // 4秒経過したら演出終了
    if (m_destroyTime >= 4.0f) {

        m_isDestroying = false;

        m_destroyEffectEnd = true;

        m_barrierFragments.clear();

        m_hitEffects.clear();
    }
}

// =========================================
// 地球の崩壊演出描画
// =========================================

void Earth::DrawDestroyEffect() {

    if (m_destroyEffectEnd) {

        return;
    }

    int x = static_cast<int>(m_pos.x);

    int y = static_cast<int>(m_pos.y);

    int radius = static_cast<int>(m_size);

    // =====================================
    // 第1段階：バリアの粉砕
    // 0秒～1秒
    // =====================================

    if (m_destroyTime < 1.0f) {

        // 地球はまだ存在する
        m_rotation -= 0.005f;

        DrawGlowingEarth();

        // バリアの破片を描画
        DrawBarrierFragments();

        // 最後の衝突エフェクト
        UpdateHitEffects();

        DrawHitEffects();

        return;
    }

    // =====================================
    // 第2段階：地球の赤色点滅・振動
    // 1秒～3秒
    // =====================================

    if (m_destroyTime < 3.0f) {

        float warningTime =
            m_destroyTime - 1.0f;

        // 地球の振動
        float shakePower =
            warningTime * 5.0f;

        int shakeX = static_cast<int>(
            sinf(warningTime * 60.0f)
            * shakePower
            );

        int shakeY = static_cast<int>(
            cosf(warningTime * 75.0f)
            * shakePower
            );

        // 地球の自転を徐々に停止
        float rotationSpeed =
            0.01f *
            (1.0f - warningTime / 2.0f);

        m_rotation -= rotationSpeed;

        // 赤色点滅
        int flashAlpha = ClampAlpha(
            100.0f
            + sinf(warningTime * 18.0f)
            * 100.0f
        );

        // =================================
        // 地球の外側の赤い発光
        // =================================

        for (int i = 25; i > 0; i--) {

            int alpha =
                (26 - i) * flashAlpha / 100;

            SetDrawBlendMode(
                DX_BLENDMODE_ADD,
                alpha
            );

            DrawCircle(
                x + shakeX,
                y + shakeY,
                radius + i,
                GetColor(255, 40, 10),
                TRUE
            );
        }

        SetDrawBlendMode(
            DX_BLENDMODE_NOBLEND,
            0
        );

        // =================================
        // 地球の描画
        // =================================

        SetUseLighting(TRUE);

        SetUseZBuffer3D(TRUE);

        SetWriteZBuffer3D(TRUE);

        DrawTexturedSphere(
            VGet(
                static_cast<float>(x + shakeX),
                static_cast<float>(y + shakeY),
                0.0f
            ),
            static_cast<float>(radius),
            32,
            m_earthTex,
            m_rotation
        );

        // =================================
        // 地球表面の赤色点滅
        // =================================

        SetDrawBlendMode(
            DX_BLENDMODE_ADD,
            flashAlpha
        );

        DrawCircle(
            x + shakeX,
            y + shakeY,
            radius,
            GetColor(255, 30, 0),
            TRUE
        );

        SetDrawBlendMode(
            DX_BLENDMODE_NOBLEND,
            0
        );

        return;
    }

    // =====================================
    // 第3段階：地球全体の大爆発
    // 3秒～4秒
    // =====================================

    float explosionTime =
        m_destroyTime - 3.0f;

    int alpha = ClampAlpha(
        255.0f * (1.0f - explosionTime)
    );

    SetDrawBlendMode(
        DX_BLENDMODE_ADD,
        alpha
    );

    // 爆発の大きさ
    int explosionRadius = static_cast<int>(
        radius + explosionTime * 180.0f
        );

    // 外側の赤色爆発
    DrawCircle(
        x,
        y,
        explosionRadius,
        GetColor(255, 50, 0),
        TRUE
    );

    // 内側のオレンジ色爆発
    DrawCircle(
        x,
        y,
        static_cast<int>(
            explosionRadius * 0.7f
            ),
        GetColor(255, 150, 20),
        TRUE
    );

    // 中心の白い閃光
    DrawCircle(
        x,
        y,
        static_cast<int>(
            explosionRadius * 0.35f
            ),
        GetColor(255, 255, 220),
        TRUE
    );

    // =====================================
    // 地球全体の衝撃波
    // =====================================

    int shockRadius = static_cast<int>(
        radius + explosionTime * 300.0f
        );

    for (int i = 0; i < 4; i++) {

        DrawCircle(
            x,
            y,
            shockRadius + i,
            GetColor(255, 180, 80),
            FALSE
        );
    }

    // =====================================
    // 地球の破片
    // =====================================

    for (int i = 0; i < 48; i++) {

        float angle =
            DX_TWO_PI_F * i / 48.0f;

        float speed =
            100.0f + (i % 7) * 25.0f;

        float distance =
            radius * 0.5f
            + explosionTime * speed;

        int particleX =
            x + static_cast<int>(
                cosf(angle) * distance
                );

        int particleY =
            y + static_cast<int>(
                sinf(angle) * distance
                );

        int particleSize = static_cast<int>(
            (3 + i % 5)
            * (1.0f - explosionTime)
            );

        if (particleSize < 1) {

            particleSize = 1;
        }

        DrawCircle(
            particleX,
            particleY,
            particleSize,
            GetColor(
                255,
                100 + (i % 5) * 30,
                20
            ),
            TRUE
        );
    }

    SetDrawBlendMode(
        DX_BLENDMODE_NOBLEND,
        0
    );
}

// =========================================
// テクスチャ付き球体の描画
// =========================================

void Earth::DrawTexturedSphere(
    VECTOR center,
    float r,
    int divNum,
    int grHandle,
    float rotY
) {

    if (grHandle == -1) {

        return;
    }

    VERTEX3D vertex[4] = {};

    unsigned short index[6] = {

        0, 1, 2,

        2, 1, 3
    };

    // マテリアル設定
    MATERIALPARAM material = {};

    material.Diffuse = GetColorF(
        1.0f, 1.0f, 1.0f, 1.0f
    );

    material.Specular = GetColorF(
        0.2f, 0.2f, 0.2f, 1.0f
    );

    material.Ambient = GetColorF(
        0.3f, 0.3f, 0.3f, 1.0f
    );

    material.Emissive = GetColorF(
        0.0f, 0.0f, 0.0f, 0.0f
    );

    material.Power = 10.0f;

    SetMaterialParam(material);

    // 球体の縦方向
    for (int i = 0; i < divNum; i++) {

        float v1 =
            static_cast<float>(i)
            / divNum;

        float v2 =
            static_cast<float>(i + 1)
            / divNum;

        float theta1 = DX_PI_F * v1;

        float theta2 = DX_PI_F * v2;

        // 球体の横方向
        for (int j = 0; j < divNum * 2; j++) {

            float u1 =
                static_cast<float>(j)
                / (divNum * 2);

            float u2 =
                static_cast<float>(j + 1)
                / (divNum * 2);

            // 地球の回転
            float phi1 =
                DX_TWO_PI_F * u1 + rotY;

            float phi2 =
                DX_TWO_PI_F * u2 + rotY;

            // 頂点の角度
            float p[4][2] = {

                { theta1, phi1 },
                { theta1, phi2 },
                { theta2, phi1 },
                { theta2, phi2 }
            };

            // UV座標
            float uv[4][2] = {

                { u1, v1 },
                { u2, v1 },
                { u1, v2 },
                { u2, v2 }
            };

            // 頂点情報を計算
            for (int k = 0; k < 4; k++) {

                float nx =
                    sinf(p[k][0])
                    * cosf(p[k][1]);

                float ny =
                    cosf(p[k][0]);

                float nz =
                    sinf(p[k][0])
                    * sinf(p[k][1]);

                // 頂点の位置
                vertex[k].pos = VAdd(
                    center,
                    VGet(
                        nx * r,
                        ny * r,
                        nz * r
                    )
                );

                // 法線ベクトル
                vertex[k].norm =
                    VGet(nx, ny, nz);

                // 頂点の色
                vertex[k].dif =
                    GetColorU8(
                        255, 255, 255, 255
                    );

                vertex[k].spc =
                    GetColorU8(
                        0, 0, 0, 0
                    );

                // UV座標
                vertex[k].u = uv[k][0];

                vertex[k].v = uv[k][1];
            }

            // 球体を描画
            DrawPolygonIndexed3D(
                vertex,
                4,
                index,
                2,
                grHandle,
                TRUE
            );
        }
    }
}

// =========================================
// 地球の崩壊演出終了判定
// =========================================

bool Earth::IsDestroyed() const {

    return m_destroyEffectEnd;
}