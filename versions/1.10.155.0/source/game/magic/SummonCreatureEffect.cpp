#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/magic/summoncreatureeffect.h"
#include "game/magic/summoncreatureeffect.local.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/objects/bgsartobject.h"

#undef BS_FILE
#define BS_FILE "Magic\\SummonCreatureEffect.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern BSFixedString PlaceActorTagC;

BSFixedString PlaceActorTagC("PlaceActor");

const NiRTTI *SummonPlacementEffect::GetRTTI() const {
    return &ms_RTTI;
}

SummonPlacementEffect::SummonPlacementEffect() : pArtObject(0), bAnimationComplete(false) {}

TEMP_EFFECT_TYPE SummonPlacementEffect::GetType() const {
    return MAGIC_SUMMON_EFFECT;
}

NiAVObject *SummonPlacementEffect::QObject() {
    return spArtObject3D;
}

bool SummonPlacementEffect::QAnimationComplete() const {
    return bAnimationComplete;
}

namespace {

ConcreteTempEffectFactory<SummonPlacementEffect, 11> sDefaultSummonEffectFactory;

}  // namespace

SummonPlacementEffect::SummonPlacementEffect(NiPoint3 &arLocation, ActiveEffectReferenceEffectController &arController) :
                                             ReferenceEffect(arController), FixedLocation(arLocation), bAnimationComplete(false) {
    pArtObject = arController.GetHitEffectArt();
}

bool SummonPlacementEffect::Init() {
    if (pController) {
        fAge = pController->GetElapsedTime();
        bFinished = !pController->GetEffectPersists();
    }
    if (pArtObject) {
        BGSArtObjectCloneTask::Create(spCloneTask, pArtObject);
        CheckArtReady();
        return true;
    }
    return false;
}

namespace {

ActiveEffectFactory::AutoAERegistrar summonCreatureRegistrar(EffectArchetypes::SUMMON_CREATURE, SummonCreatureEffect::Instantiate, 0,
    ActiveEffect::CheckTargetActorsOnly);

}  // namespace

SummonCreatureEffect::SummonCreatureEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell,
                                           apEffect) {
    spSummonVisual = 0;
    bPlacement = false;
    bSummonStarted = false;
    bSummonVisualPlaced = false;
    AppearLocation = NiPoint3::ZERO;
    AppearRotation = NiPoint3::ZERO;
}

SummonCreatureEffect::~SummonCreatureEffect() {
    ClearTarget();
}

void SummonCreatureEffect::ClearTargetImpl() {
    if (spSummonVisual)
        spSummonVisual->SetController(0);
    if (QTarget())
        QTarget()->InvalidateCommandedActorEffect(this);
    ActiveEffect::ClearTargetImpl();
}

ActiveEffect *SummonCreatureEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 431);
    return new SummonCreatureEffect(apCaster, apSpell, apEffect);
}

void SummonCreatureEffect::HandleEvent(const BSFixedString &arEvent) {
    if (arEvent == PlaceActorTagC)
        DoSummon();
}
