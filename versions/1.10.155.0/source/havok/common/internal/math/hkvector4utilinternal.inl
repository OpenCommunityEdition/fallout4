#pragma once

namespace hkVector4UtilInternal {

// Half of it: xy + yz + zx
static inline hkSimdFloat32 surfaceArea(const hkAabb &aabb) {
    hkVector4f extents;
    extents.setSub(aabb.m_max, aabb.m_min);
    hkVector4f permuted;
    permuted.setPermutation<hkVectorPermutation::YZXW>(extents);
    return permuted.dot<3>(extents);
}

}  // namespace hkVector4UtilInternal
