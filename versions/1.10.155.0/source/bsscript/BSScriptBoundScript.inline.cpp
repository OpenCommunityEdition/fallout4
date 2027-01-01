// The inline functions and templates of headers that the original's compiler wrote out for BSScriptBoundScript.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) BoundScript; }

#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptconstants.h"
#include "bssystem/bsfixedstring.h"
#ifdef BETAVERSION
#include "bssystem/bstsmartpointer.h"
#endif

template void BSSwap<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *>(BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *&, BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *&);
template void BSSwap<BSFixedString>(BSFixedString &, BSFixedString &);
template void BSSwap<__int64>(__int64 &, __int64 &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::ConstructItems<BSScript::BoundScript::PropertySetting const &>(unsigned int, unsigned int, BSScript::BoundScript::PropertySetting const &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, BSFixedString const &, BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *&& std::move<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *&>(BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *&);
template BSScript::BoundScript::SimpleValue && std::move<BSScript::BoundScript::SimpleValue &>(BSScript::BoundScript::SimpleValue &);
template __int64 && std::move<__int64 &>(__int64 &);
template BSScrapArray<BSScript::BoundScript::PropertySetting>::BSScrapArray(unsigned int);
template BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTBTree<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScrapSet<BSFixedString>::BSTScrapSet();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<BSFixedString>::Entry::Entry(BSTScrapSet<BSFixedString>::Entry const &);
template BSTScrapSet<BSFixedString>::Entry::Entry();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTree<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTScrapSet<BSFixedString>::~BSTScrapSet();
template BSTScrapSet<BSFixedString>::Entry::~Entry();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(BSFixedString const &);
template BSTScrapSet<BSFixedString>::Entry const & BSTScrapSet<BSFixedString>::Entry::operator=(BSTScrapSet<BSFixedString>::Entry const &);
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(BSFixedString const &);
template BSScript::BoundScript::PropertySetting & BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::operator[](unsigned int);
template BSScript::BoundScript::SimpleValue const & BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSContainer::ForEachResult BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BSFixedString const &, BSFixedString const &);
template unsigned int BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::Add(BSScript::BoundScript::PropertySetting const &);
template bool BSTScrapSet<BSFixedString>::AddElement(BSFixedString const &);
template unsigned int BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::AddUninitialized();
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>>::Begin() const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>>::Clear(bool);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>>::End() const;
template bool BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template BSFixedString const & BSTScrapSet<BSFixedString>::Entry::QKey() const;
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QSize() const;
template unsigned int BSTScrapSet<BSFixedString>::QSize() const;
template unsigned int BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QSizeImpl() const;
template BSFixedString const & BSTScrapSet<BSFixedString>::Entry::QValue() const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>>::Reserve(unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ReserveImpl(unsigned int);
template void BSTScrapSet<BSFixedString>::Entry::Set(BSFixedString const &, BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(BSFixedString const &, BSFixedString const &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(BSFixedString const &, BSFixedString const &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<BSFixedString>::Entry::SetValue(BSFixedString const &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>>::Swap(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>> &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::Swap(BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>> &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::SwapImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>> &);

#ifdef BETAVERSION
template void BSScript::BoundScript::Create<BSScrapArrayAllocator>(BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount> &, BSFixedString const &, BSScript::BoundScript::DiffType, BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator> &);
template BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::~BSTArray();
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFixedString &, BSScript::BoundScript::SimpleValue &) const;
#endif
