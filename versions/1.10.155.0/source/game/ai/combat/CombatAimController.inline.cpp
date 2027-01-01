// The inline functions and templates of headers that the original's compiler wrote out for CombatAimController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatAimController;
class __declspec(dllexport) CombatAimControllerBase;
class __declspec(dllexport) CombatDisableAimController;
class __declspec(dllexport) CombatMatchTargetAimController;
class __declspec(dllexport) CombatMeleeAimController;
class __declspec(dllexport) CombatProjectileAimController;
class __declspec(dllexport) CombatProjectileDebugData;
class __declspec(dllexport) CombatTrackTargetAimController;
class __declspec(dllexport) CombatTargetPtr;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) BGSSaveGameBuffer;
#ifdef BETAVERSION
class __declspec(dllexport) AITimeStamp;
class __declspec(dllexport) AITimer;
#endif

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatutilities.h"
#include "game/gameenums.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handletypes.h"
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

template struct EmitConversion<BGSObjectInstance, MagicItem *>;
template float CombatUtilities::CalculateDistance<TESObjectREFR *, NiPoint3>(TESObjectREFR *const &, NiPoint3 const &);
template float CombatUtilities::CalculateXYDistance<NiPoint3, NiPoint3>(NiPoint3 const &, NiPoint3 const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<TESObjectREFR *, NiPoint3>(TESObjectREFR *const &, NiPoint3 const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtr<Actor>, CombatTargetPtr>(CombatHandlePtr<Actor> const &, CombatTargetPtr const &);
template bool CombatUtilities::CheckDistanceBetween<NiPoint3, NiPoint3>(NiPoint3 const &, NiPoint3 const &, float, float);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckXYDistance<NiPoint3, NiPoint3>(NiPoint3 const &, NiPoint3 const &);
template void BGSSaveGameBuffer::SaveSimpleData<NiPoint2>(NiPoint2);
template BSContainer::ArrayElementDeleter<CombatProjectileDebugData::ProjectileData>::ArrayElementDeleter();
template AutoRegisterCombatObject<CombatAimController>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatDisableAimController>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatMatchTargetAimController>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatMeleeAimController>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatProjectileAimController>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatProjectileDebugData>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTrackTargetAimController>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::BSTArrayConstIterator(CombatProjectileDebugData::ProjectileData *const *);
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>::BSTArrayIterator(CombatProjectileDebugData::ProjectileData **);
template BSTDerivedCreator<CombatAimController, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::BSTDerivedCreator();
template BSTTuple<NiPoint3, NiPoint3>::BSTTuple();
template AutoRegisterCombatObject<CombatAimController>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatDisableAimController>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatMatchTargetAimController>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatMeleeAimController>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatProjectileAimController>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatProjectileDebugData>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTrackTargetAimController>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::~BSTArrayConstIterator();
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>::~BSTArrayIterator();
template BSTDerivedCreator<CombatAimController, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::~BSTDerivedCreator();
template bool BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::operator!=(BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *> const &) const;
template CombatProjectileDebugData::ProjectileData *& BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatProjectileDebugData::ProjectileData *const & BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<NiPoint3, NiPoint3> & BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<CombatHandlePtr<TESObjectREFR>, TESObjectREFR *>;
template TESObjectREFR * CombatHandlePtr<TESObjectREFR>::operator->() const;
template CombatProjectileDebugData::ProjectileData *& BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>::operator*() const;
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *> & BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>::operator++();
template void BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template CombatObjectBase * BSTDerivedCreator<CombatAimController, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::Create() const;
template void BSTDerivedCreator<CombatAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<CombatHandlePtrProxy<Actor> (CombatAimController::*)() const, &CombatAimController::GetAttacker>;
template struct Emit<bool (CombatState::*)() const, &CombatState::QTargetInvestigated>;
template struct Emit<ACTOR_LOS_LOCATION (CombatState::*)() const, &CombatState::QTargetLOSLocation>;
template struct Emit<const NiPoint3 & (CombatState::*)() const, &CombatState::QTargetLastSeenLocation>;
template struct Emit<const NiPoint3 & (CombatState::*)() const, &CombatState::QTargetLastVisibleLocation>;
template struct Emit<bool (CombatState::*)() const, &CombatState::QTargetSuspected>;
template bool BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *> BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *> BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::Add<float, NiPointer<CombatProjectileDebugData>>(float, NiPointer<CombatProjectileDebugData>);
template unsigned int BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::Add<NiPoint3, NiPoint3>(NiPoint3, NiPoint3);
template void ClearArray<CombatProjectileDebugData::ProjectileData, BSTArrayHeapAllocator>(BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<NiPointer<CombatProjectileDebugData>, BSScrapArrayAllocator>::ConstructItems<NiPointer<CombatProjectileDebugData> const &>(unsigned int, unsigned int, NiPointer<CombatProjectileDebugData> const &);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::ConstructItems<float, NiPointer<CombatProjectileDebugData>>(unsigned int, unsigned int, float, NiPointer<CombatProjectileDebugData>);
template void BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems<NiPoint3, NiPoint3>(unsigned int, unsigned int, NiPoint3, NiPoint3);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template CombatProjectileDebugData::ProjectileData *&& std::move<CombatProjectileDebugData::ProjectileData *&>(CombatProjectileDebugData::ProjectileData *&);
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *>::AsKeyStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template BSScrapArray<NiPointer<CombatProjectileDebugData>>::BSScrapArray();
template BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<CombatProjectileDebugData>, BSScrapArrayAllocator>::BSTArray();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *>::BSTScatterTableDefaultKVStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>::BSTTuple(AITimeStamp const &, NiPointer<CombatProjectileDebugData> const &);
template BSTTuple<NiPoint3, NiPoint3>::BSTTuple(NiPoint3 const &, NiPoint3 const &);
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *>::~AsKeyStorage();
template BSScrapArray<NiPointer<CombatProjectileDebugData>>::~BSScrapArray();
template BSTArray<NiPointer<CombatProjectileDebugData>, BSScrapArrayAllocator>::~BSTArray();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *>::~BSTScatterTableDefaultKVStorage();
template BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>::~BSTTuple();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template CombatProjectileDebugData::ProjectileData *const & BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::operator*() const;
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *> & BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<CombatProjectileDebugData::ProjectileData>::operator()(CombatProjectileDebugData::ProjectileData *);
template unsigned int BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::Add(CombatProjectileDebugData::ProjectileData *&&);
template unsigned int BSTArray<NiPointer<CombatProjectileDebugData>, BSScrapArrayAllocator>::Add(NiPointer<CombatProjectileDebugData> const &);
template unsigned int BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatProjectileDebugData>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatProjectileDebugData>, BSScrapArrayAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatProjectileDebugData>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template CombatProjectileDebugData::ProjectileData *& BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::GetFirst();
template BSTTuple<NiPoint3, NiPoint3> & BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::GetFirst();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (CombatProjectileDebugData::*)() const, &CombatProjectileDebugData::QTarget>;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *>>>::SetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *>::SetValue(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator> *const &);
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *> BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *> BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::end() const;
#endif
