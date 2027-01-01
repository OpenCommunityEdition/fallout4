// The inline functions and templates of headers that the original's compiler wrote out for BGSStoryManagerQuestFinder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSStoryManagerTreeForm;
class __declspec(dllexport) BGSStoryManagerQuestNode;
class __declspec(dllexport) BGSStoryManagerNodeBase;
class __declspec(dllexport) TESQuest;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "shared/radiant_story/bgsstorymanagernodebase.h"
#include "shared/radiant_story/bgsstorymanagerquestnode.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/tesforms/character/tesquest.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BGSStoryManagerTreeForm *, BSTArrayHeapAllocator>::Add<BGSStoryManagerNodeBase *>(BGSStoryManagerNodeBase *);
template unsigned int BSTArray<BGSStoryManagerTreeForm *, BSTArrayHeapAllocator>::Add<TESQuest *>(TESQuest *);
template unsigned int BSCRC32::CRC<BGSStoryManagerQuestNode *>(BGSStoryManagerQuestNode *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSStoryManagerQuestNode *>(BGSStoryManagerQuestNode *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<TESQuest *>(TESQuest *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESQuest *>(TESQuest *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BGSStoryManagerTreeForm *, BSTArrayHeapAllocator>::ConstructItems<BGSStoryManagerNodeBase *>(unsigned int, unsigned int, BGSStoryManagerNodeBase *);
template void BSTArray<BGSStoryManagerTreeForm *, BSTArrayHeapAllocator>::ConstructItems<TESQuest *>(unsigned int, unsigned int, TESQuest *);
template unsigned int Find<TESQuest *, ArrayEqualFunctor<TESQuest *, BGSStoryManagerTreeForm *>, BSTArrayHeapAllocator, BGSStoryManagerTreeForm *>(BSTArray<TESQuest *, BSTArrayHeapAllocator> const &, BGSStoryManagerTreeForm *const &, unsigned int, ArrayEqualFunctor<TESQuest *, BGSStoryManagerTreeForm *> const &);
template unsigned int Find<TESQuest *, BSTArrayHeapAllocator, BGSStoryManagerTreeForm *>(BSTArray<TESQuest *, BSTArrayHeapAllocator> const &, BGSStoryManagerTreeForm *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSStoryManagerQuestNode *const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::GetAt<TESQuest *>(BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> const *, unsigned int, TESQuest *const &, TESQuest *&) const;
template TESQuest *&& std::move<TESQuest *&>(TESQuest *&);
template BGSStoryManagerTreeForm *& BSTArray<BGSStoryManagerTreeForm *, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<TESQuest *, BSScrapArrayAllocator>::Add(TESQuest *&&);
template bool BSTSetBase<BSTSetTraits<TESQuest *, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElement(TESQuest *const &);
template unsigned int BSTArray<BGSStoryManagerTreeForm *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template void BSTHashMapBase<BSTHashMapTraits<BGSStoryManagerQuestNode *, unsigned int, BSTDefaultScatterTable<BGSStoryManagerQuestNode *, unsigned int>>>::Clear(bool);
template void BSTSetBase<BSTSetTraits<TESQuest *, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template bool BSTSetBase<BSTSetTraits<TESQuest *, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::GetIsElement(TESQuest *const &) const;
template BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>::Hash(BGSStoryManagerQuestNode *const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESQuest *>::Hash(TESQuest *const &) const;
template BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy> *);
template struct Emit<const BSTArray<TESQuest *, BSTArrayHeapAllocator> & (BGSStoryManagerQuestNode::*)() const, &BGSStoryManagerQuestNode::QChildren>;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, TESQuest *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSStoryManagerQuestNode *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BGSStoryManagerQuestNode *, unsigned int, BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<TESQuest *, TESQuest *, BSTSetKeyValuePolicy>::SetValue(TESQuest *const &);
template void BSTSetKeyValuePolicy<TESQuest *, TESQuest *>::SetValue(TESQuest *const &);
