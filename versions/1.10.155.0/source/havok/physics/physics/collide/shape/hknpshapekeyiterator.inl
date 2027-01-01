#pragma once

template <int SIZE>
inline bool hknpShapeKeyIterator<SIZE>::isValid() const {
    return m_index < m_numKeys;
}

template <int SIZE>
inline const unsigned int &hknpShapeKeyIterator<SIZE>::getShapeKey() const {
    return m_keys[m_index];
}
