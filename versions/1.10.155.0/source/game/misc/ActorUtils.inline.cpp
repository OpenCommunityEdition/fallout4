// The inline functions and templates of headers that the original's compiler wrote out for ActorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AIProcess;
namespace ActorUtils { class __declspec(dllexport) ArmorRatingVisitorBase; }
class __declspec(dllexport) ActorValue;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#include "game/ai/aiprocess.h"
#include "game/misc/actorutils.h"
#include "shared/ai/actorvalue.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"

template unsigned int BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Add<ActorValueInfo const &, float>(ActorValueInfo const &, float);
template unsigned int BSCRC32::CRC<BGSDamageType const *>(BGSDamageType const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSDamageType const *>(BGSDamageType const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<int>(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSDamageType const *const &, int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSDamageType const *const &, int const &)>(void (&)(BGSDamageType const *const &, int const &), bool);
template BSTArrayConstIterator<BGSKeyword *>::BSTArrayConstIterator(BGSKeyword *const *);
template BSTArrayIterator<BGSKeyword *>::BSTArrayIterator(BGSKeyword **);
template BSTArrayIterator<EquippedItem>::BSTArrayIterator(EquippedItem *);
template BSTDefaultScrapScatterTable<BGSDamageType const *, int>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>();
template BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSDamageType const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BGSDamageType const *, int>::BSTScrapHashMap();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> const *);
template BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArrayConstIterator<BGSKeyword *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSKeyword *>::~BSTArrayIterator();
template BSTArrayIterator<EquippedItem>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<BGSDamageType const *, int>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::~BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>();
template BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSDamageType const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BGSDamageType const *, int>::~BSTScrapHashMap();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template bool BSTArrayConstIterator<BGSKeyword *>::operator!=(BSTArrayConstIterator<BGSKeyword *> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template EquippedItem & BSTArray<EquippedItem, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template void BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *, int, BSTDefaultScrapScatterTable<BGSDamageType const *, int>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSDamageType const *>::Hash(BGSDamageType const *const &) const;
template BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> *);
template char const * BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<ActorValueInfo const &, float> const * BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<EquippedItem, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BGSDamageType const *const & BSTScatterTableDefaultKVStorage<BGSDamageType const *, int>::QKey() const;
template BGSDamageType const *const & BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template int const & BSTScatterTableDefaultKVStorage<BGSDamageType const *, int>::QValue() const;
template int const & BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<EquippedItem, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<EquippedItem, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDamageType const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSDamageType const *, int>::SetValue(int const &);
template void BSTScatterTableEntry<BGSDamageType const *, int, BSTScatterTableDefaultKVStorage>::SetValue(int const &);
template BSTArrayIterator<BGSKeyword *> BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<EquippedItem> BSTArray<EquippedItem, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSKeyword *> BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<EquippedItem> BSTArray<EquippedItem, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::CopyTo<EquippedItem, BSScrapArrayAllocator>(BSTArray<EquippedItem, BSScrapArrayAllocator> &) const;
template void BSTObjectArena<BSTTuple<ActorValueInfo const &, float>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
