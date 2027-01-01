#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"

template <class T>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()) {}
    ~BSTScatterTableScrapAllocator() {}

    T *Allocate(unsigned int auiCount) const { return static_cast<T *>(pThreadScrapHeap->Allocate(sizeof(T) * auiCount, 16)); }
    void Deallocate(T *apBlock) const { pThreadScrapHeap->Deallocate(apBlock); }

    static const bool bAllocatorFreeMemoryOnClearC = true;

private:
    ScrapHeap *pThreadScrapHeap;
};

template <class Key, class Value>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<Key, Value, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy<Key>,
                              ::BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, ::BSTScatterTableDefaultKVStorage> >, 8> >
        BaseType;

protected:
    BSTDefaultScrapScatterTable() {}
    BSTDefaultScrapScatterTable(unsigned int auiSize) : BaseType(auiSize) {}
};

// A map for the time of a function: its memory comes from the scrap heap of the thread.
template <class Key, class Value>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTDefaultScrapScatterTable<Key, Value> > > {
public:
    typedef BSTHashMapBase<BSTHashMapTraits<Key, Value, ::BSTDefaultScrapScatterTable<Key, Value> > > BaseType;

    static void *operator new(size_t, void *apMem) { return apMem; }
    static void operator delete(void *, void *) {}

    // The heap is kept before the object: another thread may delete it.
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

    BSTScrapHashMap() {}
    BSTScrapHashMap(unsigned int auiBaseSize) : BaseType(auiBaseSize) {}
    BSTScrapHashMap(const BSTScrapHashMap &arSource) : BaseType(arSource) {}
    ~BSTScrapHashMap() {}

private:
    const BSTScrapHashMap &operator=(const BSTScrapHashMap &);
};
