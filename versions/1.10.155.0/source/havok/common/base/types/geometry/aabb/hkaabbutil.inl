#pragma once

inline void hkAabbUtil::calcAabb(const hkTransformf &localToWorld, const hkVector4f &halfExtents, const hkSimdFloat32 &extraRadius, hkAabb &aabbOut) {
    hkVector4f x;
    hkVector4f y;
    hkVector4f z;
    x.setMul(localToWorld.getColumn<0>(), halfExtents.getComponent<0>());
    y.setMul(localToWorld.getColumn<1>(), halfExtents.getComponent<1>());
    z.setMul(localToWorld.getColumn<2>(), halfExtents.getComponent<2>());
    x.setAbs(x);
    y.setAbs(y);
    z.setAbs(z);
    z.setAdd(z, extraRadius);

    hkVector4f max;
    max.setAdd(x, y);
    max.setAdd(max, z);
    hkVector4f min;
    min.setNeg<4>(max);
    max.setAdd(max, localToWorld.getTranslation());
    min.setAdd(min, localToWorld.getTranslation());
    aabbOut.m_max = max;
    aabbOut.m_min = min;
}

inline void hkAabbUtil::calcAabb(const hkTransformf &localToWorld, const hkVector4f &halfExtents, const hkVector4f &center,
    const hkSimdFloat32 &extraRadius, hkAabb &aabbOut) {
    hkVector4f x;
    hkVector4f y;
    hkVector4f z;
    x.setMul(localToWorld.getColumn<0>(), halfExtents.getComponent<0>());
    y.setMul(localToWorld.getColumn<1>(), halfExtents.getComponent<1>());
    z.setMul(localToWorld.getColumn<2>(), halfExtents.getComponent<2>());
    x.setAbs(x);
    y.setAbs(y);
    z.setAbs(z);
    z.setAdd(z, extraRadius);

    hkVector4f max;
    max.setAdd(x, y);
    max.setAdd(max, z);
    hkVector4f centerInWorld;
    centerInWorld._setTransformedPos(localToWorld, center);
    hkVector4f min;
    min.setNeg<4>(max);
    aabbOut.m_max.setAdd(centerInWorld, max);
    aabbOut.m_min.setAdd(min, centerInWorld);
}

inline void hkAabbUtil::calcAabb(const hkTransformf &localToWorld, const hkVector4f &halfExtents, const hkVector4f &center, hkAabb &aabbOut) {
    hkVector4f x;
    hkVector4f y;
    hkVector4f z;
    x.setMul(localToWorld.getColumn<0>(), halfExtents.getComponent<0>());
    y.setMul(localToWorld.getColumn<1>(), halfExtents.getComponent<1>());
    z.setMul(localToWorld.getColumn<2>(), halfExtents.getComponent<2>());
    x.setAbs(x);
    y.setAbs(y);
    z.setAbs(z);

    hkVector4f max;
    max.setAdd(x, y);
    max.setAdd(max, z);
    hkVector4f centerInWorld;
    centerInWorld._setTransformedPos(localToWorld, center);
    hkVector4f min;
    min.setNeg<4>(max);
    aabbOut.m_max.setAdd(centerInWorld, max);
    aabbOut.m_min.setAdd(min, centerInWorld);
}

__forceinline void hkAabbUtil::transformAabbIntoLocalSpace(const hkTransformf &localToWorld, const hkAabb &aabbIn, hkAabb &aabbOut) {
    hkVector4f center;
    hkVector4f halfExtents;
    aabbIn.getCenter(center);
    aabbIn.getHalfExtents(halfExtents);
    hkMatrix3f worldToLocal;
    worldToLocal._setTranspose(localToWorld.getRotation());
    hkVector4f x;
    hkVector4f y;
    hkVector4f z;
    x.setMul(worldToLocal.getColumn<0>(), halfExtents.getComponent<0>());
    y.setMul(worldToLocal.getColumn<1>(), halfExtents.getComponent<1>());
    z.setMul(worldToLocal.getColumn<2>(), halfExtents.getComponent<2>());
    x.setAbs(x);
    y.setAbs(y);
    z.setAbs(z);

    hkVector4f max;
    max.setAdd(x, y);
    max.setAdd(max, z);
    hkVector4f min;
    min.setNeg<4>(max);
    hkVector4f centerInLocal;
    centerInLocal._setTransformedInversePos(localToWorld, center);
    min.setAdd(min, centerInLocal);
    max.setAdd(centerInLocal, max);
    aabbOut.m_max = max;
    aabbOut.m_min = min;
}

inline void hkAabbUtil::calcAabb(const hkVector4f &center, const hkSimdFloat32 &radius, hkAabb &aabbOut) {
    aabbOut.m_min.setSub(center, radius);
    aabbOut.m_min.zeroComponent<3>();
    aabbOut.m_max.setAdd(center, radius);
    aabbOut.m_max.zeroComponent<3>();
}

inline hkSimdFloat32 hkAabbUtil::getOuterRadius(const hkAabb &aabb) {
    return aabb.m_min.distanceTo(aabb.m_max) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
}

// 0 inside the box.
inline hkSimdFloat32 hkAabbUtil::distanceSquared(const hkAabb &aabb, const hkVector4f &position) {
    hkVector4f offset;
    offset.setMin(position, aabb.m_max);
    offset.setMax(offset, aabb.m_min);
    offset.sub(position);
    hkSimdFloat32 distance = offset.lengthSquared<3>();
    hkVector4fComparison inside;
    inside.setAnd(aabb.m_min.lessEqual(position), position.lessEqual(aabb.m_max));
    distance.zeroIfTrue(inside.horizontalAnd<3>());
    return distance;
}

// The smallest distance between two faces that look the same way.
inline hkSimdFloat32 hkAabbUtil::calcMinGap(const hkAabb &inner, const hkAabb &outer) {
    hkVector4f gapMin;
    hkVector4f gapMax;
    gapMin.setSub(inner.m_min, outer.m_min);
    gapMax.setSub(outer.m_max, inner.m_max);
    gapMin.setMin(gapMin, gapMax);
    return gapMin.horizontalMin<3>();
}

inline void hkAabbUtil::getVertex(const hkAabb &aabb, int index, hkVector4f &vertex) {
    hkVector4fComparison comp;
    comp.set(static_cast<hkVector4ComparisonMask::Mask>(index));
    vertex.setSelect(comp, aabb.m_min, aabb.m_max);
    vertex.zeroComponent<3>();
}

template <int INDEX>
inline void hkAabbUtil::getVertex(const hkAabb &aabb, hkVector4f &vertex) {
    vertex.setSelect<INDEX>(aabb.m_min, aabb.m_max);
    vertex.zeroComponent<3>();
}

inline void hkAabbUtil::get8Vertices(const hkAabb &aabb, hkVector4f *vertices) {
    getVertex<0>(aabb, vertices[0]);
    getVertex<1>(aabb, vertices[1]);
    getVertex<2>(aabb, vertices[2]);
    getVertex<3>(aabb, vertices[3]);
    getVertex<4>(aabb, vertices[4]);
    getVertex<5>(aabb, vertices[5]);
    getVertex<6>(aabb, vertices[6]);
    getVertex<7>(aabb, vertices[7]);
}

inline void hkAabbUtil::expandAabbByMotion(const hkAabb &aabbIn, const hkVector4f &motion, hkAabb &aabbOut) {
    hkVector4f min;
    hkVector4f max;
    min.setAdd(aabbIn.m_min, motion);
    max.setAdd(aabbIn.m_max, motion);
    min.setMin(min, aabbIn.m_min);
    max.setMax(max, aabbIn.m_max);
    aabbOut.m_min = min;
    aabbOut.m_max = max;
}

inline void hkAabbUtil::expandAabbByMotion(const hkAabb &aabbIn, const hkVector4f &motionA, const hkVector4f &motionB, const hkSimdFloat32 &radius,
    hkAabb &aabbOut) {
    hkVector4f zero;
    zero.setZero();
    hkVector4f min;
    hkVector4f max;
    min.setMin(zero, motionA);
    max.setMax(zero, motionA);
    min.setMin(min, motionB);
    max.setMax(max, motionB);
    min.setSub(min, radius);
    max.setAdd(max, radius);
    aabbOut.m_min.setAdd(aabbIn.m_min, min);
    aabbOut.m_max.setAdd(aabbIn.m_max, max);
}

// The first motion can also turn: it stays inside the circle whose diameter it is.
inline void hkAabbUtil::expandAabbByMotionCircle(const hkAabb &aabbIn, const hkVector4f &motionA, const hkVector4f &motionB, const hkSimdFloat32 &radius,
    hkAabb &aabbOut) {
    const hkSimdFloat32 circleRadius = motionA.length<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f center;
    center.setMul(motionA, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f min;
    hkVector4f max;
    min.setSub(center, circleRadius);
    max.setAdd(center, circleRadius);
    min.setMin(min, motionB);
    max.setMax(max, motionB);
    min.setSub(min, radius);
    max.setAdd(max, radius);
    aabbOut.m_min.setAdd(aabbIn.m_min, min);
    aabbOut.m_max.setAdd(aabbIn.m_max, max);
}
