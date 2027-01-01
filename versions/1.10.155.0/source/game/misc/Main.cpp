#include <string.h>
#include <windows.h>
#include "bsaudio/bsaudiomanager.h"
#include "bscompanion/bscompanionautodiscover.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.inl"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/iomanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmain/xregsetting.h"
#include "bsmenu/bsgfxeventbuffer.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/bsscaleformfileopener.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/bsscaleformrenderer.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementavoidboxresultsignal.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsfogproperty.h"
#include "bsshader/bsresourcereloadmanager.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bssystem/archive.h"
#include "bssystem/bsfile.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bssocket.h"
#include "bssystem/bsthreadstages.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "bssystemutilities/bsgamestreamutility.h"
#include "bssystemutilities/bsmsgdialogsystemutility.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/actor.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/bgsfootstepmanager.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "game/ai/movement/charactercollisionhandler.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/debug/overlay/debugprocessmemoryproblemoverlay.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/bsidleinputwatcher.h"
#include "game/interface/companionapp/pipboycompanionservice.h"
#include "game/interface/flatscreenmodel.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/hud/huddatamodel.h"
#include "game/interface/hudscreenmodel.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/menus/looksmenu.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/subtitlemanager.h"
#include "game/interface/ui3dscenemanager.h"
#include "game/interface/uiblurmanager.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/magic/nonactormagiccaster.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/calendar.h"
#include "game/misc/joblistmanager.h"
#include "game/misc/main.h"
#include "game/misc/main.local.h"
#include "game/misc/mainstatus.h"
#include "game/misc/scenegraph.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectgarbage.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/sky.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#include "shared/tesforms/world/tesworldspace.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

namespace BGSAnimSoundStateManager { void KillSDM(); }
namespace DrawWorld { void Shutdown(); }
namespace PositionPlayerJob { extern BSJobs::JobList JList; }
namespace PositionPlayerJob { void JobFn(void *apData); }
extern SettingT<INISettingCollection> fLODFadeOutActorMultCity;
extern SettingT<INISettingCollection> fLODFadeOutActorMultComplex;
extern SettingT<INISettingCollection> fLODFadeOutActorMultInterior;
extern SettingT<INISettingCollection> fLODFadeOutItemMultCity;
extern SettingT<INISettingCollection> fLODFadeOutItemMultComplex;
extern SettingT<INISettingCollection> fLODFadeOutItemMultInterior;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultCity;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultComplex;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultInterior;
namespace PluginsFile { void CollectFiles(BSTArray<BSFixedString> &aFilesList, bool aCheckedOnly); }
namespace { bool UpdateCurrentGridCell_PlayerOnFlyingMount(); }
namespace { extern bool RecordRawInputFlag; }
static unsigned int uiframeCount = 0;
extern BGSSaveLoadManager *pSaveLoadManager;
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
extern SettingT<INISettingCollection> bInvalidateOlderFiles;
extern SettingT<INISettingCollection> sResourcePrefixList;
namespace BSResource { void RegisterPrefix(const char *, const char *, Location *); }
namespace BSResource { void RegisterPrefixList(const char *, const char *, Location *); }
namespace { extern SettingT<INISettingCollection> sResourceDataDirsFinal; }
extern BSTimer appTimer;
namespace DrawWorld { BSGeometryListCullingProcess *QGeometryListCullingProcess(); }
extern TES *tes;
namespace BSMusicManager { void Update(); }
namespace TESAudio { void DoUpdates(); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace { extern SettingT<INISettingCollection> fAudioRumblePowerAttackAdj; }
namespace BGSAudioMonitors { void Update(float); }
namespace EyeTrackingService { void UpdateEyeTracking(float); }
namespace PendingHeadTrackQueue { void Update(float); }
namespace NonMorphFaceManagement { void Update(float); }
extern SettingT<INISettingCollection> fTaskQueueBudgetMS;
namespace JobListManager { void Reset(); }
namespace JobListManager { bool CheckState(RUNNING_STATE); }
namespace TESAudio { void ApplyAllCategoryPrefSettings(); }
namespace TESAudio { SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting(); }
extern SettingT<INIPrefSettingCollection> bGamePadRumble_G;
extern SettingT<INIPrefSettingCollection> bGamepadEnable_G;
namespace Rumble { void SetRumble(bool); }
extern SettingT<INISettingCollection> bInvertMovementThumbstick;
namespace UserEvents { const BSFixedString &QMove(); }
namespace DrawWorld { void Render_UI(); }
namespace { void Main_InitGameData(); }
#undef BS_FILE
#define BS_FILE "Misc\\Main.cpp"
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;
void ShutdownModelLoaderAndIOManager();
extern IOManager * pIOManager;
namespace InterfaceStrings { const BSFixedString &QConsoleNativeUIMenu(); }
void SystemUtilitySaveDataEventCallback(BSSaveDataSystemUtility::SAVE_DATA_EVENT aeSaveDataEvent);
namespace PositionPlayerJob { bool Run(); }
namespace { extern HINSTANCE__ * hInst; }
namespace { extern char * pCmdLine; }
namespace { void ShaderError(const char *apErrorString, const NiAVObject *apObject); }
extern SettingT<GameSettingCollection> fActorAlphaFadeSeconds;
namespace BSCoreMessage { void InitializationFlow(const char *, ...); }
namespace { void Main_ShaderInit(); }
namespace { void Main_InitStartUpArchive(); }
namespace { void Main_SweepForLoose(); }
namespace BSResource { void RegisterArchiveList(const char *, BSResource::Location *, BSResource::ArchiveFoundStreamCB *); }
namespace BSResource { void RegisterArchiveMemoryCacheList(const char *); }
namespace BSResource { void RegisterArchiveRetainFileNameList(const char *); }
namespace WarningsHandler { void InitWarningsOverlaySink(); void ShutdownWarningsOverlaySink(); }
namespace InteractionUtils { void KillSDM(); }
namespace Workshop { void KillSDM(); }

#ifdef BETAVERSION
extern Main *appMain;
extern unsigned int uiCallCountS;
namespace BGSMessageHandler { void SetAllWarningFileNames(const char *); }
namespace BGSMessageHandler { void SetWarningFileName(WARNING_TYPES, const char *); }
namespace BGSMessageHandler { void SetProgramFlowFileName(const char *); }
namespace BGSMessageHandler { void SetProgrammerOutputFileName(const char *); }
namespace BGSMessageHandler { void SetCrashTraceFileName(const char *); }
namespace BGSMessageHandler { void Init(); }
namespace BGSGameWarningsHandler { void Init(); }

SettingT<INISettingCollection> bFakeStreamInstall("bFakeStreamInstall:StreamInstall", false);

SettingT<INISettingCollection> uFakeStreamInstallETA("uFakeStreamInstallETA:StreamInstall", 600u);

SettingT<INISettingCollection> bVerifyRotations("bVerifyRotations:Debug", true);

SettingT<INISettingCollection> bCheckRenderUse("bCheckRenderUse:Debug", false);
#endif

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

#ifdef BETAVERSION
SettingT<INISettingCollection> bUseCameraPathFOV("bUseCameraPathFOV:CameraPath", true);

SettingT<INISettingCollection> fMaxAllowedDrawTime("fMaxAllowedDrawTime:General", 1e+02f);

SettingT<INISettingCollection> bPoliceSceneGraphChanges("bPoliceSceneGraphChanges:Debug", false);
#endif

namespace {

#ifdef BETAVERSION
SettingT<INISettingCollection> iLowMemoryWarningThresholdMB("iLowMemoryWarningThresholdMB:Memory", 5);

SettingT<INISettingCollection> iLowMemoryWarningReactivateMB("iLowMemoryWarningReactivateMB:Memory", 1024);

SettingT<INISettingCollection> bAssertsWithoutDebuggerS("bAssertsWithoutDebugger:Messages", false);

SettingT<INISettingCollection> bNoBreaksForAssertsS("bNoBreaksForAsserts:Messages", false);
#endif

void HUDMessageWrapper(const char *apMessage) {
    SendHUDMessage::ShowHUDMessage(apMessage, 0, true, true);
}

SettingT<INISettingCollection> fAudioRumblePowerAttackAdj("fAudioRumblePowerAttackAdj:audio", -0.15f);
TESDataHandlerPostBuildFileListSource dataHandlerPostBuildFileListSource;

void WaitOnUIUpdate() {
    BSGraphics::gRenderer.Unlock();
    BSThreadStagesManager::WaitOnThreadStage(0, 1);
    BSGraphics::gRenderer.Lock();
}

MainCullingCamera::MainCullingCamera() {}

}  // namespace

NiCamera *MainCullingCamera::GetCamera() const {
    return Main::GetWorldSceneGraph()->GetCamera();
}

namespace {

#ifdef BETAVERSION
void UpdateLeakTest() {
    if (appMain) {
        ++uiCallCountS;
        if (uiCallCountS > 100)
            appMain->QuitGame();
    }
}
#endif

VMInitThread::VMInitThread() : WorkDoneEvent(false, false, nullptr) {}

bool VMInitThread::WaitEnd() {
    if (pInstance) {
        pInstance->WorkDoneEvent.Wait();
        delete pInstance;
        pInstance = nullptr;
    }
    return true;
}

void VMInitThread::Start() {
    pInstance = new VMInitThread;
    pInstance->Initialize(BSThread::SS_64K, "VMInitThread");
}

InitGameDataThread::InitGameDataThread() : WorkDone(true, false, nullptr) {}

unsigned int InitGameDataThread::ThreadProc() {
    BSGraphics::gRenderer.SetContext(nullptr);
    SetThreadProcessor(2);
    Main_InitGameData();

    ArchiveManager::SetStartupFinished();
    TESDataHandler::QInstance().SetMasterFileLargeBuffer(-1);
#ifdef BETAVERSION
    MemoryManager::Instance().GetThreadScrapHeap()->CheckReset();
#endif
    WorkDone.Signal();
    StageEventSource::QInstance().Notify(MainStatus::StageEvent(MainStatus::StageEvent::InitialLoad));
    return 0;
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

#ifdef BETAVERSION
SettingT<INISettingCollection> bTriggerUnknownMemoryContextEmails("bTriggerUnknownMemoryContextEmails:General", false);
#endif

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

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(const TESSleepStartEvent &, BSTEventSource<TESSleepStartEvent> *) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, true, BS_FILE, 1899);
    BSPathManager::QInstance()->SetForceImmediatePathing(true);
    return Continue;
}

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(const TESSleepStopEvent &, BSTEventSource<TESSleepStopEvent> *) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, true, BS_FILE, 1909);
    BSPathManager::QInstance()->SetForceImmediatePathing(false);
    return Continue;
}

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(const TESWaitStartEvent &, BSTEventSource<TESWaitStartEvent> *) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, true, BS_FILE, 1919);
    BSPathManager::QInstance()->SetForceImmediatePathing(true);
    return Continue;
}

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(const TESWaitStopEvent &, BSTEventSource<TESWaitStopEvent> *) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, true, BS_FILE, 1929);
    BSPathManager::QInstance()->SetForceImmediatePathing(false);
    return Continue;
}

BSEventNotifyControl CharacterCollisionMessagePlayerAdapter::ProcessEvent(const PositionPlayerEvent &arEvent, BSTEventSource<PositionPlayerEvent> *) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, true, BS_FILE, 1947);
    if (arEvent.QType() == PositionPlayerEvent::PRE_POSITION_PLAYER)
        BSTSingletonSDM<CharacterCollisionHandler>::QInstance().DisableCharacterCollisionMessages();
    else if (arEvent.QType() == PositionPlayerEvent::POST_POSITION_PLAYER)
        BSTSingletonSDM<CharacterCollisionHandler>::QInstance().EnableCharacterCollisionMessages();
    return Continue;
}

bool PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor::operator()(BSPointerHandle<Actor> ahActor) {
    ActorPtr spactor(ahActor);
    if (spactor) {
        BSTSmartPointer<MovementControllerNPC> spcontroller = spactor->QMovementControllerNPC();
        if (spcontroller) {
            spcontroller->OnMoveToHigh();
            spcontroller->SetMotionDriven();
        }
    }
    return true;
}

PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor::~SwitchToUnloadedSetControllerFunctor() {}

BSContainer::ForEachResult PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor::operator()(MovementControllerNPC &arController) {
    arController.OnMoveToNotHigh();
    arController.SetMotionDriven();
    return BSContainer::Continue;
}

BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const TESSleepStartEvent &, BSTEventSource<TESSleepStartEvent> *) {
    SwitchToUnloadedSet();
    return Continue;
}

BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const TESSleepStopEvent &, BSTEventSource<TESSleepStopEvent> *) {
    SwitchToLoadedSet();
    return Continue;
}

BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const TESWaitStartEvent &, BSTEventSource<TESWaitStartEvent> *) {
    SwitchToUnloadedSet();
    return Continue;
}

BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const TESWaitStopEvent &, BSTEventSource<TESWaitStopEvent> *) {
    SwitchToLoadedSet();
    return Continue;
}

BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const PositionPlayerEvent &arEvent, BSTEventSource<PositionPlayerEvent> *) {
    if (arEvent.QType() == PositionPlayerEvent::POSITION_PLAYER_PRE_UPDATE_PACKAGES)
        SwitchToUnloadedSet();
    else if (arEvent.QType() == PositionPlayerEvent::POSITION_PLAYER_POST_UPDATE_PACKAGES)
        SwitchToLoadedSet();
    return Continue;
}

void PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSet() {
    SwitchToLoadedSetControllerFunctor switchToLoadedSet;
    ProcessLists::QInstance().ForHighProcessArray(switchToLoadedSet);
}

void PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSet() {
    SwitchToUnloadedSetControllerFunctor switchToUnloadedSet;
    ProcessLists::QInstance().ForEachMovementController(switchToUnloadedSet);
}

void ShutdownModelLoaderAndIOManager() {
    if (pIOManager)
        pIOManager->Pause();
    if (ModelLoader::QInitialized())
        ModelLoader::QInstance().Shutdown();
    if (pIOManager)
        pIOManager->Shutdown();
}

void SystemUtilitySaveDataEventCallback(BSSaveDataSystemUtility::SAVE_DATA_EVENT aeSaveDataEvent) {
    switch (aeSaveDataEvent) {
    case BSSaveDataSystemUtility::SAVE_DATA_EVENT_UNSPECIFIED_FAILURE:
    case BSSaveDataSystemUtility::SAVE_DATA_EVENT_INSUFFICIENT_SPACE_FAILURE:
        if (!appMain->QSaveDataMenuPauseActive() && UIMessageQueue::QInitialized()) {
            appMain->SetSaveDataMenuPauseActive(true);
            UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QConsoleNativeUIMenu(), UIMT_SHOW);
        }
        break;
    case BSSaveDataSystemUtility::SAVE_DATA_EVENT_POST_OP:
        if (appMain->QSaveDataMenuPauseActive() && UIMessageQueue::QInitialized()) {
            UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QConsoleNativeUIMenu(), UIMT_HIDE);
            appMain->SetSaveDataMenuPauseActive(false);
        }
        break;
    }
}

BSMsgDialogSystemUtility::USER_RESPONSE SystemUtilityDialogIdleCallback() {
    return BSMsgDialogSystemUtility::USER_RESPONSE_NONE;
}

int MyAllocHook(int aiValue, void *apBuffer, unsigned __int64 aiValue2, int aiValue3, long aiValue4, const unsigned char *apValue,
                int aiValue5) {
    return 1;
}

namespace {

float ShaderTimer(int iDelta, bool abMenuMode) {
    if (iDelta == 4)
        return uiframeCount++;
    if (iDelta == 3)
        return appTimer.QRealTimeDeltaSeconds();
    if (iDelta == 2) {
        if (abMenuMode)
            return 0.0f;
        return appTimer.GetTimeSeconds();
    }
    if (iDelta == 1) {
        if (abMenuMode)
            return 0.0f;
        return appTimer.QDeltaSeconds();
    }
    if (!iDelta) {
        float fSeconds;
        if (&Calendar::QInstance())
            fSeconds = Calendar::QInstance().GetHour() * 60.0f * 60.0f;
        else
            fSeconds = 0.0f;
        return fSeconds;
    }
    return 0.0f;
}

void ShaderGarbageCollectorAdd(NiAVObject *apObject) {
    NiObjectGarbage::Add(apObject);
}

}  // namespace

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

#ifdef BETAVERSION
void InitMessageHandler() {
    BGSMessageHandler::SetAllWarningFileNames("Warnings.txt");
    BGSMessageHandler::SetWarningFileName(WARN_QUESTS, "WarningsQuest.txt");
    BGSMessageHandler::SetWarningFileName(WARN_PERFORMANCE, "ProgrammerOutput.txt");
    BGSMessageHandler::SetProgramFlowFileName("ProgramFlow.txt");
    BGSMessageHandler::SetProgrammerOutputFileName("ProgrammerOutput.txt");
    BGSMessageHandler::SetCrashTraceFileName("StackTrace.txt");
    BGSMessageHandler::Init();
    BGSGameWarningsHandler::Init();
}
#endif

long NoWin32FaultHandler(_EXCEPTION_POINTERS *ap_EXCEPTION_POINTERS) {
    return 1;
}

void ResetScaleformRenderTargets() {
    if (&BSScaleformManager::QInstance())
        BSScaleformManager::QInstance().QRenderer()->ClearRenderTargets();
}

}  // namespace

int WINAPI WinMain(HINSTANCE ahInstance, HINSTANCE, char *apCmdLine, int) {
    hInst = ahInstance;
    pCmdLine = apCmdLine;
    if (Main::StartUp()) {
        Main::Run();
        Main::Shutdown();
    }
    return 0;
}

Main::~Main() {
    ArchiveManager::CloseAll();
    pLandLOD = 0;
    pObjectLOD = 0;
    pWaterLOD = 0;
    BGSFootstepManager::QInstance().UnregisterSink(&BGSImpactManager::QInstance());
    BGSFootstepManager::KillSDM();
    BGSImpactManager::KillSDM();
    BGSAnimSoundStateManager::KillSDM();
    spWorldRoot = 0;
    spSkyRoot = 0;
    spWeatherRoot = 0;
    spFog = 0;
    TaskQueueInterface::Shutdown();
    DrawWorld::Shutdown();
    delete pPageCache;
}

namespace {

void UpdateSaveLoadQueue() {
    BGSDynamicPersistenceManager::QInstance().DemoteQueuedActors();
    pSaveLoadManager->UpdateQueuedTasks();
}

}  // namespace

namespace PositionPlayerJob {

void JobFn(void *apData) {
    *static_cast<unsigned char *>(apData) = pPlayer->HandlePositionPlayerRequest();
}

void Init() {}

bool Run() {
    bool bres = false;
    JList.AddJob(JobFn, &bres, 0);
    JList.Submit(0, false);
    while (!JList.TryWait()) {
        tagMSG msg;
        ourMemset(&msg, 0, 48);
        while (PeekMessageA(&msg, 0, 0, 0, 1)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
    JList.Reset();
    return bres;
}

}  // namespace PositionPlayerJob

void Main::OnIdle_GeneralUpdate() {
    if (!bInMenuMode && !bFreezeTime) {
        spWorldRoot->SetViewDistanceBasedOnFrameRate(appTimer.QDeltaSeconds());
        Calendar::QInstance().Update(appTimer.QDeltaSeconds());
        BGSImpactManager::QInstance().CleanCollisionSoundHistory(appTimer.QTimeMS());
    }
}

void Main::OnIdle_TreeUpdate() {
    BSTreeManager::QInstance().Update(DrawWorld::QGeometryListCullingProcess(), bInMenuMode || bFreezeTime);
}

void Main::OnIdle_ProfileUpdate() {}

void Main::OnIdle_DisplayDebugText() {}

void Main::OnIdle_AI() {
    if (!bInMenuMode && !bFreezeTime) {
        TESObjectCELL *pSkyCell = tes->GetSkyCell();
        if (pSkyCell)
            pSkyCell->CheckSkyCellActorsProcessLevel();
        ProcessLists::QInstance().ChangeProcessLevelTempList();
        ProcessLists::QInstance().UpdateFollowerTempList();
        ProcessLists::QInstance().ProcessInitPackageLocationsQueue();
        ProcessLists::QInstance().ProcessInitAnimPositionQueue();
        ProcessLists::QInstance().ProcessSyncPositionQueue();
        ProcessLists::QInstance().PopIdleChatterActorList();
        ProcessLists::QInstance().PopRandomDialogueActorList();
    }
}

void Main::OnIdle_ScaleLOD() {
    if (GetSceneIsComplex()) {
        BSFadeNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultComplex.uValue.f;
        BSFadeNode::fLODFadeOutItemMult = fLODFadeOutItemMultComplex.uValue.f;
        BSFadeNode::fLODFadeOutActorMult = fLODFadeOutActorMultComplex.uValue.f;
        return;
    }
    TESWorldSpace *pWorldSpace = tes->GetWorldSpace();
    if (pWorldSpace) {
        TESWorldSpace *pOtherWorldSpace = tes->GetWorldSpace();
        TESWorldSpace *pNewWorldSpace = pOtherWorldSpace->GetParentWorld(TESWorldSpace::PU_LOD);
        if (pNewWorldSpace) {
            BSFadeNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultCity.uValue.f;
            BSFadeNode::fLODFadeOutItemMult = fLODFadeOutItemMultCity.uValue.f;
            BSFadeNode::fLODFadeOutActorMult = fLODFadeOutActorMultCity.uValue.f;
            return;
        }
    }
    PlayerCharacter *g = pPlayer;
    if (g) {
        PlayerCharacter *obj = g;
        void *c = obj->GetParentCell();
        if (c) {
            Main *pMain = static_cast<Main *>(c);
            if (static_cast<unsigned char>(pMain->iThreadID) & 1) {
                BSFadeNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultInterior.uValue.f;
                BSFadeNode::fLODFadeOutItemMult = fLODFadeOutItemMultInterior.uValue.f;
                BSFadeNode::fLODFadeOutActorMult = fLODFadeOutActorMultInterior.uValue.f;
                return;
            }
        }
    }
    BSFadeNode::fLODFadeOutObjectMult = 1.0f;
    BSFadeNode::fLODFadeOutItemMult = 1.0f;
    BSFadeNode::fLODFadeOutActorMult = 1.0f;
}

void Main::OnIdle_UpdateMessageBox() {}

void Main::OnIdle_PollControls() {
    BSInputDeviceManager::QInstance().PollInputDevices(appTimer.QRealTimeDeltaSeconds());
    Console::ProcessHotkeyManagerInput();
    GameUIModel::QInstance().OnIdle_PollControls();
    BSInputEventQueue::QInstance().StartInputProcessing(PlayerControls::QInstance());
    BSInputEventQueue::QInstance().StartInputProcessing(BSIdleInputWatcher::QInstance());
}

void Main::OnIdle_UpdateAudio() {
    BSMusicManager::Update();
    TESAudio::DoUpdates();
    if (pPlayer && pPlayer->IsPowerAttacking())
        BGSAudioMonitors::Update(fAudioRumblePowerAttackAdj.Float());
    else
        BGSAudioMonitors::Update(0.0f);
}

void Main::OnIdle_UpdateProcessLists() {
    if (!bInMenuMode && !bFreezeTime)
        ProcessLists::QInstance().UpdateProcessLists();
    else if (bInMenuMode || bFreezeTime)
        pPlayer->UpdateAutoAimActor(0.0f, false);
}

void Main::OnIdle_UpdateCurrentGridCell() {
    if (bInMenuMode)
        return;
    if (bFreezeTime)
        return;
    if (UpdateCurrentGridCell_PlayerOnFlyingMount())
        return;
    TES *rcx = tes;
    rcx->UpdateCurrentGridCell(pPlayer->GetLocationOnReference(), true, 0);
}

void Main::OnIdle_UpdateAnimationsAndEffects() {
    BSProceduralLightningController::Flush();
}

void Main::OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList *apPhysicsPathingJobList) {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 5392);
    if (!bFreezeTime)
        BSPathManager::QInstance()->Update(apPhysicsPathingJobList);
}

void Main::OnIdle_UpdatePathingDebugDraws() {}

void Main::RequestDeferredLocalMapRender(unsigned int auiNbFrameDelay) {
    uiLocalMapRenderDelay = auiNbFrameDelay;
}

void Main::PostSwapProcess() {
    if (!bInMenuMode && !bFreezeTime) {
        float fDeltaSeconds = appTimer.QDeltaSeconds();
        EyeTrackingService::UpdateEyeTracking(fDeltaSeconds);
        PendingHeadTrackQueue::Update(fDeltaSeconds);
        NonMorphFaceManagement::Update(fDeltaSeconds);
    }
}

void Main::OnIdle_PostThreadsProcess() {
    Script::RunDelayedScriptActionsOnReferences();
    TaskQueueInterface::GetInstance()->ProcessQueues(fTaskQueueBudgetMS.Float() * 0.5f, 8);
}

void Main::CleanUpWorld() {
    JobListManager::Reset();
    if (BGSTerrainManager::GetActiveManager())
        BGSTerrainManager::GetActiveManager()->UnloadAll(true, true);
    Sky::GetInstance()->ResetWeather();
    tes->UnloadAddonNodes();
    tes->UnloadDefaultModels();
    tes->UnPreloadForms();
    TESQuest::DestroyAliasTestCharacter();
    TESQuest::ClearUnneededChildData();
    ResetTextureUpdate();
    if (tes)
        tes->PurgeBufferedCells();
    Projectile::Manager::QInstance().ForceCleanup();
    BSPrecomputedVisibility::MultiCellVisibilityData::QInstance().ClearCurrentVisibilityData();
    BSPrecomputedVisibility::MultiCellVisibilityData::QInstance().Update(false);
}

void Main::BeginScaleformRender() {
    if (JobListManager::CheckState(JobListManager::RS_JOBS)) {
        BSGraphics::gRenderer.Unlock();
        BSThreadStagesManager::WaitOnThreadStage(0, 1);
        BSGraphics::gRenderer.Lock();
    }
    UI::QInstance().BeginRender();
}

void Main::EndScaleformRender() {
    UI::QInstance().ScreenSpace_RenderMenus();
    UI::QInstance().EndRender();
}

NiNode *Main::WorldRootNode() {
    return spWorldRoot;
}

NiCamera *Main::WorldRootCamera() {
    return spWorldRoot->GetCamera();
}

NiCamera *Main::MenuRootCamera3D() {
    return sp3DMenuRoot->GetCamera();
}

NiCamera *Main::MenuRootCamera() {
    return spMenuRoot->GetCamera();
}

void Main::CreateMenuRootNode3D() {
    sp3DMenuRoot = new SceneGraph("3DMenu", false, 0);
}

void Main::CreateMenuRootNode() {
    spMenuRoot = new SceneGraph("Menu", true, nullptr);
}

void Main::FreeMenuRootNode3D() {
    sp3DMenuRoot = 0;
}

void Main::FreeMenuRootNode() {
    spMenuRoot = 0;
}

void Main::DisplayDebugText() {}

void RegisterBSAsFromPluginFile() {
    BSTArray<BSFixedString> filenameA(32);
    PluginsFile::CollectFiles(filenameA, true);
    for (BSFixedString &rFixedString : filenameA)
        TESDataHandler::RegisterBaseArchivesForFile(rFixedString.QString());
}

namespace {

void Main_ShaderInit() {
#ifdef BETAVERSION
    BSCoreMessage::InitializationFlow("Initializing Shader System...");
    BSShaderManager::SetShaderErrorCallback(ShaderError);
#else
    BSShaderManager::SetShaderErrorCallback(nullptr);
#endif
    BSShaderManager::SetTimerFunc(ShaderTimer);
    BSShaderManager::SetUseHardDriveCache(bUseHardDriveCache);
    BSShaderManager::bDisplayLODLand = bDisplayLODLandINI;
    BSFadeNode::fActorAlphaFadeSeconds = fActorAlphaFadeSeconds;
    BSShaderManager::SetGarbageCollectorAddCallback(ShaderGarbageCollectorAdd);
}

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

void Main_SweepForLoose() {
    if (bInvalidateOlderFiles.Bool()) {
        if (sResourcePrefixList.String() && *sResourcePrefixList.String() != 0)
            BSResource::RegisterPrefixList(sResourcePrefixList.String(), "data\\", 0);
        else
            BSResource::RegisterPrefix("data\\", "data\\", 0);
    } else if (sResourceDataDirsFinal.String() && *sResourceDataDirsFinal.String() != 0)
        BSResource::RegisterPrefixList(sResourceDataDirsFinal.String(), "data\\", 0);
}

void Main_InstallNewDLC() {
    BSGameDataSystemUtility::QInstance().FindAndRegisterDLC(true);
    TESDataHandler::QInstance().AddDownloadedContentToFileList();
}

void Main_InitArchive() {
    Main_RegisterResourceArchives();
    BSTextureStreamer::RefreshFromSources();
}

void Main_InitStartUpArchive() {
    BSResource::RegisterArchiveRetainFileNameList(sResourceArchiveRetainFileNameList.String());
    BSResource::RegisterArchiveMemoryCacheList(sResourceArchiveMemoryCacheList.String());
    BSResource::RegisterArchiveList(sResourceStartUpArchiveList.String(), nullptr, nullptr);
    if (bInvalidateOlderFiles.Bool())
        Main_SweepForLoose();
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

#ifdef BETAVERSION
void Main_InitHotLoading() {}
#endif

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

void Main::ForceFileCacheCallback(bool bPre) {
    if (bPre)
        BSAudioManager::QInstance().KillAll(false, 1000);
}

BSMultiBoundRoom *Main::GetCameraRootMultiBound() {
    return DrawWorld::QGeometryListCullingProcess()->QPortalGraphEntry()->QRoomRoot();
}

BSPortalGraphEntry *Main::GetCameraPortalGraphEntry() {
    return DrawWorld::QGeometryListCullingProcess()->QPortalGraphEntry();
}

unsigned int InitTESThread::ThreadProc() {
    BSGraphics::gRenderer.SetContext(nullptr);
    appMain->InitTES(Main::GetWorldSceneGraph());
    bThreadIsActive = false;
    Exit(0);
    return 0;
}

void InitTESThread::WaitFinished() {
    while (QIsThreadActive()) {
        Sleep(0);
        tagMSG msg;
        ourMemset(&msg, 0, 48);
        RecordRawInputFlag = false;
        while (PeekMessageA(&msg, 0, 0, 0, 1)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        RecordRawInputFlag = true;
    }
}

bool Main::CheckForExit() {
    bool bexit = false;
    if (BSSystemUtility::QInstance().QExitApp())
        bexit = true;
    return bexit;
}

BSEventNotifyControl Main::ProcessEvent(const PositionPlayerEvent &arPositionPlayerEvent,
                                        BSTEventSource<PositionPlayerEvent> *apTEventSource) {
    return Continue;
}

void Main::SetCameraFOV(float afFOV) {
    if (VATS::QInstance().GetMode() != VATS::VATS_PLAYBACK) {
        BSShaderUtil::SetCameraFOV(spWorldRoot, afFOV, false, 0, true);
        BSShaderManager::SetFOV(afFOV);
    }
}

void Main::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {}

void Main::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {}

void Main::Revert(BGSLoadGameBuffer *apLoadGameBuffer) {}

void Main::SendUptimeEvent(const char *apEventName) {}

void Main::HandlePlayerWaitSleep(float afDelta) {
    Explosion::Manager::QInstance().Update(afDelta);
    Hazard::Manager::QInstance().Update(afDelta);
    Projectile::Manager::QInstance().Update(afDelta);
    NonActorMagicCaster::Manager::QInstance().Update(afDelta, 0);
}

void Main::StartLoadGameData() {
    InitGameDataThread::Start();
}

namespace {

void ThreadEntryFunc(const BSThread *apThread) {
    BSGraphics::gRenderer.SetContext(0);
    hknpBSWorld::RegisterDeferredCommandThread();
}

}  // namespace

void Main::OnSettingsLoaded() {
    TESAudio::ApplyAllCategoryPrefSettings();
    if (BSAudioManager::QInitialized()) {
        SettingT<INIPrefSettingCollection> &kMasterAudioVolumeSetting = TESAudio::QMasterAudioVolumeSetting();
        BSAudioManager::QInstance().SetMasterVolume(kMasterAudioVolumeSetting.Float());
    }
    Rumble::SetRumble(bGamePadRumble_G.Bool() && bGamepadEnable_G.Bool());
    if (bInvertMovementThumbstick.Bool() && &ControlMap::QInstance())
        ControlMap::QInstance().RemapButton(UserEvents::QMove(), ID_GAMEPAD, 12);
}

void Main::OnGameSettingsLoaded() {}

void Main::OnInitAllFormsStart() {
    StageEventSource::QInstance().Notify(MainStatus::StageEvent(MainStatus::StageEvent::InitialLoadPreFormInit));
}

void Main::ProcessWindowsMessages() {
    tagMSG msg;
    ourMemset(&msg, 0, 48);
    while (PeekMessageA(&msg, 0, 0, 0, 1)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}

void Main::Init_StreamingInstall() {
    bool skipStreamInstallMenu = bSkipStreamInstall;
    bool fakeStreamInstall = false;
    unsigned int fakeInstallETAInSeconds = 0;
    BSGameStreamUtility::QInstance().Initialize(skipStreamInstallMenu, fakeStreamInstall, fakeInstallETAInSeconds, 0, 0, false, false);
}

void Main::Init_UI_Systems() {
    {
        AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 10919);
        BSScaleformFileOpener::InitSDM();
        BSScaleformManager::InitSDM();
        Interface3D::Renderer::InitSDM();
        BSGFxEventBuffer::InitSDM();
        HelpMessageManager::InitSDM();
        BSInputDeviceManager::InitSDM();
        MenuControls::InitSDM();
        BSIdleInputWatcher::InitSDM();
        UI3DSceneManager::InitSDM();
        UI3DSceneManager::QInstance().CreateUICamera();
        UIBlurManager::InitSDM();
        BackgroundScreenModel::InitSDM();
        FlatScreenModel::InitSDM();
        HUDScreenModel::InitSDM();
        FavoritesManager::InitSDM();
        HolotapeDataManager::InitSDM();
        PipboyDataManager::InitSDM();
        MenuCursor::InitSDM();
        MessageMenuManager::InitSDM();
        Console::InitSDM();
        GameUIModel::InitSDM();
        LooksMenuEventHelper::InitSDM();
        PlayerControls::InitSDM();
        PipboyManager::InitSDM();
        BSResourceReloadManager::InitSDM();
        UISaveLoadManager::InitSDM();
        SubtitleManager::InitSDM();
        ConsoleLog::InitSDM();
        MultiActivateManager::InitSDM();
        MenuCursor::QInstance().SetCursorBounds(0, 0, BSGraphics::gState.uiScreenWidth, BSGraphics::gState.uiScreenHeight);
    }

#ifdef BETAVERSION
    {
        AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 10965);
        BSOverlayManager::InitSDM();
        WarningsHandler::InitWarningsOverlaySink();
        DebugProcessMemoryProblemOverlay::InitSDM();
        if (DebugProcessMemoryProblemOverlay::QInstance().QVisible()) {
            BSTSmartPointer<BSGUIOverlay> spoverlay(&DebugProcessMemoryProblemOverlay::QInstance());
            BSOverlayManager::QInstance().AddOverlay(spoverlay);
        }
    }
#endif
}

void Main::Shutdown_UI_Systems() {
#ifdef BETAVERSION
    {
        AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 10987);
        WarningsHandler::ShutdownWarningsOverlaySink();
        BSOverlayManager::KillSDM();
        DebugProcessMemoryProblemOverlay::KillSDM();
        DebugText::Free();
    }
#endif

    {
        AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 11001);
        UI::QInstance().PreShutdown_ForceCloseAllMenus();
        InteractionUtils::KillSDM();
        Workshop::KillSDM();
        MultiActivateManager::KillSDM();
        ConsoleLog::KillSDM();
        SubtitleManager::KillSDM();
        MessageMenuManager::KillSDM();
        UISaveLoadManager::KillSDM();
        BSResourceReloadManager::KillSDM();
        PipboyManager::KillSDM();
        PipboyDataManager::KillSDM();
        HolotapeDataManager::KillSDM();
        FavoritesManager::KillSDM();
        PlayerControls::KillSDM();
        LooksMenuEventHelper::KillSDM();
        GameUIModel::KillSDM();
        Console::KillSDM();
        MenuCursor::KillSDM();
        FlatScreenModel::KillSDM();
        HUDScreenModel::KillSDM();
        BackgroundScreenModel::KillSDM();
        UIBlurManager::KillSDM();
        UI3DSceneManager::KillSDM();
        BSIdleInputWatcher::KillSDM();
        MenuControls::KillSDM();
        BSInputDeviceManager::KillSDM();
        UI::KillSDM();
        UIMessageQueue::KillSDM();
        HelpMessageManager::KillSDM();
        BSGFxEventBuffer::KillSDM();
        BSScaleformManager::KillSDM();
        Interface3D::Renderer::KillSDM();
        BSScaleformFileOpener::KillSDM();
    }
}

void Main::RequestQuitGame() {
    InitGameDataThread::WaitFinished();
    bQuitGame = true;
}

void Main::WaitUntilGameDataLoaded() {
    if (!bGameDataLoaded)
        InitGameDataThread::WaitFinished();
}

void Main::RenderUIFunc() {
    if (JobListManager::CheckState(JobListManager::RS_JOBS)) {
        BSGraphics::gRenderer.Unlock();
        BSThreadStagesManager::WaitOnThreadStage(0, 1);
        BSGraphics::gRenderer.Lock();
    }
    UI::QInstance().BeginRender();
    DrawWorld::Render_UI();
}
