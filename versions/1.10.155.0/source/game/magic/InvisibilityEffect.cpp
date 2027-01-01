#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/invisibilityeffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

InvisibilityEffect::InvisibilityEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell,
                                       apEffect) {}

void InvisibilityEffect::Update(float afSecondsElapsed) {
    ValueModifierEffect::Update(afSecondsElapsed);
}

ActiveEffect *InvisibilityEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new InvisibilityEffect(apCaster, apSpell, apEffect);
}

void InvisibilityEffect::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    Actor *pActor = apLoadGameBuffer->GetActor();
    ActiveEffect::Revert(apLoadGameBuffer);
    pActor->SetRefraction(true, 0.0f);
}
