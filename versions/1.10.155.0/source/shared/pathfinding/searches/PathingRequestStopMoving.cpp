#include "bscore/bscrc32.h"
#include "shared/pathfinding/searches/pathingrequeststopmoving.h"

unsigned int PathingRequestStopMoving::GetType() const {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestStopMoving", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

unsigned int PathingRequestStopMoving::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestStopMoving", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
