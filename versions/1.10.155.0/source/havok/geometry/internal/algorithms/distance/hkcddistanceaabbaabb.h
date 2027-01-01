#pragma once
#include "havok/common/base/types/geometry/aabb/hkaabb.h"

hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb &aabb, const hkVector4f &center, const hkVector4f &halfExtents);
const hkSimdFloat32 hkcdPointAaabbDistanceSquared(const hkVector4f &point, const hkAabb &aabb);

#include "havok/geometry/internal/algorithms/distance/hkcddistanceaabbaabb.inl"
