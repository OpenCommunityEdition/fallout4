// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureHeadtrack.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITargetContext;
class __declspec(dllexport) AITimeStamp;
class __declspec(dllexport) IPackageDataTypeCheck;
class __declspec(dllexport) IProcedure;
class __declspec(dllexport) BGSObjectInstance;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) NiRefObject;
class __declspec(dllexport) BGSProcedureCleanUpContext;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSScrapArrayAllocator;
class __declspec(dllexport) BSTArrayHeapAllocator;
class __declspec(dllexport) EquippedItem;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) IAITarget;
#ifdef BETAVERSION
class __declspec(dllexport) NiColorA;
#endif

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

template float BSAbs<float>(float);
template IAITarget * BSBetaDyncast<IAITarget *, IPackageData *>(IPackageData *);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::ConstructItems<EquippedItem const &>(unsigned int, unsigned int, EquippedItem const &);
template void BSTArray<EquippedWeapon, BSScrapArrayAllocator>::ConstructItems<EquippedWeapon const &>(unsigned int, unsigned int, EquippedWeapon const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::GetAt<IBSTCreator<IProcedure> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<IProcedure> const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::KillTable<void (BSFixedString const &, IBSTCreator<IProcedure> const *const &)>(void (&)(BSFixedString const &, IBSTCreator<IProcedure> const *const &), bool);
template BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::BSTArrayAllocatorFunctor(BSScrapArrayAllocator *);
template BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>::BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>();
template BSTHashMap<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>();
template BSTScatterTable<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator, 256>::BSTScatterTable<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator, 256>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>(BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>>::BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>>();
template BSTStaticHashMap<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>();
template NiPointer<EquippedItemData>::NiPointer(NiPointer<EquippedItemData> const &);
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>::ScatterTableType();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>, 64>::StreamRequest::StreamRequest();
template BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::~BSTArrayAllocatorFunctor();
template BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>::~BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>();
template BSTHashMap<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>();
template BSTScatterTable<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator, 256>::~BSTScatterTable<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator, 256>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::~BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>>::~BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>>();
template BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTStaticHashMap<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>();
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>::~Entry();
template IBSTCreator<IProcedure>::~IBSTCreator();
template NiPointer<EquippedItemData>::~NiPointer();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>::~ScatterTableType();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>, 64>::StreamRequest::~StreamRequest();
template EquippedItemData * NiPointer<EquippedItemData>::Acquire(EquippedItemData *);
template unsigned int BSTArray<EquippedItem, BSScrapArrayAllocator>::Add(EquippedItem const &);
template unsigned int BSTArray<EquippedWeapon, BSScrapArrayAllocator>::Add(EquippedWeapon const &);
template unsigned int BSTArray<EquippedItem, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<EquippedWeapon, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>, 256>::Allocate(unsigned int) const;
template IProcedure * BSTCreateFactoryManager<BSFixedString, IProcedure, 256>::Create(BSFixedString const &);
template void BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::Deallocate() const;
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>, 256>::Deallocate(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> *) const;
template void BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Destroy(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::DestructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>::GetAt(BSFixedString const &, IBSTCreator<IProcedure> const *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::GetAtImpl(BSFixedString const &, IBSTCreator<IProcedure> const *&) const;
template IBSTCreator<IProcedure> const * BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::NoOpFunctor(BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template void BSResource::EntryQueue<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>>::Push(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void BSResource::EntryBucketQueue<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, 2>::PushAbsolute(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *, unsigned int);
template BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>>::QInstance();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::QTerminatorAddr();
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::QTombstone();
template bool BGSNamedPackageData<IPackageData>::QUserFlag() const;
template IBSTCreator<IProcedure> const *const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::QValue() const;
template IBSTCreator<IProcedure> const *const & BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<IProcedure> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<TBO_InstanceData>::Release(TBO_InstanceData *);
template void NiPointer<EquippedItemData>::Release(EquippedItemData *);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::ReleaseEntry(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::ReleaseWriteCtrl();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedure> const *>>>::SetAt(BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::SetAtImpl(BSFixedString const &, IBSTCreator<IProcedure> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedure> const *, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>>, 256>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IProcedure> const *>::SetValue(IBSTCreator<IProcedure> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure> const *, BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<IProcedure> const *const &);
