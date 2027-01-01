#pragma once

class hkFinishLoadedObjectFlag;
template <class T> class hkRefLoan;
template <class T> class hkRefNew;
template <class T> class hkRefPtr;

template <class T>
class hkRefNew {
    hkRefNew();
public:
    hkRefNew(T *);
    T * stealOwnership();
private:
    void operator=(const hkRefNew<T> &);
    T * m_pntr;
};

template <class T>
class hkRefLoan {
    hkRefLoan();
public:
    hkRefLoan(T *);
    operator T *() const;
private:
    void operator=(const hkRefLoan<T> &);
    T * m_pntr;
};

template <class T>
class hkRefPtr {
public:
    typedef hkRefPtr<T> ThisType;
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkRefPtr(T * e);
    hkRefPtr(hkFinishLoadedObjectFlag e);
    hkRefPtr(hkRefNew<T> e);
    hkRefPtr(hkRefLoan<T> e);
    hkRefPtr(const hkRefPtr<T> & e);
    hkRefPtr();
    ~hkRefPtr();
    void operator=(T * e);
    void operator=(hkRefNew<T> e);
    void operator=(hkRefLoan<T> e);
    void operator=(const hkRefPtr<T> & e);
    T * val() const;
    T * operator->() const;
    void setAndDontIncrementRefCount(T * e);
    void unsetAndDontDecrementRefCount();
    operator T *() const;
private:
    T * m_pntr;
};
