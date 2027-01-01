// The inline functions and templates of headers that the original's compiler wrote out for PowerArmor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) IMovementState;
class __declspec(dllexport) LoadedReferenceMap;
class __declspec(dllexport) PlayerRegionState;
class __declspec(dllexport) TESHitEvent;
namespace BSConnectPoint { class __declspec(dllexport) ChildOrigin; }
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) InventoryUpdateData;

#include <limits>
#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/powerarmor.h"
#include "game/ai/powerarmor.local.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::Add<BGSMod::Attachment::Mod *>(BGSMod::Attachment::Mod *);
template unsigned int BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Add<TESBoundObject *, BGSInventoryItem::Stack const &>(TESBoundObject *, BGSInventoryItem::Stack const &);
template unsigned int BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::Add<TESObjectARMO *, unsigned int>(TESObjectARMO *, unsigned int);
template unsigned int AddUnique<NiAVObject *, BSScrapArrayAllocator>(BSTArray<NiAVObject *, BSScrapArrayAllocator> &, NiAVObject *const &);
template TESObjectARMO::InstanceData const * BSBetaDyncast<TESObjectARMO::InstanceData const *, TBO_InstanceData *>(TBO_InstanceData *);
template void BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::ConstructItems<TESObjectARMO *const &>(unsigned int, unsigned int, TESObjectARMO *const &);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ConstructItems<BGSInventoryItem const &>(unsigned int, unsigned int, BGSInventoryItem const &);
template void BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::ConstructItems<BGSMod::Attachment::Mod *>(unsigned int, unsigned int, BGSMod::Attachment::Mod *);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *, BGSInventoryItem::Stack const &>(unsigned int, unsigned int, TESBoundObject *, BGSInventoryItem::Stack const &);
template void BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<TESObjectARMO *, unsigned int>(unsigned int, unsigned int, TESObjectARMO *, unsigned int);
template unsigned int Find<NiAVObject *, ArrayEqualFunctor<NiAVObject *, NiAVObject *>, BSScrapArrayAllocator, NiAVObject *>(BSTArray<NiAVObject *, BSScrapArrayAllocator> const &, NiAVObject *const &, unsigned int, ArrayEqualFunctor<NiAVObject *, NiAVObject *> const &);
template unsigned int Find<NiAVObject *, BSScrapArrayAllocator, NiAVObject *>(BSTArray<NiAVObject *, BSScrapArrayAllocator> const &, NiAVObject *const &);
template BSContainer::ForEachResult BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::ForEach<QueueAddonsFunctor>(QueueAddonsFunctor &) const;
template void TESObjectREFR::ForEachEquippedItem<FindPowerArmorUnwearablesConditionFunctor>(FindPowerArmorUnwearablesConditionFunctor &) const;
template void BGSOutfit::ForEachItem<PowerArmor::CheckOutfitKeywordFunctor>(PowerArmor::CheckOutfitKeywordFunctor &);
template BGSMod::Attachment::Mod const *&& std::move<BGSMod::Attachment::Mod const *&>(BGSMod::Attachment::Mod const *&);
template BSScrapArray<float>::BSScrapArray();
template BSScrapArray<TESForm *>::BSScrapArray(unsigned int);
template BSScrapArray<TESObjectARMO *>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<TESObjectARMO *, unsigned int>>::BSScrapArray(unsigned int);
template BSTArray<float, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESForm *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<TESObjectARMO *>::BSTArrayConstIterator(TESObjectARMO *const *);
template BSTArrayConstIterator<BSTTuple<TESObjectARMO *, unsigned int>>::BSTArrayConstIterator(BSTTuple<TESObjectARMO *, unsigned int> const *);
template BSTArrayConstIterator<Explosion::ExplodedLimb>::BSTArrayConstIterator(Explosion::ExplodedLimb const *);
template BSTArrayIterator<TESObjectARMO *>::BSTArrayIterator(TESObjectARMO **);
template BSTArrayIterator<BSTTuple<TESObjectARMO *, unsigned int>>::BSTArrayIterator(BSTTuple<TESObjectARMO *, unsigned int> *);
template BSTTuple<TESObjectARMO *, unsigned int>::BSTTuple(TESObjectARMO *const &, unsigned int const &);
template BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<TESObjectARMO *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<TESObjectARMO *, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<Explosion::ExplodedLimb>::~BSTArrayConstIterator();
template BSTArrayIterator<TESObjectARMO *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<TESObjectARMO *, unsigned int>>::~BSTArrayIterator();
template BSTEventSink<TESTriggerEnterEvent>::~BSTEventSink();
template BSTEventSink<TESTriggerLeaveEvent>::~BSTEventSink();
template BSTEventSink<TESHitEvent>::~BSTEventSink();
template bool BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::operator==(ExtraDataList const *) const;
template bool BSTArrayConstIterator<TESObjectARMO *>::operator!=(BSTArrayConstIterator<TESObjectARMO *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESObjectARMO *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<TESObjectARMO *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<Explosion::ExplodedLimb>::operator!=(BSTArrayConstIterator<Explosion::ExplodedLimb> const &) const;
template bool BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::operator!=(ExtraDataList const *) const;
template bool NiPointer<QueuedFile>::operator!=(QueuedFile *) const;
template NiAVObject *const & BSTArray<NiAVObject *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template ExtraDataList const * BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template Explosion::ExplodedLimb const & BSTArrayConstIterator<Explosion::ExplodedLimb>::operator*() const;
template TESObjectARMO *& BSTArrayIterator<TESObjectARMO *>::operator*() const;
template BSTTuple<TESObjectARMO *, unsigned int> & BSTArrayIterator<BSTTuple<TESObjectARMO *, unsigned int>>::operator*() const;
template QueuedFile & NiPointer<QueuedFile>::operator*() const;
template BSTArrayConstIterator<Explosion::ExplodedLimb> & BSTArrayConstIterator<Explosion::ExplodedLimb>::operator++();
template BSTArrayIterator<TESObjectARMO *> & BSTArrayIterator<TESObjectARMO *>::operator++();
template BSTArrayIterator<BSTTuple<TESObjectARMO *, unsigned int>> & BSTArrayIterator<BSTTuple<TESObjectARMO *, unsigned int>>::operator++();
template bool ArrayEqualFunctor<NiAVObject *, NiAVObject *>::operator()(NiAVObject *const &, NiAVObject *const &) const;
template unsigned int BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::Add(TESObjectARMO *const &);
template unsigned int BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::Add(BGSMod::Attachment::Mod const *&&);
template unsigned int BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Add(BGSInventoryItem const &);
template unsigned int BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<TESForm *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template struct Emit<float (HitData::*)() const, &HitData::QHealthDamage>;
template BSInputDeviceManager & BSTSingletonSDM<BSInputDeviceManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSInputDeviceManager & BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::QInstance();
template BSInputDeviceManager *& BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::QInstancePtr();
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (PlayerCharacter::*)(), &PlayerCharacter::QLastUsedPowerArmor>;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTDefaultScatterTable<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (HitData::*)() const, &HitData::QSourceRef>;
template struct Emit<float (HitData::*)() const, &HitData::QTargetedLimbDamage>;
template void BSTArray<float, BSScrapArrayAllocator>::SetAt(unsigned int, float const &);
template bool BSTArray<float, BSScrapArrayAllocator>::SetSize(unsigned int);
template BSTArrayIterator<TESObjectARMO *> BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<TESObjectARMO *, unsigned int>> BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<Explosion::ExplodedLimb> BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESObjectARMO *> BSTArray<TESObjectARMO *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTTuple<TESObjectARMO *, unsigned int>> BSTArray<BSTTuple<TESObjectARMO *, unsigned int>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<Explosion::ExplodedLimb> BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::end() const;
template struct Emit<unsigned char (*)(), &std::numeric_limits<unsigned char>::max>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, BGSMod::Attachment::Mod * a0, unsigned char a1, bool a2, bool * a3) { ::new (p) BGSInventoryItem::ModifyModDataFunctor(a0, a1, a2, a3); }
void EmitCall2(void *p, float a0) { ::new (p) BGSInventoryItem::SetHealthFunctor(a0); }
#pragma inline_depth()
