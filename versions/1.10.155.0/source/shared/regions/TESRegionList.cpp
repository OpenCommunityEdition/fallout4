#include "bscore/bsstring.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregionlist.h"

TESRegion *TESRegionList::Find(BSStringT<char, -1, DynamicMemoryManagementPol> *apName) {
    if (!apName)
        return 0;
    return Find(apName->QString());
}
