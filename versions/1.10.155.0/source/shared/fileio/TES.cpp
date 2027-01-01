#include <float.h>
#include "bscore/bsscraparray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tes.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
SettingT<INISettingCollection> TES::bSelectivePurgeUnusedOnFastTravel("bSelectivePurgeUnusedOnFastTravel:BackgroundLoad", false);
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);
SettingT<GameSettingCollection> fGetMaterialPickHeightOffset("fGetMaterialPickHeightOffset", 64.0f);
SettingT<INISettingCollection> sLanguage("sLanguage:General", "en");
SettingT<INISettingCollection> sFailureMessage("sFailureMessage:LANGUAGE", "Something is broken");
SettingT<INISettingCollection> sSysUtil_Retry("sSysUtil_Retry:LANGUAGE", "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AutoSaveWarning("sSysUtil_AutoSaveWarning:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_GameDataInsufficientSpace("sSysUtil_GameDataInsufficientSpace:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_GameDataCorrupt("sSysUtil_GameDataCorrupt:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_SaveDataCreateNew("sSysUtil_SaveDataCreateNew:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_SaveDataInsufficientSpace("sSysUtil_SaveDataInsufficientSpace:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_SaveDataOwnershipWarning("sSysUtil_SaveDataOwnershipWarning:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_DiscEject("sSysUtil_DiscEject:LANGUAGE", "No Default string.  Must be loaded from INIFile");
SettingT<INISettingCollection> sSysUtil_DirtyDisc("sSysUtil_DirtyDisc:LANGUAGE", "No Default string.  Must be loaded from INIFile");
SettingT<INISettingCollection> sSysUtil_AwardsLoading("sSysUtil_AwardsLoading:LANGUAGE", "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AwardsInstalling("sSysUtil_AwardsInstalling:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AwardsReinstalling("sSysUtil_AwardsReinstalling:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AwardsConfiguring("sSysUtil_AwardsConfiguring:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AwardsUpdating("sSysUtil_AwardsUpdating:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_NPDRMInstalling("sSysUtil_NPDRMInstalling:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_GameContentInstalling("sSysUtil_GameContentInstalling:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> bTrackFileLoading("bTrackFileLoading:Archive", false);
SettingT<INISettingCollection> bWriteTACOutputToFile("bWriteTACOutputToFile:Debug", false);
SettingT<INISettingCollection> uiCellFrameCaptureMinTime("uiCellFrameCaptureMinTime:General", 25000u);
SettingT<INISettingCollection> uiWaitCellReadyTime("uiWaitCellReadyTime:General", 5000u);
SettingT<INIPrefSettingCollection> fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 6.0f);
SettingT<INIPrefSettingCollection> fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.5f);
SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 4.5f);
SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell("fLODFadeOutMultSkyCell:LOD", 1.0f);
SettingT<INISettingCollection> bUseMenuLoadThreadPrefs("bUseMenuLoadThreadPrefs:General", true);
SettingT<INISettingCollection> bCommitTexturesOnMenuLoad("bCommitTexturesOnMenuLoad:General", false);
SettingT<INISettingCollection> bUseMenuLoadCellPreload("bUseMenuLoadCellPreload:General", true);
SettingT<INISettingCollection> bAllowClearOldestBufferedExterior("bAllowClearOldestBufferedExterior:General", true);
SettingT<INISettingCollection> bOnlyQueueCellsWhenRefsLoaded("bOnlyQueueCellsWhenRefsLoaded:General", false);
SettingT<INISettingCollection> iLargeIntRefCount("iLargeIntRefCount:General", 1000);

namespace {

OptimizationData::OptimizationData() : pNext(0), pGetLandTexLastTex(0), iGetLandTexLastX(0x7FFFFFFF), iGetLandTexLastY(0x7FFFFFFF) {}

void OptimizationData::Reset() {
    pGetLandTexLastTex = 0;
    iGetLandTexLastX = 0x7FFFFFFF;
    iGetLandTexLastY = 0x7FFFFFFF;
}

SetCullMarkersFunctor::SetCullMarkersFunctor(bool abCull) : bCull(abCull) {}

SetCullMarkersMultiBoundFunctor::SetCullMarkersMultiBoundFunctor(bool abCull, const TESObjectSTAT *apBoundMarker) :
                                                                 pBoundMarker(apBoundMarker), bCull(abCull) {}

}  // namespace

bool TES::AllCellsInGridLoaded() {
    return AllCellsInGridLoaded(pWorldSpace, iCurrentGridX, iCurrentGridY);
}

void TES::HideSky() {
    if (pSky)
        pSky->GetRoot()->SetAppCulled(true);
}

void TES::ShowSky() {
    if (pSky)
        pSky->GetRoot()->SetAppCulled(false);
}

void TES::UpdateSky(const NiPoint3 &aPos) {}

void TES::SetShowLandBorders(bool abShow) {
    bShowLANDborders = abShow;
}

void TES::ShowLoadingAreaMessage(const char *apText) {}

namespace {

RunCellTestFunctor::RunCellTestFunctor(unsigned __int64 auiCellTestStartTime, unsigned int auiOptions) :
                                       uiCellTestStartTime(auiCellTestStartTime), uiOptions(auiOptions) {}

CollectReferences::CollectReferences(BSScrapArray<NiPointer<TESObjectREFR> > &arOutArray) : rOutArray(arOutArray) {}

FindClosestReference::FindClosestReference(const NiPoint3 &arCenter, NiPointer<TESObjectREFR> &aspOutRef) : Center(arCenter),
                                           fClosestDistSqr(FLT_MAX), rspClosestRef(aspOutRef) {}

}  // namespace
