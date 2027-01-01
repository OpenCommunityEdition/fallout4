#pragma once
#include "havok/common/base/math/vector/hkintvector.h"

inline void hkIntSpaceUtil::transformPositionIntoIntSpace(const hkVector4f &vecWorldSpace, hkVector4f &vecIntSpaceOut) const {
    hkVector4f v;
    v.setAdd(vecWorldSpace, m_bitOffsetLow);
    vecIntSpaceOut.setMul(v, m_bitScale);
}

inline void hkIntSpaceUtil::transformPositionToWorldSpace(const hkVector4f &vecIntSpace, hkVector4f &vecWorldSpaceOut) const {
    hkVector4f v;
    v.setMul(m_bitScaleInv, vecIntSpace);
    vecWorldSpaceOut.setSub(v, m_bitOffsetLow);
}

inline void hkIntSpaceUtil::transformDirectionIntoIntSpace(const hkVector4f &vecWorldSpace, hkVector4f &vecIntSpaceOut) const {
    vecIntSpaceOut.setMul(m_bitScale, vecWorldSpace);
}

inline void hkIntSpaceUtil::convertAabb(const hkAabb &aabbF, hkAabb16 &aabbOut) const {
    hkVector4f zero;
    zero.setZero();
    hkVector4f limit;
    limit.m_quad = s_aabb16Max;

    hkVector4f min;
    min.setAdd(aabbF.m_min, m_bitOffsetLow);
    min.mul(m_bitScale);
    min.setMax(zero, min);
    min.setMin(limit, min);

    hkVector4f max;
    max.setAdd(aabbF.m_max, m_bitOffsetHigh);
    max.mul(m_bitScale);
    max.setMax(zero, max);
    max.setMin(limit, max);

    hkIntVector minI, maxI, result;
    minI.setConvertF32toS32(min);
    maxI.setConvertF32toS32(max);
    result.setConvertU32ToU16(minI, maxI);
    reinterpret_cast<hkIntVector &>(aabbOut) = result;
}

inline void hkIntSpaceUtil::restoreAabb(const hkAabb16 &aabbI, hkAabb &aabbOut) const {
    hkIntVector zero;
    zero.setZero();
    hkIntVector aabb;
    aabb.load<4>(reinterpret_cast<const unsigned int *>(&aabbI));
    hkIntVector minI, maxI;
    minI.setMergeHead16(aabb, zero);
    maxI.setMergeTail16(aabb, zero);
    hkVector4f min, max;
    minI.convertS32ToF32(min);
    maxI.convertS32ToF32(max);
    min.mul(m_bitScaleInv);
    max.mul(m_bitScaleInv);
    min.sub(m_bitOffsetLow);
    max.sub(m_bitOffsetLow);
    aabbOut.m_min = min;
    aabbOut.m_max = max;
}

inline void hkIntSpaceUtil::convertIntToFloatAabbIntSpace(const hkAabb16 &aabbI, hkAabb &aabbOut) {
    hkIntVector zero;
    zero.setZero();
    hkIntVector aabb;
    aabb.load<4>(reinterpret_cast<const unsigned int *>(&aabbI));
    hkIntVector minI, maxI;
    minI.setMergeHead16(aabb, zero);
    maxI.setMergeTail16(aabb, zero);
    hkVector4f min, max;
    minI.convertS32ToF32(min);
    maxI.convertS32ToF32(max);
    aabbOut.m_min = min;
    aabbOut.m_max = max;
}

inline void hkIntSpaceUtil::convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16 *aabbI, hkVector4f *minXYZOut, hkVector4f *maxXYZOut) {
    hkIntVector zero;
    zero.setZero();
    hkIntVector aabb0, aabb1, aabb2, aabb3;
    aabb0.load<4>(reinterpret_cast<const unsigned int *>(aabbI));
    aabb1.load<4>(reinterpret_cast<const unsigned int *>(aabbI + 1));
    aabb2.load<4>(reinterpret_cast<const unsigned int *>(aabbI + 2));
    aabb3.load<4>(reinterpret_cast<const unsigned int *>(aabbI + 3));
    {
        hkIntVector min01, min23, minXY, minZ;
        min01.setMergeHead16(aabb0, aabb1);
        min23.setMergeHead16(aabb2, aabb3);
        minXY.setMergeHead32(min01, min23);
        minZ.setMergeTail32(min01, min23);
        hkIntVector x, y, z;
        x.setMergeHead16(minXY, zero);
        y.setMergeTail16(minXY, zero);
        z.setMergeHead16(minZ, zero);
        x.convertS32ToF32(minXYZOut[0]);
        y.convertS32ToF32(minXYZOut[1]);
        z.convertS32ToF32(minXYZOut[2]);
    }
    {
        hkIntVector max01, max23, maxXY, maxZ;
        max01.setMergeTail16(aabb0, aabb1);
        max23.setMergeTail16(aabb2, aabb3);
        maxXY.setMergeHead32(max01, max23);
        maxZ.setMergeTail32(max01, max23);
        hkIntVector x, y, z;
        x.setMergeHead16(maxXY, zero);
        y.setMergeTail16(maxXY, zero);
        z.setMergeHead16(maxZ, zero);
        x.convertS32ToF32(maxXYZOut[0]);
        y.convertS32ToF32(maxXYZOut[1]);
        z.convertS32ToF32(maxXYZOut[2]);
    }
}
