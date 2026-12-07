#pragma once
#include "DxLib.h"

class Vector3;

// 4x4行列（行優先・左手座標系）
class Matrix4x4 
{
private:
    double m[4][4];

public:
    // コンストラクタ（単位行列で初期化）
    Matrix4x4();

    // 単位行列化
    void Identity();

    // 行列同士の掛け算 (this * other)
    Matrix4x4 operator*(const Matrix4x4& other) const 
    {
        Matrix4x4 res;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                res.m[i][j] =
                    m[i][0] * other.m[0][j] +
                    m[i][1] * other.m[1][j] +
                    m[i][2] * other.m[2][j] +
                    m[i][3] * other.m[3][j];
            }
        }
        return res;
    }

    // 座標変換（ベクトル × 行列）
    Vector3 TransformCoord(const Vector3& v) const;

    // --- 各種変換行列の生成 ---

    // 平行移動行列
    static Matrix4x4 CreateTranslation(const Vector3& t);


    // 拡大縮小行列
    static Matrix4x4 CreateScale(const Vector3& s);

    // X軸回転行列（ラジアン）
    static Matrix4x4 CreateRotationX(float rad);

    // Y軸回転行列（ラジアン）
    static Matrix4x4 CreateRotationY(float rad);

    // Z軸回転行列（ラジアン）
    static Matrix4x4 CreateRotationZ(float rad);

    // DxLibのMATRIX型へ変換
    MATRIX ToDxLib() const;
};
