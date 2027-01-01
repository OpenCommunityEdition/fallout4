#pragma once

template <class T>
inline hkRelArray<T>::hkRelArray(unsigned short size, const void *ptr) {
    set(size, ptr);
}

template <class T>
inline void hkRelArray<T>::set(unsigned short size, const void *ptr) {
    m_size = size;
    m_offset = static_cast<unsigned short>(static_cast<const char *>(ptr) - reinterpret_cast<const char *>(this));
}

template <class T>
inline const T &hkRelArray<T>::operator[](int index) const {
    return begin()[index];
}

template <class T>
inline T &hkRelArray<T>::operator[](int index) {
    return begin()[index];
}

template <class T>
inline unsigned short hkRelArray<T>::getSize() const {
    return m_size;
}

template <class T>
inline unsigned short hkRelArray<T>::getOffset() const {
    return m_offset;
}

template <class T>
inline const T *hkRelArray<T>::begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
}

template <class T>
inline T *hkRelArray<T>::begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
}

template <class T>
inline void hkRelArray<T>::_setSize(int size) {
    m_size = static_cast<unsigned short>(size);
}

template <class T>
inline void hkRelArray<T>::_setOffset(int offset) {
    m_offset = static_cast<unsigned short>(offset);
}
