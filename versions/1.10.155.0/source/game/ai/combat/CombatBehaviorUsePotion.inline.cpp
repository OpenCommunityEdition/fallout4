// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorUsePotion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorContextUsePotion;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatbehaviorusepotion.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/lipsynchanimdb.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextUsePotion>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorUsePotion>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorUsePotion>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextUsePotion>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorUsePotion>();
template CombatBehaviorContextUsePotion * CombatBehaviorStack::GetObjectA<CombatBehaviorContextUsePotion>(unsigned int) const;
template CombatBehaviorContextUsePotion * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextUsePotion>() const;
template CombatBehaviorContextUsePotion * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextUsePotion>() const;
template CombatBehaviorUsePotion * CombatBehaviorStack::GetObjectA<CombatBehaviorUsePotion>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextUsePotion>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextUsePotion>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorUsePotion>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorUsePotion>();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeCreateContextNode1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeCreateContextNode1();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::~CombatBehaviorTreeNodeObjectBase();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Exit(CombatBehaviorThread *) const;
template CombatBehaviorContextUsePotion * CombatBehaviorContext<CombatBehaviorContextUsePotion>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::GetClassType();
template CombatBehaviorContextUsePotion * CombatBehaviorContext<CombatBehaviorContextUsePotion>::GetContext();
template CombatBehaviorContextUsePotion * CombatBehaviorContextChild<CombatBehaviorContextUsePotion, CombatBehaviorAction>::GetContext() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::GetType() const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
