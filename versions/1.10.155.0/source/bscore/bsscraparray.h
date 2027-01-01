#pragma once
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"

class BSScrapArrayAllocator {
public:
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> AllocatorFunctorType;

    BSScrapArrayAllocator();

    unsigned int QAllocSize() const { return uiAllocSize; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int aMinNewSizeInItems, unsigned int aFrontCopyCount, unsigned int aShiftCount, unsigned int aBackCopyCount,
                    unsigned int aElemSize);
    void Deallocate();
    void *QBuffer();
    const void *QBuffer() const;

protected:
    ~BSScrapArrayAllocator();

    ScrapHeap *pScrapHeap;
    void *pBuffer;
    unsigned int uiAllocSize;
};

// An array whose items are in the scrap heap of the thread.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    static void *operator new(size_t auiBytes) {
        ScrapHeap *pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        ScrapHeap **ppMem = static_cast<ScrapHeap **>(pHeap->Allocate(auiBytes + sizeof(ScrapHeap *), sizeof(ScrapHeap *)));
        if (ppMem)
            *ppMem++ = pHeap;
        return ppMem;
    }

    static void operator delete(void *apMem) {
        if (apMem) {
            ScrapHeap **ppMem = static_cast<ScrapHeap **>(apMem) - 1;
            (*ppMem)->Deallocate(ppMem);
        }
    }

    static void *operator new(size_t, void *apMem) { return apMem; }
    static void operator delete(void *, void *) {}

    BSScrapArray();
    BSScrapArray(unsigned int auiReserveSize);
    BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize);
    template <class P0> BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize, P0 aP0);
    BSScrapArray(const BSScrapArray<T> &aCopy);
    template <class T2, class Allocator> BSScrapArray(const BSTArray<T2, Allocator> &aCopy);

    void Swap(BSScrapArray<T> &arOther);
};

#include "bscore/bsscraparray.inl"
