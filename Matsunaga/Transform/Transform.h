#pragma once

#include "../Vector/Vector.h"
class Matrix4x4;

class Transform 
{
public:
    Vector3 position;
    Vector3 rotation;
    Vector3 scale;

    Transform* parent = nullptr;

    // ローカル行列の計算
    Matrix4x4 GetLocalMatrix() const;
    // ワールド行列の計算
    Matrix4x4 GetWorldMatrix() const;
    // ワールド座標の取得
    Vector3 GetWorldPosition() const;
   
};
