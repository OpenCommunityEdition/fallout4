// The inline functions and templates of headers that the original's compiler wrote out for ActorValueStorage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actorvaluestorage.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/actorvalue.h"

template bool operator==<unsigned int, float>(BSTTuple<unsigned int, float> const &, BSTTuple<unsigned int, float> const &);
template void AllocateSufficient<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> &, unsigned int);
template void AllocateSufficient<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator> &, unsigned int);
template bool BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::CopyTo<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> &) const;
template bool BGSLoadGameBuffer::LoadFormID<ActorValueInfo const>(ActorValueInfo const *&);
template BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTTuple<unsigned int, float>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<unsigned int, float>> const &);
template BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>>::BSTArrayConstIterator(BSTTuple<unsigned int, Modifiers> const *);
template BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>> const &);
template BSTArrayIterator<BSTTuple<unsigned int, float>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<unsigned int, float>> const &);
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>::BSTArrayIterator(BSTTuple<unsigned int, Modifiers> *);
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<unsigned int, Modifiers>> const &);
template BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<unsigned int, float>> const & BSTArrayIterator<BSTTuple<unsigned int, float>>::operator=(BSTArrayIterator<BSTTuple<unsigned int, float>> const &);
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>> const & BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>::operator=(BSTArrayIterator<BSTTuple<unsigned int, Modifiers>> const &);
template bool BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>> const &) const;
template BSTTuple<unsigned int, Modifiers> & BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, Modifiers> const & BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned int, float> const & BSTArrayConstIterator<BSTTuple<unsigned int, float>>::operator*() const;
template BSTTuple<unsigned int, Modifiers> const & BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>>::operator*() const;
template BSTTuple<unsigned int, Modifiers> & BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, float>> & BSTArrayConstIterator<BSTTuple<unsigned int, float>>::operator++();
template BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>> & BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>>::operator++();
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>> & BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>::operator++();
template unsigned int BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<unsigned int, float>>);
template unsigned int BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>);
template void BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<unsigned int, float>>);
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>> BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>);
template BSTArrayIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<unsigned int, float>>);
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>> BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>);
template void BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>> BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>> BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<unsigned int, Modifiers>> BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTTuple<unsigned int, Modifiers>> BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::end() const;
