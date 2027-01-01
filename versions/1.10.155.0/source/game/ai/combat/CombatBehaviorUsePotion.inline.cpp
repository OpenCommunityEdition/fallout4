// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorUsePotion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatbehaviorusepotion.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorUsePotion>();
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
template CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>();
template CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::~CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::~CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::GetType() const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>::Validate(CombatBehaviorTreeNode const *) const;
