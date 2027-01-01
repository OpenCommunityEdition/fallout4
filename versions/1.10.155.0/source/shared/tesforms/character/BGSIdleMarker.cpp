#include "shared/tesforms/character/bgsidlemarker.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSIdleMarker::~BGSIdleMarker() {}

void BGSIdleMarker::UnClone3D(TESObjectREFR *apRequester) {
    ClearRequesterHandle(apRequester);
}
