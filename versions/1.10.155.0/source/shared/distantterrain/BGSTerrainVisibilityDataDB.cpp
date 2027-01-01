#include "bscore/memorymanager.h"
#include "bsresource/bsresourceid.h"
#include "shared/distantterrain/bgsterrainvisibilitydata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.local.h"
#include "shared/misc/bgsgrassmanager.local.h"

namespace BGSTerrainVisibilityDataDB { namespace {

NameContext::~NameContext() {}

}}  // namespace BGSTerrainVisibilityDataDB

void BGSTerrainVisibilityDataDB::DBTraits::Destroy(BGSTerrainVisibilityData *&arpData) {
    BGSTerrainVisibilityData *obj = arpData;
    if (obj) {
        obj->~BGSTerrainVisibilityData();
        MemoryManager::Instance().Deallocate(obj);
        arpData = 0;
    } else {
        arpData = 0;
    }
}

bool BGSTerrainVisibilityDataDB::DBTraits::IsReleasable(const BSResource::ID &, BGSTerrainVisibilityData *const &) {
    return true;
}
