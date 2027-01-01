#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/bgsdualcastdata.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace EffectArchetypes { void GetEffectSettingFlags(EffectArchetypes::ArchetypeID aeID, unsigned int &aruiOverride, unsigned int &aruiDisable); }
namespace EffectArchetypes { const char *GetArchetypeName(EffectArchetypes::ArchetypeID aeID); }
namespace EffectArchetypes { bool IsFlagSet(ArchetypeID, unsigned int); }

EffectSettingDataSaveStruct::EffectSettingDataSaveStruct() : iFlags(0), fBaseCost(0.0f) {}

EffectSettingDataSaveStruct::EffectSettingDataSaveStruct(EffectSetting::EffectSettingData *apData) : iFlags(apData->iFlags),
    fBaseCost(apData->fBaseCost), uiAssociatedForm(apData->pAssociatedForm ? apData->pAssociatedForm->GetFormID() : 0),
    uiAssociatedSkill(apData->pAssociatedSkill ? apData->pAssociatedSkill->GetFormID() : 0),
    uiResistVariable(apData->pResistVariable ? apData->pResistVariable->GetFormID() : 0),
    iNumCounterEffects(apData->iNumCounterEffects), uiLight(apData->pLight ? apData->pLight->GetFormID() : 0),
    fTaperWeight(apData->fTaperWeight), uiEffectShader(apData->pEffectShader ? apData->pEffectShader->GetFormID() : 0),
    uiEnchantEffect(apData->pEnchantEffect ? apData->pEnchantEffect->GetFormID() : 0), iMinimumSkill(apData->iMinimumSkill),
    iSpellmakingArea(apData->iSpellmakingArea), fSpellmakingChargeTime(apData->fSpellmakingChargeTime),
    fTaperCurve(apData->fTaperCurve), fTaperDuration(apData->fTaperDuration), fSecondaryAVWeight(apData->fSecondaryAVWeight),
    eArchetype(apData->eArchetype), uiPrimaryAV(apData->pPrimaryAV ? apData->pPrimaryAV->GetFormID() : 0),
    uiProjectileBase(apData->pProjectileBase ? apData->pProjectileBase->GetFormID() : 0),
    uiExplosion(apData->pExplosion ? apData->pExplosion->GetFormID() : 0), eCastingType(apData->eCastingType),
    eDelivery(apData->eDelivery), uiSecondaryAV(apData->pSecondaryAV ? apData->pSecondaryAV->GetFormID() : 0),
    uiCastingArt(apData->pCastingArt ? apData->pCastingArt->GetFormID() : 0),
    uiHitEffectArt(apData->pHitEffectArt ? apData->pHitEffectArt->GetFormID() : 0),
    uiImpactDataSet(apData->pImpactDataSet ? apData->pImpactDataSet->GetFormID() : 0), fSkillUsageMult(apData->fSkillUsageMult),
    uiDualCastData(apData->pDualCastData ? apData->pDualCastData->GetFormID() : 0), fDualCastScale(apData->fDualCastScale),
    uiEnchantEffectArt(apData->pEnchantEffectArt ? apData->pEnchantEffectArt->GetFormID() : 0),
    uiHitVisuals(apData->pHitVisuals ? apData->pHitVisuals->GetFormID() : 0),
    uiEnchantVisuals(apData->pEnchantVisuals ? apData->pEnchantVisuals->GetFormID() : 0),
    uiEquipAbility(apData->pEquipAbility ? apData->pEquipAbility->GetFormID() : 0),
    uiImageSpaceMod(apData->pImageSpaceMod ? apData->pImageSpaceMod->GetFormID() : 0),
    uiPerk(apData->pPerk ? apData->pPerk->GetFormID() : 0), eCastingSoundLevel(apData->eCastingSoundLevel), fAIScore(apData->fAIScore),
    fAIDelayTime(apData->fAIDelayTime) {
}

EffectSetting::EffectSetting() : pFilterValidationFunction(0), pFilterValidationItem(0), iEffectLoadedCount(0),
    iAssociatedItemLoadedCount(0) {
    SetFormType(MGEF_ID);
}

void EffectSetting::ClearData() {
    EffectSounds.Clear(true);
    Conditions.ClearAllConditionItems();
}

void EffectSetting::SetProjectile(BGSProjectile *apProjectile) {
    data.pProjectileBase = apProjectile;
    if (apProjectile && (apProjectile->GetData()->iFlags & 0x200000) != 0)
        data.iFlags |= 0x2000000;
    else
        data.iFlags &= ~0x2000000;
}

EffectSetting *EffectSetting::CreateFilter() {
    EffectSetting *pEffectSetting = new EffectSetting;
    pEffectSetting->data.iFlags = 0;
    pEffectSetting->data.pAssociatedSkill = 0;
    return pEffectSetting;
}

int EffectSetting::IncAssociatedItemLoadedCount() {
    int v = iAssociatedItemLoadedCount;
    if (v < 0) {
        v--;
        iAssociatedItemLoadedCount = v;
        return v;
    }
    v++;
    iAssociatedItemLoadedCount = v;
    return v;
}

int EffectSetting::DecAssociatedItemLoadedCount() {
    int v = iAssociatedItemLoadedCount;
    if (v < 0) {
        v++;
        iAssociatedItemLoadedCount = v;
        return v;
    }
    if (v > 0) {
        v--;
        iAssociatedItemLoadedCount = v;
    }
    return v;
}

int EffectSetting::QueueAssociatedItem() {
    if (iAssociatedItemLoadedCount <= 0)
        --iAssociatedItemLoadedCount;
    return iAssociatedItemLoadedCount;
}

bool EffectSetting::IsAssociatedItemLoaded() {
    return iAssociatedItemLoadedCount > 0;
}

bool EffectSetting::IsAssociatedItemQueued() {
    return iAssociatedItemLoadedCount < 0;
}

int EffectSetting::IncEffectLoadedCount() {
    int v = iEffectLoadedCount;
    if (v < 0) {
        v--;
        iEffectLoadedCount = v;
        return v;
    }
    v++;
    iEffectLoadedCount = v;
    return v;
}

int EffectSetting::DecEffectLoadedCount() {
    int v = iEffectLoadedCount;
    if (v < 0) {
        v++;
        iEffectLoadedCount = v;
        return v;
    }
    if (v > 0) {
        v--;
        iEffectLoadedCount = v;
    }
    return v;
}

int EffectSetting::QueueEffect() {
    int v = iEffectLoadedCount;
    if (v <= 0) {
        v--;
        iEffectLoadedCount = v;
    }
    return v;
}

bool EffectSetting::IsEffectLoaded() {
    return iEffectLoadedCount > 0;
}

bool EffectSetting::IsEffectQueued() {
    return iEffectLoadedCount < 0;
}

const char *EffectSetting::GetObjectTypeName() const {
    const EffectSetting *record = this;
    EffectArchetypes::ArchetypeID archetype = record->data.eArchetype;
    return EffectArchetypes::GetArchetypeName(archetype);
}

BGSKeyword *EffectSetting::GetAssociatedKeyword() const {
    TESForm *pform = QAssociatedForm();
    if (pform && pform->GetFormTypeAsChar() == 4)
        return static_cast<BGSKeyword *>(pform);
    return 0;
}

void EffectSetting::SetSound(MagicSystem::SoundID aeID, BGSSoundDescriptorForm *apSound) {
    unsigned int iindex = 0;
    bool bfound = false;
    while (!bfound && iindex < EffectSounds.QSize()) {
        if ((&EffectSounds.GetFirst())[iindex].eID == aeID)
            bfound = true;
        else
            ++iindex;
    }
    if (apSound) {
        if (bfound)
            (&EffectSounds.GetFirst())[iindex].pSound = apSound;
        else
            EffectSounds.Add(aeID, apSound);
    } else if (bfound)
        EffectSounds.Remove(iindex, 1);
}

BGSImpactData *EffectSetting::GetImpactData(bool abDualCasting, unsigned int aehkMatType) {
    BGSImpactDataSet *presult = QImpactDataSet();
    if (abDualCasting) {
        BGSDualCastData *o = data.pDualCastData;
        if (o) {
            BGSImpactDataSet *alt = o->QImpactDataSet();
            if (alt)
                presult = alt;
        }
    }
    if (presult)
        return presult->GetImpactData(aehkMatType);
    return 0;
}

BGSProjectile *EffectSetting::GetProjectile(bool abDualCasting) {
    BGSProjectile *presult = QProjectile();
    if (abDualCasting) {
        BGSDualCastData *o = data.pDualCastData;
        if (o) {
            BGSProjectile *alt = o->QProjectile();
            if (alt)
                presult = alt;
        }
    }
    return presult;
}

BGSExplosion *EffectSetting::GetExplosion(bool abDualCasting) {
    BGSExplosion *presult = QExplosion();
    if (abDualCasting) {
        BGSDualCastData *o = data.pDualCastData;
        if (o) {
            BGSExplosion *alt = o->QExplosion();
            if (alt)
                presult = alt;
        }
    }
    return presult;
}

TESEffectShader *EffectSetting::GetEffectShader(bool abDualCasting) {
    TESEffectShader *presult;
    if (data.pHitVisuals)
        presult = data.pHitVisuals->QEffectShader();
    else
        presult = data.pEffectShader;
    if (abDualCasting) {
        BGSDualCastData *o = data.pDualCastData;
        if (o) {
            TESEffectShader *alt = o->QEffectShader();
            if (alt)
                presult = alt;
        }
    }
    return presult;
}

BGSArtObject *EffectSetting::GetHitEffectArt(bool abDualCasting) {
    BGSArtObject *presult;
    if (data.pHitVisuals)
        presult = data.pHitVisuals->QArtObject();
    else
        presult = data.pHitEffectArt;
    if (abDualCasting) {
        BGSDualCastData *o = data.pDualCastData;
        if (o) {
            BGSArtObject *alt = o->QHitEffectArt();
            if (alt)
                presult = alt;
        }
    }
    return presult;
}

BGSImpactDataSet *EffectSetting::GetImpactDataSet(bool abDualCasting) {
    BGSImpactDataSet *presult = QImpactDataSet();
    if (abDualCasting) {
        BGSDualCastData *o = data.pDualCastData;
        if (o) {
            BGSImpactDataSet *alt = o->QImpactDataSet();
            if (alt)
                presult = alt;
        }
    }
    return presult;
}

bool EffectSetting::IsHitEffectArtScaleOverridden() const {
    BGSDualCastData *state = data.pDualCastData;
    if (state && state->QHitEffectArt() && !state->IsFlagSet(BGSDualCastData::HITEFFECT_INHERIT_SCALE))
        return true;
    return false;
}

bool EffectSetting::RewardsSkillUseWithoutTarget() const {
    return EffectArchetypes::IsFlagSet(data.eArchetype, 256);
}

bool EffectSetting::CheckConditions(TESObjectREFR *apEffectTarget, TESObjectREFR *apSpellCaster) {
    return Conditions.IsTrue(apEffectTarget, apSpellCaster);
}

bool EffectSetting::DoesExplosionHandleMagicFindTargets() const {
    BGSExplosion *o = data.pExplosion;
    if (o) {
        if (o->GetHandlesMagicFindTargets())
            return true;
    }
    return false;
}

const ActorValueInfo *EffectSetting::GetResistanceVariable() const {
    if (data.eArchetype == EffectArchetypes::DAMAGE) {
        TESForm *o = QAssociatedForm();
        if (o)
            return static_cast<BGSDamageType *>(o)->QResistance();
        return 0;
    }
    return data.pResistVariable;
}

void EffectSetting::SetEffectArchetype(EffectArchetypes::ArchetypeID aeID) {
    EffectSetting *bytes = this;
    bytes->data.eArchetype = aeID;
    unsigned int earchetypeOverrideFlags = 0;
    unsigned int earchetypeDisabledFlags = 0;
    EffectArchetypes::GetEffectSettingFlags(aeID, earchetypeOverrideFlags, earchetypeDisabledFlags);
    if (earchetypeOverrideFlags)
        bytes->data.iFlags |= earchetypeOverrideFlags;
}

bool EffectSetting::ShouldNegateMagnitude(const ActorValueInfo &arActorValue) {
    bool detrimental = (data.iFlags & 4) != 0;
    bool damageIncreasesValue = arActorValue.IsFlagSet(static_cast<ActorValue::Flags>(0x4000000));
    return (detrimental && !damageIncreasesValue) || (!detrimental && damageIncreasesValue);
}
