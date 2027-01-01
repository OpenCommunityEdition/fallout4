#include "bscore/bscrc32.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"

PathingRequestSafeStraightLine::PathingRequestSafeStraightLine() : pTarget(0) {}

PathingRequestSafeStraightLine::PathingRequestSafeStraightLine(const PathingRequestSafeStraightLine &aRequest) :
                                                               PathingRequestClosePoint(aRequest), pTarget(aRequest.pTarget) {}

PathingRequestSafeStraightLine &PathingRequestSafeStraightLine::operator=(const PathingRequestSafeStraightLine &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

void PathingRequestSafeStraightLine::CopyTo(BSPathingRequest *apDest) const {
    BSPathingRequest::CopyTo(apDest);
    static_cast<PathingRequestSafeStraightLine *>(apDest)->pTarget = pTarget;
}

unsigned int PathingRequestSafeStraightLine::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestSafeStraightLine", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

void PathingRequestSafeStraightLine::Write(BSPathingStreamWrite &arStream) const {
    PathingRequest::Write(arStream);
}

void PathingRequestSafeStraightLine::Read(BSPathingStreamRead &arStream) {
    PathingRequest::Read(arStream);
}
