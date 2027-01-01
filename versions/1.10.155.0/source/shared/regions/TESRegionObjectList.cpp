#include "shared/regions/tesregionobject.h"
#include "shared/regions/tesregionobjectlist.h"

unsigned int TESRegionObjectList::ItemsInList() {
    return iCount;
}

TESRegionObject *TESRegionObjectList::CutRegionObject(TESRegionObject *apChild) {
    return apChild;
}
