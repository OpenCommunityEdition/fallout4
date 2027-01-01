#pragma once
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/scrapheap.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bspackedtaskqueue.h"
#include "bssystemutilities/bssavedatasystemutilityimage.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Game/Misc/Main.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFogProperty;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSPortalGraphEntry;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCamera;
class NiNode;
class ProcessObjectsCheck;
class ProcessObjectsLocal;
class SceneGraph;
class Sky;
class TESObjectREFR;
class TESPageCache;
struct PositionPlayerEvent;
template <class T, class U> struct BSTTuple;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSJobs { class JobList; }

class ProcessObjectsCheck {
public:
    ProcessObjectsCheck();
    ~ProcessObjectsCheck();
    bool CheckFinished();
    void Run();
    void Set(NiAVObject *apObject);
    bool QRunning() const { return bRunning; }
    bool QReady() const;
private:
    ProcessObjectsLocal *pProcess;
    bool bRunning;
};

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    enum SAVE_DATA_IMAGE_TYPE {
        SAVE_DATA_IMAGE_TYPE_NEW_SAVE,
        SAVE_DATA_IMAGE_TYPE_SETTINGS,
        SAVE_DATA_IMAGE_TYPE_CONTROLS,
        NUM_SAVE_DATA_IMAGE_TYPES,
    };
    Main(HWND__ *ahWnd, HINSTANCE__ *ahInstance);
    virtual ~Main();
    static bool StartUp();
    static void Run();
    static void Shutdown();
    void Main_AudioInit();
    void InitTES(NiNode *pScene);
    void InitSceneGraph();
    void Swap();
    void PostSwapProcess();
    void Run_WindowsMessageLoop();
    static void ProcessWindowsMessages();
    void OnIdle();
    void OnIdle_UpdateIOManager();
    void OnIdle_GeneralUpdate();
    void OnIdle_TreeUpdate();
    void OnIdle_AI();
    void OnIdle_DisplayDebugText();
    void OnIdle_ProfileUpdate();
    void OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList *apPhysicsPathingJobList);
    void OnIdle_UpdatePathingDebugDraws();
    void OnIdle_MultiBoundCulling();
    void OnIdle_ScaleLOD();
    void OnIdle_FixActorBones();
    void OnIdle_UpdateMessageBox();
    void OnIdle_UpdateTimer();
    void OnIdle_PollControls();
    void OnIdle_UpdateAudio();
    void OnIdle_UpdateProcessLists();
    bool CheckProcessUpdate() const { return (bInMenuMode || bFreezeTime || GetSceneIsComplex()) == false; }
    void OnIdle_UpdatePlayer();
    void OnIdle_UpdateCurrentGridCell();
    void OnIdle_UpdateAnimationsAndEffects();
    void OnIdle_UpdateSky() const;
    void OnIdle_UpdateImageSpace(bool abAdvanceTime);
    void OnIdle_PostThreadsProcess();
    void OnIdle_UpdateVegetationCollisions();
    void OnIdle_UpdateHighActorsArraySorted(float fMaxDistance);
    static void EnableTextureUpdate();
    static void InitTextureUpdate();
    static void ShutdownTextureUpdate();
    static void ResetTextureUpdate();
    static void UpdateTextures(float afTime);
    static void ForceUpdateTextures();
    static void ForceDegradeAllTextures();
    static void ForceUpgradeTextures(NiAVObject *apRoot, bool aUndo, bool aWait);
    static bool UpgradeTexturesAndCheck(ProcessObjectsCheck &arProcess);
    void RunCameraPath();
    void UpdateNonRenderSafeAITasks();
    static void AllParticleUpdates();
    void DisplayDebugText();
    void RequestQuitGame();
    void WaitUntilGameDataLoaded();
    void QuitGame() { bQuitGame = true; }
    void ResetGame() { bResetGame = true; }

    void SetGame() {
        bResetGame = false;
        bReloadContent = false;
    }

    bool GameReset() const { return bResetGame; }
    bool GameOver() const { return bQuitGame; }
    void ReloadGame();
    bool GameReload() const { return bReloadContent; }
    bool IsInMenuMode() const { return bInMenuMode; }
    void ChangeSignedInPlayer();
    static void OnSettingsLoaded();
    static void OnGameSettingsLoaded();
    static void OnInitAllFormsStart();
    static bool CheckForExit();

    void ForceFullReset() {
        bResetGame = true;
        bFullReset = true;
    }

    bool QFullReset() const { return bFullReset; }
    void PerformGameReset();
    void HandlePlayerWaitSleep(float afDelta);
    void StartOfFrameUpdate();
    void LaunchVisibilityQueries();
    static bool QGameDataLoaded() { return bGameDataLoaded; }
    static void SetGameDataLoaded(bool abVal) { bGameDataLoaded = abVal; }
    static void SetGameSystemsShouldUpdate(bool abValue) { bGameSystemsShouldUpdate = abValue; }
    static bool QGameSystemsShouldUpdate() { return bGameSystemsShouldUpdate; }
    static void ForceFileCacheCallback(bool bPre);
    static void DoBeforeNewOrLoad();
    static void StartLoadGameData();
    static bool GetCanLoad();
    static void InitSky();
    void SetActive(bool abValue);
    bool GetActive() { return bGameActive; }
    void SetOnIdle(bool abValue) { bOnIdle = abValue; }
    bool GetOnIdle() { return bOnIdle; }
    HWND__ *GetWindow() { return hWnd; }
    HINSTANCE__ *GetInstance() { return hInstance; }
    unsigned int GetThread() const { return iThreadID; }
    static SceneGraph *GetWorldSceneGraph() { return spWorldRoot; }
    static NiNode *WorldRootNode();
    static NiCamera *WorldRootCamera();
    static BSMultiBoundNode *SkyRootNode();
    static NiNode *WeatherRootNode() { return spWeatherRoot; }
    static SceneGraph *MenuRootNode() { return spMenuRoot; }
    static NiCamera *MenuRootCamera();
    static SceneGraph *MenuRootNode3D() { return sp3DMenuRoot; }
    static NiCamera *MenuRootCamera3D();
    static void FreeMenuRootNode();
    static void FreeMenuRootNode3D();
    static void CreateMenuRootNode();
    static void CreateMenuRootNode3D();
    static NiNode *LandLODNode() { return pLandLOD; }
    static NiNode *ObjectLODNode() { return pObjectLOD; }
    static NiNode *WaterLODNode();

    static void SetSceneIsComplex(bool abComplex) {
        if (abComplex) {
            BSAtomicIncrement(iSceneIsComplex);
        } else {
            BSASSERT(289, iSceneIsComplex > 0, "SetSceneIsComplex( false ) clearing non-complex scene");
            BSAtomicDecrement(iSceneIsComplex);
        }
    }

    static bool GetSceneIsComplex() { return iSceneIsComplex != 0; }
    static int GetComplexSceneCount() { return iSceneIsComplex; }
    static void AddLoadedComplexSceneObject(TESObjectREFR *apRef);
    static void UpdateComplexCount();
    bool QQuit() { return bQuitGame; }
    static unsigned int QFrameCount() { return iFrameCounter; }
    bool GetFreezeTime() { return bFreezeTime; }
    void SetFreezeTime(bool abFreezeTime) { bFreezeTime = abFreezeTime; }
    bool GetFreezeNextFrame() { return bFreezeNextFrame; }
    void SetFreezeNextFrame(bool abFreezeFrame) { bFreezeNextFrame = abFreezeFrame; }
    static float QFrameAnimTime() { return fFrameAnimTime; }
    BSMultiBoundRoom *GetCameraRootMultiBound();
    BSPortalGraphEntry *GetCameraPortalGraphEntry();
    bool IsRoomVisible(NiNode *apRoom);
    void LoadSaveDataBackgroundImages();
    void UnloadSaveDataBackgroundImages();
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    BSSaveDataSystemUtilityImage &QSaveDataBackgroundImage(Main::SAVE_DATA_IMAGE_TYPE);
    void LoadSaveDataIconImages();
    void UnloadSaveDataIconImages();
    BSSaveDataSystemUtilityImage &QSaveDataIconImage(Main::SAVE_DATA_IMAGE_TYPE);
    void SetTakingScreenshot(bool);
    bool QSaveDataMenuPauseActive() const { return bSaveDataMenuPauseActive; }
    void SetSaveDataMenuPauseActive(bool abActive) { bSaveDataMenuPauseActive = abActive; }
    static void SetFrameCaptureCount(unsigned int);
    static void SetFrameCaptureDelay(unsigned int);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    void EnableSignOutPending() { bSignOutPending = true; }
    void RequestDeferredLocalMapRender(unsigned int auiNbFrameDelay);
    static void SendUptimeEvent(const char *apEventName);
    void DrawWorld_And_UI(bool abBackground);
protected:
    static void Init_UI_Systems();
    static void Shutdown_UI_Systems();
    static void Init_StreamingInstall();
    void SetCameraFOV(float afFOV);
    void TakeMenuBackgroundPicture();
    void DrawWorld_PreRender(int auiDestination);
    void SetupShadowFocus();
    void CleanUpWorld();
    bool DrawGamePause();
    void BeginScaleformRender();
    void EndScaleformRender();
    static void RenderUIFunc();
public:
#ifdef BETAVERSION
    static void BeginStartUpTimer(const char *apEventName, const char *apContextName);
    static float StopStartUpTimer(const char *apEventName);
    static void OutputStartUpTimes(float afMinTime);
    static void ClearStartUpTimes();
    static void PostStartUpTimes();
    static char *QCommandLine() { return gpCommandLine; }
    static void SetCommandLine(const char *apCommandLine) { strcpy_s(gpCommandLine, sizeof(gpCommandLine), apCommandLine); }
#endif
    static int iNumberLOSPicks;
    static int iNumberActorsDetection;
    static BSPointerHandle<TESObjectREFR> hDebugTextReference;
protected:
    static unsigned int iFrameCounter;
    static NiPointer<SceneGraph> spWorldRoot;
    static NiPointer<SceneGraph> spMenuRoot;
    static NiPointer<SceneGraph> sp3DMenuRoot;
    static NiPointer<BSMultiBoundNode> spSkyRoot;
    static NiPointer<NiNode> spWeatherRoot;
    static NiNode *pLandLOD;
    static NiNode *pObjectLOD;
    static NiNode *pWaterLOD;
    static NiPointer<BSFogProperty> spFog;
    static Sky *pSky;
    static int iSceneIsComplex;
    static bool bGameSystemsShouldUpdate;
    static bool bGameDataLoaded;
    static bool bDoneNewOrLoad;
    static float fFrameAnimTime;
    static bool bTakingScreenshot;
    static bool bSaveDataMenuPauseActive;
    static unsigned int uiFrameCaptureCount;
    static unsigned int uiFrameCaptureDelay;
#ifdef BETAVERSION
    static char gpCommandLine[260];
#endif
    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    unsigned int uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__ *hWnd;
    HINSTANCE__ *hInstance;
    unsigned int iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache *pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

extern Main *appMain;
