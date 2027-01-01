#pragma once
#include "bscore/bstarray.h"

class BSScrapArrayAllocator;
class ScrapHeap;
template <class T> class BSScrapArray;
template <class T> struct BSTArrayAllocatorFunctor;

class BSScrapArrayAllocator {
public:
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> AllocatorFunctorType;
    BSScrapArrayAllocator();
    unsigned int QAllocSize() const;
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int aMinNewSizeInItems, unsigned int aFrontCopyCount, unsigned int aShiftCount, unsigned int aBackCopyCount, unsigned int aElemSize);
    void Deallocate();
    const void * QBuffer() const;
    void * QBuffer();
protected:
    ~BSScrapArrayAllocator();
    ScrapHeap * pScrapHeap;  // 0x0
    void * pBuffer;  // 0x8
    unsigned int uiAllocSize;  // 0x10
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 auiBytes);
    static void operator delete(void *, void *);
    static void operator delete(void * apMem);
    BSScrapArray(const BSScrapArray<T> & auiReserveSize);
    BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize);
    BSScrapArray(unsigned int auiReserveSize);
    BSScrapArray();
    void Swap(BSScrapArray<T> & arOther);
};
