#pragma once
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorEquipContext;

class CombatBehaviorEquipContext : public CombatBehaviorContext<CombatBehaviorEquipContext> {
protected:
    CombatBehaviorEquipContext(CombatBehaviorEquipContext & auiSlot);
public:
    CombatBehaviorEquipContext(unsigned int auiSlot);
    CombatBehaviorEquipContext() {}
    bool CheckEquipmentChanged();
    bool CanEquipItem() const;
    bool EquipItem();
    CombatInventoryItem::TYPE GetEquipmentType() const;
    const NiPointer<CombatInventoryItem> & QEquippedItem() const { return spItem; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    unsigned int uiSlot;  // 0x0
    NiPointer<CombatInventoryItem> spItem;  // 0x8
    bool bEquipped;  // 0x10
};

class CombatBehaviorEquipObject : public CombatBehaviorContextAction<CombatBehaviorEquipContext> {
public:
    void Enter();
    void Update();
};

class CombatBehaviorEquipRangedWeapon : public CombatBehaviorEquipObject {
public:
    void Enter();
};

class CombatBehaviorEquipSpell : public CombatBehaviorContextAction<CombatBehaviorEquipContext> {
public:
    void Enter();
    void Update();
};
