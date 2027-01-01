#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"

float BGSAIWorldLocationRefRadius::GetPathingOrientAtEndTolerance() const {
    return fAngleTolerance;
}

bool BGSAIWorldLocationRefRadius::GetPreferSoftPathing() const {
    return bPreferSoftPathing;
}

void BGSAIWorldLocationRefRadius::SetRadius(float afRadius) {
    fRadius = afRadius;
}

void BGSAIWorldLocationRefRadius::InitLoadGame(BGSLoadFormBuffer *) {
}
