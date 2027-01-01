#pragma once
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatpathingpolicy.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearchNode;

namespace `anonymous-namespace' {

enum EVADE_DIRECTION {
    EVADE_RIGHT,
    EVADE_LEFT,
    EVADE_DIRECTION_COUNT,
};

}  // namespace `anonymous-namespace'

class CombatBehaviorTreeAvoidThreat : public CombatBehaviorTree {
public:
    CombatBehaviorTreeAvoidThreat();
    virtual void Initialize();
};

class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyAvoidThreat(Actor * apActor, float afCurrentThreatScore);
    CombatPathingGoalPolicyAvoidThreat();
    bool IsGoal(const CombatNavmeshSearchNode & arNode);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType();
protected:
    float fCurrentThreatScore;  // 0x8
    float fActorHealth;  // 0xc
};
