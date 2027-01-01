#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"

bool CombatBehaviorEquipContext::CanEquipItem() const {
    return CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->QCombatInventory()->CanEquip(uiSlot, spItem);
}

bool CombatBehaviorEquipContext::EquipItem() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->QCombatInventory()->Equip(uiSlot, spItem);
    bEquipped = true;
    return true;
}

void CombatBehaviorEquipContext::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContext<CombatBehaviorEquipContext>::SaveGame(apSaveGameBuffer);
    CombatFormObject::Save(apSaveGameBuffer, spItem);
    apSaveGameBuffer->SaveData(&uiSlot, sizeof(uiSlot), 0);
    apSaveGameBuffer->SaveData(&bEquipped, sizeof(bEquipped), 0);
}

void CombatBehaviorEquipContext::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,
        CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
    CombatFormObject *pLoad = CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer,
        BGSLoadFormBuffer>::Load(apLoadGameBuffer);
    spItem = static_cast<CombatInventoryItem *>(pLoad);
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bEquipped, 1, 1);
}

void CombatBehaviorEquipRangedWeapon::Enter() {
    CombatBehaviorEquipObject::Enter();
}
