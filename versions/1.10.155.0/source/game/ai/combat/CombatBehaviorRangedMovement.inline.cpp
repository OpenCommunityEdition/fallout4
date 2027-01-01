// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedMovement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatRange;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatdefs.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Add<NiPoint3, float>(NiPoint3, float);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::ConstructItems<NiPoint3 const &>(unsigned int, unsigned int, NiPoint3 const &);
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::ConstructItems<NiPoint3, float>(unsigned int, unsigned int, NiPoint3, float);
template void CombatBehaviorStack::Deallocate<CombatBehaviorChangeResourcePriority>();
template CombatBehaviorChangeResourcePriority * CombatBehaviorStack::GetObjectA<CombatBehaviorChangeResourcePriority>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChangeResourcePriority>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChangeResourcePriority>();
template BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>();
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<80> *);
template BSTSmallArray<BSTTuple<NiPoint3, float>, 5>::BSTSmallArray<BSTTuple<NiPoint3, float>, 5>();
template BSTSmallArray<NiPoint3, 8>::BSTSmallArray<NiPoint3, 8>();
template BSTSmallArrayHeapAllocator<80>::BSTSmallArrayHeapAllocator<80>();
template TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>::SecondObjectSortingFunctor<NiPoint3, float>();
template BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::~BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>();
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::~BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>();
template BSTTuple<NiPoint3, float> & BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::operator[](unsigned int);
template NiPoint3 & BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::operator[](unsigned int);
template int TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>::operator()(BSTTuple<NiPoint3, float> const &, BSTTuple<NiPoint3, float> const &) const;
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::Add(NiPoint3 const &);
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::AddUninitialized();
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<80>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Clear(bool);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<80>::Deallocate();
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<80>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<80>::QBuffer();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<80>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Swap(unsigned int, unsigned int);
