// The inline functions and templates of headers that the original's compiler wrote out for BShkbUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSBoneLODSetting;
namespace BShkbUtils { struct __declspec(dllexport) StateMachineActivated; }
namespace BShkbUtils { struct __declspec(dllexport) StateRecursionData; }
namespace AnimationGraphData { struct __declspec(dllexport) WeightedClipData; }
class __declspec(dllexport) hkbEventProperty;
class __declspec(dllexport) hkbAssetLoader;
struct __declspec(dllexport) LoadedBehavior;
class __declspec(dllexport) hkStringPtr;
class __declspec(dllexport) BSBoneLODExtraData;
class __declspec(dllexport) BSBoneLODTuple;
class __declspec(dllexport) NiAVObject;
namespace BShkbHkxDB { class __declspec(dllexport) ProjectDBData; }
class __declspec(dllexport) hkbGeneratorSyncInfo;
class __declspec(dllexport) hkaAnimationControl;
class __declspec(dllexport) hkbClipGenerator;
class __declspec(dllexport) hkbCharacter;
class __declspec(dllexport) hkbBehaviorReferenceGenerator;
class __declspec(dllexport) hkbNode;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkbStateMachine;
class __declspec(dllexport) hkbProjectData;
class __declspec(dllexport) hkbGenerator;
class __declspec(dllexport) hkaAnimation;
class __declspec(dllexport) hkbBehaviorLinkingUtils;
class __declspec(dllexport) hkPseudoRandomGenerator;
#ifdef BETAVERSION
class __declspec(dllexport) hkbEventPayload;
class __declspec(dllexport) hkbStringEventPayload;
class __declspec(dllexport) hkbCharacterSetup;
class __declspec(dllexport) hkbRagdollInterface;
class __declspec(dllexport) BSFlattenedBoneRef;
#endif

#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bsanimationgraphdata.h"
#include "bsanimation/bshkbgraphinspection.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bshkbutils.h"
#include "bsanimation/bshkbutils.local.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsbonelodextradata.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/behavior/behavior/generator/behaviorreference/hkbbehaviorreferencegenerator.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorlinkingutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include "bsresource/bsresourceentryqueue.h"
#include "bssystem/bssystemdir.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> EmitCopy<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>>(const BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> &);
template bool BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator==<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>(BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const &) const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, float>(BSFixedString const &, float);
template unsigned int BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::Add<float, unsigned short, bool>(float, unsigned short, bool);
template unsigned int BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::Add<hkbBehaviorGraph *>(hkbBehaviorGraph *);
template unsigned int BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::Add<hkbGenerator *, hkbBehaviorGraph *, int, unsigned short>(hkbGenerator *, hkbBehaviorGraph *, int, unsigned short);
template unsigned int AddUnique<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32> &, LoadedBehavior const &);
template void AllocateSufficient<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>(BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator> &, unsigned int);
template unsigned int ArrayPartitionRecursive<BSBoneLODSetting, ArrayQuickSortFunctor<BSBoneLODSetting>, BSTArrayHeapAllocator>(BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<BSBoneLODSetting> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSBoneLODSetting, ArrayQuickSortFunctor<BSBoneLODSetting>, BSTArrayHeapAllocator>(BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<BSBoneLODSetting> const &, unsigned int, unsigned int);
template void BSSwap<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *>(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *&, BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *&);
template unsigned int BSCRC32::CRC<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *>(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *const &, unsigned int);
template unsigned int BSCRC32::CRC<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *>(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::ConstructItems<float, unsigned short, bool>(unsigned int, unsigned int, float, unsigned short, bool);
template void BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::ConstructItems<hkbBehaviorGraph *>(unsigned int, unsigned int, hkbBehaviorGraph *);
template void BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::ConstructItems<hkbGenerator *, hkbBehaviorGraph *, int, unsigned short>(unsigned int, unsigned int, hkbGenerator *, hkbBehaviorGraph *, int, unsigned short);
template unsigned int Find<LoadedBehavior, ArrayEqualFunctor<LoadedBehavior, LoadedBehavior>, BSTObjectArenaScrapAlloc, LoadedBehavior, 32>(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32> const &, LoadedBehavior const &, ArrayEqualFunctor<LoadedBehavior, LoadedBehavior> const &);
template unsigned int Find<LoadedBehavior, BSTObjectArenaScrapAlloc, LoadedBehavior, 32>(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32> const &, LoadedBehavior const &);
template unsigned int Find<hkRefPtr<hkbBehaviorGraph>, ArrayEqualFunctor<hkRefPtr<hkbBehaviorGraph>, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>>(BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator> const &, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const &, unsigned int, ArrayEqualFunctor<hkRefPtr<hkbBehaviorGraph>, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>> const &);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::ForEach<BShkbUtils::CreateStateArrayFunctor>(BShkbUtils::CreateStateArrayFunctor &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BShkbUtils::CreateStateArrayFunctor>(BShkbUtils::CreateStateArrayFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<short>(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, short &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSFixedString>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSFixedString &) const;
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, hkbNode *const &, hkbNode *const &, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkbNode *const &, hkbNode *const &, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<hkRefPtr<hkbBehaviorGraph>, ArrayEqualFunctor<hkRefPtr<hkbBehaviorGraph>, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>>(BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator> const &, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const &, ArrayEqualFunctor<hkRefPtr<hkbBehaviorGraph>, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>> const &);
template bool IsInArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>>(BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator> const &, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSFixedString const &)>(void (&)(BSFixedString const &, BSFixedString const &), bool);
template hkbStateMachine * hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::LoadCast<hkbStateMachine *>(unsigned __int64);
template void QuickSort<BSBoneLODSetting, ArrayQuickSortFunctor<BSBoneLODSetting>, BSTArrayHeapAllocator>(BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<BSBoneLODSetting> const &);
template void QuickSort<BSBoneLODSetting, BSTArrayHeapAllocator>(BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> &);
template void BSResource::Replicate<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> &, BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, hkbStateMachine *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, int const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkbNode *const &, hkbNode *const &, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkbNode *const &, hkbNode *const &, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned short const &, hkbStateMachine *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, int const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template void hkArrayUtil::constructWithCopy<hkbAnimationBindingWithTriggers *>(hkbAnimationBindingWithTriggers **, int, hkbAnimationBindingWithTriggers *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbStateMachine::ProspectiveTransitionInfo>(hkbStateMachine::ProspectiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbVariableBounds>(hkbVariableBounds *, int, hkTrait::TraitBool<1>);
template hkbAnimationBindingWithTriggers::Trigger const * hkAddByteOffsetConst<hkbAnimationBindingWithTriggers::Trigger>(hkbAnimationBindingWithTriggers::Trigger const *, __int64);
template hkbStateMachine::ProspectiveTransitionInfo * hkAllocateStack<hkbStateMachine::ProspectiveTransitionInfo>(int, char const *);
template void hkDeallocateStack<hkbStateMachine::ProspectiveTransitionInfo>(hkbStateMachine::ProspectiveTransitionInfo *, int);
template BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *&& std::move<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *&>(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *&);
template AnimationGraphData::WeightedClipData && std::move<AnimationGraphData::WeightedClipData &>(AnimationGraphData::WeightedClipData &);
template BSScrapArray<hkRefPtr<hkbBehaviorGraph>>::BSScrapArray(unsigned int);
template BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<LoadedBehavior>::BSTArrayConstIterator(LoadedBehavior const *);
template BSTArrayIterator<LoadedBehavior>::BSTArrayIterator(LoadedBehavior *);
template BSTBTree<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>::BSTDefaultScrapScatterTable(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<hkbNode *, hkbNode *, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>>>::BSTHashMapBase(unsigned int);
template BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableDefaultKVStorage<unsigned short, hkbStateMachine *>::BSTScatterTableDefaultKVStorage(unsigned short const &, hkbStateMachine *const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, int>::BSTScatterTableDefaultKVStorage(BSFixedString const &, int const &);
template BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, hkbStateMachine *const &);
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, int const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, BSFixedString>::BSTScrapHashMap(unsigned int);
template BSTScrapSet<hkbNode *>::BSTScrapSet();
template BSTTuple<hkbStateMachine *, hkbBehaviorGraph *>::BSTTuple(hkbStateMachine *const &, hkbBehaviorGraph *const &);
template BSTTuple<BSFixedString, int>::BSTTuple(BSTTuple<BSFixedString, int> const &);
template BSTTuple<BSFixedString, int>::BSTTuple();
template BSTTuple<BSFixedString, float>::BSTTuple(BSFixedString const &, float const &);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::hkArrayBase();
template hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::hkLocalArray(int);
template hkRefPtr<hkaAnimation>::hkRefPtr(hkRefPtr<hkaAnimation> const &);
template hkRefPtr<hkaAnimation>::hkRefPtr(hkaAnimation *);
template hkRefPtr<hkbBehaviorGraph>::hkRefPtr(hkbBehaviorGraph *);
template hkRefPtr<hkbStringEventPayload>::hkRefPtr();
template BSTScrapSet<hkbNode *>::Entry::Entry(BSTScrapSet<hkbNode *>::Entry const &);
template BSTScrapSet<hkbNode *>::Entry::Entry();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, int> *, BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSResourceAssetLoader::Entry *, BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<LoadedBehavior>::~BSTArrayConstIterator();
template BSTArrayIterator<LoadedBehavior>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>>>::~BSTHashMapBase();
template BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, BSFixedString>::~BSTScrapHashMap();
template BSTTuple<BSFixedString, int>::~BSTTuple();
template hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::~hkArrayBase();
template hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::~hkLocalArray();
template hkRefPtr<hkaAnimation>::~hkRefPtr();
template hkRefPtr<hkbStringEventPayload>::~hkRefPtr();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template void * hkRefPtr<hkbBehaviorGraph>::operator new(unsigned __int64, void *);
template void hkRefPtr<hkbBehaviorGraph>::operator delete(void *, unsigned __int64);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(hkbNode *const &);
template BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> &&);
template void hkEnum<hkbBehaviorGraph::VariableMode, signed char>::operator=(hkbBehaviorGraph::VariableMode);
template void hkRefPtr<hkaSkeletonMapper const>::operator=(hkaSkeletonMapper const *);
template void hkRefPtr<hkbCharacterSetup>::operator=(hkbCharacterSetup *);
template BSTScrapSet<hkbNode *>::Entry const & BSTScrapSet<hkbNode *>::Entry::operator=(BSTScrapSet<hkbNode *>::Entry const &);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(hkbNode *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(hkbStateMachine *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSFixedString const &);
template bool BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<LoadedBehavior>::operator!=(BSTArrayConstIterator<LoadedBehavior> const &) const;
template bool BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator!=(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template bool BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator!=(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> const *);
template bool BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BShkbHkxDB::AnimFileInfo & BSTArray<BShkbHkxDB::AnimFileInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkRefPtr<hkbBehaviorGraph> const & BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSBoneLODTuple const & BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hkbStateMachine::StateInfo *& hkArrayBase<hkbStateMachine::StateInfo *>::operator[](int);
template hkbStateMachine::ActiveTransitionInfo const & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::operator[](int) const;
template hkaAnnotationTrack::Annotation const & hkArrayBase<hkaAnnotationTrack::Annotation>::operator[](int) const;
template hkbStateMachine::ProspectiveTransitionInfo & hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::operator[](int);
template hkbAssetBundleStringData const & hkArrayBase<hkbAssetBundleStringData>::operator[](int) const;
template hkRefPtr<hkaAnimationBinding> & hkArrayBase<hkRefPtr<hkaAnimationBinding>>::operator[](int);
template hkRefPtr<hkaSkeleton> & hkArrayBase<hkRefPtr<hkaSkeleton>>::operator[](int);
template hkbStateMachine::TransitionInfo & hkArrayBase<hkbStateMachine::TransitionInfo>::operator[](int);
template hkbStateMachine::TransitionInfo const & hkArrayBase<hkbStateMachine::TransitionInfo>::operator[](int) const;
template hkaAnnotationTrack & hkArrayBase<hkaAnnotationTrack>::operator[](int);
template hkaAnnotationTrack const & hkArrayBase<hkaAnnotationTrack>::operator[](int) const;
template hkbClipTrigger & hkArrayBase<hkbClipTrigger>::operator[](int);
template struct EmitConversion<hkEnum<hkaAnimation::AnimationType, int>, hkaAnimation::AnimationType>;
template struct EmitConversion<hkEnum<hkbNode::CloneState, signed char>, hkbNode::CloneState>;
template struct EmitConversion<hkEnum<hkbClipGenerator::PlaybackMode, signed char>, hkbClipGenerator::PlaybackMode>;
template struct EmitConversion<hkRefPtr<hkaAnimationBinding const>, hkaAnimationBinding const *>;
template struct EmitConversion<hkRefPtr<hkbStateMachine::TransitionInfoArray>, hkbStateMachine::TransitionInfoArray *>;
template struct EmitConversion<hkRefPtr<hkaSkeleton>, hkaSkeleton *>;
template struct EmitConversion<hkRefPtr<hkbClipTriggerArray>, hkbClipTriggerArray *>;
template struct EmitConversion<hkRefPtr<hkbProjectData>, hkbProjectData *>;
template struct EmitConversion<hkRefPtr<hkbProjectStringData>, hkbProjectStringData *>;
template struct EmitConversion<hkRefPtr<hkbStringEventPayload>, hkbStringEventPayload *>;
template LoadedBehavior * BSTArrayIterator<LoadedBehavior>::operator->() const;
template hkbBehaviorGraph * BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator->() const;
template hkbStateMachine::TransitionInfoArray * hkRefPtr<hkbStateMachine::TransitionInfoArray>::operator->() const;
template hkbCharacterSetup * hkRefPtr<hkbCharacterSetup>::operator->() const;
template hkbClipTriggerArray * hkRefPtr<hkbClipTriggerArray>::operator->() const;
template hkbStringEventPayload * hkRefPtr<hkbStringEventPayload>::operator->() const;
template LoadedBehavior & BSTArrayIterator<LoadedBehavior>::operator*() const;
template BSTTuple<BSFixedString, int> & BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSResourceAssetLoader::Entry & BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<LoadedBehavior> & BSTArrayIterator<LoadedBehavior>::operator++();
template BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<LoadedBehavior, LoadedBehavior>::operator()(LoadedBehavior const &, LoadedBehavior const &) const;
template bool ArrayEqualFunctor<hkRefPtr<hkbBehaviorGraph>, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>>::operator()(hkRefPtr<hkbBehaviorGraph> const &, BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const &) const;
template unsigned int BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::Add(hkbNode *const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, int> const &);
template unsigned int BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Add(LoadedBehavior const &);
template unsigned int BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Add(BShkbUtils::StateMachineActivated const &);
template unsigned int BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Add(AnimationGraphData::WeightedClipData &&);
template bool BSTScrapSet<hkbNode *>::AddElement(hkbNode *const &);
template bool BSTScrapSet<hkbNode *>::AddElementUnique(hkbNode *const &);
template unsigned int BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template BSResourceAssetLoader::Entry * BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Allocate();
template BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template bool BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>::CASUserFlags(unsigned int &, unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, hkbStateMachine *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSFixedString const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, short, BSTDefaultScrapScatterTable<BSFixedString, short>>>::GetAt(BSFixedString const &, short &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>>>::GetAt(BSFixedString const &, BSFixedString &) const;
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, short &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BSFixedString &) const;
template BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>::GetUserFlags(unsigned int &) const;
template BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template hkbStateMachine * hkPointerMapCast<hkbStateMachine *, unsigned __int64>::LoadCast(unsigned __int64);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSFixedString const &);
template char const * BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, int> const * BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSResourceAssetLoader::Entry const * BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template hkbNode *& BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::QFront();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::QSize() const;
template unsigned int BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Reserve();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void BSTScrapSet<hkbNode *>::Entry::Set(hkbNode *const &, hkbNode *const &);
template bool BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::SetAt(unsigned int, BSFlattenedBoneRef const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, hkbStateMachine *, BSTDefaultScatterTable<unsigned short, hkbStateMachine *>>>::SetAt(unsigned short const &, hkbStateMachine *const &);
template bool BSTHashMapBase<BSTHashMapTraits<hkbNode *, hkbNode *, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(hkbNode *const &, hkbNode *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::SetAt(BSFixedString const &, int const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>>>::SetAt(BSFixedString const &, BSFixedString const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<hkbNode *, hkbNode *, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(hkbNode *const &, hkbNode *const &);
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(hkbNode *const &, hkbNode *const &);
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(hkbNode *const &, hkbNode *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned short const &, hkbStateMachine *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSFixedString const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template bool BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned short, hkbStateMachine *>::SetValue(hkbStateMachine *const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, int>::SetValue(int const &);
template void BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>::SetValue(hkbStateMachine *const &);
template void BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>::SetValue(int const &);
template void BSTScrapSet<hkbNode *>::Entry::SetValue(hkbNode *const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSBoneLODSetting, 8>::Swap(BSBoneLODSetting *, BSBoneLODSetting *);
template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbAnimationBindingWithTriggers *>::_pushBack(hkMemoryAllocator &, hkbAnimationBindingWithTriggers *const &);
template BSTArrayIterator<LoadedBehavior> BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::begin();
template hkbNodeInfo *const * hkArrayBase<hkbNodeInfo *>::begin() const;
template hkStringPtr * hkArrayBase<hkStringPtr>::begin();
template hkStringPtr const * hkArrayBase<hkStringPtr>::begin() const;
template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::clear();
template void hkArrayBase<hkbVariableBounds>::clear();
template void hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<LoadedBehavior> BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::end();
template hkbNodeInfo *const * hkArrayBase<hkbNodeInfo *>::end() const;
template short hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags, short>::get(short) const;
template short hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags, short>::get() const;
template hkResult hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::get(int, hkArray<int, hkContainerHeapAllocator> **) const;
template struct Emit<const hkArray<hkbNodeInfo *, hkContainerHeapAllocator> & (hkbBehaviorGraph::*)() const, &hkbBehaviorGraph::getActiveNodes>;
template int hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::getCapacity() const;
template int hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::getCapacity() const;
template struct Emit<hkbGenerator * (hkbStateMachine::StateInfo::*)() const, &hkbStateMachine::StateInfo::getGenerator>;
template struct Emit<int (hkbStateMachine::StateInfo::*)() const, &hkbStateMachine::StateInfo::getNumTransitions>;
template int hkArrayBase<hkbAnimationBindingWithTriggers *>::getSize() const;
template int hkArrayBase<hkaAnnotationTrack::Annotation>::getSize() const;
template int hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::getSize() const;
template int hkArrayBase<hkbAssetBundleStringData>::getSize() const;
template int hkArrayBase<hkRefPtr<hkaAnimationBinding>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkaSkeleton>>::getSize() const;
template int hkArrayBase<hkbStateMachine::TransitionInfo>::getSize() const;
template int hkArrayBase<hkaAnnotationTrack>::getSize() const;
template int hkArrayBase<hkbClipTrigger>::getSize() const;
template struct Emit<hkbStateMachine::TransitionInfo & (hkbStateMachine::StateInfo::*)(int) const, &hkbStateMachine::StateInfo::getTransitionInfo>;
template struct Emit<hkbStateMachine::TransitionInfoArray * (hkbStateMachine::StateInfo::*)() const, &hkbStateMachine::StateInfo::getTransitions>;
template struct Emit<hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator> * (hkbStateMachine::*)() const, &hkbStateMachine::getTransitionsFromAnyState>;
template hkbStateMachine * hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::getWithDefault(unsigned short, hkbStateMachine *) const;
template short hkPointerMap<int, short, hkContainerHeapAllocator>::getWithDefault(int, short) const;
template hkBool hkArrayBase<hkbAssetBundleStringData>::isEmpty() const;
template void hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::pushBack(hkbAnimationBindingWithTriggers *const &);
template void hkRefPtr<hkbStringEventPayload>::setAndDontIncrementRefCount(hkbStringEventPayload *);
template hkaAnimationBinding const * hkRefPtr<hkaAnimationBinding const>::val() const;
template hkbStateMachine::TransitionInfoArray * hkRefPtr<hkbStateMachine::TransitionInfoArray>::val() const;
template hkaSkeleton * hkRefPtr<hkaSkeleton>::val() const;
template hkbClipTriggerArray * hkRefPtr<hkbClipTriggerArray>::val() const;
template hkbProjectData * hkRefPtr<hkbProjectData>::val() const;
template hkbProjectStringData * hkRefPtr<hkbProjectStringData>::val() const;
template hkbStringEventPayload * hkRefPtr<hkbStringEventPayload>::val() const;
template hkBool hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::wasReallocated() const;

#ifdef BETAVERSION
template void BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::ConstructItems<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &>(unsigned int, unsigned int, BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template BSBoneLODExtraData * NiAssertCastHelper<BSBoneLODExtraData, NiExtraData>(NiExtraData *);
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template hkArray<hkbNode *, hkContainerTempAllocator>::hkArray();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BShkbUtils::StateMachineActivated *, BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template hkArray<hkbNode *, hkContainerTempAllocator>::~hkArray();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template void hkRefPtr<hkaSkeleton const>::operator=(hkaSkeleton const *);
template bool BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSBoneLODSetting & BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::operator[](unsigned int);
template LoadedBehavior const & BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template BSFlattenedBoneRef const & BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template LoadedBehavior * BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template hkbBehaviorGraph & BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator*() const;
template BShkbUtils::StateMachineActivated & BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::Add(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template unsigned int BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Add(NiAVObject *&&);
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &) const;
template int const & BSTArray<int, BSScrapArrayAllocator>::GetFirst() const;
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BShkbUtils::StateMachineActivated const * BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, hkbStateMachine *, BSTDefaultScatterTable<unsigned short, hkbStateMachine *>>>::QContainsKey(unsigned short const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::QContainsKey(BSFixedString const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned short const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BSFixedString const &) const;
template bool BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template hkResult hkArrayBase<hkbNode *>::_reserve(hkMemoryAllocator &, int);
template BSTArrayIterator<LoadedBehavior> BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::begin();
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::begin() const;
template hkbNode ** hkArrayBase<hkbNode *>::begin();
template void hkArray<hkbNode *, hkContainerTempAllocator>::clearAndDeallocate();
template BSTArrayIterator<LoadedBehavior> BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::end();
template BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>::end() const;
template hkbNode ** hkArrayBase<hkbNode *>::end();
template hkResult hkArray<hkbNode *, hkContainerTempAllocator>::reserve(int);
template void hkRefPtr<hkbSymbolIdMap>::setAndDontIncrementRefCount(hkbSymbolIdMap *);
#endif
