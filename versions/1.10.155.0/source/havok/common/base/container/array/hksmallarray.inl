#pragma once

template <class T>
inline int hkSmallArray<T>::getSize() const {
    return m_size;
}

template <class T>
inline int hkSmallArray<T>::getCapacity() const {
    return m_capacityAndFlags & CAPACITY_MASK;
}

template <class T>
inline hkBool hkSmallArray<T>::isEmpty() const {
    return m_size == 0;
}

template <class T>
inline hkBool hkSmallArray<T>::isLocked() {
    return (m_capacityAndFlags & LOCKED_FLAG) != 0;
}

template <class T>
inline T &hkSmallArray<T>::operator[](int i) {
    return m_data[i];
}

template <class T>
inline const T &hkSmallArray<T>::operator[](int i) const {
    return m_data[i];
}

template <class T>
inline T &hkSmallArray<T>::back() {
    return m_data[m_size - 1];
}

template <class T>
inline const T &hkSmallArray<T>::back() const {
    return m_data[m_size - 1];
}

template <class T>
inline int hkSmallArray<T>::indexOf(const T &t) const {
    for (int i = 0; i < m_size; ++i) {
        if (m_data[i] == t) {
            return i;
        }
    }
    return -1;
}

template <class T>
inline T *hkSmallArray<T>::begin() {
    return m_data;
}

template <class T>
inline const T *hkSmallArray<T>::begin() const {
    return m_data;
}

template <class T>
inline T *hkSmallArray<T>::end() {
    return m_data + m_size;
}

template <class T>
inline const T *hkSmallArray<T>::end() const {
    return m_data + m_size;
}
