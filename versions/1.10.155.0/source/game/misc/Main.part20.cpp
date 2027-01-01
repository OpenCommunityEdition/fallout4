#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d36090
// Main::StartUp   main.cpp:9316
namespace f4m_140d360a0 {
// Game start-up: sets up COM, the ini files, the managers and the main window.

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void* reserved);
extern "C" __declspec(dllimport) void* __stdcall FindWindowA(const char* cls, const char* name);
extern "C" __declspec(dllimport) int __stdcall SetForegroundWindow(void* wnd);
extern "C" __declspec(dllimport) void* __stdcall SetUnhandledExceptionFilter(void* filter);

extern __declspec(thread) int etMemContextS;
void* BSTSingletonImplicit_QInstance();
void BSTEventSource_Notify(void* p, int* a);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);

static inline void* HeapAlloc_FUN(size_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct ContextSave {
    int old;
    ContextSave(int value)
    {
        old = etMemContextS;
        etMemContextS = value;
    }
    void Restore()
    {
        etMemContextS = old;
    }
};

struct IniSettingFile {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool Open(int mode);
    virtual void Close();
    virtual void v07();
    virtual void v08();
    virtual void Load();
    void LoadFrom(const char* path)
    {
        ContextSave ctx(0x63);
        if (path != fileName) {
            strcpy_s(fileName, 0x104, path);
        }
        if (Open(0)) {
            Load();
            Close();
        }
        ctx.Restore();
    }
    char fileName[0x104];
};

static inline void SendState(int value)
{
    int state = value;
    BSTEventSource_Notify(BSTSingletonImplicit_QInstance(), &state);
}



static inline bool HasText(const char* s)
{
    return s && *s;
}

extern int DAT_1436d48a0;
extern const char* pAppClassName;
extern const char* pAppININame;
extern const char* pAppCustomININame;
extern const char* pAppPrefININame;
extern IniSettingFile* SettingT_pCollection;
extern IniSettingFile* SettingT_pCollection_2;
extern char BSUtilities_pPersonalPath[];

extern void* DAT_145a01710;
extern char DAT_145aa5280;
extern void* DAT_145a057e0;
extern char DAT_145aa5340;
extern char DAT_145aa5348;
extern char DAT_145aa5358;
extern void* DAT_1458ceb20;
extern void* SettingT_pCollection_3;

extern bool DAT_14378e4b0;
extern bool DAT_14378ee58;
extern int DAT_14378e588;
extern void* DAT_1458d0880;
extern char DAT_145aa5360;
extern void* BSFadeNode_pApplicationDefinedFrustrumTest;
extern void* DAT_1458d0ad0;
extern char DAT_145aa8930;
extern void* DAT_1459d75c8;
extern char DAT_145ab38d0;
extern void* DAT_1458cee98;
extern char DAT_145ab3bf0;

struct Callback_FUN {
    void* unk00;
    void* unk08;
    void* callback;
};
extern Callback_FUN* DAT_145aa4710;
extern char DAT_145ab3930;
extern char Actor_MediatorCallback;
extern void* DAT_1459d75c0;
extern char DAT_145ab3950;
extern void* DAT_1458d0788;
extern char DAT_145abc280;
extern void* DAT_1458ceb30;
extern char DAT_145abc020;
extern void* DAT_1458e2a30;
extern char DAT_145ab3b10;
extern void* DAT_1458d4980;
extern char DAT_145aa8860;
extern void* DAT_1458d32f0;
extern char DAT_145ab3170;
extern void* DAT_145a6ad70;
extern void* DAT_145a6bd90;
extern char DAT_145ab3af0;
extern char DAT_145ab3af8;
extern char DAT_145ab3b08;
extern void* DAT_145a6ab60;
extern char DAT_145abd8d0;
extern void* BSSoundHandle_pfnAddMovingSoundCallback;
extern void* NiSearchPath_spSearchPathCreateCallback;
extern char SystemUtilityDialogIdleCallback_f;
extern bool DAT_14378e8a0;
extern int DAT_14378ee70;
extern void* DAT_14378f158;
extern void* FileFinder_pFinder;
extern bool DAT_14378e660;
extern void* DAT_14378e678;
extern void* DAT_14378e690;
extern bool DAT_14379a660;
extern bool DAT_143846340;
extern void* DAT_1458d0780;
extern bool DAT_14378f140;
extern char DAT_145ac61f0;
extern void* DAT_1459da210;
extern char DAT_145aa4780;

struct GameMain_FUN {
    char unk00[0x28];
    bool running;
    char unk29[0x40 - 0x29];
    int unk40;
    char unk44[0x1c8 - 0x44];
    void* unk1c8;
};
extern GameMain_FUN* appMain_f;
extern void* DAT_145aa4290;
extern int DAT_14378e9c0;
extern char BSGraphics_gRenderer;
extern float DAT_14371a0b8;
extern float BSFadeNode_fActorAlphaFadeSeconds;
extern void* BSShaderManager_pTimerFunction;
extern void* BSShaderManager_pShaderErrorCallback;
extern bool BSShaderManager_bUseHardDriveCache;
extern bool BSShaderManager_bDisplayLODLand;
extern bool DAT_14378ebb8;
extern bool DAT_14378ec00;
extern void* BSShaderManager_pGarbageCollectorCallback;
extern char NoWin32FaultHandler_f;
extern void* DAT_145a6bda0;
extern char DAT_145ac61d0;
extern bool DAT_14378ef48;
extern bool DAT_14378ef60;
extern void* tes_f;
extern const char* DAT_14378e8b8;
extern const char* DAT_14378e8d0;
extern const char* DAT_14378e8e8;
extern const char* DAT_14378e900;
extern void* pIOManager;

struct Flags940_FUN {
    char unk000[0x940];
    bool unk940;
};
extern Flags940_FUN* pPlayer_f;
extern bool DAT_14378e510;
extern void* DAT_145aa46f0;
extern void* DAT_145a5fe10;
extern bool DAT_14378e4c8;

struct Renderer_FUN {
    char unk00[0x51];
    bool unk51;
};
extern Renderer_FUN* pMoviePlayer;
extern bool Main_bGameDataLoaded;
extern float DAT_142c4b1f0;
extern const char* DAT_14378e918;
extern char lambda_ae04aed5;

struct Window_FUN {
    virtual void v00();
    virtual void v01();
    virtual void Setup(bool flag, void* a, void* b, int c, int d, bool e, bool f);
    virtual void v03();
    virtual void v04();
    virtual bool IsReady();
};

struct Input_FUN {
    virtual void v00();
    virtual void v01();
    virtual void Enable(bool flag);
};

struct Settings_FUN {
    char unk00[0x98];
    void* unk98;
    char unkA0[0xb0 - 0xa0];
    int unkB0;
};

struct Hook8_FUN {
    void* unk00;
    void* unk08;
};

struct Hook10_FUN {
    void* unk00;
    void* unk08;
    void* unk10;
};

void Main_PickIniFile_f(char* path);
void FillUserNameGlobal(const char* name);
void BSCore_InitSDM();
void BSStringPool_InitSDM();
void DeferredDeleter_Initialize();
void BSResource_InitSDM(int a);
void BSResource_RegisterGlobalPath(const char* s);
void BGSAudio_InitSDM();
void BShkbHkxDB_InitSDM();
void BSTextureDB_InitSDM();
void BGSAttachTechniques_InitSDM();
void* BGSAIOperationsMeter_ctor(void* p);
void BGSLocalizedStrings_InitSDM();
void BSTArrayHeapAllocator_ctor(void* p);
void BSTArrayBase_ctor(void* p);
void* BSTSingletonSDMOpStaticBuffer_Create();
void GameMovementAgentSaveLoadCompatibility_InitSDM();
void BSRandom_Init(__int64 t);
void NiStaticDataManager_Init(int a);
void HavokSystem_Init();
Settings_FUN* BSSystemUtility_QInstance();
void BSSystemUtility_Initialize(Settings_FUN* s, void* a, void* b, void* c, bool d, bool e, void* f, void* g);
void SettingT_InitCollection();
void SettingCollection_ReadSettingsFromFile(void* p, const char* key);
void SettingT_InitCollection_2();
void SettingT_InitCollection_3();
bool PluginsFile_SupportsBackup();
void PluginsFile_Backup(int a);
void PluginsFile_Restore(int a);
void LoadINIsFromPluginFile_f();
Input_FUN* BSGameDataSystemUtility_QInstance();
void BSResource_SetAllowRuntimeStreamCreation(bool a);
void TESModelDB_InitSDM();
void BSStaticTriShapeDB_InitSDM();
void BSFaceGenDB_InitSDM();
void* BSFaceGenManager_ctor(void* p);
void ScenegraphUtils_IsRigidBodyActive();
void BSPointerHandleManager_InitSDM();
void* FOCollisionListener_ctor(void* p);
void* ActorEquipManager_ctor(void* p);
void TES_InitSDM();
void TESTopic_InitSDM();
void LipSynchAnimDB_InitSDM();
void BGSTerrainVisibilityDataDB_InitSDM();
void* ProcessLists_ctor(void* p);
Callback_FUN* ActorMediator_ctor(void* p);
void* AnimationObjects_ctor(void* p);
void AppResourceCaching_InitSDM();
void* BGSCreatedObjectManager_ctor(void* p);
void BGSPackageProcedureSDM_InitSDM();
void BGSPerk_Init();
void* MenuTopicManager_ctor(void* p);
void* VATS_ctor(void* p);
void VatsEffectControl_InitSDM();
void* BGSInventoryInterface_ctor(void* p);
void* Projectile_Manager_ctor(void* p);
void* BSTSingletonSDMOpStaticBuffer_Create_2();
void* NonActorMagicCaster_Manager_ctor(void* p);
void LoadedAreaBound_InitSDM();
void BSFadeNode_AddMovingSoundCallback();
void RegisterBethesdaSceneObjectFactories();
void BSSearchPath_GetBSSearchPath();
void SystemUtilityEventNotificationCallback_f();
Hook8_FUN* BSSaveDataSystemUtility_QInstance();
void SystemUtilitySaveDataEventCallback_f();
Hook10_FUN* BSMsgDialogSystemUtility_QInstance();
void BSSystemFileStreamer_Enable(bool a);
void FileFinder_ctor(void* p, void* a, int b, int c);
void FileFinder_AddPath(void* p, const char* s);
void Main_InitRenderer_f(void** out);
void BSTextureStreamer_InitSDM();
void Main_InitTextureUpdate();
void Main_EnableTextureUpdate();
void AppResourceCaching_Enable(bool a);
void AppResourceCaching_RegisterFileList(void* a);
void BSResource_RegisterPrefixList(const char* a, const char* b, int c);
void Main_InitStartUpArchive_f();
void HavokSystem_ApplyINISettings();
void Rumble_InitSDM();
void Rumble_SetRumble(bool a);
void* BSInputEnableManager_ctor(void* p, bool a);
void* ControlMap_ctor(void* p);
GameMain_FUN* Main_ctor(void* p, void* a, void* b);
void HavokSystem_HavokStackFunc();
void BSJobs_SetCallback(void (*f)());
void ThreadEntryFunc_f();
void BSJobs_SetThreadEntryCallback(void (*f)());
void BSJobs_InitSystem(int a, int b, int c);
void BSTextureArray_InitSDM();
void BSShaderSDM_InitSDM();
void BSCullingGroup_InitSDM();
void lambda_499c699e();
void BSProceduralLightningController_InitSDM(void* a, void (*f)());
void* TESPageCache_ctor(void* p, int a);
void BSGraphics_Renderer_Lock(void* p);
void ShaderTimer_f();
void ShaderGarbageCollectorAdd_f();
void Main_InitSceneGraph(GameMain_FUN* m);
void Main_Init_UI_Systems();
void* BSThreadStagesManager_ctor(void* p, int a);
void JobListManager_Init();
void BSDynamicObjectQueryManager_InitSDM();
void BSDynamicObjectQueryManager_SetEnabled(bool a);
void BSMTAManager_InitSDM();
void BSMTAManager_SetEnabled(bool a);
void Main_SetActive(GameMain_FUN* m, bool a);
void TES_ShowLoadingMenu(void* p, void* a, void* b, bool c);
void nsButtonBarMenu_ShowMenu();
void BSGraphics_Renderer_Unlock(void* p);
void BGSMoviePlayer_Create();
void BGSSaveLoadManager_Create();
void Main_InitGameData_f();
void IOManager_LoadQueuedPriority(void* p, int a);
bool Main_InitStartCell(void** out);
void Main_InitPlayerStart_f(void* p);
void BSPlatform_BSBethesdaPlatform_InitSDM();
void BSSocket_InitSDM();
void BSCompanionAutodiscover_InitSDM();
void PipboyCompanionService_InitSDM();
Window_FUN* BSGameStreamUtility_QInstance();
void InitGameDataThread_Start();
void MainMenu_OpenMainMenu(bool a);
void StreamingInstallMenu_OpenStreamingInstallMenu();
void TES_HideLoadingMenu(void* p, void* a, void* b, float c, bool d);
void MoviePlayer_WaitForSequenceToEnd(Renderer_FUN* r);
void NVFlex_Initialize();
void Console_ExecuteCommand();

bool Main_StartUp()
{
    etMemContextS = 2;
    CoInitialize(0);
    char path[0x104];
    Main_PickIniFile_f(path);
    int threads = DAT_1436d48a0;
    if (threads < 4) {
        threads = 4;
    }
    DAT_1436d48a0 = threads;
    void* wnd = FindWindowA(pAppClassName, 0);
    if (wnd) {
        SetForegroundWindow(wnd);
        return false;
    }
    FillUserNameGlobal(pAppClassName);
    BSCore_InitSDM();
    BSStringPool_InitSDM();
    DeferredDeleter_Initialize();
    BSResource_InitSDM(0);
    BSResource_RegisterGlobalPath("DATA");
    BGSAudio_InitSDM();
    BShkbHkxDB_InitSDM();
    BSTextureDB_InitSDM();
    BGSAttachTechniques_InitSDM();
    if (!DAT_145a01710) {
        DAT_145a01710 = BGSAIOperationsMeter_ctor(&DAT_145aa5280);
    }
    BGSLocalizedStrings_InitSDM();
    if (!DAT_145a057e0) {
        DAT_145a057e0 = &DAT_145aa5340;
        BSTArrayHeapAllocator_ctor(&DAT_145aa5348);
        BSTArrayBase_ctor(&DAT_145aa5358);
        DAT_145a057e0 = &DAT_145aa5340;
    }
    if (!DAT_1458ceb20) {
        DAT_1458ceb20 = BSTSingletonSDMOpStaticBuffer_Create();
    }
    GameMovementAgentSaveLoadCompatibility_InitSDM();
    __time64_t now;
    BSRandom_Init(_time64(&now));
    NiStaticDataManager_Init(0);
    HavokSystem_Init();

    int saved = etMemContextS;
    etMemContextS = 0x3b;
    BSSystemUtility_Initialize(BSSystemUtility_QInstance(), 0, 0, 0, false, false, 0, 0);
    etMemContextS = saved;

    SettingT_InitCollection();
    SettingCollection_ReadSettingsFromFile(SettingT_pCollection_3, "Software\\Bethesda Softworks\\Fallout4");

    SettingT_InitCollection_2();
    SettingT_pCollection->LoadFrom(path);
    strcpy_s(path, 0x104, BSUtilities_pPersonalPath);
    strcat_s(path, 0x104, pAppCustomININame);
    SettingT_InitCollection_2();
    SettingT_pCollection->LoadFrom(path);
    strcpy_s(path, 0x104, BSUtilities_pPersonalPath);
    strcat_s(path, 0x104, pAppININame);
    SettingT_InitCollection_3();
    SettingT_pCollection_2->LoadFrom(path);
    strcpy_s(path, 0x104, BSUtilities_pPersonalPath);
    strcat_s(path, 0x104, pAppPrefININame);
    SettingT_InitCollection_3();
    SettingT_pCollection_2->LoadFrom(path);

    if (PluginsFile_SupportsBackup()) {
        PluginsFile_Backup(1);
        PluginsFile_Restore(1);
    }
    LoadINIsFromPluginFile_f();
    BSSystemUtility_QInstance();
    BSGameDataSystemUtility_QInstance()->Enable(DAT_14378e4b0);
    BSResource_SetAllowRuntimeStreamCreation(DAT_14378ee58);
    int jobs = DAT_14378e588;
    TESModelDB_InitSDM();
    BSStaticTriShapeDB_InitSDM();
    BSFaceGenDB_InitSDM();
    if (!DAT_1458d0880) {
        DAT_1458d0880 = BSFaceGenManager_ctor(&DAT_145aa5360);
    }
    BSFadeNode_pApplicationDefinedFrustrumTest = (void*)ScenegraphUtils_IsRigidBodyActive;
    BSPointerHandleManager_InitSDM();

    saved = etMemContextS;
    etMemContextS = 0x32;
    if (!DAT_1458d0ad0) {
        DAT_1458d0ad0 = FOCollisionListener_ctor(&DAT_145aa8930);
    }
    etMemContextS = saved;
    if (!DAT_1459d75c8) {
        DAT_1459d75c8 = ActorEquipManager_ctor(&DAT_145ab38d0);
    }
    TES_InitSDM();
    TESTopic_InitSDM();
    LipSynchAnimDB_InitSDM();
    BGSTerrainVisibilityDataDB_InitSDM();
    if (!DAT_1458cee98) {
        DAT_1458cee98 = ProcessLists_ctor(&DAT_145ab3bf0);
    }
    Callback_FUN* cb = DAT_145aa4710;
    if (!cb) {
        cb = ActorMediator_ctor(&DAT_145ab3930);
        DAT_145aa4710 = cb;
    }
    cb->callback = &Actor_MediatorCallback;
    if (!DAT_1459d75c0) {
        DAT_1459d75c0 = AnimationObjects_ctor(&DAT_145ab3950);
    }
    AppResourceCaching_InitSDM();
    if (!DAT_1458d0788) {
        DAT_1458d0788 = BGSCreatedObjectManager_ctor(&DAT_145abc280);
    }
    BGSPackageProcedureSDM_InitSDM();
    BGSPerk_Init();
    if (!DAT_1458ceb30) {
        DAT_1458ceb30 = MenuTopicManager_ctor(&DAT_145abc020);
    }
    if (!DAT_1458e2a30) {
        DAT_1458e2a30 = VATS_ctor(&DAT_145ab3b10);
    }
    VatsEffectControl_InitSDM();

    saved = etMemContextS;
    etMemContextS = 0x5f;
    if (!DAT_1458d4980) {
        DAT_1458d4980 = BGSInventoryInterface_ctor(&DAT_145aa8860);
    }
    etMemContextS = 0x6a;
    if (!DAT_1458d32f0) {
        DAT_1458d32f0 = Projectile_Manager_ctor(&DAT_145ab3170);
    }
    etMemContextS = saved;
    if (!DAT_145a6ad70) {
        DAT_145a6ad70 = BSTSingletonSDMOpStaticBuffer_Create_2();
    }
    if (!DAT_145a6bd90) {
        DAT_145a6bd90 = &DAT_145ab3af0;
        BSTArrayHeapAllocator_ctor(&DAT_145ab3af8);
        BSTArrayBase_ctor(&DAT_145ab3b08);
        DAT_145a6bd90 = &DAT_145ab3af0;
    }
    if (!DAT_145a6ab60) {
        DAT_145a6ab60 = NonActorMagicCaster_Manager_ctor(&DAT_145abd8d0);
    }
    LoadedAreaBound_InitSDM();
    BSSoundHandle_pfnAddMovingSoundCallback = (void*)BSFadeNode_AddMovingSoundCallback;
    RegisterBethesdaSceneObjectFactories();
    NiSearchPath_spSearchPathCreateCallback = (void*)BSSearchPath_GetBSSearchPath;
    BSSystemUtility_QInstance()->unk98 = (void*)SystemUtilityEventNotificationCallback_f;
    BSSystemUtility_QInstance();
    BSSaveDataSystemUtility_QInstance()->unk08 = (void*)SystemUtilitySaveDataEventCallback_f;
    BSSystemUtility_QInstance();
    BSMsgDialogSystemUtility_QInstance()->unk10 = &SystemUtilityDialogIdleCallback_f;

    saved = etMemContextS;
    etMemContextS = 9;
    BSSystemFileStreamer_Enable(DAT_14378e8a0);
    void* mem = HeapAlloc_FUN(0x18);
    if (mem) {
        FileFinder_ctor(mem, DAT_14378f158, DAT_14378ee70, 0);
    }
    etMemContextS = saved;
    if (FileFinder_pFinder) {
        FileFinder_AddPath(FileFinder_pFinder, "DATA");
    }
    void* startup;
    Main_InitRenderer_f(&startup);
    BSTextureStreamer_InitSDM();

    saved = etMemContextS;
    etMemContextS = 9;
    Main_InitTextureUpdate();
    if (!DAT_14378e660) {
        Main_EnableTextureUpdate();
    }
    AppResourceCaching_Enable(DAT_14378e660);
    AppResourceCaching_RegisterFileList(DAT_14378e678);
    AppResourceCaching_RegisterFileList(DAT_14378e690);
    etMemContextS = saved;
    BSResource_RegisterPrefixList("MESHES\\DEBRIS\\", "data\\", 0);

    saved = etMemContextS;
    etMemContextS = 9;
    Main_InitStartUpArchive_f();
    etMemContextS = saved;
    HavokSystem_ApplyINISettings();
    Rumble_InitSDM();
    Rumble_SetRumble(DAT_14379a660 && DAT_143846340);

    saved = etMemContextS;
    etMemContextS = 0x56;
    if (!DAT_1458d0780) {
        DAT_1458d0780 = BSInputEnableManager_ctor(&DAT_145ac61f0, DAT_14378f140);
    }
    if (!DAT_1459da210) {
        DAT_1459da210 = ControlMap_ctor(&DAT_145aa4780);
    }
    etMemContextS = 0x55;
    mem = HeapAlloc_FUN(0x268);
    if (mem) {
        appMain_f = Main_ctor(mem, startup, DAT_145aa4290);
    } else {
        appMain_f = 0;
    }
    etMemContextS = saved;
    BSJobs_SetCallback(HavokSystem_HavokStackFunc);
    BSJobs_SetThreadEntryCallback(ThreadEntryFunc_f);
    BSJobs_InitSystem(0, 0, jobs);
    BSTextureArray_InitSDM();
    BSShaderSDM_InitSDM();
    BSCullingGroup_InitSDM();
    BSProceduralLightningController_InitSDM(&lambda_ae04aed5, lambda_499c699e);
    SendState(0);

    int value = appMain_f->unk40;
    BSSystemUtility_QInstance()->unkB0 = value;
    BSSystemUtility_QInstance();
    if (DAT_14378e9c0) {
        mem = HeapAlloc_FUN(8);
        void* obj;
        if (mem) {
            obj = TESPageCache_ctor(mem, DAT_14378e9c0);
        } else {
            obj = 0;
        }
        appMain_f->unk1c8 = obj;
    }
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSFadeNode_fActorAlphaFadeSeconds = DAT_14371a0b8;
    BSShaderManager_pTimerFunction = (void*)ShaderTimer_f;
    BSShaderManager_pShaderErrorCallback = 0;
    BSShaderManager_bUseHardDriveCache = DAT_14378ebb8;
    BSShaderManager_bDisplayLODLand = DAT_14378ec00;
    BSShaderManager_pGarbageCollectorCallback = (void*)ShaderGarbageCollectorAdd_f;
    SetUnhandledExceptionFilter(&NoWin32FaultHandler_f);
    Main_InitSceneGraph(appMain_f);
    Main_Init_UI_Systems();

    saved = etMemContextS;
    etMemContextS = 0x56;
    if (!DAT_145a6bda0) {
        DAT_145a6bda0 = BSThreadStagesManager_ctor(&DAT_145ac61d0, 2);
    }
    etMemContextS = saved;
    JobListManager_Init();
    BSDynamicObjectQueryManager_InitSDM();
    BSDynamicObjectQueryManager_SetEnabled(DAT_14378ef48);
    BSMTAManager_InitSDM();
    BSMTAManager_SetEnabled(DAT_14378ef60);
    Main_SetActive(appMain_f, true);
    TES_ShowLoadingMenu(tes_f, 0, 0, true);
    nsButtonBarMenu_ShowMenu();
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);

    saved = etMemContextS;
    etMemContextS = 0x46;
    BGSMoviePlayer_Create();
    etMemContextS = saved;
    BGSSaveLoadManager_Create();

    bool startGame = true;
    if (HasText(DAT_14378e8b8) || (HasText(DAT_14378e8d0) && HasText(DAT_14378e8e8) && HasText(DAT_14378e900))) {
        Main_InitGameData_f();
        IOManager_LoadQueuedPriority(pIOManager, 5);
        SendState(2);

        if (HasText(DAT_14378e8b8) || (HasText(DAT_14378e8d0) && HasText(DAT_14378e8e8) && HasText(DAT_14378e900))) {
            if (!pPlayer_f->unk940) {
                void* save = 0;
                startGame = Main_InitStartCell(&save);
                if (!startGame) {
                    Main_InitPlayerStart_f(save);
                }
            }
        }
    }
    BSPlatform_BSBethesdaPlatform_InitSDM();
    if (DAT_14378e510) {
        BSSocket_InitSDM();
        if (DAT_14378e510) {
            if (!DAT_145aa46f0) {
                BSCompanionAutodiscover_InitSDM();
            }
            if (!DAT_145a5fe10) {
                PipboyCompanionService_InitSDM();
            }
        }
    }
    appMain_f->running = true;
    bool windowed = DAT_14378e4c8;
    BSGameStreamUtility_QInstance()->Setup(windowed, 0, 0, 0, 0, false, false);
    bool ready = BSGameStreamUtility_QInstance()->IsReady();
    pMoviePlayer->unk51 = ready;
    if (!Main_bGameDataLoaded && ready) {
        InitGameDataThread_Start();
    }
    if (startGame) {
        if (ready) {
            MainMenu_OpenMainMenu(true);
        } else {
            StreamingInstallMenu_OpenStreamingInstallMenu();
        }
        TES_HideLoadingMenu(tes_f, 0, 0, DAT_142c4b1f0, false);
    }
    MoviePlayer_WaitForSequenceToEnd(pMoviePlayer);
    NVFlex_Initialize();
    if (strlen(DAT_14378e918)) {
        Console_ExecuteCommand();
    }
    return true;
}
}   // namespace f4m_140d360a0

// @f4 0x140d36d40
// Main::Run   main.cpp:10627
namespace f4m_140d36d50 {
class BSSystemMonitor { public: enum TIMER { T0 = 0 }; static void StartTimer(TIMER t); static void StopTimer(TIMER t); };
class BSShaderAccumulator { public: void ClearSunQueries(); };
class BSGeometryListCullingProcess : public BSShaderAccumulator { };
namespace DrawWorld { BSGeometryListCullingProcess* QGeometryListCullingProcess(); }
namespace TESAudio { void PauseUnpauseAllAudio(bool b, unsigned int n); }
class BSIdleInputWatcher { public: void ResetInputTime(); };
class TES { public: char unk00[0xc5]; bool bFlagA; bool bFlagB; };
class Main
{
public:
    char unk00[0x24];
    bool bQuit;
    bool bGameReset;
    char unk26[0x30 - 0x26];
    HWND hwnd;
    void Run_WindowsMessageLoop();
    void OnIdle();
    void PerformGameReset();
    static void Main_Run();
};
extern Main* appMain_f;
extern TES* tes_f;
extern void* spcameraPath_f;
extern bool DAT_14378e618;
extern bool Main_bGameDataLoaded;
extern BSIdleInputWatcher* DAT_145a59238;
// src: PC_PDB_2019 0x140d36d50
void Main::Main_Run()
{
    bool paused = false;
    do
    {
        BSSystemMonitor::StartTimer(BSSystemMonitor::T0);
        appMain_f->Run_WindowsMessageLoop();
        HWND hActive = appMain_f->hwnd;
        if (GetActiveWindow() != hActive
            && !(tes_f && (tes_f->bFlagA || tes_f->bFlagB))
            && !spcameraPath_f && !DAT_14378e618)
        {
            if (!paused)
            {
                paused = true;
                TESAudio::PauseUnpauseAllAudio(paused, 0);
                DrawWorld::QGeometryListCullingProcess()->ClearSunQueries();
            }
            Sleep(50);
        }
        else
        {
            if (paused)
            {
                paused = false;
                TESAudio::PauseUnpauseAllAudio(false, 0);
                DAT_145a59238->ResetInputTime();
            }
            appMain_f->OnIdle();
        }
        if (appMain_f->bQuit)
            break;
        if (appMain_f->bGameReset && Main_bGameDataLoaded)
            appMain_f->PerformGameReset();
        BSSystemMonitor::StopTimer(BSSystemMonitor::T0);
    } while (true);
}
}   // namespace f4m_140d36d50

// @f4 0x140d379d0
// Main::InitTES   main.cpp:3367
namespace f4m_140d379e0 {
struct AllocationContextScope_140d379e0 {
    int32_t saved;                       

    void Enter(int32_t context) { saved = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = saved; }
};

struct NodeProvider_140d379e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct ProviderList_140d379e0 {
    uint8_t unk00[0x128];                
    NodeProvider_140d379e0** entries;    
    uint16_t unk130;                     
    uint16_t count;                      
};

struct SkyState_140d379e0;
struct SceneNode_140d379e0;
struct GameWorld_140d379e0;
struct TreeManager_140d379e0;

extern "C" void MemoryManager_UpdateInitState(void* heap, int* state);
extern "C" void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

extern "C" SkyState_140d379e0* Sky_GetInstance();
extern "C" GameWorld_140d379e0* TES_ctor(GameWorld_140d379e0* self, const char* path,
                                    SceneNode_140d379e0* first, SceneNode_140d379e0* second,
                                    SkyState_140d379e0* sky, SceneNode_140d379e0* third);

extern "C" ProviderList_140d379e0* Main_pLandLOD;
extern "C" SceneNode_140d379e0* Main_pObjectLOD;
extern "C" SkyState_140d379e0* Main_pSky;
extern "C" SceneNode_140d379e0* Main_pWaterLOD;
extern "C" GameWorld_140d379e0* tes_f;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void TES_InitializeWater(GameWorld_140d379e0* self);
extern "C" void* BGSDecalManager_ctor(void* storage);
extern "C" void* BGSDismembermentManager_ctor(void* storage);
extern "C" void* BSTreeManager_ctor(void* storage);
extern "C" void BSTreeManager_SetCullingCamera(TreeManager_140d379e0* manager, void* camera);
extern "C" void BGSDynamicPersistenceManager_Create();
extern "C" void BGSLoadedReferenceCollection_Create();
extern "C" void* CombatManager_ctor(void* storage);
extern "C" void* BGSStoryManager_ctor(void* storage);
extern "C" void* BGSStoryTeller_ctor(void* storage);

extern "C" uint64_t DAT_145aa4738;
extern "C" void* DAT_145ac6100;
extern "C" uint8_t DAT_142d3bed8[];
extern "C" uint64_t DAT_1458d4660;
extern "C" uint8_t DAT_145aa8960;
extern "C" uint64_t DAT_1458d4bd0;
extern "C" uint8_t DAT_145aaac60;
extern "C" uint64_t DAT_1458d0890;
extern "C" uint8_t DAT_145ab3750;
extern "C" uint64_t DAT_1459d9dc8;
extern "C" uint8_t DAT_145ab3a50;
extern "C" uint64_t DAT_1458d32f8;
extern "C" uint8_t DAT_145ab35e0;
extern "C" uint64_t DAT_1458d0778;
extern "C" uint8_t DAT_145ab3640;

struct GatherData_140d379e0 {
    uint32_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint32_t unk18;                      
};

extern "C" void NiAVObject_Update(SceneNode_140d379e0* node, GatherData_140d379e0* data);

struct Entry_140d379e0 {
    uint64_t unk00;                      
    const char* name;                    
};

extern "C" Entry_140d379e0* DAT_14378e3b0;
extern "C" Entry_140d379e0* pAppClassName;
extern "C" void* DAT_1458cf080;
extern "C" void* pBaseESMName;

extern "C" void* TESDataHandler_GetListFile(void* manager, const char* name);
extern "C" void TESFile_SetChecked(void* item, bool flag);
extern "C" bool TESDataHandler_SortAndLoadPluginsFromPluginsFile(void* manager, int mode);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);

extern "C" void AppResourceLoaders_InitSDM();
extern "C" void Main_CreatePlayerCharacter();
extern "C" void TESDataHandler_CompileFiles(void* manager, int mode);
extern "C" void BSTextureStreamer_RefreshFromSources();
extern "C" void BSSystemUtility_QInstance();
extern "C" void MemoryManager_CleanCompactingStore(void* heap, int mode);
extern "C" void Main_InitPlayerCharacter();
extern "C" void HavokSystem_SetupEventSinks();
extern "C" void Workshop_InitSDM();
extern "C" void InteractionUtils_InitSDM();

extern "C" float DAT_142c54438;
extern "C" float DAT_145b5b6c8;
extern "C" uint32_t DAT_14378e948;

class NiNode;
class Main {
public:
    void InitTES(NiNode* pScene);   // src: PC_PDB_2019 0x140d379e0
};

void Main::InitTES(NiNode* pScene)
{
    AllocationContextScope_140d379e0 context;

    context.Enter(0x56);
    void* sky = Sky_GetInstance();
    ProviderList_140d379e0* list = Main_pLandLOD;
    SceneNode_140d379e0* scene = Main_pObjectLOD;
    Main_pSky = (SkyState_140d379e0*)sky;
    SceneNode_140d379e0* node = (SceneNode_140d379e0*)list;
    if (node) {
        NodeProvider_140d379e0* child = list->count > 0 ? list->entries[0] : 0;
        node = child ? (SceneNode_140d379e0*)child->unk20() : 0;
    }

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x138, 0, false);
    GameWorld_140d379e0* tes;
    if (memory != 0)
        tes = TES_ctor((GameWorld_140d379e0*)memory, "DATA\\", scene, node,
                            (SkyState_140d379e0*)Main_pSky, Main_pWaterLOD);
    else
        tes = 0;
    GameWorld_140d379e0* result = tes;
    tes_f = result;
    context.Leave();

    TES_InitializeWater(result);

    if (DAT_145aa4738 == 0) {
        DAT_145ac6100 = (void*)DAT_142d3bed8;
        DAT_145aa4738 = (uint64_t)&DAT_145ac6100;
    }

    context.Enter(0x5c);
    if (DAT_1458d4660 == 0)
        DAT_1458d4660 = (uint64_t)BGSDecalManager_ctor(&DAT_145aa8960);
    context.Leave();

    if (DAT_1458d4bd0 == 0)
        DAT_1458d4bd0 = (uint64_t)BGSDismembermentManager_ctor(&DAT_145aaac60);

    uint64_t trees = DAT_1458d0890;
    if (trees == 0) {
        trees = (uint64_t)BSTreeManager_ctor(&DAT_145ab3750);
        DAT_1458d0890 = trees;
    }
    BSTreeManager_SetCullingCamera((TreeManager_140d379e0*)trees, (void*)DAT_145aa4738);
    BGSDynamicPersistenceManager_Create();
    BGSLoadedReferenceCollection_Create();

    if (DAT_1459d9dc8 == 0)
        DAT_1459d9dc8 = (uint64_t)CombatManager_ctor(&DAT_145ab3a50);
    if (DAT_1458d32f8 == 0)
        DAT_1458d32f8 = (uint64_t)BGSStoryManager_ctor(&DAT_145ab35e0);
    if (DAT_1458d0778 == 0)
        DAT_1458d0778 = (uint64_t)BGSStoryTeller_ctor(&DAT_145ab3640);

    {
        context.Enter(0x68);
        GatherData_140d379e0 data;
        data.unk00 = 0;
        data.unk08 = 0;
        data.unk10 = 0;
        data.unk18 = 0;
        NiAVObject_Update(reinterpret_cast<SceneNode_140d379e0*>(pScene), &data);
        context.Leave();
    }

    bool found = false;
    Entry_140d379e0** it = &DAT_14378e3b0;
    do {
        Entry_140d379e0* entry = *it;
        if (entry->name != 0 && entry->name[0] != 0) {
            void* item = TESDataHandler_GetListFile(DAT_1458cf080, entry->name);
            if (item != 0) {
                TESFile_SetChecked(item, true);
                found = true;
            }
        }
        ++it;
    } while (it != &pAppClassName);
    if (!found && !TESDataHandler_SortAndLoadPluginsFromPluginsFile(DAT_1458cf080, 0)) {
        char buffer[0x104];
        BSsprintf(buffer, 0x104, "%s.ESM", pBaseESMName);
        void* item = TESDataHandler_GetListFile(DAT_1458cf080, buffer);
        if (item != 0)
            TESFile_SetChecked(item, true);
    }

    AppResourceLoaders_InitSDM();
    Main_CreatePlayerCharacter();
    TESDataHandler_CompileFiles(DAT_1458cf080, 0);
    BSTextureStreamer_RefreshFromSources();
    BSSystemUtility_QInstance();

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_CleanCompactingStore(&DAT_1438cc980, 0);
    Main_InitPlayerCharacter();
    HavokSystem_SetupEventSinks();

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_CleanCompactingStore(&DAT_1438cc980, 0);

    uint32_t value = DAT_14378e948;
    if ((uint32_t)(value - 1) <= 0xc6) {
        if (value)
            DAT_145b5b6c8 = DAT_142c54438 / (float)value;
        else
            *(uint32_t*)&DAT_145b5b6c8 = 0;
    }

    Workshop_InitSDM();
    return InteractionUtils_InitSDM();
}
}   // namespace f4m_140d379e0

// @f4 0x140d386f0
// Main::Swap   main.cpp:5726
namespace f4m_140d38700 {

struct FloatTriple_140d38700 {
    float x;             
    float y;             
    float z;             
};

struct BSScaleformRenderer {
    uint8_t unknown00[0x390];
    uint8_t initialized;
    void Initialize();
};

struct EngineGlobals_140d38700 {
    uint8_t unknown00[0x18];           
    BSScaleformRenderer* root;        
};

struct HighActorCuller {
    uint8_t unknown00[1];
    void Run(class NiCamera* camera);
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiCamera;

struct Manager_140d38700 {
    uint8_t unknown00[0x140]; 
    NiPointer<NiCamera> unk140;             
};

struct ProviderVtable_140d38700 {
    uint8_t unknown00[0x460];              
    void* (*unk460)(void* provider);       
};

struct Provider_140d38700 {
    ProviderVtable_140d38700* vtable;      
    uint8_t unknown08[0xc8];               
    FloatTriple_140d38700 color;           
};

extern EngineGlobals_140d38700* DAT_1458de410;
extern uint8_t BSGraphics_gRenderer;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1458d0880;
extern uint8_t BSGraphics_gRenderTargetManager;
extern void* DAT_1458d0ad8;
extern Provider_140d38700* pPlayer_f;
extern NiPointer<Manager_140d38700> Main_spWorldRoot;
extern void* DAT_1458ceb28;
extern FloatTriple_140d38700 NiPoint3_ZERO;
extern float NiTransform_PlayerAdjust;
extern float DAT_145c08e34;
extern float DAT_145c08e38;
extern bool DAT_14378ebd0;
extern uint32_t DAT_145aa4678;
extern HighActorCuller cullHA_f;
extern uint8_t Swap_16_destroy_cullHA;
extern void* DAT_1458d0898;
extern void* pMoviePlayer;
extern bool Main_bGameSystemsShouldUpdate;
extern bool bTakeScreenShots;
extern uint32_t iFrameNumber;
extern uint32_t DAT_14378eba0;
extern uint8_t iCameraPathTake;
extern const char* DAT_14378eb88;
extern uint32_t DAT_14378eb70;
extern float DAT_145b5b6c8;
extern float DAT_142c54438;
extern float DAT_142c48d60;
extern uint8_t DAT_14378eaf8;
extern uint8_t DAT_14378eae0;
extern uint8_t BSShaderAccumulator_bRunBoundingSphereOcclusion;
extern uint8_t BSShaderAccumulator_bResetBoundingSphereOcclusion;
extern uint8_t BSShaderAccumulator_bShowBoundingSpheres;

void BSGraphics_Renderer_Lock(void* renderer);
void BSGraphics_Renderer_Begin(void* renderer, uint32_t mode);
void BSGraphics_Renderer_Unlock(void* renderer);
void BSFaceGenManager_UpdatePendingCustomizationTextures(void* manager);
void BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
void BSGraphics_Renderer_ResetState(void* renderer);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* targets, int target, int index, int mode);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* targets, int target, int index, int depth, bool flag);
bool MenuControls_IsScreenshotQueued(void* manager);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);

void ScrapHeap_SetKeepPages(void* scrapHeap);
void HUDMenuUtils_CacheWorldToScreenMatrix(NiCamera* context);
bool PlayerCamera_QCameraEquals(void* manager, int mode);
void HighActorCuller_ctor(void* target);
void atexit_f(void* target);
class Main {
public:
    void Swap();
    void DrawWorld_And_UI(bool abBackground);
protected:
    void DrawWorld_PreRender(int aiMode);
};
void BSGraphics_Renderer_SetClearColor(void* renderer, float first, float second, float third, float fourth);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(void* targets);
void BSGraphics_Renderer_Flush(void* renderer);
void UI_BeginRender(void* object);
void MoviePlayer_Update(void* object);
void Interface3D_Renderer_RenderPostAA(uint32_t mode);
void UI_ScreenSpace_RenderMenus(void* object);
void UI_EndRender(void* object);
void ImageSpaceManager_Copy(uint32_t mode, uint32_t value);
void ScreenShot_TakeScreenShot(uint32_t mode, uint32_t index, uint32_t value);
bool MenuControls_IsMultiScreenshotQueued(void* manager);
void SettingHandlerMap_SettingUpdated(void* path);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSThreadStagesManager_SetThreadStage(uint32_t stage);
void BSSceneGraph_SetCameraScene(Manager_140d38700* manager);
void BSGraphics_Renderer_End(void* renderer);

// src: PC_PDB_2019 0x140d38700
void Main::Swap()
{
    if (!DAT_1458de410->root->initialized)
        DAT_1458de410->root->Initialize();

    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Begin(&BSGraphics_gRenderer, 0);
    if (DAT_1458d0880)
    {
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        BSFaceGenManager_UpdatePendingCustomizationTextures(DAT_1458d0880);
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    }
    BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
    BSGraphics_Renderer_ResetState(&BSGraphics_gRenderer);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);
    uint32_t surface = 0;
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, surface + 3, surface, false);

    bool queued = MenuControls_IsScreenshotQueued(DAT_1458d0ad8);
    if (Main_bGameSystemsShouldUpdate && pPlayer_f && pPlayer_f->vtable->unk460(pPlayer_f) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_SetKeepPages(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->GetThreadScrapHeap());
        HUDMenuUtils_CacheWorldToScreenMatrix(Main_spWorldRoot->unk140);
        FloatTriple_140d38700* tint = PlayerCamera_QCameraEquals(DAT_1458ceb28, 0) ? &pPlayer_f->color : &NiPoint3_ZERO;
        NiTransform_PlayerAdjust = tint->x;
        DAT_145c08e34 = tint->y;
        DAT_145c08e38 = tint->z;
        if (DAT_14378ebd0)
        {
            if (!(DAT_145aa4678 & 1))
            {
                DAT_145aa4678 |= 1;
                HighActorCuller_ctor(&cullHA_f);
                atexit_f(&Swap_16_destroy_cullHA);
            }
            NiCamera* camera = Main_spWorldRoot->unk140;
            // Q14: the null-or-camera select gives the camera load a second use, which keeps the
            // scene graph pointer in its own register.
            cullHA_f.Run(camera ? camera : 0);
        }
        BSShaderAccumulator_bRunBoundingSphereOcclusion = DAT_14378eaf8;
        BSShaderAccumulator_bResetBoundingSphereOcclusion = 1;
        BSShaderAccumulator_bShowBoundingSpheres = DAT_14378eae0;
        DrawWorld_PreRender(0);
        DrawWorld_And_UI(false);
    }
    else
    {
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        BSThreadStagesManager_SetThreadStage(3);
        BSThreadStagesManager_SetThreadStage(4);
        BSThreadStagesManager_SetThreadStage(5);
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, DAT_142c48d60);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0, 0);
        BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
        BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
        UI_BeginRender(DAT_1458d0898);
        MoviePlayer_Update(pMoviePlayer);
        Interface3D_Renderer_RenderPostAA(0);
        UI_ScreenSpace_RenderMenus(DAT_1458d0898);
        UI_EndRender(DAT_1458d0898);
    }

    if (queued)
    {
        ImageSpaceManager_Copy(0, 0x3f);
        uint32_t mode = 3;
        ScreenShot_TakeScreenShot(0, mode, mode + 0x3c);
    }
    else if (MenuControls_IsMultiScreenshotQueued(DAT_1458d0ad8))
    {
        char path[0x104];
        bTakeScreenShots = !bTakeScreenShots;
        if (bTakeScreenShots)
        {
            ++DAT_14378eba0;
            iFrameNumber = 0;
            SettingHandlerMap_SettingUpdated(&iCameraPathTake);
            FormatTextBuffer(path, sizeof(path), "%s%03d", DAT_14378eb88, DAT_14378eba0);
            CreateDirectoryA(path, 0);
            uint32_t interval = DAT_14378eb70;
            if (interval != 0)
                DAT_145b5b6c8 = DAT_142c54438 / static_cast<float>(interval);
            else
                DAT_145b5b6c8 = 0.0f;
        }
        else
        {
            DAT_145b5b6c8 = 0.0f;
        }
    }

    BSThreadStagesManager_SetThreadStage(6);
    BSSceneGraph_SetCameraScene(Main_spWorldRoot);
    BSGraphics_Renderer_End(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    BSThreadStagesManager_SetThreadStage(7);
}
}   // namespace f4m_140d38700

// @f4 0x140d38e50
// Main::OnIdle   main.cpp:3786
namespace f4m_140d38e60 {
// Main per-frame update: pauses or runs the world depending on open menus,
// then ticks input, the player, sky, audio, UI, jobs and the renderer.

extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);

extern __declspec(thread) uint32_t etMemContextS;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = old; }
    uint32_t old;
};

class ScrapHeap;
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
void ScrapHeap_SetKeepPages(ScrapHeap* heap);
void ScrapHeap_ClearKeepPages(ScrapHeap* heap);

static inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct UI
{
    bool UI_GetMenuOpen(void* menuName);
    uint8_t  unk000[0x1e0];
    uint32_t menuMode;           // +0x1e0
};
extern UI* DAT_1458d0898;

struct Main
{
    void OnIdle();
    uint8_t unk00[0x2a];
    bool    bFreezeTime;              // +0x2a
    bool    bFreezeNextFrame;        // +0x2b
    uint8_t unk2c[0x1a4];
    bool    bInMenuMode;          // +0x1d0
    bool    bInDialog;              // +0x1d1
};
extern Main* appMain_f;

struct Cell
{
    uint8_t  unk00[0x14];
    uint32_t formID;             // +0x14
    uint8_t  unk18[0x28];
    uint8_t  cellFlags;          // +0x40
};

struct Player
{
    void**  vtbl;
    uint8_t unk08[0xb0];
    Cell*   parentCell;          // +0xb8
    uint8_t unkC0[0x10];
    float   position[3];         // +0xd0
};
extern Player* pPlayer_f;
extern Cell* plastchecked;

struct RenderCamera
{
    uint8_t  unk00[0x184];
    uint32_t viewport[4];        // +0x184
};
struct WorldRoot
{
    void**        vtbl;
    uint8_t       unk08[0x138];
    RenderCamera* camera;        // +0x140
};
extern WorldRoot* Main_spWorldRoot;

struct IOManager
{

    uint8_t unk00[0x1430];
    volatile long queuedTaskCount;             // +0x1430
};
extern IOManager* pIOManager;

struct TES
{
    uint8_t unk00[0x58];
    void*   unk58;               // +0x58
};
extern TES* tes_f;

struct VATS
{
    uint8_t unk00[0x40];
    int     mode;               // +0x40
};
extern VATS* DAT_1458e2a30;

struct PipboyCompanionService
{
    uint8_t  unk00[0x1ac];
    uint32_t unk1ac;             // +0x1ac
};
extern PipboyCompanionService* DAT_145a5fe10;

extern float DAT_145b5b6d0;
extern float DAT_145b5b6d4;
extern void* DAT_145b5b6d8;
extern void* Main_pObjectLOD;
extern void* DAT_145aa4708;
extern void* DAT_145a6bda0;
extern void* DAT_1458ceb28;
extern bool  Main_bGameDataLoaded;
extern bool  Main_bGameSystemsShouldUpdate;
extern void* DAT_1458d0aa8;
extern bool  bwaitingonfreezeframe;
extern bool  DAT_145aa4267;
extern bool  LoadingMenu_bSetToSpinnerOnly_S;
extern bool  DAT_145aa42ac;
extern void* DAT_1458d0888;
extern void* pSaveLoadManager;
extern bool  DAT_14378e660;
extern uint32_t DAT_146721cc4;
extern void* DAT_1458d0ac0;
extern void* DAT_1459da120;
extern float AITimer_fTimer;
extern float AITimer_fLastTime;
extern uint32_t Main_iFrameCounter;
extern uint32_t iHeadTrackingActorUpdateCount;
extern uint32_t BSFadeNode_iFadeCounter;
extern void* DAT_1458d0778;
extern void* DAT_1458d3308;
extern void* DAT_1459d9dc8;
extern void* DAT_145a5f668;
extern void* DAT_145a62f40;
extern void* DAT_1459da218;
extern void* DAT_145a5fa60;
extern void* DAT_145a59238;
extern void* DAT_1458cee98;
extern bool  DAT_146541f94;
extern void* DAT_1458d4660;
extern uint32_t BSShaderManager_kFramebufferViewport;
extern uint32_t DAT_1438c50fc;
extern uint32_t DAT_1438c5100;
extern uint32_t DAT_1438c5104;
extern void* DAT_1458cf080;
extern void* DAT_145a679f0;
extern float DAT_14378edc8;
extern float DAT_14378e528;
extern void* DAT_1458d0ad8;
extern void* DAT_145a67210;
extern void* DAT_1459d9dd0;
extern float DAT_14378e5e8;
extern float DAT_14378e5d0;
extern void* TaskQueueInterface_pInstance;
extern void* BSLightingShader_pInstance;

void Main_OnIdle_UpdateTimer(Main* main);
void NVFlex_BeginFrame(float delta);
void BSResourceReloadManager_Update(void* a, void* b);
void BSThreadStagesManager_Reset(void* a);
void Main_StartOfFrameUpdate(Main* main);
bool PlayerCamera_QCameraEquals(void* a, int b);
void Main_OnIdle_UpdatePlayer(Main* main);
bool PositionPlayerJob_Run();
void JobListManager_Reset();
void BSPrecomputedVisibility_MultiCellVisibilityData_Update(void* a, bool b);
void BSPrecomputedVisibility_MultiCellVisibilityData_TrySwapTomes(void* a);
bool Actor_IsOnFlyingMount(Player* player);
void TES_ShowLoadingMenu(TES* tes, int a, bool b, bool c);
void IOManager_LoadQueuedPriority(IOManager* a, int b);
void TES_HideLoadingMenu(TES* tes, int a, int b, float c, bool d);
bool TESObjectCELL_HasLoadedCombinedObjects(Cell* cell);
bool BSPreCulledObjects_QTempDisabled();
bool BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(void* a, uint32_t id);
void BGSDynamicPersistenceManager_DemoteQueuedActors(void* a);
void BGSSaveLoadManager_UpdateQueuedTasks(void* a);
void Main_UpdateComplexCount();
void PlayerCharacter_UpdateMainThread(Player* player);
void* InterfaceStrings_QMapMenu();
void* InterfaceStrings_QLockpickingMenu();
void* InterfaceStrings_QRaceSexMenu();
void* InterfaceStrings_QStatsMenu();
void* InterfaceStrings_QMainMenu();
void* InterfaceStrings_QLoadingMenu();
void* InterfaceStrings_QDialogueMenu();
void AppResourceCaching_Resume();
void AppResourceCaching_Pause();
void Calendar_Update(void* a, float delta);
void BGSImpactManager_CleanCollisionSoundHistory(void* a, void* b);
void JobListManager_StartThreads();
bool BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched(void* a);
void Main_LaunchVisibilityQueries(Main* main);
void Main_OnIdle_UpdateImageSpace(Main* main, bool running);
void BSShaderManager_UpdateTimers(bool menuMode);
void* BSTSingletonImplicit_QInstance_2();
void BGSStoryEventManager_ProcessEvents(void* a);
void BGSStoryTeller_FindQuestsForEventsAndUpdate(void* a, int b);
void GameVM_Update(void* a, float b);
void GameVM_UpdateTasklets(void* a, float b);
void CombatManager_UpdateMainThread(void* a, bool b);
void Actor_UpdateMagic(Player* player, float b);
void Main_OnIdle_UpdateIOManager(Main* main);
void BSInputDeviceManager_PollInputDevices(void* a, float b);
void Console_ProcessHotkeyManagerInput();
void GameUIModel_OnIdle_PollControls(void* a);
void BSInputEventQueue_StartInputProcessing(void* a, void* b);
void GameUIModel_UpdateDataModels(void* a);
void Main_OnIdle_ScaleLOD(Main* main);
void ScreenSplatter_Update();
void ProcessLists_UpdateInterfaceTempEffects(void* a, float delta);
void DeferredDeleter_Update();
void NiObjectGarbage_Update();
void SendHUDMessage_ShowHUDMessage(const char* text, int a, bool b, bool c);
bool UpdateCurrentGridCell_PlayerOnFlyingMount();
void TES_UpdateCurrentGridCell(TES* tes, float* pos, bool a, int b);
void BSThreadStagesManager_SetThreadStage(int a);
void BGSDecalManager_UpdateDecals(void* a);
float PlayerCamera_GetAdjustedWorldFOV(void* a);
void BSShaderUtil_SetCameraFOV(WorldRoot* root, float a, int b, int c, bool d);
void BSShaderManager_SetFOV(float a);
bool JobListManager_CheckState(int a);
bool Workshop_QEnabled();
void BSThreadStagesManager_WaitOnThreadStage(int a, int b);
void Main_OnIdle_MultiBoundCulling(Main* main);
void BSPlatform_BSBethesdaPlatform_Update(void* a);
void Main_OnIdle_UpdateHighActorsArraySorted(Main* main, float a);
void Main_Swap(Main* main);
void JobListManager_WaitForThreads();
void PipboyManager_Update(void* a);
void PipboyCompanionService_Update();
void UI_ProcessMessages(UI* ui);
void UI_AdvanceMenus(UI* ui);
void PipboyCompanionService_SendDataUpdate(PipboyCompanionService* a);
void Console_ExecuteQueuedCommand();
void Main_OnIdle_UpdateVegetationCollisions(Main* main);
void NVFlex_EndFrame();
void EyeTrackingService_UpdateEyeTracking(float delta);
void PendingHeadTrackQueue_Update(float delta);
void NonMorphFaceManagement_Update(float delta);
void BSMusicManager_Update();
void TESAudio_DoUpdates();
bool Actor_IsPowerAttacking(Player* player);
void BGSAudioMonitors_Update(float a);
void Main_OnIdle_UpdatePathingAndNavMesh(Main* main, int a);
void GameVM_DispatchPostRenderCalls(void* a, float b);
void Script_RunDelayedScriptActionsOnReferences();
void TaskQueueInterface_ProcessQueues(void* a, float b, int c);
void BSFaceGenNiNode_UpdateAllChildrenMorphData(void* a, bool b);
void Script_ClearOptimizations();
void ScriptLocals_ClearOptimizations();
void bhkVisualDebugger_Step() throw();
void BSLightingShader_IncrementFrameID(void* a);

// src: PC_PDB_2019 0x140d38e60
void Main::OnIdle()
{
    UI* ui;

    bInMenuMode = DAT_1458d0898->menuMode > 0;
    bool running = !bInMenuMode && !bFreezeTime;
    if (bInMenuMode)
        Main_OnIdle_UpdateTimer(this);

    if ((!bInMenuMode || bInDialog) && !bFreezeTime)
        NVFlex_BeginFrame(DAT_145b5b6d0);

    BSResourceReloadManager_Update(DAT_145aa4708, Main_pObjectLOD);
    BSThreadStagesManager_Reset(DAT_145a6bda0);

    if ((GetAsyncKeyState(9) & 0x8000) && (GetAsyncKeyState(0x12) & 0x8000))
        return;

    if (bInMenuMode)
        Main_StartOfFrameUpdate(this);
    if (!bInMenuMode && bFreezeTime && PlayerCamera_QCameraEquals(DAT_1458ceb28, 3))
        Main_OnIdle_UpdatePlayer(this);

    if (Main_bGameDataLoaded)
    {
        if (PositionPlayerJob_Run())
        {
            JobListManager_Reset();
            BSPrecomputedVisibility_MultiCellVisibilityData_Update(DAT_1458d0aa8, true);
            BSPrecomputedVisibility_MultiCellVisibilityData_TrySwapTomes(DAT_1458d0aa8);
        }
        else if (!Actor_IsOnFlyingMount(pPlayer_f))
        {
            if (bwaitingonfreezeframe)
            {
                if (DAT_145aa4267)
                {
                    LoadingMenu_bSetToSpinnerOnly_S = true;
                    TES_ShowLoadingMenu(tes_f, 0, true, true);
                    IOManager_LoadQueuedPriority(pIOManager, 4);
                    TES_HideLoadingMenu(tes_f, 0, 0, -1.0f, true);
                    bwaitingonfreezeframe = false;
                    DAT_145aa42ac = false;
                }
            }
            else
            {
                Cell* cell = pPlayer_f->parentCell;
                if (cell && cell != plastchecked && !(cell->cellFlags & 1))
                {
                    if (!TESObjectCELL_HasLoadedCombinedObjects(cell) || (!BSPreCulledObjects_QTempDisabled() && !BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(DAT_1458d0aa8, cell->formID)))
                    {
                        bwaitingonfreezeframe = true;
                        DAT_145aa42ac = true;
                    }
                    plastchecked = cell;
                }
            }
        }
        BGSDynamicPersistenceManager_DemoteQueuedActors(DAT_1458d0888);
        BGSSaveLoadManager_UpdateQueuedTasks(pSaveLoadManager);
        Main_UpdateComplexCount();
        PlayerCharacter_UpdateMainThread(pPlayer_f);
    }

    if (DAT_14378e660)
    {
        if (!bInMenuMode
            || (!(ui = DAT_1458d0898, ui->UI_GetMenuOpen(InterfaceStrings_QMapMenu()))
             && !(ui = DAT_1458d0898, ui->UI_GetMenuOpen(InterfaceStrings_QLockpickingMenu()))
             && !(ui = DAT_1458d0898, ui->UI_GetMenuOpen(InterfaceStrings_QRaceSexMenu()))
             && !(ui = DAT_1458d0898, ui->UI_GetMenuOpen(InterfaceStrings_QStatsMenu()))
             && !(ui = DAT_1458d0898, ui->UI_GetMenuOpen(InterfaceStrings_QMainMenu()))
             && !(ui = DAT_1458d0898, ui->UI_GetMenuOpen(InterfaceStrings_QLoadingMenu()))))
        {
            long queuedTasks = pIOManager->queuedTaskCount;
            if (queuedTasks == 0)
            {
                if (bInMenuMode)
                    AppResourceCaching_Resume();
                else if (tes_f->unk58
                         && !(ui = DAT_1458d0898, ui->UI_GetMenuOpen(InterfaceStrings_QDialogueMenu())))
                    AppResourceCaching_Resume();
                else
                    AppResourceCaching_Pause();
            }
            else
                AppResourceCaching_Pause();
        }
    }

    if (running)
        DAT_146721cc4 ^= 1;

    if (!bInMenuMode && !bFreezeTime)
    {
        ((void (*)(WorldRoot*, float))Main_spWorldRoot->vtbl[69])(Main_spWorldRoot, DAT_145b5b6d0);
        Calendar_Update(DAT_1458d0ac0, DAT_145b5b6d0);
        BGSImpactManager_CleanCollisionSoundHistory(DAT_1459da120, DAT_145b5b6d8);
    }

    if (running)
    {
        AITimer_fLastTime = AITimer_fTimer;
        AITimer_fTimer = AITimer_fTimer + DAT_145b5b6d0;
        JobListManager_StartThreads();
    }

    if (Main_bGameSystemsShouldUpdate)
    {
        if (!BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched(DAT_1458d0aa8))
            Main_LaunchVisibilityQueries(this);
        ui = DAT_1458d0898;
        if (!ui->UI_GetMenuOpen(InterfaceStrings_QMapMenu()))
            Main_OnIdle_UpdateImageSpace(this, !bInMenuMode && !bFreezeTime);
    }

    ++Main_iFrameCounter;
    iHeadTrackingActorUpdateCount = 0;
    if (!bInMenuMode)
        ++BSFadeNode_iFadeCounter;
    BSShaderManager_UpdateTimers(bInMenuMode);

    if (!running)
    {
        if (Main_bGameSystemsShouldUpdate)
        {
            BGSStoryEventManager_ProcessEvents(BSTSingletonImplicit_QInstance_2());
            BGSStoryTeller_FindQuestsForEventsAndUpdate(DAT_1458d0778, 0);
            GameVM_Update(DAT_1458d3308, 0.0f);
            GameVM_UpdateTasklets(DAT_1458d3308, 0.0f);
            CombatManager_UpdateMainThread(DAT_1459d9dc8, true);
            Actor_UpdateMagic(pPlayer_f, 0.0f);
            Main_OnIdle_UpdateIOManager(this);
        }
        BSInputDeviceManager_PollInputDevices(DAT_145a5f668, DAT_145b5b6d4);
        Console_ProcessHotkeyManagerInput();
        GameUIModel_OnIdle_PollControls(DAT_145a62f40);
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_1459da218);
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_145a59238);
        GameUIModel_UpdateDataModels(DAT_145a62f40);
    }

    if (Main_bGameSystemsShouldUpdate)
        Main_OnIdle_ScaleLOD(this);
    if (!bInMenuMode && !bFreezeTime)
        ScreenSplatter_Update();
    ProcessLists_UpdateInterfaceTempEffects(DAT_1458cee98, DAT_145b5b6d0);
    if (bInMenuMode)
    {
        DeferredDeleter_Update();
        NiObjectGarbage_Update();
    }
    if (DAT_146541f94)
    {
        DAT_146541f94 = false;
        SendHUDMessage_ShowHUDMessage("Hitched from shader compile", 0, true, true);
    }
    if (!bInMenuMode && !bFreezeTime && !UpdateCurrentGridCell_PlayerOnFlyingMount())
        TES_UpdateCurrentGridCell(tes_f, pPlayer_f->position, true, 0);

    BSThreadStagesManager_SetThreadStage(0);
    BSThreadStagesManager_SetThreadStage(1);
    if (DAT_1458d4660)
        BGSDecalManager_UpdateDecals(DAT_1458d4660);
    BSThreadStagesManager_SetThreadStage(2);

    RenderCamera* camera = Main_spWorldRoot->camera;
    camera->viewport[0] = BSShaderManager_kFramebufferViewport;
    camera->viewport[1] = DAT_1438c50fc;
    camera->viewport[2] = DAT_1438c5100;
    camera->viewport[3] = DAT_1438c5104;

    if (Main_bGameSystemsShouldUpdate)
    {
        float scale = PlayerCamera_GetAdjustedWorldFOV(DAT_1458ceb28);
        if (DAT_1458e2a30->mode != 1)
        {
            BSShaderUtil_SetCameraFOV(Main_spWorldRoot, scale, 0, 0, true);
            BSShaderManager_SetFOV(scale);
        }
    }

    if (JobListManager_CheckState(1))
    {
        if (Workshop_QEnabled())
            BSThreadStagesManager_WaitOnThreadStage(0, 3);
        BSThreadStagesManager_WaitOnThreadStage(0, 0);
    }

    Main_OnIdle_MultiBoundCulling(this);
    if (DAT_1458cf080)
        BSPlatform_BSBethesdaPlatform_Update(DAT_145a679f0);

    Main_OnIdle_UpdateHighActorsArraySorted(this, DAT_14378edc8 > DAT_14378e528 ? DAT_14378edc8 : DAT_14378e528);
    Main_Swap(this);

    bool busy = JobListManager_CheckState(0);
    JobListManager_WaitForThreads();
    ScrapHeap_SetKeepPages(GetMemoryManager()->GetThreadScrapHeap());

    if (!busy)
    {
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_1458d0ad8);
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_145a67210);
        BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_1458d0898);
        PipboyManager_Update(DAT_1459d9dd0);
        PipboyCompanionService_Update();
        UI_ProcessMessages(DAT_1458d0898);
        UI_AdvanceMenus(DAT_1458d0898);
    }

    if (DAT_145a5fe10)
    {
        PipboyCompanionService_SendDataUpdate(DAT_145a5fe10);
        DAT_145a5fe10->unk1ac = 0;
    }

    if (appMain_f->bFreezeNextFrame)
    {
        appMain_f->bFreezeNextFrame = false;
        appMain_f->bFreezeTime = true;
    }

    Console_ExecuteQueuedCommand();
    Main_OnIdle_UpdateVegetationCollisions(this);

    if ((!bInMenuMode || bInDialog) && !bFreezeTime)
        NVFlex_EndFrame();

    if (!running)
    {
        if (!bInMenuMode && !bFreezeTime)
        {
            float delta = DAT_145b5b6d0;
            EyeTrackingService_UpdateEyeTracking(delta);
            PendingHeadTrackQueue_Update(delta);
            NonMorphFaceManagement_Update(delta);
        }
        BSMusicManager_Update();
        TESAudio_DoUpdates();
        BGSAudioMonitors_Update((pPlayer_f && Actor_IsPowerAttacking(pPlayer_f)) ? DAT_14378e5e8 : 0.0f);
        if (Main_bGameSystemsShouldUpdate)
        {
            Main_OnIdle_UpdatePathingAndNavMesh(this, 0);
            GameVM_DispatchPostRenderCalls(DAT_1458d3308, 0.0f);
        }
        Script_RunDelayedScriptActionsOnReferences();
        TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, DAT_14378e5d0 * 0.5f, 8);
        ui = DAT_1458d0898;
        if (ui->UI_GetMenuOpen(InterfaceStrings_QRaceSexMenu()))
            BSFaceGenNiNode_UpdateAllChildrenMorphData(((void* (*)(Player*))pPlayer_f->vtbl[129])(pPlayer_f), true);
    }

    ScrapHeap_ClearKeepPages(GetMemoryManager()->GetThreadScrapHeap());
    Script_ClearOptimizations();
    ScriptLocals_ClearOptimizations();

    if (!bFreezeTime)
    {
        ContextScope scope(7);
        bhkVisualDebugger_Step();
    }

    BSLightingShader_IncrementFrameID(BSLightingShader_pInstance);
}
}   // namespace f4m_140d38e60

// @f4 0x140d397d0
// Main::OnIdle_UpdateIOManager   main.cpp:4407
namespace f4m_140d397e0 {
extern "C" void CompactingStore_BatchDeallocateOperation_ctor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_BeginBatchDeallocateCompactable(void* self, void* arg);
extern "C" void IOManager_UpdateQueue(void* self);
extern "C" void CompactingStore_BatchDeallocateOperation_dtor(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* pIOManager;

extern "C" void Main_OnIdle_UpdateIOManager()
{
    __declspec(align(128)) uint8_t buffer[0x80];
    CompactingStore_BatchDeallocateOperation_ctor(buffer);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_BeginBatchDeallocateCompactable(&DAT_1438cc980, buffer);
    IOManager_UpdateQueue(pIOManager);
    CompactingStore_BatchDeallocateOperation_dtor(buffer);
}
}   // namespace f4m_140d397e0

// @f4 0x140d39c60
// Main::OnIdle_UpdateTimer   main.cpp:4762
namespace f4m_140d39c70 {
struct TimerState;

extern uint8_t DAT_14378e960;
extern uint8_t DAT_145b5b6fc;
extern uint64_t appTimer;
extern uint64_t BSTimer_uiFrequency;
extern float DAT_14378f0e0;
extern float bhkWorld_fTauRatio;
extern uint8_t* DAT_1458e2a30;
extern float DAT_145b5b6d0;
extern uint32_t Main_iSceneIsComplex;
extern uint8_t Main_bGameSystemsShouldUpdate;
extern float Main_fFrameAnimTime;
extern void* DAT_1458d3308;

void BSTimer_UpdateGlobalTimeMultiplier();
uint64_t BSTimer_GetHighPrecisionTime(void*);
void BSTimer_Update(void*, uint64_t);
void bhkWorld_SetDeltaTime(float, uint8_t, uint8_t);
void GameVM_UpdateTime(void*);

void Main_OnIdle_UpdateTimer(TimerState* timerState)
{
    uint8_t* state = (uint8_t*)timerState;
    DAT_145b5b6fc = DAT_14378e960;

    if (state[0x1D0] == 0) {
        BSTimer_UpdateGlobalTimeMultiplier();
    }

    uint64_t now = BSTimer_GetHighPrecisionTime(&appTimer);
    uint64_t elapsed = (now - appTimer) * 1000;
    BSTimer_Update(&appTimer, elapsed / BSTimer_uiFrequency);

    bhkWorld_fTauRatio = DAT_14378f0e0;

    if (state[0x1D0] == 0) {
        uint8_t* timerObject = DAT_1458e2a30;
        float delta = DAT_145b5b6d0;
        uint8_t isMode1 = (*(uint32_t*)(timerObject + 0x40) == 1);
        uint8_t isFlagSet = (Main_iSceneIsComplex != 0);
        bhkWorld_SetDeltaTime(delta, isFlagSet, isMode1);
    }

    float outDelta;
    if (state[0x1D0] != 0) {
        outDelta = 0.0f;
    } else {
        outDelta = DAT_145b5b6d0;
    }

    Main_fFrameAnimTime = outDelta;
    if (Main_bGameSystemsShouldUpdate != 0) {
        GameVM_UpdateTime(DAT_1458d3308);
    }
}
}   // namespace f4m_140d39c70

// @f4 0x140d39e30
// Main::OnIdle_UpdatePlayer   main.cpp:4948
namespace f4m_140d39e40 {
class AIProcess;
class Actor;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class VATS;
struct PlayerUpdateEvent {};

struct PlayerVTable {
    void *pad0[0x460 / 8];
    void *(*Get3D)(PlayerCharacter *);
    void *pad1[(0x4f8 - 0x468) / 8];
    void (*UpdateAnimation)(PlayerCharacter *, float);
    void *pad2[(0x600 - 0x500) / 8];
    bool (*IsDead)(PlayerCharacter *, bool);
    void *pad3[(0x678 - 0x608) / 8];
    void (*UpdateCamera)(PlayerCharacter *, float);
};

class PlayerCharacter {
public:
    PlayerVTable *vtable;
    char pad[0x130 - 8];
    unsigned int uiActorStateFlags;
    char pad2[0x300 - 0x134];
    AIProcess *pCurrentProcess;
    unsigned int GetLifeState() const { return (uiActorStateFlags >> 17) & 0xf; }
};

extern float VATS_GetUpdateMult(VATS const *self, TESObjectREFR const *apUpdatingRef) throw();
extern void Actor_UpdateMovement(PlayerCharacter *self, float afTimeDelta) throw();
extern void Actor_UpdatePickNodes(PlayerCharacter *self) throw();
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self) throw();
extern void Actor_UpdateMagic(PlayerCharacter *self, float afDelta) throw();
extern void PlayerCharacter_ProcessSpellExpiredFeedback() throw();
extern void PlayerCharacter_UpdateScenegraph(PlayerCharacter *self) throw();
extern void AIProcess_ResolveEquipmentQueue(AIProcess *self, PlayerCharacter *apActor) throw();
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState) throw();
extern void PlayerCharacter_UpdateFreeCamera(PlayerCharacter *self, float afDelta, bool abFreezeTime) throw();
extern float VATS_GetPlayerUpdateMult(VATS const *self) throw();
extern void PlayerCharacter_Update3rdPSceneGraph(PlayerCharacter *self) throw();
extern void BSTEventSource_Notify_2(void *self, PlayerUpdateEvent const &arEvent) throw();
extern char *BSTGlobalEvent_EventSource_ctor(void *self, void *apKillSDMEventSource) throw();

extern PlayerCharacter *pPlayer_f;
extern VATS *DAT_1458e2a30;
extern PlayerCamera *DAT_1458ceb28;
extern float DAT_145b5b6d0;
extern char *DAT_145a697b0;
extern char DAT_145a697c0[];
extern char *DAT_1458cec18;

static inline char *GetPlayerUpdateEventSource() {
    if (!DAT_145a697b0)
        DAT_145a697b0 = BSTGlobalEvent_EventSource_ctor(DAT_145a697c0, DAT_1458cec18 + 16);
    return DAT_145a697b0;
}

class Main {
public:
    void *vtable;
    char pad[0x2a - 8];
    bool bFreezeTime;
    char pad2[0x1d0 - 0x2b];
    bool bInMenuMode;
    void OnIdle_UpdatePlayer();
};

// src: PC_PDB_2019 0x140d39e40
void Main::OnIdle_UpdatePlayer() {
    if (!bInMenuMode && !bFreezeTime) {
        float fDelta = DAT_145b5b6d0;
        float fUpdateDelta = VATS_GetUpdateMult(DAT_1458e2a30, (TESObjectREFR *)pPlayer_f) * fDelta;
        Actor_UpdateMovement(pPlayer_f, fUpdateDelta);
        Actor_UpdatePickNodes(pPlayer_f);
        pPlayer_f->vtable->UpdateAnimation(pPlayer_f, fUpdateDelta);
        if (!pPlayer_f->vtable->IsDead(pPlayer_f, false) && pPlayer_f->GetLifeState() != 1 &&
            !PlayerCharacter_IsSleepingorResting(pPlayer_f)) {
            Actor_UpdateMagic(pPlayer_f, 0.0f);
            PlayerCharacter_ProcessSpellExpiredFeedback();
        }
        PlayerCharacter_UpdateScenegraph(pPlayer_f);
        AIProcess_ResolveEquipmentQueue(pPlayer_f->pCurrentProcess, pPlayer_f);
    }
    if (PlayerCamera_QCameraEquals(DAT_1458ceb28, 3)) {
        if (pPlayer_f->vtable->Get3D(pPlayer_f))
            PlayerCharacter_UpdateFreeCamera(pPlayer_f, DAT_145b5b6d0, bFreezeTime);
    } else if (!bInMenuMode) {
        if (pPlayer_f->vtable->Get3D(pPlayer_f) && !bFreezeTime) {
            PlayerCharacter *pPlayer = pPlayer_f;
            float fDelta = DAT_145b5b6d0;
            pPlayer->vtable->UpdateCamera(pPlayer, VATS_GetPlayerUpdateMult(DAT_1458e2a30) * fDelta);
        }
        PlayerCharacter_Update3rdPSceneGraph(pPlayer_f);
    }
    BSTEventSource_Notify_2(GetPlayerUpdateEventSource() + 16, PlayerUpdateEvent());
}
}   // namespace f4m_140d39e40

// @f4 0x140d3a320
// Main::OnIdle_UpdateImageSpace   main.cpp:5434
namespace f4m_140d3a330 {
// Ref-counted pointer to a scene object (Gamebryo NiPointer).
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    typedef T* pointer;
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// An image space modifier instance that is alive in the modifier list.
class ImageSpaceModifierInstance : public NiRefObject {
public:
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual bool IsExpired();
    virtual void Apply();

    void UpdateAge();
    bool GetFlag4() const { return ((m_uiFlags >> 4) & 1) != 0; }

    unsigned int m_unk0c;
    float m_fStrength;
    void* m_pTarget;
    float m_fAge;
    unsigned int m_uiFlags;
};

class ImageSpaceModifierInstanceForm {
public:
    static void UpdateCrossFade();
};

class ImageSpaceManager {
public:
    void ResetToBaseData();

    char pad00[0x1a8];
    float fMotionBlurIntensity;
    float fMotionBlurMaxBlur;
};

class ImageSpaceHolder {
public:
    char pad00[0x140];
    void* pBaseData;
};

class ImageSpaceModifierList {
public:
    char pad00[0xa0];
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > lInstances;
};

extern float DAT_143719f08;
extern float DAT_143719f20;
extern bool TESImageSpaceModifier_bEnable;
extern void* BSShaderManager_spCamera;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern ImageSpaceHolder* Main_spWorldRoot;
extern ImageSpaceModifierList* tes_f;

extern "C" void BSSimpleList_dtor(void* apNode);
extern "C" void ImageSpaceManager_FinishApplyModifiers(void* apManager);

typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance> > Node;

// Returns the node's memory to the engine heap (its value was destroyed by BSSimpleList_dtor).
__forceinline void FreeNode(Node* apNode)
{
    BSSimpleList_dtor(apNode);
    MemoryManager::Instance().Deallocate(apNode, false);
}

class Main {
public:
    void OnIdle_UpdateImageSpace(bool abAdvanceTime);
};

// src: PC_PDB_2019 0x140d3a330
void Main::OnIdle_UpdateImageSpace(bool abAdvanceTime)
{
    float fIntensity = DAT_143719f08;
    float fMaxBlur = DAT_143719f20;
    ImageSpaceManager_pInstance->fMotionBlurIntensity = fIntensity;
    ImageSpaceManager_pInstance->fMotionBlurMaxBlur = fMaxBlur;

    void* pSaved = BSShaderManager_spCamera;
    BSShaderManager_spCamera = Main_spWorldRoot->pBaseData;
    ImageSpaceModifierInstanceForm::UpdateCrossFade();
    ImageSpaceManager_pInstance->ResetToBaseData();

    Node* pIter = &tes_f->lInstances;
    while (pIter) {
        ImageSpaceModifierInstance* pInstance = pIter->m_item;
        if (pInstance) {
            if (abAdvanceTime)
                pInstance->UpdateAge();
            if (pInstance->IsExpired() || pInstance->GetFlag4()) {
                pInstance->IncRefCount();
                Node* pNext = pIter->m_pkNext;
                if (pNext || pIter->m_item) {
                    Node* pCur = pIter;
                    Node* pPrev = pIter;
                    while (pCur && pCur->m_item != pInstance) {
                        pPrev = pCur;
                        pCur = pCur->m_pkNext;
                    }
                    if (pCur) {
                        if (pCur == pIter) {
                            if (pNext) {
                                pIter->m_pkNext = pNext->m_pkNext;
                                pIter->m_item = pNext->m_item;
                                pNext->m_pkNext = 0;
                                FreeNode(pNext);
                            } else {
                                pIter->m_item = 0;
                            }
                        } else {
                            pPrev->m_pkNext = pCur->m_pkNext;
                            pCur->m_pkNext = 0;
                            FreeNode(pCur);
                        }
                    }
                }
                pInstance->DecRefCount();
                pInstance->m_uiFlags &= ~0x10u;
                continue;
            } else if (TESImageSpaceModifier_bEnable) {
                pInstance->Apply();
            }
        }
        pIter = pIter->m_pkNext;
    }

    ImageSpaceManager_FinishApplyModifiers(ImageSpaceManager_pInstance);
    BSShaderManager_spCamera = pSaved;
}
}   // namespace f4m_140d3a330

// @f4 0x140d3b4d0
// Main::UpdateNonRenderSafeAITasks   main.cpp:4832
namespace f4m_140d3b4e0 {
extern "C" void TaskQueueInterface_ProcessQueues(void* self, float value, uint32_t count);
extern "C" void* BSTSingletonImplicit_QInstance_2();
extern "C" void BGSStoryEventManager_ProcessEvents(void* self);
extern "C" void Explosion_Manager_Update(void* self);
extern "C" void BGSSynchronizedAnimationManager_ProcessesScenes(void* self);
extern "C" void TESObjectCELL_PerformQueuedLoadedRefArrayOperations();
extern "C" void BGSGrassManager_ProcessAttachQueue(void* self);
extern "C" void BSPortalGraph_ProcessQueue(void* self);
extern "C" void CombatManager_UpdateMainThread(void* self, uint8_t flag);
extern "C" float DAT_14378e5d0;
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void* DAT_145a6ad70;
extern "C" void* DAT_1459d7608;
extern "C" void* DAT_1458d0a98;
extern "C" void* BSShaderManager_St;
extern "C" uint8_t Main_bGameSystemsShouldUpdate;
extern "C" float fCellAppTime;
extern "C" float BGSDestructibleObjectForm_fLastTime;
extern "C" void* DAT_1459d9dc8;

struct Cls_140d3b4e0 {
    uint8_t unk00[0x2a];
    uint8_t unk2a;
    uint8_t unk2b[0x1d0 - 0x2b];
    uint8_t unk1d0;
};

extern "C" void Main_UpdateNonRenderSafeAITasks(Cls_140d3b4e0* self)
{
    TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, DAT_14378e5d0, 8);
    void* r = BSTSingletonImplicit_QInstance_2();
    BGSStoryEventManager_ProcessEvents(r);
    Explosion_Manager_Update(DAT_145a6ad70);
    BGSSynchronizedAnimationManager_ProcessesScenes(DAT_1459d7608);
    TESObjectCELL_PerformQueuedLoadedRefArrayOperations();
    BGSGrassManager_ProcessAttachQueue(DAT_1458d0a98);
    void* p = BSShaderManager_St;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x238);
    if (q != nullptr) {
        BSPortalGraph_ProcessQueue(q);
    }
    BGSDestructibleObjectForm_fLastTime = fCellAppTime;
    if (Main_bGameSystemsShouldUpdate != 0) {
        if (self->unk1d0 != 0 || self->unk2a != 0) {
            CombatManager_UpdateMainThread(DAT_1459d9dc8, 1);
            return;
        }
        CombatManager_UpdateMainThread(DAT_1459d9dc8, 0);
        return;
    }
}
}   // namespace f4m_140d3b4e0

// @f4 0x140d3bf40
// Main::StartOfFrameUpdate   main.cpp:4452
namespace f4m_140d3bf50 {
class BGSLocation;
class BSSystemUtility;
class IMessageBoxCallback;
class Main;
class MessageMenuManager;
class NiPoint3;
class TES;
class TESDataHandler;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
enum WARNING_TYPES {};
namespace BSResource { void Update(); }
class BSSystemUtility {
public:
    static BSSystemUtility & QInstance();
};
class Main {
public:
    void StartOfFrameUpdate();
};
class MessageMenuManager {
public:
    void CreateOKMessage(char const *, char const *, IMessageBoxCallback *, WARNING_TYPES, bool);
};
class TES {
public:
    void UpdateCurrentGridCell(NiPoint3 const &, bool, TESObjectCELL *);
    void HandleQueuedLoadedAreaShift();
    void HideLoadingMenu(BGSLocation *, bool, float, bool);
};
class TESDataHandler {
public:
    TESObjectCELL * GetCellFromWorldCoord(float, float, TESWorldSpace *, bool);
};
class TESObjectCELL {
public:
    bool IsPointInCellExterior(NiPoint3 const &);
    void AddReference(TESObjectREFR *, bool);
};

extern uint8_t * DAT_1458cf080;
extern uint8_t * DAT_1458d0ae8;
extern int TESAudio_RegionSoundUpdateDisabler_iDisablerCount;
extern char Main_bGameDataLoaded;
extern uint8_t * tes_f;
extern uint8_t * pPlayer_f;
extern char MainMenu_AddonsMenuOpen;

uint8_t BSSystemUtility_Update(uint8_t *);

// src: PC_PDB_2019 0x140d3bf50
void Main::StartOfFrameUpdate()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t BVar1;
    uint8_t *this_00;
    bool v2;
    uint8_t *this_01;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;

    if (Main_bGameDataLoaded != '\0') {
        struct { float f0; float f1; float f2; } m_s18;
        this_00 = *(uint8_t **)(pPlayer_f + 0xb8);
        m_s18.f0 = *(float *)(pPlayer_f + 0xd0);
        m_s18.f1 = *(float *)(pPlayer_f + 0xd4);
        m_s18.f2 = *(float *)(pPlayer_f + 0xd8);
        if ((this_00 != (uint8_t *)0x0) && (((uint8_t)this_00[0x40] & 1) == 0)) {
            v2 = ((TESObjectCELL *)(this_00))->IsPointInCellExterior(*(NiPoint3 const *)(&m_s18.f0));
            if (!v2) {
                v4 = (uint8_t *)0x0;
                v5 = v4;
                if (((uint8_t)this_00[0x40] & 1) == 0) {
                    v5 = *(uint8_t **)(this_00 + 200);
                }
                this_01 = ((uint8_t *)(((TESDataHandler *)(DAT_1458cf080))->GetCellFromWorldCoord(m_s18.f0, m_s18.f1, (TESWorldSpace *)(v5), false)));
                if ((this_01 == (uint8_t *)0x0) || (((uint8_t)(this_01[0x44] - 4) & 0xfb) != 0)) {
                    ((TES *)(tes_f))->UpdateCurrentGridCell(*(NiPoint3 const *)((uint8_t *)&m_s18.f0), false, (TESObjectCELL *)((uint8_t *)0x0));
                    if (((uint8_t)this_00[0x40] & 1) == 0) {
                        v4 = *(uint8_t **)(this_00 + 200);
                    }
                    this_01 = ((uint8_t *)(((TESDataHandler *)(DAT_1458cf080))->GetCellFromWorldCoord(m_s18.f0, m_s18.f1, (TESWorldSpace *)(v4), true)));
                }
                _InterlockedIncrement((long *)&TESAudio_RegionSoundUpdateDisabler_iDisablerCount);
                ((TESObjectCELL *)(this_01))->AddReference((TESObjectREFR *)(pPlayer_f), false);
                _InterlockedDecrement((long *)&TESAudio_RegionSoundUpdateDisabler_iDisablerCount);
            }
        }
        ((TES *)(tes_f))->HandleQueuedLoadedAreaShift();
        if ((tes_f[0xc5] != (uint8_t)0x0) || (tes_f[0xc6] != (uint8_t)0x0)) {
            ((TES *)(tes_f))->HideLoadingMenu((BGSLocation *)((uint8_t *)0x0), false, -1.0f, false);
        }
    }
    v3 = ((uint8_t *)&(BSSystemUtility::QInstance()));
    BSSystemUtility_Update(v3);
    v3 = ((uint8_t *)&(BSSystemUtility::QInstance()));
    BVar1 = v3[0xe5];
    v3[0xe5] = (uint8_t)0x0;
    if ((BVar1 != (uint8_t)0x0) && (MainMenu_AddonsMenuOpen == '\0')) {
        ((MessageMenuManager *)(DAT_1458d0ae8))->CreateOKMessage((char const *)(""), (char const *)("$ChangedDLC_WarnReset"), (IMessageBoxCallback *)((uint8_t *)0x0), (WARNING_TYPES)(0x14), true);
    }
    BSResource::Update();
    return;
}
}   // namespace f4m_140d3bf50

// @f4 0x140d3c110
// Main::LaunchVisibilityQueries   main.cpp:4428
namespace f4m_140d3c120 {
// Main_LaunchVisibilityQueries: 201 bytes.
// src: reasoned name (unknown; placeholder accepted, flagged Q9)

extern "C" {
float PlayerCamera_GetAdjustedWorldFOV(void* self);
unsigned char UI_UseFreezeFrameMenuBackground(void* self);
unsigned char UI_UseFreezeFrameDuringGamePause(void* self);
void BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQuery(void* self, void* arg);
void BSShaderManager_SetFOV(float value);
unsigned char BSPreCulledObjects_QEnabled();
void BSShaderUtil_SetCameraFOV(void* self, float value, unsigned char flag, void* ptr, unsigned char stackFlag);

extern void* DAT_1458ceb28;
extern void* DAT_1458e2a30;
extern void* Main_spWorldRoot;
extern void* pPlayer_f;
extern unsigned char DAT_14378e4f8;
extern void* DAT_1458d0898;
extern unsigned char DAT_145aa42ac;
extern unsigned char DAT_145aa4267;
extern void* DAT_1458d0aa8;
}

extern "C" void Main_LaunchVisibilityQueries() {
    float value = PlayerCamera_GetAdjustedWorldFOV(DAT_1458ceb28);

    if (*(int*)((char*)DAT_1458e2a30 + 0x40) != 1) {
        BSShaderUtil_SetCameraFOV(Main_spWorldRoot, value, 0, (void*)0, 1);
        BSShaderManager_SetFOV(value);
    }

    if (!BSPreCulledObjects_QEnabled()) goto done;
    {
        void* obj = pPlayer_f;
        if (!obj) goto done;
        void** vtable = *(void***)obj;
        void* result = ((void* (*)(void*))vtable[0x460 / 8])(obj);
        if (!result) goto done;

        if (DAT_14378e4f8 == 0) goto L83;
        if (UI_UseFreezeFrameMenuBackground(DAT_1458d0898)) goto L8c;
    L83:
        if (DAT_145aa42ac == 0) goto L95;
    L8c:
        if (DAT_145aa4267 != 0) goto done;
    L95:
        if (UI_UseFreezeFrameDuringGamePause(DAT_1458d0898)) goto done;
        BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQuery(DAT_1458d0aa8, *(void**)((char*)Main_spWorldRoot + 0x140));
    }

done:
    return;
}
}   // namespace f4m_140d3c120

// @f4 0x140d3c210
// Main::DoBeforeNewOrLoad   main.cpp:9215
namespace f4m_140d3c220 {
struct DoBeforeNewOrLoadCompletedEvent
{
	uint8_t unk00;
};

template <class E>
class BSTEventSource
{
public:
	void Notify(const E& arEvent);
};

namespace BSTGlobalEvent
{
	template <class E>
	class EventSource
	{
	public:
		EventSource* BSTGlobalEvent_EventSource_ctor_2(void* apGlobalEventSink);  // constructor
		uint64_t unk00;
		uint64_t unk08;
		BSTEventSource<E> source;  // 10
	};
}

extern bool Main_bDoneNewOrLoad;  // started flag
struct SkyHolder { uint64_t unk00; void* pRoot; };
extern SkyHolder* Main_pSky;

class TES
{
public:
	void PreloadAddonNodes();
	void PreloadDefaultModels();
	void PreloadForms();
};
extern TES* tes_f;

class ProcessLists
{
public:
	void ChangeProcessLevelTempList();
	void ProcessInitPackageLocationsQueue();
};
extern ProcessLists* DAT_1458cee98;

class GameVM
{
public:
	void FinalizeScriptLoad();
};
extern GameVM* DAT_1458d3308;

class Actor
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void Unk091();
	virtual void Unk092();
	virtual void Unk093();
	virtual void Unk094();
	virtual void Unk095();
	virtual void Unk096();
	virtual void Unk097();
	virtual void Unk098();
	virtual void Unk099();
	virtual void Unk09A();
	virtual void Unk09B();
	virtual void Unk09C();
	virtual void Unk09D();
	virtual void Unk09E();
	virtual void Unk09F();
	virtual void Unk0A0();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void Unk0A3();
	virtual void Unk0A4();
	virtual void Unk0A5();
	virtual void Unk0A6();
	virtual void Unk0A7();
	virtual void Unk0A8();
	virtual void Unk0A9();
	virtual void Unk0AA();
	virtual void Unk0AB();
	virtual void Unk0AC();
	virtual void Unk0AD();
	virtual void Unk0AE();
	virtual void Unk0AF();
	virtual void Unk0B0();
	virtual void Unk0B1();
	virtual void Unk0B2();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void Unk0B7();
	virtual void Unk0B8();
	virtual void Unk0B9();
	virtual void Unk0BA();
	virtual void Unk0BB();
	virtual void Unk0BC();
	virtual void Unk0BD();
	virtual void Unk0BE();
	virtual void Unk0BF();
	virtual void Unk0C0();
	virtual void Unk0C1();
	virtual void Unk0C2();
	virtual void Unk0C3();
	virtual void Unk0C4();
	virtual void Unk0C5();
	virtual void Unk0C6();
	virtual void Unk0C7();
	virtual void Unk0C8();
	virtual void Unk0C9();
	virtual void Unk0CA();
	virtual void Unk0CB();
	virtual void Unk0CC();
	virtual void Unk0CD();
	virtual void Unk0CE();
	virtual void Unk0CF();
	virtual void Unk0D0();
	virtual void Unk0D1();
	virtual void Unk0D2();
	virtual void Unk0D3();
	virtual void Unk0D4();
	virtual void Unk0D5();
	virtual void Unk0D6();
	virtual void Unk0D7();
	virtual void Unk0D8();
	virtual void Unk0D9();
	virtual void Unk0DA();
	virtual void Unk0DB();
	virtual void Unk0DC();
	virtual void Unk0DD();
	virtual void Unk0DE();
	virtual void Unk0DF();
	virtual void Unk0E0();
	virtual void Unk0E1();
	virtual void Unk0E2();
	virtual void Unk0E3();
	virtual void Unk0E4();
	virtual void Unk0E5();
	virtual void Unk0E6();
	virtual void Unk0E7();
	virtual void Unk0E8();
	virtual void Unk0E9();
	virtual void Unk0EA();
	virtual void Unk0EB();
	virtual void Unk0EC();
	virtual void Unk0ED();
	virtual void Unk0EE();
	virtual void Unk0EF();
	virtual void Unk0F0();
	virtual void Unk0F1();
	virtual void Unk0F2();
	virtual void Unk0F3();
	virtual void Unk0F4();
	virtual void Unk0F5();
	virtual void Unk0F6();
	virtual void Unk0F7();
	virtual void Unk0F8();
	virtual void Unk0F9();
	virtual void Unk0FA();
	virtual void Unk0FB();
	virtual void Unk0FC();
	virtual void Unk0FD();
	virtual void Unk0FE();
	virtual void Unk0FF();
	virtual void Unk100();
	virtual void Unk101();
	virtual void Unk102();
	virtual void Unk103();
	virtual void Unk104();
	virtual void Unk105();
	virtual void Unk106();
	virtual void Unk107();
	virtual void Unk108();
	virtual void Unk109();
	virtual void Unk10A();
	virtual void Unk10B();
	virtual void Unk10C();
	virtual void FUN_869();  // 868
	void CastPermanentMagic(bool abForce, bool abRemoveOld);
};

class PlayerCharacter : public Actor
{
public:

	void ApplyDifficultyForNewGame();
};
extern PlayerCharacter* pPlayer_f;

extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* DAT_145a642f8;
extern char DAT_145a64400[];
extern char* DAT_1458cec18;

void InitGameDataThread_WaitFinished();

class Main
{
public:
	static void InitSky();
	static void DoBeforeNewOrLoad();
};

// src: PC_PDB_2019 0x140d3c220
void Main::DoBeforeNewOrLoad()
{
	if (Main_bDoneNewOrLoad)
		return;
	Main_bDoneNewOrLoad = true;
	InitGameDataThread_WaitFinished();
	if (!Main_pSky || !Main_pSky->pRoot)
		InitSky();
	tes_f->PreloadAddonNodes();
	tes_f->PreloadDefaultModels();
	tes_f->PreloadForms();
	DAT_1458cee98->ChangeProcessLevelTempList();
	DAT_1458cee98->ProcessInitPackageLocationsQueue();
	DAT_1458d3308->FinalizeScriptLoad();
	pPlayer_f->CastPermanentMagic(true, true);
	pPlayer_f->FUN_869();
	pPlayer_f->ApplyDifficultyForNewGame();
	DoBeforeNewOrLoadCompletedEvent kEvent = {};
	if (!DAT_145a642f8)
		DAT_145a642f8 = reinterpret_cast<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>*>(DAT_145a64400)->BSTGlobalEvent_EventSource_ctor_2(DAT_1458cec18 + 0x10);
	DAT_145a642f8->source.Notify(kEvent);
}
}   // namespace f4m_140d3c220

// @f4 0x140d3c320
// Main::GetCanLoad   main.cpp:9257
namespace f4m_140d3c330 {
extern "C" void* DAT_145aa42a0;
extern "C" void* imp_WaitForSingleObject;
extern "C" void BSThread_Close(void* self);

extern "C" bool Main_GetCanLoad()
{
    bool result = false;
    void* obj = DAT_145aa42a0;
    if (obj != nullptr) {
        typedef uint32_t(__stdcall* WaitFn)(void*, uint32_t);
        uint32_t r = reinterpret_cast<WaitFn>(imp_WaitForSingleObject)(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x50), 0);
        if (r == 0) {
            BSThread_Close(DAT_145aa42a0);
        } else {
            result = true;
        }
    }
    return !result;
}
}   // namespace f4m_140d3c330

// @f4 0x140d3c590
// Main::SetActive   main.cpp:6842
namespace f4m_140d3c5a0 {
struct DebugOutput_140d3c5a0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint32_t unk20;      
    uint8_t unk24;       
    uint8_t unk25;       
    uint8_t unk26;       
    uint8_t enabled;     
};

struct DebugHolder_140d3c5a0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint32_t unk30;      
    uint8_t unk34;       
    uint8_t flag35;      
};

extern uint8_t DAT_14378e618;
extern uint8_t DAT_14378e630;
extern DebugHolder_140d3c5a0* DAT_145a5f668;
extern void* DAT_1458d0ad8;
extern uint64_t appTimer;
extern uint64_t BSTimer_uiFrequency;
extern void* DAT_1459da218;

void BSInputDeviceManager_ClearInputState(DebugHolder_140d3c5a0* holder);
void Rumble_PauseRumble();
void MenuControls_ForceResumeGame(void* context);
void MenuControls_ForcePauseGame(void* context);
void BSTimer_Enable(uint64_t* counter);
uint64_t BSTimer_GetHighPrecisionTime(uint64_t* counter);
void BSTimer_Update(uint64_t* counter, uint64_t value);
void BSTimer_Disable(uint64_t* counter);
void PlayerControls_ForceReleaseHeldStateHandlers(void* target);
void PlayerControls_SetupHeldStatesForForceRelease(void* target);

void Main_SetActive(DebugOutput_140d3c5a0* output, uint8_t value)
{
    uint8_t enable = DAT_14378e618 != 0 ? 1 : value;

    if (DAT_145a5f668 != 0) {
        DAT_145a5f668->flag35 = enable;
        BSInputDeviceManager_ClearInputState(DAT_145a5f668);
    }
    Rumble_PauseRumble();

    if (DAT_14378e630 != 0 && IsDebuggerPresent() != 1) {
        if (enable)
            MenuControls_ForceResumeGame(DAT_1458d0ad8);
        else
            MenuControls_ForcePauseGame(DAT_1458d0ad8);
    }

    if (enable) {
        BSTimer_Enable(&appTimer);
        uint64_t now = BSTimer_GetHighPrecisionTime(&appTimer);
        uint64_t elapsed = now - appTimer;
        BSTimer_Update(&appTimer, elapsed * 1000 / BSTimer_uiFrequency);
        if (DAT_1459da218 != 0)
            PlayerControls_ForceReleaseHeldStateHandlers(DAT_1459da218);
    } else {
        if (DAT_1459da218 != 0)
            PlayerControls_SetupHeldStatesForForceRelease(DAT_1459da218);
        BSTimer_Disable(&appTimer);
    }

    output->enabled = enable;
}
}   // namespace f4m_140d3c5a0

// @f4 0x140d3c8a0
// Main::AddLoadedComplexSceneObject   main.cpp:3663
namespace f4m_140d3c8b0 {
extern void* DAT_142c4a948;
extern void* DAT_145aa43a0;
extern uint32_t DAT_145aa43a8;
extern uint8_t DAT_145aa43b0;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor_140d3c8b0 {
    void* m_o0;
    void* m_o8;
};

struct RefObj_140d3c8b0 {
    uint8_t m_o0[0x28];
    long m_o28;
};

void __fastcall Main_AddLoadedComplexSceneObject(RefObj_140d3c8b0* pItem) {
    Functor_140d3c8b0 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = &DAT_145aa43a0;
    uint32_t idx = BSTArrayBase_AddUninitialized(&DAT_145aa43b0, &functor, DAT_145aa43a8, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj_140d3c8b0** pDst = (RefObj_140d3c8b0**)DAT_145aa43a0 + idx;
        if (pDst) {
            *pDst = pItem;
            if (pItem) {
                _InterlockedIncrement(&pItem->m_o28);
            }
        }
    }
}
}   // namespace f4m_140d3c8b0

// @f4 0x140d3c910
// Main::UpdateComplexCount   main.cpp:3669
namespace f4m_140d3c920 {
// addr: 0x140d3c920
// src: public symbol name, PC_PDB_2019 0x140d3c920
// Main::UpdateComplexCount

struct WatchData_140d3c920
{
    uint8_t pad[0x44];
    uint8_t ucType;     // 44
};

class TESObjectREFR_140d3c920
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void* Unk140();     // 140

    uint8_t pad08[0xb8 - 0x08];
    WatchData_140d3c920* pData;     // b8
    uint8_t padC0[0x10a - 0xc0];
    uint8_t ucFlag;                 // 10a
};

class NiPointer_140d3c920
{
public:
    TESObjectREFR_140d3c920* m_pObject;
};

class RefArray_140d3c920
{
public:
    class iterator_140d3c920
    {
    public:
        iterator_140d3c920(RefArray_140d3c920& arArray, uint32_t auiIndex) : pItem(arArray.uiSize == 0 ? 0 : arArray.pData + auiIndex) {}
        ~iterator_140d3c920() {}

        bool operator!=(const iterator_140d3c920& arRHS) const { return pItem != arRHS.pItem; }
        iterator_140d3c920& operator++() { ++pItem; return *this; }
        NiPointer_140d3c920* operator->() const { return pItem; }

        NiPointer_140d3c920* pItem;
    };

    // BSTArray::Remove
    void BSTArray_Remove(uint32_t auiIndex, uint32_t auiCount);

    NiPointer_140d3c920* pData;     // 00
    uint32_t uiCapacity;            // 08
    uint32_t uiPad0C;               // 0c
    uint32_t uiSize;                // 10
};

extern "C" RefArray_140d3c920 DAT_145aa43a0;
extern "C" uint32_t Main_iSceneIsComplex;

class Main_140d3c920
{
public:
    static void Main_UpdateComplexCount();
};

void Main_140d3c920::Main_UpdateComplexCount()
{
    Main_iSceneIsComplex = 0;
    RefArray_140d3c920::iterator_140d3c920 iter(DAT_145aa43a0, 0);
    while (true && iter != RefArray_140d3c920::iterator_140d3c920(DAT_145aa43a0, DAT_145aa43a0.uiSize))
    {
        TESObjectREFR_140d3c920* pRef = iter->m_pObject;
        if (pRef && (pRef->Unk140() || iter->m_pObject->ucFlag == 1) && iter->m_pObject->pData)
        {
            if (iter->m_pObject->pData->ucType == 8)
                ++Main_iSceneIsComplex;
            ++iter;
        }
        else
        {
            uint32_t uiIndex = (uint32_t)(iter.pItem - DAT_145aa43a0.pData);
            DAT_145aa43a0.BSTArray_Remove(uiIndex, 1);
            iter = RefArray_140d3c920::iterator_140d3c920(DAT_145aa43a0, uiIndex);
        }
    }
}
}   // namespace f4m_140d3c920

// @f4 0x140d3ca60
// Main::IsRoomVisible   main.cpp:8918
namespace f4m_140d3ca70 {
class NiRTTI;

extern NiRTTI BSMultiBoundRoom_ms_RTTI;
extern NiRTTI BSPortalSharedNode_ms_RTTI;

struct PortalSide {
    uint8_t pad000[0x130];
    const void* frontRoom;
    const void* backRoom;

    const void* GetFrontRoom() const { return frontRoom; }
    const void* GetBackRoom() const { return backRoom; }
};

class NiNode {
public:
    virtual ~NiNode();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;

    uint8_t pad008[0x150];
    PortalSide* portal;
};

class BSCompoundFrustum;

class BSPortalGraphEntry {
    friend class Main;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apKey) const;
};

struct ShadowSceneNode {
    uint8_t pad000[0x150];
    BSPortalGraphEntry* portalGraphEntry;
};

ShadowSceneNode* DrawWorld_QGeometryListCullingProcess();

class Main {
public:
    bool IsRoomVisible(NiNode* apRoom);
};

// src: PC_PDB_2019 0x140d3ca70
bool Main::IsRoomVisible(NiNode* apRoom) {
    bool visible = true;
    if (apRoom && (apRoom->GetRTTI() == &BSMultiBoundRoom_ms_RTTI || apRoom->GetRTTI() == &BSPortalSharedNode_ms_RTTI)) {
        BSPortalGraphEntry* entry = DrawWorld_QGeometryListCullingProcess()->portalGraphEntry;
        if (entry) {
            visible = entry->GetVisibilityFromMap(apRoom) != 0;
            if (!visible && apRoom->GetRTTI() == &BSPortalSharedNode_ms_RTTI) {
                visible = entry->GetVisibilityFromMap(apRoom->portal->GetFrontRoom()) != 0 ||
                          entry->GetVisibilityFromMap(apRoom->portal->GetBackRoom()) != 0;
            }
        }
    }
    return visible;
}
}   // namespace f4m_140d3ca70

// @f4 0x140d3e260
// Main::DrawGamePause   main.cpp:6607
namespace f4m_140d3e270 {
struct GameState
{
	char unk000[0x248];
	bool unk248;
	bool unk249;
	bool unk24A;
};

struct RenderTarget
{
	void* unk00;
	bool unk08;
};

struct RenderContext
{
	char unk00[0x68];
	RenderTarget* unk68;
};

struct RenderManager
{
	char unk00[0x18];
	RenderContext* unk18;
};

struct Pair16
{
	void* first;
	void* second;
};

extern void* DAT_145a62f40;
extern GameState* DAT_1458d0898;
extern bool DAT_145aa42ac;
extern bool bPauseRoutineInitialized;
extern bool ImageSpaceManager_bEOFEnabled;
extern Pair16 ImageSpaceEffectFullScreenColor_FullScreenColorA;
extern RenderManager* ImageSpaceManager_pInstance;
extern char BSGraphics_gRenderer;

bool GameUIModel_GetFaderColor(void* source, Pair16* out);
bool UI_UseFreezeFrameDuringGamePause(GameState* state);
void UI_BeginRender(GameState* state);
void DrawWorld_Begin();
void DrawWorld_NotifyDoneRendering();
void DrawWorld_Render_UI();
void DrawWorld_Render_PostUI();
void DrawWorld_ClearSunShadowFocusTargets();
void BSThreadStagesManager_SetThreadStage(int mode);
void BSThreadStagesManager_WaitOnThreadStage(int a, int b);
bool JobListManager_CheckState(int mode);
void BSGraphics_Renderer_Unlock(void* lock);
void BSGraphics_Renderer_Lock(void* lock);
void Main_BeginScaleformRender(void* owner);
void ImageSpaceManager_RenderEffect(RenderManager* manager, int a, int b, int c, void* d);
void ImageSpaceManager_Copy(int a, int b);

bool Main_DrawGamePause(void* owner)
{
	Pair16 value;
	value.first = 0;
	value.second = 0;
	if (GameUIModel_GetFaderColor(DAT_145a62f40, &value) && DAT_1458d0898->unk248 && !DAT_145aa42ac)
	{
		memcpy_s(&ImageSpaceEffectFullScreenColor_FullScreenColorA, sizeof(Pair16), &value, sizeof(Pair16));
		ImageSpaceManager_pInstance->unk18->unk68->unk08 = true;
	}
	else
	{
		memset(&ImageSpaceEffectFullScreenColor_FullScreenColorA, 0, sizeof(Pair16));
		ImageSpaceManager_pInstance->unk18->unk68->unk08 = false;
	}

	bool result = UI_UseFreezeFrameDuringGamePause(DAT_1458d0898);
	if (result)
	{
		DrawWorld_Begin();
		if (!bPauseRoutineInitialized)
		{
			ImageSpaceManager_bEOFEnabled = false;
			bPauseRoutineInitialized = true;
		}
		DrawWorld_NotifyDoneRendering();
		BSThreadStagesManager_SetThreadStage(5);
		if (bPauseRoutineInitialized && !DAT_1458d0898->unk24A)
		{
			Main_BeginScaleformRender(owner);
			DrawWorld_Render_UI();
			DrawWorld_Render_PostUI();
			DrawWorld_ClearSunShadowFocusTargets();
			ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 9, 1, 1, 0);
			ImageSpaceManager_Copy(1, 0x36);
			DAT_1458d0898->unk24A = true;
			return result;
		}
		ImageSpaceManager_Copy(0x36, 1);
		DrawWorld_NotifyDoneRendering();
		if (JobListManager_CheckState(1))
		{
			BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
			BSThreadStagesManager_WaitOnThreadStage(0, 1);
			BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
		}
		UI_BeginRender(DAT_1458d0898);
		DrawWorld_Render_UI();
		DrawWorld_Render_PostUI();
	}
	else if (bPauseRoutineInitialized)
	{
		bool saved = ImageSpaceManager_bEOFEnabled;
		if (DAT_1458d0898->unk24A)
			saved = true;
		bPauseRoutineInitialized = false;
		ImageSpaceManager_bEOFEnabled = saved;
		DAT_1458d0898->unk24A = false;
	}
	return result;
}
}   // namespace f4m_140d3e270

// @f4 0x140d3e900
// `anonymous namespace'::Main_PostInitTES   main.cpp:7187
namespace f4m_140d3e910 {
// The memory-context save slot used by the setup scopes below.
struct MemContextScope
{
    explicit MemContextScope(int context)
        : saved(etMemContextS)
    {
        etMemContextS = context;
    }

    int saved;
};

struct BSTEventSinkBase
{
    void* vtable;
};

struct PlayerCharacter
{
    char pad_0000[0x578];
    char positionPlayerEventSource[0x58];   // 0x578: BSTEventSource<PositionPlayerEvent>
    char pickRefUpdateEventSource[0x58];    // 0x5d0: BSTEventSource<PickRefUpdateEvent>
};
extern PlayerCharacter* pPlayer_f;

extern void* appMain_f;   // appMain

struct TES
{
    char pad_0000[8];
    BSTEventSinkBase positionPlayerEventSink;   // 8: BSTEventSink<PositionPlayerEvent>
};
extern TES* tes_f;

struct MainRoot
{
    char pad_0000[0x140];
    void* spCamera;   // 0x140
};
extern MainRoot* Main_spWorldRoot;

struct MenuTopicManager
{
    char pad_0000[8];
    BSTEventSinkBase positionPlayerEventSink;   // 8
};
extern MenuTopicManager* DAT_1458ceb30;

struct GameVM
{
    char pad_0000[0x20];
    BSTEventSinkBase positionPlayerEventSink;   // 0x20
};
extern GameVM* DAT_1458d3308;

struct MultiActivateManager
{
    char pad_0000[8];
    BSTEventSinkBase pickRefUpdateEventSink;   // 8
};
extern MultiActivateManager* DAT_145a65b00;

struct Pathing
{
    char pad_0000[0x40];
    BSTEventSinkBase cellAttachDetachEventSink;   // 0x40
};
extern Pathing* DAT_1458cd038;

struct StaticAvoidNodeManager
{
    char pad_0000[8];
    BSTEventSinkBase cellAttachDetachEventSink;   // 8
};
extern StaticAvoidNodeManager* DAT_145a5cd60;

extern void* DAT_1458cee98;   // ProcessLists singleton
extern void* DAT_1458cf080;   // TESDataHandler singleton

struct BSFaceGenManager
{
    char pad_0000[0x34a8];
    void* pWorldCamera;   // 0x34a8
};
extern BSFaceGenManager* DAT_1458d0880;

struct AttractionObjectLOSManager
{
    char pad_0000[4];
};
extern AttractionObjectLOSManager* DAT_145a59110;
extern unsigned char DAT_145ab3980[];   // static buffer the manager is built in

extern unsigned __int64 DAT_14378e5a0;   // sFaceEmotionalIdlesAsset (BSFixedString)

extern unsigned char MainSinks_movementAvoidBoxManagerEventAdapter[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter[];
extern unsigned char DAT_14378f2b0[];
extern unsigned char DAT_14378f2b8[];
extern unsigned char DAT_14378f2c0[];
extern unsigned char DAT_14378f2c8[];
extern unsigned char MainSinks_characterCollisionPlayerEventAdapter[];
extern unsigned char MainSinks_sleepWaitMovementAdapter[];
extern unsigned char DAT_14378f2e0[];
extern unsigned char DAT_14378f2e8[];
extern unsigned char DAT_14378f2f0[];
extern unsigned char DAT_14378f2f8[];
extern unsigned char MainSinks_doorObstacleAdapter[];

void BSTEventSource_RegisterSink_2(void* apSource, void* apSink);
void BSTEventSource_RegisterSink_3(void* apSource, void* apSink);
void DeferredDeleter_RegisterForPositionPlayer(void* apSource);
void TESObjectREFR_Events_RegisterForSleepStartEvent(void* apSink);
void TESObjectREFR_Events_RegisterForSleepStopEvent(void* apSink);
void TESObjectREFR_Events_RegisterForWaitStartEvent(void* apSink);
void TESObjectREFR_Events_RegisterForWaitStopEvent(void* apSink);
void TESObjectREFR_Events_RegisterForOpenCloseEvent(void* apSink);
void CellAttachDetachEventSource_RegisterSink(void* apSink);
void HavokSystem_ApplyEditorData();
void BreakableFXManager_InitSDM();
void DetectionManager_Create();
void* AttractionObjectLOSManager_ctor(void* apBuffer);
void MiscStatManager_InitSDM();
void TESTrackedEvents_InitSDM();
void FaceEmotionalIdles_InitSDM();
void FaceEmotionalIdles_ReadFromFilename(unsigned __int64 aFilename);
void FaceEmotionalIdles_InitVATSFaceIdles();
void NonMorphFaceManagement_InitSDM();
void EyeTrackingService_InitSDM();
void PendingHeadTrackQueue_InitSDM();
void ScreenSplatter_Init();
void BSImagespaceShaderLensFlare_InitLensFlare();
void ArchiveManager_CleanupArchiveStringsAfterStartup();
void TESDataHandler_UpdateAutoCalcNPCs(void* apDataHandler);

namespace
{

// Registers the listeners and initializes the subsystems that need the loaded game data.
// src: PC_PDB_2019 0x140d3e910
void Main_PostInitTES()
{
    float unusedFloat = 0.0f;
    MemContextScope scope(0x66);

    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, MainSinks_movementAvoidBoxManagerEventAdapter);
    DeferredDeleter_RegisterForPositionPlayer(pPlayer_f ? &pPlayer_f->positionPlayerEventSource : 0);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, appMain_f);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource,
                  DAT_1458ceb30 ? &DAT_1458ceb30->positionPlayerEventSink : 0);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource,
                  tes_f ? &tes_f->positionPlayerEventSink : 0);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, MainSinks_pathManagerPositionPlayerEventAdapter);
    TESObjectREFR_Events_RegisterForSleepStartEvent(DAT_14378f2b0);
    TESObjectREFR_Events_RegisterForSleepStopEvent(DAT_14378f2b8);
    TESObjectREFR_Events_RegisterForWaitStartEvent(DAT_14378f2c0);
    TESObjectREFR_Events_RegisterForWaitStopEvent(DAT_14378f2c8);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, MainSinks_characterCollisionPlayerEventAdapter);
    TESObjectREFR_Events_RegisterForSleepStartEvent(MainSinks_sleepWaitMovementAdapter);
    TESObjectREFR_Events_RegisterForSleepStopEvent(DAT_14378f2e0);
    TESObjectREFR_Events_RegisterForWaitStartEvent(DAT_14378f2e8);
    TESObjectREFR_Events_RegisterForWaitStopEvent(DAT_14378f2f0);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, DAT_14378f2f8);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource,
                  DAT_1458d3308 ? &DAT_1458d3308->positionPlayerEventSink : 0);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, DAT_1458cee98);
    BSTEventSource_RegisterSink_3(&pPlayer_f->pickRefUpdateEventSource,
                  DAT_145a65b00 ? &DAT_145a65b00->pickRefUpdateEventSink : 0);
    TESObjectREFR_Events_RegisterForOpenCloseEvent(MainSinks_doorObstacleAdapter);

    etMemContextS = 0x67;

    CellAttachDetachEventSource_RegisterSink(DAT_1458cd038 ? &DAT_1458cd038->cellAttachDetachEventSink : 0);
    CellAttachDetachEventSource_RegisterSink(DAT_145a5cd60 ? &DAT_145a5cd60->cellAttachDetachEventSink : 0);

    etMemContextS = scope.saved;

    HavokSystem_ApplyEditorData();
    BreakableFXManager_InitSDM();

    DAT_1458d0880->pWorldCamera = Main_spWorldRoot->spCamera;

    DetectionManager_Create();

    if (DAT_145a59110 == 0)
        DAT_145a59110 = (AttractionObjectLOSManager*)AttractionObjectLOSManager_ctor(DAT_145ab3980);

    MiscStatManager_InitSDM();
    TESTrackedEvents_InitSDM();

    MemContextScope scope2(0x65);

    FaceEmotionalIdles_InitSDM();
    FaceEmotionalIdles_ReadFromFilename(DAT_14378e5a0);
    FaceEmotionalIdles_InitVATSFaceIdles();
    NonMorphFaceManagement_InitSDM();
    EyeTrackingService_InitSDM();
    PendingHeadTrackQueue_InitSDM();

    etMemContextS = scope2.saved;

    ScreenSplatter_Init();
    BSImagespaceShaderLensFlare_InitLensFlare();
    ArchiveManager_CleanupArchiveStringsAfterStartup();
    TESDataHandler_UpdateAutoCalcNPCs(DAT_1458cf080);
}

}
}   // namespace f4m_140d3e910

// @f4 0x140d3ec50
// `anonymous namespace'::Main_PickIniFile   main.cpp:7412
namespace f4m_140d3ec60 {
extern "C" {
__declspec(dllimport) long SHGetFolderPathA(void*, int, void*, unsigned long, char*);
__declspec(dllimport) int strcat_s(char*, size_t, const char*);
__declspec(dllimport) int strcpy_s(char*, size_t, const char*);
__declspec(dllimport) int _access(const char*, int);
__declspec(dllimport) int CreateDirectoryA(const char*, void*);
__declspec(dllimport) int CopyFileA(const char*, const char*, int);
void BSUtilities_SetLocalAppDataPath(char*);
void BSUtilities_SetPersonalPath(char*);
}

int FormatTextBuffer(char*, unsigned __int64, const char*, ...);

extern char* pAppClassName;
extern char* pAppININame;
extern char BSUtilities_pPersonalPath[];

void Main_PickIniFile_f(char* apPath) // src: PC_PDB_2019 0x140d3ec60
{
    char plocalAppDataPath[0x104];
    char pdefaultiniPath[0x104];

    *apPath = 0;
    SHGetFolderPathA(nullptr, 28, nullptr, 0, plocalAppDataPath);
    FormatTextBuffer(pdefaultiniPath, 0x104, "\\%s\\", pAppClassName);
    strcat_s(plocalAppDataPath, 0x104, pdefaultiniPath);
    CreateDirectoryA(plocalAppDataPath, nullptr);
    BSUtilities_SetLocalAppDataPath(plocalAppDataPath);
    SHGetFolderPathA(nullptr, 5, nullptr, 0, plocalAppDataPath);
    strcat_s(plocalAppDataPath, 0x104, "\\My Games\\");
    CreateDirectoryA(plocalAppDataPath, nullptr);
    FormatTextBuffer(pdefaultiniPath, 0x104, "%s\\", pAppClassName);
    strcat_s(plocalAppDataPath, 0x104, pdefaultiniPath);
    CreateDirectoryA(plocalAppDataPath, nullptr);
    BSUtilities_SetPersonalPath(plocalAppDataPath);
    strcpy_s(apPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(apPath, 0x104, pAppININame);
    if (_access(apPath, 0) == -1) {
        FormatTextBuffer(pdefaultiniPath, 0x104, "%s_default.ini", pAppClassName);
        CopyFileA(pdefaultiniPath, apPath, 1);
    }
}
}   // namespace f4m_140d3ec60

// @f4 0x140d3efe0
// `anonymous namespace'::Main_InitGameData   main.cpp:7635
namespace f4m_140d3eff0 {
// The thread's memory context (thread-local).
extern __declspec(thread) int32_t etMemContextS;

struct SaveLoadGame {
    uint8_t Reserved[0x360];
    unsigned int iGlobalFlags;   // +0x360
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned __int64 Run();
    uint8_t unk08[0x48];
};

class VMInitThread : public BSThread {
public:
    virtual ~VMInitThread();
    virtual unsigned __int64 Run();
    void* eventHandle;   // +0x50
};

class BSAwardsSystemUtility {
public:
    virtual ~BSAwardsSystemUtility();
    virtual void DoInitialize();
    virtual void DoClearAward(int a_id);
    virtual void DoDestroy();
    virtual void DoRegister();
    virtual void DoUnlockAward(int a_id);
};

extern unsigned __int64 DAT_1458cd038;   // Pathing* pinstanceS
extern unsigned char DAT_1458cd0a8[];    // BSPathManager instance
extern unsigned DAT_1458cd0c8;           // BSPathManager::QInstance guard
extern unsigned __int64 DAT_1458d0a98;   // BGSGrassManager* pinstanceS
extern unsigned __int64 DAT_1458d0af8;   // NavMeshObstacleManager* pinstanceS
extern unsigned __int64 DAT_1458e0ae8;   // DynamicNavmesh* pinstanceS
extern unsigned __int64 DAT_145a5cd60;   // StaticAvoidNodeManager* pinstanceS
extern unsigned __int64 DAT_145a6bd98;   // MovementAvoidanceManager* pinstanceS
extern unsigned __int64 DAT_145a6bda8;   // MovementAvoidBoxManager* pinstanceS
extern unsigned __int64 DAT_145a6bdb0;   // MovementNavmeshBoundsManager* pinstanceS
extern SaveLoadGame* pSaveLoadGame_f;      // pSaveLoadGame
extern unsigned char Main_bGameDataLoaded;      // Main::bGameDataLoaded
extern unsigned __int64 appMain_f;   // appMain
extern VMInitThread* DAT_145aa4280;      // VMInitThread::pInstance
extern unsigned __int64 Main_spWorldRoot;   // Main::spWorldRoot.m_pObject
extern unsigned __int64 DAT_145aa4700;   // BSPathEventManager* pinstanceS
extern unsigned __int64 DAT_145aa4720;   // CharacterCollisionHandler* pinstanceS
extern unsigned __int64 DAT_145aa4728;   // MovementControllerSetDescriptions* pinstanceS
extern unsigned char DAT_145aa50b0[];    // DynamicNavmesh cBuffer
extern unsigned char DAT_145aa5150[];    // BSPathEventManager cBuffer
extern unsigned char DAT_145aa51f0[];    // MovementAvoidBoxManager cBuffer
extern unsigned char DAT_145aa5220[];    // MovementNavmeshBoundsManager cBuffer
extern unsigned char DAT_145ab30e0[];    // BGSGrassManager cBuffer
extern unsigned char DAT_145ab3240[];    // NavMeshObstacleManager cBuffer
extern unsigned char DAT_145ab3500[];    // Pathing cBuffer
extern unsigned char DAT_145ab3e10[];    // CharacterCollisionHandler cBuffer
extern unsigned char DAT_145ab3e20[];    // MovementAvoidanceManager cBuffer
extern unsigned char DAT_145ab3e50[];    // MovementControllerSetDescriptions cBuffer
extern unsigned char DAT_145abbfd0[];    // StaticAvoidNodeManager cBuffer

extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

__int64 BGSGrassManager_ctor(__int64);   // BGSGrassManager::BGSGrassManager
__int64 NavMeshObstacleManager_ctor(__int64);   // NavMeshObstacleManager::NavMeshObstacleManager
__int64 Pathing_ctor(__int64);   // Pathing::Pathing
void AnimationSystemUtils_InitSDM();             // AnimationSystemUtils::InitSDM
void BGSAudio_SetESMDataReady(char);         // BGSAudio::SetESMDataReady
void Main_InitTES(__int64, __int64);  // Main::InitTES
void Main_PostInitTES_f();             // anonymous namespace::Main_PostInitTES
void Main_RegisterResourceArchives_f();             // anonymous namespace::Main_RegisterResourceArchives
__int64 MovementControllerSetDescriptions_ctor(__int64);   // MovementControllerSetDescriptions::MovementControllerSetDescriptions
void Actor_MessageMapInitSDM();             // Actor::MessageMapInitSDM
__int64 CharacterCollisionHandler_ctor(__int64);   // CharacterCollisionHandler::CharacterCollisionHandler
__int64 MovementAvoidanceManager_ctor(__int64);   // MovementAvoidanceManager::MovementAvoidanceManager
__int64 StaticAvoidNodeManager_ctor(__int64);   // StaticAvoidNodeManager::StaticAvoidNodeManager
void BGSAnimationSystemUtils_InitSDM();             // BGSAnimationSystemUtils::InitSDM
void GameVM_PostThreadInit();             // GameVM::PostThreadInit
BSAwardsSystemUtility* BSAwardsSystemUtility_QInstance();  // BSAwardsSystemUtility::QInstance
void BSTextureStreamer_RefreshFromSources();             // BSTextureStreamer::RefreshFromSources
void BSPathManager_ctor(__int64);      // BSPathManager::BSPathManager
void BSPathManager_Initialize(__int64);      // BSPathManager::Initialize
__int64 DynamicNavmesh_ctor(__int64);   // DynamicNavmesh::DynamicNavmesh
__int64 MovementAvoidBoxManager_ctor(__int64);   // MovementAvoidBoxManager::MovementAvoidBoxManager
__int64 MovementNavmeshBoundsManager_ctor(__int64);   // MovementNavmeshBoundsManager::MovementNavmeshBoundsManager
__int64 BSPathEventManager_ctor(__int64);   // BSPathEventManager::BSPathEventManager
void atexit_f(__int64);      // atexit
void QInstance_2_destroy_instance_2();             // BSPathManager::QInstance dynamic atexit destructor

// src: PC_PDB_2019 0x140d3eff0
namespace {
void Main_InitGameData()
{
    int32_t saved = etMemContextS;
    etMemContextS = 9;
    Main_RegisterResourceArchives_f();
    BSTextureStreamer_RefreshFromSources();

    etMemContextS = 0x20;
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = BGSGrassManager_ctor((__int64)DAT_145ab30e0);
    etMemContextS = saved;

    BSAwardsSystemUtility* awards = BSAwardsSystemUtility_QInstance();
    awards->DoDestroy();
    awards->DoInitialize();
    BSAwardsSystemUtility_QInstance()->DoRegister();
    AnimationSystemUtils_InitSDM();
    BGSAnimationSystemUtils_InitSDM();

    saved = etMemContextS;
    etMemContextS = 0x47;
    if (!DAT_1458cd038)
        DAT_1458cd038 = Pathing_ctor((__int64)DAT_145ab3500);
    if (!DAT_145a6bda8)
        DAT_145a6bda8 = MovementAvoidBoxManager_ctor((__int64)DAT_145aa51f0);
    if (!DAT_145aa4720)
        DAT_145aa4720 = CharacterCollisionHandler_ctor((__int64)DAT_145ab3e10);
    if (!DAT_145aa4700)
        DAT_145aa4700 = BSPathEventManager_ctor((__int64)DAT_145aa5150);
    if (!DAT_145a6bdb0)
        DAT_145a6bdb0 = MovementNavmeshBoundsManager_ctor((__int64)DAT_145aa5220);
    etMemContextS = 0x4c;
    if (!DAT_145aa4728)
        DAT_145aa4728 = MovementControllerSetDescriptions_ctor((__int64)DAT_145ab3e50);
    if (!DAT_145a5cd60)
        DAT_145a5cd60 = StaticAvoidNodeManager_ctor((__int64)DAT_145abbfd0);
    if (!DAT_145a6bd98)
        DAT_145a6bd98 = MovementAvoidanceManager_ctor((__int64)DAT_145ab3e20);
    Actor_MessageMapInitSDM();

    unsigned int guard = DAT_1458cd0c8;
    etMemContextS = 0x4a;
    if ((guard & 1) == 0)
    {
        DAT_1458cd0c8 = guard | 1;
        BSPathManager_ctor((__int64)DAT_1458cd0a8);
        atexit_f((__int64)QInstance_2_destroy_instance_2);
    }
    BSPathManager_Initialize((__int64)DAT_1458cd0a8);

    etMemContextS = 0x47;
    if (!DAT_1458e0ae8)
        DAT_1458e0ae8 = DynamicNavmesh_ctor((__int64)DAT_145aa50b0);
    etMemContextS = 0x4b;
    if (!DAT_1458d0af8)
        DAT_1458d0af8 = NavMeshObstacleManager_ctor((__int64)DAT_145ab3240);

    VMInitThread* initThread = DAT_145aa4280;
    etMemContextS = saved;
    if (initThread)
    {
        WaitForSingleObjectEx(initThread->eventHandle, 0xFFFFFFFF, false);
        delete DAT_145aa4280;
        DAT_145aa4280 = nullptr;
    }

    GameVM_PostThreadInit();
    Main_InitTES(appMain_f, Main_spWorldRoot);
    Main_PostInitTES_f();
    pSaveLoadGame_f->iGlobalFlags &= ~1u;
    BGSAudio_SetESMDataReady(1);
    Main_bGameDataLoaded = 1;
}
}
}   // namespace f4m_140d3eff0

// @f4 0x140d3f8f0
// `anonymous namespace'::Main_InitPlayerStart   main.cpp:8160
namespace f4m_140d3f900 {
struct NiPoint3_140d3f900
{
    float x;
    float y;
    float z;
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x40];
    unsigned char cCellState;
    uint8_t pad41[0x87];
    void* unkc8;
};

struct GridCell_140d3f900
{
    TESObjectCELL* cell;
};

struct GridCellArray
{
};

struct TES_140d3f900
{
    uint8_t pad00[0x18];
    GridCellArray* gridCells;
    uint8_t pad20[0x38];
    TESObjectCELL* cell;
};

struct BGSDefaultObjectManager
{
    uint8_t pad00[0x6e0];
    TESObjectCELL* defaultCell;
};

struct PLAYER_TARGET_LOC
{
    void* unk00;
    void* unk08;
    void* unk10;
    NiPoint3_140d3f900 pos18;
    NiPoint3_140d3f900 pos24;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t unk4c;
    float unk50;
    uint32_t unk54;
    uint8_t unk58;
};

struct PlayerCharacter
{
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& loc);
};

struct ScopedInventoryChangeMessageContext
{
    uint8_t data[8];
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t DAT_1436d9b50;
extern uint32_t BSUntypedPointerHandle_hNull;
extern TES_140d3f900* tes_f;
extern PlayerCharacter* pPlayer_f;
extern void* pIOManager;

BGSDefaultObjectManager& BSTSingletonImplicit_QInstance_3();
void TES_LoadInterior(TES_140d3f900* tes, TESObjectCELL* cell, const NiPoint3_140d3f900* pos);
GridCell_140d3f900* GridCellArray_Get(GridCellArray* array, uint32_t a, uint32_t b);
void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL* cell, NiPoint3_140d3f900* pos, NiPoint3_140d3f900* rot, bool update);
void TESObjectCELL_AddReference(TESObjectCELL* cell, PlayerCharacter* player, bool a);
void TESObjectREFR_InitScripts(PlayerCharacter* player);
bool PositionPlayerJob_Run();
void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ScopedInventoryChangeMessageContext* ctx, bool a, bool b);
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ScopedInventoryChangeMessageContext* ctx);
void IOManager_LoadQueuedPriority(void* io, int priority);

namespace
{

// src: PC_PDB_2019 0x140d3f900
void Main_InitPlayerStart(TESObjectCELL* apStartCell)
{
    ScopedInventoryChangeMessageContext scopedMessageContext;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);

    NiPoint3_140d3f900 pos;
    pos.x = NiPoint3_ZERO;
    pos.y = DAT_145c08da4;
    pos.z = DAT_145c08da8;

    NiPoint3_140d3f900 rot;
    rot.x = NiPoint3_ZERO;
    rot.y = DAT_145c08da4;
    rot.z = DAT_145c08da8;

    TESObjectCELL* startloc = apStartCell;
    if (!startloc)
    {
        TES_140d3f900* tes = tes_f;
        startloc = tes->cell;
        if (!startloc)
        {
            uint32_t index = DAT_1436d9b50 >> 1;
            startloc = GridCellArray_Get(tes->gridCells, index, index)->cell;
            if (!startloc)
                goto interior;
        }
    }

    TESObjectCELL_GetCOCPlacementInfo(startloc, &pos, &rot, true);
    if (!startloc)
        goto interior;

    if (startloc != BSTSingletonImplicit_QInstance_3().defaultCell)
    {
        PLAYER_TARGET_LOC loc;
        loc.unk50 = 0.0f;
        loc.unk54 = 0x100;
        loc.unk58 = 1;
        loc.unk10 = nullptr;
        loc.unk00 = nullptr;
        loc.unk08 = nullptr;
        loc.unk30 = 0;
        loc.unk38 = 0;
        loc.unk40 = 0;
        loc.unk48 = BSUntypedPointerHandle_hNull;
        loc.unk4c = BSUntypedPointerHandle_hNull;
        loc.pos24.x = rot.x;
        loc.pos24.y = rot.y;
        loc.pos24.z = rot.z;
        loc.pos18.x = pos.x;
        loc.pos18.y = pos.y;
        loc.pos18.z = pos.z;

        unsigned char flags = startloc->cCellState;
        if (flags & 1)
            loc.unk00 = nullptr;
        else
            loc.unk00 = startloc->unkc8;
        if (flags & 1)
            loc.unk08 = startloc;
        else
            loc.unk08 = nullptr;

        pPlayer_f->RequestPositionPlayer(loc);
        PositionPlayerJob_Run();
        goto finish;
    }

interior:
    if (!startloc)
    {
        startloc = BSTSingletonImplicit_QInstance_3().defaultCell;
        if (!startloc)
            goto finish;
    }
    if ((startloc->cCellState & 1) == 0)
        goto finish;

    TES_LoadInterior(tes_f, startloc, &pos);
    TESObjectCELL_AddReference(startloc, pPlayer_f, false);
    IOManager_LoadQueuedPriority(pIOManager, 5);

finish:
    TESObjectREFR_InitScripts(pPlayer_f);
    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
}

}
}   // namespace f4m_140d3f900

// @f4 0x140d3fd50
// SystemUtilityEventNotificationCallback   main.cpp:2169
namespace f4m_140d3fd60 {
class Main {
public:
    char mainState[0x1d3];
    bool bSignOutPending;
};
class BSSystemUtility {
public:
    enum EVENT_NOTIFICATION { SignOut, FocusChanged, UserChanged, NativeUIOpen = 5, NativeUIClosed, Shutdown, Constrained, Unconstrained };
    char platformState[0xbc];
    bool bLostFocus;
    char userState[0xe4-0xbd];
    bool UserEngaged;
    static BSSystemUtility &QInstance();
    bool GetUserSignedIn() const;
    bool IsEngagedUserSignedOut() const { return UserEngaged && !GetUserSignedIn(); }
};
namespace InterfaceStrings {
    const BSFixedString &QMainMenu();
    const BSFixedString &QPauseMenu();
    const BSFixedString &QConsoleNativeUIMenu();
    const BSFixedString &QLoadingMenu();
}
class UI {public: bool GetMenuOpen(const BSFixedString &);};
enum UI_MESSAGE_TYPE { Open=1, Close=3, UpdateMenu=6 };
class UIMessageQueue { public: void AddMessage(const BSFixedString &,UI_MESSAGE_TYPE); };
class BSUIMessageData {
public:
    static void SendUIStringBoolMessage(const BSFixedString &,UI_MESSAGE_TYPE,const BSFixedString &,bool);
    static void SendUIBoolMessage(const BSFixedString &,UI_MESSAGE_TYPE,bool);
    static void SendUIStringMessage(const BSFixedString &,UI_MESSAGE_TYPE,const BSFixedString &);
};
class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { SaveOnSignOut=1 };
    void QueueSaveLoadTask(QUEUED_TASK);
};
class MenuControls {public: void ForcePauseGame(); void ForceResumeGame();};
class IOManager { public: char ioState[0x1438]; bool bTasksPaused; void Resume(); };
class BSAudioManager { public: void Shutdown(); };
class BSAudio : public BSAudioManager {};
class BSAwardsSystemUtility {
public:
    virtual ~BSAwardsSystemUtility();
    virtual void Initialize();
    virtual void Update();
    virtual void Shutdown();
};
class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility &QInstance();
    bool ValidateUser();
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void Shutdown();
};
class BSThreadStagesManager { public: ~BSThreadStagesManager(); };
class BSTaskletManager {
public:
    static BSTaskletManager &QInstance();
    virtual ~BSTaskletManager();
    virtual void Initialize();
    virtual void Shutdown();
};
class BSBatchRenderer { public: static void KillSDM(); };
class BGSMoviePlayer { public: static void Destroy(); };
namespace JobListManager { void Kill(); }
namespace HavokSystem { void Kill(); }
namespace BSResource { void UnmountGlobalLocations(); }
namespace BSPlatform { class BSBethesdaPlatform {public: void HandleAppConstrained(bool);}; }
extern void AppResourceCaching_Exit();
extern BSAudio &BSAudioManager_QInstance();
extern BSAwardsSystemUtility &BSAwardsSystemUtility_QInstance();
extern void ShutdownModelLoaderAndIOManager();
extern Main *appMain_f;
extern UI *DAT_1458d0898;
extern BGSSaveLoadManager *pSaveLoadManager;
extern MenuControls *DAT_1458d0ad8;
extern UIMessageQueue *DAT_1458d0ac8;
extern bool Main_bSaveDataMenuPauseActive, DAT_14378e630;
extern IOManager *pIOManager;
extern BSThreadStagesManager *DAT_145a6bda0;
extern const BSFixedString MainMenu_UserSignEventFS,MainMenu_RefreshUserNameAndIconFS;
extern BSPlatform::BSBethesdaPlatform *DAT_145a679f0;

// src: PC_PDB_2019 0x140d3fd60
void SystemUtilityEventNotificationCallback(BSSystemUtility::EVENT_NOTIFICATION aeEventNotification) {
    switch (aeEventNotification) {
    case BSSystemUtility::SignOut: {
        appMain_f->bSignOutPending = true;
        UI *ui = DAT_1458d0898;
        if (!ui->GetMenuOpen(InterfaceStrings::QMainMenu())) {
            pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::SaveOnSignOut);
            ui = DAT_1458d0898;
            if (!ui->GetMenuOpen(InterfaceStrings::QPauseMenu()))
                DAT_1458d0ad8->ForcePauseGame();
        }
        break;
    }
    case BSSystemUtility::FocusChanged:
        if (BSSystemUtility::QInstance().bLostFocus) break;
    case BSSystemUtility::UserChanged: {
        UI *ui = DAT_1458d0898;
        if (ui->GetMenuOpen(InterfaceStrings::QMainMenu())) {
            BSUIMessageData::SendUIStringBoolMessage(InterfaceStrings::QMainMenu(),UpdateMenu,MainMenu_UserSignEventFS,
                                                     BSSystemUtility::QInstance().GetUserSignedIn());
        } else if (BSSystemUtility::QInstance().IsEngagedUserSignedOut()) {
            BSUIMessageData::SendUIBoolMessage(InterfaceStrings::QPauseMenu(),UpdateMenu,false);
        }
        break;
    }
    case BSSystemUtility::NativeUIOpen:
        if (UIMessageQueue *queue=DAT_1458d0ac8) queue->AddMessage(InterfaceStrings::QConsoleNativeUIMenu(),Open);
        break;
    case BSSystemUtility::NativeUIClosed:
        if (!Main_bSaveDataMenuPauseActive) {
            if (UIMessageQueue *queue=DAT_1458d0ac8) queue->AddMessage(InterfaceStrings::QConsoleNativeUIMenu(),Close);
        }
        break;
    case BSSystemUtility::Shutdown:
        AppResourceCaching_Exit();
        BGSMoviePlayer::Destroy();
        while (pIOManager && pIOManager->bTasksPaused) pIOManager->Resume();
        BSAudioManager_QInstance().Shutdown();
        BSAwardsSystemUtility_QInstance().Shutdown();
        BSSaveDataSystemUtility::QInstance().Shutdown();
        JobListManager::Kill();
        if (DAT_145a6bda0) {
            DAT_145a6bda0->~BSThreadStagesManager();
            DAT_145a6bda0 = 0;
        }
        ShutdownModelLoaderAndIOManager();
        HavokSystem::Kill();
        BSTaskletManager::QInstance().Shutdown();
        BSBatchRenderer::KillSDM();
        BSResource::UnmountGlobalLocations();
        break;
    case BSSystemUtility::Unconstrained:
        if (BSSystemUtility::QInstance().IsEngagedUserSignedOut()) {
            UI *ui = DAT_1458d0898;
            if (!ui->GetMenuOpen(InterfaceStrings::QLoadingMenu()))
                BSSaveDataSystemUtility::QInstance().ValidateUser();
        }
        if (BSSystemUtility::QInstance().GetUserSignedIn()) {
            UI *ui = DAT_1458d0898;
            if (ui->GetMenuOpen(InterfaceStrings::QMainMenu()))
                BSUIMessageData::SendUIStringMessage(InterfaceStrings::QMainMenu(),UpdateMenu,MainMenu_RefreshUserNameAndIconFS);
            if (DAT_14378e630) DAT_1458d0ad8->ForceResumeGame();
            DAT_145a679f0->HandleAppConstrained(false);
        }
        break;
    case BSSystemUtility::Constrained:
        if (DAT_14378e630) DAT_1458d0ad8->ForcePauseGame();
        DAT_145a679f0->HandleAppConstrained(true);
        break;
    }
}
}   // namespace f4m_140d3fd60

// @f4 0x140d40940
// InitCopyProtection   main.cpp:2843
namespace f4m_140d40950 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLogicalDriveStringsA(unsigned long, char*);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char*);
extern "C" __declspec(dllimport) int _access(const char*, int);
int FormatTextBuffer(char*, uint64_t, const char*, ...);
extern char cFalloutCDDrive;
bool InitCopyProtection()
{
    char drives[0x110];
    char path[0x104];
    GetLogicalDriveStringsA(0x200, drives);
    bool found = false;
    cFalloutCDDrive = 0;
    for (size_t offset = 0; drives[offset]; offset += strlen(drives + offset) + 1) {
        if (cFalloutCDDrive) break;
        const char* drive = drives + offset;
        if (GetDriveTypeA(drive) == 5) {
            FormatTextBuffer(path, sizeof(path), "%sFalloutLauncher.exe", drive);
            if (_access(path, 0) == 0) cFalloutCDDrive = *drive;
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_140d40950

// @f4 0x140d40a30
// MessageBoxA   main.cpp:2919
namespace f4m_140d40a40 {
class BSTimer;
class IMessageBoxCallback;
class MessageMenuManager;

extern void BSTimer_Disable(BSTimer *self);
extern void BSTimer_Enable(BSTimer *self);
extern void * op_new(unsigned __int64 aSize);
extern void MessageMenuManager_Create(MessageMenuManager *self, char const * apHeaderText, char const * apBodyText, IMessageBoxCallback * apCallback, int aWarningContext, char const * apBtn1, char const * apBtn2, char const * apBtn3, char const * apBtn4, bool aEnsureUnique);

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(struct HWND__ *hWnd, const char *lpText, const char *lpCaption, unsigned int uType);

extern bool DAT_14378f248;
extern bool bonlyOnce;
extern void *DAT_145a5f668;
extern bool DAT_1461e0943;
extern bool DAT_1461e0940;
extern MessageMenuManager *DAT_1458d0ae8;
extern const char DAT_142c4bb83[];
extern BSTimer appTimer;
extern const void *DAT_142d3d5e8[];
extern SettingT<GameSettingCollection> pYesText;
extern SettingT<GameSettingCollection> pNoText;
extern SettingT<GameSettingCollection> pYesToAllText;

struct MessageMenuCallback {
    const void *const *vtable;
    int iButton;
};

static __forceinline IMessageBoxCallback *NewMessageMenuCallback()
{
    MessageMenuCallback *pCallback = (MessageMenuCallback *)op_new(sizeof(MessageMenuCallback));
    if (pCallback) {
        pCallback->vtable = DAT_142d3d5e8;
        pCallback->iButton = 0;
    }
    return (IMessageBoxCallback *)pCallback;
}

static __forceinline char GetAutoResult(unsigned int aiType)
{
    char cType = aiType & 0xF;
    switch (cType) {
    case 2:
        return 5;
    default:
        return 6;
    }
}

// src: PC_PDB_2019 0x140d40a40
int MessageBoxA(const char *apText, const char *apCaption, unsigned int aiType)
{
    int iResult = 1;
    if (DAT_14378f248)
        return GetAutoResult(aiType);
    BSTimer_Disable(&appTimer);
    char cType = aiType & 0xF;
    if (bonlyOnce && DAT_145a5f668) {
        bonlyOnce = false;
        const char *pBtn1 = 0;
        const char *pBtn2 = 0;
        const char *pBtn3 = 0;
        switch (cType) {
        case 3:
            pBtn3 = pYesToAllText.uValue.str;
        case 4:
            pBtn1 = pYesText.uValue.str;
            pBtn2 = pNoText.uValue.str;
        }
        if (cType != 0 && cType != 2) {
            MessageMenuManager_Create(DAT_1458d0ae8, DAT_142c4bb83, apText, NewMessageMenuCallback(), 0, pBtn1, pBtn2, pBtn3, 0, false);
        } else if (DAT_1461e0943 && DAT_1461e0940) {
            switch (cType) {
            case 2:
                iResult = 5;
                break;
            case 3:
            case 4:
                iResult = 6;
                break;
            }
        } else {
            iResult = ::MessageBoxA(0, apText, apCaption, aiType);
        }
        bonlyOnce = true;
    } else if (!DAT_1461e0943 || !DAT_1461e0940) {
        iResult = ::MessageBoxA(0, apText, apCaption, aiType);
    }
    BSTimer_Enable(&appTimer);
    return iResult;
}
}   // namespace f4m_140d40a40

// @f4 0x140d40c20
// <lambda_5101354cb9e0de3d76238df520e8ff89>::operator()   main.cpp:3673
namespace f4m_140d40c30 {
typedef uint64_t (*Callback1)(void *);
extern uint32_t Main_iSceneIsComplex;

uint64_t lambda_5101354c_op_call(uint64_t argument1,int64_t *argument2,uint8_t *argument3)
{
  int64_t value1;

  if (((int64_t *)*argument2 == (int64_t *)0x0) ||
      (((value1 = ((Callback1)(*(uint64_t *)(*(int64_t *)*argument2 + 0x460)))((void *)*argument2), value1 == 0 &&
        (*(char *)(*argument2 + 0x10a) != '\x01')) || (*(int64_t *)(*argument2 + 0xb8) == 0)))) {
    *argument3 = 1;
    return 1;
  }
  if (*(char *)(*(int64_t *)(*argument2 + 0xb8) + 0x44) == '\b') {
    Main_iSceneIsComplex = Main_iSceneIsComplex + 1;
    return 1;
  }
  return 1;
}
}   // namespace f4m_140d40c30

// @f4 0x140d40ca0
// <lambda_5101354cb9e0de3d76238df520e8ff89>::<helper_func_cdecl>   main.cpp:3686
namespace f4m_140d40cb0 {
struct FUN_140d40cb0_Marker {
    char unknown0[0x44];
    uint8_t kind;
};

class FUN_140d40cb0_Actor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void Slot08B();
    virtual void* GetOwner();

    char unknownB0[0xb0];
    FUN_140d40cb0_Marker* marker;
    char unknownC0[0x4a];
    uint8_t mode;
};

struct FUN_140d40cb0_Holder {
    FUN_140d40cb0_Actor* actor;

    int lambda_5101354c(uint8_t* fallback);
};

extern uint32_t Main_iSceneIsComplex;

// Counts the actor when it has an owner or is in mode 1 and carries a kind-8 marker; otherwise raises the fallback flag.
int FUN_140d40cb0_Holder::lambda_5101354c(uint8_t* fallback)
{
    if (actor && (actor->GetOwner() || actor->mode == 1)) {
        FUN_140d40cb0_Marker* current = actor->marker;
        if (current) {
            if (current->kind == 8) {
                Main_iSceneIsComplex++;
                return 1;
            }
            return 1;
        }
    }
    *fallback = 1;
    return 1;
}
}   // namespace f4m_140d40cb0

// @f4 0x140d414b0
// <lambda_d5ea5ca569e331b422db2595127d51f8>::operator()   main.cpp:5112
namespace f4m_140d414c0 {
uint32_t TESObjectCELL_GetQueuedRefCount(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_d5ea5ca5_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = TESObjectCELL_GetQueuedRefCount(arg1);
    *reinterpret_cast<uint32_t*>(value1) += result2;
    return 1;
}
}   // namespace f4m_140d414c0

// @f4 0x140d41ca0
// LoadINIsFromPluginFile   main.cpp:7020
namespace f4m_140d41cb0 {
// addr: 0x140d41cb0
// src: reasoned from PC_PDB_2019 0x140d41cb0

void BSTArrayBase_ctor(void* self);
void BSTArrayBase_dtor(void* self);
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayHeapAllocator_dtor(void* self);
void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
void BSFixedString_dtor(void* self);
void PluginsFile_CollectFiles(void* files, bool all);
int lambda_18b5f3b7_op_call(void* loader, void* name);

struct FileArray_140d41cb0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

void LoadINIsFromPluginFile_f()
{
    FileArray_140d41cb0 filenameA;
    char loader[8];
    BSTArrayHeapAllocator_ctor(&filenameA.alloc);
    BSTArrayBase_ctor(&filenameA.base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&filenameA.alloc);
    BSTArrayBase_InitialReserve(&filenameA.base, &functor, 32, 8);
    PluginsFile_CollectFiles(&filenameA, true);
    char* data = static_cast<char*>(filenameA.alloc.data);
    uint32_t n = filenameA.base.size;
    char* it = n == 0 ? 0 : data;
    char* end = n == 0 ? 0 : data + (size_t)n * 8;
    for (; it != end; it += 8) {
        if (lambda_18b5f3b7_op_call(loader, it) != 1)
            break;
    }
    data = static_cast<char*>(filenameA.alloc.data);
    if (data) {
        n = filenameA.base.size;
        if (n) {
            for (size_t left = n; left != 0; --left) {
                BSFixedString_dtor(data);
                data += 8;
            }
        }
        filenameA.alloc.Deallocate();
        filenameA.base.size = 0;
    }
    BSTArrayBase_dtor(&filenameA.base);
    BSTArrayHeapAllocator_dtor(&filenameA.alloc);
}
}   // namespace f4m_140d41cb0

// @f4 0x140d42020
// <lambda_cacd573cbe98f1e23c18d3b1a1bd399f>::operator()   main.cpp:7058
namespace f4m_140d42030 {
void TESDataHandler_RegisterBaseArchivesForFile(void*);
void* BSFixedString_QString(void*);

uint32_t lambda_cacd573c_op_call(void*, void* object)
{
    TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString(object));
    return 1;
}
}   // namespace f4m_140d42030

// @f4 0x140d42050
// <lambda_cacd573cbe98f1e23c18d3b1a1bd399f>::<helper_func_cdecl>   main.cpp:7063
namespace f4m_140d42060 {
void TESDataHandler_RegisterBaseArchivesForFile(void*);
void* BSFixedString_QString();

uint32_t lambda_cacd573c()
{
    TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString());
    return 1;
}
}   // namespace f4m_140d42060

// @f4 0x140d42090
// `anonymous namespace'::AdjustWorldTrans   main.cpp:7085
namespace f4m_140d420a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual __int64 s2();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8();
};

extern unsigned char BSFlattenedBoneTree_ms_RTTI[];
__int64 BSFlattenedBoneTree_AdjustBonesWorldTranslate(__int64, __int64);

static __forceinline void Help_1(__int64& a0, float& v1009, float& v1010, float& v1011, __int64& v1012)
{
    *(float*)((char*)((__int64)(a0)) + 160) = (float)(v1009);
    *(float*)((char*)((__int64)(a0)) + 164) = (float)(v1010);
    *(float*)((char*)((__int64)(a0)) + 168) = (float)(v1011);
    v1012 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
}

void AdjustWorldTrans_f(__int64 a0, __int64 a1)
{
    float v1004;
    float v1005;
    float v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    float v1010;
    float v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1028;
    __int64 v1033;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1074;
    __int64 v1079;
    __int64 v1084;
    if ((__int64)(a0) != (__int64)0) {
        v1004 = (float)(*(float*)((char*)((__int64)(a0)) + 160));
        v1005 = (float)(*(float*)((char*)((__int64)(a1)) + 4));
        v1006 = (float)(*(float*)((char*)((__int64)(a1)) + 8));
        std::atomic_signal_fence(std::memory_order_seq_cst);
        v1007 = (__int64)((__int64)(a1));
        v1008 = (__int64)((__int64)(a0));
        v1009 = (float)(v1004 + (float)*(float*)((char*)((__int64)(a1))));
        v1010 = (float)(v1005 + (float)*(float*)((char*)((__int64)(a0)) + 164));
        v1011 = (float)(v1006 + (float)*(float*)((char*)((__int64)(a0)) + 168));
        Help_1(a0, v1009, v1010, v1011, v1012);
        v1017 = (__int64)((__int64 (*)(float, float, float))(*(__int64*)((char*)(v1012) + 32)))((float)(v1011), (float)(v1010), (float)(v1009));
        v1026 = (__int64)(v1017);
        if (v1017 != (__int64)0) {
            *(__int64*)((char*)(v1008) + 264) |= (__int64)2048;
            *(int*)((char*)(v1008) + 188) = (int)((int)1065353216);
            (*(__int64*)((char*)(v1017)));
            v1028 = (__int64)(v1017);
            v1033 = (__int64)((vc0*)(v1028))->s2();
            v1042 = (__int64)((__int64)BSFlattenedBoneTree_ms_RTTI);
            if (v1033 == v1042) {
                v1043 = (__int64)(v1007);
                v1044 = (__int64)(v1026);
                v1033 = (__int64)BSFlattenedBoneTree_AdjustBonesWorldTranslate((__int64)(v1044), (__int64)(v1043));
            }
            v1057 = (unsigned int)((unsigned int)0);
            if ((unsigned short)(v1057) < (unsigned short)*(unsigned short*)((char*)(v1026) + 306)) {
                do {
                    v1058 = (__int64)(*(__int64*)((char*)(v1026) + 296));
                    v1059 = (__int64)(v1007);
                    v1060 = (__int64)(*(__int64*)((char*)(v1058) + (v1057)*8));
                    AdjustWorldTrans_f((__int64)(v1060), (__int64)(v1059));
                    v1074 = (unsigned int)(*(unsigned short*)((char*)(v1026) + 306));
                    v1057 = (unsigned int)((unsigned int)(v1057) + (unsigned int)1);
                } while ((unsigned int)(v1057) < v1074);
            }
        } else {
            (*(__int64*)((char*)(v1008)));
            v1079 = (__int64)(v1008);
            v1084 = (__int64)((vc1*)(v1079))->s8();
            if (v1084 != (__int64)0) {
                *(__int64*)((char*)(v1008) + 264) |= (__int64)2048;
                *(int*)((char*)(v1008) + 188) = (int)((int)1065353216);
            }
        }
    }
    return;
}
}   // namespace f4m_140d420a0

// @f4 0x140d421b0
// `anonymous namespace'::Main_RegisterPlayerForEvents   main.cpp:7172
namespace f4m_140d421c0 {
// Registers the player object's event sinks.
// src: PDB 1.10.155

extern "C" void BSTEventSource_RegisterSink_2(void* eventSource, void* sink);
extern "C" void BSTEventSource_RegisterSink_3(void* eventSource, void* sink);

// src: PDB 1.10.155
struct EventSinkHolder8
{
    char pad0[8];
    void* eventSink;
};

struct EventSinkHolder20
{
    char pad0[0x20];
    void* eventSink;
};

// src: PDB 1.10.155
struct PlayerCharacter
{
    char pad0[0x578];
    void* positionPlayerEventSource;
    char pad580[0x50];
    void* pickRefUpdateEventSource;
};

extern "C" PlayerCharacter* pPlayer_f;   // pPlayer.m_pObject
extern "C" void* appMain_f;              // appMain
extern "C" void* DAT_1458ceb30;              // MenuTopicManager::pinstanceS
extern "C" void* tes_f;              // tes
extern "C" void* DAT_1458d3308;              // GameVM::pinstanceS
extern "C" void* DAT_1458cee98;              // ProcessLists::pinstanceS
extern "C" void* DAT_145a65b00;              // MultiActivateManager::pinstanceS
extern "C" unsigned char MainSinks_movementAvoidBoxManagerEventAdapter[];    // movementAvoidBoxManagerEventAdapter
extern "C" unsigned char MainSinks_pathManagerPositionPlayerEventAdapter[];    // pathManagerPositionPlayerEventAdapter
extern "C" unsigned char MainSinks_characterCollisionPlayerEventAdapter[];    // characterCollisionPlayerEventAdapter
extern "C" unsigned char DAT_14378f2f8[];    // sleepWaitMovementAdapter sink

void Main_RegisterPlayerForEvents_f()
{
    void* sink;

    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, MainSinks_movementAvoidBoxManagerEventAdapter);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, appMain_f);

    void* menuTopicManager = DAT_1458ceb30;
    if (menuTopicManager != nullptr)
        sink = &((EventSinkHolder8*)menuTopicManager)->eventSink;
    else
        sink = nullptr;
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, sink);

    void* tes = tes_f;
    sink = tes != nullptr ? &((EventSinkHolder8*)tes)->eventSink : nullptr;
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, sink);

    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, MainSinks_pathManagerPositionPlayerEventAdapter);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, MainSinks_characterCollisionPlayerEventAdapter);
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, DAT_14378f2f8);

    void* gameVm = DAT_1458d3308;
    if (gameVm != nullptr)
        sink = &((EventSinkHolder20*)gameVm)->eventSink;
    else
        sink = nullptr;
    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, sink);

    BSTEventSource_RegisterSink_2(&pPlayer_f->positionPlayerEventSource, DAT_1458cee98);

    sink = nullptr;
    void* multiActivateManager = DAT_145a65b00;
    if (multiActivateManager != nullptr)
        sink = &((EventSinkHolder8*)multiActivateManager)->eventSink;
    BSTEventSource_RegisterSink_3(&pPlayer_f->pickRefUpdateEventSource, sink);
}
}   // namespace f4m_140d421c0

// @f4 0x140d42300
// `anonymous namespace'::Main_InitRenderer   main.cpp:7564
#pragma push_macro("CALLBACK")
namespace f4m_140d42310 {
struct HWND__;
struct HINSTANCE__;
struct HICON__;
typedef HWND__* HWND;
typedef HINSTANCE__* HINSTANCE;
typedef HICON__* HICON;
typedef int64_t (__stdcall* WNDPROC)(HWND, unsigned int, uint64_t, int64_t);
typedef int64_t LRESULT;
typedef unsigned int UINT;
typedef uint64_t WPARAM;
typedef int64_t LPARAM;
#define CALLBACK __stdcall

namespace BSGraphics
{
    struct RendererInitOSData
    {
        HWND hWnd;
        HINSTANCE hInstance;
        WNDPROC pWndProc;
        HICON hIcon;
        const char* pClassName;
        unsigned int uiAdapter;
        int bCreateSwapChainRenderTarget;
    };

    struct RendererInitReturn
    {
        HWND hwnd;
    };

    struct ApplicationWindowProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        int iX;
        int iY;
        unsigned int uiRefreshRate;
        bool bFullScreen;
        bool bBorderless;
        bool bVSync;
        unsigned int uiPresentInterval;
    };

    class Renderer
    {
    public:
        bool bSkipNextPresent;
        void (*pClearRenderTargets)();
        void Init(const RendererInitOSData& arOSData, const ApplicationWindowProperties& arWindowProperties, RendererInitReturn& arReturn);
        void Begin(unsigned int auiFlags);
        void End();
    };
}

namespace BSShaderRenderTargets
{
    void Create();
}

LRESULT CALLBACK WinProc(HWND ahWnd, UINT auiMsg, WPARAM awParam, LPARAM alParam);
void ResetScaleformRenderTargets_2();
void BSGraphics_Renderer_Lock(BSGraphics::Renderer* apRenderer);
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* apRenderer);

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void (*DAT_143850ce8)();
extern HINSTANCE DAT_145aa4290;
extern const char* pAppClassName;
extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenWidth;
extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenHeight;
extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosX;
extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosY;
extern SettingT<INIPrefSettingCollection> BSGraphics_bFullScreen;
extern SettingT<INIPrefSettingCollection> BSGraphics_bBorderless;
extern SettingT<INIPrefSettingCollection> BSGraphics_iPresentInterval;

namespace
{
    // src: PC_PDB_2019 0x140d42310
    void Main_InitRenderer(BSGraphics::RendererInitReturn& arRet)
    {
        DAT_143850ce8 = BSShaderRenderTargets::Create;

        BSGraphics::RendererInitOSData osdata;
        osdata.hInstance = DAT_145aa4290;
        osdata.hIcon = NULL;
        osdata.pWndProc = WinProc;
        osdata.uiAdapter = 0;
        osdata.pClassName = pAppClassName;
        osdata.hWnd = NULL;
        osdata.bCreateSwapChainRenderTarget = 1;

        BSGraphics::ApplicationWindowProperties windowdata;
        windowdata.bFullScreen = BSGraphics_bFullScreen.uValue.b;
        windowdata.bBorderless = BSGraphics_bBorderless.uValue.b;
        windowdata.bVSync = BSGraphics_iPresentInterval.uValue.u != 0;
        windowdata.uiWidth = BSGraphics_iINIScreenWidth.uValue.u;
        windowdata.uiHeight = BSGraphics_iINIScreenHeight.uValue.u;
        windowdata.iX = BSGraphics_iINIScreenPosX.uValue.i;
        windowdata.iY = BSGraphics_iINIScreenPosY.uValue.i;
        windowdata.uiPresentInterval = BSGraphics_iPresentInterval.uValue.u;
        if (!windowdata.uiPresentInterval)
            windowdata.uiRefreshRate = 60;
        else
            windowdata.uiRefreshRate = 60 / windowdata.uiPresentInterval;

        memset(&arRet, 0, sizeof(arRet));
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        BSGraphics_gRenderer.Init(osdata, windowdata, arRet);
        BSGraphics_gRenderer.pClearRenderTargets = ResetScaleformRenderTargets_2;
        BSGraphics_gRenderer.Begin(0);
        BSGraphics_gRenderer.End();
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    }
}
}   // namespace f4m_140d42310
#pragma pop_macro("CALLBACK")

// @f4 0x140d42430
// `anonymous namespace'::CheckForNewlyInstalledDLC   main.cpp:8378
namespace f4m_140d42440 {
extern "C" void* BSGameDataSystemUtility_QInstance();
extern "C" void* InterfaceStrings_QLevelUpMenu();
extern "C" bool UI_GetMenuOpen(void* a, void* b);
extern "C" void MessageMenuManager_CreateOKMessage(void* self, const char* a, const char* b, void* callback, int warningType, bool flag);
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1458d0ae8;
extern "C" char MainMenu_AddonsMenuOpen;
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142d3d6a8[];

extern "C" void CheckForNewlyInstalledDLC_f()
{
    void* mgr = BSGameDataSystemUtility_QInstance();
    if (*reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(mgr) + 0x671) == 0) {
        return;
    }
    void* rbx = DAT_1458d0898;
    void* rax = InterfaceStrings_QLevelUpMenu();
    if (UI_GetMenuOpen(rbx, rax)) {
        return;
    }
    if (MainMenu_AddonsMenuOpen != 0) {
        return;
    }
    MessageMenuManager_CreateOKMessage(DAT_1458d0ae8, DAT_142c4bb83, DAT_142d3d6a8, nullptr, 0x14, true);
    void* mgr2 = BSGameDataSystemUtility_QInstance();
    *reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(mgr2) + 0x671) = 0;
}
}   // namespace f4m_140d42440

// @f4 0x140d42510
// <lambda_ae04aed5f9589171f92e9e6be7aa0856>::<helper_func_cdecl>   main.cpp:9839
namespace f4m_140d42520 {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueNodeDetach(void*, void*);

void lambda_ae04aed5_2(void* apArg1)
{
    TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, apArg1);
}
}   // namespace f4m_140d42520

// @f4 0x140d42540
// <lambda_499c699ec48a057e8462d46af3cd5038>::operator()   main.cpp:9840
namespace f4m_140d42550 {
struct Manager_140d42550;
extern Manager_140d42550* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueNodeAttach(Manager_140d42550* manager, void* a, void* b, bool flag1, bool flag2);

void lambda_499c699e_op_call(void* self, void* a, void* b)
{
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, a, b, true, false);
}
}   // namespace f4m_140d42550

// @f4 0x140d42570
// <lambda_499c699ec48a057e8462d46af3cd5038>::<helper_func_cdecl>   main.cpp:9840
namespace f4m_140d42580 {
extern unsigned char* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueNodeAttach(unsigned char* object, void* source, void* destination, uint8_t flag, uint8_t extra);

void lambda_499c699e(void* source, void* destination)
{
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, source, destination, 1, 0);
}
}   // namespace f4m_140d42580

// @f4 0x140d436c0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ForEach<<lambda_18b5f3b710a1f71a9ba7258b056b9e7f> >   bstarray.h:700
namespace f4m_140d436d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_18b5f3b7_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_18b5f3b7_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d436d0

// @f4 0x140d43730
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_774c312478e3f5808debc6c3e76528a0> >   bstarray.h:712
namespace f4m_140d43740 {
class Visitor
{
public:
    uint32_t lambda_774c3124_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_2(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_2(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_774c3124_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d43740

// @f4 0x140d437b0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_ac06c835a74451793c536fc5d018aa1c> >   bstarray.h:712
namespace f4m_140d437c0 {
class Visitor
{
public:
    uint32_t lambda_ac06c835_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_3(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_3(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_ac06c835_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d437c0

// @f4 0x140d43830
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ForEach<<lambda_cacd573cbe98f1e23c18d3b1a1bd399f> >   bstarray.h:700
namespace f4m_140d43840 {
struct BSFixedString {
    void* data;
};

const char* BSFixedString_QString(BSFixedString** str);
void TESDataHandler_RegisterBaseArchivesForFile(const char* text);

struct StringArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class StringOwner {
public:
    int Process();

    StringArray strings;
};

int StringOwner::Process()
{
    BSFixedString** it = 0;
    if (strings.size)
        it = static_cast<BSFixedString**>(strings.data);
    BSFixedString** end = 0;
    if (strings.size)
        end = static_cast<BSFixedString**>(strings.data) + strings.size;
    for (; it != end; ++it) {
        TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString(it));
    }
    return 1;
}
}   // namespace f4m_140d43840

// @f4 0x140d43880
// TES::ForEachBufferedCell<<lambda_d5ea5ca569e331b422db2595127d51f8> >   tes.h:549
namespace f4m_140d43890 {
extern "C" int TES_GetInteriorBufferSize(void* self);
extern "C" int TES_GetExteriorBufferSize(void* self);
extern "C" int TESObjectCELL_GetQueuedRefCount(void* self);

struct Cls_140d43890 {
    uint8_t unk00[0x60];
    void** unk60;
    void** unk68;
};

extern "C" int TES_ForEachBufferedCell(Cls_140d43890* self, int** out)
{
    uint32_t i = 0;
    if (TES_GetInteriorBufferSize(self) != 0) {
        do {
            void* p = self->unk60[i];
            if (p != nullptr) {
                int* counter = *out;
                *counter += TESObjectCELL_GetQueuedRefCount(p);
            }
            ++i;
        } while (i < static_cast<uint32_t>(TES_GetInteriorBufferSize(self)));
    }
    uint32_t j = 0;
    if (TES_GetExteriorBufferSize(self) != 0) {
        do {
            void* p = self->unk68[j];
            if (p != nullptr) {
                int* counter = *out;
                *counter += TESObjectCELL_GetQueuedRefCount(p);
            }
            ++j;
        } while (j < static_cast<uint32_t>(TES_GetExteriorBufferSize(self)));
    }
    return 1;
}
}   // namespace f4m_140d43890

// @f4 0x140d45480
// BSGFxEventBuffer::BSGFxEventBuffer   bsgfxeventbuffer.h:31
namespace f4m_140d45490 {
namespace Scaleform { namespace GFx {

// Event classes used by BSGFxEventBuffer. The layouts follow the original
// headers: a leading event-type word, a one-byte flag or character code, and
// then the per-event payload.

class KeyEvent
{
public:
    int Type;                 // +0x00
    bool IsEnabled;           // +0x04
    int KeyCode;              // +0x08
    unsigned char AsciiCode;  // +0x0c
    int KeyModifiers;         // +0x10
    unsigned char IsRepeat;   // +0x14

    void Clear()
    {
        IsEnabled = false;
        Type = 0;
        KeyCode = 0;
        AsciiCode = 0;
        KeyModifiers = 0;
        IsRepeat = 0;
    }
};

class CharEvent
{
public:
    int Type;                 // +0x00
    unsigned char AsciiCode;  // +0x04
    int KeyCode;              // +0x08
    unsigned char IsRepeat;   // +0x0c

    void Clear()
    {
        AsciiCode = 0;
        Type = 29;
        KeyCode = 0;
        IsRepeat = 0;
    }
};

class MouseEvent
{
public:
    int Type;                 // +0x00
    unsigned char Button;     // +0x04
    float X;                  // +0x08
    float Y;                  // +0x0c
    float Z;                  // +0x10
    int WheelDelta;           // +0x14
    int ButtonState;          // +0x18

    void Clear()
    {
        Button = 0;
        Type = 0;
        WheelDelta = 0;
        Z = 0.0f;
        X = 0.0f;
        Y = 0.0f;
        ButtonState = 0;
    }
};

class GamePadAnalogEvent
{
public:
    int Type;                 // +0x00
    unsigned char PadIndex;   // +0x04
    int PadKeyCode;           // +0x08
    unsigned char IsRepeat;   // +0x0c
    float X;                  // +0x10
    float Y;                  // +0x14

    void Clear()
    {
        PadIndex = 0;
        Type = 18;
        PadKeyCode = 0;
        IsRepeat = 0;
        X = 0.0f;
        Y = 0.0f;
    }
};

}}

class BSGFxEventBuffer
{
public:
    int unk00;                                   // +0x000
    unsigned int uiTopKeyEventIndex;             // +0x004
    unsigned int uiTopCharEventIndex;            // +0x008
    unsigned int uiTopMouseEventIndex;           // +0x00c
    unsigned int uiTopGamePadAnalogEventIndex;   // +0x010
    Scaleform::GFx::KeyEvent KeyEventsA[32];     // +0x014
    Scaleform::GFx::CharEvent CharEventsA[32];   // +0x314
    Scaleform::GFx::MouseEvent MouseEventsA[16]; // +0x514
    Scaleform::GFx::GamePadAnalogEvent GamePadAnalogEventsA[4]; // +0x6d4

    BSGFxEventBuffer();
};

extern BSGFxEventBuffer* DAT_145aa46f8;

// src: PC_PDB_2019 0x140d45490
BSGFxEventBuffer::BSGFxEventBuffer()
{
    DAT_145aa46f8 = this;
    int nChar = 32;
    uiTopKeyEventIndex = 0;
    uiTopCharEventIndex = 0;
    uiTopMouseEventIndex = 0;
    uiTopGamePadAnalogEventIndex = 0;

    int i = 0;
    int nKey = nChar;
    while (--nChar >= 0)
    {
        KeyEventsA[i].Clear();
        ++i;
    }

    i = 0;
    while (--nKey >= 0)
    {
        CharEventsA[i].Clear();
        ++i;
    }

    i = 0;
    int nMouse = 16;
    while (--nMouse >= 0)
    {
        MouseEventsA[i].Clear();
        ++i;
    }

    GamePadAnalogEventsA[0].PadIndex = 0;
    GamePadAnalogEventsA[0].Type = 18;
    GamePadAnalogEventsA[0].PadKeyCode = 0;
    GamePadAnalogEventsA[0].IsRepeat = 0;
    GamePadAnalogEventsA[0].X = 0.0f;
    GamePadAnalogEventsA[0].Y = 0.0f;
    GamePadAnalogEventsA[1].PadIndex = 0;
    GamePadAnalogEventsA[1].Type = 18;
    GamePadAnalogEventsA[1].PadKeyCode = 0;
    GamePadAnalogEventsA[1].IsRepeat = 0;
    GamePadAnalogEventsA[1].X = 0.0f;
    GamePadAnalogEventsA[1].Y = 0.0f;
    BSGFxEventBuffer* self = this;
    self->GamePadAnalogEventsA[2].PadIndex = 0;
    GamePadAnalogEventsA[2].Type = 18;
    GamePadAnalogEventsA[2].PadKeyCode = 0;
    GamePadAnalogEventsA[2].IsRepeat = 0;
    GamePadAnalogEventsA[2].X = 0.0f;
    GamePadAnalogEventsA[2].Y = 0.0f;
    self->GamePadAnalogEventsA[3].PadIndex = 0;
    GamePadAnalogEventsA[3].Type = 18;
    GamePadAnalogEventsA[3].PadKeyCode = 0;
    GamePadAnalogEventsA[3].IsRepeat = 0;
    GamePadAnalogEventsA[3].X = 0.0f;
    GamePadAnalogEventsA[3].Y = 0.0f;
}
}   // namespace f4m_140d45490

// @f4 0x140d45f60
// BSScrapArray<BSTPoint2<int,BSTPointDefaultOps<int> > >::~BSScrapArray<BSTPoint2<int,BSTPointDefaultOps<int> > >
namespace f4m_140d45f70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140d45f70

// @f4 0x140d48d00
// `anonymous namespace'::FindStartingWorld::operator()   main.cpp:7914
namespace f4m_140d48d10 {
extern "C" void BSFixedString_ctor(void* self);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);

struct Cls_140d48d10 {
    void* unk00;
    void* unk08;
};

struct BSFixedString_140d48d10 {
    void* data;
};

extern "C" uint32_t FindStartingWorld_op_call(Cls_140d48d10* self, void* obj)
{
    BSFixedString_140d48d10 str;
    uint32_t result = 1;
    BSFixedString_ctor(&str);
    void** vtbl = *reinterpret_cast<void***>(obj);
    const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0x1d0 / 8])(obj);
    BSFixedString_op_shift_left(&str, name);
    if (str.data == self->unk08) {
        self->unk00 = obj;
        result = 0;
    }
    BSFixedString_dtor(&str);
    return result;
}
}   // namespace f4m_140d48d10

// @f4 0x140d48ee0
// Scaleform::GFx::CharEvent::`default constructor closure'
namespace f4m_140d48ef0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GFx_CharEvent_default_constructor_closure(char* arg0)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x4)) = 0x0;
    *reinterpret_cast<uint32_t*>(arg0) = 0x1D;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0x0;
    *reinterpret_cast<uint8_t*>((arg0 + 0xC)) = 0x0;
}
}   // namespace f4m_140d48ef0

// @f4 0x140d48f00
// Scaleform::GFx::GamePadAnalogEvent::`default constructor closure'
namespace f4m_140d48f10 {
// Layout of the object this routine initializes.
struct InitObject {
    uint32_t kind;
    uint8_t state;
    uint32_t value;
    uint8_t flags;
    uint64_t handle;
};

// Initialize a freshly allocated object to its default state.
void GFx_GamePadAnalogEvent_default_constructor_closure(InitObject* self)
{
    uint8_t& state = self->state;
    state = 0;
    self->kind = 0x12;
    self->value = 0;
    self->flags = 0;
    self->handle = 0;
}
}   // namespace f4m_140d48f10

// @f4 0x140d48f20
// Scaleform::GFx::KeyEvent::`default constructor closure'
namespace f4m_140d48f30 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields4And0And8AndCAnd10And14(uint8_t* fields) {
    fields[4] = 0x0;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    fields[12] = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    fields[20] = 0;
}
}   // namespace f4m_140d48f30

// @f4 0x140d49ca0
// CharacterCollisionMessagePlayerAdapter::`scalar deleting destructor'
namespace f4m_140d49cb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PositionPlayerEvent;

// src: RTTI (BSTEventSink<PositionPlayerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* CharacterCollisionMessagePlayerAdapter_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<PositionPlayerEvent>::CharacterCollisionMessagePlayerAdapter_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49cb0

// @f4 0x140d49ef0
// DoorObstacleAdapter::`scalar deleting destructor'
namespace f4m_140d49f00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESOpenCloseEvent;

// src: RTTI (BSTEventSink<TESOpenCloseEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* DoorObstacleAdapter_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<TESOpenCloseEvent>::DoorObstacleAdapter_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49f00

// @f4 0x140d4a500
// `anonymous namespace'::MessageMenuCallback::`scalar deleting destructor'
namespace f4m_140d4a510 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* MessageMenuCallback_scalar_deleting_destructor(unsigned int flags);
};

void* IMessageBoxCallback::MessageMenuCallback_scalar_deleting_destructor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d4a510

// @f4 0x140d4a5b0
// MovementAvoidBoxEventAdapter::`scalar deleting destructor'
namespace f4m_140d4a5c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PositionPlayerEvent;

// src: RTTI (BSTEventSink<PositionPlayerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* MovementAvoidBoxEventAdapter_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<PositionPlayerEvent>::MovementAvoidBoxEventAdapter_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d4a5c0

// @f4 0x140d4a780
// PathManagerPositionPlayerAdapter::`scalar deleting destructor'
namespace f4m_140d4a790 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPositionPlayerEvent@@@@)
template <>
class BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStartEvent@@@@)
template <>
class BSTEventSink<TESSleepStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStopEvent@@@@)
template <>
class BSTEventSink<TESSleepStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStartEvent@@@@)
template <>
class BSTEventSink<TESWaitStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStopEvent@@@@)
template <>
class BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPathManagerPositionPlayerAdapter@@ and its base classes, in vtable order)
class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>, public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~PathManagerPositionPlayerAdapter() {}
};

// src: RTTI (slot 0 of PathManagerPositionPlayerAdapter's vtable: its scalar deleting destructor, written out). Runs the destructor chain, which
// only restores the five base vtables, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PathManagerPositionPlayerAdapter* object, unsigned int flags)
{
    object->PathManagerPositionPlayerAdapter::~PathManagerPositionPlayerAdapter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d4a790

// @f4 0x140d4a860
// PlayerSleepWaitMovementControllerAdapter::`scalar deleting destructor'
namespace f4m_140d4a870 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPositionPlayerEvent@@@@)
template <>
class BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStartEvent@@@@)
template <>
class BSTEventSink<TESSleepStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStopEvent@@@@)
template <>
class BSTEventSink<TESSleepStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStartEvent@@@@)
template <>
class BSTEventSink<TESWaitStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStopEvent@@@@)
template <>
class BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPlayerSleepWaitMovementControllerAdapter@@ and its base classes, in vtable order)
class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~PlayerSleepWaitMovementControllerAdapter() {}
};

// src: RTTI (slot 0 of PlayerSleepWaitMovementControllerAdapter's vtable: its scalar deleting destructor, written out). Runs the destructor chain, which
// only restores the five base vtables, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerSleepWaitMovementControllerAdapter* object, unsigned int flags)
{
    object->PlayerSleepWaitMovementControllerAdapter::~PlayerSleepWaitMovementControllerAdapter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d4a870

// @f4 0x140d4bcc0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140d4bcd0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140d4bcd0

// @f4 0x140d4bd50
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140d4bd60 {
struct Page_140d4bd60 {
    uint32_t items[32];
    Page_140d4bd60* next;
};

struct ChunkQueue_140d4bd60 {
    uint64_t unk00;
    Page_140d4bd60* head;
    Page_140d4bd60** tailNext;
    Page_140d4bd60* tail;
    Page_140d4bd60* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_140d4bd60(ChunkQueue_140d4bd60* q, bool freePages)
{
    q->curItem += 1;
    Page_140d4bd60* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page_140d4bd60* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_140d4bd60

// @f4 0x140d4ed00
// `anonymous namespace'::InitGameDataThread::IsActive   main.cpp:1293
namespace f4m_140d4ed10 {
void BSThread_Close(char*);
extern char* DAT_145aa42a0;
extern void* imp_WaitForSingleObject;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool InitGameDataThread_IsActive()
{
    char* value1 = DAT_145aa42a0;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x50));
        uint32_t result3 = reinterpret_cast<uint32_t (*)(char*, uint32_t)>(imp_WaitForSingleObject)(value2, 0);
        if (result3 == 0) {
            char* value4 = DAT_145aa42a0;
            BSThread_Close(value4);
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140d4ed10

// @f4 0x140d53340
// `anonymous namespace'::InitGameDataThread::Start   main.cpp:1314
namespace f4m_140d53350 {
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void* DAT_145aa42a0;
extern const void* const DAT_142d3bf18[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void BSThread_ctor(void* thread) throw();
extern bool BSThread_Initialize(void* thread, uint32_t stackSize, const char* name) throw();

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* eventAttributes, int manualReset, int initialState, const char* name);

struct SavedContext_140d53350 {
    uint32_t saved;
};

struct InitGameDataThread_140d53350 {
    const void* const* vtable;
    char baseData[0x48];
    void* startEvent;
};

// addr: 0x140d53350
// src: RTTI InitGameDataThread, PC_PDB_2019 0x140d53350 InitGameDataThread::Start
void InitGameDataThread_Start()
{
    SavedContext_140d53350 context;
    context.saved = etMemContextS;
    etMemContextS = 0x56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    InitGameDataThread_140d53350* thread = (InitGameDataThread_140d53350*)MemoryManager_Allocate(DAT_1438cc980, sizeof(InitGameDataThread_140d53350), 0, false);
    if (thread) {
        BSThread_ctor(thread);
        thread->vtable = DAT_142d3bf18;
        thread->startEvent = CreateEventA(nullptr, 1, 0, nullptr);
    } else {
        thread = nullptr;
    }
    DAT_145aa42a0 = thread;
    BSThread_Initialize(thread, 0x20000, "InitGameDataThread");
    etMemContextS = context.saved;
}
}   // namespace f4m_140d53350

// @f4 0x140d535e0
// `anonymous namespace'::VMInitThread::ThreadProc   main.cpp:1089
namespace f4m_140d535f0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;      // memory manager
extern int DAT_1438cce00;       // memory manager init state
extern void* DAT_1458d3308;
extern char DAT_145abd8f0;

struct ScopedMemoryContext_140d535f0
{
    explicit ScopedMemoryContext_140d535f0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d535f0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_CleanCompactingStore(void* manager, uint32_t arg) throw();
void* GameVM_ctor(void* source) throw();

class InitThread_140d535f0
{
public:
    uint32_t VMInitThread_ThreadProc();

    char pad00[0x50];
    void* event;        // 0x50
};

void BSThread_SetThreadProcessor(InitThread_140d535f0* thread, uint32_t arg) throw();

// Thread body: sets up the shared state under memory context 0x12, then signals the event.
uint32_t InitThread_140d535f0::VMInitThread_ThreadProc()
{
    BSThread_SetThreadProcessor(this, 3);
    ScopedMemoryContext_140d535f0 scope(0x12);
    if (!DAT_1458d3308)
        DAT_1458d3308 = GameVM_ctor(&DAT_145abd8f0);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_CleanCompactingStore(&DAT_1438cc980, 0);
    SetEvent(event);
    return 0;
}
}   // namespace f4m_140d535f0

// @f4 0x140d53d00
// `anonymous namespace'::InitGameDataThread::WaitFinished   main.cpp:1257
namespace f4m_140d53d10 {
struct tagPOINT {
    long x;
    long y;
};

struct tagMSG {
    void* hwnd;
    unsigned int message;
    uint64_t wParam;
    int64_t lParam;
    unsigned long time;
    tagPOINT pt;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(tagMSG* message, void* hwnd, unsigned int filterMin, unsigned int filterMax, unsigned int removeMessage);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const tagMSG* message);
extern "C" __declspec(dllimport) int64_t __stdcall DispatchMessageA(const tagMSG* message);

// A worker whose completion event is waited on while the message pump keeps running.
class BackgroundTask {
public:
    virtual ~BackgroundTask();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* doneEvent;   // 0x50
};

extern BackgroundTask* DAT_145aa42a0;
extern bool DAT_14378e3ac;

// Waits for the background task to finish, pumping window messages meanwhile, then deletes it.
bool InitGameDataThread_WaitFinished()
{
    if (DAT_145aa42a0) {
        while (DAT_145aa42a0 && WaitForSingleObject(DAT_145aa42a0->doneEvent, 0) != 0) {
            Sleep(0);
            tagMSG message;
            memset(&message, 0, sizeof(message));
            DAT_14378e3ac = false;
            while (PeekMessageA(&message, 0, 0, 0, 1)) {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
            DAT_14378e3ac = true;
        }
        delete DAT_145aa42a0;
        DAT_145aa42a0 = 0;
    }
    return true;
}
}   // namespace f4m_140d53d10

// @f4 0x142a9f250
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142a9f260 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9f260()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a9f260

// @f4 0x142a9f350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_142a9f360 {
void destroy_MaxKeyValue_12();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_12()
{
    atexit_f(destroy_MaxKeyValue_12);
}
}   // namespace f4m_142a9f360

// @f4 0x142a9f360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_142a9f370 {
void destroy_MaxKeyValue_13();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_13()
{
    atexit_f(destroy_MaxKeyValue_13);
}
}   // namespace f4m_142a9f370

// @f4 0x142a9f370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9f380 {
void destroy_MaxKeyValue_14();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_14()
{
    atexit_f(destroy_MaxKeyValue_14);
}
}   // namespace f4m_142a9f380

// @f4 0x142a9f380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9f390 {
void destroy_MaxKeyValue_15();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_15()
{
    atexit_f(destroy_MaxKeyValue_15);
}
}   // namespace f4m_142a9f390

// @f4 0x142a9f3d0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9f3e0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a9f3e0

// @f4 0x142a9f430
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f440 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a9f440

// @f4 0x142a9f450
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f460 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a9f460

// @f4 0x142a9f470
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f480 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a9f480

// @f4 0x142a9f490
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f4a0 {
// init_TypeName_6: runs the BSFixedString_ctor one-time setup over its singleton state at
// BGSTypedItem_TypeName_6, then forwards to atexit_f whose result is the return value;
// the second singleton destroy_TypeName_6 travels to that callee in rcx.

extern unsigned char BGSTypedItem_TypeName_6; // singleton state consumed by BSFixedString_ctor
extern unsigned char destroy_TypeName_6; // singleton forwarded to atexit_f

void BSFixedString_ctor(unsigned char* state);
int atexit_f(unsigned char* singleton);

int init_TypeName_6()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_6);
    return atexit_f(&destroy_TypeName_6);
}
}   // namespace f4m_142a9f4a0

// @f4 0x142a9f4b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f4c0 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a9f4c0

// @f4 0x142a9f4d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f4e0 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a9f4e0

// @f4 0x142a9f4f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f500 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a9f500

// @f4 0x142a9f510
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f520 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a9f520

// @f4 0x142a9f530
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f540 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a9f540

// @f4 0x142a9f550
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f560 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a9f560

// @f4 0x142a9f570
// `dynamic initializer for 'Main::hDebugTextReference''   main.cpp:1402
namespace f4m_142a9f580 {
extern int BSUntypedPointerHandle_hNull;
extern int Main_hDebugTextReference;

void init_hDebugTextReference()
{
	Main_hDebugTextReference = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_142a9f580

// @f4 0x142a9f580
// `dynamic initializer for 'Main::sp3DMenuRoot''   main.cpp:1394
namespace f4m_142a9f590 {
void destroy_sp3DMenuRoot();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_sp3DMenuRoot()
{
    atexit_f(destroy_sp3DMenuRoot);
}
}   // namespace f4m_142a9f590

// @f4 0x142a9f590
// `dynamic initializer for 'Main::spFog''   main.cpp:1400
namespace f4m_142a9f5a0 {
void destroy_spFog();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spFog()
{
    atexit_f(destroy_spFog);
}
}   // namespace f4m_142a9f5a0

// @f4 0x142a9f5a0
// `dynamic initializer for 'Main::spMenuRoot''   main.cpp:1393
namespace f4m_142a9f5b0 {
void destroy_spMenuRoot();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spMenuRoot()
{
    atexit_f(destroy_spMenuRoot);
}
}   // namespace f4m_142a9f5b0

// @f4 0x142a9f5b0
// `dynamic initializer for 'Main::spSkyRoot''   main.cpp:1395
namespace f4m_142a9f5c0 {
void destroy_spSkyRoot();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spSkyRoot()
{
    atexit_f(destroy_spSkyRoot);
}
}   // namespace f4m_142a9f5c0

// @f4 0x142a9f5c0
// `dynamic initializer for 'Main::spWeatherRoot''   main.cpp:1396
namespace f4m_142a9f5d0 {
void destroy_spWeatherRoot();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spWeatherRoot()
{
    atexit_f(destroy_spWeatherRoot);
}
}   // namespace f4m_142a9f5d0

// @f4 0x142a9f5d0
// `dynamic initializer for 'Main::spWorldRoot''   main.cpp:1392
namespace f4m_142a9f5e0 {
void destroy_spWorldRoot();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spWorldRoot()
{
    atexit_f(destroy_spWorldRoot);
}
}   // namespace f4m_142a9f5e0

// @f4 0x142a9f5f0
// `anonymous namespace'::`dynamic initializer for 'ComplexWatchRefsA''   main.cpp:3657
namespace f4m_142a9f600 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145aa43a0[];
extern unsigned char DAT_145aa43b0[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_ComplexWatchRefsA();

void init_ComplexWatchRefsA()
{
    BSTArrayHeapAllocator_ctor(DAT_145aa43a0);
    BSTArrayBase_ctor(DAT_145aa43b0);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145aa43a0;
        BSTArrayBase_InitialReserve(DAT_145aa43b0, &tmp, 8 + 2, 8);
    }
    atexit_f(destroy_ComplexWatchRefsA);
}
}   // namespace f4m_142a9f600

// @f4 0x142aa0b00
// MainSinks::`dynamic initializer for 'characterCollisionPlayerEventAdapter''   main.cpp:7071
namespace f4m_142aa0b10 {
void MainSinks_destroy_characterCollisionPlayerEventAdapter();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object MainSinks_characterCollisionPlayerEventAdapter is statically initialised with the CharacterCollisionMessagePlayerAdapter vtable)
// Registers the exit-time destructor of that CharacterCollisionMessagePlayerAdapter object.
int RegisterExitDestructor_CharacterCollisionMessagePlayerAdapter()
{
    return atexit_f(MainSinks_destroy_characterCollisionPlayerEventAdapter);
}
}   // namespace f4m_142aa0b10

// @f4 0x142aa0ba0
// MainSinks::`dynamic initializer for 'doorObstacleAdapter''   main.cpp:7073
namespace f4m_142aa0bb0 {
void MainSinks_destroy_doorObstacleAdapter();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object MainSinks_doorObstacleAdapter is statically initialised with the DoorObstacleAdapter vtable)
// Registers the exit-time destructor of that DoorObstacleAdapter object.
int RegisterExitDestructor_DoorObstacleAdapter()
{
    return atexit_f(MainSinks_destroy_doorObstacleAdapter);
}
}   // namespace f4m_142aa0bb0

// @f4 0x142aa1ce0
// MainSinks::`dynamic initializer for 'movementAvoidBoxManagerEventAdapter''   main.cpp:7069
namespace f4m_142aa1cf0 {
void MainSinks_destroy_movementAvoidBoxManagerEventAdapter();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object MainSinks_movementAvoidBoxManagerEventAdapter is statically initialised with the MovementAvoidBoxEventAdapter vtable)
// Registers the exit-time destructor of that MovementAvoidBoxEventAdapter object.
int RegisterExitDestructor_MovementAvoidBoxEventAdapter()
{
    return atexit_f(MainSinks_destroy_movementAvoidBoxManagerEventAdapter);
}
}   // namespace f4m_142aa1cf0

// @f4 0x142aa1ed0
// `dynamic initializer for 'pPlayer''   main.cpp:1423
namespace f4m_142aa1ee0 {
void destroy_pPlayer();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_pPlayer()
{
    atexit_f(destroy_pPlayer);
}
}   // namespace f4m_142aa1ee0

// @f4 0x142aa2000
// MainSinks::`dynamic initializer for 'pathManagerPositionPlayerEventAdapter''   main.cpp:7070
namespace f4m_142aa2010 {
void MainSinks_destroy_pathManagerPositionPlayerEventAdapter();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object MainSinks_pathManagerPositionPlayerEventAdapter is statically initialised with the PathManagerPositionPlayerAdapter vtable)
// Registers the exit-time destructor of that PathManagerPositionPlayerAdapter object.
int RegisterExitDestructor_PathManagerPositionPlayerAdapter()
{
    return atexit_f(MainSinks_destroy_pathManagerPositionPlayerEventAdapter);
}
}   // namespace f4m_142aa2010

// @f4 0x142aa30c0
// MainSinks::`dynamic initializer for 'sleepWaitMovementAdapter''   main.cpp:7072
namespace f4m_142aa30d0 {
void MainSinks_destroy_sleepWaitMovementAdapter();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object MainSinks_sleepWaitMovementAdapter is statically initialised with the PlayerSleepWaitMovementControllerAdapter vtable)
// Registers the exit-time destructor of that PlayerSleepWaitMovementControllerAdapter object.
int RegisterExitDestructor_PlayerSleepWaitMovementControllerAdapter()
{
    return atexit_f(MainSinks_destroy_sleepWaitMovementAdapter);
}
}   // namespace f4m_142aa30d0

// @f4 0x142aa30d0
// `dynamic initializer for 'spcameraPath''   main.cpp:1609
namespace f4m_142aa30e0 {
void destroy_spcameraPath();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spcameraPath()
{
    atexit_f(destroy_spcameraPath);
}
}   // namespace f4m_142aa30e0

// @f4 0x142bd9780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd9790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bd9790

// @f4 0x142bd9790
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142bd97a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bd97a0

// @f4 0x142bd97a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd97b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bd97b0

// @f4 0x142bd97b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142bd97c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bd97c0

// @f4 0x142bd97c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142bd97d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_13()
{
}
}   // namespace f4m_142bd97d0

// @f4 0x142bd97d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd97e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_14()
{
}
}   // namespace f4m_142bd97e0

// @f4 0x142bd97e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bd97f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_15()
{
}
}   // namespace f4m_142bd97f0

// @f4 0x142bd9810
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''
namespace f4m_142bd9820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bd9820

// @f4 0x142bd9840
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd9850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bd9850

// @f4 0x142bd9850
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bd9860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bd9860

// @f4 0x142bd9860
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd9870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bd9870

// @f4 0x142bd9870
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd9880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bd9880

// @f4 0x142bd9880
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd9890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bd9890

// @f4 0x142bd9890
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd98a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bd98a0

// @f4 0x142bd98a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd98b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bd98b0

// @f4 0x142bd98b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd98c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bd98c0

// @f4 0x142bd98c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd98d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bd98d0

// @f4 0x142bd98d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd98e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bd98e0

// @f4 0x142bd98e0
// `dynamic atexit destructor for 'Main::sp3DMenuRoot''
namespace f4m_142bd98f0 {
struct RefObject_142bd98f0
{
    virtual ~RefObject_142bd98f0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd98f0* Main_sp3DMenuRoot;

void destroy_sp3DMenuRoot()
{
    RefObject_142bd98f0* object = Main_sp3DMenuRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd98f0

// @f4 0x142bd9900
// `dynamic atexit destructor for 'Main::spFog''
namespace f4m_142bd9910 {
struct RefObject_142bd9910
{
    virtual ~RefObject_142bd9910();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9910* Main_spFog;

void destroy_spFog()
{
    RefObject_142bd9910* object = Main_spFog;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9910

// @f4 0x142bd9920
// `dynamic atexit destructor for 'Main::spMenuRoot''
namespace f4m_142bd9930 {
struct RefObject_142bd9930
{
    virtual ~RefObject_142bd9930();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9930* Main_spMenuRoot;

void destroy_spMenuRoot()
{
    RefObject_142bd9930* object = Main_spMenuRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9930

// @f4 0x142bd9940
// `dynamic atexit destructor for 'Main::spSkyRoot''
namespace f4m_142bd9950 {
struct RefObject_142bd9950
{
    virtual ~RefObject_142bd9950();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9950* Main_spSkyRoot;

void destroy_spSkyRoot()
{
    RefObject_142bd9950* object = Main_spSkyRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9950

// @f4 0x142bd9960
// `dynamic atexit destructor for 'Main::spWeatherRoot''
namespace f4m_142bd9970 {
struct RefObject_142bd9970
{
    virtual ~RefObject_142bd9970();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9970* Main_spWeatherRoot;

void destroy_spWeatherRoot()
{
    RefObject_142bd9970* object = Main_spWeatherRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9970

// @f4 0x142bd9980
// `dynamic atexit destructor for 'Main::spWorldRoot''
namespace f4m_142bd9990 {
struct RefObject_142bd9990
{
    virtual ~RefObject_142bd9990();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9990* Main_spWorldRoot;

void destroy_spWorldRoot()
{
    RefObject_142bd9990* object = Main_spWorldRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9990

// @f4 0x142bd99b0
// `anonymous namespace'::`dynamic atexit destructor for 'ComplexWatchRefsA''
namespace f4m_142bd99c0 {
struct WatchRefHandle
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

struct WatchedReference
{
    unsigned char precedingBases[0x20];
    WatchRefHandle handleRef;
};

extern BSTArrayHeapAllocator DAT_145aa43a0;
extern BSTArrayBase DAT_145aa43b0;

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x142bd99c0
void DestroyComplexWatchRefsA()
{
    WatchedReference** entry = static_cast<WatchedReference**>(DAT_145aa43a0.data);
    if (entry != nullptr)
    {
        const uint32_t count = DAT_145aa43b0.size;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                WatchedReference* reference = *entry;
                if (reference != nullptr)
                {
                    WatchRefHandle* handle = &reference->handleRef;
                    if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                        handle->DeleteThis();
                }
                ++entry;
            } while (--remaining != 0);
        }
        DAT_145aa43a0.Deallocate();
        DAT_145aa43b0.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145aa43b0);
    BSTArrayHeapAllocator_dtor(&DAT_145aa43a0);
}
}   // namespace f4m_142bd99c0

// @f4 0x142bd9a40
// PositionPlayerJob::`dynamic atexit destructor for 'JList''
namespace f4m_142bd9a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PositionPlayerJob_JList;
void BSJobs_JobList_dtor(void *object);

void PositionPlayerJob_destroy_JList() { BSJobs_JobList_dtor(&PositionPlayerJob_JList); }
}   // namespace f4m_142bd9a50

// @f4 0x142bda790
// MainSinks::`dynamic atexit destructor for 'characterCollisionPlayerEventAdapter''
namespace f4m_142bda7a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c55790;
extern void* MainSinks_characterCollisionPlayerEventAdapter;

void MainSinks_destroy_characterCollisionPlayerEventAdapter_2()
{
    MainSinks_characterCollisionPlayerEventAdapter = &DAT_142c55790;
}
}   // namespace f4m_142bda7a0

// @f4 0x142bda7a0
// `Main::Swap'::`16'::`dynamic atexit destructor for 'cullHA''
namespace f4m_142bda7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cullHA_f;
void HighActorCuller_dtor(void *object);

void Swap_16_destroy_cullHA_2() { HighActorCuller_dtor(&cullHA_f); }
}   // namespace f4m_142bda7b0

// @f4 0x142bda7d0
// MainSinks::`dynamic atexit destructor for 'doorObstacleAdapter''
namespace f4m_142bda7e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c66350;
extern void* MainSinks_doorObstacleAdapter;

void MainSinks_destroy_doorObstacleAdapter_2()
{
    MainSinks_doorObstacleAdapter = &DAT_142c66350;
}
}   // namespace f4m_142bda7e0

// @f4 0x142bdb1f0
// MainSinks::`dynamic atexit destructor for 'movementAvoidBoxManagerEventAdapter''
namespace f4m_142bdb200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c55790;
extern void* MainSinks_movementAvoidBoxManagerEventAdapter;

void MainSinks_destroy_movementAvoidBoxManagerEventAdapter_2()
{
    MainSinks_movementAvoidBoxManagerEventAdapter = &DAT_142c55790;
}
}   // namespace f4m_142bdb200

// @f4 0x142bdb340
// `dynamic atexit destructor for 'pPlayer''
namespace f4m_142bdb350 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class PlayerCharacter : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<PlayerCharacter> pPlayer;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_pPlayer()
{
    pPlayer.~NiPointer<PlayerCharacter>();
}
}   // namespace f4m_142bdb350

// @f4 0x142bdb430
// MainSinks::`dynamic atexit destructor for 'pathManagerPositionPlayerEventAdapter''
namespace f4m_142bdb440 {
struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class PathManagerPositionPlayerAdapter :
    public BSTEventSink<PositionPlayerEvent>,
    public BSTEventSink<TESSleepStartEvent>,
    public BSTEventSink<TESSleepStopEvent>,
    public BSTEventSink<TESWaitStartEvent>,
    public BSTEventSink<TESWaitStopEvent>
{
};
extern PathManagerPositionPlayerAdapter MainSinks_pathManagerPositionPlayerEventAdapter;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void MainSinks_destroy_pathManagerPositionPlayerEventAdapter_2()
{
    MainSinks_pathManagerPositionPlayerEventAdapter.PathManagerPositionPlayerAdapter::~PathManagerPositionPlayerAdapter();
}
}   // namespace f4m_142bdb440

// @f4 0x142bdbf50
// MainSinks::`dynamic atexit destructor for 'sleepWaitMovementAdapter''
namespace f4m_142bdbf60 {
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
struct PositionPlayerEvent;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class PlayerSleepWaitMovementControllerAdapter :
    public BSTEventSink<TESSleepStartEvent>,
    public BSTEventSink<TESSleepStopEvent>,
    public BSTEventSink<TESWaitStartEvent>,
    public BSTEventSink<TESWaitStopEvent>,
    public BSTEventSink<PositionPlayerEvent>
{
};
extern PlayerSleepWaitMovementControllerAdapter MainSinks_sleepWaitMovementAdapter;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void MainSinks_destroy_sleepWaitMovementAdapter_2()
{
    MainSinks_sleepWaitMovementAdapter.PlayerSleepWaitMovementControllerAdapter::~PlayerSleepWaitMovementControllerAdapter();
}
}   // namespace f4m_142bdbf60

// @f4 0x142bdbfa0
// `Main::RunCameraPath'::`2'::`dynamic atexit destructor for 'spcameraOffsetRef''
namespace f4m_142bdbfb0 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spcameraOffsetRef_f;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void RunCameraPath_2_destroy_spcameraOffsetRef()
{
    spcameraOffsetRef_f.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bdbfb0

// @f4 0x142bdbfd0
// `dynamic atexit destructor for 'spcameraPath''
namespace f4m_142bdbfe0 {
struct RefObject_142bdbfe0
{
    virtual ~RefObject_142bdbfe0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bdbfe0* spcameraPath_f;

void destroy_spcameraPath()
{
    RefObject_142bdbfe0* object = spcameraPath_f;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bdbfe0
