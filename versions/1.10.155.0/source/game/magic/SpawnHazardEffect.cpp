#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/spawnhazardeffect.local.h"
#include "game/misc/taskqueueinterface.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Magic\\SpawnHazardEffect.cpp"

ActiveEffect *SpawnHazardEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 46);
    return new SpawnHazardEffect(apCaster, apSpell, apEffect);
}

void SpawnHazardEffect::Start() {
    TESObjectREFR *ptargetObject = QTarget()->GetTargetStatsObject();
    if (QEffectSetting()->QAssociatedForm()) {
        if (ptargetObject) {
            TaskQueueInterface::GetInstance()->QueueActiveEffectStart(this);
            return;
        }
    }
    Dispel(true);
}

void SpawnHazardEffect::HandleQueuedStart() {
    if (!IsDone())
        SpawnHazard();
}

namespace {

ActiveEffectFactory::AutoAERegistrar spawnHazardRegistrar(EffectArchetypes::SPAWN_HAZARD, SpawnHazardEffect::Instantiate, 0, 0);

}  // namespace
