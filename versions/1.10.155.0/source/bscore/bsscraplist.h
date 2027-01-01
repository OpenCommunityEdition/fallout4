#pragma once
#include "bscore/bstlist.h"

template <class T> class BSScrapList;
template <class T> class BSTListNode;
template <class T> class BSTListScrapAllocator;

template <class T>
class BSTListScrapAllocator {
public:
    BSTListScrapAllocator();
    BSTListNode<T> * Allocate();
    void Deallocate(BSTListNode<T> * apNode);
};

template <class T>
class BSScrapList : public BSTList<T, BSTListScrapAllocator> {
public:
    BSScrapList(const BSScrapList<T> &);
    BSScrapList();
};
