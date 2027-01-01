#include "bscore/bssimplelist.h"
#include "shared/regions/tesregiongrassobjectlist.h"

TESRegionGrassObjectList::TESRegionGrassObjectList(bool abOwnsTESRegionGrassObjectMemory) :
                                                   bOwnsTESRegionGrassObjectMemory(abOwnsTESRegionGrassObjectMemory), iCount(0) {}

TESRegionGrassObjectList::~TESRegionGrassObjectList() {
    Clear();
}

bool TESRegionGrassObjectList::RemoveTOL(unsigned int aiFind, int aiParentFind) {
    return RemoveTOL(Find(aiFind, aiParentFind));
}

unsigned int TESRegionGrassObjectList::ItemsInList() const {
    return iCount;
}
