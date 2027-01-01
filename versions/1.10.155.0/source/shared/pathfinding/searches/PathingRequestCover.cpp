#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinglocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"

PathingCoverLocation::PathingCoverLocation(const NiPoint3 &aLocation, const BSNavmeshInfo *apNavMeshInfo,
                                           unsigned short ausTriangleIndex) : BSPathingLocation(aLocation, apNavMeshInfo,
                                           ausTriangleIndex) {}

void PathingCoverLocation::SetCoverData(unsigned short aiCoverVal, unsigned short aiStandVal, unsigned short aiCrouchVal, bool abLeftOpen,
                                        bool abRightOpen, unsigned char acEdge) {
    cCoverHeight = static_cast<unsigned char>(aiCoverVal);
    cState = 0;
    bStandCover = aiCoverVal >= aiStandVal;
    bHigherThanCrouch = aiCoverVal > aiCrouchVal;
    bLeftEdgeOpen = abLeftOpen;
    bRightEdgeOpen = abRightOpen;
    cEdge = acEdge;
}

bool PathingCoverLocation::IsLedgeCover() const {
    return cCoverHeight == BSNavmeshCoverEdgeBase::LEDGE_COVER_HEIGHT;
}
