// The inline functions and templates of headers that the original's compiler wrote out for CreatureSounds.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) CREATURE_SOUND;

#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/tesforms/character/creaturesounds.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "shared/tesforms/character/bgskeyword.h"
#endif

template void BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::ConstructItems<CREATURE_SOUND const &>(unsigned int, unsigned int, CREATURE_SOUND const &);
template bool BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::CopyTo<CREATURE_SOUND, BSTArrayHeapAllocator>(BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator> &) const;
template BSTArrayConstIterator<CREATURE_SOUND>::BSTArrayConstIterator(CREATURE_SOUND const *);
template BSTArrayIterator<CREATURE_SOUND>::BSTArrayIterator(CREATURE_SOUND *);
template BSTArrayConstIterator<CREATURE_SOUND>::~BSTArrayConstIterator();
template BSTArrayIterator<CREATURE_SOUND>::~BSTArrayIterator();
template bool BSTArrayConstIterator<CREATURE_SOUND>::operator!=(BSTArrayConstIterator<CREATURE_SOUND> const &) const;
template CREATURE_SOUND & BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::operator[](unsigned int);
template CREATURE_SOUND const & BSTArrayConstIterator<CREATURE_SOUND>::operator*() const;
template CREATURE_SOUND & BSTArrayIterator<CREATURE_SOUND>::operator*() const;
template BSTArrayConstIterator<CREATURE_SOUND> & BSTArrayConstIterator<CREATURE_SOUND>::operator++();
template BSTArrayIterator<CREATURE_SOUND> & BSTArrayIterator<CREATURE_SOUND>::operator++();
template unsigned int BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::Add(CREATURE_SOUND const &);
template unsigned int BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<CREATURE_SOUND> BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<CREATURE_SOUND> BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<CREATURE_SOUND> BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<CREATURE_SOUND> BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, BGSKeyword *const &, BGSKeyword *const &, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BGSKeyword *const &, BGSKeyword *const &, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, BGSKeyword *const &, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BGSKeyword *const &, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BGSKeyword *const &, BGSKeyword *const &, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTBTree<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSKeyword *, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScrapSet<BGSKeyword *>::BSTScrapSet();
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<BGSKeyword *>::Entry::Entry(BSTScrapSet<BGSKeyword *>::Entry const &);
template BSTScrapSet<BGSKeyword *>::Entry::Entry();
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTree<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSKeyword *, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTScrapSet<BGSKeyword *>::~BSTScrapSet();
template BSTScrapSet<BGSKeyword *>::Entry::~Entry();
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(BGSKeyword *const &);
template BSTScrapSet<BGSKeyword *>::Entry const & BSTScrapSet<BGSKeyword *>::Entry::operator=(BSTScrapSet<BGSKeyword *>::Entry const &);
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(BGSKeyword *const &);
template BSContainer::ForEachResult BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BGSKeyword *const &, BGSKeyword *const &);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BGSKeyword *const &);
template bool BSTScrapSet<BGSKeyword *>::AddElement(BGSKeyword *const &);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template bool BSTScrapSet<BGSKeyword *>::GetIsElement(BGSKeyword *const &) const;
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSKeyword *, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(BGSKeyword *const &) const;
template bool BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(BGSKeyword *const &) const;
template BGSKeyword *const & BSTScrapSet<BGSKeyword *>::Entry::QKey() const;
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BGSKeyword *const & BSTScrapSet<BGSKeyword *>::Entry::QValue() const;
template void BSTScrapSet<BGSKeyword *>::Entry::Set(BGSKeyword *const &, BGSKeyword *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSKeyword *, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(BGSKeyword *const &, BGSKeyword *const &);
template bool BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(BGSKeyword *const &, BGSKeyword *const &);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<BGSKeyword *>::Entry::SetValue(BGSKeyword *const &);
template void BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BGSKeyword *, BGSKeyword *, BSTScrapSet<BGSKeyword *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
#endif
