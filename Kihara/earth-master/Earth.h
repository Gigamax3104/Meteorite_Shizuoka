#pragma once
#include "DxLib.h"
#include "../../Matsunaga/Vector/Vector.h"
#include <vector>

class Earth {
private:

    // ========================================
    // 地球の基本情報
    // ========================================
    Vector2 m_pos;
    double m_size;
    int m_hp;
    int m_maxHp = 5;

    // ========================================
    // 地球のテクスチャ
    // ========================================
    int m_earthTex = -1;
    int m_glowTex = -1;

    // ========================================
    // 自転・発光
    // ========================================
    float m_rotation = 0.0f;
    int m_glowStartTime = 0;

    // ========================================
    // エネルギーバリア
    // ========================================
    float m_barrierOffset = 10.0f;
    int m_barrierThickness = 3;

    // ========================================
    // 崩壊状態
    // ========================================
    bool m_isDestroying = false;
    bool m_destroyEffectEnd = false;

    int m_destroyStartTime = 0;
    float m_destroyTime = 0.0f;

    // 崩壊演出の総時間
    float m_destroyDuration = 11.0f;

    // ========================================
    // 地球内部の構造
    // 地球半径に対する割合
    // ========================================

    // 地殻の厚み（演出用）
    float m_crustThickness = 0.08f;

    // マントル
    float m_mantleRadius = 0.92f;

    // 外核
    float m_outerCoreRadius = 0.55f;

    // 内核
    float m_innerCoreRadius = 0.19f;

    // ========================================
    // 亀裂の構造体 
    // ========================================
    struct Crack {

        Vector2 a;
        Vector2 b;

        int time;
        float delay;
    };

    // ========================================
    // 被弾エフェクトの構造体
    // ========================================
    struct Hit {

        Vector2 pos;

        float angle;
        int time;
    };

    // ========================================
    // 2Dパーティクルの構造体
    // ========================================
    struct Particle {

        float angle;
        float speed;
        float size;
        float spin;
        float delay;
    };

    // ========================================
    // 3D地殻の破片
    // ========================================
    struct CrustFragment {

        // 地殻表面の頂点
        std::vector<VERTEX3D> outerVertices;

        // 地殻内部の頂点
        std::vector<VERTEX3D> innerVertices;

        // 地殻断面の頂点
        std::vector<VERTEX3D> sideVertices;

        // ポリゴンのインデックス
        std::vector<unsigned short> outerIndices;
        std::vector<unsigned short> innerIndices;
        std::vector<unsigned short> sideIndices;

        // 破片の中心座標
        VECTOR center;

        // 飛散方向
        VECTOR direction;

        // 移動速度
        VECTOR velocity;

        // 回転軸
        VECTOR rotationAxis;

        // 回転速度
        float rotationSpeed;

        // 地殻の厚み
        float thickness;

        // 崩壊開始までの時間
        float delay;

        // 地殻が離れる速度
        float separationSpeed;

        // 破片の大きさ
        float size;

        // 断面の発光強度
        float heat;

        // 破片の識別番号
        int id;
    };

    // ========================================
    // 3D岩石の破片
    // ========================================
    struct RockFragment {

        // 岩石の頂点
        std::vector<VERTEX3D> vertices;

        // 岩石のポリゴン
        std::vector<unsigned short> indices;

        // 初期座標
        VECTOR position;

        // 移動速度
        VECTOR velocity;

        // 回転軸
        VECTOR rotationAxis;

        // 回転速度
        float rotationSpeed;

        // 岩石の大きさ
        float size;

        // 発生までの時間
        float delay;

        // 発光強度
        float heat;

        // 消滅までの時間
        float lifeTime;
    };

    // ========================================
    // 3D地殻生成用の分割点
    // ========================================
    struct CrustSeed {

        // 球体表面の方向
        VECTOR direction;

        // 地殻の分離開始時間
        float delay;

        // 地殻の移動速度
        float speed;

        // 地殻の厚み
        float thickness;
    };

    // ========================================
    // エフェクトの管理
    // ========================================

    // バリアの亀裂
    std::vector<Crack> m_barrierCracks;

    // 地球表面の溶岩亀裂
    std::vector<Crack> m_lavaCracks;

    // 被弾エフェクト
    std::vector<Hit> m_hits;

    // バリアのガラス状破片
    std::vector<Particle> m_glass;

    // 小さな岩石
    std::vector<Particle> m_rocks;

    // 火の粉
    std::vector<Particle> m_sparks;

    // 3D地殻の破片
    std::vector<CrustFragment> m_crustFragments;

    // 3D岩石の破片
    std::vector<RockFragment> m_rockFragments;

    // 地殻の分割点
    std::vector<CrustSeed> m_crustSeeds;

    // ========================================
    // 崩壊演出の設定
    // ========================================

    // バリアの破片数
    int m_glassCount = 600;

    // 地殻の分割数
    int m_crustCount = 36;

    // 立体岩石の数
    int m_rockFragmentCount = 300;

    // 小さな岩石の数
    int m_rockCount = 300;

    // 火の粉の数
    int m_sparkCount = 1000;

    // 地殻生成時の球体の細かさ
    int m_crustDivisions = 32;

    // ========================================
    // 通常時の地球描画
    // ========================================

    void DrawGlowingEarth();

    void DrawBarrier();

    // ========================================
    // 亀裂の処理
    // ========================================

    void CreateCracks(
        std::vector<Crack>& cracks,
        float angle,
        float radius,
        int count,
        int time
    );

    void DrawCracks(
        const std::vector<Crack>& cracks,
        bool lava,
        float scale = 1.0f,
        float dx = 0.0f,
        float dy = 0.0f
    );

    // ========================================
    // 被弾エフェクト
    // ========================================

    void DrawHits();

    // ========================================
    // 2Dパーティクル処理
    // ========================================

    void MakeParticles(
        std::vector<Particle>& particles,
        int count,
        float speed,
        float size
    );

    void DrawParticles(
        const std::vector<Particle>& particles,
        float time,
        float duration,
        float radius,
        int kind
    );

    // ========================================
    // 不規則な3D地殻の生成
    // ========================================

    // 地殻を分割する基準点を生成
    void GenerateCrustSeeds();

    // 最も近い地殻の分割点を取得
    int FindNearestCrustSeed(
        VECTOR direction
    ) const;

    // 地殻の破片を生成
    void GenerateCrustFragments();

    // 地殻の断面と厚みを生成
    void BuildCrustThickness(
        CrustFragment& fragment
    );

    // 地殻の破片を描画
    void DrawCrustFragments(
        float time,
        float separation,
        float heat
    );

    // ========================================
    // 立体岩石の生成
    // ========================================

    // 不規則な岩石を生成
    void GenerateRockFragments();

    // 岩石の3D形状を生成
    void BuildRockMesh(
        RockFragment& fragment
    );

    // 立体岩石を描画
    void DrawRockFragments(
        float time
    );

    // ========================================
    // 3D座標・回転処理
    // ========================================

    // 球体表面の座標を取得
    VECTOR GetSpherePosition(
        float theta,
        float phi,
        float radius
    ) const;

    // 任意の軸を中心に回転
    VECTOR RotateAroundAxis(
        VECTOR position,
        VECTOR axis,
        float angle
    ) const;

    // 3D破片の座標を変換
    VECTOR TransformFragmentVertex(
        VECTOR position,
        VECTOR center,
        VECTOR movement,
        VECTOR rotationAxis,
        float rotation
    ) const;

    // ========================================
    // 地球内部の描画
    // ========================================

    // マントルの描画
    void DrawMantle(
        VECTOR center,
        float radius,
        float heat
    );

    // 外核の描画
    void DrawOuterCore(
        VECTOR center,
        float radius,
        float heat
    );

    // 内核の描画
    void DrawInnerCore(
        VECTOR center,
        float radius,
        float heat
    );

    // 地球内部の構造をまとめて描画
    void DrawEarthInterior(
        VECTOR center,
        float time,
        float separation,
        float heat
    );

    // 発光する3D球体
    void DrawEmissiveSphere(
        VECTOR center,
        float radius,
        int divisions,
        unsigned int color,
        float intensity
    );

    // ========================================
    // 発光・爆発エフェクト
    // ========================================

    // 核の発光エフェクト
    void DrawCore(
        float x,
        float y,
        float radius,
        float power
    );

    // 衝撃波
    void DrawShock(
        float radius,
        int alpha,
        unsigned int color
    );

    // 地殻の隙間から漏れる光
    void DrawMagmaGlow(
        float time,
        float power
    );

    // 放射状のエネルギー光線
    void DrawEnergyRays(
        float time,
        float power
    );

    // 連鎖爆発
    void DrawChainExplosions(
        float time
    );

    // 画面全体の閃光
    void DrawScreenFlash(
        float power
    );

    // 暗転処理
    void DrawFadeOut(
        float progress
    );

    // ========================================
    // 通常の球体描画
    // ========================================

    void DrawShell(
        VECTOR center,
        float radius,
        int divisions,
        int texture,
        float rotation,
        float separation
    );

    // ========================================
    // 崩壊演出の管理
    // ========================================

    // 崩壊演出開始
    void StartDestroyEffect();

    // 崩壊演出全体の描画
    void DrawDestroyEffect();

    // 第1段階：バリア粉砕
    void DrawBarrierCollapse(
        float time
    );

    // 第2段階：地殻の断裂
    void DrawCrustCracking(
        float time
    );

    // 第3段階：地殻の剥離
    void DrawCrustSeparation(
        float time
    );

    // 第4段階：核のエネルギー暴走
    void DrawCoreOverload(
        float time
    );

    // 第5段階：地球の大爆発
    void DrawPlanetExplosion(
        float time
    );

    // 第6段階：崩壊後の消滅
    void DrawAftermath(
        float time
    );

    // ========================================
    // バリア・隕石衝突の追加エフェクト
    // ========================================

    // 衝突地点から広がる球面波紋
    struct BarrierRipple {
        VECTOR direction;       // 衝突方向（単位ベクトル）
        int startTime;          // 発生時刻（ミリ秒）
        float strength;         // ダメージに応じた強度
    };

    // 六角形のバリアセル（球面上の頂点）
    struct BarrierCell {
        VECTOR center;
        std::vector<VECTOR> corners;
    };

    // 隕石の破片・火花（衝突時に生成）
    struct ImpactParticle {
        VECTOR position;        // 地球中心からの初期位置
        VECTOR velocity;        // 1秒あたりの移動量
        VECTOR rotationAxis;    // 回転軸
        float rotationSpeed;
        float size;
        float heat;
        float lifeTime;         // 寿命（秒）
        int startTime;
        bool isSpark;           // true: 火花 / false: 岩石
    };

    // 放電の折れ線（生成時に形状を固定）
    struct BarrierArc {
        std::vector<VECTOR> points;
        int startTime;
        float lifeTime;
        float strength;
    };

    std::vector<BarrierCell> m_barrierCells;
    std::vector<BarrierRipple> m_barrierRipples;
    std::vector<ImpactParticle> m_impactParticles;
    std::vector<BarrierArc> m_barrierArcs;

    // 演出設定（実機のFPSに応じて調整）
    int m_barrierGridDetail = 5;
    int m_impactRockCount = 24;
    int m_impactSparkCount = 64;
    int m_impactArcCount = 6;
    float m_impactDuration = 1.2f;
    float m_rippleDuration = 0.8f;
    float m_barrierDeformAmount = 4.0f;

    // バリアの球面セルを初期化時に生成
    void GenerateBarrierCells();

    // HPに応じたバリアの色を取得
    unsigned int GetBarrierColor() const;

    // 波紋による局所的な半径の変化を計算
    float GetBarrierDisplacement(VECTOR direction, int now) const;

    // 六角形のバリア・波紋・放電を描画
    void DrawBarrierGrid(int now);
    void DrawBarrierRipples(int now);
    void DrawBarrierArcs(int now);

    // 被弾時に一度だけ衝突エフェクトを生成
    void CreateImpactEffects(float angle, int damage, int now);

    // 赤熱した隕石破片と火花を描画
    void DrawImpactParticles(int now);

    // 衝突地点の閃光を描画
    void DrawImpactFlash(int now);

    // 寿命を過ぎたエフェクトを削除
    void UpdateImpactEffects(int now);

    // ========================================
    // 大爆発の強化処理（6～11秒）
    // ========================================

    // 高温プラズマの塊：爆発開始時に生成する
    struct ExplosionPlasma {
        VECTOR direction;
        float speed;
        float size;
        float delay;
        float lifeTime;
        float phase;
    };

    // 球状衝撃波：時間差で膨張する
    struct ExplosionWave {
        float delay;
        float speed;
        float lifeTime;
        float thickness;
    };

    std::vector<ExplosionPlasma> m_explosionPlasma;
    std::vector<ExplosionWave> m_explosionWaves;

    // 描画負荷に応じて調整する設定値
    int m_explosionPlasmaCount = 96;
    int m_explosionWaveCount = 4;
    float m_explosionStart = 6.0f;
    float m_explosionDuration = 2.0f;
    float m_explosionFadeStart = 10.0f;
    float m_explosionShakeAmount = 12.0f;
    float m_explosionFlashDuration = 0.18f;

    // 崩壊開始時に爆発用データを準備する
    void GenerateExplosionEffects();

    // 不規則な立体火球と高温プラズマを描画する
    void DrawExplosionFireball(float time);
    void DrawExplosionPlasma(float time);

    // 球状衝撃波と光の残光を描画する
    void DrawExplosionWaves(float time);
    void DrawExplosionAfterglow(float time);

    // 既存の立体岩石を爆発後の時間で描画・冷却する
    void DrawExplosionDebris(float time);
    unsigned int GetDebrisHeatColor(float heat) const;

    // 描画位置の振動量を計算する（共有カメラは変更しない）
    VECTOR GetExplosionShake(float time) const;

    // ========================================
    // バリアの連鎖崩壊（0～2秒）
    // ========================================

    // 厚みのある立体セル破片。頂点は破片中心からの相対座標。
    struct BarrierShard {
        std::vector<VERTEX3D> vertices;
        std::vector<unsigned short> indices;
        VECTOR center;
        VECTOR velocity;
        VECTOR rotationAxis;
        float rotationSpeed;
        float delay;       // 衝突地点からの距離に応じた剥離時刻
        float lifeTime;
        float strength;
    };

    // 飛散するエネルギー粒子とプラズマ
    struct BarrierEnergyParticle {
        VECTOR position;
        VECTOR velocity;
        float size;
        float delay;
        float lifeTime;
        float phase;
        bool plasma;
    };

    // 崩壊時の放電（形状を保持してちらつきを抑える）
    struct BarrierCollapseArc {
        std::vector<VECTOR> points;
        float delay;
        float lifeTime;
        float strength;
    };

    std::vector<BarrierShard> m_barrierShards;
    std::vector<BarrierEnergyParticle> m_barrierCollapseParticles;
    std::vector<BarrierCollapseArc> m_barrierCollapseArcs;

    // 最後の被弾方向を保存し、そこから連鎖崩壊を開始する
    VECTOR m_barrierCollapseDirection = { 1.0f, 0.0f, 0.0f };

    // 描画負荷に応じて調整する上限・設定値
    int m_barrierShardCount = 360;
    int m_barrierEnergyCount = 800;
    int m_barrierCollapseArcCount = 32;
    int m_barrierCollapseWaveCount = 5;
    int m_barrierCollapsePlasmaCount = 64;
    float m_barrierCollapseDuration = 2.0f;
    float m_barrierOverloadStart = 0.3f;
    float m_barrierFractureStart = 0.7f;
    float m_barrierDissolveStart = 1.3f;
    float m_barrierShardThickness = 0.8f;

    // 初期化・破片生成
    void GenerateBarrierCollapseEffects();
    void BuildBarrierShardMesh(BarrierShard& shard, const BarrierCell& cell);
    float GetBarrierBreakDelay(VECTOR direction) const;

    // 崩壊前のセルの発光と局所変形
    void DrawBarrierOverload(float time);
    void DrawRemainingBarrierCells(float time);

    // 立体破片・残光・放電・多重衝撃波
    void DrawBarrierShards(float time);
    void DrawBarrierCollapseParticles(float time);
    void DrawBarrierCollapseArcs(float time);
    void DrawBarrierCollapseWaves(float time);

public:

    // ========================================
    // コンストラクタ・デストラクタ
    // ========================================

    Earth();

    ~Earth();

    // ========================================
    // 基本処理
    // ========================================

    void Initialize(
        Vector2 pos,
        double size,
        int hp = 5
    );

    void Update();

    // ========================================
    // ゲッター
    // ========================================

    Vector2 GetPos() const;

    double GetSize() const;

    // バリアの当たり判定半径を取得
    double GetBarrierRadius() const;

    int GetHp() const;
    int GetMaxHp() const;

    // ========================================
    // 被弾処理
    // ========================================

    void OnHit(
        int damage = 1
    );

    void OnHit(
        int damage,
        Vector2 meteoritePos
    );

    // ========================================
    // 崩壊状態の取得
    // ========================================

    // 崩壊演出中か
    bool IsDestroying() const;

    // 崩壊演出が終了したか
    bool IsDestroyed() const;

    // 崩壊演出の経過時間
    float GetDestroyTime() const;

    // ========================================
    // 3D球体の描画
    // ========================================

    void DrawTexturedSphere(
        VECTOR center,
        float radius,
        int divNum,
        int grHandle,
        float rotY
    );

    bool m_soundPlay_flag = false;
    bool m_soundPlay2_flag = false;
};