#pragma once

// A pointer that shares its object: each one holds a reference.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T *pObject) : m_pObject(Acquire(pObject)) {}
    NiPointer(const NiPointer<T> &ptr) : m_pObject(Acquire(ptr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T *() const { return m_pObject; }
    T &operator*() const { return *m_pObject; }
    T *operator->() const { return m_pObject; }
    T *getPtr() const { return m_pObject; }

    NiPointer<T> &operator=(T *pObject) {
        if (m_pObject != pObject) {
            T *pOld = m_pObject;
            m_pObject = Acquire(pObject);
            Release(pOld);
        }
        return *this;
    }
    NiPointer<T> &operator=(const NiPointer<T> &ptr) { return *this = ptr.m_pObject; }

    bool operator==(T *pObject) const { return m_pObject == pObject; }
    bool operator!=(T *pObject) const { return m_pObject != pObject; }
    bool operator==(const NiPointer<T> &ptr) const { return m_pObject == ptr.m_pObject; }
    bool operator!=(const NiPointer<T> &ptr) const { return m_pObject != ptr.m_pObject; }

protected:
    static T *MoveConstructHelper(NiPointer<T> &&ptr) {
        T *pObject = ptr.m_pObject;
        ptr.m_pObject = 0;
        return pObject;
    }
    void MoveAssignHelper(NiPointer<T> &&ptr) {
        T *pOld = m_pObject;
        m_pObject = ptr.m_pObject;
        ptr.m_pObject = 0;
        Release(pOld);
    }
    T *Acquire(T *pObject) {
        if (pObject)
            pObject->IncRefCount();
        return pObject;
    }
    void Release(T *pObject) {
        if (pObject)
            pObject->DecRefCount();
    }

    T *m_pObject;
};
