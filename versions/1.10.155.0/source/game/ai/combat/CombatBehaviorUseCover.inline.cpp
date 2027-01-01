// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorUseCover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorStance;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) CombatBehaviorThread;
class __declspec(dllexport) CombatState;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/ai/actordefshared.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIgnoreFailure>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoop>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorIgnoreFailure>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorLoop>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorIgnoreFailure>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorLoop>();
template CombatBehaviorChildSelector<RandomChoiceChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorChildSelector<RandomChoiceChildSelector>>(unsigned int) const;
template CombatBehaviorFallbackSelector<RandomChanceChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>(unsigned int) const;
template CombatBehaviorIgnoreFailure * CombatBehaviorStack::GetObjectA<CombatBehaviorIgnoreFailure>(unsigned int) const;
template CombatBehaviorLoop * CombatBehaviorStack::GetObjectA<CombatBehaviorLoop>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorIgnoreFailure>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorIgnoreFailure>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorLoop>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorLoop>();
template bool CombatEventSource::IsEventRegistered<CombatMovementEvent const>() const;
template bool CombatEventSource::Notify<CombatMovementEvent>(CombatMovementEvent const &);
template bool CombatEventSource::NotifyInternal<CombatMovementEvent const>(CombatMovementEvent const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::~CombatBehaviorTreeNodeObjectBase();
template void CombatDelegate<void (CombatMovementEvent const &)>::operator()(CombatMovementEvent const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorChildSelector<RandomChoiceChildSelector>::Enter();
template void CombatBehaviorFallbackSelector<RandomChanceChildSelector>::Enter();
template void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::GetType() const;
template void CombatBehaviorFallbackSelector<RandomChanceChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorFallbackSelector<RandomChanceChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Validate(CombatBehaviorTreeNode const *) const;
