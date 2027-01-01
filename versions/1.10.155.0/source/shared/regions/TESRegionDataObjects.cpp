#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondataobjects.h"
#include "shared/regions/tesregionobjectlist.h"

TESRegionDataObjects::TESRegionDataObjects(const TESRegionDataObjects &aData) : TESRegionData(aData) {
    pObjects = aData.pObjects->Copy(0);
    bGeneratedObjects = aData.bGeneratedObjects;
}

TESRegionDataObjects::~TESRegionDataObjects() {
    delete pObjects;
}

TESRegionData *TESRegionDataObjects::Blend(const TESRegionData *apRegionData) const {
    TESRegionData *pCopy = Copy();
    pCopy->BlendInto(apRegionData, 2);
    return pCopy;
}

bool TESRegionDataObjects::Validate() const {
    return true;
}
