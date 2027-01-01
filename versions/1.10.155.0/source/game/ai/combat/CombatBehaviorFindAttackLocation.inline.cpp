// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorFindAttackLocation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorSetBlackboardData;
class __declspec(dllexport) CombatPathingGoalPolicyFindAttackLocation;
class __declspec(dllexport) CombatUtilities;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) BSPathingRequest;
#ifdef BETAVERSION
class __declspec(dllexport) CombatRange;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorfindattacklocation.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatsharedpath.inl"
#include "game/ai/combat/combattunnelpath.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/bgsworldlocation.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatBehaviorSetBlackboardData::CombatBehaviorSetBlackboardData(CombatBlackboardKey<AITimeStamp> const *, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> const &);
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>, AITimeStamp>;
template struct EmitConversion<CombatBehaviorFunc<float (*)()>, AITimeStamp>;
template unsigned int BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::Add<BGSWorldLocation, float>(BGSWorldLocation, float);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextFindAttackLocation>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFindAllyAttackLocation>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFindAttackLocation>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFindHoldPositionAttackLocation>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFindLateralAttackLocation>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSetBlackboardData>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp> *, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>(CombatBlackboardKey<AITimeStamp> *const &, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> const &);
template float CombatUtilities::CalculateDistance<CombatHandlePtr<Actor>, NiPoint3>(CombatHandlePtr<Actor> const &, NiPoint3 const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtrProxy<Actor>, NiPoint3>(CombatHandlePtrProxy<Actor> const &, NiPoint3 const &);
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::ConstructItems<BGSWorldLocation, float>(unsigned int, unsigned int, BGSWorldLocation, float);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPath * CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationLocation const &, CombatFlagsT<__int64>);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextFindAttackLocation>();
template CombatPath * CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>(Actor *, CombatPathingGoalPolicyFindAttackLocation const &, CombatPathingSearchPolicyStandard const &, CombatPathDestinationLocation const &, CombatFlagsT<__int64>);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFindAllyAttackLocation>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFindAttackLocation>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFindHoldPositionAttackLocation>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFindLateralAttackLocation>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp> *, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>(CombatBlackboardKey<AITimeStamp> *const &, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> const &);
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextFindAttackLocation>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFindAllyAttackLocation>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFindAttackLocation>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFindHoldPositionAttackLocation>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFindLateralAttackLocation>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorSetBlackboardData>();
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::CopyKV<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::CopyKV<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::CopyKV<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::CopyKV<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const *);
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFindAttackLocation>();
template CombatPathingGoalPolicyFindAttackLocation * CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyFindAttackLocation>();
template CombatBehaviorContextFindAttackLocation * CombatBehaviorStack::GetObjectA<CombatBehaviorContextFindAttackLocation>(unsigned int) const;
template CombatBehaviorContextFindAttackLocation * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextFindAttackLocation>() const;
template CombatBehaviorContextFindAttackLocation * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextFindAttackLocation>() const;
template CombatBehaviorFindAllyAttackLocation * CombatBehaviorStack::GetObjectA<CombatBehaviorFindAllyAttackLocation>(unsigned int) const;
template CombatBehaviorFindAttackLocation * CombatBehaviorStack::GetObjectA<CombatBehaviorFindAttackLocation>(unsigned int) const;
template CombatBehaviorFindHoldPositionAttackLocation * CombatBehaviorStack::GetObjectA<CombatBehaviorFindHoldPositionAttackLocation>(unsigned int) const;
template CombatBehaviorFindLateralAttackLocation * CombatBehaviorStack::GetObjectA<CombatBehaviorFindLateralAttackLocation>(unsigned int) const;
template CombatBehaviorSetBlackboardData * CombatBehaviorStack::GetObjectA<CombatBehaviorSetBlackboardData>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextFindAttackLocation>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextFindAttackLocation>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFindAllyAttackLocation>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFindAllyAttackLocation>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFindAttackLocation>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFindAttackLocation>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFindHoldPositionAttackLocation>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFindHoldPositionAttackLocation>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFindLateralAttackLocation>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFindLateralAttackLocation>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorSetBlackboardData>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorSetBlackboardData>();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, CombatNavmeshSearchNode const &)>(void (&)(unsigned int const &, CombatNavmeshSearchNode const &), bool);
template void CombatBlackboard::Set<AITimeStamp, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>(CombatBlackboardKey<AITimeStamp> const &, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, CombatNavmeshSearchNode const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, CombatNavmeshSearchNode const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::AutoRegisterCombatObject();
template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>::AutoRegisterCombatPathingRequestGeneric();
template AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>::AutoRegisterCombatPathingRequestGenericPath();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSScrapArray<BSTTuple<BGSWorldLocation, float>>::BSScrapArray();
template BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::BSTArray();
template BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>::BSTDefaultScatterTable(unsigned int);
template BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>::BSTDefaultScatterTable();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::BSTDerivedCreator();
template BSTHashMap<unsigned int, CombatNavmeshSearchNode, ::BSTDefaultScatterTable>::BSTHashMap(BSTHashMap<unsigned int, CombatNavmeshSearchNode, ::BSTDefaultScatterTable> const &);
template BSTHashMap<unsigned int, CombatNavmeshSearchNode, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::BSTHashMapBase(BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>> const &);
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTable<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, CombatNavmeshSearchNode>::BSTScatterTableDefaultKVStorage(unsigned int const &, CombatNavmeshSearchNode const &);
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, CombatNavmeshSearchNode const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> *);
template BSTTuple<BGSWorldLocation, float>::BSTTuple(BGSWorldLocation const &, float const &);
template CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp> *, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>::CombatBehaviorTreeNodeObject2(CombatBlackboardKey<AITimeStamp> *const &, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::CombatBehaviorTreeNodeObjectBase();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::CombatPathRequest(CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const &);
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(CombatPathingGoalPolicyFindAttackLocation const &, CombatPathingSearchPolicyStandard const &);
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationLocation const &, CombatFlagsT<__int64>);
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationLocation const &, CombatFlagsT<__int64>);
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationLocation const &, CombatFlagsT<__int64>);
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationLocation const &, CombatFlagsT<__int64>);
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(CombatPathingGoalPolicyFindAttackLocation const &, CombatPathingSearchPolicyStandard const &);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::CopyKV<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>> *);
template NiPointer<CombatAimController>::NiPointer(CombatAimController *);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>>::~AutoRegisterCombatObject();
template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>::~AutoRegisterCombatPathingRequestGeneric();
template AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>::~AutoRegisterCombatPathingRequestGenericPath();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>::~BSTDefaultScatterTable();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
template BSTHashMap<unsigned int, CombatNavmeshSearchNode, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::~CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp> *, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>::~CombatBehaviorTreeNodeObject2();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::~CombatBehaviorTreeNodeObjectBase();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel();
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::~CombatPathBuilderT();
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::~CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::~CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::~CombatPathingRequestGeneric();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template NiPointer<CombatAimController> & NiPointer<CombatAimController>::operator=(NiPointer<CombatAimController> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(CombatNavmeshSearchNode const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::CopyKV<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::operator()(unsigned int const &, CombatNavmeshSearchNode const &) const;
template void CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Abort(CombatBehaviorThread *) const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::Acquire(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> *);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template unsigned int BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::Build(CombatPath *);
template bool AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::BuildPath(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>) const;
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::BuildPath();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::BuildPath();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::BuildPath();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::BuildPath();
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::Clear(bool);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::CloneRequest();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> * CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CloneRequest();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, CombatNavmeshSearchNode const &);
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;
template BSPathingRequest * BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Create() const;
template CombatPathBuilder * CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateBuilder(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearch * CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template CombatPathingRequest * CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CreateRequest();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject2<CombatBehaviorSetBlackboardData, CombatBlackboardKey<AITimeStamp> *, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFindAllyAttackLocation>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFindAttackLocation>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFindHoldPositionAttackLocation>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFindLateralAttackLocation>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::Exit();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::FinishSearch();
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder *);
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>::GetBuffer() const;
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetBuilderType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::GetClassType();
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetClassType();
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>::GetMemberSize();
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::GetObjectExtraSize();
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const *);
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;
template BSPathingRequest * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::GetType() const;
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetType() const;
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *);
template void CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, CombatNavmeshSearchNode const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::QContainsKey(unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned int const &) const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::QCurrentNode() const;
template CombatPathingGoalPolicyFindAttackLocation & CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();
template CombatPathingGoalPolicyFindAttackLocation & CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatPathingGoalPolicyFindAttackLocation & CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, CombatNavmeshSearchNode>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::QMemberSize() const;
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template CombatNavmeshSearchNode const & BSTScatterTableDefaultKVStorage<unsigned int, CombatNavmeshSearchNode>::QValue() const;
template CombatNavmeshSearchNode const & BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::Queue(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::Release(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> *);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::Search();
template void CombatFlagsT<__int64>::Set(__int64, bool);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable<unsigned int, CombatNavmeshSearchNode>>>::SetAt(unsigned int const &, CombatNavmeshSearchNode const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, CombatNavmeshSearchNode const &);
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::SetRequest(CombatPathingRequest *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, CombatNavmeshSearchNode>::SetValue(CombatNavmeshSearchNode const &);
template void BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>::SetValue(CombatNavmeshSearchNode const &);
template void CombatFlagsT<__int64>::SetValue(unsigned int, __int64, __int64);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch *);
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::Start(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::StartSearch();
template void CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::DisplayRequestDebugText(CombatDebugText const &) const;
template char const * CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetRequestType();
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::Search();
#endif
