#include "bspathfinding/bspathinglosgridmap.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"

PathingRequestLOS::PathingRequestLOS() : fIgnoreLocationRadius(500.0f), fSearchCenterRadius(0.0f) {}

PathingRequestLOS &PathingRequestLOS::operator=(const PathingRequestLOS &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}
