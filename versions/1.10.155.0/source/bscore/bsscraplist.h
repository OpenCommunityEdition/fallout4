#pragma once
#include "bscore/bstlist.h"

// Nodes in the thread's scrap heap.
template <class T>
class BSTListScrapAllocator {
public:
    BSTListScrapAllocator() {}

    BSTListNode<T> *Allocate() {
        return static_cast<BSTListNode<T> *>(
            MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(BSTListNode<T>), __alignof(BSTListNode<T>)));
    }

    void Deallocate(BSTListNode<T> *apNode) { MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apNode); }
};

// A list for a short time, in one thread.
template <class T>
class BSScrapList : public BSTList<T, BSTListScrapAllocator> {
public:
    BSScrapList() {}
    BSScrapList(const BSScrapList<T> &arOther) : BSTList<T, ::BSTListScrapAllocator>(arOther) {}
};
