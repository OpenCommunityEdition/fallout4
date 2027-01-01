#include <float.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/bgslargerefdata.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/tesforms/world/tesworldspace.local.h"

SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);

namespace {

SettingT<INISettingCollection> bDisableLargeRefs("bDisableLargeRefs:General", true);

}  // namespace

SettingT<INISettingCollection> bExternalLODDataFiles("bExternalLODDataFiles:General", true);
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
SettingT<INISettingCollection> bCheckCellOffsetsOnInit("bCheckCellOffsetsOnInit:General", false);

namespace {

FlightAvoidAreaCheckFunctor::FlightAvoidAreaCheckFunctor(const NiPoint3 &arPos, float aRadius, float &arMaxHeight) : rPos(arPos), Radius(aRadius), rMaxHeight(arMaxHeight) {}

WorldSkyCellSaveData::WorldSkyCellSaveData() : pWorld(0), uiSkyCellID(0) {}

AddSkyCellDataToArrayFunctor::AddSkyCellDataToArrayFunctor(BSScrapArray<WorldSkyCellSaveData> &arSaveDataA) : rSaveDataA(arSaveDataA) {}

}  // namespace

LargeRefDataUpdateFunc::LargeRefDataUpdateFunc(BGSLargeRefData *apData) : pData(apData) {}

FindClosestLandingZoneFunctor::FindClosestLandingZoneFunctor(const NiPoint3 &arStartLocation) : StartLocation(arStartLocation), fClosestLandMarkerDistanceSquared(FLT_MAX), pClosestLandMarker(0), fClosestCrashMarkerDistanceSquared(FLT_MAX), pClosestCrashMarker(0) {}

FindClosestPerchFunctor::FindClosestPerchFunctor(const NiPoint3 &arStartLocation) : StartLocation(arStartLocation), fClosestPerchDistanceSquared(FLT_MAX), pClosestPerch(0) {}

namespace {

AddMapMarkersFunctor::AddMapMarkersFunctor(TESWorldSpace *apParent, BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> &arBuiltList) : pParent(apParent), rBuiltList(arBuiltList) {}

AddMapMarkersScrapFunctor::AddMapMarkersScrapFunctor(TESWorldSpace *apParent, BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arBuiltList) : pParent(apParent), rBuiltList(arBuiltList) {}

SettingT<GameSettingCollection> uDefaultLevelZone01min("uDefaultLevelZone01min", 1u);
SettingT<GameSettingCollection> uDefaultLevelZone01max("uDefaultLevelZone01max", 9u);
SettingT<GameSettingCollection> uDefaultLevelZone02min("uDefaultLevelZone02min", 10u);
SettingT<GameSettingCollection> uDefaultLevelZone02max("uDefaultLevelZone02max", 14u);
SettingT<GameSettingCollection> uDefaultLevelZone03min("uDefaultLevelZone03min", 15u);
SettingT<GameSettingCollection> uDefaultLevelZone03max("uDefaultLevelZone03max", 19u);
SettingT<GameSettingCollection> uDefaultLevelZone04min("uDefaultLevelZone04min", 20u);
SettingT<GameSettingCollection> uDefaultLevelZone04max("uDefaultLevelZone04max", 24u);
SettingT<GameSettingCollection> uDefaultLevelZone05min("uDefaultLevelZone05min", 25u);
SettingT<GameSettingCollection> uDefaultLevelZone05max("uDefaultLevelZone05max", 29u);
SettingT<GameSettingCollection> uDefaultLevelZone06min("uDefaultLevelZone06min", 30u);
SettingT<GameSettingCollection> uDefaultLevelZone06max("uDefaultLevelZone06max", 34u);
SettingT<GameSettingCollection> uDefaultLevelZone07min("uDefaultLevelZone07min", 35u);
SettingT<GameSettingCollection> uDefaultLevelZone07max("uDefaultLevelZone07max", 39u);
SettingT<GameSettingCollection> uDefaultLevelZone08min("uDefaultLevelZone08min", 40u);
SettingT<GameSettingCollection> uDefaultLevelZone08max("uDefaultLevelZone08max", 44u);
SettingT<GameSettingCollection> uDefaultLevelZone09min("uDefaultLevelZone09min", 45u);
SettingT<GameSettingCollection> uDefaultLevelZone09max("uDefaultLevelZone09max", 999u);

}  // namespace
