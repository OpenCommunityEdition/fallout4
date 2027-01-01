#include "bscore/bscrc32.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "shared/pathfinding/pathing/questpathingrequest.h"

static unsigned int crc = 0;

QuestPathingRequest::QuestPathingRequest() {
    TelPath.Clear();
}

QuestPathingRequest::~QuestPathingRequest() {}

unsigned int QuestPathingRequest::GetClassType() {
    if (!crc)
        BSCRC32::GenerateCRC(crc, "QuestPathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    return crc;
}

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
