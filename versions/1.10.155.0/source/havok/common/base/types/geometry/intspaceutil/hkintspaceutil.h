#pragma once
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"

class hkIntSpaceUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkIntSpaceUtil);
    void set(const hkAabb &);
    void convertAabb(const hkAabb &aabbF, hkAabb16 &aabbOut) const;
    void restoreAabb(const hkAabb16 &aabbI, hkAabb &aabbOut) const;
    void transformPositionIntoIntSpace(const hkVector4f &vecWorldSpace, hkVector4f &vecIntSpaceOut) const;
    void transformDirectionIntoIntSpace(const hkVector4f &vecWorldSpace, hkVector4f &vecIntSpaceOut) const;
    void transformPositionToWorldSpace(const hkVector4f &vecIntSpace, hkVector4f &vecWorldSpaceOut) const;
    void convertWithOffsetLow(const hkVector4f &, unsigned short *) const;
    static void convertIntToFloatAabbIntSpace(const hkAabb16 &aabbI, hkAabb &aabbOut);
    static void convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16 *aabbI, hkVector4f *minXYZOut, hkVector4f *maxXYZOut);
    void convertIntToWorldSpace(const hkAabb &, hkAabb &) const;
    static const __m128 s_aabb16Max;
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

#include "havok/common/base/types/geometry/intspaceutil/hkintspaceutil.inl"
