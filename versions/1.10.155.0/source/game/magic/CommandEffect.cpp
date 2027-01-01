#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/commandeffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

CommandEffect::CommandEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

CommandEffect::~CommandEffect() {
    ClearTarget();
}

void CommandEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hCommandedActor);
    ActiveEffect::LoadGame(apLoadGameBuffer);
}
