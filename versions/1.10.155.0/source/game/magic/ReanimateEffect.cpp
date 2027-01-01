#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/commandeffect.h"
#include "game/magic/reanimateeffect.local.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

ReanimateEffect::ReanimateEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect, bool abPermanent) : CommandEffect(apCaster,
                                 apSpell, apEffect), bGettingUp(true), bPermanent(abPermanent) {}

void ReanimateEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&bGettingUp, 1, 1);
    CommandEffect::LoadGame(apLoadGameBuffer);
}

bool ReanimateEffect::ShouldDispelOnDeath() const {
    return !bGettingUp && ActiveEffect::ShouldDispelOnDeath();
}
