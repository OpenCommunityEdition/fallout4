#pragma once
#include <limits.h>
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsequipindex.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextBow;
class CombatDebugText;
class CombatInventoryItem;

class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow> {
protected:
    CombatBehaviorContextBow(CombatBehaviorContextBow & apEquippedItem);
public:
    CombatBehaviorContextBow(const CombatInventoryItem * apEquippedItem);
    CombatBehaviorContextBow() : EquipIndex(UINT_MAX) {}
    bool DrawBow();
    void BowDrawn();
    bool ReleaseBow();
    void LowerBow();
    bool CheckRange() const;
    bool CheckAim() const;
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatProjectileAimController> spAimController;  // 0x0
    BGSEquipIndex EquipIndex;  // 0x8
};

class CombatBehaviorBowAttack : public CombatBehaviorContextAction<CombatBehaviorContextBow> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer HoldBowTimer;  // 0x0
    AITimeStamp BowDrawnTimeStamp;  // 0x8
};
