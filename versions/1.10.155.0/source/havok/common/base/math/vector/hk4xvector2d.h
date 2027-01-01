#pragma once
#include "havok/common/base/math/vector/hkvector4d.h"

class hk4xVector2d;
class hkSimdDouble64;
class hkVector4dComparison;

class hk4xVector2d {
public:
    static void dotPerpendicular(const hk4xVector2d &, const hk4xVector2d &, hkVector4d &);
    static void dot(const hk4xVector2d &, const hk4xVector2d &, hkVector4d &);
    void setAddMul(const hk4xVector2d &, const hk4xVector2d &, const hkVector4d &);
    void setMul(const hk4xVector2d &, const hkVector4d &);
    void set(const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void set(const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void set(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void transform(const hkVector4d &, const hkVector4d &, const hkVector4d &, hkVector4d &);
    void setSelect(const hkVector4dComparison &, const hk4xVector2d &, const hk4xVector2d &);
    static void getFromArray(const hk4xVector2d *, unsigned int, hkSimdDouble64 &, hkSimdDouble64 &);
    static hk4xVector2d getFromArray2D(const hk4xVector2d *, unsigned int);
    void setSub(const hk4xVector2d &, const hk4xVector2d &);
    void setDiv(const hk4xVector2d &, const hk4xVector2d &);
    hkVector4d m_x;  // 0x0
    hkVector4d m_y;  // 0x20
};
