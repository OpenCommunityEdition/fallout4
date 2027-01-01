#include <float.h>
#include <math.h>
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/gameenums.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magiccaster.local.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/aiformulas.h"
#include "shared/formulas/magicformulas.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fCombatDistance;
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

ReleaseSoundFunctor::ReleaseSoundFunctor(MagicCaster &arCaster) : rCaster(arCaster) {}

void MagicCaster::SetCurrentSpell(MagicItem *apSpell) {
    pCurrentSpell = apSpell;
    if (apSpell) {
        SetCastingTimerForCharge();
    } else {
        fNextTargetUpdate = 0.0f;
        fCastingTimer = 0.0f;
        fCurrentSpellCost = 1.0f;
    }
    eState = NO_SPELL;
    SetCurrentSpellImpl(apSpell);
}

void MagicCaster::SetCurrentSpellImpl(MagicItem *apMagicItem) {}

void MagicCaster::RequestCast() {
    eState = REQUEST;
    RequestCastImpl();
}

void MagicCaster::StartCharge() {
    eState = CHARGE;
    if (StartChargeImpl())
        PlaySound(MagicSystem::ESSID_CHARGE);
}

void MagicCaster::StartReady() {
    eState = READY;
    StartReadyImpl();
    if (eState == READY)
        PlaySound(MagicSystem::ESSID_READY_LOOP);
}

void MagicCaster::StartCast() {
    eState = CAST;
    if (pCurrentSpell->GetCastingType() == MagicSystem::CONCENTRATION)
        fProjectileTimer = 0.0f;
    StartCastImpl();
}

void MagicCaster::CastWornEnchantment(MagicItem *apSpell, TESBoundObject *apSource, bool abLoadCast) {
    if (apSpell) {
        pCurrentSpell = apSpell;
        SetCastingTimerForCharge();
        eState = NO_SPELL;
        SetCurrentSpellImpl(apSpell);
        unsigned int uiValue = 0;
        FindTargets(0.0f, uiValue, apSource, abLoadCast, false);
    }
}

void MagicCaster::Update(float afDelta) {
    switch (QMagicCasterState()) {
    case CHARGE:
        fCastingTimer -= afDelta;
        if (QCastingTimerExpired()) {
            SetMagicCasterState(READY);
            fCastingTimer = 0.0f;
            fNextTargetUpdate = 0.0f;
            StartReadyImpl();
            if (QMagicCasterState() == READY)
                PlaySound(MagicSystem::ESSID_READY_LOOP);
        }
        break;
    case FIND_TARGETS: {
        MagicItem *pcurrentSpell = QCurrentSpell();
        if (pcurrentSpell) {
            ModCastingTimer(afDelta);
            if (pcurrentSpell->GetCastingType() == MagicSystem::CONCENTRATION) {
                if (pcurrentSpell->GetDelivery() == MagicSystem::AIMED) {
                    fProjectileTimer -= afDelta;
                    if (fProjectileTimer <= 0.0f) {
                        fProjectileTimer = BGSProjectile::GetRelaunchInterval(FireProjectileFromSource());
                        SendCastingDetectionEvent(pcurrentSpell);
                    }
                }
                float fcd = pcurrentSpell->GetFixedCastDuration();
                if (fcd > 0.0f && fcd < fCastingTimer) {
                    InterruptCast(false);
                } else if (fCastingTimer >= fNextTargetUpdate) {
                    ReleaseCast(0, true);
                    SetNextTargetUpdate();
                }
            }
        }
        break;
    }
    }
}

void MagicCaster::InterruptCast(bool abRefund) {
    if (pCurrentSpell) {
        InterruptCastImpl(abRefund);
        hSounds[1].Stop();
        hSounds[2].Stop();
        hSounds[4].Stop();
        eState = ERR_CANNOT_CAST;
        SpellCast(false, 0, 0);
        FinishCast();
    }
}

void MagicCaster::SelectSpell() {
    SelectSpellImpl();
}

void MagicCaster::SelectSpellImpl() {}

void MagicCaster::DeselectSpell() {
    if (pCurrentSpell) {
        InterruptCastImpl(true);
        hSounds[1].Stop();
        hSounds[2].Stop();
        hSounds[4].Stop();
        eState = ERR_CANNOT_CAST;
        SpellCast(false, 0, 0);
        FinishCast();
    }
    DeselectSpellImpl();
}

void MagicCaster::DeselectSpellImpl() {}

MagicCaster::FindTargetsInAreaFunctor::FindTargetsInAreaFunctor(MagicCaster &arCaster, MagicTarget *apTarget, bool abLoadCast,
                                                                EffectItem *apEffectItem, EffectItem *apDominantEffect, MagicItem *apSpell,
                                                                TESBoundObject *apSource, float afEffectivenessMult,
                                                                bool abAdjustOnlyHostileEffectiveness,
                                                                bool abTargetLocationEffectAppliedToCaster,
                                                                const NiPoint3 &arExplosionLocation, bool abSkipAreaCheck,
                                                                Projectile *apProjectile) : rCaster(arCaster), pTarget(apTarget),
                                                                pEffectItem(apEffectItem), pDominantEffect(apDominantEffect),
                                                                pSpell(apSpell), pSource(apSource),
                                                                fEffectivenessMult(afEffectivenessMult), rLocation(arExplosionLocation),
                                                                pProjectile(apProjectile), uiTargetCount(0), bLoadCast(abLoadCast),
                                                                bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
                                                                bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster), bSkipAreaCheck(abSkipAreaCheck), bProjectileCollision(false) {
    float fFloat = fMagicUnitsPerFoot.Float();
    int iArea = apEffectItem->GetArea();
    fAreaSq = static_cast<float>(iArea) * fFloat * (static_cast<float>(iArea) * fFloat);
    pActorCaster = rCaster.GetCasterAsActor();
}

MagicCaster::PostCreationCallback::PostCreationCallback(MagicCaster &arCaster, bool abLoadCast, EffectItem *apEffectItem,
                                                        EffectItem *apDominantEffect, float afEffectivenessMult,
                                                        bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                                                        const NiPoint3 &arExplosionLocation, Projectile *apProjectile) : rCaster(arCaster),
                                                        pEffectItem(apEffectItem), pDominantEffect(apDominantEffect),
                                                        pProjectile(apProjectile), fEffectivenessMult(afEffectivenessMult),
                                                        rLocation(arExplosionLocation), bLoadCast(abLoadCast),
                                                        bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
                                                        bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
                                                        bProjectileCollision(false), bDualCasting(false) {
    pActorCaster = arCaster.GetCasterAsActor();
}

SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
SettingT<INISettingCollection> fMagicTargetLocationExtraLargeActorRadius("fMagicTargetLocationExtraLargeActorRadius:Gameplay", 256.0f);

void MagicCaster::AdjustActiveEffect(ActiveEffect *apActiveEffect, float afEffectStrength, bool abAdjustOnlyHostileEffectiveness) {
    if (apActiveEffect)
        apActiveEffect->Adjust(afEffectStrength, abAdjustOnlyHostileEffectiveness);
}

void MagicCaster::FinishCast() {
    MagicItem *pcurrentSpell = QCurrentSpell();
    if (&Projectile::Manager::QInstance() && pcurrentSpell && pcurrentSpell->GetCastingType() == MagicSystem::CONCENTRATION
        && pcurrentSpell->GetDelivery() == MagicSystem::AIMED) {
        ProjectileLaunchData data;
        data.pShooter = GetCasterObjectReference(0);
        bool b = GetIsDualCasting();
        data.pProjectileBase = pcurrentSpell->GetAVEffect()->GetProjectile(b);
        data.eCastingSource = GetCastingSource();
        Projectile::FindMatchingProjectileFunctor functor;
        NiPointer<Projectile> spprojectile = Projectile::Manager::QInstance().Find(data, functor);
        if (spprojectile)
            spprojectile->Kill();
    }
    FinishCastImpl();
    pCurrentSpell = 0;
    ResetCastingTimer();
    ResetCurrentSpellCost();
    SetMagicCasterState(NO_SPELL);
    SetCurrentSpellImpl(0);
    hDesiredTarget = BSUntypedPointerHandle<>::hNull;
    SetMagicCasterState(NO_SPELL);
    SetDualCasting(false);
}

void MagicCaster::CheckPotentialTouchTarget(Actor *apTarget, Actor **apClosestActor, float *afClosestDelta) {
    Actor *pactor = 0;
    TESObjectREFR *pcaster = GetCasterObjectReference(&pactor);
    float freach;
    if (pactor)
        freach = pactor->GetReach() * pactor->GetScale();
    else
        freach = fCombatDistance.uValue.f;
    float frange;
    if (pactor) {
        const Actor *pattacker = pactor;
        float fdelta = CombatUtilities::CalculateMeleeDistanceSquared(pattacker, apTarget);
        frange = BSSqrt(fdelta - CombatUtilities::GetAttackerTargetExtents(pattacker, apTarget));
        if (frange <= 0.0f)
            frange = 0.0f;
    } else {
        frange = pcaster->GetDistanceFromReference(apTarget, false, false);
    }
    if (frange > freach)
        return;
    float fValue = FLT_MAX;
    if (pactor && !CombatUtilities::IsTargetWithinStrikeAngle(pactor, apTarget, 0, 1.0f, &fValue, false))
        return;
    if (fValue <= *afClosestDelta) {
        *afClosestDelta = fValue;
        *apClosestActor = apTarget;
    }
}

bool MagicCaster::FireProjectile(EffectItem *apEffect, const NiPoint3 &arOrigin, const bhkPickData *apPickData) {
    Actor *pcasterActor = 0;
    TESObjectREFR *pcasterREFR = GetCasterObjectReference(&pcasterActor);
    CombatController *pcc = 0;
    float fz;
    float fx;
    if (pcasterActor) {
        pcc = pcasterActor->QCombatController();
        fz = pcasterActor->GetHeading();
        fx = pcasterActor->GetLooking();
    } else {
        fz = pcasterREFR->GetAngleOnReference().z;
        fx = pcasterREFR->GetAngleOnReference().x;
    }
    EffectSetting *setting;
    return apEffect && (!apPickData || TestProjectilePlacement(*apEffect, *apPickData)) && (setting = apEffect->QEffectSetting(),
        FireProjectile(setting->GetProjectile(GetIsDualCasting()), pcasterREFR, pcc, arOrigin, fz, fx, apEffect->GetArea(), apPickData));
}

unsigned int MagicCaster::GetMagicCasterFormID() {
    TESObjectREFR *pCasterObjectReference = GetCasterObjectReference(0);
    if (pCasterObjectReference)
        return pCasterObjectReference->GetFormID();
    return 0;
}

MagicCaster *MagicCaster::GetMagicCasterByNumericID(unsigned int aiFormID) {
    TESForm *pFormByNumericID = TESForm::GetFormByNumericID(aiFormID);
    if (pFormByNumericID) {
        TESObjectREFR *pReference = pFormByNumericID->IsReference();
        if (pReference)
            return pReference->GetMagicCaster(MagicSystem::CASTING_SOURCE_COUNT);
        return 0;
    }
    return 0;
}

bool MagicCaster::CheckCast(MagicItem *apMagicItem, bool abValue, float *apValue, MagicSystem::CannotCastReason *apCannotCastReason,
                            bool abValue2) {
    if (apValue)
        *apValue = 1.0f;
    if (apCannotCastReason)
        *apCannotCastReason = MagicSystem::NOCAST_OK;
    return true;
}

ActorTargetCheck::ActorTargetCheck(const NiPoint3 &arExplosionLocation, Actor *apCaster, bool abIgnoreLOS) :
                                   rExplosionLocation(arExplosionLocation), pCaster(apCaster), bIgnoreLOS(abIgnoreLOS) {}

SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);

void MagicCaster::FinishLoadGame(BGSLoadFormBuffer *apLoadFormBuffer) {
    MagicItem *pCurrentSpell2 = pCurrentSpell;
    if (pCurrentSpell2) {
        for (int i = 0; i <= 4; ++i)
            PrepareSound(static_cast<MagicSystem::SoundID>(i), pCurrentSpell2);
    }
}

#ifdef BETAVERSION
const char *MagicCaster::GetLastSpellCastText() const {
    if (pLastSpellCast)
        return pLastSpellCast->GetFullName();
    return "NONE";
}
#endif

Actor *MagicCaster::GetCasterAsActor() const {
    return 0;
}

TESObjectREFR *MagicCaster::GetCasterObjectReference(Actor **appCasterActor) const {
    TESObjectREFR *pCasterStatsObject = GetCasterStatsObject();
    if (appCasterActor)
        *appCasterActor = GetCasterAsActor();
    if (!pCasterStatsObject)
        return GetCasterAsActor();
    return pCasterStatsObject;
}

void MagicCaster::SetCastingTimerForCharge() {
    if (pCurrentSpell) {
        fCastingTimer = pCurrentSpell->GetChargeTime();
        if (GetIsDualCasting())
            fCastingTimer = MagicFormulas::CalcDualCastingTime(GetCasterAsActor(), fCastingTimer);
    }
}

void MagicCaster::GetDefaultProjectileOrigin(NiPoint3 &arResult, TESObjectREFR *apCasterREFR) {
    if (!apCasterREFR)
        apCasterREFR = GetCasterObjectReference(0);
    NiNode *pnode = GetMagicNode();
    if (pnode) {
        arResult = pnode->GetWorldTranslate();
    } else if (apCasterREFR)
        arResult = apCasterREFR->GetLocationOnReference();
}

PrepareSoundFunctor::PrepareSoundFunctor(MagicCaster &arCaster, MagicItem *apSpell) : rCaster(arCaster), pSpell(apSpell) {}

BSContainer::ForEachResult PrepareSoundFunctor::operator()(MagicSystem::SoundID aeID) const {
    rCaster.PrepareSound(aeID, pSpell);
    return BSContainer::Continue;
}

void MagicCaster::PrepareCastingSounds(MagicItem *apSpell) {
    for (int i = 0; i <= 4; ++i)
        PrepareSound(static_cast<MagicSystem::SoundID>(i), apSpell);
}

StopSoundFunctor::StopSoundFunctor(MagicCaster &arCaster) : rCaster(arCaster) {}

void MagicCaster::StopCastingSounds() {
    for (int i = 0; i <= 4; ++i)
        hSounds[i].Stop();
}

void MagicCaster::StopSound(MagicSystem::SoundID aeID) {
    hSounds[aeID].Stop();
}

void MagicCaster::ReleaseSound(MagicSystem::SoundID aeID) {
    if (hSounds[aeID].IsValid())
        hSounds[aeID].Release(true);
}

void MagicCaster::PlayReleaseSound(MagicItem *apSpell) {
    bool playRelease = true;
    if (apSpell->GetCastingType() == MagicSystem::CONCENTRATION) {
        PlaySound(MagicSystem::ESSID_CAST_LOOP);
        Actor *pcasterActor = GetCasterAsActor();
        playRelease = pcasterActor && pcasterActor->QIsPlayer();
    }
    if (playRelease)
        PlaySound(MagicSystem::ESSID_RELEASE);
    SendCastingDetectionEvent(apSpell);
}

void MagicCaster::SendCastingDetectionEvent(MagicItem *apSpell) {
    Actor *pcasterActor = GetCasterAsActor();
    if (apSpell && pcasterActor && pcasterActor->GetCurrentAIProcess()) {
        float fsendEvent = 1.0f;
        BGSObjectInstance spellInstance(apSpell, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_SPELL_CASTING_SOUND_EVENT, pcasterActor, &spellInstance, &fsendEvent);
        if (fsendEvent != 0.0f) {
            EffectSetting *pavEffect = apSpell->GetAVEffect();
            if (pavEffect) {
                int isoundvalue = AiFormulas::GetSoundLevelValue(pavEffect->QCastingSoundLevel(), 1.0f);
                pcasterActor->GetCurrentAIProcess()->SetActorsDetectionEvent(pcasterActor, pcasterActor->GetLocationOnReference(),
                    isoundvalue, pcasterActor);
                pcasterActor->SetActionSoundValue(isoundvalue);
            }
        }
    }
}

MagicSystem::CastingSource MagicCaster::GetCastingSource() const {
    return MagicSystem::LEFT_HAND;
}

BSSoundHandle &MagicCaster::GetSoundHandle(MagicSystem::SoundID aeID) {
    return hSounds[aeID];
}
