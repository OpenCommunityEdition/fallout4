#pragma once

struct BSIntrusiveRefCounted;
template <class T, template <class> class U> class BSTSmartPointer;

template <class T, template <class> class U>
class BSTSmartPointer {
public:
    typedef U<T> PolicyType;
    typedef T ObjectType;
    T * GetPtr() const;
    BSTSmartPointer(BSTSmartPointer<T, U> && apRhs);
    BSTSmartPointer(const BSTSmartPointer<T, U> & apRhs);
    BSTSmartPointer(T * apRhs);
    BSTSmartPointer();
    ~BSTSmartPointer();
    const BSTSmartPointer<T, U> & operator=(BSTSmartPointer<T, U> && aRhs);
    const BSTSmartPointer<T, U> & operator=(const BSTSmartPointer<T, U> & aRhs);
    const BSTSmartPointer<T, U> & operator=(T * aRhs);
    T & operator*() const;
    T * operator->() const;
    bool operator!() const;
    typedef void (*ConversionType0)();
    operator ConversionType0() const;
    bool operator==(const T * apPtr) const;
    bool operator!=(const T * apPtr) const;
    bool operator>(const T *) const;
    bool operator>=(const T *) const;
    bool operator<(const T *) const;
    bool operator<=(const T *) const;
protected:
    void SetPtr(T *);
private:
    T * pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    template <class U>
    struct RemoveConst {
        typedef T NonConstType;
    };
    BSTSmartPointerIntrusiveRefCount();
    ~BSTSmartPointerIntrusiveRefCount();
    static T * Acquire(T * apPtr);
    static void Release(T * apPtr);
    static T * CAS(T **, T *, T *);
};

template <class T>
struct BSTSmartPointerGamebryoRefCount {
    BSTSmartPointerGamebryoRefCount();
    ~BSTSmartPointerGamebryoRefCount();
    // TODO Acquire: DEPENDENT * Acquire(DEPENDENT *)
    // TODO Release: void Release(DEPENDENT *)
    // TODO CAS: DEPENDENT * CAS(DEPENDENT **, DEPENDENT *, DEPENDENT *)
};

template <class T>
struct BSTSmartPointerHavokRefCount {
    BSTSmartPointerHavokRefCount();
    ~BSTSmartPointerHavokRefCount();
    static T * Acquire(T * apPtr);
    static void Release(T * apPtr);
    static T * CAS(T **, T *, T *);
};

template <class T>
struct BSTSmartPointerAutoPtr {
    BSTSmartPointerAutoPtr();
    ~BSTSmartPointerAutoPtr();
    // TODO Acquire: DEPENDENT * Acquire(DEPENDENT *&)
    // TODO Release: void Release(DEPENDENT *)
};

struct BSIntrusiveRefCounted {
private:
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted &);
public:
    BSIntrusiveRefCounted();
    unsigned int IncRef();
    unsigned int DecRef();
    unsigned int QRefCount() const;
protected:
    ~BSIntrusiveRefCounted();
private:
    BSIntrusiveRefCounted & operator=(const BSIntrusiveRefCounted &);
    unsigned int uiRefCount;  // 0x0
};
