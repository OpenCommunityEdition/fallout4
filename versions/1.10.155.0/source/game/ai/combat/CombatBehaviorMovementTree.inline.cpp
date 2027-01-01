// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMovementTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatController;

#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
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
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/misc/xgamesetting.h"

template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::CombatBehaviorComposite(float const &);
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>::operator unsigned int() const;
template CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>::operator float() const;
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>> CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>>::operator><float>(float const &);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>(float const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorWaitForCondition>();
template bool OpGreaterThan::Apply<unsigned int, CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float>(CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const> const &, float const &);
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
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const> const &, float const &);
template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::CombatBehaviorComposite();
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const> const &);
template CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>::CombatBehaviorMemberFunc(float (CombatInventory::*)() const);
template CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>::CombatBehaviorTreeNodeObject1(float const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::~CombatBehaviorComposite();
template CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>::~CombatBehaviorTreeValueNodeT();
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::Abort();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::Enter();
template void CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>::Exit();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>::GetValue() const;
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
