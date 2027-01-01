// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorThread.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorThread;
class __declspec(dllexport) CombatBehaviorStack;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<CombatBehaviorThread *const &>(unsigned int, unsigned int, CombatBehaviorThread *const &);
template unsigned int Find<CombatBehaviorThread *, ArrayEqualFunctor<CombatBehaviorThread *, CombatBehaviorThread const *>, BSTSmallArrayHeapAllocator<32>, CombatBehaviorThread const *>(BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>> const &, CombatBehaviorThread const *const &, unsigned int, ArrayEqualFunctor<CombatBehaviorThread *, CombatBehaviorThread const *> const &);
template unsigned int Find<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>, CombatBehaviorThread const *>(BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>> const &, CombatBehaviorThread const *const &);
template BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>();
template BSTSmallArray<CombatBehaviorThread *, 4>::BSTSmallArray<CombatBehaviorThread *, 4>();
template BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::~BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>();
template BSTSmallArray<CombatBehaviorThread *, 4>::~BSTSmallArray<CombatBehaviorThread *, 4>();
template CombatBehaviorThread *& BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int);
template CombatBehaviorThread *const & BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<CombatBehaviorThread *, CombatBehaviorThread const *>::operator()(CombatBehaviorThread *const &, CombatBehaviorThread const *const &) const;
template unsigned int BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::Add(CombatBehaviorThread *const &);
template unsigned int BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<CombatBehaviorThread * (CombatBehaviorThread::ObjectPtr::*)() const, &CombatBehaviorThread::ObjectPtr::QThread>;
template void BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::Remove(unsigned int, unsigned int);
