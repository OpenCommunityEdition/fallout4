#include "bscore/bscrc32.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

PathingRequest::PathingRequest() {}

PathingRequest::~PathingRequest() {}

PathingRequest::PathingRequest(const PathingRequest &aRequest) {
    aRequest.BSPathingRequest::CopyTo(this);
}

unsigned int PathingRequest::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

void PathingRequest::Write(BSPathingStreamWrite &arStream) const {
    BSPathingRequest::Write(arStream);
}

void PathingRequest::Read(BSPathingStreamRead &arStream) {
    BSPathingRequest::Read(arStream);
}
