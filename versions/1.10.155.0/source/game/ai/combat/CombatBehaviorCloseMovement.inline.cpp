// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorCloseMovement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template CombatBehaviorChildSelector<ConditionalChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorChildSelector<ConditionalChildSelector>>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTrackTargetAimController>(BGSLoadGameBuffer *, NiPointer<CombatTrackTargetAimController> &);
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template NiPointer<CombatTrackTargetAimController> & NiPointer<CombatTrackTargetAimController>::operator=(CombatTrackTargetAimController *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::Abort(CombatBehaviorThread *) const;
template CombatTrackTargetAimController * NiPointer<CombatTrackTargetAimController>::Acquire(CombatTrackTargetAimController *);
template void CombatBehaviorChildSelector<ConditionalChildSelector>::Enter();
template void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::GetType() const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::Update(CombatBehaviorThread *) const;
