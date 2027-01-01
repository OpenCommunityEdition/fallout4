// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMovementTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatController;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/misc/enums.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::CombatBehaviorComposite(float const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>> CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>>::operator!=<FLY_STATE>(FLY_STATE const &);
template struct EmitConversion<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>, unsigned int>;
template struct EmitConversion<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>, unsigned int>;
template struct EmitConversion<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, unsigned int>;
template struct EmitConversion<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>, unsigned int>;
template struct EmitConversion<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float>;
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>> CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>>::operator><float>(float const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>> CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>::operator||<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>>(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>> const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>> CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>::operator||<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>> const &);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>(float const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorWaitForCondition>();
template bool OpOr::Apply<unsigned int, CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>>(CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> const &, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>> const &);
template bool OpNotEquals::Apply<unsigned int, CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE>(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &, FLY_STATE const &);
template bool OpGreaterThan::Apply<unsigned int, CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float>(CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const> const &, float const &);
template bool OpOr::Apply<unsigned int, CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>(CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> const &, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>> CombatBehaviorTree::CreateExpression<CombatInventory, float (CombatInventory::*)() const>(float (CombatInventory::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>(float const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorWaitForCondition>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorWaitForCondition>();
template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget> * CombatBehaviorStack::GetObjectA<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>(unsigned int) const;
template CombatBehaviorWaitForCondition * CombatBehaviorStack::GetObjectA<CombatBehaviorWaitForCondition>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorWaitForCondition>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorWaitForCondition>();
template void CombatBlackboard::Remove<AITimeStamp>(CombatBlackboardKey<AITimeStamp> const &);
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> const &, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>> const &);
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &, FLY_STATE const &);
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const> const &, float const &);
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> const &, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>> const &);
template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::CombatBehaviorComposite();
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr> const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals> const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan> const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot> const &);
template CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>::CombatBehaviorMemberFunc(float (CombatInventory::*)() const);
template CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>::CombatBehaviorTreeNodeObject1(float const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker> const &);
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> const &);
template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::~CombatBehaviorComposite();
template CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>> CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>::operator!();
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>> CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>::operator!();
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::Abort();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::Enter();
template void CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::Exit();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::GetClassType();
template CombatBehaviorTreeNode const * CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>::GetValue() const;
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
