// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshInfoMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraplist.h"
#include "bscore/bstlist.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"

template BSScrapList<BSNavmeshInfo const *>::BSScrapList<BSNavmeshInfo const *>();
template BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>();
template BSTListScrapAllocator<BSNavmeshInfo const *>::BSTListScrapAllocator<BSNavmeshInfo const *>();
template BSTSingletonExplicit<BSNavmeshInfoMap>::BSTSingletonExplicit<BSNavmeshInfoMap>();
template BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::~BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>();
template BSTSingletonExplicit<BSNavmeshInfoMap>::~BSTSingletonExplicit<BSNavmeshInfoMap>();
template BSPathingDoor & BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template void BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::AddBack(BSTListNode<BSNavmeshInfo const *> *);
template BSTListNode<BSNavmeshInfo const *> * BSTListScrapAllocator<BSNavmeshInfo const *>::Allocate();
template void BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::Clear();
template void BSTListNode<BSNavmeshInfo const *>::ConstructT(BSNavmeshInfo const *const &);
template bool BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::CreateList();
template BSTListNode<BSNavmeshInfo const *> * BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::CreateNode(BSNavmeshInfo const *const &);
template void BSTListScrapAllocator<BSNavmeshInfo const *>::Deallocate(BSTListNode<BSNavmeshInfo const *> *);
template void BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::DestroyList();
template void BSTListNode<BSNavmeshInfo const *>::DestroyT();
template BSNavmeshInfo const *const & BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::GetFirst() const;
template bool BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::QEmpty() const;
template void BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::Remove(BSTListNode<BSNavmeshInfo const *> *);
template void BSTList<BSNavmeshInfo const *, BSTListScrapAllocator>::RemoveFirst();
