// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorTreeLinkNode;

#include "bscore/bstarray.h"
#include "game/ai/combat/combatbehaviortreenode.h"

template void BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::ConstructItems<CombatBehaviorTreeNode *const &>(unsigned int, unsigned int, CombatBehaviorTreeNode *const &);
template BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>();
template CombatBehaviorTreeNode *const & BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::Add(CombatBehaviorTreeNode *const &);
template unsigned int BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::AddUninitialized();
