#include "bscore/bssimplelist.h"
#include "shared/regions/tesregionobject.h"
#include "shared/regions/tesregionobjectlist.h"

TESRegionObjectList::TESRegionObjectList(bool abOwnsTESRegionObjectMemory) : bOwnsTESRegionObjectMemory(abOwnsTESRegionObjectMemory),
                                         iCount(0) {}

TESRegionObjectList::~TESRegionObjectList() {
    Clear();
}

unsigned int TESRegionObjectList::ItemsInList() {
    return iCount;
}

TESRegionObject *TESRegionObjectList::CutRegionObject(TESRegionObject *apChild) {
    return apChild;
}
