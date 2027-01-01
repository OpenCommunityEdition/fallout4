#include "bscore/bscrc32.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"

PathingRequestLOS::PathingRequestLOS() : fIgnoreLocationRadius(500.0f), fSearchCenterRadius(0.0f) {}

PathingRequestLOS &PathingRequestLOS::operator=(const PathingRequestLOS &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

unsigned int PathingRequestLOS::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestLOS", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
