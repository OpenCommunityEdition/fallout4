#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include <intrin.h>

#undef BS_FILE
#ifdef BS_ALT_BSTSMARTPOINTER   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\bssystem\\BSTSmartPointer.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/BSTSmartPointer.h"
#endif

namespace BSTSmartPointerPrivate {
    void IfHelperDummy();
    typedef void (*IfHelperType)();
}

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T> struct BSTSmartPointerGamebryoRefCount;

// A pointer that owns its object as the policy says: shared by a count in the object, or alone.
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    typedef RefManager<T> PolicyType;
    typedef T ObjectType;

    template <class U, template <class> class V> friend class BSTSmartPointer;

    friend T *GetPtr(const BSTSmartPointer<T, RefManager> &arPtr) { return arPtr.pPtr; }
    T *GetPtr() const { return pPtr; }

    template <class U>
    friend bool TryAtomicUpdate(BSTSmartPointer<U, BSTSmartPointerGamebryoRefCount> &arDest,
                                const BSTSmartPointer<U, BSTSmartPointerGamebryoRefCount> &arNewValue,
                                BSTSmartPointer<U, BSTSmartPointerGamebryoRefCount> &arOldValue);

    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer(T *apRhs) : pPtr(apRhs) { PolicyType::Acquire(apRhs); }

    // Explicit: where a pointer is only initialized from another of its type, the template below is used.
    explicit BSTSmartPointer(const BSTSmartPointer<T, RefManager> &apRhs) : pPtr(apRhs.pPtr) { PolicyType::Acquire(apRhs.pPtr); }

    BSTSmartPointer(BSTSmartPointer<T, RefManager> &&apRhs) : pPtr(apRhs.pPtr) { apRhs.pPtr = 0; }

    template <class U>
    explicit BSTSmartPointer(U *apRhs) : pPtr(apRhs) {
        T *pNew = apRhs;   // the policy for an owner takes a T *&
        PolicyType::Acquire(pNew);
    }

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager> &apRhs) : pPtr(apRhs.pPtr) {
        RefManager<U>::Acquire(apRhs.pPtr);
    }

    template <class U>
    BSTSmartPointer(BSTSmartPointer<U, RefManager> &&apRhs) : pPtr(apRhs.pPtr) {
        apRhs.pPtr = 0;
    }

    ~BSTSmartPointer() { PolicyType::Release(pPtr); }

    const BSTSmartPointer<T, RefManager> &operator=(T *aRhs) {
        if (aRhs != pPtr) {
            T *pOld = pPtr;
            pPtr = PolicyType::Acquire(aRhs);
            PolicyType::Release(pOld);
        }
        return *this;
    }

    const BSTSmartPointer<T, RefManager> &operator=(const BSTSmartPointer<T, RefManager> &aRhs) {
        if (aRhs.pPtr != pPtr) {
            T *pOld = pPtr;
            pPtr = PolicyType::Acquire(aRhs.pPtr);
            PolicyType::Release(pOld);
        }
        return *this;
    }

    const BSTSmartPointer<T, RefManager> &operator=(BSTSmartPointer<T, RefManager> &&aRhs) {
        if (pPtr != aRhs.pPtr) {
            T *pOld = pPtr;
            pPtr = aRhs.pPtr;
            aRhs.pPtr = pOld;
        }
        return *this;
    }

    template <class U>
    const BSTSmartPointer<T, RefManager> &operator=(const BSTSmartPointer<U, RefManager> &aRhs) {
        T *pOld = pPtr;
        pPtr = RefManager<U>::Acquire(aRhs.pPtr);
        PolicyType::Release(pOld);
        return *this;
    }

    T &operator*() const {
        BSASSERT(253, pPtr, "Null pointer");
        return *pPtr;
    }

    T *operator->() const {
        BSASSERT(255, pPtr, "Null pointer");
        return pPtr;
    }

    bool operator!() const { return pPtr == 0; }
    operator BSTSmartPointerPrivate::IfHelperType() const { return !pPtr ? 0 : &BSTSmartPointerPrivate::IfHelperDummy; }

    template <class U, template <class> class V>
    bool operator==(const BSTSmartPointer<U, V> &apPtr) const { return pPtr == apPtr.pPtr; }
    template <class U, template <class> class V>
    bool operator!=(const BSTSmartPointer<U, V> &apPtr) const { return pPtr != apPtr.pPtr; }
    template <class U, template <class> class V>
    bool operator>(const BSTSmartPointer<U, V> &apPtr) const { return pPtr > apPtr.pPtr; }
    template <class U, template <class> class V>
    bool operator>=(const BSTSmartPointer<U, V> &apPtr) const { return pPtr >= apPtr.pPtr; }
    template <class U, template <class> class V>
    bool operator<(const BSTSmartPointer<U, V> &apPtr) const { return pPtr < apPtr.pPtr; }
    template <class U, template <class> class V>
    bool operator<=(const BSTSmartPointer<U, V> &apPtr) const { return pPtr <= apPtr.pPtr; }

    bool operator==(const T *apPtr) const { return pPtr == apPtr; }
    bool operator!=(const T *apPtr) const { return pPtr != apPtr; }
    bool operator>(const T *apPtr) const { return pPtr > apPtr; }
    bool operator>=(const T *apPtr) const { return pPtr >= apPtr; }
    bool operator<(const T *apPtr) const { return pPtr < apPtr; }
    bool operator<=(const T *apPtr) const { return pPtr <= apPtr; }

    template <class U>
    bool operator==(const U *apPtr) const { return pPtr == apPtr; }
    template <class U>
    bool operator!=(const U *apPtr) const { return pPtr != apPtr; }

    friend bool operator==(const T *apLhs, const BSTSmartPointer<T, RefManager> &arRhs) { return arRhs.pPtr == apLhs; }
    friend bool operator!=(const T *apLhs, const BSTSmartPointer<T, RefManager> &arRhs) { return arRhs.pPtr != apLhs; }

    template <class U>
    friend bool operator==(const U *apLhs, const BSTSmartPointer<T, RefManager> &arRhs) { return arRhs.pPtr == apLhs; }
    template <class U>
    friend bool operator!=(const U *apLhs, const BSTSmartPointer<T, RefManager> &arRhs) { return arRhs.pPtr != apLhs; }

protected:
    void SetPtr(T *apPtr) { pPtr = apPtr; }

private:
    T *pPtr;
};

// The object has IncRef and DecRef, as BSIntrusiveRefCounted.
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    template <class U>
    struct RemoveConst {
        typedef U NonConstType;
    };
    template <class U>
    struct RemoveConst<const U> {
        typedef U NonConstType;
    };

    BSTSmartPointerIntrusiveRefCount() {}
    ~BSTSmartPointerIntrusiveRefCount() {}

    static T *Acquire(T *apPtr) {
        if (apPtr)
            const_cast<typename RemoveConst<T>::NonConstType *>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T *apPtr) {
        if (apPtr &&const_cast<typename RemoveConst<T>::NonConstType *>(apPtr)->DecRef() == 0)
            delete apPtr;
    }

    static T *CAS(T **appDest, T *apOld, T *apNew) {
        return static_cast<T *>(_InterlockedCompareExchangePointer((void *volatile *)appDest, (void *)apNew, (void *)apOld));
    }
};

// The object deletes itself, as NiRefObject.
template <class T>
struct BSTSmartPointerGamebryoRefCount {
    BSTSmartPointerGamebryoRefCount() {}
    ~BSTSmartPointerGamebryoRefCount() {}

    static T *Acquire(T *apPtr) {
        if (apPtr)
            apPtr->IncRefCount();
        return apPtr;
    }

    static void Release(T *apPtr) {
        if (apPtr)
            apPtr->DecRefCount();
    }

    static T *CAS(T **appDest, T *apOld, T *apNew) {
        return static_cast<T *>(_InterlockedCompareExchangePointer((void *volatile *)appDest, (void *)apNew, (void *)apOld));
    }
};

// Objects of Havok.
template <class T>
struct BSTSmartPointerHavokRefCount {
    BSTSmartPointerHavokRefCount() {}
    ~BSTSmartPointerHavokRefCount() {}

    static T *Acquire(T *apPtr) {
        if (apPtr)
            apPtr->addReference();
        return apPtr;
    }

    static void Release(T *apPtr) {
        if (apPtr)
            apPtr->removeReference();
    }

    static T *CAS(T **appDest, T *apOld, T *apNew) {
        return static_cast<T *>(_InterlockedCompareExchangePointer((void *volatile *)appDest, (void *)apNew, (void *)apOld));
    }
};

// One owner: a copy takes the object from the other pointer.
template <class T>
struct BSTSmartPointerAutoPtr {
    BSTSmartPointerAutoPtr() {}
    ~BSTSmartPointerAutoPtr() {}

    static T *Acquire(T *&arPtr) {
        T *pPtr = arPtr;
        arPtr = 0;
        return pPtr;
    }

    static void Release(T *apPtr) { delete apPtr; }
};

template <class T>
bool TryAtomicUpdate(BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &arDest,
                     const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &arNewValue,
                     BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &arOldValue) {
    typedef BSTSmartPointerGamebryoRefCount<T> PolicyType;
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spNew(arNewValue);
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spOld(arDest);
    bool bUpdated = false;
    arOldValue = PolicyType::CAS(&arDest.pPtr, spOld.pPtr, spNew.pPtr);
    if (arOldValue.pPtr == spOld.pPtr) {
        if (spOld.pPtr != spNew.pPtr) {
            PolicyType::Acquire(spNew.pPtr);
            PolicyType::Release(spOld.pPtr);
        }
        bUpdated = true;
    }
    return bUpdated;
}

struct BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement((volatile long *)&uiRefCount); }
    unsigned int DecRef() {
        BSASSERT(571, uiRefCount > 0, "Bad refcount");
        return _InterlockedDecrement((volatile long *)&uiRefCount);
    }
    unsigned int QRefCount() const { return uiRefCount; }

protected:
    ~BSIntrusiveRefCounted() { BSASSERT(579, uiRefCount == 0, "Bad refcount"); }

private:
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted &);
    BSIntrusiveRefCounted &operator=(const BSIntrusiveRefCounted &);

    unsigned int uiRefCount;
};
