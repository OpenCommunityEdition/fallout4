#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/magic/activeeffect.h"
#include "game/magic/activeeffect.local.h"
#include "game/magic/magictarget.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadGame *pSaveLoadGame;

namespace {

BSContainer::ForEachResult CollectUsedUniqueIDsFunctor::operator()(const BSTSmartPointer<ActiveEffect,
                                                                 BSTSmartPointerIntrusiveRefCount> &arspEffect) {
    if (arspEffect && arspEffect->QUniqueID() != 0)
        kUsedIDs.Add(arspEffect->QUniqueID());
    return BSContainer::Continue;
}

}  // namespace

void ActiveEffect::ClearTarget() {
    if (!TESDataHandler::QInstance().GetClearingData()) {
        StopHitEffects();
        if (pTarget) {
            ClearTargetImpl();
            pTarget = 0;
        }
    }
}

void ActiveEffect::ClearTargetImpl() {}

ActiveEffect::~ActiveEffect() {
    if (pTarget)
        StopHitEffects();
    if (PersistentSound.IsValid()) {
        PersistentSound.Stop();
        PersistentSound.Release(true);
    }
    if (pSpell && pSpell->GetFormTypeAsChar() == 48 && pSpell->IsCreated() && (!pSaveLoadGame || !pSaveLoadGame->GetSaveGameLoading()))
        BGSCreatedObjectManager::QInstance().DecrementRef(static_cast<AlchemyItem *>(pSpell));
}

bool ActiveEffect::CheckTargetActorsOnly(ActiveEffectFactory::CheckTargetArgs &arArgs) {
    return arArgs.pTarget && arArgs.pTarget->GetTargetAsActor();
}

void ActiveEffect::OnAdd(MagicTarget *) {
    EvaluateActiveStatus(0.0f, true);
    bool bpermanent;
    if (QSpell()->GetCastingType() == MagicSystem::CONCENTRATION) {
        if (!QSpell()->GetDelivery() || QSpell()->GetDelivery() == MagicSystem::TARGET_LOCATION)
            bpermanent = true;
        else
            bpermanent = false;
    } else {
        bpermanent = false;
    }
    MagicSystem::SpellType kind = QSpell()->GetSpellType();
    bool bcasterMaintained = kind == MagicSystem::DISEASE || kind == MagicSystem::ABILITY || kind == MagicSystem::ADDICTION
        || (bpermanent && (QSpell()->GetDelivery() || 0.0f == fDuration)) || pEffect->QEffectSetting()->IsBarrierEffect();
    if (bpermanent)
        uiFlags |= 0x2000;
    else
        uiFlags &= ~0x2000;
    if (bcasterMaintained)
        uiFlags |= 0x4000;
    else
        uiFlags &= ~0x4000;
}

void ActiveEffect::SetEnchantmentSource(TESBoundObject *apSource, bool abWornEnchantment) {
    pSource = apSource;
    if (abWornEnchantment)
        uiFlags |= FROM_WORN_ENCHANTMENT;
    else
        uiFlags &= ~FROM_WORN_ENCHANTMENT;
}

EffectSetting *ActiveEffect::QEffectSetting() const {
    return pEffect->QEffectSetting();
}

namespace {

FindAppropriateDisplaceEffect::FindAppropriateDisplaceEffect(const MagicItem *apDisplacementSpell, const SpellItem *apCompareAgainst) :
                                                             pDisplacementSpell(apDisplacementSpell), pSpell(apCompareAgainst),
                                                             bFound(false) {}

}  // namespace

void ActiveEffect::StartHitEffects() {
    if (HitEffectController.GetHitEffectArt() || HitEffectController.GetHitEffectShader()) {
        if (PlayerCharacter::AllowHitEffects(*this)) {
            HitEffectController.SetTarget(GetVisualsTarget());
            TaskQueueInterface::GetInstance()->QueueMHEInstantiateHitEffects(this);
        }
    }
}

namespace {

bool ShouldDeferAudioVisual(TESObjectREFR *apTarget) {
    return apTarget && !apTarget->TESObjectREFR::Get3D();
}

}  // namespace

void ActiveEffect::Revert(BGSLoadFormBuffer *apLoadFormBuffer) {
    eCastingSource = MagicSystem::CASTING_SOURCE_COUNT;
}

void ActiveEffect::SaveActiveEffect(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(pSpell, 0);
    unsigned char ceffectIndex = pSpell->GetEffectItemIndex(pEffect);
    if (1 == 1)
        apSaveGameBuffer->SaveData(&ceffectIndex, 1, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&ceffectIndex, 1, 1, 0);
    apSaveGameBuffer->SaveVariableSizedValue(pEffect->QEffectSetting()->QEffectArchetype());
    unsigned int uieffectIndex = apSaveGameBuffer->StartVariableSizedValue();
    unsigned int isizePosition = apSaveGameBuffer->GetBufferPosition();
    SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetBufferPosition() - isizePosition, uieffectIndex);
}

void ActiveEffect::ForEachHitEffect(ActiveEffect::ForEachHitEffectVisitor &arVisitor) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (BSSimpleList<ReferenceEffect *> *plist = pHitEffects; plist && (plist->GetNext() || plist->GetItem())
        && eresult == BSContainer::Continue; plist = plist->GetNext())
        eresult = arVisitor(*plist->GetItem());
}

namespace {

BSContainer::ForEachResult StopHitEffectsVisitor::operator()(ReferenceEffect &arHitEffect) {
    arHitEffect.SetFinished(true);
    arHitEffect.SetController(0);
    return BSContainer::Continue;
}

}  // namespace

bool ActiveEffect::GetAllowMultipleCastingSourceStacking() const {
    return false;
}

bool ActiveEffect::CheckCustomSkillUseConditions() const {
    return true;
}

float ActiveEffect::GetCustomSkillUseMagnitudeMultiplier(float afValue) const {
    return 1.0f;
}

void ActiveEffect::SetExplosionLocation(const NiPoint3 &arExplosionLocation) {
    HitEffectController.SetWindPoint(arExplosionLocation);
}

bool ActiveEffect::IsCausingHealthDamage() {
    return false;
}

bool ActiveEffect::IsCausingRadDamage() {
    return false;
}

TESObjectREFR *ActiveEffect::GetVisualsTarget() const {
    if (pTarget)
        return pTarget->GetTargetStatsObject();
    return 0;
}

ActiveEffectReplaceTagsFunc::ActiveEffectReplaceTagsFunc(ActiveEffect *apEffect, const char *apBeginTagFormat,
                                                         const char *apEndTagFormat) : pEffect(apEffect),
                                                         pBeginTagFormat(apBeginTagFormat), pEndTagFormat(apEndTagFormat) {}
