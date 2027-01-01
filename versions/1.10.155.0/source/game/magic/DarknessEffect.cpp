#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/darknesseffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

DarknessEffect::DarknessEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell,
                               apEffect) {}

ActiveEffect *DarknessEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new DarknessEffect(apCaster, apSpell, apEffect);
}
