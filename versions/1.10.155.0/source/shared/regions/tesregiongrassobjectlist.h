#pragma once
#include "bscore/bssimplelist.h"

class TESRegionGrassObject;
class TESRegionGrassObjectList;

class TESRegionGrassObjectList : public BSSimpleList<TESRegionGrassObject *> {
public:
    virtual ~TESRegionGrassObjectList();
private:
    TESRegionGrassObjectList(const TESRegionGrassObjectList & abOwnsTESRegionGrassObjectMemory);
public:
    TESRegionGrassObjectList(bool abOwnsTESRegionGrassObjectMemory);
    bool Add(TESRegionGrassObject * apObject);
    void AddTailSimple(TESRegionGrassObject * apObject);
    bool RemoveTOL(unsigned int aiFind, int aiParentFind);
    bool RemoveTOL(TESRegionGrassObject * apObject);
    void Clear();
    unsigned int ItemsInList() const;
    TESRegionGrassObject * Find(unsigned int aiFind, int aiParentFind);
    TESRegionGrassObjectList * Copy(TESRegionGrassObjectList * apCopyInto);
    void MergeLists(float afPriority, TESRegionGrassObjectList * apOtherList, float afOtherPriority);
private:
    void operator=(const TESRegionGrassObjectList &);
protected:
    bool bOwnsTESRegionGrassObjectMemory;  // 0x18
    unsigned int iCount;  // 0x1c
};
