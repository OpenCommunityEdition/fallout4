#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"
#include "shared/tesforms/world/tesobjectrefr.h"

float BGSAIWorldLocationRefRadius::GetPathingOrientAtEndTolerance() const {
    return fAngleTolerance;
}

bool BGSAIWorldLocationRefRadius::GetPreferSoftPathing() const {
    return bPreferSoftPathing;
}

void BGSAIWorldLocationRefRadius::SetRadius(float afRadius) {
    fRadius = afRadius;
}

void BGSAIWorldLocationRefRadius::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(hRef);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fRadius), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fHeight), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fAngleTolerance), 4);
    apLoadGameBuffer->LoadData(&bPreferSoftPathing, 1);
}

void BGSAIWorldLocationRefRadius::InitLoadGame(BGSLoadFormBuffer *) {
}
