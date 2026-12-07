#include "Transform.h"
#include "../Matrix/Matrix.h"

Matrix4x4 Transform::GetLocalMatrix() const
{
    Matrix4x4 matS = Matrix4x4::CreateScale(scale);

    // Z -> X -> Y の順で回転
    Matrix4x4 matR = Matrix4x4::CreateRotationZ(rotation.z) * 
                     Matrix4x4::CreateRotationX(rotation.x) *
                     Matrix4x4::CreateRotationY(rotation.y);

    Matrix4x4 matT = Matrix4x4::CreateTranslation(position);

    // スケール -> 回転 -> 平行移動 の順で合成
    return matS * matR * matT;
}

Matrix4x4 Transform::GetWorldMatrix() const
{
    if (parent == nullptr) {
        return GetLocalMatrix();
    }
    return GetLocalMatrix() * parent->GetWorldMatrix();
}

// ワールド座標の取得
Vector3 Transform::GetWorldPosition() const
{
    return GetWorldMatrix().TransformCoord(Vector3(0, 0, 0));
}


