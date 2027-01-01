#include "bspathfinding/bspathingstream.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"

void PathingRequestSafeStraightLine::Write(BSPathingStreamWrite &arStream) const {
    PathingRequest::Write(arStream);
}

void PathingRequestSafeStraightLine::Read(BSPathingStreamRead &arStream) {
    PathingRequest::Read(arStream);
}
