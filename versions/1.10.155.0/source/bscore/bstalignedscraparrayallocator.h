#pragma once
#include "bscore/bstarray.h"

class ScrapHeap;

class BSTAlignedScrapArrayAllocatorBase {
public:
    BSTAlignedScrapArrayAllocatorBase();

    bool Allocate(unsigned char aucAlignment, unsigned int aiMinNewSize, unsigned int aiElemSize);
    bool Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                    unsigned int aiBackCopyCount, unsigned int aiElemSize);
    void Deallocate();
    void *QBuffer() { return pBuffer; }
    const void *QBuffer() const { return pBuffer; }
    unsigned int QAllocSize() const { return iAllocSize; }

protected:
    ~BSTAlignedScrapArrayAllocatorBase();

    ScrapHeap *pScrapHeap;
    void *pBuffer;
    unsigned int iAllocSize;
};

// BSTArray<T, BSTAlignedScrapArrayAllocator<16>::Allocator> is an array whose buffer is aligned to 16 bytes.
template <int iAlignment>
struct BSTAlignedScrapArrayAllocator {
    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    private:
        AllocatorFunctor(const AllocatorFunctor &);

    public:
        AllocatorFunctor(BSTAlignedScrapArrayAllocatorBase *apAllocator) : pAllocator(apAllocator) {}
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

        BSTAlignedScrapArrayAllocatorBase *pAllocator;
    };

    class Allocator : public BSTAlignedScrapArrayAllocatorBase {
    public:
        typedef typename BSTAlignedScrapArrayAllocator<iAlignment>::AllocatorFunctor AllocatorFunctorType;

        Allocator() {}

        bool Allocate(unsigned int aiMinNewSize, unsigned int auiElemSize) {
            return BSTAlignedScrapArrayAllocatorBase::Allocate(iAlignment, aiMinNewSize, auiElemSize);
        }

        bool Reallocate(unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                        unsigned int aiBackCopyCount, unsigned int auiElemSize) {
            return BSTAlignedScrapArrayAllocatorBase::Reallocate(iAlignment, aiMinNewSizeInItems, aiFrontCopyCount, aiShiftCount,
                                                                aiBackCopyCount, auiElemSize);
        }

        void Deallocate() { BSTAlignedScrapArrayAllocatorBase::Deallocate(); }
    };
};
