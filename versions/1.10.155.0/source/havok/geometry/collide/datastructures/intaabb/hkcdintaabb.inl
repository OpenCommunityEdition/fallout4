#pragma once

inline void hkcdIntAabb::setEmpty() {
    m_min.splatImmediate32<0x7FFFFFFF>();
    hkIntVector zero;
    zero.setZero();
    m_max.setSubU32(zero, m_min);
}

inline void hkcdIntAabb::includePoint(const hkIntVector &point) {
    m_min.setMinS32(m_min, point);
    m_max.setMaxS32(m_max, point);
}

inline void hkcdIntAabb::expandBy(int expansion) {
    hkIntVector e;
    e.setAll(expansion);
    m_min.setSubU32(m_min, e);
    m_max.setAddU32(m_max, e);
}
