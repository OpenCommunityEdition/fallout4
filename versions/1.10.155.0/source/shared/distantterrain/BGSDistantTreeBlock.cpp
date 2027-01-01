#include "bsmain/xinisetting.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainnode.h"

SettingT<INISettingCollection> uDistantTreeBlockCacheSizePerCell("uDistantTreeBlockCacheSizePerCell:TerrainManager", 1u);

namespace BGSBttDB {

DBTraits::ArgsType::ArgsType() : pNode(0), uiLevel(0) {}

DBTraits::ArgsType::ArgsType(BGSTerrainNode *apNode, unsigned int auiLevel) : pNode(apNode), uiLevel(auiLevel) {}

DBTraits::ArgsType::ArgsType(const DBTraits::ArgsType &aRhs) : pNode(aRhs.pNode), uiLevel(aRhs.uiLevel) {}

const DBTraits::ArgsType &DBTraits::ArgsType::operator=(const DBTraits::ArgsType &aRhs) {
    pNode = aRhs.pNode;
    uiLevel = aRhs.uiLevel;
    return *this;
}

}  // namespace BGSBttDB
