#pragma once

inline hkAabb::hkAabb(const hkVector4f &min, const hkVector4f &max) : m_min(min), m_max(max) {}

inline unsigned int hkAabb::overlaps(const hkAabb &other) const {
    hkVector4fComparison xmin = m_min.lessEqual(other.m_max);
    hkVector4fComparison xmax = other.m_min.lessEqual(m_max);
    hkVector4fComparison both;
    both.setAnd(xmin, xmax);
    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// Where the boxes do not overlap on an axis, smallestNonHitAabbInOut is cut so that it ends before the other box.
inline unsigned int hkAabb::overlapsUpdateSmallestNonExtraHitAabb(const hkAabb &other, hkAabb &smallestNonHitAabbInOut) const {
    hkVector4fComparison mincomp;
    hkVector4fComparison maxcomp;
    mincomp = m_min.lessEqual(other.m_max);
    maxcomp = other.m_min.lessEqual(m_max);
    hkVector4f newMax;
    hkVector4f newMin;
    newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
    newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);
    hkVector4fComparison both;
    both.setAnd(maxcomp, mincomp);
    smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
    smallestNonHitAabbInOut.m_max.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

inline unsigned int hkAabb::contains(const hkAabb &other) const {
    hkVector4fComparison xmin = m_min.lessEqual(other.m_min);
    hkVector4fComparison xmax = other.m_max.lessEqual(m_max);
    hkVector4fComparison both;
    both.setAnd(xmin, xmax);
    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

inline unsigned int hkAabb::notContains(const hkAabb &other) const {
    hkVector4fComparison xmin = other.m_min.less(m_min);
    hkVector4fComparison xmax = m_max.less(other.m_max);
    hkVector4fComparison both;
    both.setOr(xmin, xmax);
    return both.anyIsSet<hkVector4ComparisonMask::MASK_XYZ>();
}

inline unsigned int hkAabb::containsPoint(const hkVector4f &other) const {
    hkVector4fComparison xmin = m_min.lessEqual(other);
    hkVector4fComparison xmax = other.lessEqual(m_max);
    hkVector4fComparison both;
    both.setAnd(xmin, xmax);
    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

inline bool hkAabb::isEmpty() const {
    return m_max.less(m_min).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>() != 0;
}

inline void hkAabb::includePoint(const hkVector4f &point) {
    m_min.setMin(m_min, point);
    m_max.setMax(m_max, point);
}

inline void hkAabb::includeAabb(const hkAabb &aabb) {
    m_min.setMin(m_min, aabb.m_min);
    m_max.setMax(m_max, aabb.m_max);
}

inline void hkAabb::setFull() {
    m_max = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    m_min.setNeg<4>(m_max);
}

inline void hkAabb::setEmpty() {
    m_min = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    m_max.setNeg<4>(m_min);
}

inline void hkAabb::getCenter(hkVector4f &c) const {
    hkVector4f sum;
    sum.setAdd(m_min, m_max);
    c.setMul(sum, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
}

inline void hkAabb::getCenter2(hkVector4f &c) const {
    c.setAdd(m_min, m_max);
}

inline void hkAabb::getHalfExtents(hkVector4f &he) const {
    hkVector4f extents;
    extents.setSub(m_max, m_min);
    he.setMul(extents, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
}

inline void hkAabb::getExtents(hkVector4f &e) const {
    e.setSub(m_max, m_min);
}

inline void hkAabb::getVertex(int index, hkVector4f &vertex) const {
    hkVector4fComparison comp;
    comp.set(static_cast<hkVector4ComparisonMask::Mask>(index));
    vertex.setSelect(comp, m_max, m_min);
}

inline void hkAabb::expandBy(const hkSimdFloat32 &exp) {
    m_max.setAdd(m_max, exp);
    m_min.setSub(m_min, exp);
}

inline void hkAabb::scaleBy(const hkSimdFloat32 &scale) {
    const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    const hkSimdFloat32 factor = half - scale * half;
    hkVector4f offset;
    offset.setSub(m_min, m_max);
    offset.mul(factor);
    m_min.sub(offset);
    m_max.add(offset);
}

inline unsigned int hkAabb::equals(const hkAabb &aabb) const {
    hkVector4fComparison xmin = m_min.equal(aabb.m_min);
    hkVector4fComparison xmax = m_max.equal(aabb.m_max);
    hkVector4fComparison both;
    both.setAnd(xmin, xmax);
    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

inline void hkAabb::setIntersection(const hkAabb &aabb0, const hkAabb &aabb1) {
    m_min.setMax(aabb0.m_min, aabb1.m_min);
    m_max.setMin(aabb0.m_max, aabb1.m_max);
}

inline void hkAabb::setUnion(const hkAabb &aabb0, const hkAabb &aabb1) {
    m_min.setMin(aabb0.m_min, aabb1.m_min);
    m_max.setMax(aabb0.m_max, aabb1.m_max);
}

inline void hkAabb::setExpandBy(const hkAabb &aabb, const hkSimdFloat32 &exp) {
    m_max.setAdd(aabb.m_max, exp);
    m_min.setSub(aabb.m_min, exp);
}

inline void hkAabb::setFromCenterRadius(const hkVector4f &center, const hkSimdFloat32 &radius) {
    const hkSimdFloat32 r = radius;
    m_min.setSub(center, r);
    m_max.setAdd(center, r);
}

inline void hkAabb::setFromCenterRadius(const hkVector4f &center, const hkVector4f &radius) {
    m_min.setSub(center, radius);
    m_max.setAdd(center, radius);
}

inline void hkAabb::setFromPoint(const hkVector4f &x) {
    m_min = x;
    m_max = x;
}

inline void hkAabb::setFromLine(const hkVector4f &x, const hkVector4f &y) {
    m_min.setMin(x, y);
    m_max.setMax(x, y);
}

inline void hkAabb::setFromTriangle(const hkVector4f &x, const hkVector4f &y, const hkVector4f &z) {
    setFromLine(x, y);
    includePoint(z);
}

inline void hkAabb::setFromTetrahedron(const hkVector4f &x, const hkVector4f &y, const hkVector4f &z, const hkVector4f &w) {
    setFromTriangle(x, y, z);
    includePoint(w);
}
