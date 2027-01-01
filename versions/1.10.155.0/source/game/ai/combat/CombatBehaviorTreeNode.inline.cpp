// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorTreeNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorTreeLinkNode;
class __declspec(dllexport) CombatBehaviorTreeRootNode;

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
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviortreenode.h"

template CombatBehaviorTreeNode ** CombatBehaviorStack::GetObjectA<CombatBehaviorTreeNode *>(unsigned int) const;
template CombatBehaviorTreeNode const ** CombatBehaviorStack::GetObjectA<CombatBehaviorTreeNode const *>(unsigned int) const;
template CombatBehaviorTreeNode const ** CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorTreeNode const *>() const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorTreeNode *>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorTreeNode *>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorTreeNode const *>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorTreeNode const *>();
template void CombatBehaviorStack::RetrieveData<CombatBehaviorTreeNode *>(CombatBehaviorTreeNode *&);
template void CombatBehaviorStack::StoreData<CombatBehaviorTreeNode const *>(CombatBehaviorTreeNode const *const &);
