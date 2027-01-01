#pragma once
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/types/hkcdray.h"

// The box is relative to the origin of the ray.
inline unsigned int hkcdRayDirectionAabbIntersect(const hkVector4f &rayInvDirection, const hkAabb &aabb, hkSimdFloat32 *__restrict fractionInOut) {
    hkVector4f dNearTemp;
    dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;
    dFarTemp.setMul(rayInvDirection, aabb.m_max);
    hkVector4f dNear;
    dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;
    dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline unsigned int hkcdIntersectRayAabb(const hkcdRay &ray, const hkAabb &aabb, hkSimdFloat32 *__restrict fractionInOut) {
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

inline hkVector4fComparison hkcdRayDirectionAabbBundleIntersect(const hkVector4f &rayInvDirection, const hkFourTransposedPointsf &aabbMin,
                                                                const hkFourTransposedPointsf &aabbMax, const hkVector4f &fraction) {
    hkFourTransposedPointsf dNearTemp;
    dNearTemp.setMulC(aabbMin, rayInvDirection);
    hkFourTransposedPointsf dFarTemp;
    dFarTemp.setMulC(aabbMax, rayInvDirection);
    hkFourTransposedPointsf dNear;
    dNear.setMin(dNearTemp, dFarTemp);
    hkFourTransposedPointsf dFar;
    dFar.setMax(dNearTemp, dFarTemp);

    hkVector4f nearYZ;
    nearYZ.setMax(dNear.m_vertices[1], dNear.m_vertices[2]);
    hkVector4f farYZ;
    farYZ.setMin(dFar.m_vertices[1], dFar.m_vertices[2]);
    hkVector4f nearX;
    nearX.setMax(dNear.m_vertices[0], hkVector4f::getZero());
    hkVector4f farX;
    farX.setMin(dFar.m_vertices[0], fraction);
    nearX.setMax(nearX, nearYZ);
    farX.setMin(farX, farYZ);
    return nearX.lessEqual(farX);
}

inline hkVector4fComparison hkcdIntersectRayAabbBundle(const hkcdRay &ray, const hkFourTransposedPointsf &aabbMin,
                                                       const hkFourTransposedPointsf &aabbMax, const hkVector4f &fraction) {
    hkFourTransposedPointsf relMin;
    relMin.setSub(aabbMin, ray.m_origin);
    hkFourTransposedPointsf relMax;
    relMax.setSub(aabbMax, ray.m_origin);
    return hkcdRayDirectionAabbBundleIntersect(ray.m_invDirection, relMin, relMax, fraction);
}
