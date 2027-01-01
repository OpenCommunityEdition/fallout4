#include "bspathfinding/bsnavmeshcoveredge.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"

bool PathingCoverLocation::IsLedgeCover() const {
    return cCoverHeight == BSNavmeshCoverEdgeBase::LEDGE_COVER_HEIGHT;
}
