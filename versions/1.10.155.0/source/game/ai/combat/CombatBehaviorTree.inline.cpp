// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorTreeLinkNode;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehaviortree.local.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::ConstructItems<CombatBehaviorTreeNode *const &>(unsigned int, unsigned int, CombatBehaviorTreeNode *const &);
template BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::BSTArray();
template CombatBehaviorTreeNode *const & BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::Add(CombatBehaviorTreeNode *const &);
template unsigned int BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<const BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator> & (CombatBehaviorTree::TreeBuilder::*)() const, &CombatBehaviorTree::TreeBuilder::QNodeArray>;

#ifdef BETAVERSION
template void CombatBehaviorTreeNode::Visit<ValidateTreeFunctor>(ValidateTreeFunctor &) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, CombatBehaviorTreeNode * a0) { ::new (p) CombatBehaviorTree::TreeBuilder(a0); }
#pragma inline_depth()
