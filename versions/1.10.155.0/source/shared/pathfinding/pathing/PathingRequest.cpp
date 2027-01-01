#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

PathingRequest::PathingRequest() {}

PathingRequest::~PathingRequest() {}

PathingRequest::PathingRequest(const PathingRequest &aRequest) {
    aRequest.BSPathingRequest::CopyTo(this);
}

void PathingRequest::Write(BSPathingStreamWrite &arStream) const {
    BSPathingRequest::Write(arStream);
}

void PathingRequest::Read(BSPathingStreamRead &arStream) {
    BSPathingRequest::Read(arStream);
}
