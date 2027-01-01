#pragma once
#include "bscore/bssimplelist.h"
#include "shared/sharedenums.h"

class NiPoint2;
class NiPoint3;
class TESRegion;
class TESRegionData;
class TESRegionList;
class TESRegionPoint;
class TESWorldSpace;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class TESRegionList : public BSSimpleList<TESRegion *> {
public:
    struct CachedData {
        TESRegionData * pData;  // 0x0
        TESRegionList * pList;  // 0x8
    };
    virtual ~TESRegionList();
private:
    TESRegionList(const TESRegionList & abOwnsRegionMemory);
public:
    TESRegionList(bool abOwnsRegionMemory);
    bool Add(TESRegion * apRegion);
    bool RemoveRL(unsigned int apRegion);
    bool RemoveRL(TESRegion * apRegion);
    void Clear();
    TESRegion * Find(const char * apName);
    TESRegion * Find(BSStringT<char, -1, DynamicMemoryManagementPol> * apName);
    TESRegion * Find(unsigned int apName);
    bool HasData(REGION_DATA_ID aeFind, bool abValidate);
    bool Compare(TESRegionList * apList);
    TESRegionData * GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint * arPoint, const TESWorldSpace * apWorldSpace);
    TESRegionData * GetDerivedData(REGION_DATA_ID aeFind, const NiPoint3 & arPoint, const TESWorldSpace * apWorldSpace);
    TESRegionData * GetDerivedData(REGION_DATA_ID aeFind, const NiPoint2 & arPoint, const TESWorldSpace * apWorldSpace);
private:
    void operator=(const TESRegionList &);
    static TESRegionList::CachedData pCachedData[8];
    static unsigned int iOwnLists;
    bool bOwnsRegionMemory;  // 0x18
};
