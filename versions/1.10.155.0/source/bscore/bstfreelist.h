#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include <new>
#include <type_traits>

// A place for an object, which is constructed when the element is allocated.
template <class T>
struct BSTFreeListElem {
    typedef typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type RawT;

private:
    BSTFreeListElem(const BSTFreeListElem<T> &);

public:
    BSTFreeListElem() : pNext(nullptr) {}
    ~BSTFreeListElem() {}

    void ConstructElem() { new (&RawElem) T; }

    template <class P0>
    void ConstructElem(P0 aP0) {
        new (&RawElem) T(aP0);
    }

    void DestructElem() { Elem().~T(); }

    T &Elem() { return *reinterpret_cast<T *>(&RawElem); }
    const T &Elem() const { return *reinterpret_cast<const T *>(&RawElem); }

private:
    const BSTFreeListElem<T> &operator=(const BSTFreeListElem<T> &);

    RawT RawElem;

public:
    BSTFreeListElem<T> *pNext;
};

// Gives out the elements of an array that belongs to someone else, to any thread.
template <class T>
class BSTFreeList {
public:
    typedef BSTFreeListElem<T> ElemType;

    virtual ~BSTFreeList() {}

private:
    BSTFreeList(const BSTFreeList<T> &);

public:
    bool Allocate(ElemType *&apResult) {
        if (DoAllocate(apResult)) {
            apResult->ConstructElem();
            return true;
        }
        return false;
    }

    template <class P0>
    bool Allocate(ElemType *&apResult, P0 aP0) {
        if (DoAllocate(apResult)) {
            apResult->ConstructElem(aP0);
            return true;
        }
        return false;
    }

    void Deallocate(ElemType *&apElem) {
        apElem->DestructElem();
        DoDeallocate(apElem);
    }

    BSTFreeList() : uiLock(0), pFree(nullptr) {}
    BSTFreeList(unsigned int auiNumElem, ElemType *apElem) : uiLock(0), pFree(nullptr) { Init(auiNumElem, apElem); }

protected:
    void Init(unsigned int auiNumElem, ElemType *apElem) {
        pFree = apElem;
        Lock();
        for (unsigned int i = 0; i < auiNumElem - 1; ++i) {
            apElem->pNext = apElem + 1;
            ++apElem;
        }
        apElem->pNext = nullptr;
        Unlock();
    }

private:
    bool DoAllocate(ElemType *&apResult) {
        bool bAllocated;
        Lock();
        if (pFree) {
            apResult = pFree;
            pFree = apResult->pNext;
            apResult->pNext = nullptr;
            bAllocated = true;
        } else {
            bAllocated = false;
            apResult = nullptr;
        }
        Unlock();
        return bAllocated;
    }

    void DoDeallocate(ElemType *&apElem) {
        Lock();
        apElem->pNext = pFree;
        pFree = apElem;
        apElem = nullptr;
        Unlock();
    }

    __forceinline void Lock() {
        while (BSAtomicCompareExchange(&uiLock, 0, 1) != 0) {
        }
        _mm_mfence();
    }

    __forceinline void Unlock() {
        _mm_mfence();
        BSAtomicCompareExchange(&uiLock, 1, 0);
    }

    const BSTFreeList<T> &operator=(const BSTFreeList<T> &);

    unsigned int uiLock;
    ElemType *pFree;
};

// A free list with its elements.
template <class T, int Size>
class BSTStaticFreeList : public BSTFreeList<T> {
    BSTStaticFreeList(const BSTStaticFreeList<T, Size> &);

public:
    BSTStaticFreeList() { this->Init(Size, Elems); }
    virtual ~BSTStaticFreeList() {}

private:
    const BSTStaticFreeList<T, Size> &operator=(const BSTStaticFreeList<T, Size> &);

    BSTFreeListElem<T> Elems[Size];
};
