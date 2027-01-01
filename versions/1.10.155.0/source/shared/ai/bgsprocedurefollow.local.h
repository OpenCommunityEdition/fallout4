#pragma once
#include "bscore/bscoretypes.h"

class AIProcess;
class Actor;
class CombatGroup;

namespace `anonymous-namespace' {

struct EnterIntoCombatToProtectLeaderFunctor {
    EnterIntoCombatToProtectLeaderFunctor(Actor *, AIProcess *);
    BSContainer::ForEachResult operator()(CombatGroup *);
    Actor * pActor;  // 0x0
    AIProcess * pProc;  // 0x8
    bool bEntered;  // 0x10
};

}  // namespace `anonymous-namespace'
