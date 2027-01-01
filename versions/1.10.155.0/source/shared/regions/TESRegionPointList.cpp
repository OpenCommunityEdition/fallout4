#include <float.h>
#include "bscore/bssimplelist.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/regions/tesregionpointlist.h"

TESRegionPointList::TESRegionPointList(bool abOwnsPointMemory) : bOwnsPointMemory(abOwnsPointMemory), iDistanceInsideAtMax(1024),
                                       iCount(0) {
    m_item = 0;
    m_pkNext = 0;
    pLastScaleResult = 0;
    Minimums.y = FLT_MAX;
    Minimums.x = FLT_MAX;
    Maximums.y = -FLT_MAX;
    Maximums.x = -FLT_MAX;
}

unsigned int TESRegionPointList::GetDistanceInsideAtMax() const {
    return iDistanceInsideAtMax;
}

void TESRegionPointList::SetDistanceInsideAtMax(unsigned int aiDistance) {
    iDistanceInsideAtMax = aiDistance;
}

void TESRegionPointList::RecalculateExtents() {
    Minimums.y = FLT_MAX;
    Minimums.x = FLT_MAX;
    Maximums.y = -FLT_MAX;
    Maximums.x = -FLT_MAX;
}
