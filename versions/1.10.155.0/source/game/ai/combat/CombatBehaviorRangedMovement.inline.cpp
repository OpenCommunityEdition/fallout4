// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedMovement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorStance;
class __declspec(dllexport) CombatBehaviorChangeResourcePriority;
class __declspec(dllexport) CombatRange;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/actordefshared.h"

template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>::operator unsigned int() const;
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>::operator unsigned int() const;
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Add<NiPoint3, float>(NiPoint3, float);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeF<CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChangeResourcePriority>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template unsigned int ArrayPartitionRecursive<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>> &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>> &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &, unsigned int, unsigned int);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtrProxy<Actor>, CombatHandlePtrProxy<Actor>>(CombatHandlePtrProxy<Actor> const &, CombatHandlePtrProxy<Actor> const &);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::ConstructItems<NiPoint3 const &>(unsigned int, unsigned int, NiPoint3 const &);
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::ConstructItems<NiPoint3, float>(unsigned int, unsigned int, NiPoint3, float);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template void CombatBehaviorStack::Deallocate<CombatBehaviorChangeResourcePriority>();
template CombatBehaviorChangeResourcePriority * CombatBehaviorStack::GetObjectA<CombatBehaviorChangeResourcePriority>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChangeResourcePriority>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChangeResourcePriority>();
template void QuickSort<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>> &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &);
template BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::BSTArray();
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<80> *);
template BSTSmallArray<BSTTuple<NiPoint3, float>, 5>::BSTSmallArray();
template BSTSmallArray<NiPoint3, 8>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<80>::BSTSmallArrayHeapAllocator();
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot> const &);
template CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>::CombatBehaviorTreeNodeObject2(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const> const &);
template TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>::SecondObjectSortingFunctor();
template BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::~BSTArray();
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::~BSTArrayAllocatorFunctor();
template CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>::~CombatBehaviorTreeNodeObject2();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::~CombatBehaviorTreeValueNodeT();
template BSTTuple<NiPoint3, float> & BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::operator[](unsigned int);
template NiPoint3 & BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::operator[](unsigned int);
template int TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>::operator()(BSTTuple<NiPoint3, float> const &, BSTTuple<NiPoint3, float> const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Abort(CombatBehaviorThread *) const;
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
template void CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>::GetValue() const;
template float CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::GetValue() const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template unsigned int BSTSmallArrayHeapAllocator<80>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<80>::QBuffer();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<80>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Swap(unsigned int, unsigned int);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Validate(CombatBehaviorTreeNode const *) const;
