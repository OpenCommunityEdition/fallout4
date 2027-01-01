// The inline functions and templates of headers that the original's compiler wrote out for TeleportPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/pathfinding/pathing/teleportpath.h"

template BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TeleportLink, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<ParentSpaceNode>::BSTArrayConstIterator(ParentSpaceNode const *);
template BSTArrayConstIterator<TeleportLink>::BSTArrayConstIterator(TeleportLink const *);
template BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TeleportLink, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<ParentSpaceNode>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TeleportLink>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<ParentSpaceNode>::operator!=(BSTArrayConstIterator<ParentSpaceNode> const &) const;
template bool BSTArrayConstIterator<TeleportLink>::operator!=(BSTArrayConstIterator<TeleportLink> const &) const;
template ParentSpaceNode const & BSTArrayConstIterator<ParentSpaceNode>::operator*() const;
template TeleportLink const & BSTArrayConstIterator<TeleportLink>::operator*() const;
template BSTArrayConstIterator<ParentSpaceNode> & BSTArrayConstIterator<ParentSpaceNode>::operator++();
template BSTArrayConstIterator<TeleportLink> & BSTArrayConstIterator<TeleportLink>::operator++();
template void BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template TeleportLink & BSTArray<TeleportLink, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<TeleportLink, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<ParentSpaceNode> BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<TeleportLink> BSTArray<TeleportLink, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<ParentSpaceNode> BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<TeleportLink> BSTArray<TeleportLink, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::CopyTo<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> &) const;
template bool BSTArray<TeleportLink, BSTArrayHeapAllocator>::CopyTo<TeleportLink, BSTArrayHeapAllocator>(BSTArray<TeleportLink, BSTArrayHeapAllocator> &) const;
#endif
