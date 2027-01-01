#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/invisibilityeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

namespace MagicSystem { float GetInvisibilityMaxRefraction(); }
namespace MagicSystem { float GetInvisibilityMinRefraction(); }
extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

ActiveEffectFactory::AutoAERegistrar invisibilityRegistrar(EffectArchetypes::INVISIBILITY, InvisibilityEffect::Instantiate, 0,
    ActiveEffect::CheckTargetActorsOnly);

ActiveEffectFactory::AutoAERegistrar chameleonRegistrar(EffectArchetypes::CHAMELEON, InvisibilityEffect::Instantiate, 0,
    ActiveEffect::CheckTargetActorsOnly);

}  // namespace

InvisibilityEffect::InvisibilityEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell,
                                       apEffect) {}

void InvisibilityEffect::Update(float afSecondsElapsed) {
    ValueModifierEffect::Update(afSecondsElapsed);
}

ActiveEffect *InvisibilityEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new InvisibilityEffect(apCaster, apSpell, apEffect);
}

void InvisibilityEffect::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Actor *pactor = apLoadGameBuffer->GetActor();
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
    pactor->SetAlpha(1.0f);
    float fInvisibility = pactor->GetActorValue(ActorValue::QINVISIBILITY()) * 0.01f;
    float fRefractionPower = 0.0f;
    float afValue = fInvisibility < 0.0f ? 0.0f : fInvisibility;
    if ((fInvisibility = afValue > 1.0f ? 1.0f : afValue) > 0.0f) {
        float fMaxRefraction = MagicSystem::GetInvisibilityMaxRefraction();
        float fMinRefraction = MagicSystem::GetInvisibilityMinRefraction();
        fRefractionPower = (fMaxRefraction - fMinRefraction) * (1.0f - fInvisibility) + fMinRefraction;
    }
    pactor->SetRefraction(true, fRefractionPower);
}

void InvisibilityEffect::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    Actor *pActor = apLoadGameBuffer->GetActor();
    ActiveEffect::Revert(apLoadGameBuffer);
    pActor->SetRefraction(true, 0.0f);
}
