// The inline functions and templates of headers that the original's compiler wrote out for CombatController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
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
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpositionmap.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combatviewcontroller.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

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
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::ConstructItems<CombatAimController *const &>(unsigned int, unsigned int, CombatAimController *const &);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::ConstructItems<CombatTargetSelector *const &>(unsigned int, unsigned int, CombatTargetSelector *const &);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::ConstructItems<CombatViewController *const &>(unsigned int, unsigned int, CombatViewController *const &);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::ConstructItems<CombatDelegateBase const &>(unsigned int, unsigned int, CombatDelegateBase const &);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::ConstructItems<CombatArea *>(unsigned int, unsigned int, CombatArea *);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::ConstructItems<CombatObject *>(unsigned int, unsigned int, CombatObject *);
template unsigned int Find<CombatAimController *, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> const &, CombatAimController *const &);
template unsigned int Find<CombatTargetSelector *, ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *>, BSTArrayHeapAllocator, CombatTargetSelector *>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> const &, CombatTargetSelector *const &, unsigned int, ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *> const &);
template unsigned int Find<CombatViewController *, ArrayEqualFunctor<CombatViewController *, CombatViewController *>, BSTArrayHeapAllocator, CombatViewController *>(BSTArray<CombatViewController *, BSTArrayHeapAllocator> const &, CombatViewController *const &, unsigned int, ArrayEqualFunctor<CombatViewController *, CombatViewController *> const &);
template unsigned int Find<CombatViewController *, BSTArrayHeapAllocator, CombatViewController *>(BSTArray<CombatViewController *, BSTArrayHeapAllocator> const &, CombatViewController *const &);
template unsigned int Find<NiPointer<CombatArea>, ArrayEqualFunctor<NiPointer<CombatArea>, CombatArea *>, BSTArrayHeapAllocator, CombatArea *>(BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> const &, CombatArea *const &, unsigned int, ArrayEqualFunctor<NiPointer<CombatArea>, CombatArea *> const &);
template unsigned int Find<NiPointer<CombatArea>, BSTArrayHeapAllocator, CombatArea *>(BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> const &, CombatArea *const &);
template unsigned int Find<NiPointer<CombatObject>, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *>, BSTArrayHeapAllocator, CombatObject *>(BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> const &, CombatObject *const &, unsigned int, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &)>(void (&)(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &), bool);
template void QuickSort<CombatTargetSelector *, int (*)(CombatTargetSelector const *, CombatTargetSelector const *), BSTArrayHeapAllocator>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, int (*const &)(CombatTargetSelector const *, CombatTargetSelector const *));
template bool RemoveFirstEqual<CombatAimController *, ArrayEqualFunctor<CombatAimController *, CombatAimController *>, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> &, CombatAimController *const &, ArrayEqualFunctor<CombatAimController *, CombatAimController *> const &);
template bool RemoveFirstEqual<CombatAimController *, BSTArrayHeapAllocator, CombatAimController *>(BSTArray<CombatAimController *, BSTArrayHeapAllocator> &, CombatAimController *const &);
template bool RemoveFirstEqual<CombatTargetSelector *, ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *>, BSTArrayHeapAllocator, CombatTargetSelector *>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, CombatTargetSelector *const &, ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *> const &);
template bool RemoveFirstEqual<CombatTargetSelector *, BSTArrayHeapAllocator, CombatTargetSelector *>(BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> &, CombatTargetSelector *const &);
template bool RemoveFirstEqual<CombatViewController *, ArrayEqualFunctor<CombatViewController *, CombatViewController *>, BSTArrayHeapAllocator, CombatViewController *>(BSTArray<CombatViewController *, BSTArrayHeapAllocator> &, CombatViewController *const &, ArrayEqualFunctor<CombatViewController *, CombatViewController *> const &);
template bool RemoveFirstEqual<CombatViewController *, BSTArrayHeapAllocator, CombatViewController *>(BSTArray<CombatViewController *, BSTArrayHeapAllocator> &, CombatViewController *const &);
template bool RemoveFirstEqual<NiPointer<CombatObject>, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *>, BSTArrayHeapAllocator, CombatObject *>(BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> &, CombatObject *const &, ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *> const &);
template bool RemoveFirstEqual<NiPointer<CombatObject>, BSTArrayHeapAllocator, CombatObject *>(BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> &, CombatObject *const &);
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
template BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable>::BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>();
template BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonImplicit<CombatBehaviorTreeManager>::BSTSingletonImplicit<CombatBehaviorTreeManager>();
template BSTSmallArray<CombatDelegateBase, 16>::BSTSmallArray<CombatDelegateBase, 16>();
template BSTSmallArrayHeapAllocator<384>::BSTSmallArrayHeapAllocator<384>();
template NiPointer<CombatArea>::NiPointer(NiPointer<CombatArea> const &);
template NiPointer<CombatArea>::NiPointer(CombatArea *);
template NiPointer<CombatArea>::NiPointer<CombatArea>();
template NiPointer<CombatObject>::NiPointer(CombatObject *);
template NiPointer<CombatObject>::NiPointer<CombatObject>();
template NiPointer<CombatTargetSelector>::NiPointer<CombatTargetSelector>();
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> const *);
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
template BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>();
template BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonImplicit<CombatBehaviorTreeManager>::~BSTSingletonImplicit<CombatBehaviorTreeManager>();
template NiPointer<CombatArea>::~NiPointer<CombatArea>();
template NiPointer<CombatObject>::~NiPointer<CombatObject>();
template NiPointer<CombatTargetSelector>::~NiPointer<CombatTargetSelector>();
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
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
template bool ArrayEqualFunctor<CombatAimController *, CombatAimController *>::operator()(CombatAimController *const &, CombatAimController *const &) const;
template bool ArrayEqualFunctor<CombatTargetSelector *, CombatTargetSelector *>::operator()(CombatTargetSelector *const &, CombatTargetSelector *const &) const;
template bool ArrayEqualFunctor<CombatViewController *, CombatViewController *>::operator()(CombatViewController *const &, CombatViewController *const &) const;
template bool ArrayEqualFunctor<NiPointer<CombatArea>, CombatArea *>::operator()(NiPointer<CombatArea> const &, CombatArea *const &) const;
template bool ArrayEqualFunctor<NiPointer<CombatObject>, CombatObject *>::operator()(NiPointer<CombatObject> const &, CombatObject *const &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::operator()(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *);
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
template bool BSTSmallArrayHeapAllocator<384>::Allocate(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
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
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<384>::Deallocate();
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template CombatAimController *const & BSTArray<CombatAimController *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<CombatArea> const & BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage> const *);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &);
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<384>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<384>::QBuffer();
template CombatBehaviorTreeManager & BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance();
template CombatPositionMap & BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>::QInstance();
template StaticAvoidNodeManager & BSTSingletonSDM<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatPositionMap & BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap, BSTSingletonSDMOpStaticBuffer<CombatPositionMap>>>::QInstance();
template StaticAvoidNodeManager & BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>::QInstance();
template CombatPositionMap *& BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap, BSTSingletonSDMOpStaticBuffer<CombatPositionMap>>>::QInstancePtr();
template StaticAvoidNodeManager *& BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>::QInstancePtr();
template BSNavmeshInfo const *const & BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, StaticAvoidNodeArray *>::QKey() const;
template BSNavmeshInfo const *const & BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTDefaultScatterTable<BSNavmeshInfo const *, StaticAvoidNodeArray *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template struct Emit<bool (CombatAreaHoldPosition::Area::*)() const, &CombatAreaHoldPosition::Area::QValid>;
template StaticAvoidNodeArray *const & BSTScatterTableDefaultKVStorage<BSNavmeshInfo const *, StaticAvoidNodeArray *>::QValue() const;
template StaticAvoidNodeArray *const & BSTScatterTableEntry<BSNavmeshInfo const *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<384>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void NiPointer<CombatArea>::Release(CombatArea *);
template void NiPointer<CombatObject>::Release(CombatObject *);
template void NiPointer<CombatTargetSelector>::Release(CombatTargetSelector *);
template void BSTArray<CombatAimController *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<CombatViewController *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void CombatFlagsT<short>::Set(short, bool);
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::SetAllocSize(unsigned int);
template bool BSTArray<CombatAimController *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatViewController *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::SetSize(unsigned int);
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
