#include "bsmain/setting.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatblackboard.h"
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

namespace {

AutoRegisterCombatMagicCaster<CombatMagicCasterOffensive> registerCombatMagicCasterOffensive;
AutoRegisterCombatMagicCaster<CombatMagicCasterWard> registerCombatMagicCasterWard;
AutoRegisterCombatMagicCaster<CombatMagicCasterRestore> registerCombatMagicCasterRestore;
AutoRegisterCombatMagicCaster<CombatMagicCasterSummon> registerCombatMagicCasterSummon;
AutoRegisterCombatMagicCaster<CombatMagicCasterStagger> registerCombatMagicCasterStagger;
AutoRegisterCombatMagicCaster<CombatMagicCasterDisarm> registerCombatMagicCasterDisarm;
AutoRegisterCombatMagicCaster<CombatMagicCasterCloak> registerCombatMagicCasterCloak;
AutoRegisterCombatMagicCaster<CombatMagicCasterLight> registerCombatMagicCasterLight;
AutoRegisterCombatMagicCaster<CombatMagicCasterInvisibility> registerCombatMagicCasterInvisibility;
AutoRegisterCombatMagicCaster<CombatMagicCasterChameleon> registerCombatMagicCasterChameleon;
AutoRegisterCombatMagicCaster<CombatMagicCasterBoundItem> registerCombatMagicCasterBoundItem;
AutoRegisterCombatMagicCaster<CombatMagicCasterArmor> registerCombatMagicCasterArmor;
AutoRegisterCombatMagicCaster<CombatMagicCasterTargetEffect> registerCombatMagicCasterTargetEffect;
AutoRegisterCombatMagicCaster<CombatMagicCasterReanimate> registerCombatMagicCasterReanimate;
AutoRegisterCombatMagicCaster<CombatMagicCasterParalyze> registerCombatMagicCasterParalyze;
AutoRegisterCombatMagicCaster<CombatMagicCasterScript> registerCombatMagicCasterScript;

}  // namespace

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

CheckForHostileCasterFunctor::CheckForHostileCasterFunctor(float afDistanceSquared, bool abCheckCharge) :
                                                           fDistanceSquared(afDistanceSquared), bCheckCharge(abCheckCharge),
                                                           bHostileCaster(false) {}

bool CheckForHostileCasterFunctor::QHostileCaster() const {
    return bHostileCaster;
}

CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey("MagicRestoreRestrictionTimer");
CombatBlackboardKey<AITimer> MagicSummonRestrictionTimerKey("MagicSummonRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterSummon::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatBlackboardKey<AITimer> MagicStaggerRestrictionTimerKey("MagicStaggerRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterStagger::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatBlackboardKey<AITimer> MagicDisarmRestrictionTimerKey("MagicDisarmRestrictionTimer");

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

CombatBlackboardKey<AITimer> MagicReanimateRestrictionTimerKey("MagicReanimateRestrictionTimer");
CombatBlackboardKey<AITimer> MagicParalyzeRestrictionTimerKey("MagicParalyzeRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterParalyze::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatParalyzeTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT :
        CombatInventoryItem::TACTICAL;
}

CombatBlackboardKey<AITimer> MagicScriptRestrictionTimerKey("MagicScriptRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterScript::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() <= apMagicItem->QDuration() ? CombatInventoryItem::TACTICAL :
        CombatInventoryItem::OFFENSIVE;
}
