#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/dualvaluemodifiereffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/actorvalue.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

ActiveEffect *DualValueModifierEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new DualValueModifierEffect(apCaster, apSpell, apEffect);
}

void DualValueModifierEffect::ModifyActorValue(Actor *apActor, float afModifier, const ActorValueInfo *apOverrideActorValue) {
    if (apActor) {
        ValueModifierEffect::ModifyActorValue(apActor, afModifier, apOverrideActorValue);
        const ActorValueInfo *pAdditionalActorValue = GetAdditionalActorValue();
        if (pAdditionalActorValue)
            ValueModifierEffect::ModifyActorValue(apActor, GetSecondaryAVWeight() * afModifier, pAdditionalActorValue);
    }
}

const ActorValueInfo *DualValueModifierEffect::GetAdditionalActorValue() const {
    return pSecondaryActorValue;
}

float DualValueModifierEffect::GetSecondaryAVWeight() const {
    return fSecondaryAVWeight;
}

void DualValueModifierEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    ActiveEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fSecondaryAVWeight, 4, 4);
}
