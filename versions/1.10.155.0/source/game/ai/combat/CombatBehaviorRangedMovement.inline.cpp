// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedMovement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorStance;
class __declspec(dllexport) CombatBehaviorChangeResourcePriority;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) ActorState;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorrangedmovement.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatsharedpath.inl"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/actordefshared.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>::CombatBehaviorComposite(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &);
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>, unsigned int>;
template struct EmitConversion<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>, bool>;
template unsigned int BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::Add<CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *);
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Add<NiPoint3, float>(NiPoint3, float);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>> const &, CombatBehaviorTreeNode *);
template void CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::AddMember<AITimer>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *, unsigned int);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeF<CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireOptimalRange>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAdjustRange>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChangeResourcePriority>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextRangedMovement>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMaintainOptimalRange>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorStrafe>();
template unsigned int ArrayPartitionRecursive<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>> &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>> &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &, unsigned int, unsigned int);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtrProxy<Actor>, CombatHandlePtrProxy<Actor>>(CombatHandlePtrProxy<Actor> const &, CombatHandlePtrProxy<Actor> const &);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::ConstructItems<NiPoint3 const &>(unsigned int, unsigned int, NiPoint3 const &);
template void BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::ConstructItems<CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *>(unsigned int, unsigned int, CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *);
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::ConstructItems<NiPoint3, float>(unsigned int, unsigned int, NiPoint3, float);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextRangedMovement>();
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>(bool (CombatBehaviorContextRangedMovement::*)());
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAcquireOptimalRange>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAdjustRange>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorMaintainOptimalRange>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorStrafe>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorAcquireOptimalRange>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorAdjustRange>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorChangeResourcePriority>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextRangedMovement>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorMaintainOptimalRange>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorStrafe>();
template CombatBehaviorContextRangedMovement * CombatBehaviorController::GetClass<CombatBehaviorContextRangedMovement>();
template AITimer & CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::GetMember<AITimer>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> const &);
template CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget> * CombatBehaviorStack::GetObjectA<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>(unsigned int) const;
template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget> * CombatBehaviorStack::GetObjectA<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>(unsigned int) const;
template CombatBehaviorAcquireOptimalRange * CombatBehaviorStack::GetObjectA<CombatBehaviorAcquireOptimalRange>(unsigned int) const;
template CombatBehaviorAdjustRange * CombatBehaviorStack::GetObjectA<CombatBehaviorAdjustRange>(unsigned int) const;
template CombatBehaviorChangeResourcePriority * CombatBehaviorStack::GetObjectA<CombatBehaviorChangeResourcePriority>(unsigned int) const;
template CombatBehaviorContextRangedMovement * CombatBehaviorStack::GetObjectA<CombatBehaviorContextRangedMovement>(unsigned int) const;
template CombatBehaviorContextRangedMovement * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextRangedMovement>() const;
template CombatBehaviorContextRangedMovement * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextRangedMovement>() const;
template CombatBehaviorMaintainOptimalRange * CombatBehaviorStack::GetObjectA<CombatBehaviorMaintainOptimalRange>(unsigned int) const;
template CombatBehaviorStrafe * CombatBehaviorStack::GetObjectA<CombatBehaviorStrafe>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAcquireOptimalRange>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAcquireOptimalRange>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAdjustRange>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAdjustRange>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChangeResourcePriority>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChangeResourcePriority>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextRangedMovement>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextRangedMovement>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorMaintainOptimalRange>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorMaintainOptimalRange>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorStrafe>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorStrafe>();
template void QuickSort<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>> &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &);
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::SetMember<AITimer, float>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> const &, float const &);
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::SetMember<AITimer, AITimer>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> const &, AITimer const &);
template BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::BSTArray();
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<80> *);
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template BSTSmallArray<BSTTuple<NiPoint3, float>, 5>::BSTSmallArray();
template BSTSmallArray<NiPoint3, 8>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<80>::BSTSmallArrayHeapAllocator();
template CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>::CombatBehaviorComposite();
template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>::CombatBehaviorComposite();
template CombatBehaviorContext<CombatBehaviorContextRangedMovement>::CombatBehaviorContext();
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot> const &);
template CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextRangedMovement::*)());
template CombatBehaviorStaticBlackboard<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>> const &, bool);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &);
template CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>::CombatBehaviorTreeNodeObject2(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const> const &);
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>::SecondObjectSortingFunctor();
template BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::~BSTArray();
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::~BSTArrayAllocatorFunctor();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextRangedMovement>::~CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>::~CombatBehaviorTreeNodeObject2();
template CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::~CombatBehaviorTreeValueNodeT();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>::~CombatStaticBlackboardMember();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>> CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>::operator!();
template BSTTuple<NiPoint3, float> & BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::operator[](unsigned int);
template NiPoint3 & BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::operator[](unsigned int);
template int TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>::operator()(BSTTuple<NiPoint3, float> const &, BSTTuple<NiPoint3, float> const &) const;
template void CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>::Abort();
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>::Abort();
template void CombatBehaviorContext<CombatBehaviorContextRangedMovement>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Abort(CombatBehaviorThread *) const;
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::Add(NiPoint3 const &);
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::AddUninitialized();
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<80>::Allocate(unsigned int, unsigned int);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Clear(bool);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<80>::Deallocate();
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int, unsigned int);
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>::Exit();
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>::Exit();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextRangedMovement>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>::GetBuffer() const;
template CombatBehaviorContextRangedMovement * CombatBehaviorContext<CombatBehaviorContextRangedMovement>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::GetClassType();
template CombatBehaviorContextRangedMovement * CombatBehaviorContext<CombatBehaviorContextRangedMovement>::GetContext();
template CombatBehaviorContextRangedMovement * CombatBehaviorContextChild<CombatBehaviorContextRangedMovement, CombatBehaviorAction>::GetContext() const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextRangedMovement>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>::GetValue() const;
template float CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::GetValue() const;
template void CombatBehaviorContext<CombatBehaviorContextRangedMovement>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template unsigned int BSTSmallArrayHeapAllocator<80>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<80>::QBuffer();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::QMemberSize() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<80>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextRangedMovement>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTTuple<NiPoint3, float>, 16>::Swap(BSTTuple<NiPoint3, float> *, BSTTuple<NiPoint3, float> *);
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>::Update();
template void CombatBehaviorContext<CombatBehaviorContextRangedMovement>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>::AddMember<AITimer>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer> *);
template CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>::CombatStaticBlackboardMember(char const *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
