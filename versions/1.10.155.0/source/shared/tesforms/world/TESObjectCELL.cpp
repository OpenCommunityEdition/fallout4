#include <math.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/misc/seendata.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitlist.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectcell.local.h"
#include "shared/tesforms/world/tesobjectcell_priv.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY;
extern SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ;

SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);
SettingT<GameSettingCollection> TESObjectCELL::sDefaultCellName("sDefaultCellName", "Wilderness");
SettingT<GameSettingCollection> TESObjectCELL::fSeenDataUpdateRadius("fSeenDataUpdateRadius", 1024.0f);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToClearCorpses("iHoursToClearCorpses", 24);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToRespawnCell("iHoursToRespawnCell", 72);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToRespawnCellCleared("iHoursToRespawnCellCleared", 144);
SettingT<GameSettingCollection> TESObjectCELL::fSkyCellRefProcessDistanceMult("fSkyCellRefProcessDistanceMult", 10.0f);
SettingT<GameSettingCollection> TESObjectCELL::sDefaultInteriorCubeMapName("sDefaultCubeMap", "Cubemaps\\CaveGreenCube_e.dds");

namespace {

CollectedObjectEntry::CollectedObjectEntry() : Key(0), pValue(0) {}

CollectedObjectEntry::~CollectedObjectEntry() {}

unsigned int CollectedObjectEntry::QKey() const {
    return Key;
}

}  // namespace

void TESObjectCELL::SetLockList(TESForm *apList) {
    spExtraList->SetLockList(apList);
}

namespace {

IsActorInListFunctor::IsActorInListFunctor(TESActorBase *apBase) : bInList(false), pActorBase(apBase) {}

BSContainer::ForEachResult IsActorInListFunctor::operator()(TESForm *apForm) {
    if (apForm == pActorBase) {
        bInList = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

void TESObjectCELL::SetEncounterZone(BGSEncounterZone *apZone) {
    spExtraList->SetEncounterZone(apZone);
}

void TESObjectCELL::ReleaseLand() {
    pCellLand = 0;
}

void TESObjectCELL::SetMusicType(BGSMusicType *apType) {
    spExtraList->SetMusicType(apType);
}

void TESObjectCELL::SetAcousticSpace(BGSAcousticSpace *apSpace) {
    spExtraList->SetAcousticSpace(apSpace);
}

namespace {

PickRandomTeleportDoorInSpaceFunctor::PickRandomTeleportDoorInSpaceFunctor(TESForm *apTargetSpace,
                                                                           BSScrapArray<TESObjectREFR *> &arDoorA) :
                                                                           pTargetSpace(apTargetSpace), DoorA(arDoorA) {}

BuildTeleportDoorsA::BuildTeleportDoorsA(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                         bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData,
                                         BSScrapArray<TESObjectREFR *> &arTeleportDoorA, const NiTList<TESObjectCELL *> &arCheckedCells,
                                         float &afExtDoorDist, TESWorldSpace *apExtWorld, NiPoint3 &aExtCoord) : Point1(aPoint1),
                                         Point2(aPoint2), fRadius1(afRadius1), fRadius2(afRadius2), fExtDoorDist(afExtDoorDist),
                                         pExtWorld(apExtWorld), ExtCoord(aExtCoord), pfnEnumFunc(apfnEnumFunc), iEnumData(aiEnumData),
                                         bStopEnum(false), TeleportDoorA(arTeleportDoorA), CheckedCells(arCheckedCells) {}

bool BuildTeleportDoorsA::QStop() const {
    return bStopEnum;
}

TESWorldSpace *BuildTeleportDoorsA::QExteriorWorld() const {
    return pExtWorld;
}

}  // namespace

float GetDistanceBetweenPoints(float afX1, float afY1, float afX2, float afY2) {
    return sqrtf((afY1 - afY2) * (afY1 - afY2) + (afX1 - afX2) * (afX1 - afX2));
}

bool TESObjectCELL::GetAllRefsLoaded() const {
    if (pLoadedData)
        return pLoadedData->bRefsFullyLoaded;
    return false;
}

void TESObjectCELL::UpdateHavokCamera(NiCamera *apCamera) {}

SeenData *TESObjectCELL::GetSeenData() const {
    return spExtraList->GetSeenData();
}

namespace {

TestRefs::TestRefs(TESObjectCELL *apCell, TESObjectCELL::RENDER_TEST_DATA *apTestData) : pCell(apCell), pTestData(apTestData),
                   bSuccess(true) {}

bool TestRefs::QSuccess() const {
    return bSuccess;
}

}  // namespace

SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);

unsigned int TESObjectCELL::GetCombinedObjectLevelsXY() const {
    if ((sCellFlags & 1) == 0) {
        if (uDefaultCombinedObjectLevelsXY.UInt() > 5)
            return 5;
        return uDefaultCombinedObjectLevelsXY.UInt() < 1 ? 1 : uDefaultCombinedObjectLevelsXY.UInt();
    }
    return 0;
}

unsigned int TESObjectCELL::GetCombinedObjectLevelsZ() const {
    if ((sCellFlags & 1) == 0) {
        if (uDefaultCombinedObjectLevelsZ.UInt() > 5)
            return 5;
        return uDefaultCombinedObjectLevelsZ.UInt() < 1 ? 1 : uDefaultCombinedObjectLevelsZ.UInt();
    }
    return 0;
}
