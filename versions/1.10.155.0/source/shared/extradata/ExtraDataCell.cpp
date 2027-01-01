#include "bshavok/bhkworld.h"
#include "game/misc/seendata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/extradata/extradatacell.h"
#include "shared/extradata/extradatalist.h"
#include "shared/havok/cellhfcollision.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregionlist.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/world/bgsgodrays.h"
#include "shared/tesforms/world/tesimagespace.h"

ExtraCell3D::ExtraCell3D(NiNode *apRoot) : BSExtraData(2), spCellNode(apRoot) {}

ExtraCell3D::~ExtraCell3D() {}

ExtraHavok::ExtraHavok(bhkWorld *apWorld) : BSExtraData(1), spWorld(apWorld) {}

ExtraHavok::ExtraHavok(CellHfCollision *apWorld) : BSExtraData(1), spCellHfCollision(apWorld) {}

ExtraHavok::~ExtraHavok() {
    spCellHfCollision = 0;
    spWorld = 0;
}

ExtraRegionList::ExtraRegionList(TESRegionList *apList) : BSExtraData(4), pList(apList) {}

ExtraCellMusicType::ExtraCellMusicType(BGSMusicType *apType) : BSExtraData(7), pType(apType) {}

bool ExtraCellMusicType::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCellMusicType &>(arCompare).pType != pType;
}

ExtraCellAcousticSpace::ExtraCellAcousticSpace(BGSAcousticSpace *apSpace) : BSExtraData(125), pSpace(apSpace) {}

bool ExtraCellAcousticSpace::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCellAcousticSpace &>(arCompare).pSpace != pSpace;
}

ExtraCellSkyRegion::ExtraCellSkyRegion(TESRegion *apRegion) : BSExtraData(8), pSkyRegion(apRegion) {}

bool ExtraCellSkyRegion::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCellSkyRegion &>(arCompare).pSkyRegion != pSkyRegion;
}

ExtraCellImageSpace::ExtraCellImageSpace(TESImageSpace *apImageSpace) : BSExtraData(86), pImageSpace(apImageSpace) {}

bool ExtraCellImageSpace::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCellImageSpace &>(arCompare).pImageSpace != pImageSpace;
}

ExtraCellWaterType::ExtraCellWaterType() : BSExtraData(3), pWater(0) {}

bool ExtraCellWaterType::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCellWaterType &>(arCompare).pWater != pWater;
}

ExtraProcessMiddleLow::ExtraProcessMiddleLow() : BSExtraData(9), iRefCount(0) {}

ExtraSeenData::ExtraSeenData() : BSExtraData(5), pSeenData(0) {}

ExtraSeenData::~ExtraSeenData() {
    delete pSeenData;
}

ExtraNorthRotation::ExtraNorthRotation() : BSExtraData(66), fNorthRot(0.0f) {}

ExtraDetachTime::ExtraDetachTime() : BSExtraData(10), iTime(0) {}

ExtraCellGodRays::ExtraCellGodRays(BGSGodRays *apGodRays) : BSExtraData(118), pGodRays(apGodRays) {}

bool ExtraCellGodRays::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCellGodRays &>(arCompare).pGodRays != pGodRays;
}
