// The inline functions and templates of headers that the original's compiler wrote out for MagicItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MagicItemTraversalFunctor;
class __declspec(dllexport) ActorValueInfo;
class __declspec(dllexport) IOTask;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/iomanager.h"
#include "bsmain/queuedfiles.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitemtraversalfunctor.h"

template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::ConstructItems<EffectItem *const &>(unsigned int, unsigned int, EffectItem *const &);
template BSContainer::ForEachResult BSTArray<EffectItem *, BSTArrayHeapAllocator>::ForEach<MagicItemTraversalFunctor>(MagicItemTraversalFunctor &) const;
template BSTArray<EffectItem *, BSTArrayHeapAllocator>::BSTArray<EffectItem *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<EffectItem *>::BSTArrayConstIterator(EffectItem *const *);
template BSTSmallArrayHeapAllocator<48>::BSTSmallArrayHeapAllocator<48>();
template BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>::BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>();
template BSTArray<EffectItem *, BSTArrayHeapAllocator>::~BSTArray<EffectItem *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<EffectItem *>::~BSTArrayConstIterator<EffectItem *>();
template bool BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool BSTArrayConstIterator<EffectItem *>::operator!=(BSTArrayConstIterator<EffectItem *> const &) const;
template EffectItem *& BSTArray<EffectItem *, BSTArrayHeapAllocator>::operator[](unsigned int);
template QueuedFile * BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>::operator->() const;
template EffectItem *const & BSTArrayConstIterator<EffectItem *>::operator*() const;
template BSTArrayConstIterator<EffectItem *> & BSTArrayConstIterator<EffectItem *>::operator++();
template unsigned int BSTArray<EffectItem *, BSTArrayHeapAllocator>::Add(EffectItem *const &);
template unsigned int BSTArray<EffectItem *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSmallArrayHeapAllocator<48>::Deallocate();
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void * BSTSmallArrayHeapAllocator<48>::QBuffer();
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayConstIterator<EffectItem *> BSTArray<EffectItem *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<EffectItem *> BSTArray<EffectItem *, BSTArrayHeapAllocator>::end() const;
