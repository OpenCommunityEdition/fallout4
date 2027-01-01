#pragma once
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviormagic.h"

class AlchemyItem;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextUsePotion;
class CombatBehaviorThread;
class CombatInventoryItem;

class CombatBehaviorContextUsePotion : public CombatBehaviorContextMagic {
protected:
    CombatBehaviorContextUsePotion(CombatBehaviorContextUsePotion & apEquippedItem);
public:
    CombatBehaviorContextUsePotion(CombatInventoryItem * apEquippedItem);
    CombatBehaviorContextUsePotion() {}
    bool UsePotion() const;
    bool CheckUsePotion() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static CombatBehaviorContextUsePotion * GetClass(CombatBehaviorThread *);
protected:
    AlchemyItem * pPotion;  // 0x20
};

class CombatBehaviorUsePotion : public CombatBehaviorContextAction<CombatBehaviorContextUsePotion> {
public:
    void Enter();
};
