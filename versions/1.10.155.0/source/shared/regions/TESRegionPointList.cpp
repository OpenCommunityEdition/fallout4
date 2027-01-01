#include "shared/regions/tesregionpointlist.h"

unsigned int TESRegionPointList::GetDistanceInsideAtMax() const {
    return iDistanceInsideAtMax;
}

void TESRegionPointList::SetDistanceInsideAtMax(unsigned int aiDistance) {
    iDistanceInsideAtMax = aiDistance;
}
