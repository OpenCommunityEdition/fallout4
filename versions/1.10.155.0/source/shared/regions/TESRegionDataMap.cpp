#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregiondatamap.h"
#include "shared/sharedenums.h"

extern BSFixedString strDefaultRegionName;

namespace {

BSFixedString strDefaultRegionName("Default Region Name");

}  // namespace



TESRegionDataMap::~TESRegionDataMap() {}

bool TESRegionDataMap::LoadRegionDataMap(TESFile *apFile) {
    if (apFile && apFile->GetTESChunk() == RDMP_ID) {
        MapName.LoadChunk(*apFile);
        return true;
    }
    return false;
}

REGION_DATA_ID TESRegionDataMap::GetID() const {
    return REGION_DATA_MAP_ID;
}

TESRegionData *TESRegionDataMap::Blend(const TESRegionData *apRegionData) const {
    TESRegionData *pCopy = Copy();
    pCopy->BlendInto(apRegionData, 2);
    return pCopy;
}

bool TESRegionDataMap::Validate() const {
    return true;
}
