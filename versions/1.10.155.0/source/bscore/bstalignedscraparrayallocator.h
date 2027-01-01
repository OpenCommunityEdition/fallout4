#pragma once
#include "bscore/bstarray.h"

class BSTAlignedScrapArrayAllocatorBase;
class ScrapHeap;

class BSTAlignedScrapArrayAllocatorBase {
public:
    BSTAlignedScrapArrayAllocatorBase();
    bool Allocate(unsigned char aucAlignment, unsigned int aiMinNewSize, unsigned int aiElemSize);
    bool Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount, unsigned int aiShiftCount, unsigned int aiBackCopyCount, unsigned int aiElemSize);
    void Deallocate();
    const void * QBuffer() const;
    void * QBuffer();
    unsigned int QAllocSize() const;
protected:
    ~BSTAlignedScrapArrayAllocatorBase();
    ScrapHeap * pScrapHeap;  // 0x0
    void * pBuffer;  // 0x8
    unsigned int iAllocSize;  // 0x10
};

template <int T>
struct BSTAlignedScrapArrayAllocator {
    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
        // TODO AllocatorFunctor: DEPENDENT AllocatorFunctor(const BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor &)
        // TODO AllocatorFunctor: DEPENDENT AllocatorFunctor(BSTAlignedScrapArrayAllocatorBase *)
        // TODO ~AllocatorFunctor: DEPENDENT ~AllocatorFunctor()
        // TODO Allocate: DEPENDENT Allocate(DEPENDENT, DEPENDENT)
        // TODO Reallocate: DEPENDENT Reallocate(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
        // TODO Deallocate: DEPENDENT Deallocate()
    private:
        const BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor & operator=(const BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor &);
        BSTAlignedScrapArrayAllocatorBase * pAllocator;
    };
    class Allocator : public BSTAlignedScrapArrayAllocatorBase {
    public:
        typedef BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor AllocatorFunctorType;
        // TODO Allocator: DEPENDENT Allocator()
        // TODO Allocate: DEPENDENT Allocate(DEPENDENT, DEPENDENT)
        // TODO Reallocate: DEPENDENT Reallocate(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
        // TODO Deallocate: DEPENDENT Deallocate()
    };
};
