// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMovementRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) CombatBlackboard;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatBlackboardMemberBase;
class __declspec(dllexport) CombatStaticBlackboardMemberBase;
class __declspec(dllexport) CombatPath;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>::operator bool() const;
template CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>::operator bool() const;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>> const &, bool);
template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>> CombatBehaviorTree::CreateExpression<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>(bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template void CombatBehaviorStack::Deallocate<CombatBehaviorAcquireResource>();
template unsigned int Find<CombatStaticBlackboardMemberBase const *, bool (CombatBlackboardMemberBase const *, BSFixedString const &), BSTArrayHeapAllocator, BSFixedString>(BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, bool (&)(CombatBlackboardMemberBase const *, BSFixedString const &));
template struct Emit<CombatBlackboard * (*)(), &CombatBehaviorController::GetClass<class CombatBlackboard>>;
template CombatBehaviorAcquireResource * CombatBehaviorStack::GetObjectA<CombatBehaviorAcquireResource>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAcquireResource>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAcquireResource>();
template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>::CombatBehaviorExpression(CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *> const &);
template CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>::CombatBehaviorMemberFunc1(bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *const &);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>> const &, bool);
template CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>::CombatBehaviorTreeNodeObject2(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::CombatBehaviorTreeNodeObjectBase();
template NiPointer<CombatPath>::NiPointer(CombatPath *);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>::~CombatBehaviorTreeNodeObject2();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::~CombatBehaviorTreeNodeObjectBase();
template CombatStaticBlackboardMemberBase const *const & BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::GetType() const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Validate(CombatBehaviorTreeNode const *) const;
