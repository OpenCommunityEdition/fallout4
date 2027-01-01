#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregiondata.h"
#include "shared/regions/tesregionlist.h"

TESRegionList::TESRegionList(bool abOwnsRegionMemory) : bOwnsRegionMemory(abOwnsRegionMemory) {
    if (abOwnsRegionMemory) {
        unsigned int uiOwnLists = iOwnLists;
        if (iOwnLists == 0) {
            for (unsigned int i = 0; i < 8; ++i) {
                TESRegionData *pData = pCachedData[i].pData;
                if (pData) {
                    pCachedData[i].pData = 0;
                    delete pData;
                }
                TESRegionList *pList = pCachedData[i].pList;
                if (pList) {
                    pCachedData[i].pList = 0;
                    delete pList;
                }
            }
            uiOwnLists = iOwnLists;
        }
        iOwnLists = uiOwnLists + 1;
    }
}

TESRegion *TESRegionList::Find(BSStringT<char, -1, DynamicMemoryManagementPol> *apName) {
    if (!apName)
        return 0;
    return Find(apName->QString());
}
