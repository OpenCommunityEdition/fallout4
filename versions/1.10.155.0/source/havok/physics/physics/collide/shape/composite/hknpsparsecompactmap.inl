#pragma once

template <class KEY>
inline hknpSparseCompactMap<KEY>::hknpSparseCompactMap(hkFinishLoadedObjectFlag flag) : m_primaryKeyToIndex(flag), m_valueAndSecondaryKeys(flag) {
}

template <class KEY>
inline unsigned int hknpSparseCompactMap<KEY>::lookup(unsigned int key) const {
    if (m_secondaryKeyMask == 0xFFFFFFFF) {
        return 0xFFFFFFFF;
    }
    const int primaryKey = key >> m_sencondaryKeyBits;
    const unsigned int secondaryKey = key & m_secondaryKeyMask;
    unsigned int start = m_primaryKeyToIndex[primaryKey];
    unsigned int end = m_primaryKeyToIndex[primaryKey + 1];
    while (start < end) {
        const unsigned int mid = (start + end) >> 1;
        const unsigned int value = m_valueAndSecondaryKeys[mid];
        if ((value & m_secondaryKeyMask) > secondaryKey) {
            end = mid;
        } else if ((value & m_secondaryKeyMask) < secondaryKey) {
            start = mid + 1;
        } else {
            return value >> m_sencondaryKeyBits;
        }
    }
    return 0xFFFFFFFF;
}
