#include "bshavok/bhkcollisionfilter.h"
#include "shared/havok/specificitemcollector.h"

void SpecificItemCollector::Init(CFilter &arFilter) {
    fMinHitFraction = 0.0f;
    iFilter.uiFilter = arFilter.uiFilter;
}
