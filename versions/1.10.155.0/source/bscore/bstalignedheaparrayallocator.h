#pragma once
#include "bscore/bstarray.h"

class BSTAlignedHeapArrayAllocatorBase;

class BSTAlignedHeapArrayAllocatorBase {
public:
    BSTAlignedHeapArrayAllocatorBase();
    bool Allocate(unsigned char aucAlignment, unsigned int aiMinNewSize, unsigned int aiElemSize);
    bool Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount, unsigned int aiShiftCount, unsigned int aiBackCopyCount, unsigned int aiElemSize);
    void Deallocate();
    const void * QBuffer() const;
    void * QBuffer();
    unsigned int QAllocSize() const;
protected:
    ~BSTAlignedHeapArrayAllocatorBase();
    void * pBuffer;  // 0x0
    unsigned int iAllocSize;  // 0x8
};

template <int T>
struct BSTAlignedHeapArrayAllocator {
    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
        // TODO AllocatorFunctor: DEPENDENT AllocatorFunctor(const BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor &)
        // TODO AllocatorFunctor: DEPENDENT AllocatorFunctor(BSTAlignedHeapArrayAllocatorBase *)
        // TODO ~AllocatorFunctor: DEPENDENT ~AllocatorFunctor()
        // TODO Allocate: DEPENDENT Allocate(DEPENDENT, DEPENDENT)
        // TODO Reallocate: DEPENDENT Reallocate(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
        // TODO Deallocate: DEPENDENT Deallocate()
    private:
        const BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor & operator=(const BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor &);
        BSTAlignedHeapArrayAllocatorBase * pAllocator;
    };
    class Allocator : public BSTAlignedHeapArrayAllocatorBase {
    public:
        typedef BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor AllocatorFunctorType;
        // TODO Allocator: DEPENDENT Allocator()
        // TODO Allocate: DEPENDENT Allocate(DEPENDENT, DEPENDENT)
        // TODO Reallocate: DEPENDENT Reallocate(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
        // TODO Deallocate: DEPENDENT Deallocate()
    };
};
