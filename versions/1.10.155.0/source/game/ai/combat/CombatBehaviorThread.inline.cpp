// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorThread.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorThread;
class __declspec(dllexport) CombatBehaviorTreeNode;
class __declspec(dllexport) CombatBehaviorStack;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortreenode.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::Add<CombatBehaviorTreeNode const *, unsigned int>(CombatBehaviorTreeNode const *, unsigned int);
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<CombatBehaviorThread *const &>(unsigned int, unsigned int, CombatBehaviorThread *const &);
template void BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::ConstructItems<CombatBehaviorTreeNode const *, unsigned int>(unsigned int, unsigned int, CombatBehaviorTreeNode const *, unsigned int);
template unsigned int Find<CombatBehaviorThread *, ArrayEqualFunctor<CombatBehaviorThread *, CombatBehaviorThread const *>, BSTSmallArrayHeapAllocator<32>, CombatBehaviorThread const *>(BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>> const &, CombatBehaviorThread const *const &, unsigned int, ArrayEqualFunctor<CombatBehaviorThread *, CombatBehaviorThread const *> const &);
template unsigned int Find<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>, CombatBehaviorThread const *>(BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>> const &, CombatBehaviorThread const *const &);
template unsigned int Find<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, TupleUtils::FirstObjectComparisonFunctor<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>, CombatBehaviorTreeNode const *>(BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>> const &, CombatBehaviorTreeNode const *const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<CombatBehaviorTreeNode const *, unsigned int> const &);
template CombatBehaviorContextBase * CombatBehaviorStack::GetObjectA<CombatBehaviorContextBase>(unsigned int) const;
template CombatBehaviorContextBase * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextBase>() const;
template bool IsInArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, TupleUtils::FirstObjectComparisonFunctor<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>, CombatBehaviorTreeNode const *>(BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>> const &, CombatBehaviorTreeNode const *const &, TupleUtils::FirstObjectComparisonFunctor<CombatBehaviorTreeNode const *, unsigned int> const &);
template BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>();
template BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>();
template BSTSmallArray<CombatBehaviorThread *, 4>::BSTSmallArray<CombatBehaviorThread *, 4>();
template BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>::BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>();
template BSTTuple<CombatBehaviorTreeNode const *, unsigned int>::BSTTuple(CombatBehaviorTreeNode const *const &, unsigned int const &);
template TupleUtils::FirstObjectComparisonFunctor<CombatBehaviorTreeNode const *, unsigned int>::FirstObjectComparisonFunctor<CombatBehaviorTreeNode const *, unsigned int>();
template BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::~BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>();
template BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::~BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>();
template BSTSmallArray<CombatBehaviorThread *, 4>::~BSTSmallArray<CombatBehaviorThread *, 4>();
template BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>::~BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>();
template CombatBehaviorThread *& BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int);
template CombatBehaviorThread *const & BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int) const;
template BSTTuple<CombatBehaviorTreeNode const *, unsigned int> & BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::operator[](unsigned int);
template bool ArrayEqualFunctor<CombatBehaviorThread *, CombatBehaviorThread const *>::operator()(CombatBehaviorThread *const &, CombatBehaviorThread const *const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<CombatBehaviorTreeNode const *, unsigned int>::operator()(BSTTuple<CombatBehaviorTreeNode const *, unsigned int> const &, CombatBehaviorTreeNode const *const &) const;
template unsigned int BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::Add(CombatBehaviorThread *const &);
template unsigned int BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::AddUninitialized();
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::Clear(bool);
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);
template struct Emit<const CombatBehaviorTreeNode * (CombatBehaviorThread::ObjectPtr::*)() const, &CombatBehaviorThread::ObjectPtr::GetBehaviorTreeNode>;
template BSTTuple<CombatBehaviorTreeNode const *, unsigned int> & BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::GetLast();
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<CombatBehaviorThread * (CombatBehaviorThread::ObjectPtr::*)() const, &CombatBehaviorThread::ObjectPtr::QThread>;
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::RemoveLast();

#ifdef BETAVERSION
template unsigned int Find<CombatBehaviorThread *, ArrayEqualFunctor<CombatBehaviorThread *, CombatBehaviorThread const *>, BSTArrayHeapAllocator, CombatBehaviorThread const *>(BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> const &, CombatBehaviorThread const *const &, unsigned int, ArrayEqualFunctor<CombatBehaviorThread *, CombatBehaviorThread const *> const &);
template unsigned int Find<CombatBehaviorThread *, BSTArrayHeapAllocator, CombatBehaviorThread const *>(BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> const &, CombatBehaviorThread const *const &);
#endif
