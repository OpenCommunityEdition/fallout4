#include "bsmain/bspointerhandlemanager.h"
#include "game/interface/mapmarker.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void MapMarker::DeletePlayerMarker() {
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(hPlayerMarkerLoc_S);
}
