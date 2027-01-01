#pragma once
#include "bscore/bssimplelist.h"
#include "shared/sharedenums.h"

class TESRegion;
class TESRegionData;
class TESRegionDataList;

class TESRegionDataList : public BSSimpleList<TESRegionData *> {
    TESRegionDataList(const TESRegionDataList & abOwnsDataMemory);
public:
    TESRegionDataList(bool abOwnsDataMemory);
    ~TESRegionDataList();
    bool Add(TESRegionData * apData);
    bool RemoveRDL(const REGION_DATA_ID apData);
    bool RemoveRDL(TESRegionData * apData);
    void Clear();
    TESRegionDataList * Copy(TESRegionDataList * apCopyIntoList);
    TESRegionData * Find(const REGION_DATA_ID aFind);
    bool Validate();
    void Initialize(TESRegion * apRegion);
private:
    void operator=(const TESRegionDataList &);
protected:
    bool bOwnsDataMemory;  // 0x10
};
