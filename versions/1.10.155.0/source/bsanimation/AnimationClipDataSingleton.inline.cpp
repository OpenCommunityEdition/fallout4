// The inline functions and templates of headers that the original's compiler wrote out for AnimationClipDataSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ClipGeneratorData;
namespace AnimationClipDataTypes { struct __declspec(dllexport) Event; }
class __declspec(dllexport) NiQuaternion;
class __declspec(dllexport) BoundAnimationData;
#endif

#ifdef BETAVERSION
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/animationclipdatasingleton.local.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bslinearinterpolator.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::Add<float, BSFixedString const &>(float, BSFixedString const &);
template unsigned int ArrayPartitionRecursive<BSTTuple<float, BSFixedString>, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<float, BSFixedString>, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> const &, unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<float, BSFixedString const &>(unsigned int, unsigned int, float, BSFixedString const &);
template void NiStreamLoadBinary<int>(NiBinaryStream &, int &);
template void NiStreamLoadBinary<bool>(NiBinaryStream &, bool &);
template void QuickSort<BSTTuple<float, BSFixedString>, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> const &);
template BSTTuple<float, NiPoint3> && std::move<BSTTuple<float, NiPoint3> &>(BSTTuple<float, NiPoint3> &);
template BSTTuple<float, NiQuaternion> && std::move<BSTTuple<float, NiQuaternion> &>(BSTTuple<float, NiQuaternion> &);
template NiQuaternion && std::move<NiQuaternion &>(NiQuaternion &);
template AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSScrapArray<BSTTuple<float, BSFixedString>>::BSScrapArray<BSTTuple<float, BSFixedString>>();
template BSScrapArray<BSTTuple<float, NiPoint3>>::BSScrapArray<BSTTuple<float, NiPoint3>>();
template BSScrapArray<BSTTuple<float, NiQuaternion>>::BSScrapArray<BSTTuple<float, NiQuaternion>>();
template BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>();
template BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>::BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::BSTHashMapBase(unsigned int);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>();
template BSTScrapHashMap<BSFixedString, BSTTuple<float, bool>>::BSTScrapHashMap(unsigned int);
template BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>::BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>();
template BSTTuple<float, NiPoint3>::BSTTuple(BSTTuple<float, NiPoint3> &&);
template BSTTuple<float, NiQuaternion>::BSTTuple(BSTTuple<float, NiQuaternion> &&);
template DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>::DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::Iterator(SubgraphIdentifier *, BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Page *);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::Iterator(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator const &);
template AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>::~AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>();
template AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>::~AutoRegisterFactory<BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>();
template BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>::~BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>();
template BSTInterpolatorData<NiPoint3>::~BSTInterpolatorData<NiPoint3>();
template BSTInterpolatorData<NiQuaternion>::~BSTInterpolatorData<NiQuaternion>();
template BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>::~BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>();
template DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>::~DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>();
template BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>::operator=(BoundAnimationData *);
template struct Emit<AnimationClipDataSingleton::AnimationClipData & (AnimationClipDataSingleton::AnimationClipData::*)(const AnimationClipDataSingleton::AnimationClipData &), &AnimationClipDataSingleton::AnimationClipData::operator=>;
template bool BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>::operator==(BoundAnimationData const *) const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::operator==(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator const &) const;
template bool BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>::operator!=(BoundAnimationData const *) const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::operator!=(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator const &) const;
template BSTTuple<float, BSFixedString> & BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<float, NiPoint3> & BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<float, NiPoint3> const & BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<float, NiQuaternion> & BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<float, NiQuaternion> const & BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<float, BSFixedString> const * BSTArrayConstIterator<BSTTuple<float, BSFixedString>>::operator->() const;
template BoundAnimationData * BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTArrayConstIterator<BSTTuple<float, BSFixedString>> & BSTArrayConstIterator<BSTTuple<float, BSFixedString>>::operator++();
template void DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>::operator()(NiPoint3 const &, NiPoint3 const &, float, NiPoint3 &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<BSFixedString, LoadedGraphData const *>::operator()(BSFixedString const &, LoadedGraphData const *);
template BSContainer::ForEachResult BSContainer::HashMapDeleter<BSFixedString, ClipGeneratorData const *>::operator()(BSFixedString const &, ClipGeneratorData const *);
template unsigned int BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::Add(BSTTuple<float, NiPoint3> &&);
template unsigned int BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::Add(BSTTuple<float, NiQuaternion> &&);
template unsigned int BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::AddUninitialized();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Begin() const;
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::ClearFront(bool);
template BSAnimationDBData * BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>::Create() const;
template void BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>::Destroy(BSAnimationDBData const *) const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::End() const;
template float BSTInterpolatorData<NiPoint3>::EndTime() const;
template float BSTInterpolatorData<NiQuaternion>::EndTime() const;
template NiPoint3 const & BSTInterpolatorData<NiPoint3>::GetStart() const;
template NiQuaternion const & BSTInterpolatorData<NiQuaternion>::GetStart() const;
template char const * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::PageEnd(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Page const *);
template SubgraphIdentifier const * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::PageEndT(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Page const *);
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::QEmpty() const;
template void BSTInterpolatorData<NiPoint3>::SetZeroBased();
template void BSTInterpolatorData<NiQuaternion>::SetZeroBased();
template float BSTInterpolatorData<NiPoint3>::StartTime() const;
template float BSTInterpolatorData<NiQuaternion>::StartTime() const;
template void BSScrapArray<BSTTuple<float, BSFixedString>>::Swap(BSScrapArray<BSTTuple<float, BSFixedString>> &);
template void BSScrapArray<BSTTuple<float, NiPoint3>>::Swap(BSScrapArray<BSTTuple<float, NiPoint3>> &);
template void BSScrapArray<BSTTuple<float, NiQuaternion>>::Swap(BSScrapArray<BSTTuple<float, NiQuaternion>> &);
template void BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Swap(BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &);
template BSTArrayConstIterator<BSTTuple<float, BSFixedString>> BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::begin() const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::begin() const;
template BSTArrayConstIterator<BSTTuple<float, BSFixedString>> BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::end() const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::end() const;
#endif
