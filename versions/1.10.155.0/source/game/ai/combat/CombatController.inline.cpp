// The inline functions and templates of headers that the original's compiler wrote out for CombatController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatActorHitEvent;
class __declspec(dllexport) CombatArea;
class __declspec(dllexport) CombatAreaChangedEvent;
class __declspec(dllexport) CombatDelegateBase;
class __declspec(dllexport) CombatEventSource;
class __declspec(dllexport) CombatMeleeAttackEvent;
class __declspec(dllexport) CombatProjectileFiredEvent;
class __declspec(dllexport) CombatPtr;
class __declspec(dllexport) BSPathingStart;
class __declspec(dllexport) CombatViewController;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatAimController;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) CombatAreaHoldPosition;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) CombatState;
class __declspec(dllexport) CombatTargetSelector;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) CombatPathStateChangeEvent;
class __declspec(dllexport) CombatCluster;
class __declspec(dllexport) Projectile;
namespace CombatMathUtilities { class __declspec(dllexport) Box; }
class __declspec(dllexport) CombatBehaviorTree;
class __declspec(dllexport) Actor;
#ifdef BETAVERSION
class __declspec(dllexport) BSRingConstructor;
class __declspec(dllexport) CombatDebugText;
class __declspec(dllexport) EquippedWeaponData;
class __declspec(dllexport) CombatUnreachableTarget;
class __declspec(dllexport) CombatBlackboard;
class __declspec(dllexport) EquippedItem;
class __declspec(dllexport) ActorValue;
#endif

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/istaticavoidnodemanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpositionmap.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/combatviewcontroller.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsmain/bsshapeconstructor.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/gameenums.h"
#include "shared/ai/actorvalue.h"
#include "shared/tesforms/world/bgsworldlocation.h"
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

template CombatMathUtilities::GenericShape::GenericShape(CombatMathUtilities::ShapeT<CombatMathUtilities::Box> const &);
template CombatMathUtilities::GenericShape::GenericShape(CombatMathUtilities::ShapeT<CombatMathUtilities::Sphere> const &);
template struct EmitConversion<CombatPtr, CombatController *>;
template unsigned int BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::Add<CombatArea *>(CombatArea *);
template unsigned int BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::Add<CombatObject *>(CombatObject *);
template unsigned int ArrayPartitionRecursive<CombatTargetSelector *, int (*)(CombatTargetSelector const *, CombatTargetSelector const *), BSTArrayHeapAllocator>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, int (*const &)(CombatTargetSelector const *, CombatTargetSelector const *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<CombatTargetSelector *, int (*)(CombatTargetSelector const *, CombatTargetSelector const *), BSTArrayHeapAllocator>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, int (*const &)(CombatTargetSelector const *, CombatTargetSelector const *), unsigned int, unsigned int);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckBoundDistance<TESObjectREFR, NiPoint3A>(TESObjectREFR const &, NiPoint3A const &);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::ClearEach<BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>(BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>(BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::ConstructItems<CombatAimController *const &>(unsigned int, unsigned int, CombatAimController *const &);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::ConstructItems<CombatTargetSelector *const &>(unsigned int, unsigned int, CombatTargetSelector *const &);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::ConstructItems<CombatViewController *const &>(unsigned int, unsigned int, CombatViewController *const &);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::ConstructItems<CombatDelegateBase const &>(unsigned int, unsigned int, CombatDelegateBase const &);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::ConstructItems<CombatArea *>(unsigned int, unsigned int, CombatArea *);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::ConstructItems<CombatObject *>(unsigned int, unsigned int, CombatObject *);
template CombatDelegate<void (CombatPathStartedEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatController, void, CombatPathStartedEvent const &>::CreateDelegate<&CombatController::ProcessEvent>(CombatController *);
template CombatDelegate<void (CombatPathStateChangeEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatController, void, CombatPathStateChangeEvent const &>::CreateDelegate<&CombatController::ProcessEvent>(CombatController *);
template unsigned int Find<CombatAimController *, ArrayEqualFunctor<CombatAimController *, CombatAimController *>, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> const &, CombatAimController *const &, unsigned int, ArrayEqualFunctor<CombatAimController *, CombatAimController *> const &);
template unsigned int Find<CombatAimController *, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> const &, CombatAimController *const &);
template unsigned int Find<CombatTargetSelector *, ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *>, BSTArrayHeapAllocator, CombatTargetSelector *>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> const &, CombatTargetSelector *const &, unsigned int, ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *> const &);
template unsigned int Find<CombatViewController *, ArrayEqualFunctor<CombatViewController *, CombatViewController *>, BSTArrayHeapAllocator, CombatViewController *>(BSTArray<CombatViewController *, BSTArrayHeapAllocator> const &, CombatViewController *const &, unsigned int, ArrayEqualFunctor<CombatViewController *, CombatViewController *> const &);
template unsigned int Find<CombatViewController *, BSTArrayHeapAllocator, CombatViewController *>(BSTArray<CombatViewController *, BSTArrayHeapAllocator> const &, CombatViewController *const &);
template unsigned int Find<NiPointer<CombatArea>, ArrayEqualFunctor<NiPointer<CombatArea>, CombatArea *>, BSTArrayHeapAllocator, CombatArea *>(BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> const &, CombatArea *const &, unsigned int, ArrayEqualFunctor<NiPointer<CombatArea>, CombatArea *> const &);
template unsigned int Find<NiPointer<CombatArea>, BSTArrayHeapAllocator, CombatArea *>(BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> const &, CombatArea *const &);
template unsigned int Find<NiPointer<CombatObject>, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *>, BSTArrayHeapAllocator, CombatObject *>(BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> const &, CombatObject *const &, unsigned int, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *> const &);
template unsigned int Find<CombatDelegateBase, ArrayEqualFunctor<CombatDelegateBase, CombatDelegateBase>, BSTSmallArrayHeapAllocator<48>, CombatDelegateBase>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>> const &, CombatDelegateBase const &, unsigned int, ArrayEqualFunctor<CombatDelegateBase, CombatDelegateBase> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<CombatBehaviorTree const *>(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, CombatBehaviorTree const *&) const;
template CombatDelegateUtilities::CombatDelegateFactory1<CombatController, void, CombatPathStartedEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatController, void, CombatPathStartedEvent const &>(void (CombatController::*)(CombatPathStartedEvent const &));
template CombatDelegateUtilities::CombatDelegateFactory1<CombatController, void, CombatPathStateChangeEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatController, void, CombatPathStateChangeEvent const &>(void (CombatController::*)(CombatPathStateChangeEvent const &));
template unsigned int CombatEventUtilities::GetEventID<CombatAreaChangedEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatPathStartedEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatPathStateChangeEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatProjectileFiredEvent const>();
template bool CombatEventSource::IsEventRegistered<CombatActorHitEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatAreaChangedEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatMeleeAttackEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatProjectileFiredEvent const>() const;
template bool IsInArray<CombatDelegateBase, ArrayEqualFunctor<CombatDelegateBase, CombatDelegateBase>, BSTSmallArrayHeapAllocator<48>, CombatDelegateBase>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>> const &, CombatDelegateBase const &, ArrayEqualFunctor<CombatDelegateBase, CombatDelegateBase> const &);
template bool IsInArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>, CombatDelegateBase>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>> const &, CombatDelegateBase const &);
template bool CombatEventSource::IsRegistered<CombatActorHitEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::IsRegistered<CombatAreaChangedEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::IsRegistered<CombatMeleeAttackEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::IsRegistered<CombatProjectileFiredEvent const>(CombatDelegateBase const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &)>(void (&)(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, CombatBehaviorTree *const &)>(void (&)(BSFixedString const &, CombatBehaviorTree *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, CombatBehaviorTree const *const &)>(void (&)(BSFixedString const &, CombatBehaviorTree const *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>(BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *> &, bool);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatAimController>(BGSLoadGameBuffer *, CombatAimController *&);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatArea>(BGSLoadGameBuffer *, NiPointer<CombatArea> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatObject>(BGSLoadGameBuffer *, NiPointer<CombatObject> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTargetSelector>(BGSLoadGameBuffer *, CombatTargetSelector *&);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTargetSelector>(BGSLoadGameBuffer *, NiPointer<CombatTargetSelector> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatViewController>(BGSLoadGameBuffer *, CombatViewController *&);
template bool CombatEventSource::Notify<CombatActorHitEvent>(CombatActorHitEvent const &);
template bool CombatEventSource::Notify<CombatAreaChangedEvent>(CombatAreaChangedEvent const &);
template bool CombatEventSource::Notify<CombatMeleeAttackEvent>(CombatMeleeAttackEvent const &);
template bool CombatEventSource::Notify<CombatProjectileFiredEvent>(CombatProjectileFiredEvent const &);
template bool CombatEventSource::NotifyInternal<CombatActorHitEvent const>(CombatActorHitEvent const &);
template bool CombatEventSource::NotifyInternal<CombatAreaChangedEvent const>(CombatAreaChangedEvent const &);
template bool CombatEventSource::NotifyInternal<CombatMeleeAttackEvent const>(CombatMeleeAttackEvent const &);
template bool CombatEventSource::NotifyInternal<CombatProjectileFiredEvent const>(CombatProjectileFiredEvent const &);
template void QuickSort<CombatTargetSelector *, int (*)(CombatTargetSelector const *, CombatTargetSelector const *), BSTArrayHeapAllocator>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, int (*const &)(CombatTargetSelector const *, CombatTargetSelector const *));
template void CombatEventSource::Register<CombatPathStartedEvent const>(CombatDelegate<void (CombatPathStartedEvent const &)> const &);
template void CombatEventSource::Register<CombatPathStateChangeEvent const>(CombatDelegate<void (CombatPathStateChangeEvent const &)> const &);
template bool RemoveFirstEqual<CombatAimController *, ArrayEqualFunctor<CombatAimController *, CombatAimController *>, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> &, CombatAimController *const &, ArrayEqualFunctor<CombatAimController *, CombatAimController *> const &);
template bool RemoveFirstEqual<CombatAimController *, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> &, CombatAimController *const &);
template bool RemoveFirstEqual<CombatTargetSelector *, ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *>, BSTArrayHeapAllocator, CombatTargetSelector *>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, CombatTargetSelector *const &, ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *> const &);
template bool RemoveFirstEqual<CombatTargetSelector *, BSTArrayHeapAllocator, CombatTargetSelector *>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, CombatTargetSelector *const &);
template bool RemoveFirstEqual<CombatViewController *, ArrayEqualFunctor<CombatViewController *, CombatViewController *>, BSTArrayHeapAllocator, CombatViewController *>(BSTArray<CombatViewController *, BSTArrayHeapAllocator> &, CombatViewController *const &, ArrayEqualFunctor<CombatViewController *, CombatViewController *> const &);
template bool RemoveFirstEqual<CombatViewController *, BSTArrayHeapAllocator, CombatViewController *>(BSTArray<CombatViewController *, BSTArrayHeapAllocator> &, CombatViewController *const &);
template bool RemoveFirstEqual<NiPointer<CombatObject>, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *>, BSTArrayHeapAllocator, CombatObject *>(BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> &, CombatObject *const &, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *> const &);
template bool RemoveFirstEqual<NiPointer<CombatObject>, BSTArrayHeapAllocator, CombatObject *>(BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> &, CombatObject *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, CombatBehaviorTree const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, CombatBehaviorTree const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template void CombatEventSource::Unregister<CombatPathStartedEvent const>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatPathStateChangeEvent const>(CombatPtr const &);
template BSScrapArray<BSPathingStart>::BSScrapArray();
template BSTArray<CombatAimController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatViewController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPathingStart, BSScrapArrayAllocator>::BSTArray();
template BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<384> *);
template BSTArrayConstIterator<CombatAimController *>::BSTArrayConstIterator(CombatAimController *const *);
template BSTArrayConstIterator<CombatViewController *>::BSTArrayConstIterator(CombatViewController *const *);
template BSTArrayConstIterator<StaticAvoidNode>::BSTArrayConstIterator(StaticAvoidNode const *);
template BSTArrayConstIterator<BSPathingNode>::BSTArrayConstIterator(BSPathingNode const *);
template BSTArrayConstIterator<BSPathingStart>::BSTArrayConstIterator(BSPathingStart const *);
template BSTArrayIterator<CombatAimController *>::BSTArrayIterator(CombatAimController **);
template BSTArrayIterator<CombatViewController *>::BSTArrayIterator(CombatViewController **);
template BSTArrayIterator<StaticAvoidNode>::BSTArrayIterator(StaticAvoidNode *);
template BSTArrayIterator<BSPathingStart>::BSTArrayIterator(BSPathingStart *);
template BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, CombatBehaviorTree *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, CombatBehaviorTree const *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, CombatBehaviorTree const *const &);
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, CombatBehaviorTree const *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<CombatBehaviorTreeManager>::BSTSingletonImplicit();
template BSTSmallArray<CombatDelegateBase, 16>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<384>::BSTSmallArrayHeapAllocator();
template CombatDelegate<void (CombatPathStartedEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatPathStartedEvent const &));
template CombatDelegate<void (CombatPathStateChangeEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatPathStateChangeEvent const &));
template NiPointer<CombatArea>::NiPointer(NiPointer<CombatArea> const &);
template NiPointer<CombatArea>::NiPointer(CombatArea *);
template NiPointer<CombatArea>::NiPointer();
template NiPointer<CombatObject>::NiPointer(CombatObject *);
template NiPointer<CombatObject>::NiPointer();
template NiPointer<CombatTargetSelector>::NiPointer();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(CombatBehaviorTree const **);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTArray<CombatAimController *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatViewController *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPathingStart, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<CombatAimController *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatViewController *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<StaticAvoidNode>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPathingNode>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPathingStart>::~BSTArrayConstIterator();
template BSTArrayIterator<CombatAimController *>::~BSTArrayIterator();
template BSTArrayIterator<CombatViewController *>::~BSTArrayIterator();
template BSTArrayIterator<StaticAvoidNode>::~BSTArrayIterator();
template BSTArrayIterator<BSPathingStart>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, CombatBehaviorTree *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, CombatBehaviorTree const *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<CombatBehaviorTreeManager>::~BSTSingletonImplicit();
template BSTSmallArray<CombatDelegateBase, 16>::~BSTSmallArray();
template NiPointer<CombatArea>::~NiPointer();
template NiPointer<CombatObject>::~NiPointer();
template NiPointer<CombatTargetSelector>::~NiPointer();
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template NiPointer<CombatArea> & NiPointer<CombatArea>::operator=(CombatArea *);
template NiPointer<CombatObject> & NiPointer<CombatObject>::operator=(CombatObject *);
template NiPointer<CombatTargetSelector> & NiPointer<CombatTargetSelector>::operator=(CombatTargetSelector *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(CombatBehaviorTree const *const &);
template bool NiPointer<CombatArea>::operator==(CombatArea *) const;
template bool NiPointer<CombatObject>::operator==(CombatObject *) const;
template bool BSTArrayConstIterator<CombatAimController *>::operator!=(BSTArrayConstIterator<CombatAimController *> const &) const;
template bool BSTArrayConstIterator<CombatViewController *>::operator!=(BSTArrayConstIterator<CombatViewController *> const &) const;
template bool BSTArrayConstIterator<StaticAvoidNode>::operator!=(BSTArrayConstIterator<StaticAvoidNode> const &) const;
template bool BSTArrayConstIterator<BSPathingNode>::operator!=(BSTArrayConstIterator<BSPathingNode> const &) const;
template bool BSTArrayConstIterator<BSPathingStart>::operator!=(BSTArrayConstIterator<BSPathingStart> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template CombatAimController *& BSTArray<CombatAimController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatAimController *const & BSTArray<CombatAimController *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatTargetSelector *& BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatTargetSelector *const & BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatViewController *& BSTArray<CombatViewController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatViewController *const & BSTArray<CombatViewController *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<CombatArea> & BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<CombatArea> const & BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<CombatObject> & BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<CombatObject> const & BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatDelegateBase & BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::operator[](unsigned int);
template CombatDelegateBase const & BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::operator[](unsigned int) const;
template struct EmitConversion<CombatHandlePtr<Actor>, Actor &>;
template struct EmitConversion<NiPointer<CombatArea>, CombatArea *>;
template struct EmitConversion<NiPointer<CombatObject>, CombatObject *>;
template struct EmitConversion<NiPointer<CombatTargetSelector>, CombatTargetSelector *>;
template CombatArea * NiPointer<CombatArea>::operator->() const;
template BSPathingNode const & BSTArrayConstIterator<BSPathingNode>::operator*() const;
template CombatDelegateBase const & BSTArrayConstIterator<CombatDelegateBase>::operator*() const;
template CombatAimController *& BSTArrayIterator<CombatAimController *>::operator*() const;
template CombatViewController *& BSTArrayIterator<CombatViewController *>::operator*() const;
template StaticAvoidNode & BSTArrayIterator<StaticAvoidNode>::operator*() const;
template BSPathingStart & BSTArrayIterator<BSPathingStart>::operator*() const;
template BSTArrayConstIterator<BSPathingNode> & BSTArrayConstIterator<BSPathingNode>::operator++();
template BSTArrayConstIterator<CombatDelegateBase> & BSTArrayConstIterator<CombatDelegateBase>::operator++();
template BSTArrayIterator<CombatAimController *> & BSTArrayIterator<CombatAimController *>::operator++();
template BSTArrayIterator<CombatViewController *> & BSTArrayIterator<CombatViewController *>::operator++();
template BSTArrayIterator<StaticAvoidNode> & BSTArrayIterator<StaticAvoidNode>::operator++();
template BSTArrayIterator<BSPathingStart> & BSTArrayIterator<BSPathingStart>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<CombatAimController *, CombatAimController *>::operator()(CombatAimController *const &, CombatAimController *const &) const;
template bool ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *>::operator()(CombatTargetSelector *const &, CombatTargetSelector *const &) const;
template bool ArrayEqualFunctor<CombatViewController *, CombatViewController *>::operator()(CombatViewController *const &, CombatViewController *const &) const;
template bool ArrayEqualFunctor<NiPointer<CombatArea>, CombatArea *>::operator()(NiPointer<CombatArea> const &, CombatArea *const &) const;
template bool ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *>::operator()(NiPointer<CombatObject> const &, CombatObject *const &) const;
template bool ArrayEqualFunctor<CombatDelegateBase, CombatDelegateBase>::operator()(CombatDelegateBase const &, CombatDelegateBase const &) const;
template void CombatDelegate<void (CombatActorHitEvent const &)>::operator()(CombatActorHitEvent const &) const;
template void CombatDelegate<void (CombatAreaChangedEvent const &)>::operator()(CombatAreaChangedEvent const &) const;
template void CombatDelegate<void (CombatMeleeAttackEvent const &)>::operator()(CombatMeleeAttackEvent const &) const;
template void CombatDelegate<void (CombatProjectileFiredEvent const &)>::operator()(CombatProjectileFiredEvent const &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::operator()(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(BSFixedString const &, CombatBehaviorTree const *const &) const;
template CombatArea * NiPointer<CombatArea>::Acquire(CombatArea *);
template CombatObject * NiPointer<CombatObject>::Acquire(CombatObject *);
template CombatTargetSelector * NiPointer<CombatTargetSelector>::Acquire(CombatTargetSelector *);
template unsigned int BSTArray<CombatAimController *, BSTArrayHeapAllocator>::Add(CombatAimController *const &);
template unsigned int BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::Add(CombatTargetSelector *const &);
template unsigned int BSTArray<CombatViewController *, BSTArrayHeapAllocator>::Add(CombatViewController *const &);
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::Add(CombatDelegateBase const &);
template unsigned int BSTArray<CombatAimController *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatViewController *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<384>::Allocate(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPathingStart, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::Clear(bool);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, CombatBehaviorTree const *const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<384>::Deallocate();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathingStart, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template CombatAimController *const & BSTArray<CombatAimController *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<CombatArea> const & BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::GetAt(BSFixedString const &, CombatBehaviorTree const *&) const;
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, CombatBehaviorTree const *&) const;
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> const *);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (CombatAimController::*)() const, &CombatAimController::GetTargetHandle>;
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, CombatBehaviorTree *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, CombatBehaviorTree const *const &);
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<384>::QAllocSize() const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatController::*)() const, &CombatController::QAttackerHandle>;
template void * BSTSmallArrayHeapAllocator<384>::QBuffer();
template unsigned int CombatEventT<CombatAreaChangedEvent>::QEventID();
template unsigned int CombatEventT<CombatPathStartedEvent>::QEventID();
template unsigned int CombatEventT<CombatPathStateChangeEvent>::QEventID();
template unsigned int CombatEventT<CombatProjectileFiredEvent>::QEventID();
template CombatBehaviorTreeManager & BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance();
template CombatPositionMap & BSTSingletonSDM<CombatPositionMap, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template StaticAvoidNodeManager & BSTSingletonSDM<StaticAvoidNodeManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatPositionMap & BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap, BSTSingletonSDMOpStaticBuffer<CombatPositionMap>>>::QInstance();
template StaticAvoidNodeManager & BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>::QInstance();
template CombatPositionMap *& BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap, BSTSingletonSDMOpStaticBuffer<CombatPositionMap>>>::QInstancePtr();
template StaticAvoidNodeManager *& BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>::QInstancePtr();
template BSNavmeshInfo const *const & BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, StaticAvoidNodeArray *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::QKey() const;
template BSNavmeshInfo const *const & BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTDefaultScatterTable<BSNavmeshInfo const *, StaticAvoidNodeArray *>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template struct Emit<bool (CombatAreaHoldPosition::Area::*)() const, &CombatAreaHoldPosition::Area::QValid>;
template StaticAvoidNodeArray *const & BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, StaticAvoidNodeArray *>::QValue() const;
template CombatBehaviorTree *const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree *>::QValue() const;
template CombatBehaviorTree const *const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::QValue() const;
template StaticAvoidNodeArray *const & BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template CombatBehaviorTree *const & BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template CombatBehaviorTree const *const & BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<384>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<CombatArea>::Release(CombatArea *);
template void NiPointer<CombatObject>::Release(CombatObject *);
template void NiPointer<CombatTargetSelector>::Release(CombatTargetSelector *);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::RemoveAt(BSFixedString const &, CombatBehaviorTree const *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, CombatBehaviorTree const *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSFixedString const &, CombatBehaviorTree const *&);
template void CombatFlagsT<short>::Set(short, bool);
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::SetAt(BSFixedString const &, CombatBehaviorTree const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, CombatBehaviorTree const *const &);
template bool BSTArray<CombatAimController *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatViewController *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::SetValue(CombatBehaviorTree const *const &);
template void BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>::SetValue(CombatBehaviorTree const *const &);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<CombatTargetSelector *, 8>::Swap(CombatTargetSelector **, CombatTargetSelector **);
template BSTArrayIterator<CombatAimController *> BSTArray<CombatAimController *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<CombatViewController *> BSTArray<CombatViewController *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<StaticAvoidNode> BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSPathingNode> BSTArray<BSPathingNode, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSPathingStart> BSTArray<BSPathingStart, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::begin() const;
template BSTArrayIterator<CombatAimController *> BSTArray<CombatAimController *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<CombatViewController *> BSTArray<CombatViewController *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<StaticAvoidNode> BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSPathingNode> BSTArray<BSPathingNode, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSPathingStart> BSTArray<BSPathingStart, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::end() const;

#ifdef BETAVERSION
template float CombatUtilities::CalculateDistance<CombatHandlePtr<Actor>, CombatHandlePtr<Actor>>(CombatHandlePtr<Actor> const &, CombatHandlePtr<Actor> const &);
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::CopyTo<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>> &) const;
template bool IsInArray<CombatAimController *, ArrayEqualFunctor<CombatAimController *, CombatAimController *>, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> const &, CombatAimController *const &, ArrayEqualFunctor<CombatAimController *, CombatAimController *> const &);
template bool IsInArray<CombatAimController *, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> const &, CombatAimController *const &);
template bool IsInArray<NiPointer<CombatObject>, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *>, BSTArrayHeapAllocator, CombatObject *>(BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> const &, CombatObject *const &, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *> const &);
template bool IsInArray<NiPointer<CombatObject>, BSTArrayHeapAllocator, CombatObject *>(BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> const &, CombatObject *const &);
template BSTArrayConstIterator<CombatTargetSelector *>::BSTArrayConstIterator(CombatTargetSelector *const *);
template BSTArrayConstIterator<NiPointer<CombatArea>>::BSTArrayConstIterator(NiPointer<CombatArea> const *);
template BSTArrayIterator<CombatTargetSelector *>::BSTArrayIterator(CombatTargetSelector **);
template BSTArrayIterator<NiPointer<CombatArea>>::BSTArrayIterator(NiPointer<CombatArea> *);
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTArrayConstIterator<CombatTargetSelector *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<CombatArea>>::~BSTArrayConstIterator();
template BSTArrayIterator<CombatTargetSelector *>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<CombatArea>>::~BSTArrayIterator();
template bool BSTArrayConstIterator<CombatTargetSelector *>::operator!=(BSTArrayConstIterator<CombatTargetSelector *> const &) const;
template bool BSTArrayConstIterator<NiPointer<CombatArea>>::operator!=(BSTArrayConstIterator<NiPointer<CombatArea>> const &) const;
template UnreachableLocation const & BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatTargetSelector *& BSTArrayIterator<CombatTargetSelector *>::operator*() const;
template NiPointer<CombatArea> & BSTArrayIterator<NiPointer<CombatArea>>::operator*() const;
template BSTArrayIterator<CombatTargetSelector *> & BSTArrayIterator<CombatTargetSelector *>::operator++();
template BSTArrayIterator<NiPointer<CombatArea>> & BSTArrayIterator<NiPointer<CombatArea>>::operator++();
template CombatUnreachableTarget const & BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template struct Emit<bool (CombatState::*)(), &CombatState::GetInitializing>;
template struct Emit<float (CombatState::*)(), &CombatState::GetThreatScore>;
template struct Emit<bool (CombatState::*)() const, &CombatState::QFleeing>;
template unsigned int BSTHashMapBase<BSTHashMapTraits<CombatBlackboardMemberBase const *, unsigned int, BSTDefaultScatterTable<CombatBlackboardMemberBase const *, unsigned int>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template struct Emit<ACTOR_LOS_LOCATION (CombatState::*)() const, &CombatState::QTargetLOSLocation>;
template struct Emit<float (CombatState::*)() const, &CombatState::QTargetVisibility>;
template struct Emit<const BGSWorldLocation & (CombatState::*)(unsigned int) const, &CombatState::QUnreachableLocation>;
template struct Emit<unsigned int (CombatState::*)() const, &CombatState::QUnreachableLocationCount>;
template struct Emit<const CombatUnreachableTarget & (CombatState::*)(unsigned int) const, &CombatState::QUnreachableTarget>;
template struct Emit<unsigned int (CombatState::*)() const, &CombatState::QUnreachableTargetCount>;
template struct Emit<void (CombatState::*)(float), &CombatState::SetPathStartedTimeStamp>;
template BSTArrayIterator<CombatTargetSelector *> BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<CombatArea>> BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<CombatTargetSelector *> BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<CombatArea>> BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::end();
#endif
