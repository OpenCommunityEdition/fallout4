// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorActionTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorEquipContext;
class __declspec(dllexport) CombatBehaviorSpawnParallel;
class __declspec(dllexport) CombatBehaviorThread;
class __declspec(dllexport) CombatInventory;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>, bool>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>, bool>;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<COMBAT_WEAPON_TYPE>(char const *, COMBAT_WEAPON_TYPE const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatInventoryItem::TYPE>(char const *, CombatInventoryItem::TYPE const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>(char const *, COMBAT_WEAPON_TYPE const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatInventoryItem::TYPE>(char const *, CombatInventoryItem::TYPE const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<ValueChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDynamicConditionalNode>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEquipContext>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEquipContext, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEquipObject>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEquipRangedWeapon>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEquipSpell>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorPause>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSpawnParallel>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSpawnParallel, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>>, CombatBehaviorParallel::FLAGS>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>> const &, CombatBehaviorParallel::FLAGS const &);
template bool OpNot::Apply<unsigned int>(unsigned int const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorEquipContext, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>> CombatBehaviorTree::CreateExpression<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>> CombatBehaviorTree::CreateExpression<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>(bool (CombatBehaviorEquipContext::*)());
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>(CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>(bool (CombatBehaviorEquipContext::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>(unsigned int (CombatBehaviorThread::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>> CombatBehaviorTree::CreateExpression<CombatInventory, unsigned int (CombatInventory::*)() const>(unsigned int (CombatInventory::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<ValueChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorDynamicConditionalNode>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorEquipObject>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorEquipRangedWeapon>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorEquipSpell>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorPause>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorSpawnParallel, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>>, CombatBehaviorParallel::FLAGS>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>> const &, CombatBehaviorParallel::FLAGS const &);
template void CombatBehaviorStack::Deallocate<CombatBehaviorChildSelector<ValueChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorDynamicConditionalNode>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorEquipContext>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorEquipObject>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorEquipRangedWeapon>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorEquipSpell>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorPause>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorSpawnParallel>();
template CombatBehaviorTreeNode * CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>> const &);
template struct Emit<CombatBehaviorThread * (*)(), &CombatBehaviorController::GetClass<class CombatBehaviorThread>>;
template struct Emit<CombatInventory * (*)(), &CombatBehaviorController::GetClass<class CombatInventory>>;
template CombatBehaviorChildSelector<ValueChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorChildSelector<ValueChildSelector>>(unsigned int) const;
template CombatBehaviorDynamicConditionalNode * CombatBehaviorStack::GetObjectA<CombatBehaviorDynamicConditionalNode>(unsigned int) const;
template CombatBehaviorEquipContext * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorEquipContext>() const;
template CombatBehaviorEquipObject * CombatBehaviorStack::GetObjectA<CombatBehaviorEquipObject>(unsigned int) const;
template CombatBehaviorEquipRangedWeapon * CombatBehaviorStack::GetObjectA<CombatBehaviorEquipRangedWeapon>(unsigned int) const;
template CombatBehaviorEquipSpell * CombatBehaviorStack::GetObjectA<CombatBehaviorEquipSpell>(unsigned int) const;
template CombatBehaviorPause * CombatBehaviorStack::GetObjectA<CombatBehaviorPause>(unsigned int) const;
template CombatBehaviorSpawnParallel * CombatBehaviorStack::GetObjectA<CombatBehaviorSpawnParallel>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChildSelector<ValueChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChildSelector<ValueChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorDynamicConditionalNode>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorDynamicConditionalNode>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorEquipContext>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorEquipContext>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorEquipObject>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorEquipObject>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorEquipRangedWeapon>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorEquipRangedWeapon>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorEquipSpell>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorEquipSpell>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorPause>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorPause>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorSpawnParallel>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorSpawnParallel>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorEquipContext>::CombatBehaviorContext();
template CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>>::CombatBehaviorExpression(CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot> const &);
template CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorFunc1(COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>::CombatBehaviorMemberFunc(bool (CombatBehaviorEquipContext::*)());
template CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>::CombatBehaviorMemberFunc(CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>::CombatBehaviorMemberFunc(bool (CombatBehaviorEquipContext::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>::CombatBehaviorMemberFunc(unsigned int (CombatBehaviorThread::*)() const);
template CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>::CombatBehaviorMemberFunc(unsigned int (CombatInventory::*)() const);
template CombatBehaviorStaticBlackboard<CombatBehaviorEquipContext, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>> const &, bool);
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>>>::CombatBehaviorTreeCreateContextNode1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>> const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>::CombatBehaviorTreeNodeEvaluateFunction(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>> const &);
template CombatBehaviorTreeNodeObject2<CombatBehaviorSpawnParallel, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>>, CombatBehaviorParallel::FLAGS>::CombatBehaviorTreeNodeObject2(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>> const &, CombatBehaviorParallel::FLAGS const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorPause>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>::CombatBehaviorTreeValueNodeT(COMBAT_WEAPON_TYPE const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatInventoryItem::TYPE>::CombatBehaviorTreeValueNodeT(CombatInventoryItem::TYPE const &, CombatBehaviorTreeNode *);
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()> const &);
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorEquipContext>::~CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorEquipContext, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>>>::~CombatBehaviorTreeCreateContextNode1();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>::~CombatBehaviorTreeNodeEvaluateFunction();
template CombatBehaviorTreeNodeObject2<CombatBehaviorSpawnParallel, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>>, CombatBehaviorParallel::FLAGS>::~CombatBehaviorTreeNodeObject2();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorPause>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatInventoryItem::TYPE>::~CombatBehaviorTreeValueNodeT();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>> CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>::operator!();
template void CombatBehaviorContext<CombatBehaviorEquipContext>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void CombatBehaviorChildSelector<ValueChildSelector>::Enter();
template void CombatBehaviorContext<CombatBehaviorEquipContext>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, unsigned int (CombatBehaviorThread::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject2<CombatBehaviorSpawnParallel, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatInventory, unsigned int (CombatInventory::*)() const>>, CombatBehaviorParallel::FLAGS>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorPause>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorContext<CombatBehaviorEquipContext>::Exit();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorEquipContext>::Fail();
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>::GetBuffer() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::GetClassType();
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorEquipContext>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(CombatInventoryItem const *), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatInventoryItem::TYPE>::GetValue() const;
template void CombatBehaviorChildSelector<ValueChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::QMemberSize() const;
template void CombatBehaviorChildSelector<ValueChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorContext<CombatBehaviorEquipContext>::Update();
template void CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorChildSelector<ValueChildSelector>::Validate(CombatBehaviorTreeNode const *);
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
