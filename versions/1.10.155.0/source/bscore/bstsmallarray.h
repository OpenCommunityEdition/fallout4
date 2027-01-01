#pragma once
#include "bscore/bstarray.h"

// The allocators of arrays that keep their first items in themselves and go to the heap when they have more.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Initialize() {
        uiAllocSize = 0;
        uiUsingInternalBuffer = true;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount,
                    unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    void Deallocate();
    void *QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void *QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Adopt(BSTSmallArrayHeapAllocatorCore &arOther, unsigned int auiOtherItemCount, unsigned int auiElemSize,
               unsigned int auiActualInternalBufferSize);

private:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void *pExternal;
    } Buffer;
};

template <int iInternalBufferSize>
class BSTSmallArrayHeapAllocator {
    template <int iOtherInternalBufferSize> friend class BSTSmallArrayHeapAllocator;

public:
    typedef BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<iInternalBufferSize> > AllocatorFunctorType;

    BSTSmallArrayHeapAllocator();

    unsigned int QAllocSize() const;
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount,
                    unsigned int auiBackCopyCount, unsigned int auiElemSize);
    void Deallocate();
    void *QBuffer();
    const void *QBuffer() const;

    template <int iOtherInternalBufferSize>
    void Adopt(BSTSmallArrayHeapAllocator<iOtherInternalBufferSize> &arOther, unsigned int auiOtherItemCount, unsigned int auiElemSize);

private:
    union {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[8 + iInternalBufferSize];
    } ExtendedBuffer;
};

template <class T, int iInternalItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * iInternalItemCount> > {
    template <class T2, int iOtherInternalItemCount> friend class BSTSmallArray;

public:
    enum InternalItemCountEnum {
        InternalItemCount = iInternalItemCount,
    };

    BSTSmallArray();
    BSTSmallArray(unsigned int auiReserveSize);
    BSTSmallArray(unsigned int auiReserveSize, unsigned int auiInitialSize);
    BSTSmallArray(const BSTSmallArray<T, iInternalItemCount> &aCopy);
    template <class Allocator> BSTSmallArray(const BSTArray<T, Allocator> &aCopy);
    template <class Allocator, int iPageSize> BSTSmallArray(const BSTObjectArena<T, Allocator, iPageSize> &aCopy);

    // Takes the items of another array, which is empty afterwards.
    template <int iOtherInternalItemCount> void Adopt(BSTSmallArray<T, iOtherInternalItemCount> &arOther);
};

#include "bscore/bstsmallarray.inl"
