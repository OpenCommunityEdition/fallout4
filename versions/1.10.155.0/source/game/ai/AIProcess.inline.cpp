// The inline functions and templates of headers that the original's compiler wrote out for AIProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "game/ai/aiprocess.local.h"
#include "shared/ai/package.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"

template unsigned int ArrayPartitionRecursive<TESPackage *, int (TESPackage *, TESPackage *), BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, int (&)(TESPackage *, TESPackage *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<TESPackage *, int (TESPackage *, TESPackage *), BSScrapArrayAllocator>(BSTArray<TESPackage *, BSScrapArrayAllocator> &, int (&)(TESPackage *, TESPackage *), unsigned int, unsigned int);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<AIProcessPriv::AddIfHelper>(AIProcessPriv::AddIfHelper &) const;
template void BGSInventoryList::ForEach<AIProcessPriv::AddIfHelper>(AIProcessPriv::AddIfHelper &) const;
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BuildMultiTargetObjectListFunctor>(BuildMultiTargetObjectListFunctor &) const;
