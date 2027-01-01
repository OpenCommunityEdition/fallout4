#pragma once
#include "bscore/bssimplelist.h"

class TESRegionObject;
class TESRegionObjectList;

class TESRegionObjectList : public BSSimpleList<TESRegionObject *> {
public:
    virtual ~TESRegionObjectList();
private:
    TESRegionObjectList(const TESRegionObjectList & abOwnsTESRegionObjectMemory);
public:
    TESRegionObjectList(bool abOwnsTESRegionObjectMemory);
    bool Add(TESRegionObject * apObject);
    bool RemoveTOL(TESRegionObject * apObject);
    void Clear();
    unsigned int ItemsInList();
    void MoveUpOne(TESRegionObject * apChild);
    void MoveDownOne(TESRegionObject * apChild);
    TESRegionObject * CutRegionObject(TESRegionObject * apChild);
    bool IsInListTOL(TESRegionObject * apObject, bool abIncludeChildren, bool abIncludeChildrenOfTextures);
    TESRegionObject * FindByFormID(unsigned int aiID);
    TESRegionObjectList * Copy(TESRegionObjectList * apCopyInto);
    TESRegionObject * CheckForZeroRadius(TESRegionObject * apParent);
private:
    void operator=(const TESRegionObjectList &);
    bool bOwnsTESRegionObjectMemory;  // 0x18
    unsigned int iCount;  // 0x1c
};
