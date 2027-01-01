// The inline functions and templates of headers that the original's compiler wrote out for BShkbHkxDB.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/serialize/resource/hkresource.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAnimationDBData> const *, 32, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTScatterTableDefaultKVStorage>>, 32>>::GetAt<IBSTCreator<BSAnimationDBData> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<BSAnimationDBData> const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, int const &)>(void (&)(BSFixedString const &, int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAnimationDBData> const *, 32, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTScatterTableDefaultKVStorage>>, 32>>::KillTable<void (BSFixedString const &, IBSTCreator<BSAnimationDBData> const *const &)>(void (&)(BSFixedString const &, IBSTCreator<BSAnimationDBData> const *const &), bool);
template void hkArrayUtil::constructWithCopy<hkResource *>(hkResource **, int, hkResource *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkResource *>(hkResource **, int, hkTrait::TraitBool<1>);
template BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>();
template BSTDefaultScatterTable<BSFixedString, int>::BSTDefaultScatterTable<BSFixedString, int>();
template BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>::BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>();
template BSTHashMap<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAnimationDBData> const *, 32, BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAnimationDBData> const *, 32, BSTScatterTableDefaultHashPolicy>::ScatterTableType>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAnimationDBData> const *, 32, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BSAnimationDBData> const *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<BSAnimationDBData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAnimationDBData> const *, 32, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BSAnimationDBData> const *>>>();
