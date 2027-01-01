// The inline functions and templates of headers that the original's compiler wrote out for CombatController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/istaticavoidnodemanager.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpositionmap.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combatviewcontroller.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatstate.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::Add<CombatArea *>(CombatArea *);
template unsigned int BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::Add<CombatObject *>(CombatObject *);
template unsigned int ArrayPartitionRecursive<CombatTargetSelector *, int (*)(CombatTargetSelector const *, CombatTargetSelector const *), BSTArrayHeapAllocator>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, int (*const &)(CombatTargetSelector const *, CombatTargetSelector const *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<CombatTargetSelector *, int (*)(CombatTargetSelector const *, CombatTargetSelector const *), BSTArrayHeapAllocator>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, int (*const &)(CombatTargetSelector const *, CombatTargetSelector const *), unsigned int, unsigned int);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::ClearEach<BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>(BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>(BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::ConstructItems<CombatAimController *const &>(unsigned int, unsigned int, CombatAimController *const &);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::ConstructItems<CombatTargetSelector *const &>(unsigned int, unsigned int, CombatTargetSelector *const &);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::ConstructItems<CombatViewController *const &>(unsigned int, unsigned int, CombatViewController *const &);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::ConstructItems<CombatDelegateBase const &>(unsigned int, unsigned int, CombatDelegateBase const &);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::ConstructItems<CombatArea *>(unsigned int, unsigned int, CombatArea *);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::ConstructItems<CombatObject *>(unsigned int, unsigned int, CombatObject *);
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
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, CombatBehaviorTree const *const &)>(void (&)(BSFixedString const &, CombatBehaviorTree const *const &), bool);
template bool CombatEventSource::Notify<CombatActorHitEvent>(CombatActorHitEvent const &);
template bool CombatEventSource::Notify<CombatAreaChangedEvent>(CombatAreaChangedEvent const &);
template bool CombatEventSource::Notify<CombatMeleeAttackEvent>(CombatMeleeAttackEvent const &);
template bool CombatEventSource::Notify<CombatProjectileFiredEvent>(CombatProjectileFiredEvent const &);
template bool CombatEventSource::NotifyInternal<CombatActorHitEvent const>(CombatActorHitEvent const &);
template bool CombatEventSource::NotifyInternal<CombatAreaChangedEvent const>(CombatAreaChangedEvent const &);
template bool CombatEventSource::NotifyInternal<CombatMeleeAttackEvent const>(CombatMeleeAttackEvent const &);
template bool CombatEventSource::NotifyInternal<CombatProjectileFiredEvent const>(CombatProjectileFiredEvent const &);
template void CombatEventSource::Register<CombatPathStartedEvent const>(CombatDelegate<void (CombatPathStartedEvent const &)> const &);
template void CombatEventSource::Register<CombatPathStateChangeEvent const>(CombatDelegate<void (CombatPathStateChangeEvent const &)> const &);
template void CombatEventSource::Unregister<CombatPathStartedEvent const>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatPathStateChangeEvent const>(CombatPtr const &);
template BSScrapArray<BSPathingStart>::BSScrapArray<BSPathingStart>();
template BSTArray<CombatAimController *, BSTArrayHeapAllocator>::BSTArray<CombatAimController *, BSTArrayHeapAllocator>();
template BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>();
template BSTArray<CombatViewController *, BSTArrayHeapAllocator>::BSTArray<CombatViewController *, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>();
template BSTArray<BSPathingStart, BSScrapArrayAllocator>::BSTArray<BSPathingStart, BSScrapArrayAllocator>();
template BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>();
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
template BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>();
template BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>::BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>();
template BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>::BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>();
template BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable>::BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable>();
template BSTHashMap<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable>::BSTHashMap<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable>();
template BSTHashMap<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable>::BSTHashMap<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>();
template BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTable<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTable<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, CombatBehaviorTree const *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonImplicit<CombatBehaviorTreeManager>::BSTSingletonImplicit<CombatBehaviorTreeManager>();
template BSTSmallArray<CombatDelegateBase, 16>::BSTSmallArray<CombatDelegateBase, 16>();
template BSTSmallArrayHeapAllocator<384>::BSTSmallArrayHeapAllocator<384>();
template NiPointer<CombatArea>::NiPointer(NiPointer<CombatArea> const &);
template NiPointer<CombatArea>::NiPointer(CombatArea *);
template NiPointer<CombatArea>::NiPointer<CombatArea>();
template NiPointer<CombatObject>::NiPointer(CombatObject *);
template NiPointer<CombatObject>::NiPointer<CombatObject>();
template NiPointer<CombatTargetSelector>::NiPointer<CombatTargetSelector>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(CombatBehaviorTree const **);
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> const *);
template BSTArray<CombatAimController *, BSTArrayHeapAllocator>::~BSTArray<CombatAimController *, BSTArrayHeapAllocator>();
template BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::~BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>();
template BSTArray<CombatViewController *, BSTArrayHeapAllocator>::~BSTArray<CombatViewController *, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>();
template BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::~BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>();
template BSTArrayConstIterator<CombatAimController *>::~BSTArrayConstIterator<CombatAimController *>();
template BSTArrayConstIterator<CombatViewController *>::~BSTArrayConstIterator<CombatViewController *>();
template BSTArrayConstIterator<StaticAvoidNode>::~BSTArrayConstIterator<StaticAvoidNode>();
template BSTArrayConstIterator<BSPathingNode>::~BSTArrayConstIterator<BSPathingNode>();
template BSTArrayConstIterator<BSPathingStart>::~BSTArrayConstIterator<BSPathingStart>();
template BSTArrayIterator<CombatAimController *>::~BSTArrayIterator<CombatAimController *>();
template BSTArrayIterator<CombatViewController *>::~BSTArrayIterator<CombatViewController *>();
template BSTArrayIterator<StaticAvoidNode>::~BSTArrayIterator<StaticAvoidNode>();
template BSTArrayIterator<BSPathingStart>::~BSTArrayIterator<BSPathingStart>();
template BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::~BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>();
template BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>::~BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>();
template BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>::~BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>();
template BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable>();
template BSTHashMap<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable>::~BSTHashMap<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable>();
template BSTHashMap<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable>::~BSTHashMap<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>();
template BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTable<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTable<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree *>::~BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree *>();
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::~BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>();
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonImplicit<CombatBehaviorTreeManager>::~BSTSingletonImplicit<CombatBehaviorTreeManager>();
template BSTSmallArray<CombatDelegateBase, 16>::~BSTSmallArray<CombatDelegateBase, 16>();
template NiPointer<CombatArea>::~NiPointer<CombatArea>();
template NiPointer<CombatObject>::~NiPointer<CombatObject>();
template NiPointer<CombatTargetSelector>::~NiPointer<CombatTargetSelector>();
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template NiPointer<CombatArea> & NiPointer<CombatArea>::operator=(CombatArea *);
template NiPointer<CombatObject> & NiPointer<CombatObject>::operator=(CombatObject *);
template NiPointer<CombatTargetSelector> & NiPointer<CombatTargetSelector>::operator=(CombatTargetSelector *);
template bool NiPointer<CombatArea>::operator==(CombatArea *) const;
template bool NiPointer<CombatObject>::operator==(CombatObject *) const;
template bool BSTArrayConstIterator<CombatAimController *>::operator!=(BSTArrayConstIterator<CombatAimController *> const &) const;
template bool BSTArrayConstIterator<CombatViewController *>::operator!=(BSTArrayConstIterator<CombatViewController *> const &) const;
template bool BSTArrayConstIterator<StaticAvoidNode>::operator!=(BSTArrayConstIterator<StaticAvoidNode> const &) const;
template bool BSTArrayConstIterator<BSPathingNode>::operator!=(BSTArrayConstIterator<BSPathingNode> const &) const;
template bool BSTArrayConstIterator<BSPathingStart>::operator!=(BSTArrayConstIterator<BSPathingStart> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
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
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<CombatDelegateBase, CombatDelegateBase>::operator()(CombatDelegateBase const &, CombatDelegateBase const &) const;
template void CombatDelegate<void (CombatActorHitEvent const &)>::operator()(CombatActorHitEvent const &) const;
template void CombatDelegate<void (CombatAreaChangedEvent const &)>::operator()(CombatAreaChangedEvent const &) const;
template void CombatDelegate<void (CombatMeleeAttackEvent const &)>::operator()(CombatMeleeAttackEvent const &) const;
template void CombatDelegate<void (CombatProjectileFiredEvent const &)>::operator()(CombatProjectileFiredEvent const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(BSFixedString const &, CombatBehaviorTree const *const &) const;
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
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<384>::Allocate(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::Clear(bool);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<384>::Deallocate();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template CombatAimController *const & BSTArray<CombatAimController *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<CombatArea> const & BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::GetAt(BSFixedString const &, CombatBehaviorTree const *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, CombatBehaviorTree const *&) const;
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, CombatBehaviorTree const *const &);
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<384>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<384>::QBuffer();
template unsigned int CombatEventT<CombatAreaChangedEvent>::QEventID();
template unsigned int CombatEventT<CombatPathStartedEvent>::QEventID();
template unsigned int CombatEventT<CombatPathStateChangeEvent>::QEventID();
template unsigned int CombatEventT<CombatProjectileFiredEvent>::QEventID();
template CombatBehaviorTreeManager & BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance();
template CombatPositionMap & BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>::QInstance();
template StaticAvoidNodeManager & BSTSingletonSDM<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatPositionMap & BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap, BSTSingletonSDMOpStaticBuffer<CombatPositionMap>>>::QInstance();
template StaticAvoidNodeManager & BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>::QInstance();
template CombatPositionMap *& BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap, BSTSingletonSDMOpStaticBuffer<CombatPositionMap>>>::QInstancePtr();
template StaticAvoidNodeManager *& BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>::QInstancePtr();
template BSNavmeshInfo const *const & BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, StaticAvoidNodeArray *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::QKey() const;
template BSNavmeshInfo const *const & BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTDefaultScatterTable<BSNavmeshInfo const *, StaticAvoidNodeArray *>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template struct Emit<bool (CombatAreaHoldPosition::Area::*)() const, &CombatAreaHoldPosition::Area::QValid>;
template StaticAvoidNodeArray *const & BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, StaticAvoidNodeArray *>::QValue() const;
template CombatBehaviorTree *const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree *>::QValue() const;
template CombatBehaviorTree const *const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::QValue() const;
template StaticAvoidNodeArray *const & BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>::QValue() const;
template CombatBehaviorTree *const & BSTScatterTableEntry<BSFixedString, CombatBehaviorTree *, BSTScatterTableDefaultKVStorage>::QValue() const;
template CombatBehaviorTree const *const & BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<CombatArea>::Release(CombatArea *);
template void NiPointer<CombatObject>::Release(CombatObject *);
template void NiPointer<CombatTargetSelector>::Release(CombatTargetSelector *);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::RemoveAt(BSFixedString const &, CombatBehaviorTree const *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSFixedString const &, CombatBehaviorTree const *&);
template void CombatFlagsT<short>::Set(short, bool);
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBehaviorTree const *, BSTDefaultScatterTable<BSFixedString, CombatBehaviorTree const *>>>::SetAt(BSFixedString const &, CombatBehaviorTree const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, CombatBehaviorTree const *const &);
template bool BSTArray<CombatAimController *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatViewController *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, CombatBehaviorTree const *>::SetValue(CombatBehaviorTree const *const &);
template void BSTScatterTableEntry<BSFixedString, CombatBehaviorTree const *, BSTScatterTableDefaultKVStorage>::SetValue(CombatBehaviorTree const *const &);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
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
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::CopyTo<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>> &) const;
template BSTArrayConstIterator<CombatTargetSelector *>::BSTArrayConstIterator(CombatTargetSelector *const *);
template BSTArrayConstIterator<NiPointer<CombatArea>>::BSTArrayConstIterator(NiPointer<CombatArea> const *);
template BSTArrayIterator<CombatTargetSelector *>::BSTArrayIterator(CombatTargetSelector **);
template BSTArrayIterator<NiPointer<CombatArea>>::BSTArrayIterator(NiPointer<CombatArea> *);
template BSTArrayConstIterator<CombatTargetSelector *>::~BSTArrayConstIterator<CombatTargetSelector *>();
template BSTArrayConstIterator<NiPointer<CombatArea>>::~BSTArrayConstIterator<NiPointer<CombatArea>>();
template BSTArrayIterator<CombatTargetSelector *>::~BSTArrayIterator<CombatTargetSelector *>();
template BSTArrayIterator<NiPointer<CombatArea>>::~BSTArrayIterator<NiPointer<CombatArea>>();
template bool BSTArrayConstIterator<CombatTargetSelector *>::operator!=(BSTArrayConstIterator<CombatTargetSelector *> const &) const;
template bool BSTArrayConstIterator<NiPointer<CombatArea>>::operator!=(BSTArrayConstIterator<NiPointer<CombatArea>> const &) const;
template UnreachableLocation const & BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatTargetSelector *& BSTArrayIterator<CombatTargetSelector *>::operator*() const;
template NiPointer<CombatArea> & BSTArrayIterator<NiPointer<CombatArea>>::operator*() const;
template BSTArrayIterator<CombatTargetSelector *> & BSTArrayIterator<CombatTargetSelector *>::operator++();
template BSTArrayIterator<NiPointer<CombatArea>> & BSTArrayIterator<NiPointer<CombatArea>>::operator++();
template CombatUnreachableTarget const & BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<CombatBlackboardMemberBase const *, unsigned int, BSTDefaultScatterTable<CombatBlackboardMemberBase const *, unsigned int>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTArrayIterator<CombatTargetSelector *> BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<CombatArea>> BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<CombatTargetSelector *> BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<CombatArea>> BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::end();
#endif
