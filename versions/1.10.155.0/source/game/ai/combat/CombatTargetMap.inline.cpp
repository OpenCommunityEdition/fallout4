// The inline functions and templates of headers that the original's compiler wrote out for CombatTargetMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatTargetArc;
class __declspec(dllexport) CombatTargetLocation;
class __declspec(dllexport) CombatTargetLocationAngle;
struct __declspec(dllexport) CombatTargetLocationData;
class __declspec(dllexport) CombatTargetLocationSearch;
class __declspec(dllexport) CombatTargetLocationSearchResult;
class __declspec(dllexport) CombatPathBuilder;
class __declspec(dllexport) CombatPathingGoalPolicyFindTargetLocation;
class __declspec(dllexport) CombatPathingRequest;
class __declspec(dllexport) CombatNavmeshSearch;
#ifdef BETAVERSION
class __declspec(dllexport) BSDiskConstructor;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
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
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatsharedpath.inl"
#include "game/ai/combat/combattargetmap.h"
#include "game/ai/combat/combattunnelpath.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bsmain/bsshapeconstructor.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::Add<unsigned int, float, float, NiPoint3>(unsigned int, float, float, NiPoint3);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::ClearEach<BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *>>(BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *>>(BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<float, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<float, unsigned int> const &);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::ConstructItems<CombatTargetArc const &>(unsigned int, unsigned int, CombatTargetArc const &);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::ConstructItems<CombatTargetArc const &>(unsigned int, unsigned int, CombatTargetArc const &);
template void BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::ConstructItems<unsigned int, float, float, NiPoint3>(unsigned int, unsigned int, unsigned int, float, float, NiPoint3);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int FindFirstGreaterEqualSorted<unsigned int, ArrayQuickSortFunctor<unsigned int>, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &, ArrayQuickSortFunctor<unsigned int> const &);
template unsigned int FindFirstGreaterEqualSorted<unsigned int, ArrayQuickSortFunctor<unsigned int>, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &, ArrayQuickSortFunctor<unsigned int> const &, bool &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, unsigned int>, TupleUtils::FirstObjectSortingFunctor<float, unsigned int>, BSScrapArrayAllocator, BSTTuple<float, unsigned int>>(BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator> const &, BSTTuple<float, unsigned int> const &, TupleUtils::FirstObjectSortingFunctor<float, unsigned int> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, unsigned int>, TupleUtils::FirstObjectSortingFunctor<float, unsigned int>, BSScrapArrayAllocator, BSTTuple<float, unsigned int>>(BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator> const &, BSTTuple<float, unsigned int> const &, TupleUtils::FirstObjectSortingFunctor<float, unsigned int> const &, bool &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<CombatTargetReservation *>(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, CombatTargetReservation *&) const;
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> const>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> const *);
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFindTargetLocation>();
template CombatPathingGoalPolicyFindTargetLocation * CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyFindTargetLocation>();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, CombatTargetReservation *const &)>(void (&)(unsigned int const &, CombatTargetReservation *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *>>(BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *> &, bool);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTargetLocationSearchResult>(BGSLoadGameBuffer *, CombatTargetLocationSearchResult *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, CombatTargetReservation *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, CombatTargetReservation *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedFind<unsigned int, ArrayQuickSortFunctor<unsigned int>, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &, ArrayQuickSortFunctor<unsigned int> const &);
template unsigned int SortedFind<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &);
template unsigned int SortedInsert<unsigned int, ArrayQuickSortFunctor<unsigned int>, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &, unsigned int const &, ArrayQuickSortFunctor<unsigned int> const &);
template unsigned int SortedInsert<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &, unsigned int const &);
template unsigned int SortedInsert<BSTTuple<float, unsigned int>, TupleUtils::FirstObjectSortingFunctor<float, unsigned int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator> &, BSTTuple<float, unsigned int> const &, TupleUtils::FirstObjectSortingFunctor<float, unsigned int> const &);
template CombatTargetArc && std::move<CombatTargetArc &>(CombatTargetArc &);
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetLocation>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetLocationSearch>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetLocationSearchResult>::AutoRegisterCombatObject();
template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationActor>::AutoRegisterCombatPathingRequestGeneric();
template AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationActor>::AutoRegisterCombatPathingRequestGenericPath();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSScrapArray<BSTTuple<float, unsigned int>>::BSScrapArray(unsigned int);
template BSScrapArray<CombatTargetArc>::BSScrapArray();
template BSScrapArray<CombatTargetLocationAngle>::BSScrapArray();
template BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatTargetArc, BSScrapArrayAllocator>::BSTArray();
template BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<CombatTargetArc>::BSTArrayConstIterator(CombatTargetArc const *);
template BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>::BSTDefaultScatterTable();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::BSTDerivedCreator();
template BSTHashMap<unsigned int, CombatTargetReservation *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation *>::BSTScatterTableDefaultKVStorage(unsigned int const &, CombatTargetReservation *const &);
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, CombatTargetReservation *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<CombatTargetMap, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap, BSTSingletonSDMOpStaticBuffer<CombatTargetMap>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CombatTargetMap>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> *);
template BSTTuple<float, unsigned int>::BSTTuple(float const &, unsigned int const &);
template BSTTuple<float, unsigned int>::BSTTuple(BSTTuple<float, unsigned int> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(CombatPathingGoalPolicyFindTargetLocation const &, CombatPathingSearchPolicyStandard const &);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();
template TupleUtils::FirstObjectSortingFunctor<float, unsigned int>::FirstObjectSortingFunctor();
template NiPointer<CombatTargetLocation>::NiPointer(CombatTargetLocation *);
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetLocation>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetLocationSearch>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetLocationSearchResult>::~AutoRegisterCombatObject();
template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationActor>::~AutoRegisterCombatPathingRequestGeneric();
template AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationActor>::~AutoRegisterCombatPathingRequestGenericPath();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatTargetArc, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<CombatTargetArc>::~BSTArrayConstIterator();
template BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>::~BSTDefaultScatterTable();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::~BSTDerivedCreator();
template BSTHashMap<unsigned int, CombatTargetReservation *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<CombatTargetMap, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap, BSTSingletonSDMOpStaticBuffer<CombatTargetMap>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CombatTargetMap>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel();
template CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::~CombatPathBuilderT();
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::~CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::~CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::~CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::~CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::~CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::~CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::~CombatPathingRequestGeneric();
template NiPointer<CombatTargetLocation> & NiPointer<CombatTargetLocation>::operator=(NiPointer<CombatTargetLocation> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(CombatTargetReservation *const &);
template bool BSTArrayConstIterator<CombatTargetArc>::operator!=(BSTArrayConstIterator<CombatTargetArc> const &) const;
template bool NiPointer<CombatTargetLocation>::operator!=(CombatTargetLocation *) const;
template BSTTuple<float, unsigned int> & BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<float, unsigned int> const & BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CombatTargetLocationData & BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatTargetArc & BSTArray<CombatTargetArc, BSScrapArrayAllocator>::operator[](unsigned int);
template CombatTargetArc & BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatTargetArc const & BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatTargetLocationAngle & BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::operator[](unsigned int);
template CombatTargetArc const & BSTArrayConstIterator<CombatTargetArc>::operator*() const;
template BSTArrayConstIterator<CombatTargetArc> & BSTArrayConstIterator<CombatTargetArc>::operator++();
template int ArrayQuickSortFunctor<unsigned int>::operator()(unsigned int const &, unsigned int const &) const;
template int TupleUtils::FirstObjectSortingFunctor<float, unsigned int>::operator()(BSTTuple<float, unsigned int> const &, BSTTuple<float, unsigned int> const &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *>::operator()(unsigned int const &, CombatTargetReservation *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, CombatTargetReservation *const &) const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::Acquire(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> *);
template unsigned int BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Add(CombatTargetArc &&);
template unsigned int BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Add(CombatTargetArc const &);
template unsigned int BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Add(CombatTargetArc &&);
template unsigned int BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Add(CombatTargetArc const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template unsigned int BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatTargetArc, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::Build(CombatPath *);
template bool AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::BuildPath(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>) const;
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::BuildPath();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::BuildPath();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::BuildPath();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::BuildPath();
template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::Clear(bool);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::CloneRequest();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> * CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CloneRequest();
template void BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, CombatTargetReservation *const &);
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CopyTo(BSPathingRequest *) const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Create() const;
template BSPathingRequest * BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::Create() const;
template CombatPathBuilder * CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CreateBuilder(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearch * CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template CombatPathingRequest * CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CreateRequest();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::FinishSearch();
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::GetAt(unsigned int const &, CombatTargetReservation *&) const;
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, CombatTargetReservation *&) const;
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetBuilderType() const;
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetClassType();
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetClassType();
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetClassType();
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetClassType();
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetObjectType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetObjectType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetObjectType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetObjectType() const;
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathRequest(unsigned int);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathType() const;
template BSPathingRequest * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetPathingRequest() const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetRequest() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetRequestType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetRequestType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetRequestType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::GetRequestType() const;
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetType() const;
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::Insert(unsigned int, unsigned int const &);
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<float, unsigned int> const &);
template bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Insert(unsigned int, CombatTargetArc &&);
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer *);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, CombatTargetReservation *const &);
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatPathingRequest::*)() const, &CombatPathingRequest::QActor>;
template unsigned int BSTArray<CombatTargetArc, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::QAllocSize() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::QCurrentNode() const;
template CombatPathingGoalPolicyFindTargetLocation & CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();
template CombatPathingGoalPolicyFindTargetLocation & CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatPathingGoalPolicyFindTargetLocation & CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatTargetMap & BSTSingletonSDM<CombatTargetMap, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatTargetMap & BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap, BSTSingletonSDMOpStaticBuffer<CombatTargetMap>>>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatTargetLocation::*)() const, &CombatTargetLocation::QOwner>;
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template CombatTargetReservation *const & BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation *>::QValue() const;
template CombatTargetReservation *const & BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::Queue(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::QueueRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::QueueRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::QueueRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::QueueRequest();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::Release(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> *);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::Remove(unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(unsigned int const &);
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer *) const;
template bool BSTArray<CombatTargetArc, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::SetAt(unsigned int const &, CombatTargetReservation *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, CombatTargetReservation *const &);
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::SetRequest(CombatPathingRequest *);
template bool BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatTargetArc, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation *>::SetValue(CombatTargetReservation *const &);
template void BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>::SetValue(CombatTargetReservation *const &);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SetupDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SetupDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SetupDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SetupDestination();
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SetupRequest();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SetupRequest();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SetupRequest();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::SetupRequest();
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch *);
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::Start(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::StartRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::StartRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::StartRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::StartRequest();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::StartSearch();
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::UpdateDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::UpdateDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::UpdateDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::UpdateDestination();
template BSTArrayConstIterator<CombatTargetArc> BSTArray<CombatTargetArc, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<CombatTargetArc> BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<CombatTargetArc> BSTArray<CombatTargetArc, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<CombatTargetArc> BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::CopyTo<CombatTargetArc, BSScrapArrayAllocator>(BSTArray<CombatTargetArc, BSScrapArrayAllocator> &) const;
template bool BSTArray<CombatTargetArc, BSScrapArrayAllocator>::CopyTo<CombatTargetArc, BSTArrayHeapAllocator>(BSTArray<CombatTargetArc, BSTArrayHeapAllocator> &) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::DisplayRequestDebugText(CombatDebugText const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage> const *);
template char const * CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetRequestType();
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::GetValue(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, CombatTargetReservation *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, CombatTargetReservation *&) const;
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::Search();
#endif
