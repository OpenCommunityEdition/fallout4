// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureHeadtrack.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITargetContext;
class __declspec(dllexport) AITimeStamp;
class __declspec(dllexport) BGSProcedureBase;
class __declspec(dllexport) BGSProcedureHeadtrack;
class __declspec(dllexport) IPackageDataTypeCheck;
class __declspec(dllexport) IProcedure;
class __declspec(dllexport) IProcedureTreeExecState;
class __declspec(dllexport) BGSObjectInstance;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) NiRefObject;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSProcedureCleanUpContext;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSScrapArrayAllocator;
class __declspec(dllexport) BSTArrayHeapAllocator;
class __declspec(dllexport) BGSPackageDataBool;
class __declspec(dllexport) EquippedItem;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) IAITarget;
#ifdef BETAVERSION
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) BGSProcedureTreeDebugInfoContext;
#endif

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureheadtrack.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/packagetarget.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template float BSAbs<float>(float);
template BGSPackageDataBool * BSBetaDyncast<BGSPackageDataBool *, IPackageData *>(IPackageData *);
template BGSPackageDataFloat * BSBetaDyncast<BGSPackageDataFloat *, IPackageData *>(IPackageData *);
template IAITarget * BSBetaDyncast<IAITarget *, IPackageData *>(IPackageData *);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::ConstructItems<EquippedItem const &>(unsigned int, unsigned int, EquippedItem const &);
template void BSTArray<EquippedWeapon, BSScrapArrayAllocator>::ConstructItems<EquippedWeapon const &>(unsigned int, unsigned int, EquippedWeapon const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAt<IBSTCreator<IProcedure> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<IProcedure> const *&) const;
template bool BGSProcedureBase::GetParam<BGSPackageDataBool, bool>(BGSProcessContext &, unsigned int, bool) const;
template float BGSProcedureBase::GetParam<BGSPackageDataFloat, float>(BGSProcessContext &, unsigned int, float) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::KillTable<void (BSFixedString const &, IBSTCreator<IProcedure> const *const &)>(void (&)(BSFixedString const &, IBSTCreator<IProcedure> const *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, IBSTCreator<IProcedure> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor>(BSFixedString const &, IBSTCreator<IProcedure> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor &);
template BSResource::EntryCacheTryReleaseResult BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::TryRelease<bool (BSResource::ID const &, LipSynchAnim *const &)>(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *, bool (&)(BSResource::ID const &, LipSynchAnim *const &), bool);
template AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool>::BGSPackageDataTypeCheck();
template BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat>::BGSPackageDataTypeCheck();
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef>::BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::BGSProcedureTyped();
template BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::BSTArrayAllocatorFunctor(BSScrapArrayAllocator *);
template BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::BSTDerivedCreator();
template BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>::BSTHashMapBase();
template BSTScatterTable<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator, 256>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTStaticHashMap<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template IBSTCreator<IProcedure>::IBSTCreator();
template NiPointer<EquippedItemData>::NiPointer(NiPointer<EquippedItemData> const &);
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>::ScatterTableType();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>, 64>::StreamRequest::StreamRequest();
template AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool>::~BGSPackageDataTypeCheck();
template BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat>::~BGSPackageDataTypeCheck();
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef>::~BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::~BGSProcedureTyped();
template BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::~BSTArrayAllocatorFunctor();
template BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::~BSTDerivedCreator();
template BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTHashMap<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>::~BSTHashMapBase();
template BSTScatterTable<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator, 256>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTStaticHashMap<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>::~Entry();
template IBSTCreator<IProcedure>::~IBSTCreator();
template NiPointer<EquippedItemData>::~NiPointer();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>::~ScatterTableType();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>, 64>::StreamRequest::~StreamRequest();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<IProcedure> const *const &);
template EquippedItemData * NiPointer<EquippedItemData>::Acquire(EquippedItemData *);
template unsigned int BSTArray<EquippedItem, BSScrapArrayAllocator>::Add(EquippedItem const &);
template unsigned int BSTArray<EquippedWeapon, BSScrapArrayAllocator>::Add(EquippedWeapon const &);
template unsigned int BSTArray<EquippedItem, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<EquippedWeapon, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>, 256>::Allocate(unsigned int) const;
template struct Emit<unsigned int (*)(), &BSGetCurrentThreadID>;
template struct Emit<void (*)(void *, unsigned __int64, const void *, unsigned __int64), &BSmemcpy>;
template void BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template IProcedure * BSTCreateFactoryManager<BSFixedString, IProcedure, 256>::Create(BSFixedString const &);
template IProcedure * BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Create() const;
template void BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::Deallocate() const;
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>, 256>::Deallocate(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Destroy(IProcedure const *) const;
template void BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Destroy(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::DestructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>::GetAt(BSFixedString const &, IBSTCreator<IProcedure> const *&) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAtImpl(BSFixedString const &, IBSTCreator<IProcedure> const *&) const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool>::GetDefaultTypeName() const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat>::GetDefaultTypeName() const;
template BSFixedString const & BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef>::GetDefaultTypeName() const;
template IBSTCreator<IProcedure> const * BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::GetParamRequired(unsigned int) const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool>::GetTypeName() const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat>::GetTypeName() const;
template BSFixedString const & BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef>::GetTypeName() const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpFunctor(BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template void BSResource::EntryQueue<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>>::Push(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void BSResource::EntryBucketQueue<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, 2>::PushAbsolute(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *, unsigned int);
template float BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::QData() const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, ::BSTSingletonImplicit>>::QInstance();
template BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> const * BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool>::QInstanceS();
template BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> const * BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat>::QInstanceS();
template BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> const * BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef>::QInstanceS();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::QTerminatorAddr();
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::QTombstone();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::QTypeS();
template BSFixedString const & BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::QTypeS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QTypeS();
template bool BGSNamedPackageData<IPackageData>::QUserFlag() const;
template IBSTCreator<IProcedure> const *const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::QValue() const;
template IBSTCreator<IProcedure> const *const & BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<float (*)(float, float), &RandomFloat>;
template bool BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, ::BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<IProcedure> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<TBO_InstanceData>::Release(TBO_InstanceData *);
template void NiPointer<EquippedItemData>::Release(EquippedItemData *);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::ReleaseEntry(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::ReleaseWriteCtrl();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>::SetAt(BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetAtImpl(BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template void NiTFlags<unsigned int, Actor>::SetBit(bool, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::SetValue(IBSTCreator<IProcedure> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<IProcedure> const *const &);
template struct Emit<float (*)(float), &abs>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSProcedureBase::ParameterArray(); }
void EmitCall2(BSTArrayBase::IAllocatorFunctor *p) { p->BSTArrayBase::IAllocatorFunctor::~IAllocatorFunctor(); }
#pragma inline_depth()
