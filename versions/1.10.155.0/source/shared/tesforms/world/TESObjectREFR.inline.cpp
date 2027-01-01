// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstoptional.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsvaluenode.h"
#include "bspathfinding/bsdynamicnavmesh.h"
#include "bspathfinding/istaticavoidnodemanager.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actordef.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/refrinteraction.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/nimain/nitset.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/modelloader.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/havok/havokstream.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/world/tesobjectcell.h"
#ifdef BETAVERSION
#include <functional>
#include <xmemory0>
#include <xtr1common>
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BGSObjectInstance::operator!=<TESObjectARMO>(TESObjectARMO *) const;
template BGSObjectInstance::operator TESForm const *() const;
template BGSObjectInstance::operator TESObject *() const;
template BGSObjectInstance::operator TESObjectARMO *() const;
template unsigned int AddUnique<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>(BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>> &, TBO_InstanceData *const &);
template unsigned int AddUnique<TESForm *, BSScrapArrayAllocator>(BSTArray<TESForm *, BSScrapArrayAllocator> &, TESForm *const &);
template unsigned int AddUnique<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int AddUnique<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> &, NiPointer<NiAVObject> const &);
template TESObjectACTI * BSBetaDyncast<TESObjectACTI *, TESBoundObject *>(TESBoundObject *);
template unsigned int BSCRC32::CRC<unsigned short>(unsigned short const &, unsigned int);
template unsigned int BSCRC32::CRC<unsigned short>(unsigned short const &, unsigned int, BSIntToType<2>);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<InventoryInterface::CountChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<InventoryInterface::CountChangedEvent> *const &);
template void BSTArray<NiAVObject *, BSScrapArrayAllocator>::ConstructItems<NiAVObject *const &>(unsigned int, unsigned int, NiAVObject *const &);
template void BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::ConstructItems<TBO_InstanceData *const &>(unsigned int, unsigned int, TBO_InstanceData *const &);
template void BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTEventSink<InventoryInterface::CountChangedEvent> *, ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::CountChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::CountChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &);
template unsigned int Find<TBO_InstanceData *, ArrayEqualFunctor<TBO_InstanceData *, TBO_InstanceData *>, BSTSmallArrayHeapAllocator<512>, TBO_InstanceData *>(BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>> const &, TBO_InstanceData *const &, unsigned int, ArrayEqualFunctor<TBO_InstanceData *, TBO_InstanceData *> const &);
template unsigned int Find<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>, TBO_InstanceData *>(BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>> const &, TBO_InstanceData *const &);
template unsigned int Find<TESForm *, BSScrapArrayAllocator, TESForm *>(BSTArray<TESForm *, BSScrapArrayAllocator> const &, TESForm *const &);
template unsigned int Find<EquipSlotData, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const *>, BSTArrayHeapAllocator, BGSEquipSlot const *>(BSTArray<EquipSlotData, BSTArrayHeapAllocator> const &, BGSEquipSlot const *const &, unsigned int, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const *> const &);
template unsigned int Find<EquipSlotData, BSTArrayHeapAllocator, BGSEquipSlot const *>(BSTArray<EquipSlotData, BSTArrayHeapAllocator> const &, BGSEquipSlot const *const &);
template unsigned int Find<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<NiPointer<NiAVObject>, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>>, BSTObjectArenaScrapAlloc, NiPointer<NiAVObject>, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> const &, NiPointer<NiAVObject> const &, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>> const &);
template unsigned int Find<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, NiPointer<NiAVObject>, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> const &, NiPointer<NiAVObject> const &);
template BSContainer::ForEachResult BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::ForEach<HeadPart::HideHeadPartFunctor>(HeadPart::HideHeadPartFunctor const &);
template void BGSHeadPart::ForEachExtraHeadPart<HeadPart::HideHeadPartFunctor>(HeadPart::HideHeadPartFunctor const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSScene *>(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESTopic const *const &, BGSScene *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &, bool &) const;
template bool IsInArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::CountChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::CountChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &);
template bool IsInObjectArena<NiPointer<NiAVObject>, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>>, BSTObjectArenaScrapAlloc, NiPointer<NiAVObject>, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> const &, NiPointer<NiAVObject> const &, ArrayEqualFunctor<NiPointer<NiAVObject>, NiPointer<NiAVObject>> const &);
template bool IsInObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, NiPointer<NiAVObject>, 32>(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> const &, NiPointer<NiAVObject> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned short const &, bool const &)>(void (&)(unsigned short const &, bool const &), bool);
template void BGSSaveGameBuffer::SaveSimpleData<NiQuaternion>(NiQuaternion);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned short const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bhkNPCollisionObject *&& std::move<bhkNPCollisionObject *&>(bhkNPCollisionObject *&);
template BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> && std::move<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> &>(BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> &);
template BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> && std::move<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> &>(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> &);
template NiPointer<bhkNPCollisionObjectBase> && std::move<NiPointer<bhkNPCollisionObjectBase> &>(NiPointer<bhkNPCollisionObjectBase> &);
template BSScrapArray<NiAVObject *>::BSScrapArray();
template BSScrapArray<TESBoundObject *>::BSScrapArray();
template BSScrapArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray(unsigned int);
template BSStaticStringT<256>::BSStaticStringT();
template BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<DECAL_CREATION_DATA *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiAVObject *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::BSTArray();
template BSTArray<TESBoundObject *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<512> *);
template BSTArrayConstIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<InventoryInterface::CountChangedEvent> *const *);
template BSTArrayConstIterator<BGSHeadPart *>::BSTArrayConstIterator(BGSHeadPart *const *);
template BSTArrayConstIterator<TBO_InstanceData *>::BSTArrayConstIterator(TBO_InstanceData *const *);
template BSTArrayConstIterator<TESBoundObject *>::BSTArrayConstIterator(TESBoundObject *const *);
template BSTArrayConstIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::BSTArrayConstIterator(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> const *);
template BSTArrayConstIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::BSTArrayIterator(BSTEventSink<InventoryInterface::CountChangedEvent> **);
template BSTArrayIterator<BGSHeadPart *>::BSTArrayIterator(BGSHeadPart **);
template BSTArrayIterator<TBO_InstanceData *>::BSTArrayIterator(TBO_InstanceData **);
template BSTArrayIterator<TESBoundObject *>::BSTArrayIterator(TESBoundObject **);
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::BSTArrayIterator(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> *);
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTDefaultScatterTable<unsigned short, bool>::BSTDefaultScatterTable();
template BSTHashMap<unsigned short, bool, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, bool, BSTDefaultScatterTable<unsigned short, bool>>>::BSTHashMapBase();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<unsigned short>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned short, bool>::BSTScatterTableDefaultKVStorage(unsigned short const &, bool const &);
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, bool const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmallArray<TBO_InstanceData *, 64>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<512>::BSTSmallArrayHeapAllocator();
template BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>::BSTTuple(BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> &&);
template BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>::BSTTuple(bhkNPCollisionObject *const &, bhkNPCollisionObject *const &);
template BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>::BSTTuple(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> &&);
template BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>::BSTTuple(NiPointer<bhkNPCollisionObjectBase> const &, unsigned int const &);
template FixedLengthMemoryManagementPol<char, 256>::FixedLengthMemoryManagementPol();
template NiPointer<bhkNPCollisionObjectBase>::NiPointer(NiPointer<bhkNPCollisionObjectBase> const &);
template NiPointer<bhkNPCollisionObjectBase>::NiPointer(bhkNPCollisionObjectBase *);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArray<NiAVObject *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::~BSTArray();
template BSTArray<TESBoundObject *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSHeadPart *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TBO_InstanceData *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESBoundObject *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSHeadPart *>::~BSTArrayIterator();
template BSTArrayIterator<TBO_InstanceData *>::~BSTArrayIterator();
template BSTArrayIterator<TESBoundObject *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned short, bool>::~BSTDefaultScatterTable();
template BSTEventSink<BGSInventoryListEvent::Event>::~BSTEventSink();
template BSTHashMap<unsigned short, bool, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, bool, BSTDefaultScatterTable<unsigned short, bool>>>::~BSTHashMapBase();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<unsigned short>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template FixedLengthMemoryManagementPol<char, 256>::~FixedLengthMemoryManagementPol();
template NiPointer<NiLight> & NiPointer<NiLight>::operator=(NiLight *);
template BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> const &);
template void hkEnum<hknpMaterial::TriggerType, unsigned char>::operator=(hknpMaterial::TriggerType);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template bool NiPointer<BSMultiBound>::operator==(BSMultiBound *) const;
template bool BSTArrayConstIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSHeadPart *>::operator!=(BSTArrayConstIterator<BGSHeadPart *> const &) const;
template bool BSTArrayConstIterator<TBO_InstanceData *>::operator!=(BSTArrayConstIterator<TBO_InstanceData *> const &) const;
template bool BSTArrayConstIterator<TESBoundObject *>::operator!=(BSTArrayConstIterator<TESBoundObject *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator!=(RefrInteraction const *) const;
template bool BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator!=(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> const *);
template unsigned int & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int);
template BSTEventSink<InventoryInterface::CountChangedEvent> *const & BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiAVObject *& BSTArray<NiAVObject *, BSScrapArrayAllocator>::operator[](unsigned int);
template TBO_InstanceData *const & BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::operator[](unsigned int) const;
template BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> & BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTEventSink<InventoryInterface::CountChangedEvent> *>::operator()(BSTEventSink<InventoryInterface::CountChangedEvent> *const &, BSTEventSink<InventoryInterface::CountChangedEvent> *const &) const;
template bool ArrayEqualFunctor<TBO_InstanceData *, TBO_InstanceData *>::operator()(TBO_InstanceData *const &, TBO_InstanceData *const &) const;
template bool ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const *>::operator()(EquipSlotData const &, BGSEquipSlot const *const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bhkNPCollisionObjectBase * NiPointer<bhkNPCollisionObjectBase>::Acquire(bhkNPCollisionObjectBase *);
template unsigned int BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<InventoryInterface::CountChangedEvent> *const &);
template unsigned int BSTArray<NiAVObject *, BSScrapArrayAllocator>::Add(NiAVObject *const &);
template unsigned int BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::Add(TBO_InstanceData *const &);
template unsigned int BSTArray<TESBoundObject *, BSScrapArrayAllocator>::Add(TESBoundObject *&&);
template unsigned int BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::Add(BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *> &&);
template unsigned int BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> &&);
template unsigned int BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Add(bhkNPCollisionObject *&&);
template unsigned int BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Add(HavokBodySaveLoad const &);
template unsigned int BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiAVObject *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::AddUninitialized();
template unsigned int BSTArray<TESBoundObject *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<512>::Allocate(unsigned int, unsigned int);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 256>::Allocate(unsigned __int64, char *&);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiAVObject *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::Clear(bool);
template void BSTArray<TESBoundObject *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, bool const &);
template void BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<512>::Deallocate();
template void FixedLengthMemoryManagementPol<char, 256>::Deallocate(char *&);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::DeleteItem(NiTListItem<BSPortal *> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiAVObject *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESBoundObject *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::FindPos(BSPortal *const &, void *) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, bool, BSTDefaultScatterTable<unsigned short, bool>>>::GetAt(unsigned short const &, bool &) const;
template bool BSTHashMapBase<BSTHashMapTraits<TESTopic const *, BGSScene *, BSTDefaultScatterTable<TESTopic const *, BGSScene *>>>::GetAt(TESTopic const *const &, BGSScene *&) const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &) const;
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESTopic const *const &) const;
template NiControllerSequence *& NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *>>::GetAt(unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned short const &, bool &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESTopic const *const &, BGSScene *&) const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetSaveGameSaving>;
template unsigned int NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *>>::GetSize() const;
template unsigned int BSTScatterTableDefaultHashPolicy<unsigned short>::Hash(unsigned short const &) const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESTopic const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESTopic const *, BGSScene *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::Init();
template bool BSTArray<BSTTuple<bhkNPCollisionObject *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned short const &, bool const &);
template void BSTEventSource<InventoryInterface::CountChangedEvent>::Notify(InventoryInterface::CountChangedEvent const &);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<512>::QAllocSize() const;
template void const * BSTOptional<COMMAND_TYPE>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<512>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<512>::QBuffer() const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<ModelLoader, BSTSingletonSDMOpStaticBuffer<ModelLoader>>>::QInitialized();
template IStaticAvoidNodeManager & BSTSingletonExplicit<IStaticAvoidNodeManager>::QInstance();
template ActorEquipManager & BSTSingletonSDM<ActorEquipManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ActorEquipManager & BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::QInstance();
template TESObjectARMO::InstanceData const * BGSObjectInstanceT<TESObjectARMO>::QInstanceData() const;
template ActorEquipManager *& BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::QInstancePtr();
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, bool>::QKey() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template struct Emit<bool (BGSInventoryList::CanUnequipObjectFunctor::*)() const, &BGSInventoryList::CanUnequipObjectFunctor::QOK>;
template unsigned int BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template char const * BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::QString() const;
template BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template COMMAND_TYPE const & BSTOptional<COMMAND_TYPE>::QValue() const;
template bool const & BSTScatterTableDefaultKVStorage<unsigned short, bool>::QValue() const;
template bool const & BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template IStaticAvoidNodeManager *& BSTSingletonExplicit<IStaticAvoidNodeManager>::QinstancePtr();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<512>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BGSInventoryListEvent::Event>::RegisterSink(BSTEventSink<BGSInventoryListEvent::Event> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<ExtraDataList const>::Release(ExtraDataList const *);
template void BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSPortal * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::RemoveHead();
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template BSPortal * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::RemovePos(void *&);
template BSPortal * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::RemoveTail();
template void * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Reserve();
template int BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::SetAllocSize(unsigned int);
template bool BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, bool, BSTDefaultScatterTable<unsigned short, bool>>>::SetAt(unsigned short const &, bool const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned short const &, bool const &);
template void NiTFlags<unsigned char, BSValueNode>::SetBit(bool, unsigned char);
template void BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned short, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<unsigned short, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
template void BSTEventSource<BGSInventoryListEvent::Event>::UnregisterSink(BSTEventSink<BGSInventoryListEvent::Event> *);
template int BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *> BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TBO_InstanceData *> BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::begin();
template BSTArrayIterator<TESBoundObject *> BSTArray<TESBoundObject *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<TESBoundObject *> BSTArray<TESBoundObject *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>> BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<CALCED_OBJECT> BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTEventSink<InventoryInterface::CountChangedEvent> *> BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<TBO_InstanceData *> BSTArray<TBO_InstanceData *, BSTSmallArrayHeapAllocator<512>>::end();
template BSTArrayIterator<TESBoundObject *> BSTArray<TESBoundObject *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<TESBoundObject *> BSTArray<TESBoundObject *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>> BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<CALCED_OBJECT> BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end();
template void hkFlags<void, int>::orWith(int);

#ifdef BETAVERSION
template short BSLimit<short>(short, short, short);
template TESForm *&& std::forward<TESForm *>(TESForm *&);
template std::allocator<std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::_Func_base<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<TESForm * ()>::~function();
template std::function<void (TESForm *)>::~function();
template void std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(TESForm *) const;
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template bool BSTOptional<COMMAND_TYPE>::QHasValue() const;
template bool std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<void, TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
#endif
