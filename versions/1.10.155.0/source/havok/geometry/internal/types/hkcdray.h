#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSimdFloat32;
class hkVector4fComparison;
struct hkcdRayCastResult;
template <class T, class U> class hkFlags;

struct hkcdRay {
    void setEndPoints(const hkVector4f &start, const hkVector4f &end, const hkSimdFloat32 &fraction);
    void setOriginDirection(const hkVector4f &origin, const hkVector4f &direction, const hkSimdFloat32 &fraction);
    void getEndPoint(hkVector4f &vEndPoint) const;
    const hkVector4f &getDirection() const { return m_direction; }
    const hkVector4f &getInverseDirection() const;
    hkSimdFloat32 getFraction() const;
    void setFraction(const hkSimdFloat32 &fraction);
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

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
    hkcdRayCastResult(int i);
    hkcdRayCastResult(Enum i);
    hkcdRayCastResult();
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
