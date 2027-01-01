#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSimdFloat32;
class hkVector4fComparison;
struct hkcdRayCastResult;
template <class T, class U> class hkFlags;

struct hkcdRay {
    void setEndPoints(const hkVector4f & start, const hkVector4f & end, const hkSimdFloat32 & fraction);
    void setOriginDirection(const hkVector4f & origin, const hkVector4f & direction, const hkSimdFloat32 & fraction);
    void getEndPoint(hkVector4f & vEndPoint) const;
    const hkVector4f & getDirection() const;
    const hkVector4f & getInverseDirection() const;
    hkSimdFloat32 getFraction() const;
    void setFraction(const hkSimdFloat32 & fraction);
    hkVector4f m_origin;  // 0x0
    hkVector4f m_direction;  // 0x10
    hkVector4f m_invDirection;  // 0x20
};

struct hkcdRayQueryFlags {
    enum Enum {
        NO_FLAGS,
        DISABLE_BACK_FACING_TRIANGLE_HITS,
        DISABLE_FRONT_FACING_TRIANGLE_HITS,
        ENABLE_INSIDE_HITS = 4,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 8,
    };
    static void isFlagSet(hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, hkcdRayQueryFlags::Enum flag, hkVector4fComparison & out);
};

struct hkcdRayCastResult {
    enum Enum {
        NO_HIT,
        BACK_FACE_HIT,
        FRONT_FACE_HIT,
        INSIDE_HIT = 4,
    };
    hkcdRayCastResult(int i);
    hkcdRayCastResult(hkcdRayCastResult::Enum i);
    hkcdRayCastResult();
    unsigned int isHit() const;
    unsigned int isInsideHit() const;
    unsigned int isOutsideHit() const;
    unsigned int isFrontSideHit() const;
    unsigned int isBackSideHit() const;
    unsigned int operator==(const hkcdRayCastResult::Enum) const;
    unsigned int operator==(const hkcdRayCastResult) const;
    unsigned int operator!=(const hkcdRayCastResult::Enum) const;
    unsigned int operator!=(const hkcdRayCastResult) const;
    unsigned int m_value;  // 0x0
};
