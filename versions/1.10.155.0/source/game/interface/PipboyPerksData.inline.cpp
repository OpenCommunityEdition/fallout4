// The inline functions and templates of headers that the original's compiler wrote out for PipboyPerksData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/tesforms/character/bgsperk.h"

template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, BGSPerk const *const &, BGSPerk const *const &, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BGSPerk const *const &, BGSPerk const *const &, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, BGSPerk const *const &, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BGSPerk const *const &, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BGSPerk const *const &, BGSPerk const *const &, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTBTree<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<BGSPerk const *, BGSPerk const *, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScrapSet<BGSPerk const *>::BSTScrapSet();
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<BGSPerk const *>::Entry::Entry(BSTScrapSet<BGSPerk const *>::Entry const &);
template BSTScrapSet<BGSPerk const *>::Entry::Entry();
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTree<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<BGSPerk const *, BGSPerk const *, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTScrapSet<BGSPerk const *>::~BSTScrapSet();
template BSTScrapSet<BGSPerk const *>::Entry::~Entry();
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(BGSPerk const *const &);
template BSTScrapSet<BGSPerk const *>::Entry const & BSTScrapSet<BGSPerk const *>::Entry::operator=(BSTScrapSet<BGSPerk const *>::Entry const &);
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(BGSPerk const *const &);
template BGSPerk const *& BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSContainer::ForEachResult BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BGSPerk const *const &, BGSPerk const *const &);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BGSPerk const *const &);
template unsigned int BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::Add(BGSPerk const *const &);
template bool BSTScrapSet<BGSPerk const *>::AddElement(BGSPerk const *const &);
template unsigned int BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template bool BSTScrapSet<BGSPerk const *>::GetIsElement(BGSPerk const *const &) const;
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template bool BSTHashMapBase<BSTHashMapTraits<BGSPerk const *, BGSPerk const *, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(BGSPerk const *const &) const;
template bool BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(BGSPerk const *const &) const;
template BGSPerk const *const & BSTScrapSet<BGSPerk const *>::Entry::QKey() const;
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BGSPerk const *const & BSTScrapSet<BGSPerk const *>::Entry::QValue() const;
template void BSTScrapSet<BGSPerk const *>::Entry::Set(BGSPerk const *const &, BGSPerk const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSPerk const *, BGSPerk const *, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(BGSPerk const *const &, BGSPerk const *const &);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<BGSPerk const *>::Entry::SetValue(BGSPerk const *const &);
template void BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);

#ifdef BETAVERSION
template bool BSTBTreePolicy<BGSPerk const *, BGSPerk const *, BSTScrapSet<BGSPerk const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(BGSPerk const *const &, BGSPerk const *const &);
#endif
