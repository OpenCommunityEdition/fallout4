// The inline functions and templates of headers that the original's compiler wrote out for BShkbAnimationGraph.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsanimation/bsanimationgraph.h"
#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bshkbutils.h"
#include "bsanimation/bshknontransformcontroller.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#endif

#ifdef BETAVERSION
template bool operator==<BSFixedString, BSFixedString>(BSTTuple<BSFixedString, BSFixedString> const &, BSTTuple<BSFixedString, BSFixedString> const &);
template unsigned int AddUnique<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> &, BSTTuple<BSFixedString, BSFixedString> const &);
template void AllocateSufficient<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator> &, unsigned int);
template void BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::ConstructItems<BShkNonTransformController *const &>(unsigned int, unsigned int, BShkNonTransformController *const &);
template void BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSFixedString, float> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, float> const &);
template void BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::ConstructItems<hkRefPtr<hkbEventPayload> const &>(unsigned int, unsigned int, hkRefPtr<hkbEventPayload> const &);
template unsigned int Find<BSTTuple<BSFixedString, BSFixedString>, ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>>, BSScrapArrayAllocator, BSTTuple<BSFixedString, BSFixedString>>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> const &, BSTTuple<BSFixedString, BSFixedString> const &, unsigned int, ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>> const &);
template unsigned int Find<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator, BSTTuple<BSFixedString, BSFixedString>>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> const &, BSTTuple<BSFixedString, BSFixedString> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<short>(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> const *, unsigned int, short const &, short &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<float>(BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, float &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, bool &) const;
template bool IAnimationStreamRead::Read<unsigned char>(unsigned char &);
template bool IAnimationStreamRead::Read<short>(short &);
template bool IAnimationStreamRead::Read<unsigned short>(unsigned short &);
template bool IAnimationStreamRead::Read<int>(int &);
template bool IAnimationStreamRead::Read<float>(float &);
template bool IAnimationStreamRead::Read<SubgraphIdentifier>(SubgraphIdentifier &);
template bool RemoveFirstEqual<BSTTuple<BSFixedString, BSFixedString>, ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>>, BSScrapArrayAllocator, BSTTuple<BSFixedString, BSFixedString>>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> &, BSTTuple<BSFixedString, BSFixedString> const &, ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>> const &);
template bool RemoveFirstEqual<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator, BSTTuple<BSFixedString, BSFixedString>>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> &, BSTTuple<BSFixedString, BSFixedString> const &);
template bool IAnimationStreamWrite::Write<unsigned char>(unsigned char const &);
template bool IAnimationStreamWrite::Write<short>(short const &);
template bool IAnimationStreamWrite::Write<unsigned short>(unsigned short const &);
template bool IAnimationStreamWrite::Write<int>(int const &);
template bool IAnimationStreamWrite::Write<float>(float const &);
template bool IAnimationStreamWrite::Write<SubgraphIdentifier>(SubgraphIdentifier const &);
template void hkMemoryAllocator::_bufFree<short>(void *, int);
template void hkArrayUtil::destruct<hkaBone>(hkaBone *, int, hkTrait::TraitBool<0>);
template BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>();
template BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>();
template BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>();
template BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BShkNonTransformController *>::BSTArrayConstIterator(BShkNonTransformController *const *);
template BSTArrayIterator<BShkNonTransformController *>::BSTArrayIterator(BShkNonTransformController **);
template BSTDefaultScrapScatterTable<short, short>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, float>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, bool>::BSTDefaultScrapScatterTable(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScrapScatterTable<BSFixedString, float>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>::BSTHashMapBase(unsigned int);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>();
template BSTScatterTableDefaultHashPolicy<short>::BSTScatterTableDefaultHashPolicy<short>();
template BSTScatterTableDefaultKVStorage<short, short>::BSTScatterTableDefaultKVStorage(short const &, short const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, bool>::BSTScatterTableDefaultKVStorage(BSFixedString const &, bool const &);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<short, short>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, float>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, bool>::BSTScrapHashMap(unsigned int);
template BSTSmallArray<hkRefPtr<hkbEventPayload>, 1>::BSTSmallArray<hkRefPtr<hkbEventPayload>, 1>();
template BSTTuple<BSFixedString, float>::BSTTuple(BSTTuple<BSFixedString, float> const &);
template BSTTuple<BSFixedString, float>::BSTTuple<BSFixedString, float>();
template hkArray<hkaBone, hkContainerHeapAllocator>::hkArray<hkaBone, hkContainerHeapAllocator>();
template hkArrayBase<hkaBone>::hkArrayBase<hkaBone>();
template hkLocalArray<short>::hkLocalArray(int);
template hkRefPtr<hkbEventPayload>::hkRefPtr(hkRefPtr<hkbEventPayload> const &);
template hkRefPtr<hkbEventPayload>::hkRefPtr<hkbEventPayload>();
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, short> *, BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, bool> *, BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::~BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>();
template BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::~BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>();
template BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::~BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>();
template BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::~BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BShkNonTransformController *>::~BSTArrayConstIterator<BShkNonTransformController *>();
template BSTArrayIterator<BShkNonTransformController *>::~BSTArrayIterator<BShkNonTransformController *>();
template BSTDefaultScrapScatterTable<short, short>::~BSTDefaultScrapScatterTable<short, short>();
template BSTDefaultScrapScatterTable<BSFixedString, float>::~BSTDefaultScrapScatterTable<BSFixedString, float>();
template BSTDefaultScrapScatterTable<BSFixedString, bool>::~BSTDefaultScrapScatterTable<BSFixedString, bool>();
template BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::~BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScrapScatterTable<BSFixedString, float>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScrapScatterTable<BSFixedString, float>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>();
template BSTScatterTableDefaultHashPolicy<short>::~BSTScatterTableDefaultHashPolicy<short>();
template BSTScatterTableDefaultKVStorage<BSFixedString, bool>::~BSTScatterTableDefaultKVStorage<BSFixedString, bool>();
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<short, short>::~BSTScrapHashMap<short, short>();
template BSTScrapHashMap<BSFixedString, float>::~BSTScrapHashMap<BSFixedString, float>();
template BSTScrapHashMap<BSFixedString, bool>::~BSTScrapHashMap<BSFixedString, bool>();
template BSTTuple<BSFixedString, short>::~BSTTuple<BSFixedString, short>();
template hkArray<hkaBone, hkContainerHeapAllocator>::~hkArray<hkaBone, hkContainerHeapAllocator>();
template hkArrayBase<hkaBone>::~hkArrayBase<hkaBone>();
template hkLocalArray<short>::~hkLocalArray<short>();
template hkRefPtr<hkbEventPayload>::~hkRefPtr<hkbEventPayload>();
template void * hkRefPtr<hkbEventPayload>::operator new(unsigned __int64, void *);
template void hkRefPtr<hkbEventPayload>::operator delete(void *, unsigned __int64);
template BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> const & BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount>::operator=(BShkbGlobalTransitionData *);
template hkArray<short, hkContainerHeapAllocator> & hkArray<short, hkContainerHeapAllocator>::operator=(hkArray<short, hkContainerHeapAllocator> const &);
template bool BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BShkNonTransformController *>::operator!=(BSTArrayConstIterator<BShkNonTransformController *> const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BShkNonTransformController *& BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSFixedString, BSFixedString> const & BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSFlattenedBoneRef & BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkRefPtr<hkReferencedObject const> & hkArrayBase<hkRefPtr<hkReferencedObject const>>::operator[](int);
template hkaBone & hkArrayBase<hkaBone>::operator[](int);
template BSTTuple<BSFixedString, BSFixedString> * BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template BSTTuple<BSFixedString, bool> * BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template BShkNonTransformController *& BSTArrayIterator<BShkNonTransformController *>::operator*() const;
template BSTArrayIterator<BShkNonTransformController *> & BSTArrayIterator<BShkNonTransformController *>::operator++();
template bool ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>>::operator()(BSTTuple<BSFixedString, BSFixedString> const &, BSTTuple<BSFixedString, BSFixedString> const &) const;
template BShkbGlobalTransitionData * BSTSmartPointerHavokRefCount<BShkbGlobalTransitionData>::Acquire(BShkbGlobalTransitionData *);
template unsigned int BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::Add(BShkNonTransformController *const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::Add(BSTTuple<BSFixedString, float> const &);
template unsigned int BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::Add(hkRefPtr<hkbEventPayload> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BSFixedString> const &);
template unsigned int BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage>, 8>::Allocate(unsigned int) const;
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> *, short const &, short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, bool const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(short const &, short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, bool const &);
template char const * BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, short> const * BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, bool> const * BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, bool>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool const & BSTScatterTableDefaultKVStorage<BSFixedString, bool>::QValue() const;
template bool const & BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::SetAt(short const &, short const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScrapScatterTable<BSFixedString, float>>>::SetAt(BSFixedString const &, float const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>>>::SetAt(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>::SetAt(BSFixedString const &, bool const &);
template void BSTScatterTableDefaultKVStorage<short, short>::SetValue(short const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::SetValue(BSAnimationGraphLoadScrapper const *const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>::SetValue(short const &);
template void BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTScatterTableDefaultKVStorage>::SetValue(BSAnimationGraphLoadScrapper const *const &);
template void BSTScatterTableEntry<BSFixedString, bool, BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
template void hkArrayBase<hkaBone>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkaBone>::_reserve(hkMemoryAllocator &, int);
template BSTArrayIterator<BShkNonTransformController *> BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const * hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::begin() const;
template void hkArrayBase<hkaBone>::clear();
template void hkArray<hkaBone, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<short>::copy(short *, short const *, int);
template hkArrayBase<short> & hkArrayBase<short>::copyFromArray(hkMemoryAllocator &, hkArrayBase<short> const &, hkTrait::TraitBool<1>);
template BSTArrayIterator<BShkNonTransformController *> BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::end() const;
template int hkArrayBase<hkaBone>::getCapacity() const;
template void hkRefPtr<hkTask>::setAndDontIncrementRefCount(hkTask *);
template void hkRefPtr<hkbEventPayload>::setAndDontIncrementRefCount(hkbEventPayload *);
template hkBool hkLocalArray<short>::wasReallocated() const;
#endif
