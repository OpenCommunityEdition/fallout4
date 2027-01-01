#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSimdFloat32;
class hkVector4fComparison;
struct hkcdRay;
struct hkcdRayCastResult;
template <class T, class U> class hkFlags;

void hkcdRay_setDirection(const hkVector4f &direction, const hkSimdFloat32 &fraction, hkcdRay *__restrict ray);

struct hkcdRay {
    void setEndPoints(const hkVector4f &start, const hkVector4f &end, const hkSimdFloat32 &fraction) {
        hkVector4f direction;
        direction.setSub(end, start);
        hkcdRay_setDirection(direction, fraction, this);
        m_origin = start;
    }

    void setOriginDirection(const hkVector4f &origin, const hkVector4f &direction, const hkSimdFloat32 &fraction) {
        hkcdRay_setDirection(direction, fraction, this);
        m_origin = origin;
    }
    void getEndPoint(hkVector4f &vEndPoint) const { vEndPoint.setAddMul(m_origin, m_direction, getFraction()); }
    const hkVector4f &getDirection() const { return m_direction; }
    const hkVector4f &getInverseDirection() const { return m_invDirection; }
    hkSimdFloat32 getFraction() const { return m_direction.getW(); }
    void setFraction(const hkSimdFloat32 &fraction) { m_direction.setW(fraction); }
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// The signs of the direction are kept in w of the inverse direction.
inline void hkcdRay_setDirection(const hkVector4f &direction, const hkSimdFloat32 &fraction, hkcdRay *__restrict ray) {
    hkVector4f rayDirection;
    rayDirection.setXYZ_W(direction, fraction);
    rayDirection.zeroIfTrue(rayDirection.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(rayDirection);
    invDirection.setInt24W(rayDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = rayDirection;
    ray->m_invDirection = invDirection;
}

struct hkcdRayQueryFlags {
    enum Enum {
        NO_FLAGS,
        DISABLE_BACK_FACING_TRIANGLE_HITS,
        DISABLE_FRONT_FACING_TRIANGLE_HITS,
        ENABLE_INSIDE_HITS = 4,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 8,
    };
    static void isFlagSet(hkFlags<Enum, unsigned int> flags, Enum flag, hkVector4fComparison &out);
};

struct hkcdRayCastResult {
    enum Enum {
        NO_HIT,
        BACK_FACE_HIT,
        FRONT_FACE_HIT,
        INSIDE_HIT = 4,
    };
    hkcdRayCastResult(int i) : m_value(i) {}
    hkcdRayCastResult(Enum i) : m_value(i) {}
    hkcdRayCastResult() {}
    unsigned int isHit() const { return m_value; }
    unsigned int isInsideHit() const { return m_value & 4; }
    unsigned int isOutsideHit() const;
    unsigned int isFrontSideHit() const;
    unsigned int isBackSideHit() const;
    unsigned int operator==(const Enum) const;
    unsigned int operator==(const hkcdRayCastResult) const;
    unsigned int operator!=(const Enum) const;
    unsigned int operator!=(const hkcdRayCastResult) const;
    unsigned int m_value;
};
