#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/projectile.h"
#include "game/gameenums.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magiccaster.local.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/magicformulas.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

MagicSystem::CastingSource MagicCaster::GetCastingSource() const {
    return MagicSystem::LEFT_HAND;
}

BSSoundHandle &MagicCaster::GetSoundHandle(MagicSystem::SoundID aeID) {
    return hSounds[aeID];
}
