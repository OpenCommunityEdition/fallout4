#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflytakeoff.h"

PathingRequestFlyTakeOff::PathingRequestFlyTakeOff() {}

PathingRequestFlyTakeOff::PathingRequestFlyTakeOff(const PathingRequestFlyTakeOff &arRequest) : PathingRequestFly(arRequest) {}

PathingRequestFlyTakeOff &PathingRequestFlyTakeOff::operator=(const PathingRequestFlyTakeOff &arRequest) {
    arRequest.CopyTo(this);
    return *this;
}

void PathingRequestFlyTakeOff::CopyTo(BSPathingRequest *apDest) const {
    PathingRequestFly::CopyTo(apDest);
}

void PathingRequestFlyTakeOff::Write(BSPathingStreamWrite &arStream) const {
    PathingRequestFly::Write(arStream);
}

void PathingRequestFlyTakeOff::Read(BSPathingStreamRead &arStream) {
    PathingRequestFly::Read(arStream);
}
