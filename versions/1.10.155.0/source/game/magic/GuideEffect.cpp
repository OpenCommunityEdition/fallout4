#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/guideeffect.local.h"
#include "game/magic/magictarget.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Magic\\GuideEffect.cpp"

ClosestQuestTarget::ClosestQuestTarget() : pQuest(0), pTarget(0) {
    hTrackingRef = 0;
}

namespace {

FindNearestObjectiveFunctor::FindNearestObjectiveFunctor() : pClosestQuest(0), pClosestQuestTarget(0), fClosestDistance(FLT_MAX) {}

TESQuestTarget *FindNearestObjectiveFunctor::QClosestQuestTarget() const {
    return pClosestQuestTarget;
}

TESQuest *FindNearestObjectiveFunctor::QClosestQuest() const {
    return pClosestQuest;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FindNearestObjectiveFunctor::QClosestTrackingRef() const {
    return hClosestTrackingRef;
}

}  // namespace

GuideEffect::GuideEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

bool GuideEffect::CheckTarget(ActiveEffectFactory::CheckTargetArgs &arArgs) {
    MagicTarget *pMagicTarget = arArgs.pTarget;
    if (pMagicTarget) {
        TESObjectREFR *pObjectREFR = pMagicTarget->GetTargetAsActor();
        if (pObjectREFR) {
            if (pObjectREFR->QIsPlayer())
                return true;
        }
    }
    return false;
}

ActiveEffect *GuideEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, true, BS_FILE, 165);
    return new GuideEffect(apCaster, apSpell, apEffect);
}

void GuideEffect::Update(float afValue) {}

namespace {

ActiveEffectFactory::AutoAERegistrar guideRegistrar(EffectArchetypes::GUIDE, GuideEffect::Instantiate, 0, GuideEffect::CheckTarget);

}  // namespace
