#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/disarmeffect.local.h"
#include "game/magic/magictarget.h"
#include "game/magic/staggereffect.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

DisarmEffect::DisarmEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : StaggerEffect(apCaster, apSpell, apEffect) {}

ActiveEffect *DisarmEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new DisarmEffect(apCaster, apSpell, apEffect);
}

namespace {

ActiveEffectFactory::AutoAERegistrar disarmRegistrar(EffectArchetypes::DISARM, DisarmEffect::Instantiate, 0, DisarmEffect::CheckTarget);

}  // namespace
