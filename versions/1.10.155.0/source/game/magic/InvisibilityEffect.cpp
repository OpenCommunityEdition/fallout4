#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/invisibilityeffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

InvisibilityEffect::InvisibilityEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell,
                                       apEffect) {}

void InvisibilityEffect::Update(float afSecondsElapsed) {
    ValueModifierEffect::Update(afSecondsElapsed);
}

void InvisibilityEffect::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    Actor *pActor = apLoadGameBuffer->GetActor();
    ActiveEffect::Revert(apLoadGameBuffer);
    pActor->SetRefraction(true, 0.0f);
}
