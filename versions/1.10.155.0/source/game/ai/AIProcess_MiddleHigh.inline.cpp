// The inline functions and templates of headers that the original's compiler wrote out for AIProcess_MiddleHigh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) ResetRagdollFunctor; }
namespace RagdollSystemUtils { struct __declspec(dllexport) RestoreOriginalMassInRagdollFunctor; }
struct __declspec(dllexport) SubGraphIdleRootData;
struct __declspec(dllexport) hknpMotionId;
struct __declspec(dllexport) hknpShapeCastQuery;
class __declspec(dllexport) EquippedWeaponData;
class __declspec(dllexport) TrespassPackage;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) MuzzleFlash;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) TESFurniture;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) AlarmPackage;
class __declspec(dllexport) BGSArrestEvent;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) BSAnimationGraphManager;
class __declspec(dllexport) BGSSaveGameBuffer;
namespace InventoryUserUIUtils { struct __declspec(dllexport) ItemChangeComparator; }
class __declspec(dllexport) Actor;
class __declspec(dllexport) DialoguePackage;
class __declspec(dllexport) ActorPackage;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationstancedata.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bsresponse.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsbitfield.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsclothextradata.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess_middlehigh.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/dialoguepackage.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bsclonepool.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> &);
template bool BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator==<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator!=<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::Add<SubgraphIdentifier const &, BSFixedString const &, bool>(SubgraphIdentifier const &, BSFixedString const &, bool);
template unsigned int BSTArray<BSFixedString, BSScrapArrayAllocator>::Add<BSFixedString const &>(BSFixedString const &);
template unsigned int BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool const>(BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool);
template unsigned int BGSStoryEventManager::AddEvent<BGSArrestEvent>(BGSArrestEvent const &);
template void AllocateSufficient<IKeywordFormBase const *, BSScrapArrayAllocator>(BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator> &, unsigned int);
template void BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ActorInventoryEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ActorInventoryEvent> *const &);
template void BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::ConstructItems<BSClothExtraData *const &>(unsigned int, unsigned int, BSClothExtraData *const &);
template void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::ConstructItems<SubgraphIdentifier const &, BSFixedString const &, bool>(unsigned int, unsigned int, SubgraphIdentifier const &, BSFixedString const &, bool);
template void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::ConstructItems<NiPointer<Actor> const &>(unsigned int, unsigned int, NiPointer<Actor> const &);
template unsigned int Find<BSTEventSink<ActorInventoryEvent> *, ArrayEqualFunctor<BSTEventSink<ActorInventoryEvent> *, BSTEventSink<ActorInventoryEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ActorInventoryEvent> *>(BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorInventoryEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ActorInventoryEvent> *, BSTEventSink<ActorInventoryEvent> *> const &);
template unsigned int Find<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator, BSTEventSink<ActorInventoryEvent> *>(BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorInventoryEvent> *const &);
template unsigned int Find<BSClothExtraData *, ArrayEqualFunctor<BSClothExtraData *, BSClothExtraData *>, BSTObjectArenaScrapAlloc, BSClothExtraData *, 32>(BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32> const &, BSClothExtraData *const &, ArrayEqualFunctor<BSClothExtraData *, BSClothExtraData *> const &);
template unsigned int Find<BSClothExtraData *, BSTObjectArenaScrapAlloc, BSClothExtraData *, 32>(BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32> const &, BSClothExtraData *const &);
template unsigned int Find<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator, unsigned int>(BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const &);
template unsigned int Find<SubGraphIdleRootData, bool (SubGraphIdleRootData const &, SubgraphIdentifier const &), BSTArrayHeapAllocator, SubgraphIdentifier>(BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator> const &, SubgraphIdentifier const &, unsigned int, bool (&)(SubGraphIdleRootData const &, SubgraphIdentifier const &));
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BGSInventoryList::CanUnequipObjectFunctor>(BGSInventoryList::CanUnequipObjectFunctor &) const;
template void BGSInventoryList::ForEach<BGSInventoryList::CanUnequipObjectFunctor>(BGSInventoryList::CanUnequipObjectFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::ForEach<PerkEntryVisitor>(PerkEntryVisitor &);
template void BGSInventoryList::ForEach<SetAmmoItemInfoFunctor>(SetAmmoItemInfoFunctor &) const;
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::ResetRagdollFunctor>(RagdollSystemUtils::ResetRagdollFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::ResetRagdollFunctor>(RagdollSystemUtils::ResetRagdollFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor>(RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor>(RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor &);
template void TESObjectREFR::ForEachInventoryItem<BGSInventoryList::CanUnequipObjectFunctor>(BGSInventoryList::CanUnequipObjectFunctor &, bool) const;
template void TESObjectREFR::ForEachInventoryItem<SetAmmoItemInfoFunctor>(SetAmmoItemInfoFunctor &, bool) const;
template bool IsInArray<BSTEventSink<ActorInventoryEvent> *, ArrayEqualFunctor<BSTEventSink<ActorInventoryEvent> *, BSTEventSink<ActorInventoryEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ActorInventoryEvent> *>(BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorInventoryEvent> *const &, ArrayEqualFunctor<BSTEventSink<ActorInventoryEvent> *, BSTEventSink<ActorInventoryEvent> *> const &);
template bool IsInArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator, BSTEventSink<ActorInventoryEvent> *>(BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorInventoryEvent> *const &);
template bool IsInArray<TESObjectREFR *, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *>, BSScrapArrayAllocator, TESObjectREFR *>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, TESObjectREFR *const &, ArrayEqualFunctor<TESObjectREFR *, TESObjectREFR *> const &);
template bool IsInArray<TESObjectREFR *, BSScrapArrayAllocator, TESObjectREFR *>(BSTArray<TESObjectREFR *, BSScrapArrayAllocator> const &, TESObjectREFR *const &);
template bool IsInObjectArena<SubgraphIdentifier, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, SubgraphIdentifier, 32>(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> const &, SubgraphIdentifier const &, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier> const &);
template bool IsInObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, SubgraphIdentifier, 32>(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> const &, SubgraphIdentifier const &);
template bool BGSLoadGameBuffer::LoadFormID<TESAmmo>(TESAmmo *&);
template void hkArrayUtil::construct<hknpMotionCinfo>(hknpMotionCinfo *, int, hkTrait::TraitBool<0>);
template BSBitField<BSBitFieldHeapAllocator>::BSBitField(unsigned int, bool);
template BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CommandedActorData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<EquippedItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<ActorInventoryEvent> *>::BSTArrayConstIterator(BSTEventSink<ActorInventoryEvent> *const *);
template BSTArrayConstIterator<CommandedActorData>::BSTArrayConstIterator(CommandedActorData const *);
template BSTArrayConstIterator<SubGraphIdleRootData>::BSTArrayConstIterator(SubGraphIdleRootData const *);
template BSTArrayConstIterator<SubGraphIdleRootData>::BSTArrayConstIterator(BSTArrayConstIterator<SubGraphIdleRootData> const &);
template BSTArrayConstIterator<NiPointer<Actor>>::BSTArrayConstIterator(NiPointer<Actor> const *);
template BSTArrayIterator<BSTEventSink<ActorInventoryEvent> *>::BSTArrayIterator(BSTEventSink<ActorInventoryEvent> **);
template BSTArrayIterator<CommandedActorData>::BSTArrayIterator(CommandedActorData *);
template BSTArrayIterator<SubGraphIdleRootData>::BSTArrayIterator(SubGraphIdleRootData *);
template BSTArrayIterator<SubGraphIdleRootData>::BSTArrayIterator(BSTArrayIterator<SubGraphIdleRootData> const &);
template BSTArrayIterator<NiPointer<Actor>>::BSTArrayIterator(NiPointer<Actor> *);
template BSTEventSource<ActorInventoryEvent>::BSTEventSource();
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::FirstObjectComparisonFunctor();
template NiPointer<BSLightingShaderProperty>::NiPointer(NiPointer<BSLightingShaderProperty> const &);
template NiPointer<EquippedWeaponData>::NiPointer();
template NiPointer<bhkCharacterController>::NiPointer();
template hkRefPtr<hknpConvexShape const>::hkRefPtr(hknpConvexShape const *);
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSClothExtraData **, BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(SubgraphIdentifier *, BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CommandedActorData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<EquippedItem, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<ActorInventoryEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CommandedActorData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<SubGraphIdleRootData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<Actor>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ActorInventoryEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<CommandedActorData>::~BSTArrayIterator();
template BSTArrayIterator<SubGraphIdleRootData>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<Actor>>::~BSTArrayIterator();
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::~BSTTuple();
template NiPointer<EquippedWeaponData>::~NiPointer();
template BSTArrayIterator<SubGraphIdleRootData> const & BSTArrayIterator<SubGraphIdleRootData>::operator=(BSTArrayIterator<SubGraphIdleRootData> const &);
template BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator=(IAnimationStanceData *);
template BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<BSCloneReserver> & NiPointer<BSCloneReserver>::operator=(BSCloneReserver *);
template NiPointer<EquippedWeaponData> & NiPointer<EquippedWeaponData>::operator=(EquippedWeaponData *);
template NiPointer<bhkCharacterController> & NiPointer<bhkCharacterController>::operator=(NiPointer<bhkCharacterController> const &);
template NiPointer<bhkCharacterController> & NiPointer<bhkCharacterController>::operator=(bhkCharacterController *);
template bool BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy> const *) const;
template bool BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator==(IAnimationStanceData const *) const;
template bool BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount>::operator==(bhkRagdollPenetrationUtil const *) const;
template bool BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ActorInventoryEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ActorInventoryEvent> *> const &) const;
template bool BSTArrayConstIterator<CommandedActorData>::operator!=(BSTArrayConstIterator<CommandedActorData> const &) const;
template bool BSTArrayConstIterator<SubGraphIdleRootData>::operator!=(BSTArrayConstIterator<SubGraphIdleRootData> const &) const;
template bool BSTArrayConstIterator<NiPointer<Actor>>::operator!=(BSTArrayConstIterator<NiPointer<Actor>> const &) const;
template bool BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy> const *) const;
template bool BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator!=(IAnimationStanceData const *) const;
template bool BSTSmartPointer<bhkRagdollPenetrationUtil, ::BSTSmartPointerIntrusiveRefCount>::operator!=(bhkRagdollPenetrationUtil const *) const;
template bool NiPointer<EquippedWeaponData>::operator!=(EquippedWeaponData *) const;
template bool BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<ActorInventoryEvent> *const & BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSClothExtraData *& BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const & BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>> & BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template CommandedActorData const & BSTArray<CommandedActorData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template SubGraphIdleRootData & BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::operator[](unsigned int);
template SubGraphIdleRootData const & BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<BSCloneReserver>, BSCloneReserver *>;
template struct EmitConversion<NiPointer<BSLightingShaderProperty>, BSLightingShaderProperty *>;
template struct EmitConversion<NiPointer<EquippedWeaponData>, EquippedWeaponData *>;
template struct EmitConversion<NiPointer<bhkCharacterController>, bhkCharacterController *>;
template struct EmitConversion<hkRefPtr<hknpConvexShape const>, hknpConvexShape const *>;
template EquippedItemData * NiPointer<EquippedItemData>::operator->() const;
template EquippedWeaponData * NiPointer<EquippedWeaponData>::operator->() const;
template bhkCharacterController * NiPointer<bhkCharacterController>::operator->() const;
template AnimationSystemUtils::TESModelAndAnimationHandles & BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::operator*();
template BSTEventSink<ActorInventoryEvent> *& BSTArrayIterator<BSTEventSink<ActorInventoryEvent> *>::operator*() const;
template CommandedActorData & BSTArrayIterator<CommandedActorData>::operator*() const;
template SubGraphIdleRootData & BSTArrayIterator<SubGraphIdleRootData>::operator*() const;
template NiPointer<Actor> & BSTArrayIterator<NiPointer<Actor>>::operator*() const;
template AnimationSystemUtils::TESModelAndAnimationHandles & BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount>::operator*() const;
template BSClothExtraData *& BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template SubgraphIdentifier & BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<BSTEventSink<ActorInventoryEvent> *> & BSTArrayIterator<BSTEventSink<ActorInventoryEvent> *>::operator++();
template BSTArrayIterator<CommandedActorData> & BSTArrayIterator<CommandedActorData>::operator++();
template BSTArrayIterator<SubGraphIdleRootData> & BSTArrayIterator<SubGraphIdleRootData>::operator++();
template BSTArrayIterator<NiPointer<Actor>> & BSTArrayIterator<NiPointer<Actor>>::operator++();
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ActorInventoryEvent> *, BSTEventSink<ActorInventoryEvent> *>::operator()(BSTEventSink<ActorInventoryEvent> *const &, BSTEventSink<ActorInventoryEvent> *const &) const;
template bool ArrayEqualFunctor<BSClothExtraData *, BSClothExtraData *>::operator()(BSClothExtraData *const &, BSClothExtraData *const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::operator()(BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const &, unsigned int const &) const;
template IAnimationStanceData * BSTSmartPointerIntrusiveRefCount<IAnimationStanceData>::Acquire(IAnimationStanceData *);
template EquippedWeaponData * NiPointer<EquippedWeaponData>::Acquire(EquippedWeaponData *);
template unsigned int BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ActorInventoryEvent> *const &);
template unsigned int BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::Add(BSClothExtraData *const &);
template unsigned int BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::Add(NiPointer<Actor> const &);
template unsigned int BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Add(BSClothExtraData *const &);
template unsigned int BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Add(SubgraphIdentifier const &);
template unsigned int BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CommandedActorData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::AddUninitialized();
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CommandedActorData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CommandedActorData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::End() const;
template unsigned int BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<SubGraphIdleRootData>);
template void BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CommandedActorData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ActorInventoryEvent>::Notify(ActorInventoryEvent const &);
template char const * BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSClothExtraData *const * BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template SubgraphIdentifier const * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template struct Emit<const NiPointer<NiLight> & (MuzzleFlash::*)() const, &MuzzleFlash::QNiLight>;
template unsigned int BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTEventSource<ActorInventoryEvent>::RegisterSink(BSTEventSink<ActorInventoryEvent> *);
template void NiPointer<EquippedWeaponData>::Release(EquippedWeaponData *);
template void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<SubGraphIdleRootData> BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<SubGraphIdleRootData>);
template void BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<CommandedActorData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<SubGraphIdleRootData> BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<SubGraphIdleRootData>);
template void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSBitField<BSBitFieldHeapAllocator>::Set(unsigned int);
template bool BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSSimpleList<TESObjectREFR *>::SetItem(TESObjectREFR *const &);
template struct Emit<void (TESObjectREFR::*)(float), &TESObjectREFR::SetRefScaleWithoutAffecting3D>;
template bool BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTEventSource<ActorInventoryEvent>::UnregisterSink(BSTEventSink<ActorInventoryEvent> *);
template hknpMotionCinfo & hkArrayBase<hknpMotionCinfo>::_expandOne(hkMemoryAllocator &);
template BSTArrayIterator<BSTEventSink<ActorInventoryEvent> *> BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<CommandedActorData> BSTArray<CommandedActorData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<SubGraphIdleRootData> BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::begin();
template BSTArrayIterator<NiPointer<Actor>> BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::begin();
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSTEventSink<ActorInventoryEvent> *> BSTArray<BSTEventSink<ActorInventoryEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<CommandedActorData> BSTArray<CommandedActorData, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<SubGraphIdleRootData> BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::end();
template BSTArrayIterator<NiPointer<Actor>> BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::end();
template BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::end() const;
template hknpMotionCinfo & hkArray<hknpMotionCinfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpMotionCinfo>::getSize() const;

#ifdef BETAVERSION
template bool BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTArrayHeapAllocator>(BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> &) const;
template void BSTObjectArena<BSClothExtraData *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
