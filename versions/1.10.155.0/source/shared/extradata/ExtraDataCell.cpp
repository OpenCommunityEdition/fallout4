#include "game/misc/seendata.h"
#include "shared/extradata/extradatacell.h"
#include "shared/extradata/extradatalist.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregionlist.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/world/bgsgodrays.h"
#include "shared/tesforms/world/tesimagespace.h"

ExtraRegionList::ExtraRegionList(TESRegionList *apList) : BSExtraData(4), pList(apList) {}

ExtraCellMusicType::ExtraCellMusicType(BGSMusicType *apType) : BSExtraData(7), pType(apType) {}

ExtraCellAcousticSpace::ExtraCellAcousticSpace(BGSAcousticSpace *apSpace) : BSExtraData(125), pSpace(apSpace) {}

ExtraCellSkyRegion::ExtraCellSkyRegion(TESRegion *apRegion) : BSExtraData(8), pSkyRegion(apRegion) {}

ExtraCellImageSpace::ExtraCellImageSpace(TESImageSpace *apImageSpace) : BSExtraData(86), pImageSpace(apImageSpace) {}

ExtraCellWaterType::ExtraCellWaterType() : BSExtraData(3), pWater(0) {}

ExtraProcessMiddleLow::ExtraProcessMiddleLow() : BSExtraData(9), iRefCount(0) {}

ExtraSeenData::ExtraSeenData() : BSExtraData(5), pSeenData(0) {}

ExtraSeenData::~ExtraSeenData() {
    delete pSeenData;
}

ExtraNorthRotation::ExtraNorthRotation() : BSExtraData(66), fNorthRot(0.0f) {}

ExtraDetachTime::ExtraDetachTime() : BSExtraData(10), iTime(0) {}

ExtraCellGodRays::ExtraCellGodRays(BGSGodRays *apGodRays) : BSExtraData(118), pGodRays(apGodRays) {}
