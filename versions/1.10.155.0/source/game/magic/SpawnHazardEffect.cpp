#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/spawnhazardeffect.local.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

#undef BS_FILE
#define BS_FILE "Magic\\SpawnHazardEffect.cpp"

ActiveEffect *SpawnHazardEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 46);
    return new SpawnHazardEffect(apCaster, apSpell, apEffect);
}

void SpawnHazardEffect::HandleQueuedStart() {
    if (!IsDone())
        SpawnHazard();
}
