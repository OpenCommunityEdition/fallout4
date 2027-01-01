#pragma once
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviormelee.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextBlock;
class CombatBehaviorThread;
class CombatDebugText;
class CombatInventoryItem;

class CombatBehaviorContextBlock : public CombatBehaviorContextMelee {
protected:
    CombatBehaviorContextBlock(CombatBehaviorContextBlock &);
public:
    CombatBehaviorContextBlock(const CombatInventoryItem * apEquippedItem, CombatBehaviorContextMelee::ATTACK_TYPE aeType) :
        CombatBehaviorContextMelee(apEquippedItem, aeType) {
    }
    CombatBehaviorContextBlock() {}
    void Enter();
    bool CheckStopBlocking() const;
    bool CheckShouldParry() const;
    bool CheckForThreat() const;
    static CombatBehaviorContextBlock *GetClass(CombatBehaviorThread *apThread) {
        return static_cast<CombatBehaviorContextBlock *>(CombatBehaviorContextMelee::GetClass(apThread));
    }
};

class CombatBehaviorBlockAttack : public CombatBehaviorContextBranch<CombatBehaviorContextBlock> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer BlockTimer;  // 0x0
    AITimer BashTimer;  // 0x8
};

class CombatBehaviorBlockThreat : public CombatBehaviorContextAction<CombatBehaviorContextBlock> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer UpdateTimer;  // 0x0
    AITimer CooldownTimer;  // 0x8
};

class CombatBehaviorBlock : public CombatBehaviorContextBranch<CombatBehaviorContextBlock> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer BlockTimer;  // 0x0
    AITimer BashTimer;  // 0x8
    AITimer CheckDistanceTimer;  // 0x10
};

class CombatBehaviorBash : public CombatBehaviorContextAction<CombatBehaviorContextBlock> {
public:
    void Enter();
    void Update();
};

class CombatBehaviorParry : public CombatBehaviorContextAction<CombatBehaviorContextBlock> {
public:
    void Enter();
    void Update();
};
