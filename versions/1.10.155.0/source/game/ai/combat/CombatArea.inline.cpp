// The inline functions and templates of headers that the original's compiler wrote out for CombatArea.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatArea;
class __declspec(dllexport) CombatAreaHoldPosition;
class __declspec(dllexport) CombatAreaReference;
class __declspec(dllexport) CombatAreaShape;
class __declspec(dllexport) CombatAreaStandard;
class __declspec(dllexport) CombatHoldPositionAreaInvalidatedEvent;
class __declspec(dllexport) CombatUtilities;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) CombatActorKilledEvent;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) CombatGroupMergedEvent;
class __declspec(dllexport) AITimer;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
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

template CombatMathUtilities::GenericShape & CombatMathUtilities::GenericShape::operator=<CombatMathUtilities::Box>(CombatMathUtilities::ShapeT<CombatMathUtilities::Box> const &);
template CombatMathUtilities::GenericShape & CombatMathUtilities::GenericShape::operator=<CombatMathUtilities::Sphere>(CombatMathUtilities::ShapeT<CombatMathUtilities::Sphere> const &);
template struct EmitConversion<CombatPtr, CombatAreaHoldPosition *>;
template void CombatBlackboard::Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyTo<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>(BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &) const;
template CombatDelegate<void (CombatActorKilledEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatActorKilledEvent const &>::CreateDelegate<&CombatAreaHoldPosition::ProcessEvent>(CombatAreaHoldPosition *);
template CombatDelegate<void (CombatGroupMergedEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatGroupMergedEvent const &>::CreateDelegate<&CombatAreaHoldPosition::ProcessEvent>(CombatAreaHoldPosition *);
template CombatDelegate<void (CombatHoldPositionAreaInvalidatedEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatHoldPositionAreaInvalidatedEvent const &>::CreateDelegate<&CombatAreaHoldPosition::ProcessEvent>(CombatAreaHoldPosition *);
template void BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::ForEach<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>(BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>>(BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>> const &) const;
template BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> * CombatBlackboard::Get<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>> const &) const;
template BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> & CombatBlackboard::GetData<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>> const &);
template CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatActorKilledEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatAreaHoldPosition, void, CombatActorKilledEvent const &>(void (CombatAreaHoldPosition::*)(CombatActorKilledEvent const &));
template CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatGroupMergedEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatAreaHoldPosition, void, CombatGroupMergedEvent const &>(void (CombatAreaHoldPosition::*)(CombatGroupMergedEvent const &));
template CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatHoldPositionAreaInvalidatedEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatAreaHoldPosition, void, CombatHoldPositionAreaInvalidatedEvent const &>(void (CombatAreaHoldPosition::*)(CombatHoldPositionAreaInvalidatedEvent const &));
template unsigned int CombatEventUtilities::GetEventID<CombatActorKilledEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatGroupMergedEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatHoldPositionAreaInvalidatedEvent const>();
template BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> * CombatBehaviorStack::GetObjectA<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(unsigned int) const;
template BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> * CombatBehaviorStack::ObjectPtr::GetObjectA<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>() const;
template unsigned int CombatBehaviorStack::GetObjectSize<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>();
template bool CombatEventSource::IsEventRegistered<CombatHoldPositionAreaInvalidatedEvent const>() const;
template bool CombatEventSource::IsRegistered<CombatHoldPositionAreaInvalidatedEvent const>(CombatDelegateBase const &) const;
template void CombatBlackboardUtilities::LoadObject<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BGSLoadGameBuffer *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &);
template void CombatBlackboardUtilities::LoadObject<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(BGSLoadGameBuffer *, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> &);
template bool CombatBlackboardUtilities::MergeObjects<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> &, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> const &);
template bool CombatEventSource::Notify<CombatHoldPositionAreaInvalidatedEvent>(CombatHoldPositionAreaInvalidatedEvent const &);
template void CombatController::NotifyGroupMembers<CombatHoldPositionAreaInvalidatedEvent>(CombatHoldPositionAreaInvalidatedEvent const &, Actor *);
template bool CombatEventSource::NotifyInternal<CombatHoldPositionAreaInvalidatedEvent const>(CombatHoldPositionAreaInvalidatedEvent const &);
template void CombatGroup::NotifyMembers<CombatHoldPositionAreaInvalidatedEvent>(CombatHoldPositionAreaInvalidatedEvent const &, Actor *) const;
template void CombatEventSource::Register<CombatActorKilledEvent const>(CombatDelegate<void (CombatActorKilledEvent const &)> const &);
template void CombatEventSource::Register<CombatGroupMergedEvent const>(CombatDelegate<void (CombatGroupMergedEvent const &)> const &);
template void CombatEventSource::Register<CombatHoldPositionAreaInvalidatedEvent const>(CombatDelegate<void (CombatHoldPositionAreaInvalidatedEvent const &)> const &);
template void CombatBlackboardUtilities::SaveObject<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const>(BGSSaveGameBuffer *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void CombatBlackboardUtilities::SaveObject<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(BGSSaveGameBuffer *, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> &);
template void CombatEventSource::Unregister<CombatActorKilledEvent const>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatGroupMergedEvent const>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatHoldPositionAreaInvalidatedEvent const>(CombatPtr const &);
template BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> && std::move<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> &>(BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> &);
template CombatAreaHoldPosition::Area && std::move<CombatAreaHoldPosition::Area &>(CombatAreaHoldPosition::Area &);
template CombatAreaHoldPosition::HOLD_AREA && std::move<CombatAreaHoldPosition::HOLD_AREA &>(CombatAreaHoldPosition::HOLD_AREA &);
template AutoRegisterCombatObject<CombatAreaHoldPosition>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaReference>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaShape>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaStandard>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::BSTArray();
template BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::BSTDerivedCreator();
template BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>::BSTSet(BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> const &);
template BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase(BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &);
template BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>::BSTTuple(BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> &&);
template BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>::BSTTuple(CombatAreaHoldPosition::HOLD_AREA const &, CombatAreaHoldPosition::Area const &);
template CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::CombatBlackboardKey(char const *);
template CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::CombatBlackboardMember(char const *);
template CombatDelegate<void (CombatActorKilledEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatActorKilledEvent const &));
template CombatDelegate<void (CombatGroupMergedEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatGroupMergedEvent const &));
template CombatDelegate<void (CombatHoldPositionAreaInvalidatedEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatHoldPositionAreaInvalidatedEvent const &));
template BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues(BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &);
template BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>::SetForEachConstShimFunctor(BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &);
template AutoRegisterCombatObject<CombatAreaHoldPosition>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaReference>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaShape>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaStandard>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::~BSTDerivedCreator();
template CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::~CombatBlackboardKey();
template CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::~CombatBlackboardMember();
template BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> & BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> const & BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void CombatDelegate<void (CombatHoldPositionAreaInvalidatedEvent const &)>::operator()(CombatHoldPositionAreaInvalidatedEvent const &) const;
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template unsigned int BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::Add(BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> &&);
template unsigned int BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template CombatObjectBase * BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::Create() const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::CreateObject(void *) const;
template void BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::DestroyObject(void *) const;
template void BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> & BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>::GetLast();
template struct Emit<AITimeStamp (CombatState::*)(), &CombatState::GetLastAttackedTimeStamp>;
template unsigned int CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::GetObjectSize() const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::MergeObjects(void *, void const *) const;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (CombatHoldPositionAreaInvalidatedEvent::*)() const, &CombatHoldPositionAreaInvalidatedEvent::QArea>;
template unsigned int CombatEventT<CombatActorKilledEvent>::QEventID();
template unsigned int CombatEventT<CombatGroupMergedEvent>::QEventID();
template unsigned int CombatEventT<CombatHoldPositionAreaInvalidatedEvent>::QEventID();
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::SaveObject(BGSSaveGameBuffer *, void *) const;

#ifdef BETAVERSION
template void CombatBlackboardUtilities::DisplayDebugText<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(CombatDebugText const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void CombatBlackboardUtilities::DisplayDebugText<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(CombatDebugText const &, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> const &);
template void CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatGroupMergedEvent const &>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>(CombatPtr const &, CombatGroupMergedEvent const &);
template void CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatHoldPositionAreaInvalidatedEvent const &>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>(CombatPtr const &, CombatHoldPositionAreaInvalidatedEvent const &);
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::DisplayDebugText(CombatDebugText const &, void *) const;
#endif
