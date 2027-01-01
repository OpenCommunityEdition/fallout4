#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/objects/bgsmovablestatic.h"
#include "shared/tesforms/objects/tesobjectstat.h"

BGSMovableStatic::BGSMovableStatic() {
    SetFormType(MSTT_ID);
    pSoundLoop = 0;
}

BGSMovableStatic::~BGSMovableStatic() {}

void BGSMovableStatic::InitializeData() {
    pSoundLoop = 0;
}
