#pragma once
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
struct BSFastNavmeshEdgeHandle;

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {
public:
    void FinishSearch(CombatNavmeshSearch *);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyCovered");
        return uiclassType;
    }
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyCovered();
    float CalculateCost(const CombatNavmeshSearchNode & arStartLocation, const CombatNavmeshSearchNode & arEndLocation, const BSFastNavmeshEdgeHandle & arConnection, float afDistance) const;
    void SetData(const NiPoint3 & arStart, const NiPoint3 & arDirection);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyCovered");
        return uiclassType;
    }
protected:
    NiPoint3 Start;  // 0x18
    float fDirection;  // 0x24
};
