#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/commandeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/reanimateeffect.local.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

ReanimateEffect::ReanimateEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect, bool abPermanent) : CommandEffect(apCaster,
                                 apSpell, apEffect), bGettingUp(true), bPermanent(abPermanent) {}

void ReanimateEffect::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&bGettingUp, 1, 0);
    CommandEffect::SaveGame(apSaveGameBuffer);
}

void ReanimateEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&bGettingUp, 1, 1);
    CommandEffect::LoadGame(apLoadGameBuffer);
}

bool ReanimateEffect::ShouldDispelOnDeath() const {
    return !bGettingUp && ActiveEffect::ShouldDispelOnDeath();
}

namespace {

ActiveEffectFactory::AutoAERegistrar reanimateRegistrar(EffectArchetypes::REANIMATE, ReanimateEffect::Instantiate, 0,
    ReanimateEffect::CheckTarget);

ActiveEffectFactory::AutoAERegistrar permanentReanimateRegistrar(EffectArchetypes::PERMANENT_REANIMATE,
    ReanimateEffect::InstantiatePermanent, 0, ReanimateEffect::CheckTarget);

}  // namespace
