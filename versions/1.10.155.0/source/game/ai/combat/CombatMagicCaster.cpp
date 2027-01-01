#include <float.h>
#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/ai/combat/combatmagiccaster.local.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatutilities.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatMagicBuffDuration;
extern SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration;
extern SettingT<GameSettingCollection> fCombatMagicDefaultShortDuration;
extern CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey;
extern SettingT<GameSettingCollection> fCombatMagicTacticalDuration;
extern CombatBlackboardKey<AITimer> MagicSummonRestrictionTimerKey;
extern CombatBlackboardKey<AITimer> MagicStaggerRestrictionTimerKey;
extern SettingT<GameSettingCollection> fCombatMagicCloakDistanceMax;
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
extern CombatBlackboardKey<AITimer> MagicReanimateRestrictionTimerKey;
extern SettingT<GameSettingCollection> fCombatParalyzeTacticalDuration;
extern CombatBlackboardKey<AITimer> MagicParalyzeRestrictionTimerKey;
extern SettingT<GameSettingCollection> fCombatMagicParalyzeRestrictTime;
float GetEffectScoreStandard(const CombatMagicItemData *apMagicItem, EffectItem *apEffect, CombatMagicEffectData *__formal, float afMagnitude);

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

bool CombatMagicCaster::CheckStopCast(const CombatController *) {
    return false;
}

float CombatMagicCaster::CalcCastMagicChance(const CombatController *) const {
    return 1.0f;
}

float CombatMagicCaster::CalcMagicHoldTime(const CombatController *) const {
    return 0.01f;
}

void CombatMagicCaster::NotifyStartCast(const CombatController *) {
}

void CombatMagicCaster::NotifyStopCast(const CombatController *) {
}

void CombatMagicCaster::SetupAimController(CombatProjectileAimController *) {
}

CombatInventoryItem::CATEGORY CombatMagicCasterOffensive::GetCategory() const {
    return CombatInventoryItem::OFFENSIVE;
}

CombatInventoryItem::CATEGORY CombatMagicCasterWard::GetCategory() const {
    return static_cast<CombatInventoryItem::CATEGORY>((fCombatMagicBuffDuration.uValue.f > spMagicItem->QDuration()) + 2);
}

CombatInventoryItem::CATEGORY CombatMagicCasterRestore::GetCategory() const {
    return CombatInventoryItem::RESTORE;
}

CombatInventoryItem::CATEGORY CombatMagicCasterSummon::GetCategory() const {
    CombatInventoryItemMagic *pNestedObject = spMagicItem;
    if (fCombatMagicTacticalDuration.uValue.f > pNestedObject->QDuration())
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterStagger::GetCategory() const {
    CombatInventoryItemMagic *pNestedObject = spMagicItem;
    if (fCombatMagicTacticalDuration.uValue.f > pNestedObject->QDuration())
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterDisarm::GetCategory() const {
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterCloak::GetCategory() const {
    CombatInventoryItemMagic *pNestedObject = spMagicItem;
    if (fCombatMagicTacticalDuration.uValue.f > pNestedObject->QDuration())
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterLight::GetCategory() const {
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterInvisibility::GetCategory() const {
    CombatInventoryItemMagic *pNestedObject = spMagicItem;
    if (fCombatMagicTacticalDuration.uValue.f > pNestedObject->QDuration())
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterChameleon::GetCategory() const {
    CombatInventoryItemMagic *pNestedObject = spMagicItem;
    if (fCombatMagicTacticalDuration.uValue.f > pNestedObject->QDuration())
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterBoundItem::GetCategory() const {
    CombatInventoryItemMagic *pNestedObject = spMagicItem;
    if (fCombatMagicTacticalDuration.uValue.f > pNestedObject->QDuration())
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterArmor::GetCategory() const {
    CombatInventoryItemMagic *pNestedObject = spMagicItem;
    if (fCombatMagicTacticalDuration.uValue.f > pNestedObject->QDuration())
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterReanimate::GetCategory() const {
    return static_cast<CombatInventoryItem::CATEGORY>((spMagicItem->QEffect()->QEffectSetting()->QEffectArchetype() == EffectArchetypes::PERMANENT_REANIMATE ? FLT_MAX : spMagicItem->QDuration()) >= fCombatMagicTacticalDuration.uValue.f ? 4 : 5);
}

CombatInventoryItem::CATEGORY CombatMagicCasterParalyze::GetCategory() const {
    CombatInventoryItemMagic *pNestedObject = spMagicItem;
    if (fCombatParalyzeTacticalDuration.uValue.f > pNestedObject->QDuration())
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterScript::GetCategory() const {
    CombatInventoryItem::CATEGORY eValue = CombatInventoryItem::OFFENSIVE;
    if (fCombatMagicTacticalDuration.uValue.f <= spMagicItem->QDuration())
        eValue = CombatInventoryItem::TACTICAL;
    return eValue;
}

float GetEffectMagnitudeStandard(const CombatMagicItemData *, EffectItem *apEffect, CombatMagicEffectData *) {
    return apEffect->GetMagnitude();
}

float GetEffectMagnitudeCost(const CombatMagicItemData *, EffectItem *apEffect, CombatMagicEffectData *) {
    return apEffect->QRawCost();
}

float GetEffectScoreStandard(const CombatMagicItemData *apMagicItem, EffectItem *apEffect, CombatMagicEffectData *, float afMagnitude) {
    if (apEffect->IsHostile()) {
        if (apMagicItem->QTarget()) {
            if (apEffect->QEffectSetting()->GetResistanceVariable())
                return apMagicItem->QTarget()->CheckResistance(apMagicItem->QMagic(), apEffect, 0) * afMagnitude;
            return afMagnitude;
        }
        return afMagnitude;
    }
    return afMagnitude;
}

float GetEffectScoreDamageStaminaMagicka(const CombatMagicItemData *apMagicItem, EffectItem *apEffect,
    CombatMagicEffectData *apEffectData, float afMagnitude) {
    float fscore = GetEffectScoreStandard(apMagicItem, apEffect, apEffectData, afMagnitude);
    if (fscore > 0.0f) {
        unsigned int id = apEffectData->ActorValueID;
        const ActorValueInfo *pinfo = static_cast<const ActorValueInfo *>(id ? TESForm::GetFormByNumericID(id) : 0);
        Actor *target = apMagicItem->QTarget();
        if (target) {
            if (!pinfo || target->GetActorValuePercentage(*pinfo) > 0.2f) {
                if (ActorValue::QACTION_POINTS().GetFormID() != apEffectData->ActorValueID
                    && ActorValue::QSTAMINA().GetFormID() != apEffectData->ActorValueID)
                    return fscore;
                if (CombatUtilities::IsActorUsingMelee(apMagicItem->QTarget()))
                    return fscore;
            }
        }
        return 0.0f;
    }
    return fscore;
}

float GetEffectScoreScript(const CombatMagicItemData *, EffectItem *apEffect, CombatMagicEffectData *, float) {
    return apEffect->QEffectSetting()->QAIScore();
}

SettingT<GameSettingCollection> fCombatMagicOffensiveMinCastTime("fCombatMagicOffensiveMinCastTime", 3.0f);

CombatMagicItemData::CombatMagicItemData(const MagicItem *apMagic, CombatController *apCombatController) : pMagic(apMagic),
    pCombatController(apCombatController), pBestEffect(0), fBestEffectScore(-1.0f), pBestEffectData(0), fTotalScore(0.0f),
    bConcentration(const_cast<MagicItem *>(pMagic)->GetCastingType() == MagicSystem::CONCENTRATION) {
    bSelf = !const_cast<MagicItem *>(pMagic)->GetDelivery();
}

CombatInventoryItemMagic *CombatMagicItemData::CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm *apItem, float afScore) const {
    float fValue;
    CombatInventoryItemMagic *pitem = pBestEffectData->CreateItem(aeType, apItem, afScore);
    if (bConcentration)
        fValue = 0.0f;
    else
        fValue = pBestEffect->GetDuration();
    pitem->SetEffect(pBestEffect);
    float fOtherValue = 1.0f;
    if (fValue > 1.0f)
        fOtherValue = fValue;
    pitem->SetMagnitude(pBestEffect->GetMagnitude() * fOtherValue);
    pitem->SetDuration(fValue);
    return pitem;
}

bool CombatMagicItemSkillChecker::CheckValid() {
    const_cast<MagicItem *>(pMagic)->Traverse(*this);
    return bValid;
}

bool CombatMagicCaster::CheckStartCast(const CombatController *apCombatController) {
    return CheckCost(apCombatController);
}

namespace {

MagicCastOnTarget::MagicCastOnTarget(const MagicItem *apItem) : pMagic(apItem), bFound(false) {}

}  // namespace

CombatHandlePtrProxy<Actor> CombatMagicCaster::GetMagicTarget(const CombatController *apCombatController) const {
    return GetMagicTarget(apCombatController, pMagic);
}

bool CombatMagicCaster::CheckTargetEngaged(const CombatController *apCombatController) {
    return apCombatController->GetCombatState()->CheckTargetEngaged();
}

bool CombatMagicCaster::CheckTargetDetected(const CombatController *apCombatController) {
    return apCombatController->GetCombatState()->QTargetDetected();
}

void CombatMagicCaster::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::SaveGame(apSaveGameBuffer);
    CombatFormObject::Save(apSaveGameBuffer, spMagicItem);
}

bool CombatMagicCasterOffensive::CheckStartCast(const CombatController *apCombatController) {
    return WaitTimer.Check() && CheckCost(apCombatController);
}

bool CombatMagicCasterOffensive::CheckStopCast(const CombatController *apCombatController) {
    return CastTimer.Check();
}

CombatInventoryItem::CATEGORY CombatMagicCasterWard::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicBuffDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::DEFENSIVE : CombatInventoryItem::BUFF;
}

bool CombatMagicCasterWard::CheckStartCast(const CombatController *apCombatController) {
    if (!CheckCost(apCombatController) || CheckAlreadyCast(apCombatController) || !CheckTargetValid(apCombatController))
        return false;
    float fValue = spMagicItem->QDuration();
    if (fValue > fCombatMagicDefaultLongDuration.uValue.f)
        return apCombatController->GetCombatState()->QTargetDetected();
    if (fValue > fCombatMagicDefaultShortDuration.uValue.f)
        return apCombatController->GetCombatState()->CheckTargetEngaged();
    if (CheckForHostileTarget(apCombatController, false) || CheckForIncomingProjectile(apCombatController))
        return true;
    return false;
}

CheckForHostileCasterFunctor::CheckForHostileCasterFunctor(float afDistanceSquared, bool abCheckCharge) :
                                                           fDistanceSquared(afDistanceSquared), bCheckCharge(abCheckCharge),
                                                           bHostileCaster(false) {}

bool CheckForHostileCasterFunctor::QHostileCaster() const {
    return bHostileCaster;
}

CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey("MagicRestoreRestrictionTimer");

void CombatMagicCasterRestore::NotifyStopCast(const CombatController *apCombatController) {
    if (fCastStartTimeStamp != -FLT_MAX && pMagic->GetCastingType() == MagicSystem::CONCENTRATION) {
        fTotalMagnitude += fCastStartTimeStamp.ElapsedTime() * spMagicItem->QMagnitude();
        CheckTotalMagnitude(apCombatController, 0.0f);
        fCastStartTimeStamp.Clear();
    }
}

void CombatMagicCasterRestore::Unequip(const CombatController *apCombatController, const CombatInventoryItemMagic *apMagicItem) {
    EffectItem *rax = apMagicItem->QEffect();
    EffectSetting *rdx = rax->QEffectSetting();
    const ActorValueInfo *rcx = rdx->QPrimaryAV();
    float frestrictTime = CombatAIFormulas::CalcRestoreRestrictTime(rcx);
    AITimer buf(frestrictTime);
    apCombatController->QCombatBlackboard()->Set(MagicRestoreRestrictionTimerKey, buf);
}

CombatBlackboardKey<AITimer> MagicSummonRestrictionTimerKey("MagicSummonRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterSummon::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

void CombatMagicCasterSummon::NotifyStopCast(const CombatController *apCombatController) {
    CombatBlackboard *pCombatBlackboard = apCombatController->QCombatBlackboard();
    AITimer kLocal(30.0f);
    pCombatBlackboard->Set(MagicSummonRestrictionTimerKey, kLocal);
}

CombatBlackboardKey<AITimer> MagicStaggerRestrictionTimerKey("MagicStaggerRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterStagger::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

bool CombatMagicCasterStagger::CheckShouldEquip(const CombatController *apCombatController, const CombatInventoryItemMagic *) {
    if (!const_cast<CombatController *>(apCombatController)->IsFleeing()) {
        AITimer *current = &apCombatController->QCombatBlackboard()->GetValue(MagicStaggerRestrictionTimerKey);
        if (current->Check())
            return true;
    }
    return false;
}

CombatBlackboardKey<AITimer> MagicDisarmRestrictionTimerKey("MagicDisarmRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterCloak::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

bool CombatMagicCasterCloak::CheckStopCast(const CombatController *apCombatController) {
    float fcloakRange = fMagicUnitsPerFoot.Float();
    bool bresult = false;
    EffectItem *pEffect = spMagicItem->QEffect();
    float magnitude = pEffect->GetMagnitude();
    float scaled = magnitude * fcloakRange;
    float sum = fCombatMagicCloakDistanceMax.Float() + scaled;
    if (sum < apCombatController->QCombatInventory()->QEffectiveDistanceMin())
        bresult = true;
    return bresult;
}

bool CombatMagicCasterLight::CheckStartCast(const CombatController *apCombatController) {
    bool bresult = false;
    if (CheckCost(apCombatController)) {
        if (!CheckAlreadyCast(apCombatController))
            bresult = true;
    }
    return bresult;
}

bool CombatMagicCasterLight::CheckStopCast(const CombatController *apCombatController) {
    return !const_cast<CombatController *>(apCombatController)->IsSearching();
}

CombatInventoryItem::CATEGORY CombatMagicCasterInvisibility::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

bool CombatMagicCasterInvisibility::CheckStartCast(const CombatController *apCombatController) {
    bool bresult = false;
    if (CheckCost(apCombatController)) {
        if (!CheckAlreadyCast(apCombatController))
            bresult = true;
    }
    return bresult;
}

CombatInventoryItem::CATEGORY CombatMagicCasterChameleon::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

bool CombatMagicCasterChameleon::CheckStartCast(const CombatController *apCombatController) {
    bool bresult = false;
    if (CheckCost(apCombatController)) {
        if (!CheckAlreadyCast(apCombatController))
            bresult = true;
    }
    return bresult;
}

CombatInventoryItem::CATEGORY CombatMagicCasterBoundItem::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

CombatInventoryItem::CATEGORY CombatMagicCasterArmor::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT : CombatInventoryItem::TACTICAL;
}

bool CombatMagicCasterArmor::CheckStartCast(const CombatController *apCombatController) {
    bool bresult = false;
    if (CheckCost(apCombatController)) {
        if (!CheckAlreadyCast(apCombatController))
            bresult = true;
    }
    return bresult;
}

CombatInventoryItem::CATEGORY CombatMagicCasterTargetEffect::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    if (apMagicItem->QDuration() < fCombatMagicTacticalDuration.Float() && apMagicItem->QDuration() != 0.0f)
        return CombatInventoryItem::SUPPORT;
    return CombatInventoryItem::TACTICAL;
}

bool CombatMagicCasterTargetEffect::CheckStartCast(const CombatController *apCombatController) {
    bool bresult = false;
    if (CheckCost(apCombatController) && !CheckAlreadyCast(apCombatController)) {
        if (CheckTargetValid(apCombatController))
            bresult = true;
    }
    return bresult;
}

CombatBlackboardKey<AITimer> MagicReanimateRestrictionTimerKey("MagicReanimateRestrictionTimer");

void CombatMagicCasterReanimate::NotifyStopCast(const CombatController *apCombatController) {
    CombatBlackboard *pCombatBlackboard = apCombatController->QCombatBlackboard();
    AITimer kLocal(30.0f);
    pCombatBlackboard->Set(MagicReanimateRestrictionTimerKey, kLocal);
}

CombatBlackboardKey<AITimer> MagicParalyzeRestrictionTimerKey("MagicParalyzeRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterParalyze::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatParalyzeTacticalDuration.Float() > apMagicItem->QDuration() ? CombatInventoryItem::SUPPORT :
        CombatInventoryItem::TACTICAL;
}

bool CombatMagicCasterParalyze::CheckStartCast(const CombatController *apCombatController) {
    bool bresult = false;
    if (CheckCost(apCombatController)) {
        if (!CheckAlreadyCast(apCombatController))
            bresult = true;
    }
    return bresult;
}

void CombatMagicCasterParalyze::NotifyStopCast(const CombatController *apCombatController) {
    AITimer kAITimer(fCombatMagicParalyzeRestrictTime.uValue.f);
    apCombatController->QCombatBlackboard()->Set(MagicParalyzeRestrictionTimerKey, kAITimer);
}

CombatBlackboardKey<AITimer> MagicScriptRestrictionTimerKey("MagicScriptRestrictionTimer");

CombatInventoryItem::CATEGORY CombatMagicCasterScript::GetCategory(const CombatInventoryItemMagic *apMagicItem) {
    return fCombatMagicTacticalDuration.Float() <= apMagicItem->QDuration() ? CombatInventoryItem::TACTICAL :
        CombatInventoryItem::OFFENSIVE;
}

bool CombatMagicCasterScript::CheckStartCast(const CombatController *apCombatController) {
    bool bresult = false;
    if (CheckCost(apCombatController)) {
        if (!CheckAlreadyCast(apCombatController))
            bresult = true;
    }
    return bresult;
}
