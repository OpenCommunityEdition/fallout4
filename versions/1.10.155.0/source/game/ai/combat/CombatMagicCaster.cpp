#include "bsmain/setting.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/ai/combat/combatmagiccaster.local.h"
#include "game/ai/combat/combatstate.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatMagicBuffDuration;
extern SettingT<GameSettingCollection> fCombatMagicTacticalDuration;
extern SettingT<GameSettingCollection> fCombatParalyzeTacticalDuration;

SettingT<GameSettingCollection> fCombatMagicOffensiveMinCastTime("fCombatMagicOffensiveMinCastTime", 3.0f);

namespace {

MagicCastOnTarget::MagicCastOnTarget(const MagicItem *apItem) : pMagic(apItem), bFound(false) {}

}  // namespace

bool CombatMagicCaster::CheckTargetEngaged(const CombatController *apCombatController) {
    return apCombatController->GetCombatState()->CheckTargetEngaged();
}

bool CombatMagicCaster::CheckTargetDetected(const CombatController *apCombatController) {
    return apCombatController->GetCombatState()->QTargetDetected();
}

CombatInventoryItem::CATEGORY CombatMagicCasterWard::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicBuffDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::DEFENSIVE : CombatInventoryItem::BUFF;
}

CheckForHostileCasterFunctor::CheckForHostileCasterFunctor(float afDistanceSquared, bool abCheckCharge) : fDistanceSquared(afDistanceSquared), bCheckCharge(abCheckCharge), bHostileCaster(false) {}

CombatInventoryItem::CATEGORY CombatMagicCasterSummon::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterStagger::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterCloak::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterInvisibility::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterChameleon::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterBoundItem::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterArmor::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterTargetEffect::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    if (apMagicItem->QDuration() < fCombatMagicTacticalDuration.Float() && apMagicItem->QDuration() != 0.0f)
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterParalyze::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatParalyzeTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterScript::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() <= apMagicItem->QDuration() ? CombatInventoryItem::TACTICAL : CombatInventoryItem::OFFENSIVE;
}
