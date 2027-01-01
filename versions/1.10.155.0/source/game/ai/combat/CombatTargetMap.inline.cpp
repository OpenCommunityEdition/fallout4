// The inline functions and templates of headers that the original's compiler wrote out for CombatTargetMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatTargetLocation;
class __declspec(dllexport) CombatTargetLocationSearch;
class __declspec(dllexport) CombatTargetLocationSearchResult;
class __declspec(dllexport) CombatPathingRequest;
class __declspec(dllexport) CombatTargetLocationAngle;
class __declspec(dllexport) CombatTargetArc;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combattargetmap.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template void BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::ClearEach<BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *>>(BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *>>(BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<float, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<float, unsigned int> const &);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::ConstructItems<CombatTargetArc const &>(unsigned int, unsigned int, CombatTargetArc const &);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::ConstructItems<CombatTargetArc const &>(unsigned int, unsigned int, CombatTargetArc const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<CombatTargetReservation *>(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, CombatTargetReservation *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, CombatTargetReservation *const &)>(void (&)(unsigned int const &, CombatTargetReservation *const &), bool);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTargetLocationSearchResult>(BGSLoadGameBuffer *, CombatTargetLocationSearchResult *&);
template CombatTargetArc && std::move<CombatTargetArc &>(CombatTargetArc &);
template AutoRegisterCombatObject<CombatTargetLocation>::AutoRegisterCombatObject<CombatTargetLocation>();
template AutoRegisterCombatObject<CombatTargetLocationSearch>::AutoRegisterCombatObject<CombatTargetLocationSearch>();
template AutoRegisterCombatObject<CombatTargetLocationSearchResult>::AutoRegisterCombatObject<CombatTargetLocationSearchResult>();
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSScrapArray<BSTTuple<float, unsigned int>>::BSScrapArray(unsigned int);
template BSScrapArray<CombatTargetArc>::BSScrapArray<CombatTargetArc>();
template BSScrapArray<CombatTargetLocationAngle>::BSScrapArray<CombatTargetLocationAngle>();
template BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>();
template BSTArray<CombatTargetArc, BSScrapArrayAllocator>::BSTArray<CombatTargetArc, BSScrapArrayAllocator>();
template BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::BSTArray<CombatTargetArc, BSTArrayHeapAllocator>();
template BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>();
template BSTArrayConstIterator<CombatTargetArc>::BSTArrayConstIterator(CombatTargetArc const *);
template BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>::BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>();
template BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>();
template BSTHashMap<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable>::BSTHashMap<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>();
template BSTScatterTable<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation *>::BSTScatterTableDefaultKVStorage(unsigned int const &, CombatTargetReservation *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<CombatTargetMap, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<CombatTargetMap, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap, BSTSingletonSDMOpStaticBuffer<CombatTargetMap>>>::BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap, BSTSingletonSDMOpStaticBuffer<CombatTargetMap>>>();
template BSTSingletonSDMOpStaticBuffer<CombatTargetMap>::BSTSingletonSDMOpStaticBuffer<CombatTargetMap>();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> *);
template BSTTuple<float, unsigned int>::BSTTuple(float const &, unsigned int const &);
template BSTTuple<float, unsigned int>::BSTTuple(BSTTuple<float, unsigned int> const &);
template TupleUtils::FirstObjectSortingFunctor<float, unsigned int>::FirstObjectSortingFunctor<float, unsigned int>();
template NiPointer<CombatTargetLocation>::NiPointer(CombatTargetLocation *);
template AutoRegisterCombatObject<CombatTargetLocation>::~AutoRegisterCombatObject<CombatTargetLocation>();
template AutoRegisterCombatObject<CombatTargetLocationSearch>::~AutoRegisterCombatObject<CombatTargetLocationSearch>();
template AutoRegisterCombatObject<CombatTargetLocationSearchResult>::~AutoRegisterCombatObject<CombatTargetLocationSearchResult>();
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>();
template BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>();
template BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::~BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>();
template BSTArray<CombatTargetArc, BSScrapArrayAllocator>::~BSTArray<CombatTargetArc, BSScrapArrayAllocator>();
template BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::~BSTArray<CombatTargetArc, BSTArrayHeapAllocator>();
template BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::~BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>();
template BSTArrayConstIterator<CombatTargetArc>::~BSTArrayConstIterator<CombatTargetArc>();
template BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>::~BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>();
template BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::~BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::~BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::~BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>();
template BSTHashMap<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>();
template BSTScatterTable<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<CombatTargetMap, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<CombatTargetMap, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap, BSTSingletonSDMOpStaticBuffer<CombatTargetMap>>>::~BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap, BSTSingletonSDMOpStaticBuffer<CombatTargetMap>>>();
template BSTSingletonSDMOpStaticBuffer<CombatTargetMap>::~BSTSingletonSDMOpStaticBuffer<CombatTargetMap>();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerIntrusiveRefCount>();
template NiPointer<CombatTargetLocation> & NiPointer<CombatTargetLocation>::operator=(NiPointer<CombatTargetLocation> const &);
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
template int TupleUtils::FirstObjectSortingFunctor<float, unsigned int>::operator()(BSTTuple<float, unsigned int> const &, BSTTuple<float, unsigned int> const &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation *>::operator()(unsigned int const &, CombatTargetReservation *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, CombatTargetReservation *const &) const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::Acquire(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> *);
template unsigned int BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Add(CombatTargetArc &&);
template unsigned int BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Add(CombatTargetArc const &);
template unsigned int BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Add(CombatTargetArc &&);
template unsigned int BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Add(CombatTargetArc const &);
template unsigned int BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatTargetArc, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *, unsigned int const &, CombatTargetReservation *const &);
template CombatObjectBase * BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::Create() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::GetAt(unsigned int const &, CombatTargetReservation *&) const;
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, CombatTargetReservation *&) const;
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::Insert(unsigned int, unsigned int const &);
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<float, unsigned int> const &);
template bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Insert(unsigned int, CombatTargetArc &&);
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSTTuple<float, unsigned int>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, CombatTargetReservation *const &);
template unsigned int BSTArray<CombatTargetArc, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::QAllocSize() const;
template CombatTargetMap & BSTSingletonSDM<CombatTargetMap, BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatTargetMap & BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap, BSTSingletonSDMOpStaticBuffer<CombatTargetMap>>>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template CombatTargetReservation *const & BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation *>::QValue() const;
template CombatTargetReservation *const & BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::Release(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> *);
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::Remove(unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(unsigned int const &);
template bool BSTArray<CombatTargetArc, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable<unsigned int, CombatTargetReservation *>>>::SetAt(unsigned int const &, CombatTargetReservation *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, CombatTargetReservation *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation *>::SetValue(CombatTargetReservation *const &);
template void BSTScatterTableEntry<unsigned int, CombatTargetReservation *, BSTScatterTableDefaultKVStorage>::SetValue(CombatTargetReservation *const &);
template BSTArrayConstIterator<CombatTargetArc> BSTArray<CombatTargetArc, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<CombatTargetArc> BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<CombatTargetArc> BSTArray<CombatTargetArc, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<CombatTargetArc> BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::end() const;
