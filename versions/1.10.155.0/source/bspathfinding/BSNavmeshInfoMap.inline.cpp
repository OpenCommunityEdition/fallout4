// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshInfoMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bsscraplist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstlist.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"

template unsigned int AddUnique<BSNavmeshInfo const *, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> &, BSNavmeshInfo const *const &);
template BSScrapList<BSNavmeshInfo const *>::BSScrapList();
template BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::BSTList();
template BSTListScrapAllocator<BSNavmeshInfo const *>::BSTListScrapAllocator();
template BSTSingletonExplicit<BSNavmeshInfoMap>::BSTSingletonExplicit();
template BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::~BSTList();
template BSTSingletonExplicit<BSNavmeshInfoMap>::~BSTSingletonExplicit();
template BSPathingDoor & BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template void BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::AddBack(BSTListNode<BSNavmeshInfo const *> *);
template bool BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::AddBack(BSNavmeshInfo const *const &);
template BSTListNode<BSNavmeshInfo const *> * BSTListScrapAllocator<BSNavmeshInfo const *>::Allocate();
template void BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::Clear();
template void BSTListNode<BSNavmeshInfo const *>::ConstructT(BSNavmeshInfo const *const &);
template bool BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::CreateList();
template BSTListNode<BSNavmeshInfo const *> * BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::CreateNode(BSNavmeshInfo const *const &);
template void BSTListScrapAllocator<BSNavmeshInfo const *>::Deallocate(BSTListNode<BSNavmeshInfo const *> *);
template void BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::DestroyList();
template void BSTListNode<BSNavmeshInfo const *>::DestroyT();
template BSNavmeshInfo const *const & BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::GetFirst() const;
template bool BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::QEmpty() const;
template void BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::Remove(BSTListNode<BSNavmeshInfo const *> *);
template void BSTList<BSNavmeshInfo const *, ::BSTListScrapAllocator>::RemoveFirst();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(BSNavmeshInfoMap::IRecursiveVisitor *p) { p->BSNavmeshInfoMap::IRecursiveVisitor::~IRecursiveVisitor(); }
#pragma inline_depth()
