#include <windows.h>
#include "bscompanion/bscompanionautodiscover.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmain/xregsetting.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/bsscaleformrenderer.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementavoidboxresultsignal.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bssystem/bssocket.h"
#include "bssystem/bsthreadstages.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "bssystemutilities/bsmsgdialogsystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/interface/companionapp/pipboycompanionservice.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/misc/main.h"
#include "game/misc/main.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace SendHUDMessage { void ShowHUDMessage(const char *, const char *, bool, bool); }
namespace { void CheckForNewlyInstalledDLC(); }
extern SettingT<INISettingCollection> sStartingCell;
extern SettingT<INISettingCollection> sStartingWorld;
extern SettingT<INISettingCollection> sStartingCellX;
extern SettingT<INISettingCollection> sStartingCellY;
namespace BSGraphics { extern Renderer gRenderer; }
namespace BSResource { void InitSDM(bool); }
namespace BSResource { void RegisterGlobalPath(const char *); }
extern SettingT<INISettingCollection> bEnableFileCaching;
namespace AppResourceCaching { void Enable(bool); }
extern SettingT<INISettingCollection> sEssentialFileCacheList;
namespace AppResourceCaching { void RegisterFileList(const char *); }
extern SettingT<INISettingCollection> sUnessentialFileCacheList;
namespace { void Main_RegisterResourceArchives(); }
namespace BSTextureStreamer { void RefreshFromSources(); }
extern SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled;
extern MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> bAutoloadDLC("bAutoloadDLC:General", true);
SettingT<INISettingCollection> bSkipStreamInstall("bSkipStreamInstall:StreamInstall", true);
SettingT<INISettingCollection> bLaunchVisibilityQueriesInPlayerUpdate("bLaunchVisibilityQueriesInPlayerUpdate:General", true);
SettingT<INISettingCollection> bPauseMenuDrawOptimization("bPauseMenuDrawOptimization:Display", true);
SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled("bPipboyCompanionEnabled:General", false);
SettingT<INISettingCollection> fMaxActorVegetationCollisionDistance("fMaxActorVegetationCollisionDistance:General", 1500.0f);
SettingT<INISettingCollection> fVegetationCollisionRunningAttenuation("fVegetationCollisionRunningAttenuation:General", 0.2f);
SettingT<INISettingCollection> fVegetationCollisionPAMultiplier("fVegetationCollisionPAMultiplier:General", 0.5f);
SettingT<INISettingCollection> fVegetationCollisionActorBaseInfluence("fVegetationCollisionActorBaseInfluence:General", 1.5f);
SettingT<INISettingCollection> iMaxJobThreads("iMaxJobThreads:General", 32);
SettingT<INISettingCollection> bAllowTextureFallback("bAllowTextureFallback:General", true);
SettingT<INISettingCollection> fTaskQueueBudgetMS("fTaskQueueBudgetMS:General", 5.0f);

namespace {

void HUDMessageWrapper(const char *apMessage) {
    SendHUDMessage::ShowHUDMessage(apMessage, 0, true, true);
}

SettingT<INISettingCollection> fAudioRumblePowerAttackAdj("fAudioRumblePowerAttackAdj:audio", -0.15f);

void WaitOnUIUpdate() {
    BSGraphics::gRenderer.Unlock();
    BSThreadStagesManager::WaitOnThreadStage(0, 1);
    BSGraphics::gRenderer.Lock();
}

}  // namespace

namespace MainStatus {

void RegisterForStageEvents(BSTEventSink<StageEvent> *apSink) {
    if (apSink)
        BSTSingletonImplicit<StageEventSource>::QInstance().RegisterSink(apSink);
}

void UnregisterForStageEvents(BSTEventSink<StageEvent> *apSink) {
    if (apSink)
        BSTSingletonImplicit<StageEventSource>::QInstance().UnregisterSink(apSink);
}

}  // namespace MainStatus

SettingT<INISettingCollection> bUseArchives("bUseArchives:Archive", true);
SettingT<INISettingCollection> bAlwaysActive("bAlwaysActive:General", false);
SettingT<INISettingCollection> bPauseOnAltTab("bPauseOnAltTab:General", true);
SettingT<INISettingCollection> bCRTMemoryChecks("bCRTMemoryChecks:General", false);
SettingT<INISettingCollection> bEnableFileCaching("bEnableFileCaching:General", false);
SettingT<INISettingCollection> sEssentialFileCacheList("sEssentialFileCacheList:General", "");
SettingT<INISettingCollection> sUnessentialFileCacheList("sUnessentialFileCacheList:General", "");
SettingT<INISettingCollection> sMasterArchiveList("sArchiveList:Archive", "");

namespace {

SettingT<INISettingCollection> sResourceIndexFileList("sResourceIndexFileList:Archive",
    "Fallout4 - Textures1.ba2, Fallout4 - Textures2.ba2, Fallout4 - Textures3.ba2, Fallout4 - Textures4.ba2, Fallout4 - Textures5.ba2, Fallout4 - Textures6.ba2, Fallout4 - Textures7.ba2, Fallout4 - Textures8.ba2, Fallout4 - Textures9.ba2");

SettingT<INISettingCollection> sResourceStartUpArchiveList("sResourceStartUpArchiveList:Archive",
    "Fallout4 - Startup.ba2, Fallout4 - Shaders.ba2, Fallout4 - Interface.ba2");

SettingT<INISettingCollection> sResourceArchiveList("sResourceArchiveList:Archive",
    "Fallout4 - Voices.ba2, Fallout4 - Meshes.ba2, Fallout4 - MeshesExtra.ba2, Fallout4 - Misc.ba2, Fallout4 - Sounds.ba2, Fallout4 - Materials.ba2");

SettingT<INISettingCollection> sResourceArchive2List("sResourceArchive2List:Archive", "");

SettingT<INISettingCollection> sResourceArchiveMemoryCacheList("sResourceArchiveMemoryCacheList:Archive",
    "Fallout4 - Misc.ba2, Fallout4 - Shaders.ba2, Fallout4 - Interface.ba2, Fallout4 - Materials.ba2");

SettingT<INISettingCollection> sResourceArchiveList2("sResourceArchiveList2:Archive", "Fallout4 - Animations.ba2");
SettingT<INISettingCollection> sResourceDataDirsFinal("sResourceDataDirsFinal:Archive", "STRINGS\\");
SettingT<INISettingCollection> sGeometryPackageList("sGeometryPackageList:Archive", "Fallout4 - Geometry.csg");
SettingT<INISettingCollection> sCellResourceIndexFileList("sCellResourceIndexFileList:Archive", "Fallout4.cdx");

}  // namespace

SettingT<INISettingCollection> sResourceArchiveRetainFileNameList("sResourceArchiveRetainFileNameList:Archive", "");
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");
SettingT<INISettingCollection> bEnableFileStreamer("bEnableFileStreamer:General", true);
SettingT<INISettingCollection> sFaceEmotionalIdlesAsset("sFaceEmotionalIdlesAsset:FaceGen", "Misc\\FaceEmotions.bin");
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");
SettingT<INISettingCollection> sStartingConsoleCommand("sStartingConsoleCommand:General", "");
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);
SettingT<INISettingCollection> bChangeTimeMultSlowly("bChangeTimeMultSlowly:General", true);
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", true);
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);
SettingT<INISettingCollection> uESMPageCacheMaxPageCount("uESMPageCacheMaxPageCount:General", 5000u);
SettingT<INISettingCollection> sAudioAPI("sAudioAPI:Audio", "XAudio2");
SettingT<INISettingCollection> bEnableAudio("bEnableAudio:Audio", true);
SettingT<INISettingCollection> bEnableAsyncLoads("bEnableAsyncLoads:Audio", true);
SettingT<INISettingCollection> uMaxSizeForCachedSound("uMaxSizeForCachedSound:Audio", 262144u);
SettingT<INISettingCollection> fDefaultMasterVolume("fDefaultMasterVolume:Audio", 1.0f);
SettingT<INISettingCollection> uiAudioHWThread("uiAudioHWThread:Audio", 2u);
SettingT<INISettingCollection> uiInitialCacheSize("uiInitialCacheSize:Audio", 1048576u);
SettingT<INISettingCollection> uiMaxAudioCacheSize("uiMaxAudioCacheSize:Audio", 2097152u);
SettingT<INISettingCollection> sMissingAssetSoundFile("sMissingAssetSoundFile:Audio", "");
SettingT<INISettingCollection> uStreamingThreshold("uStreamingThreshold:Audio", 4194304u);
SettingT<INISettingCollection> hAsyncReadPriorityThreshold("hAsyncReadPriorityThreshold:Audio", static_cast<unsigned char>(64));
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", true);
SettingT<INISettingCollection> bCameraPathStart("bStart:CameraPath", false);
SettingT<INISettingCollection> bCameraPathRecord("bRecord:CameraPath", false);
SettingT<INISettingCollection> sCameraOffsetID("sOffsetID:CameraPath", "");
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Cameras\\CameraTest.nif");
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 30);
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);
SettingT<INISettingCollection> bPreCullActors("bPreCullActors:General", true);
SettingT<INISettingCollection> fLODLandVerticalBias("fLODLandVerticalBias:LOD", 0.0f);
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);
SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI("fLocalTreeMipMapLODBias:SpeedTree", -0.25f);
SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI("fLODTreeMipMapLODBias:SpeedTree", -0.75f);
SettingT<INISettingCollection> fLODLandDropAmount("fLODLandDropAmount:LOD", 230.0f);
SettingT<INISettingCollection> fLODFadeOutObjectMultComplex("fLODFadeOutObjectMultComplex:LOD", 1.0f);
SettingT<INISettingCollection> fLODFadeOutItemMultComplex("fLODFadeOutItemMultComplex:LOD", 1.0f);
SettingT<INISettingCollection> fLODFadeOutActorMultComplex("fLODFadeOutActorMultComplex:LOD", 1.0f);
SettingT<INISettingCollection> fLODFadeOutObjectMultCity("fLODFadeOutObjectMultCity:LOD", 1.0f);
SettingT<INISettingCollection> fLODFadeOutItemMultCity("fLODFadeOutItemMultCity:LOD", 1.0f);
SettingT<INISettingCollection> fLODFadeOutActorMultCity("fLODFadeOutActorMultCity:LOD", 1.0f);
SettingT<INISettingCollection> fLODFadeOutObjectMultInterior("fLODFadeOutObjectMultInterior:LOD", 1.0f);
SettingT<INISettingCollection> fLODFadeOutItemMultInterior("fLODFadeOutItemMultInterior:LOD", 1.0f);
SettingT<INISettingCollection> fLODFadeOutActorMultInterior("fLODFadeOutActorMultInterior:LOD", 1.0f);
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");

SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings",
    "Unable to find a CD-ROM/DVD drive on this computer.");

SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Fallout4 Disc Not Found");
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Fallout4 Disc.");
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);
SettingT<INIPrefSettingCollection> iMaxDesiredParticles("iMaxDesired:Particles", 750);
SettingT<INIPrefSettingCollection> fMaxFocusShadowMapDistance("fMaxFocusShadowMapDistance:Display", 450.0f);
SettingT<INISettingCollection> bCheckRuntimeCollisions("bCheckRuntimeCollisions:Archive", false);
SettingT<INISettingCollection> iRetainDirectoryStringTable("iRetainDirectoryStringTable:Archive", 1);
SettingT<INISettingCollection> iRetainFilenameStringTable("iRetainFilenameStringTable:Archive", 1);
SettingT<INISettingCollection> iRetainFilenameOffsetTable("iRetainFilenameOffsetTable:Archive", 1);
SettingT<INISettingCollection> sArchiveInvalidationFile("sInvalidationFile:Archive", "ArchiveInvalidation.txt");
SettingT<INISettingCollection> bInvalidateOlderFiles("bInvalidateOlderFiles:Archive", false);
SettingT<INISettingCollection> iFileLogging("iFileLogging:MESSAGES", 0);
SettingT<INISettingCollection> sDebugText("sDebugText:Display", "VATS");
SettingT<INISettingCollection> iDebugTextSubPage("iDebugTextSubPage:Display", 0);
SettingT<INISettingCollection> sHideTexturePath("sHideTexturePath:Display", "");
SettingT<INISettingCollection> bMultiThreadedRendering("bMultiThreadedRendering:Display", false);
SettingT<INISettingCollection> bMultiThreadedRenderingDFL("bMultiThreadedRenderingDFL:Display", false);
SettingT<INISettingCollection> bMultiThreadedRenderingFWD("bMultiThreadedRenderingFWD:Display", false);
SettingT<INISettingCollection> bMultiThreadedRenderingPPM("bMultiThreadedRenderingPPM:Display", false);
SettingT<INISettingCollection> bMultiThreadedRenderingPPLD("bMultiThreadedRenderingPPLD:Display", false);
SettingT<INISettingCollection> bDynamicObjectQueryManager("bDynamicObjectQueryManager:Display", true);
SettingT<INISettingCollection> bMultiThreadedAccumulation("bMultiThreadedAccumulation:Display", true);
SettingT<INISettingCollection> bMultiThreadedRenderingUNP("bMultiThreadedRenderingUNP:Display", true);
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateLogic("bUsePlayerFlyMountCellUpdateLogic:General", true);
SettingT<INISettingCollection> bUsePlayerFlyMountCellNextCellQueue("bUsePlayerFlyMountCellNextCellQueue:General", true);
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateCustomGridCenter("bUsePlayerFlyMountCellUpdateCustomGridCenter:General", true);

SettingT<INISettingCollection> fPlayerFlyMountCellUpdateCustomGridCenterSpeed("fPlayerFlyMountCellUpdateCustomGridCenterSpeed:General",
    600.0f);

SettingT<INISettingCollection> bPreloadPlayerFlyMountPathCells("bPreloadPlayerFlyMountPathCells:General", true);
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsGridSize("iPreloadPlayerFlyMountPathCellsGridSize:General", 3);
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsMax("iPreloadPlayerFlyMountPathCellsMax:General", 6);
SettingT<INISettingCollection> bUsePlayerFlyMountSpeedScale("bUsePlayerFlyMountSpeedScale:General", true);
SettingT<INISettingCollection> iPlayerFlyMountHighQueuedRefCount("iPlayerFlyMountHighQueuedRefCount:General", 200);
SettingT<INISettingCollection> fPlayerFlyMountMinSpeed("fPlayerFlyMountMinSpeed:General", 0.4f);
SettingT<INISettingCollection> bAllowMergeInstancing("bAllowMergeInstancing:Display", true);
SettingT<INISettingCollection> bMergeInstancingOnAllCombinedMeshes("bMergeInstancingOnAllCombinedMeshes:Display", false);
SettingT<INISettingCollection> bUseSunbeams("bUseSunbeams:Display", false);
SettingT<INISettingCollection> fScopeScissorAmount("fScopeScissorAmount:Display", 0.3f);
SettingT<GameSettingCollection> fHavokTauRatio("fHavokTauRatio", 0.5f);
SettingT<INISettingCollection> bShowMarkersGame("bShowMarkers:Display", false);
SettingT<INISettingCollection> bLoadMarkers("bLoadMarkers:Display", true);
SettingT<INISettingCollection> bBuildPrimitives("bBuildPrimitives:Display", false);
SettingT<INISettingCollection> bEnableLayerDebugging("bEnableLayerDebugging:Controls", true);
SettingT<RegSettingCollection> sBasePathS("sBasePath", ".\\");
SettingT<INISettingCollection> iMultiplexDecompressionBufferSize("iMultiplexDecompressionBufferSize:Archive", 65536);

BSEventNotifyControl MovementAvoidBoxEventAdapter::ProcessEvent(const PositionPlayerEvent &arPositionPlayerEvent,
                                                                BSTEventSource<PositionPlayerEvent> *apTEventSource) {
    AutoMemContext memContext(MC_NM_SYSTEM, true, __FILE__, __LINE__);
    if (arPositionPlayerEvent.QType() == PositionPlayerEvent::POST_POSITION_PLAYER)
        MovementAvoidBoxManager::QInstance().RemoveAllPendingOperations(MovementAvoidBoxResultSignal::RESULT_PASS);
    return Continue;
}

PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor::~SwitchToUnloadedSetControllerFunctor() {}

BSContainer::ForEachResult PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor::operator()(MovementControllerNPC &arController) {
    arController.OnMoveToNotHigh();
    arController.SetMotionDriven();
    return BSContainer::Continue;
}

BSMsgDialogSystemUtility::USER_RESPONSE SystemUtilityDialogIdleCallback() {
    return BSMsgDialogSystemUtility::USER_RESPONSE_NONE;
}

int MyAllocHook(int aiValue, void *apBuffer, unsigned __int64 aiValue2, int aiValue3, long aiValue4, const unsigned char *apValue,
                int aiValue5) {
    return 1;
}

SettingT<GameSettingCollection> pYesText("sYesText", "Yes");
SettingT<GameSettingCollection> pNoText("sNoText", "No");
SettingT<GameSettingCollection> pYesToAllText("sYesToAllText", "Yes to All");
SettingT<GameSettingCollection> pAbortText("sAbortText", "Abort");
SettingT<GameSettingCollection> pRetryText("sRetryText", "Retry");
SettingT<GameSettingCollection> pIgnoreText("sIgnoreText", "Ignore");
SettingT<GameSettingCollection> pOKText("sOKText", "OK");
SettingT<GameSettingCollection> pContinueText("sContinueText", "Continue Running Executable?");
SettingT<INISettingCollection> bBlockMessageBoxes("bBlockMessageBoxes:MESSAGES", true);
SettingT<INISettingCollection> bUseWindowsMessageBox("bUseWindowsMessageBox:MESSAGES", false);
SettingT<INISettingCollection> bDisableAssertQueuing("bDisableAssertQueuing:MESSAGES", true);

namespace {

void MessageMenuCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 2)
        MessageMenuManager::QInstance().DisableCurrentWarningContext();
}

}  // namespace

SettingT<INISettingCollection> bAllowYesToAll("bAllowYesToAll:MESSAGES", true);

namespace {

long NoWin32FaultHandler(_EXCEPTION_POINTERS *ap_EXCEPTION_POINTERS) {
    return 1;
}

void ResetScaleformRenderTargets() {
    if (&BSScaleformManager::QInstance())
        BSScaleformManager::QInstance().QRenderer()->ClearRenderTargets();
}

}  // namespace

namespace PositionPlayerJob {

void Init() {}

}  // namespace PositionPlayerJob

void Main::OnIdle_ProfileUpdate() {}

void Main::OnIdle_DisplayDebugText() {}

void Main::OnIdle_UpdatePathingDebugDraws() {}

void Main::DisplayDebugText() {}

namespace {

void Main_InitResourceSystem() {
    BSResource::InitSDM(false);
    BSResource::RegisterGlobalPath("DATA");
}

void Main_InitSystemUtilities() {
    BSSystemUtility::QInstance().Initialize(0, 0, 0, false, false, 0, 0);
}

void Main_InitFileCache() {
    bool bBool = bEnableFileCaching.Bool();
    if (!bEnableFileCaching.Bool()) {
        Main::EnableTextureUpdate();
        bBool = bEnableFileCaching.Bool();
    }
    AppResourceCaching::Enable(bBool);
    AppResourceCaching::RegisterFileList(sEssentialFileCacheList.String());
    AppResourceCaching::RegisterFileList(sUnessentialFileCacheList.String());
}

void Main_InstallNewDLC() {
    BSGameDataSystemUtility::QInstance().FindAndRegisterDLC(true);
    TESDataHandler::QInstance().AddDownloadedContentToFileList();
}

void Main_InitArchive() {
    Main_RegisterResourceArchives();
    BSTextureStreamer::RefreshFromSources();
}

void Main_InitRunCopyProtection() {}

FindStartingWorld::FindStartingWorld(TESWorldSpace *apWorldSpace, const char *apString) : pFindWorld(apWorldSpace),
                                     cSearchString(apString) {}

bool CheckUserWantsStartCell() {
    if (sStartingCell.String()) {
        if (*sStartingCell.String() == 0 && (!sStartingWorld.String() || *sStartingWorld.String() == 0 || !sStartingCellX.String() ||
            *sStartingCellX.String() == 0 || !sStartingCellY.String() || *sStartingCellY.String() == 0))
            return false;
        return true;
    }
    if (sStartingWorld.String() && *sStartingWorld.String() != 0 && sStartingCellX.String() && *sStartingCellX.String() != 0 &&
        sStartingCellY.String() && *sStartingCellY.String() != 0)
        return true;
    return false;
}

void Main_InitBethesdaPlatform() {
    BSPlatform::BSBethesdaPlatform::InitSDM();
}

void Main_InitCompanion() {
    if (bPipboyCompanionEnabled.Bool()) {
        BSSocket::InitSDM();
        if (bPipboyCompanionEnabled.Bool()) {
            if (!&BSCompanionAutodiscover::QInstance())
                BSCompanionAutodiscover::InitSDM();
            if (!&PipboyCompanionService::QInstance())
                PipboyCompanionService::InitSDM();
        }
    }
}

void Main_InitCompanionServices() {
    if (!&BSCompanionAutodiscover::QInstance())
        BSCompanionAutodiscover::InitSDM();
    if (!&PipboyCompanionService::QInstance())
        PipboyCompanionService::InitSDM();
}

void Main_ShutdownCompanionServices() {
    if (&BSCompanionAutodiscover::QInstance())
        BSCompanionAutodiscover::KillSDM();
    if (&PipboyCompanionService::QInstance()) {
        BSSocket::KillSDM();
        PipboyCompanionService::KillSDM();
    }
}

void Main_OnCompanionEnabledSettingChanged(const Setting &arSetting) {
    if (!arSetting.Bool()) {
        if (&BSCompanionAutodiscover::QInstance())
            BSCompanionAutodiscover::KillSDM();
        if (&PipboyCompanionService::QInstance()) {
            BSSocket::KillSDM();
            PipboyCompanionService::KillSDM();
        }
    }
}

void Main_ProcessSystemEvents() {
    CheckForNewlyInstalledDLC();
}

}  // namespace

void Main::StartLoadGameData() {
    InitGameDataThread::Start();
}

void Main::RequestQuitGame() {
    InitGameDataThread::WaitFinished();
    bQuitGame = true;
}

void Main::WaitUntilGameDataLoaded() {
    if (!bGameDataLoaded)
        InitGameDataThread::WaitFinished();
}
