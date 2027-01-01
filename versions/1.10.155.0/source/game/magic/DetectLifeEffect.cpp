#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/detectlifeeffect.local.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

DetectLifeEffect::DetectLifeEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

ActiveEffect *DetectLifeEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new DetectLifeEffect(apCaster, apSpell, apEffect);
}

bool DetectLifeEffect::CheckTarget(ActiveEffectFactory::CheckTargetArgs &arArgs) {
    Actor *pActor = arArgs.pCaster;
    if (pActor) {
        if (pActor->QIsPlayer()) {
            MagicTarget *pMagicTarget = arArgs.pTarget;
            if (pMagicTarget) {
                if (pMagicTarget->GetTargetAsActor())
                    return true;
            }
        }
    }
    return false;
}

void DetectLifeEffect::Update(float afSecondsElapsed) {
    DoStandardCustomSkillUsage(afSecondsElapsed);
}

ActiveEffectFactory::AutoAERegistrar DetectLifeEffect::Registrar(EffectArchetypes::DETECT_LIFE, DetectLifeEffect::Instantiate, 0,
    DetectLifeEffect::CheckTarget);
