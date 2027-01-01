#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/dualvaluemodifiereffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"

#undef BS_FILE
#define BS_FILE "Magic\\DualValueModifierEffect.cpp"

namespace {

ActiveEffectFactory::AutoAERegistrar dualValueRegistrar(EffectArchetypes::DUAL_VALUE_MODIFIER, DualValueModifierEffect::Instantiate, 0,
    ValueModifierEffect::CheckTarget);

}  // namespace

void DualValueModifierEffect::AdjustForPerks(Actor *apCaster, MagicTarget *apTarget) {
    TESForm *pForm;
    if (apTarget)
        pForm = apTarget->GetTargetAsActor();
    else
        pForm = 0;
    ActiveEffect::AdjustForPerks(apCaster, apTarget);
    if (apCaster) {
        BGSObjectInstance targetInstance(QSpell(), 0);
        BGSObjectInstance spellInstance(pForm, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_SECONDARY_VALUE_WEIGHT, apCaster, &targetInstance, &spellInstance,
            &fSecondaryAVWeight);
    }
}

ActiveEffect *DualValueModifierEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 72);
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

void DualValueModifierEffect::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    ActiveEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fSecondaryAVWeight, 4, 0);
}

void DualValueModifierEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 130);
    ActiveEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fSecondaryAVWeight, 4, 4);
}
