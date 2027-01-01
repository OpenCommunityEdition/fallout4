#pragma once

template <class T, class INT, int MASK>
inline hkPtrAndInt<T, INT, MASK>::hkPtrAndInt() : m_ptrAndInt(0) {}

template <class T, class INT, int MASK>
inline hkPtrAndInt<T, INT, MASK>::hkPtrAndInt(T *pntr, INT i) : m_ptrAndInt(reinterpret_cast<unsigned __int64>(pntr) | static_cast<unsigned __int64>(i)) {}

template <class T, class INT, int MASK>
inline hkPtrAndInt<T, INT, MASK>::hkPtrAndInt(const hkPtrAndInt<T, INT, MASK> &other) : m_ptrAndInt(other.m_ptrAndInt) {}

template <class T, class INT, int MASK>
inline void hkPtrAndInt<T, INT, MASK>::operator=(const hkPtrAndInt<T, INT, MASK> &other) {
    m_ptrAndInt = other.m_ptrAndInt;
}

template <class T, class INT, int MASK>
inline T *hkPtrAndInt<T, INT, MASK>::getPtr() const {
    return reinterpret_cast<T *>(m_ptrAndInt & ~static_cast<unsigned __int64>(MASK));
}

template <class T, class INT, int MASK>
inline T *hkPtrAndInt<T, INT, MASK>::operator->() const {
    return getPtr();
}

template <class T, class INT, int MASK>
inline hkPtrAndInt<T, INT, MASK>::operator T *() const {
    return getPtr();
}

template <class T, class INT, int MASK>
inline INT hkPtrAndInt<T, INT, MASK>::getInt() const {
    return static_cast<INT>(m_ptrAndInt) & MASK;
}

template <class T, class INT, int MASK>
inline void hkPtrAndInt<T, INT, MASK>::setPtr(T *e) {
    m_ptrAndInt = reinterpret_cast<unsigned __int64>(e) | getInt();
}

template <class T, class INT, int MASK>
inline void hkPtrAndInt<T, INT, MASK>::setInt(INT i) {
    m_ptrAndInt &= ~static_cast<unsigned __int64>(MASK);
    m_ptrAndInt |= static_cast<unsigned __int64>(i);
}
