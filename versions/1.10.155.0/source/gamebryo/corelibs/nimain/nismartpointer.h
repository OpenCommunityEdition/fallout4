#pragma once

// A pointer that shares its object: each one holds a reference.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T *apObject);
    NiPointer(const NiPointer<T> &apObject);
    ~NiPointer();

    operator T *() const;
    T &operator*() const;
    T *operator->() const;

    NiPointer<T> &operator=(const NiPointer<T> &apObject);
    NiPointer<T> &operator=(T *apObject);

    bool operator==(T *pObject) const;
    bool operator!=(T *pObject) const;
    bool operator==(const NiPointer<T> &pObject) const;
    bool operator!=(const NiPointer<T> &pObject) const;

    T *getPtr() const;

    static T *MoveConstructHelper(NiPointer<T> &&amRhs) {
        T *pObject = amRhs.m_pObject;
        amRhs.m_pObject = 0;
        return pObject;
    }

    void MoveAssignHelper(NiPointer<T> &&amRhs) {
        T *pObject = m_pObject;
        m_pObject = amRhs.m_pObject;
        amRhs.m_pObject = pObject;
    }

protected:
    T *Acquire(T *apObject) {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T *apObject) {
        if (apObject)
            apObject->DecRefCount();
    }

    T *m_pObject;
};

template <class T>
inline NiPointer<T>::NiPointer(T *apObject) : m_pObject(apObject) {
    Acquire(apObject);
}

template <class T>
inline NiPointer<T>::NiPointer(const NiPointer<T> &apObject) : m_pObject(apObject.m_pObject) {
    m_pObject = Acquire(apObject.m_pObject);
}

template <class T>
inline NiPointer<T>::~NiPointer() {
    Release(m_pObject);
}

template <class T>
inline NiPointer<T>::operator T *() const {
    return m_pObject;
}

template <class T>
inline T &NiPointer<T>::operator*() const {
    return *m_pObject;
}

template <class T>
inline T *NiPointer<T>::operator->() const {
    return m_pObject;
}

template <class T>
inline NiPointer<T> &NiPointer<T>::operator=(const NiPointer<T> &apObject) {
    if (m_pObject != apObject.m_pObject) {
        T *pOld = m_pObject;
        m_pObject = Acquire(apObject.m_pObject);
        Release(pOld);
    }
    return *this;
}

template <class T>
inline NiPointer<T> &NiPointer<T>::operator=(T *apObject) {
    if (m_pObject != apObject) {
        T *pOld = m_pObject;
        m_pObject = Acquire(apObject);
        Release(pOld);
    }
    return *this;
}

template <class T>
inline bool NiPointer<T>::operator==(T *pObject) const {
    return m_pObject == pObject;
}

template <class T>
inline bool NiPointer<T>::operator!=(T *pObject) const {
    return m_pObject != pObject;
}

template <class T>
inline bool NiPointer<T>::operator==(const NiPointer<T> &pObject) const {
    return m_pObject == pObject.m_pObject;
}

template <class T>
inline bool NiPointer<T>::operator!=(const NiPointer<T> &pObject) const {
    return m_pObject != pObject.m_pObject;
}

template <class T>
inline T *NiPointer<T>::getPtr() const {
    return m_pObject;
}
