// The inline functions and templates of headers that the original's compiler wrote out for BSClothExtraData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclInstantiationOutput;
class __declspec(dllexport) hkRootLevelContainer;
class __declspec(dllexport) BSClothExtraData;
class __declspec(dllexport) bhkWorld;
namespace BSClothUtils { class __declspec(dllexport) BSTransformSet; }

#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsclothextradata.h"
#include "bshavok/bsclothutils.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothpose.h"
#include "havok/source/cloth/cloth/utilities/instantiation/hclinstantiationutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template unsigned int BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::Add<hclClothData *>(hclClothData *);
template unsigned int BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::Add<hclClothInstance *>(hclClothInstance *);
template unsigned int BSCRC32::CRC<hkRefPtr<hkaSkeleton>>(hkRefPtr<hkaSkeleton> const &, unsigned int);
template unsigned int BSCRC32::CRC<hkRefPtr<hkaSkeleton>>(hkRefPtr<hkaSkeleton> const &, unsigned int, BSIntToType<8>);
template void BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::ConstructItems<hkRefPtr<hclClothData> const &>(unsigned int, unsigned int, hkRefPtr<hclClothData> const &);
template void BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::ConstructItems<hclClothData *>(unsigned int, unsigned int, hclClothData *);
template void BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::ConstructItems<hclClothInstance *>(unsigned int, unsigned int, hclClothInstance *);
template void BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyTo<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>(BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &) const;
template void BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::ForEach<BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>(BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ForEachImpl<BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>>(BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &)>(void (&)(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, unsigned int, hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &, BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &, BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template void hkArrayUtil::constructWithCopy<hkRootLevelContainer::NamedVariant>(hkRootLevelContainer::NamedVariant *, int, hkRootLevelContainer::NamedVariant const &, hkTrait::TraitBool<0>);
template hkRootLevelContainer::NamedVariant const * hkAddByteOffsetConst<hkRootLevelContainer::NamedVariant>(hkRootLevelContainer::NamedVariant const *, __int64);
template BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<hkRefPtr<hclClothData>>::BSTArrayConstIterator(hkRefPtr<hclClothData> const *);
template BSTArrayIterator<hkRefPtr<hclClothData>>::BSTArrayIterator(hkRefPtr<hclClothData> *);
template BSTArrayIterator<hkRefPtr<hclClothInstance>>::BSTArrayIterator(hkRefPtr<hclClothInstance> *);
template BSTScatterTable<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>>::BSTSetKeyValuePolicy(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues(BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &);
template BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>::SetForEachConstShimFunctor(BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &);
template hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRootLevelContainer::NamedVariant>::hkArrayBase();
template hkRefPtr<hclClothData>::hkRefPtr(hkRefPtr<hclClothData> const &);
template hkRefPtr<hclClothData>::hkRefPtr(hclClothData *);
template hkRefPtr<hclClothData>::hkRefPtr();
template hkRefPtr<hclClothInstance>::hkRefPtr(hclClothInstance *);
template hkRefPtr<hkaSkeleton>::hkRefPtr(hkRefPtr<hkaSkeleton> const &);
template hkRefPtr<hkaSkeleton>::hkRefPtr(hkaSkeleton *);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(hkRefPtr<hclClothData> *, BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSScrapArray<BSDynamicTriShape *>::~BSScrapArray();
template BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<hkRefPtr<hclClothData>>::~BSTArrayConstIterator();
template BSTArrayIterator<hkRefPtr<hclClothData>>::~BSTArrayIterator();
template BSTArrayIterator<hkRefPtr<hclClothInstance>>::~BSTArrayIterator();
template BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>>::~BSTSetKeyValuePolicy();
template hkRefPtr<hclClothData>::~hkRefPtr();
template hkRefPtr<hclClothInstance>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template void * hkRefPtr<hclClothData>::operator new(unsigned __int64, void *);
template void * hkRefPtr<hclClothInstance>::operator new(unsigned __int64, void *);
template void hkRefPtr<hclClothData>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hclClothInstance>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hclBSWorld>::operator=(hclBSWorld *);
template void hkRefPtr<hclClothData>::operator=(hkRefPtr<hclClothData> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(hkRefPtr<hkaSkeleton> const &);
template bool BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<hkRefPtr<hclClothData>>::operator!=(BSTArrayConstIterator<hkRefPtr<hclClothData>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template hkRefPtr<hclClothData> & BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::operator[](unsigned int);
template hclSimClothData const *& hkArrayBase<hclSimClothData const *>::operator[](int);
template struct EmitConversion<hkRefPtr<hclClothData>, hclClothData *>;
template hkRefPtr<hclClothData> const & BSTArrayConstIterator<hkRefPtr<hclClothData>>::operator*() const;
template hkRefPtr<hclClothData> & BSTArrayIterator<hkRefPtr<hclClothData>>::operator*() const;
template hkRefPtr<hclClothInstance> & BSTArrayIterator<hkRefPtr<hclClothInstance>>::operator*() const;
template hkRefPtr<hclClothData> & BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<hkRefPtr<hclClothData>> & BSTArrayConstIterator<hkRefPtr<hclClothData>>::operator++();
template BSTArrayIterator<hkRefPtr<hclClothData>> & BSTArrayIterator<hkRefPtr<hclClothData>>::operator++();
template BSTArrayIterator<hkRefPtr<hclClothInstance>> & BSTArrayIterator<hkRefPtr<hclClothInstance>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::operator()(hkRefPtr<hkaSkeleton> const &) const;
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>::operator()(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &) const;
template unsigned int BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::Add(hkRefPtr<hclClothData> const &);
template bool BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(hkRefPtr<hkaSkeleton> const &);
template unsigned int BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *);
template void BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>::Hash(hkRefPtr<hkaSkeleton> const &) const;
template BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template char const * BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template hkRefPtr<hclClothData> const * BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template hkRefPtr<hkaSkeleton> const & BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>::QKey() const;
template hkRefPtr<hkaSkeleton> const & BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>>::QKey() const;
template hkRefPtr<hkaSkeleton> const & BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry::QKey() const;
template BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template hkRefPtr<hkaSkeleton> const & BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>::QValue() const;
template hkRefPtr<hkaSkeleton> const & BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>>::QValue() const;
template hkRefPtr<hkaSkeleton> const & BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>::SetValue(hkRefPtr<hkaSkeleton> const &);
template void BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>>::SetValue(hkRefPtr<hkaSkeleton> const &);
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::_pushBack(hkMemoryAllocator &, hkRootLevelContainer::NamedVariant const &);
template BSTArrayIterator<hkRefPtr<hclClothData>> BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<hkRefPtr<hclClothData>> BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<hkRefPtr<hclClothInstance>> BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<hkRefPtr<hclClothData>> BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<hkRefPtr<hclClothData>> BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<hkRefPtr<hclClothInstance>> BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::end();
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::end() const;
template int hkArrayBase<hclSimClothData const *>::getSize() const;
template hkBool hkArrayBase<hclSimClothPose const *>::isEmpty() const;
template void hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::pushBack(hkRootLevelContainer::NamedVariant const &);
template hclClothData * hkRefPtr<hclClothData>::val() const;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, ::BSTSetKeyValuePolicy> const *, unsigned int);
template void hkRefPtr<hclClothData>::operator delete(void *, void *);
template void hkRefPtr<hclClothInstance>::operator delete(void *, void *);
template bool BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
