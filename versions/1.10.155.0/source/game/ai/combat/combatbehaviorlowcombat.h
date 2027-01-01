#pragma once
#include "game/ai/combat/combatbehavior.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatDebugText;
class CombatPath;

class CombatBehaviorAttackLow : public CombatBehaviorAction {
public:
    void Update();
};

class CombatBehaviorPursueTarget : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};
