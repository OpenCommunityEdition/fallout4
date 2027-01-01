#include "shared/regions/tesregiondata.h"

TESRegionData::TESRegionData() : bOverride(false), bIgnore(false), cPriority(50) {}

TESRegionData::TESRegionData(const TESRegionData &aData) {
    bOverride = aData.bOverride;
    cPriority = aData.cPriority;
    bIgnore = aData.bIgnore;
}

TESRegionData::~TESRegionData() {}

bool TESRegionData::LoadRegionData(REGION_DATA_BASE *apData) {
    if (!apData)
        return false;
    bOverride = apData->bOverride;
    if (apData->cPriority <= 100)
        cPriority = apData->cPriority;
    return true;
}
