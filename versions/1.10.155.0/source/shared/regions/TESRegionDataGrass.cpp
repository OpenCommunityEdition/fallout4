#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondatagrass.h"
#include "shared/regions/tesregiongrassobjectlist.h"

TESRegionDataGrass::TESRegionDataGrass(const TESRegionDataGrass &aData) : TESRegionData(aData) {
    pObjects = aData.pObjects->Copy(0);
}

TESRegionDataGrass::~TESRegionDataGrass() {
    delete pObjects;
}

TESRegionData *TESRegionDataGrass::Blend(const TESRegionData *apRegionData) const {
    TESRegionData *pCopy = Copy();
    pCopy->BlendInto(apRegionData, 2);
    return pCopy;
}

bool TESRegionDataGrass::Validate() const {
    return true;
}
