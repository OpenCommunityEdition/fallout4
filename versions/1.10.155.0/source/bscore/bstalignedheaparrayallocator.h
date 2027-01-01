#pragma once
#include "bscore/bstarray.h"

class BSTAlignedHeapArrayAllocatorBase {
public:
    BSTAlignedHeapArrayAllocatorBase();

    bool Allocate(unsigned char aucAlignment, unsigned int aiMinNewSize, unsigned int aiElemSize);
    bool Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                    unsigned int aiBackCopyCount, unsigned int aiElemSize);
    void Deallocate();
    void *QBuffer() { return pBuffer; }
    const void *QBuffer() const { return pBuffer; }
    unsigned int QAllocSize() const { return iAllocSize; }

protected:
    ~BSTAlignedHeapArrayAllocatorBase();

    void *pBuffer;
    unsigned int iAllocSize;
};

// BSTArray<T, BSTAlignedHeapArrayAllocator<16>::Allocator> is an array whose buffer is aligned to 16 bytes.
template <int iAlignment>
struct BSTAlignedHeapArrayAllocator {
    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    private:
        AllocatorFunctor(const AllocatorFunctor &);

    public:
        AllocatorFunctor(BSTAlignedHeapArrayAllocatorBase *apAllocator) : pAllocator(apAllocator) {}
        virtual ~AllocatorFunctor() {}

        virtual bool Allocate(unsigned int auiSize, unsigned int auiElemSize) const {
            return pAllocator->Allocate(iAlignment, auiSize, auiElemSize);
        }

        virtual bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount,
                                unsigned int auiBackCopyCount, unsigned int auiElemSize) const {
            return pAllocator->Reallocate(iAlignment, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount,
                                          auiElemSize);
        }

        virtual void Deallocate() const { pAllocator->Deallocate(); }

    private:
        const AllocatorFunctor &operator=(const AllocatorFunctor &);

        BSTAlignedHeapArrayAllocatorBase *pAllocator;
    };

    class Allocator : public BSTAlignedHeapArrayAllocatorBase {
    public:
        typedef typename BSTAlignedHeapArrayAllocator<iAlignment>::AllocatorFunctor AllocatorFunctorType;

        Allocator() {}

        bool Allocate(unsigned int aiMinNewSize, unsigned int auiElemSize) {
            return BSTAlignedHeapArrayAllocatorBase::Allocate(iAlignment, aiMinNewSize, auiElemSize);
        }

        bool Reallocate(unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                        unsigned int aiBackCopyCount, unsigned int auiElemSize) {
            return BSTAlignedHeapArrayAllocatorBase::Reallocate(iAlignment, aiMinNewSizeInItems, aiFrontCopyCount, aiShiftCount,
                                                                aiBackCopyCount, auiElemSize);
        }

        void Deallocate() { BSTAlignedHeapArrayAllocatorBase::Deallocate(); }
    };
};
