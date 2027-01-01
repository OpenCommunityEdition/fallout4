// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedBow.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorContextBow;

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
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorrangedbow.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorBowAttack>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextBow>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorBowAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorBowAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextBow>();
template CombatBehaviorBowAttack * CombatBehaviorStack::GetObjectA<CombatBehaviorBowAttack>(unsigned int) const;
template CombatBehaviorContextBow * CombatBehaviorStack::GetObjectA<CombatBehaviorContextBow>(unsigned int) const;
template CombatBehaviorContextBow * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextBow>() const;
template CombatBehaviorContextBow * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextBow>() const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorBowAttack>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorBowAttack>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextBow>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextBow>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextBow>::CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextBow, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeCreateContextNode1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::CombatBehaviorTreeNodeObjectBase();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextBow>::~CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextBow, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeCreateContextNode1();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::~CombatBehaviorTreeNodeObjectBase();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template void CombatBehaviorContext<CombatBehaviorContextBow>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextBow>::Enter();
template void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorContext<CombatBehaviorContextBow>::Exit();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextBow>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>::GetBuffer() const;
template CombatBehaviorContextBow * CombatBehaviorContext<CombatBehaviorContextBow>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::GetClassType();
template CombatBehaviorContextBow * CombatBehaviorContext<CombatBehaviorContextBow>::GetContext();
template CombatBehaviorContextBow * CombatBehaviorContextChild<CombatBehaviorContextBow, CombatBehaviorAction>::GetContext() const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextBow>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::GetType() const;
template void CombatBehaviorContext<CombatBehaviorContextBow>::LoadGame(BGSLoadFormBuffer *);
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::QMemberSize() const;
template void CombatBehaviorContext<CombatBehaviorContextBow>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBehaviorContext<CombatBehaviorContextBow>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
