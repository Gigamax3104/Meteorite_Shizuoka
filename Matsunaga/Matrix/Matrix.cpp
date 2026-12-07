#include "Matrix.h"
#include "../Vector/Vector.h"
#include <cmath>
#include <cstring>

Matrix4x4::Matrix4x4()
{
    Identity();
}

void Matrix4x4::Identity()
{
    // 対角線は1.0 他は全て0.0
    std::memset(m, 0, sizeof(m));
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0;
}

Vector3 Matrix4x4::TransformCoord(const Vector3& v) const 
{
    double x = v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0];
    double y = v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1];
    double z = v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2];
    double w = v.x * m[0][3] + v.y * m[1][3] + v.z * m[2][3] + m[3][3];

    // 透視投影などのためにwで割る
    if (w != 0.0f && w != 1.0f) {
        x /= w; y /= w; z /= w;
    }
    return Vector3(x, y, z);
}

Matrix4x4 Matrix4x4::CreateTranslation(const Vector3& t) 
{
    Matrix4x4 mat;
    mat.m[3][0] = t.x;
    mat.m[3][1] = t.y;
    mat.m[3][2] = t.z;
    return mat;
}

Matrix4x4 Matrix4x4::CreateScale(const Vector3& s)
{
    Matrix4x4 mat;
    mat.m[0][0] = s.x;
    mat.m[1][1] = s.y;
    mat.m[2][2] = s.z;
    return mat;
}

Matrix4x4 Matrix4x4::CreateRotationX(float rad) 
{
    Matrix4x4 mat;
    float c = std::cos(rad);
    float s = std::sin(rad);
    mat.m[1][1] = c;  
    mat.m[1][2] = s;

    mat.m[2][1] = -s; 
    mat.m[2][2] = c;
    return mat;
}

Matrix4x4 Matrix4x4::CreateRotationY(float rad) 
{
    Matrix4x4 mat;
    float c = std::cos(rad);
    float s = std::sin(rad);
    mat.m[0][0] = c;  
    mat.m[0][2] = -s;

    mat.m[2][0] = s; 
    mat.m[2][2] = c;
    return mat;
}


Matrix4x4 Matrix4x4::CreateRotationZ(float rad)
{
    Matrix4x4 mat;
    float c = std::cos(rad);
    float s = std::sin(rad);
    mat.m[0][0] = c; 
    mat.m[0][1] = s;

    mat.m[1][0] = -s;
    mat.m[1][1] = c;
    return mat;
}

MATRIX Matrix4x4::ToDxLib() const
{
    MATRIX dxMat;
    std::memcpy(dxMat.m, m, sizeof(m));
    return dxMat;
}