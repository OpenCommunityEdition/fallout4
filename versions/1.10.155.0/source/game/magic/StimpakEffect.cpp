#include "bscore/bstsingleton.h"
#include "game/magic/dualvaluemodifiereffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/stimpakeffect.local.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/actorvalue.h"
#include "shared/magic/effectarchetype.h"

const ActorValueInfo *StimpakEffect::GetAdditionalActorValue() const {
    return &ActorValue::QHEALTH();
}

void StimpakEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    DualValueModifierEffect::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() >= 29)
        apLoadGameBuffer->LoadDataEndian(&EssentialTeammate, 1, 1);
}

void StimpakEffect::Finish() {
    if (!EssentialTeammate)
        ValueModifierEffect::Finish();
}

ActiveEffectFactory::AutoAERegistrar StimpakEffect::stimpakRegistrar(EffectArchetypes::STIMPAK, StimpakEffect::Instantiate, 0,
    ValueModifierEffect::CheckTarget);
