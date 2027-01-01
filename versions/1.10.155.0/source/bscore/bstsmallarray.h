#pragma once
#include "bscore/bstarray.h"

class BSTSmallArrayHeapAllocatorCore;
template <class T, int U> class BSTSmallArray;
template <class T> struct BSTArrayAllocatorFunctor;
template <int T> class BSTSmallArrayHeapAllocator;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Initialize();
    unsigned int QAllocSize() const;
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    void Deallocate();
    const void * QBuffer() const;
    void * QBuffer();
    void Adopt(BSTSmallArrayHeapAllocatorCore & arOther, unsigned int auiOtherItemCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
private:
    unsigned int uiAllocSize : 31;  // 0x0
    unsigned int uiUsingInternalBuffer : 1;  // 0x0
    union {
        unsigned char InternalA[8];
        void * pExternal;
    } Buffer;
};

template <int T>
class BSTSmallArrayHeapAllocator {
public:
    typedef BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<T> > AllocatorFunctorType;
    BSTSmallArrayHeapAllocator();
    unsigned int QAllocSize() const;
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize);
    void Deallocate();
    const void * QBuffer() const;
    void * QBuffer();
private:
    char ExtendedBuffer[16];  // an unnamed type
};

template <class T, int U>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<DEPENDENT> > {
public:
    enum InternalItemCountEnum {
        InternalItemCount = 3,
    };
    BSTSmallArray(const BSTSmallArray<T, U> & auiReserveSize);
    BSTSmallArray(unsigned int auiReserveSize, unsigned int auiInitialSize);
    BSTSmallArray(unsigned int auiReserveSize);
    BSTSmallArray();
};
