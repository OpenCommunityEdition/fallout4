#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "shared/pathfinding/pathing/questpathingrequest.h"

QuestPathingRequest::QuestPathingRequest() {
    TelPath.Clear();
}

QuestPathingRequest::~QuestPathingRequest() {}

void QuestPathingRequest::SetStraightLinePath(bool aStraightLine) {
    bRequiresPathStartIdle = aStraightLine;
}

bool QuestPathingRequest::GetStraightLinePath() {
    return bRequiresPathStartIdle;
}

void QuestPathingRequest::AddOptionalStart(const BSPathingLocation &aOrigin, bool abUseInitialHeading, float afInitialPathHeading,
                                           bool aStartsMovingC) {}

void QuestPathingRequest::SetFallbackStartAndEnd(BSPathingLocation &aFallbackStart, BSPathingLocation &aFallbackEnd) {
    BSPathingRequest::AddOptionalStart(aFallbackStart, false, -1.0f, false);
    BSPathingRequest::AddOptionalStart(aFallbackEnd, false, -1.0f, false);
}

void QuestPathingRequest::Write(BSPathingStreamWrite &arStream) const {
    BSPathingRequest::Write(arStream);
}

void QuestPathingRequest::Read(BSPathingStreamRead &arStream) {
    BSPathingRequest::Read(arStream);
}
