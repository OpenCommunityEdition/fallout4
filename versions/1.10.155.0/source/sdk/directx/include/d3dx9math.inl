#pragma once

inline D3DXVECTOR3::D3DXVECTOR3(float fx, float fy, float fz) {
    x = fx;
    y = fy;
    z = fz;
}

inline D3DXVECTOR3 &D3DXVECTOR3::operator-=(const D3DXVECTOR3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}

inline D3DXVECTOR3 &D3DXVECTOR3::operator/=(float f) {
    float fInv = 1.0f / f;
    x *= fInv;
    y *= fInv;
    z *= fInv;
    return *this;
}

inline D3DXMATRIX::D3DXMATRIX(float f11, float f12, float f13, float f14, float f21, float f22, float f23, float f24, float f31, float f32,
                              float f33, float f34, float f41, float f42, float f43, float f44) {
    _11 = f11; _12 = f12; _13 = f13; _14 = f14;
    _21 = f21; _22 = f22; _23 = f23; _24 = f24;
    _31 = f31; _32 = f32; _33 = f33; _34 = f34;
    _41 = f41; _42 = f42; _43 = f43; _44 = f44;
}
