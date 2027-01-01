#include "bscore/bssimplelist.h"
#include "shared/regions/tesregiondatalist.h"

TESRegionDataList::TESRegionDataList(bool abOwnsDataMemory) : bOwnsDataMemory(abOwnsDataMemory) {
    m_item = 0;
    m_pkNext = 0;
}

TESRegionDataList::~TESRegionDataList() {
    Clear();
}
