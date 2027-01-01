#pragma once
#include <windows.h>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/scrapheap.h"
#include "bssystem/bspackedtaskqueue.h"
#include "bssystemutilities/bssavedatasystemutilityimage.h"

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
template <class T, class U> class BSPointerHandle;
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
    void Set(NiAVObject * apObject);
    bool QRunning() const;
    bool QReady() const;
private:
    ProcessObjectsLocal * pProcess;  // 0x0
    bool bRunning;  // 0x8
};

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    enum SAVE_DATA_IMAGE_TYPE {
        SAVE_DATA_IMAGE_TYPE_NEW_SAVE,
        SAVE_DATA_IMAGE_TYPE_SETTINGS,
        SAVE_DATA_IMAGE_TYPE_CONTROLS,
        NUM_SAVE_DATA_IMAGE_TYPES,
    };
    Main(HWND__ * ahWnd, HINSTANCE__ * ahInstance);
    virtual ~Main();
    static bool StartUp();
    static void Run();
    static void Shutdown();
    void Main_AudioInit();
    void InitTES(NiNode * pScene);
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
    void OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList * apPhysicsPathingJobList);
    void OnIdle_UpdatePathingDebugDraws();
    void OnIdle_MultiBoundCulling();
    void OnIdle_ScaleLOD();
    void OnIdle_FixActorBones();
    void OnIdle_UpdateMessageBox();
    void OnIdle_UpdateTimer();
    void OnIdle_PollControls();
    void OnIdle_UpdateAudio();
    void OnIdle_UpdateProcessLists();
    bool CheckProcessUpdate() const;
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
    static void ForceUpgradeTextures(NiAVObject * apRoot, bool aUndo, bool aWait);
    static bool UpgradeTexturesAndCheck(ProcessObjectsCheck & arProcess);
    void RunCameraPath();
    void UpdateNonRenderSafeAITasks();
    static void AllParticleUpdates();
    void DisplayDebugText();
    void RequestQuitGame();
    void WaitUntilGameDataLoaded();
    void QuitGame();
    void ResetGame();
    void SetGame();
    bool GameReset() const;
    bool GameOver() const;
    void ReloadGame();
    bool GameReload() const;
    bool IsInMenuMode() const;
    void ChangeSignedInPlayer();
    static void OnSettingsLoaded();
    static void OnGameSettingsLoaded();
    static void OnInitAllFormsStart();
    static bool CheckForExit();
    void ForceFullReset();
    bool QFullReset() const;
    void PerformGameReset();
    void HandlePlayerWaitSleep(float afDelta);
    void StartOfFrameUpdate();
    void LaunchVisibilityQueries();
    static bool QGameDataLoaded();
    static void SetGameDataLoaded(bool abVal);
    static void SetGameSystemsShouldUpdate(bool abValue);
    static bool QGameSystemsShouldUpdate();
    static void ForceFileCacheCallback(bool bPre);
    static void DoBeforeNewOrLoad();
    static void StartLoadGameData();
    static bool GetCanLoad();
    static void InitSky();
    void SetActive(bool abValue);
    bool GetActive();
    void SetOnIdle(bool abValue);
    bool GetOnIdle();
    HWND__ * GetWindow();
    HINSTANCE__ * GetInstance();
    unsigned int GetThread() const;
    static SceneGraph * GetWorldSceneGraph();
    static NiNode * WorldRootNode();
    static NiCamera * WorldRootCamera();
    static BSMultiBoundNode * SkyRootNode();
    static NiNode * WeatherRootNode();
    static SceneGraph * MenuRootNode();
    static NiCamera * MenuRootCamera();
    static SceneGraph * MenuRootNode3D();
    static NiCamera * MenuRootCamera3D();
    static void FreeMenuRootNode();
    static void FreeMenuRootNode3D();
    static void CreateMenuRootNode();
    static void CreateMenuRootNode3D();
    static NiNode * LandLODNode();
    static NiNode * ObjectLODNode();
    static NiNode * WaterLODNode();
    static void SetSceneIsComplex(bool abComplex);
    static bool GetSceneIsComplex();
    static int GetComplexSceneCount();
    static void AddLoadedComplexSceneObject(TESObjectREFR * apRef);
    static void UpdateComplexCount();
    bool QQuit();
    static unsigned int QFrameCount();
    bool GetFreezeTime();
    void SetFreezeTime(bool abFreezeTime);
    bool GetFreezeNextFrame();
    void SetFreezeNextFrame(bool abFreezeFrame);
    static float QFrameAnimTime();
    BSMultiBoundRoom * GetCameraRootMultiBound();
    BSPortalGraphEntry * GetCameraPortalGraphEntry();
    bool IsRoomVisible(NiNode * apRoom);
    void LoadSaveDataBackgroundImages();
    void UnloadSaveDataBackgroundImages();
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    BSSaveDataSystemUtilityImage & QSaveDataBackgroundImage(Main::SAVE_DATA_IMAGE_TYPE);
    void LoadSaveDataIconImages();
    void UnloadSaveDataIconImages();
    BSSaveDataSystemUtilityImage & QSaveDataIconImage(Main::SAVE_DATA_IMAGE_TYPE);
    void SetTakingScreenshot(bool);
    bool QSaveDataMenuPauseActive() const;
    void SetSaveDataMenuPauseActive(bool abActive);
    static void SetFrameCaptureCount(unsigned int);
    static void SetFrameCaptureDelay(unsigned int);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    void EnableSignOutPending();
    void RequestDeferredLocalMapRender(unsigned int auiNbFrameDelay);
    static void SendUptimeEvent(const char * apEventName);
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
    static int iNumberLOSPicks;
    static int iNumberActorsDetection;
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDebugTextReference;
protected:
    static unsigned int iFrameCounter;
    static NiPointer<SceneGraph> spWorldRoot;
    static NiPointer<SceneGraph> spMenuRoot;
    static NiPointer<SceneGraph> sp3DMenuRoot;
    static NiPointer<BSMultiBoundNode> spSkyRoot;
    static NiPointer<NiNode> spWeatherRoot;
    static NiNode * pLandLOD;
    static NiNode * pObjectLOD;
    static NiNode * pWaterLOD;
    static NiPointer<BSFogProperty> spFog;
    static Sky * pSky;
    static int iSceneIsComplex;
    static bool bGameSystemsShouldUpdate;
    static bool bGameDataLoaded;
    static bool bDoneNewOrLoad;
    static float fFrameAnimTime;
    static bool bTakingScreenshot;
    static bool bSaveDataMenuPauseActive;
    static unsigned int uiFrameCaptureCount;
    static unsigned int uiFrameCaptureDelay;
    BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >, BSTArrayHeapAllocator> sortedVisibleHighActorsA;  // 0x8
    unsigned int uiLocalMapRenderDelay;  // 0x20
    bool bQuitGame;  // 0x24
    bool bResetGame;  // 0x25
    bool bFullReset;  // 0x26
    bool bGameActive;  // 0x27
    bool bOnIdle;  // 0x28
    bool bReloadContent;  // 0x29
    bool bFreezeTime;  // 0x2a
    bool bFreezeNextFrame;  // 0x2b
    HWND__ * hWnd;  // 0x30
    HINSTANCE__ * hInstance;  // 0x38
    unsigned int iThreadID;  // 0x40
    ScrapHeap PackedTaskHeap;  // 0x48
    BSPackedTaskQueue TaskQueue;  // 0xd8
    ScrapHeap SecondaryPackedTaskHeap;  // 0x108
    BSPackedTaskQueue SecondaryTaskQueue;  // 0x198
    TESPageCache * pPageCache;  // 0x1c8
    bool bInMenuMode;  // 0x1d0
    bool bInDialog;  // 0x1d1
    bool bRenderingMenuBG;  // 0x1d2
    bool bSignOutPending;  // 0x1d3
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];  // 0x1d8
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];  // 0x220
};
