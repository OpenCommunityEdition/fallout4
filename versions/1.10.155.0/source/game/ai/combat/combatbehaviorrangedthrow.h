#pragma once
#include <limits.h>
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextThrow;
class CombatInventoryItem;

class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow> {
protected:
    CombatBehaviorContextThrow(CombatBehaviorContextThrow & apEquippedItem);
public:
    CombatBehaviorContextThrow(const CombatInventoryItem * apEquippedItem);
    CombatBehaviorContextThrow() : Weapon(0, 0), EquipIndex(UINT_MAX) {}
    bool StartThrow();
    void FinishThrow();
    bool CheckShouldThrow() const;
    bool CheckDetection() const;
    bool CheckRange() const;
    bool CheckAim() const;
    float CalcThrowChance() const;
    AITimeStamp QLastThrowTimeStamp() const { return fLastThrowTimeStamp; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    const NiPointer<CombatProjectileAimController> & QAimController() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatProjectileAimController> spAimController;  // 0x0
    BGSObjectInstanceT<TESObjectWEAP> Weapon;  // 0x8
    BGSEquipIndex EquipIndex;  // 0x18
    AITimeStamp fLastThrowTimeStamp;  // 0x1c
};

class CombatBehaviorThrow : public CombatBehaviorContextAction<CombatBehaviorContextThrow> {
public:
    void Enter();
    void Update();
    void Exit();
};
