#include "bscore/memorymanager.h"
#include "bsresource/bsresourceid.h"
#include "shared/distantterrain/bgsterrainvisibilitydata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.local.h"
#include "shared/misc/bgsgrassmanager.local.h"

namespace BGSTerrainVisibilityDataDB { namespace {

NameContext::~NameContext() {}

BSResource::ID ExtensionID(".vis");

}}  // namespace BGSTerrainVisibilityDataDB

namespace BGSTerrainVisibilityDataDB {

void DBTraits::Destroy(BGSTerrainVisibilityData *&arpData) {
    delete arpData;
    arpData = 0;
}

}  // namespace BGSTerrainVisibilityDataDB

bool BGSTerrainVisibilityDataDB::DBTraits::IsReleasable(const BSResource::ID &, BGSTerrainVisibilityData *const &) {
    return true;
}
