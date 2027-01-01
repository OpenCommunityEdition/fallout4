#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "game/magic/activeeffect.h"
#include "game/magic/activeeffect.local.h"
#include "game/magic/magictarget.h"
#include "game/magic/referenceeffect.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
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

bool ShouldDeferAudioVisual(TESObjectREFR *apTarget) {
    return apTarget && !apTarget->TESObjectREFR::Get3D();
}

}  // namespace

void ActiveEffect::Revert(BGSLoadFormBuffer *apLoadFormBuffer) {
    eCastingSource = MagicSystem::CASTING_SOURCE_COUNT;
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
