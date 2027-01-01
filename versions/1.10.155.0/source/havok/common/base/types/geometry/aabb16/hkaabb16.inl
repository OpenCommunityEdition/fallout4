#pragma once
#include "havok/common/base/math/functions/hkmathfuncs.h"

inline void hkAabb16::getKey(unsigned short &key) const {
    key = m_key;
}

template <class T>
inline void hkAabb16::setKey(T key) {
    m_key = static_cast<unsigned short>(key);
    m_key1 = static_cast<unsigned short>(key >> 16);
}

inline void hkAabb16::getKey(unsigned int &key) const {
    key = m_key | (m_key1 << 16);
}

inline void hkAabb16::setEmpty() {
    m_min[0] = m_min[1] = m_min[2] = 0xffff;
    m_max[0] = m_max[1] = m_max[2] = 0;
    m_key = 0;
    m_key1 = 0;
}

// Comes after all others in a list that is sorted along x.
inline void hkAabb16::setEndMarker() {
    m_min[0] = m_min[1] = m_min[2] = 0x7fff;
    m_max[0] = m_max[1] = m_max[2] = 0;
}

inline bool hkAabb16::isEndMarker() const {
    return m_min[0] == 0x7fff && m_max[0] == 0;
}

inline void hkAabb16::set(const hkAabb16 &other) {
    _mm_store_ps(reinterpret_cast<float *>(this), _mm_load_ps(reinterpret_cast<const float *>(&other)));
}

inline bool hkAabb16::isEmpty() const {
    return static_cast<unsigned short>(~m_min[2] | ~m_min[1] | m_max[2] | m_max[1] | m_max[0] | ~m_min[0]) == 0;
}

inline void hkAabb16::setEmptyKeyUnchanged() {
    m_min[0] = m_min[1] = m_min[2] = 0xffff;
    m_max[0] = m_max[1] = m_max[2] = 0;
}

inline bool hkAabb16::isValid() const {
    return m_min[0] < m_max[0] && m_min[1] < m_max[1] && m_min[2] < m_max[2];
}

inline unsigned int hkAabb16::getMinXSortKey() const {
    return m_min[0];
}

inline unsigned int hkAabb16::getMaxXSortKey() const {
    return m_max[0];
}

inline void hkAabb16::getExtent(unsigned int *extent) const {
    extent[0] = m_max[0] - m_min[0];
    extent[1] = m_max[1] - m_min[1];
    extent[2] = m_max[2] - m_min[2];
}

inline void hkAabb16::getCenter(unsigned int *c) const {
    c[0] = (m_min[0] >> 1) + (m_max[0] >> 1);
    c[1] = (m_min[1] >> 1) + (m_max[1] >> 1);
    c[2] = (m_min[2] >> 1) + (m_max[2] >> 1);
}

inline void hkAabb16::getCenter2(unsigned int *c) const {
    c[0] = m_min[0] + m_max[0];
    c[1] = m_min[1] + m_max[1];
    c[2] = m_min[2] + m_max[2];
}

// The highest bit of a difference tells its sign, for two components at once.
inline unsigned int hkAabb16::disjoint(const hkAabb16 &testAabb) const {
    const unsigned int xyMax = reinterpret_cast<const unsigned int &>(m_max[0]) - reinterpret_cast<const unsigned int &>(testAabb.m_min[0]);
    const unsigned int xyMin = reinterpret_cast<const unsigned int &>(testAabb.m_max[0]) - reinterpret_cast<const unsigned int &>(m_min[0]);
    const unsigned int zMax = m_max[2] - testAabb.m_min[2];
    const unsigned int zMin = testAabb.m_max[2] - m_min[2];
    return (xyMax | xyMin | zMax | zMin) & 0x80008000;
}

inline unsigned int hkAabb16::overlaps(const hkAabb16 &testAabb) const {
    return !disjoint(testAabb);
}

inline void hkAabb16::includePoint(unsigned int *c) {
    m_max[0] = hkMath::max2(m_max[0], static_cast<unsigned short>(c[0]));
    m_max[1] = hkMath::max2(m_max[1], static_cast<unsigned short>(c[1]));
    m_max[2] = hkMath::max2(m_max[2], static_cast<unsigned short>(c[2]));
    m_min[0] = hkMath::min2(m_min[0], static_cast<unsigned short>(c[0]));
    m_min[1] = hkMath::min2(m_min[1], static_cast<unsigned short>(c[1]));
    m_min[2] = hkMath::min2(m_min[2], static_cast<unsigned short>(c[2]));
}

inline void hkAabb16::includeAabb(const hkAabb16 &in) {
    m_max[0] = hkMath::max2(m_max[0], in.m_max[0]);
    m_max[1] = hkMath::max2(m_max[1], in.m_max[1]);
    m_max[2] = hkMath::max2(m_max[2], in.m_max[2]);
    m_min[0] = hkMath::min2(m_min[0], in.m_min[0]);
    m_min[1] = hkMath::min2(m_min[1], in.m_min[1]);
    m_min[2] = hkMath::min2(m_min[2], in.m_min[2]);
}

inline unsigned int hkAabb16::contains(const hkAabb16 &testAabb) const {
    unsigned int outside = static_cast<unsigned short>(m_max[2] - testAabb.m_max[2]);
    outside |= static_cast<unsigned short>(m_max[1] - testAabb.m_max[1]);
    outside |= static_cast<unsigned short>(m_max[0] - testAabb.m_max[0]);
    outside |= static_cast<unsigned short>(testAabb.m_min[2] - m_min[2]);
    outside |= static_cast<unsigned short>(testAabb.m_min[1] - m_min[1]);
    outside |= static_cast<unsigned short>(testAabb.m_min[0] - m_min[0]);
    return ~outside & 0x8000;
}

inline bool hkAabb16::isEqual(const hkAabb16 &other) const {
    unsigned short difference = m_max[2] - other.m_max[2];
    difference |= static_cast<unsigned short>(m_max[1] - other.m_max[1]);
    difference |= static_cast<unsigned short>(m_max[0] - other.m_max[0]);
    difference |= static_cast<unsigned short>(other.m_min[2] - m_min[2]);
    difference |= static_cast<unsigned short>(other.m_min[1] - m_min[1]);
    difference |= static_cast<unsigned short>(other.m_min[0] - m_min[0]);
    return difference == 0;
}

inline unsigned int hkAabb16::containsDontTouch(const hkAabb16 &testAabb) const {
    unsigned int outside = m_max[2] - testAabb.m_max[2] - 1;
    outside |= m_max[1] - testAabb.m_max[1] - 1;
    outside |= m_max[0] - testAabb.m_max[0] - 1;
    outside |= testAabb.m_min[2] - m_min[2] - 1;
    outside |= testAabb.m_min[1] - m_min[1] - 1;
    outside |= testAabb.m_min[0] - m_min[0] - 1;
    return ~outside & 0x8000;
}

inline unsigned int hkAabb16::yzDisjoint(const hkAabb16 &a, const hkAabb16 &b) {
    const unsigned int ba = reinterpret_cast<const unsigned int &>(b.m_max[1]) - reinterpret_cast<const unsigned int &>(a.m_min[1]);
    const unsigned int ab = reinterpret_cast<const unsigned int &>(a.m_max[1]) - reinterpret_cast<const unsigned int &>(b.m_min[1]);
    return (ba | ab) & 0x80008000;
}

inline void hkAabb16::setIntersection(const hkAabb16 &aabb0, const hkAabb16 &aabb1) {
    const __m128i a = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabb0));
    const __m128i b = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabb1));
    const __m128i min = _mm_max_epi16(a, b);
    const __m128i max = _mm_min_epi16(a, b);
    _mm_store_si128(reinterpret_cast<__m128i *>(this), max);
    _mm_storel_pd(reinterpret_cast<double *>(this), _mm_castsi128_pd(min));
}
