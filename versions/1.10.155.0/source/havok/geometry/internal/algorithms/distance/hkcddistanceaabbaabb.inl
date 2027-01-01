#pragma once

inline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb &aabb, const hkVector4f &center, const hkVector4f &halfExtents) {
    hkVector4f closest;
    closest.setAdd(aabb.m_max, halfExtents);
    hkVector4f expandedMin;
    expandedMin.setSub(aabb.m_min, halfExtents);
    closest.setMin(closest, center);
    closest.setMax(expandedMin, closest);
    closest.sub(center);
    return closest.lengthSquared<3>();
}

inline const hkSimdFloat32 hkcdPointAaabbDistanceSquared(const hkVector4f &point, const hkAabb &aabb) {
    hkVector4f closest;
    closest.setMin(aabb.m_max, point);
    closest.setMax(aabb.m_min, closest);
    closest.sub(point);
    return closest.lengthSquared<3>();
}
