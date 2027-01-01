#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSAIWorldLocationRefRadius::GetAsRef() const {
    return hRef;
}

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
