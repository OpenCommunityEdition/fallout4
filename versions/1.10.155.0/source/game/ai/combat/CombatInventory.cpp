#include "bsmain/setting.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventory.local.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatInventoryOptimalRangeMultMin;

bool FindEquippedItemFunctor::operator()(const CombatEquippedItem &arEquippedItem, const CombatInventoryItem *apItem) const {
    return arEquippedItem.QItem() == apItem;
}

float CombatSortedInventoryItemArray::CalcSortKey(float afScore, unsigned int auiIndex) const {
    return afScore - static_cast<float>(auiIndex) * 0.0001f;
}

CalculateDesiredEquipmentScoreFunctor::CalculateDesiredEquipmentScoreFunctor(CombatInventory *apInventory) : pInventory(apInventory) {}

CalculateCurrentEquipmentScoreFunctor::CalculateCurrentEquipmentScoreFunctor(CombatInventory *apInventory) : pInventory(apInventory) {}

float CombatInventory::CalculateOptimalRange(float afOptimalRange) const {
    float fValue = afOptimalRange < fCombatInventoryOptimalRangeMultMin.Float() ? afOptimalRange : fCombatInventoryOptimalRangeMultMin.Float();
    if (afOptimalRange * fOptimalRangeMult > fValue)
        return afOptimalRange * fOptimalRangeMult;
    return fValue;
}

CombatInventoryResourceManager::ActorValueEntry::ActorValueEntry(const ActorValueInfo *apActorValue, float afValue, float afRegenRate) : pActorValue(apActorValue), fValue(afValue), fCurrentValue(afValue), fRegenRate(afRegenRate) {}

bool FindResourceFunctor::operator()(const CombatInventoryResourceManager::ActorValueEntry &arEntry1, const CombatInventoryResourceManager::ActorValueEntry &arEntry2) const {
    return arEntry1.pActorValue == arEntry2.pActorValue;
}
