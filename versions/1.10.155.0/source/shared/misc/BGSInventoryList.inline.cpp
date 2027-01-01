// The inline functions and templates of headers that the original's compiler wrote out for BGSInventoryList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInventoryItem;
class __declspec(dllexport) BGSLoadFormData;
class __declspec(dllexport) BGSBaseAlias;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/objects/tesobject.h"

template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::Add<unsigned int, unsigned int>(unsigned int, unsigned int);
template unsigned int BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Add<TESBoundObject *, ExtraDataList *, unsigned int>(TESBoundObject *, ExtraDataList *, unsigned int);
template unsigned int BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Add<TESBoundObject *, BGSInventoryItem::Stack>(TESBoundObject *, BGSInventoryItem::Stack);
template void BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::ConstructItems<BGSInventoryItem::Stack *const &>(unsigned int, unsigned int, BGSInventoryItem::Stack *const &);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::ConstructItems<unsigned int, unsigned int>(unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *, ExtraDataList *, unsigned int>(unsigned int, unsigned int, TESBoundObject *, ExtraDataList *, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *, BGSInventoryItem::Stack>(unsigned int, unsigned int, TESBoundObject *, BGSInventoryItem::Stack);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSMessage *>(BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &, BGSMessage *&) const;
template BSScrapArray<BGSInventoryItem::Stack *>::BSScrapArray<BGSInventoryItem::Stack *>();
template BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>();
template BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>();
template BSTArrayIterator<BGSInventoryItem>::BSTArrayIterator(BGSInventoryItem *);
template BSTTuple<unsigned int, unsigned int>::BSTTuple(unsigned int const &, unsigned int const &);
template BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::~BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>();
template BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::~BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>();
template BSTArrayIterator<BGSInventoryItem>::~BSTArrayIterator<BGSInventoryItem>();
template BGSInventoryItem::Stack *& BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSInventoryItem & BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSInventoryItem const & BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSInventoryItem & BSTArrayIterator<BGSInventoryItem>::operator*() const;
template BSTArrayIterator<BGSInventoryItem> & BSTArrayIterator<BGSInventoryItem>::operator++();
template unsigned int BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::Add(BGSInventoryItem::Stack *const &);
template unsigned int BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSInventoryItem::Stack *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSInventoryItem const & BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *, BGSMessage *, BSTDefaultScatterTable<BGSRefAlias const *, BGSMessage *>>>::GetAt(BGSRefAlias const *const &, BGSMessage *&) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSRefAlias const *const &, BGSMessage *&) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BGSRefAlias const *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BGSMessage *>::QKey() const;
template BGSRefAlias const *const & BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSMessage *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BGSMessage *>::QValue() const;
template BGSMessage *const & BSTScatterTableEntry<BGSRefAlias const *, BGSMessage *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BGSInventoryItem> BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSInventoryItem> BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::end();
