// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorFlight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorRepeat;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathinggoal.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>>::operator==<FLY_STATE>(FLY_STATE const &);
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>::operator unsigned int() const;
template CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>::operator unsigned int() const;
template CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>::operator unsigned int() const;
template CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>::operator FLY_STATE() const;
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>::operator bool() const;
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>::operator bool() const;
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>::operator bool() const;
template CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>::operator bool() const;
template CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>::operator bool() const;
template unsigned int BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::Add<CombatHandlePtr<Actor>>(CombatHandlePtr<Actor>);
template unsigned int BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::Add<NiPointer<PlayerCharacter>>(NiPointer<PlayerCharacter>);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAGS const &);
template bool OpEquals::Apply<unsigned int, CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE>(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &, FLY_STATE const &);
template bool OpEquals::Apply<bool, CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE>(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &, FLY_STATE const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckXYDistance<CombatHandlePtr<Actor>, NiPoint3>(CombatHandlePtr<Actor> const &, NiPoint3 const &);
template void BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::ConstructItems<CombatHandlePtr<Actor>>(unsigned int, unsigned int, CombatHandlePtr<Actor>);
template void BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::ConstructItems<NiPointer<PlayerCharacter>>(unsigned int, unsigned int, NiPointer<PlayerCharacter>);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>> const &, bool);
template CombatBehaviorExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> CombatBehaviorTree::CreateExpression<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>(bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>> CombatBehaviorTree::CreateExpression<Actor, FLY_STATE (ActorState::*)() const>(FLY_STATE (ActorState::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> CombatBehaviorTree::CreateExpression<Actor, bool (ActorState::*)() const>(bool (ActorState::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAGS const &);
template void CombatBehaviorStack::Deallocate<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template CombatBehaviorFallbackSelector<WeightedRandomChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTargetSelectorFixed>(BGSLoadGameBuffer *, NiPointer<CombatTargetSelectorFixed> &);
template void Shuffle<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator> &);
template void Shuffle<NiPoint3, BSScrapArrayAllocator>(BSTArray<NiPoint3, BSScrapArrayAllocator> &);
template BSScrapArray<BSPathingGoal>::BSScrapArray();
template BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::BSTArray();
template BSTArray<BSPathingGoal, BSScrapArrayAllocator>::BSTArray();
template BSTSmallArray<Actor *, 128>::BSTSmallArray();
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &, FLY_STATE const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals> const &);
template CombatBehaviorExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>::CombatBehaviorExpression(CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot> const &);
template CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>::CombatBehaviorFunc2(bool (*const)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>::CombatBehaviorMemberFunc(FLY_STATE (ActorState::*)() const);
template CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>::CombatBehaviorMemberFunc(bool (ActorState::*)() const);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, bool);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>> const &, bool);
template CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::CombatBehaviorTreeNodeCondition(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>::CombatBehaviorTreeNodeObject1(CombatBehaviorRepeat::FLAGS const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> const &);
template NiPointer<CombatTargetSelectorFixed>::NiPointer();
template BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::~BSTArray();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::~CombatBehaviorTreeNodeCondition();
template CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template NiPointer<CombatTargetSelectorFixed>::~NiPointer();
template NiPointer<CombatTargetSelectorFixed> & NiPointer<CombatTargetSelectorFixed>::operator=(CombatTargetSelectorFixed *);
template Actor *& BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::operator[](unsigned int);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Abort(CombatBehaviorThread *) const;
template CombatTargetSelectorFixed * NiPointer<CombatTargetSelectorFixed>::Acquire(CombatTargetSelectorFixed *);
template unsigned int BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();
template unsigned int BSTArray<BSPathingGoal, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::Clear(bool);
template void BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::DestructItems(unsigned int, unsigned int);
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Exit(CombatBehaviorThread *) const;
template NiPoint3 const & BSTArray<NiPoint3, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::GetValue() const;
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void NiPointer<CombatTargetSelectorFixed>::Release(CombatTargetSelectorFixed *);
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::Validate(CombatBehaviorTreeNode const *) const;
