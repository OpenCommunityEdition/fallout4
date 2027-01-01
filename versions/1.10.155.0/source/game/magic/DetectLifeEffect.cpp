#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/detectlifeeffect.local.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

DetectLifeEffect::DetectLifeEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

ActiveEffect *DetectLifeEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new DetectLifeEffect(apCaster, apSpell, apEffect);
}

void DetectLifeEffect::Update(float afSecondsElapsed) {
    DoStandardCustomSkillUsage(afSecondsElapsed);
}
