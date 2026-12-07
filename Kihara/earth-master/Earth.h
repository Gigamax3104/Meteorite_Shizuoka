#pragma once
#include "DxLib.h"
#include "../../Matsunaga/Vector/Vector.h"
#include <vector>

// 地球クラス
class Earth {
private:

    // =====================================
    // 地球の基本情報
    // =====================================

    Vector2 m_pos;
    double m_size;

    int m_hp;
    int m_maxHp = 5;

    // =====================================
    // 地球の画像・発光演出
    // =====================================

    int m_earthTex = -1;
    int m_glowTex = -1;

    float m_rotation = 0.0f;

    int m_glowStartTime = 0;

    // =====================================
    // バリアの設定
    // =====================================

    // 地球とバリアの間隔
    float m_barrierOffset = 10.0f;

    // バリアの厚さ
    int m_barrierThickness = 3;

    // バリアの亀裂
    struct BarrierCrack {

        Vector2 start;
        Vector2 end;

        int startTime;
        float delay;
    };

    // バリアの亀裂を管理
    std::vector<BarrierCrack> m_barrierCracks;

    // バリアの破片
    struct BarrierFragment {

        float angle;
        float speed;
        float size;
        float rotation;
        float rotationSpeed;
    };

    // バリアの破片を管理
    std::vector<BarrierFragment> m_barrierFragments;

    // =====================================
    // 隕石衝突エフェクト
    // =====================================

    struct HitEffect {

        Vector2 position;

        float direction;

        int startTime;
    };

    std::vector<HitEffect> m_hitEffects;

    // =====================================
    // 地球の崩壊演出
    // =====================================

    bool m_isDestroying = false;
    bool m_destroyEffectEnd = false;

    int m_destroyStartTime = 0;

    float m_destroyTime = 0.0f;

public:

    // コンストラクタ
    Earth();

    // デストラクタ
    ~Earth();

    // 初期化
    void Initialize(
        Vector2 pos,
        double size,
        int hp = 5
    );

    // 更新処理
    void Update();

    // 地球の情報取得
    Vector2 GetPos() const;
    double GetSize() const;
    int GetHp() const;

    // テクスチャ付き球体の描画
    void DrawTexturedSphere(
        VECTOR center,
        float radius,
        int divNum,
        int grHandle,
        float rotY
    );

    // 通常の被弾処理
    void OnHit(int damage = 1);

    // 隕石の座標付き被弾処理
    void OnHit(
        int damage,
        Vector2 meteoritePos
    );

    // 崩壊演出終了判定
    bool IsDestroyed() const;

private:

    // =====================================
    // 地球の発光演出
    // =====================================

    void DrawGlowingEarth();

    // =====================================
    // バリアの処理
    // =====================================

    void DrawBarrier();

    void CreateBarrierCrack(
        Vector2 meteoritePos,
        int damage
    );

    void DrawBarrierCracks();

    void CreateBarrierFragments();

    void DrawBarrierFragments();

    // =====================================
    // 隕石衝突エフェクト
    // =====================================

    void CreateHitEffect(Vector2 meteoritePos);

    void UpdateHitEffects();

    void DrawHitEffects();

    // =====================================
    // 地球の崩壊演出
    // =====================================

    void StartDestroyEffect();

    void UpdateDestroyEffect();

    void DrawDestroyEffect();
};