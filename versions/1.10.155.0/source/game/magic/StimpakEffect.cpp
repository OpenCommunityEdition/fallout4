#include "game/magic/dualvaluemodifiereffect.h"
#include "game/magic/stimpakeffect.local.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"

void StimpakEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    DualValueModifierEffect::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() >= 29)
        apLoadGameBuffer->LoadDataEndian(&EssentialTeammate, 1, 1);
}

void StimpakEffect::Finish() {
    if (!EssentialTeammate)
        ValueModifierEffect::Finish();
}
