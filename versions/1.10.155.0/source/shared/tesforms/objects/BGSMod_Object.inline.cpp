// The inline functions and templates of headers that the original's compiler wrote out for BGSMod_Object.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESForm;

#include "shared/fileio/tesfile.h"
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

template BGSTypedKeywordValue<4>::BGSTypedKeywordValue();
template BGSTypedKeywordValue<5>::BGSTypedKeywordValue();
template void BGSTypedKeywordValue<4>::Clear();
template void BGSTypedKeywordValue<5>::Clear();
template unsigned int BGSTypedKeywordValueArray<2>::FindKeyword(BGSKeyword *) const;
template BGSKeyword * BGSTypedKeywordValue<4>::GetKeyword() const;
template BGSKeyword * BGSTypedKeywordValue<5>::GetKeyword() const;
template bool BGSTypedKeywordValueArray<2>::HasKeyword(BGSKeyword *) const;
template void BGSTypedKeywordValue<2>::Load(TESFile *, TESForm *);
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
template BSScrapArray<TESForm const *>::BSScrapArray();
template BSTArray<char const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESForm const *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<TESForm const *>::BSTArrayConstIterator(TESForm const *const *);
template BSTArrayIterator<TESForm const *>::BSTArrayIterator(TESForm const **);
template BSTBTree<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTHashMapBase<BSTHashMapTraits<TESFormUtils::IDComparator, TESForm const *, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<TESForm const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<TESForm const *>::~BSTArrayConstIterator();
template BSTArrayIterator<TESForm const *>::~BSTArrayIterator();
template BSTBTree<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTHashMapBase<BSTHashMapTraits<TESFormUtils::IDComparator, TESForm const *, BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(TESForm const *const &);
template void BSTBTreePolicy<TESFormUtils::IDComparator, TESForm const *, TESFormUtils::SortedFormEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(TESForm const *const &);
template bool BSTArrayConstIterator<TESForm const *>::operator!=(BSTArrayConstIterator<TESForm const *> const &) const;
template TESForm const *& BSTArray<TESForm const *, BSScrapArrayAllocator>::operator[](unsigned int);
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
