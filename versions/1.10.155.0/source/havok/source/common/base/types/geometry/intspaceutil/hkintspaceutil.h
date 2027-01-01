#pragma once
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

struct hkAabb16;

class hkIntSpaceUtil {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void set(const hkAabb &);
    void convertAabb(const hkAabb & aabbF, hkAabb16 & aabbOut) const;
    void restoreAabb(const hkAabb16 & aabbI, hkAabb & aabbOut) const;
    void transformPositionIntoIntSpace(const hkVector4f & vecWorldSpace, hkVector4f & vecIntSpaceOut) const;
    void transformDirectionIntoIntSpace(const hkVector4f & vecWorldSpace, hkVector4f & vecIntSpaceOut) const;
    void transformPositionToWorldSpace(const hkVector4f &, hkVector4f &) const;
    void convertWithOffsetLow(const hkVector4f &, unsigned short *) const;
    static void convertIntToFloatAabbIntSpace(const hkAabb16 & aabbI, hkAabb & aabbOut);
    static void convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16 * aabbI, hkVector4f * minXYZOut, hkVector4f * maxXYZOut);
    void convertIntToWorldSpace(const hkAabb &, hkAabb &) const;
    static const __m128 s_aabb16Max;
    hkVector4f m_bitOffsetLow;  // 0x0
    hkVector4f m_bitOffsetHigh;  // 0x10
    hkVector4f m_bitScale;  // 0x20
    hkVector4f m_bitScaleInv;  // 0x30
    hkAabb m_aabb;  // 0x40
};
