#pragma once

inline unsigned int hkAabb24_16_24_WithKey::getMinXSortKey() const {
    return m_min.m_comp.m_xxxhy;
}

inline unsigned int hkAabb24_16_24_WithKey::getMaxXSortKey() const {
    return m_max.m_comp.m_xxxhy;
}

inline unsigned __int64 hkAabb24_16_24::yzDisjoint(const hkAabb24_16_24 &a, const hkAabb24_16_24 &b) {
    const unsigned __int64 ba = b.m_max.m_u64 - a.m_min.m_u64;
    const unsigned __int64 ab = a.m_max.m_u64 - b.m_min.m_u64;
    return (ba | ab) & 0x0000008000800000ULL;
}
