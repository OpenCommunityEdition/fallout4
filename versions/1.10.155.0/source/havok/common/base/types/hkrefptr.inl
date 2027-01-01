#pragma once

template <class T>
__forceinline hkRefPtr<T>::hkRefPtr() : m_pntr(0) {}

template <class T>
__forceinline hkRefPtr<T>::hkRefPtr(hkFinishLoadedObjectFlag) {}

template <class T>
__forceinline hkRefPtr<T>::hkRefPtr(const hkRefPtr<T> &rp) {
    if (rp.m_pntr) {
        rp.m_pntr->addReference();
    }
    m_pntr = rp.m_pntr;
}

template <class T>
__forceinline hkRefPtr<T>::hkRefPtr(hkRefLoan<T> r) {
    T *p = r;
    if (p) {
        p->addReference();
    }
    m_pntr = p;
}

template <class T>
__forceinline hkRefPtr<T>::hkRefPtr(hkRefNew<T> r) : m_pntr(r.stealOwnership()) {}

template <class T>
__forceinline hkRefPtr<T>::hkRefPtr(T *ptr) {
    if (ptr) {
        ptr->addReference();
    }
    m_pntr = ptr;
}

template <class T>
__forceinline hkRefPtr<T>::~hkRefPtr() {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = 0;
}

template <class T>
__forceinline void hkRefPtr<T>::operator=(const hkRefPtr<T> &rp) {
    if (rp.m_pntr) {
        rp.m_pntr->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = rp.m_pntr;
}

template <class T>
__forceinline void hkRefPtr<T>::operator=(hkRefLoan<T> r) {
    *this = static_cast<T *>(r);
}

template <class T>
__forceinline void hkRefPtr<T>::operator=(hkRefNew<T> r) {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = r.stealOwnership();
}

template <class T>
__forceinline void hkRefPtr<T>::operator=(T *ptr) {
    if (ptr) {
        ptr->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = ptr;
}

template <class T>
__forceinline T *hkRefPtr<T>::val() const {
    return m_pntr;
}

template <class T>
__forceinline T *hkRefPtr<T>::operator->() const {
    return m_pntr;
}

template <class T>
__forceinline void hkRefPtr<T>::setAndDontIncrementRefCount(T *ptr) {
    if (m_pntr && m_pntr != ptr) {
        m_pntr->removeReference();
    }
    m_pntr = ptr;
}

template <class T>
__forceinline void hkRefPtr<T>::unsetAndDontDecrementRefCount() {
    m_pntr = 0;
}

template <class T>
__forceinline hkRefPtr<T>::operator T *() const {
    return m_pntr;
}
