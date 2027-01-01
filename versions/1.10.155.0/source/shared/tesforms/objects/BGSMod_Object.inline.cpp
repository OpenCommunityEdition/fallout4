// The inline functions and templates of headers that the original's compiler wrote out for BGSMod_Object.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgsmod_container.h"
#endif

template BGSTypedKeywordValue<4>::BGSTypedKeywordValue<4>();
template BGSTypedKeywordValue<5>::BGSTypedKeywordValue<5>();
template BGSTypedKeywordValueArray<4>::BGSTypedKeywordValueArray<4>();
template BGSTypedKeywordValueArray<5>::BGSTypedKeywordValueArray<5>();
template BGSTypedKeywordValueArray<4>::~BGSTypedKeywordValueArray<4>();
template BGSTypedKeywordValueArray<5>::~BGSTypedKeywordValueArray<5>();
template void BGSTypedKeywordValue<4>::Clear();
template void BGSTypedKeywordValue<5>::Clear();
template void BGSTypedKeywordValueArray<4>::Clear();
template void BGSTypedKeywordValueArray<5>::Clear();
template unsigned int BGSTypedKeywordValueArray<2>::FindKeyword(BGSKeyword *) const;
template unsigned int BGSTypedKeywordValueArray<4>::FindKeyword(BGSKeyword *) const;
template BGSKeyword * BGSTypedKeywordValue<4>::GetKeyword() const;
template BGSKeyword * BGSTypedKeywordValue<5>::GetKeyword() const;
template bool BGSTypedKeywordValueArray<2>::HasKeyword(BGSKeyword *) const;
template bool BGSTypedKeywordValueArray<4>::HasKeyword(BGSKeyword *) const;
template void BGSTypedKeywordValue<4>::Load(unsigned int, TESForm *);
template void BGSTypedKeywordValue<5>::Load(unsigned int, TESForm *);

#ifdef BETAVERSION
template unsigned int BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Add<BGSMod::Attachment::Instance *>(BGSMod::Attachment::Instance *);
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<TESForm const *, BSScrapArrayAllocator>::ConstructItems<TESForm const *const &>(unsigned int, unsigned int, TESForm const *const &);
template BGSAttachParentArray const * TESForm::GetFormComponentT<BGSAttachParentArray>() const;
template bool BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESFormUtils::IDComparator const &, TESForm const *const &, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESFormUtils::IDComparator const &, TESForm const *const &, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSScrapArray<char const *>::BSScrapArray(unsigned int);
template BSScrapArray<TESForm const *>::BSScrapArray<TESForm const *>();
template BSTArray<char const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESForm const *, BSScrapArrayAllocator>::BSTArray<TESForm const *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<TESForm const *>::BSTArrayConstIterator(TESForm const *const *);
template BSTArrayIterator<TESForm const *>::BSTArrayIterator(TESForm const **);
template BSTBTree<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTHashMapBase<BSTHashMapTraits<TESFormUtils::IDComparator, TESForm const *, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase<BSTHashMapTraits<TESFormUtils::IDComparator, TESForm const *, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>();
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<TESForm const *, BSScrapArrayAllocator>::~BSTArray<TESForm const *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<TESForm const *>::~BSTArrayConstIterator<TESForm const *>();
template BSTArrayIterator<TESForm const *>::~BSTArrayIterator<TESForm const *>();
template BSTBTree<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTHashMapBase<BSTHashMapTraits<TESFormUtils::IDComparator, TESForm const *, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase<BSTHashMapTraits<TESFormUtils::IDComparator, TESForm const *, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(TESForm const *const &);
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(TESForm const *const &);
template bool BSTArrayConstIterator<TESForm const *>::operator!=(BSTArrayConstIterator<TESForm const *> const &) const;
template TESForm const *& BSTArray<TESForm const *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESForm const *& BSTArrayIterator<TESForm const *>::operator*() const;
template BSTArrayIterator<TESForm const *> & BSTArrayIterator<TESForm const *>::operator++();
template BSContainer::ForEachResult BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(TESFormUtils::IDComparator const &, TESForm const *const &);
template unsigned int BSTArray<TESForm const *, BSScrapArrayAllocator>::Add(TESForm const *const &);
template unsigned int BSTArray<TESForm const *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTArray<TESForm const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTArray<TESForm const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BGSKeyword * BGSTypedKeywordValueArray<2>::GetKeyword(unsigned int) const;
template bool BSTArray<char const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template bool BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BGSTypedKeywordValueArray<2>::QSize() const;
template unsigned int BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template bool BSTHashMapBase<BSTHashMapTraits<TESFormUtils::IDComparator, TESForm const *, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(TESFormUtils::IDComparator const &, TESForm const *const &);
template bool BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(TESFormUtils::IDComparator const &, TESForm const *const &);
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTArray<TESForm const *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<TESForm const *> BSTArray<TESForm const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<TESForm const *> BSTArray<TESForm const *, BSScrapArrayAllocator>::end();
#endif
