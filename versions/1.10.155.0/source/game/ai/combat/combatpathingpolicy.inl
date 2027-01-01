#pragma once
#include "bspathfinding/bsnavmesh.h"

inline AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &CombatPathingGoalPolicy::QCurrentNode() const {
    return QSearch().QCurrentNode();
}

inline CombatPathBuilder &CombatPathingGoalPolicy::QBuilder() const {
    return QSearch().QBuilder();
}

inline CombatPathingRequest *CombatPathingGoalPolicy::QRequest() const {
    return QSearch().QRequest().GetPtr();
}

inline AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &CombatPathingSearchPolicy::QCurrentNode() const {
    return QSearch().QCurrentNode();
}

inline CombatPathBuilder &CombatPathingSearchPolicy::QBuilder() const {
    return QSearch().QBuilder();
}

inline CombatPathingRequest *CombatPathingSearchPolicy::QRequest() const {
    return QSearch().QRequest().GetPtr();
}

inline unsigned int CombatPathingSearchPolicy::GetNodeKey(const CombatNavmeshSearchNode &arNode) const {
    return BSNavmesh::GetKey(arNode);
}

inline bool CombatPathingGoalPolicyLocation::IsGoal(const CombatNavmeshSearchNode &arNode) const {
    return static_cast<const BSFastNavmeshTriHandle &>(arNode) == Goal;
}

inline float CombatPathingGoalPolicyLocation::GetHeuristic(const CombatNavmeshSearchNode &arNode) const {
    return (arNode.Location - Goal.Location).Length();
}
