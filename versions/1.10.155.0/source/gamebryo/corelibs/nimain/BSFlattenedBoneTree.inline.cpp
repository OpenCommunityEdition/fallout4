// The inline functions and templates of headers that the original's compiler wrote out for BSFlattenedBoneTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFlattenedBoneTree;
class __declspec(dllexport) NiObject;
class __declspec(dllexport) BSFlattenedBoneRef;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsnodevisitation.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.local.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::CopyTo<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>> &) const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::CopyKV<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::CopyKV<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::CopyKV<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::CopyKV<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>> const &) const;
template BSScrapArray<ChildBoneAccum>::BSScrapArray(unsigned int);
template BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::CopyKV<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>> *);
template NiPointer<NiCollisionObject>::NiPointer(NiCollisionObject *);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(int *);
template BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::~BSTArray();
template NiPointer<NiCollisionObject>::~NiPointer();
template ChildBoneAccum & BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::operator[](unsigned int);
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::CopyKV<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::operator()(BSFixedString const &, int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(BSFixedString const &, int const &) const;
template unsigned int BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::Add();
template unsigned int BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<ChildBoneAccum, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::RemoveAt(BSFixedString const &, int &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, int &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSFixedString const &, int &);

#ifdef BETAVERSION
template unsigned __int64 BSStringT<char, 128, ::FixedLengthMemoryManagementPol>::QByteLength() const;
#endif
