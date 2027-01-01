#pragma once
#include "bspathfinding/bspathfind.h"
#include "game/ai/combat/combatpathingpolicy.h"

class CombatPathingRequest;
struct BSFastNavmeshEdgeHandle;

namespace `anonymous-namespace' {

struct CheckNavmeshPathFilter : public BSPathing::CheckLineOfSightFilter {
    CheckNavmeshPathFilter(CombatPathingRequest *);
    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &);
    CombatPathingSearchPolicyStandard Policy;  // 0x8
};

}  // namespace `anonymous-namespace'
