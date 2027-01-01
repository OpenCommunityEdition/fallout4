#pragma once
#include "shared/tesforms/world/bgsworldlocation.h"

class Actor;
class CombatController;

class CombatTargetSelectorData {
public:
    CombatTargetSelectorData(Actor * apAttacker, CombatController * apCombatController);
    BGSWorldLocation AttackerWorldLocation;  // 0x0
    float fOptimalRange;  // 0x18
    float fAttackerOptimalOffensiveRange;  // 0x1c
    float fAttackerMaximumOffensiveRange;  // 0x20
    unsigned int uiCurrentTargetAttackerCount;  // 0x24
    bool bAttackerUsingMelee;  // 0x28
    bool bAttackerCanMove;  // 0x29
    bool bAttackerFocused;  // 0x2a
};
