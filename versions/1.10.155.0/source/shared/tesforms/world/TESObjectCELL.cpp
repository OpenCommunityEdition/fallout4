#include <math.h>
#include "bscore/bscoretypes.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectcell.local.h"
#include "shared/tesforms/world/tesworldspace.h"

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

IsActorInListFunctor::IsActorInListFunctor(TESActorBase *apBase) : bInList(false), pActorBase(apBase) {}

BSContainer::ForEachResult IsActorInListFunctor::operator()(TESForm *apForm) {
    if (apForm == pActorBase) {
        bInList = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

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

namespace {

TestRefs::TestRefs(TESObjectCELL *apCell, TESObjectCELL::RENDER_TEST_DATA *apTestData) : pCell(apCell), pTestData(apTestData), bSuccess(true) {}

bool TestRefs::QSuccess() const {
    return bSuccess;
}

}  // namespace

SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);
