// The inline functions and templates of headers that the original's compiler wrote out for BGSGamebryoSequenceGeneratorHolderSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IGamebryoSequenceGeneratorHolderSingleton;
class __declspec(dllexport) hkbEventProperty;

#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/igamebryosequencegeneratorholdersingleton.h"
#include "shared/animation/bgsgamebryosequencegeneratorholdersingleton.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<int>(BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, int &) const;
template BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>();
template BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>::BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>();
template BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>();
template BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>::~BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::GetAt(BSFixedString const &, int &) const;
template BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, int &) const;
template BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, int>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage>::QKey() const;
template int const & BSTScatterTableDefaultKVStorage<BSFixedString, int>::QValue() const;
template int const & BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage>::QValue() const;
