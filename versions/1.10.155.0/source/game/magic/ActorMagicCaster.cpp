#include <intrin.h>
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/actormagiccaster.local.h"
#include "game/magic/magiccaster.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/magicformulas.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace MagicUtilities { bool UsesResourceOnRelease(const MagicItem *apSpell, MagicSystem::CastingSource aeSource); }
namespace MagicUtilities { const ActorValueInfo *GetAssociatedResource(const MagicItem *apSpell, MagicSystem::CastingSource aeSource); }
namespace TESObjectREFR_Events { void SendSpellCast(const NiPointer<TESObjectREFR> &ahCaster, unsigned int auiSpellFormID); }
#undef BS_FILE
#define BS_FILE "Magic\\ActorMagicCaster.cpp"
namespace { extern ReticuleController reticuleController; }
extern BGSSaveLoadGame *pSaveLoadGame;

namespace {

ClearControllerEnchantmentEffectsVisitor::ClearControllerEnchantmentEffectsVisitor(ReferenceEffectController *apController) :
                                                                                   pController(apController) {}

ReticuleController::ReticuleController() : uiNextUpdate(0) {}

}  // namespace

void ActorMagicCaster::SaveReticuleController(BGSSaveGameBuffer *apSaveGameBuffer) {
    reticuleController.SaveGame(apSaveGameBuffer);
}

void ActorMagicCaster::LoadReticuleController(BGSLoadGameBuffer *apLoadGameBuffer) {
    reticuleController.LoadGame(apLoadGameBuffer);
}

void ActorMagicCaster::ClearMagicNode() {
    pMagicNode = 0;
}

void ActorMagicCaster::SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem *apSpell) {
    if (pCasterActor && abSuccess) {
        if (!apSpell)
            apSpell = QCurrentSpell();
        if (apSpell) {
            MagicSystem::SpellType espellType = apSpell->GetSpellType();
            if (espellType == MagicSystem::POWER || espellType == MagicSystem::LESSER_POWER)
                pCasterActor->AddCastPower(static_cast<SpellItem *>(apSpell));
            if (!apSpell->IsFood() && !(espellType == MagicSystem::ENCHANTMENT && apSpell->GetDelivery() == MagicSystem::TOUCH
                && !auiTargetCount) && MagicUtilities::UsesResourceOnRelease(apSpell, eCastingSource)) {
                float fcost = apSpell->GetCost(pCasterActor);
                if (GetIsDualCasting())
                    fcost = MagicFormulas::CalcDualCastCost(pCasterActor, fcost);
                const ActorValueInfo *presource = MagicUtilities::GetAssociatedResource(apSpell, eCastingSource);
                if (presource && fcost > 0.0f)
                    pCasterActor->ModActorValue(AVM_DAMAGE, *presource, -fcost);
            }
            int archetype = 11;
            if (!apSpell->HasEffect(EffectArchetypes::INVISIBILITY))
                archetype = apSpell->HasEffect(EffectArchetypes::ETHEREALIZE) ? 41 : -1;
            pCasterActor->DispelAlteredStates(static_cast<EffectArchetypes::ArchetypeID>(archetype));
            if (pCasterActor->QIsPlayer()) {
                EffectSetting *pdominantEffect = apSpell->GetAVEffect();
                if (pdominantEffect && pdominantEffect->QImageSpaceMod())
                    ImageSpaceModifierInstanceForm::TriggerIfNotActive(pdominantEffect->QImageSpaceMod(), 1.0f, 0);
            }
            if (espellType == MagicSystem::SCROLL)
                pCasterActor->RemoveCastScroll(apSpell, eCastingSource);
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,
                HandleManager> > spcasterActor(pCasterActor->GetHandle());
            TESObjectREFR_Events::SendSpellCast(spcasterActor, apSpell->GetFormID());
        }
    }
}

void ActorMagicCaster::AttachLight() {
    Actor *caster = GetCasterAsActor();
    if (!caster->GetCurrentProcessType()) {
        MagicSystem::CastingSource castingSource = eCastingSource;
        MagicItem *pspell = GetCasterAsActor()->QSelectedSpell(castingSource);
        TESObjectLIGH *plight = pspell ? pspell->GetAVEffect()->QLight() : 0;
        if (plight) {
            NiNode *magicNode = GetMagicNode();
            Actor *casterActor = GetCasterAsActor();
            NiLight *pnewLight = plight->GenDynamic(casterActor, magicNode, true, true, true, 0, 0.0f, false);
            BSLight *ptmp = BSShaderManager::QState().pShadowSceneNode[0]->GetQueuedLight(pnewLight);
            spLight = ptmp;
        }
    }
}

void ActorMagicCaster::ReAddLight(ShadowSceneNode &arShadowSceneNode) {
    if (spLight)
        arShadowSceneNode.AddLight(spLight);
}

void ActorMagicCaster::AdjustLight(const NiPoint3 &arAdjustPos) {
    if (spLight) {
        NiLight *plight = spLight->GetLight();
        if (plight) {
            NiPoint3 t;
            t.x = plight->GetWorldTranslate().x - arAdjustPos.x;
            t.y = plight->GetWorldTranslate().y - arAdjustPos.y;
            t.z = plight->GetWorldTranslate().z - arAdjustPos.z;
            plight->SetWorldTranslate(t);
        }
    }
}

void ActorMagicCaster::SetSkipCheckCast() {
    uiFlags |= SKIP_CHECK_CAST;
}

void ActorMagicCaster::UpdateLight() {}

void ActorMagicCaster::FinishCastImpl() {
    if (pCasterActor) {
        pCasterActor->SetWantCasting(eCastingSource, false);
        pCasterActor->SetDualCasting(false);
    }
    uiFlags &= ~0x3;
    fCostCharged = 0.0f;
}

Actor *ActorMagicCaster::GetCasterAsActor() const {
    return pCasterActor;
}

void ActorMagicCaster::DeselectSpellImpl() {
    if (!pSaveLoadGame->GetSaveGameLoading())
        TaskQueueInterface::GetInstance()->QueueAttachDetachCastingAudioVisuals(pCasterActor, eCastingSource, false, true);
    else
        pCasterActor->HandleCastingAudioVisuals(eCastingSource, false, true);
}

void ActorMagicCaster::AdjustActiveEffect(ActiveEffect *apActiveEffect, float afEffectStrength, bool abAdjustOnlyHostileEffectiveness) {
    MagicCaster::AdjustActiveEffect(apActiveEffect, afEffectStrength, abAdjustOnlyHostileEffectiveness);
    if (QCurrentSpell() && QCurrentSpell()->GetDelivery() != MagicSystem::AIMED && GetIsDualCasting())
        MagicCaster::AdjustActiveEffect(apActiveEffect, MagicFormulas::CalcDualCastingEffectivenessMult(pCasterActor,
            apActiveEffect->QSpell()->GetCost(pCasterActor)), false);
}

const BSFixedString &ActorMagicCaster::GetReleaseEvent() {
    MagicSystem::CastingSource source = eCastingSource;
    switch (source) {
    case MagicSystem::LEFT_HAND:
        return FixedStrings::strLeftSpellRelease;
    case MagicSystem::RIGHT_HAND:
        return FixedStrings::strRightSpellRelease;
    default:
        return BSFixedString::QEmptyString();
    }
}

void ActorMagicCaster::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, true, BS_FILE, 1565);
    MagicCaster::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fCostCharged, 4);
    apLoadGameBuffer->LoadFormID(pWaitingForCastingArt);
    apLoadGameBuffer->LoadData(&uiFlags, 4);
    if (QIsCasting() && static_cast<unsigned int>(eCastingSource) <= 1)
        uiFlags |= 0x10;
    else
        uiFlags &= ~0x10;
    uiFlags &= ~0x20;
    LoadGameSubBuffer.DeleteBuffer();
    LoadGameSubBuffer.LoadGame(apLoadGameBuffer);
}

TESObjectREFR *ActorMagicCaster::GetCasterStatsObject() const {
    return pCasterActor;
}

void ActorMagicCaster::PrepareSound(MagicSystem::SoundID aeID, MagicItem *apSpell) {
    if (!apSpell) {
        Actor *s = pCasterActor;
        if (s && static_cast<unsigned int>(eCastingSource) <= 3)
            apSpell = s->QSelectedSpell(eCastingSource);
    }
    MagicCaster::PrepareSound(aeID, apSpell);
}

MagicSystem::CastingSource ActorMagicCaster::GetCastingSource() const {
    return eCastingSource;
}

bool ActorMagicCaster::GetIsDualCasting() const {
    return (uiFlags & DUAL_CAST) != 0;
}

void ActorMagicCaster::SetDualCasting(bool abValue) {
    if (abValue)
        uiFlags |= DUAL_CAST;
    else
        uiFlags &= ~DUAL_CAST;
}
