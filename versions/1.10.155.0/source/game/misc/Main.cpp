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

// @f4 0x140d35920
// WinMain   main.cpp:3162
namespace f4m_140d35930 {
extern void* DAT_145aa4290;
extern void* DAT_145aa4298;

uint8_t Main_StartUp(void*);
void Main_Run();
void Main_Shutdown();

int WinMain_f(void* object, void*, void* value2)
{
    DAT_145aa4290 = object;
    DAT_145aa4298 = value2;
    if (Main_StartUp(object) != 0) {
        Main_Run();
        Main_Shutdown();
    }
    return 0;
}
}   // namespace f4m_140d35930

// @f4 0x140d359e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d359f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d359f0

// @f4 0x140d35a30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d35a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d35a40

// @f4 0x140d35aa0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140d35ab0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140d35ab0

// @f4 0x140d35b00
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140d35b10 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140d35b10

// @f4 0x140d35b50
// <lambda_2ccfc5223c2222a1d6c5fdfe4d7417dd>::operator()   aiprocess.h:1380
namespace f4m_140d35b60 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2ccfc522_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140d35b60

// @f4 0x140d35b80
// <lambda_99f846e7e2df8e77870b74d90e47ed16>::operator()   aiprocess.h:1395
namespace f4m_140d35b90 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_99f846e7_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140d35b90

// @f4 0x140d35ba0
// <lambda_f5be4cdff182c6b207c794ff430e216c>::operator()   bgsbasealias.h:166
namespace f4m_140d35bb0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_f5be4cdf_op_call: notify the optional object, then report success.
int lambda_f5be4cdf_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140d35bb0

// @f4 0x140d35bd0
// <lambda_f5be4cdff182c6b207c794ff430e216c>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140d35be0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_f5be4cdf(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140d35be0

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

// @f4 0x140d38ae0
// Main::PostSwapProcess   main.cpp:6029
namespace f4m_140d38af0 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned char u2a;
	char pad2b[0x1a5];
	unsigned char u1d0;
};

extern float DAT_145b5b6d0;
void EyeTrackingService_UpdateEyeTracking(float);
unsigned __int64 PendingHeadTrackQueue_Update(float);
void NonMorphFaceManagement_Update(float);

void Main_PostSwapProcess(Object* apThis)
{
	if (!apThis->u1d0)
	{
	if (!apThis->u2a)
	{
	float v0 = DAT_145b5b6d0;
	EyeTrackingService_UpdateEyeTracking(v0);
	unsigned __int64 r1 = PendingHeadTrackQueue_Update(v0);
	unsigned __int64 v1 = r1;
	NonMorphFaceManagement_Update(v0);
	}
	}
}
}   // namespace f4m_140d38af0

// @f4 0x140d38dd0
// Main::ProcessWindowsMessages   main.cpp:10861
namespace f4m_140d38de0 {
// Pumps the thread's window messages.
void Main_ProcessWindowsMessages() {
    MSG message;
    memset(&message, 0, sizeof(message));
    while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}
}   // namespace f4m_140d38de0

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

// @f4 0x140d39840
// Main::OnIdle_GeneralUpdate   main.cpp:4529
namespace f4m_140d39850 {
void Calendar_Update(char*, float);
void BGSImpactManager_CleanCollisionSoundHistory(char*, char*);
extern char* DAT_1458d0ac0;
extern char* DAT_1459da120;
extern char* Main_spWorldRoot;
extern char* DAT_145b5b6d8;
extern float DAT_145b5b6d0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_OnIdle_GeneralUpdate(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x1D0));
    if (value1 == 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x2A));
        if (value2 == 0) {
            char* value3 = Main_spWorldRoot;
            float value4 = DAT_145b5b6d0;
            char* value5 = *reinterpret_cast<char**>(value3);
            (*reinterpret_cast<void (***)(char*, float)>(value3))[69](value3, value4);
            char* value7 = DAT_1458d0ac0;
            float value8 = DAT_145b5b6d0;
            Calendar_Update(value7, value8);
            char* value10 = DAT_145b5b6d8;
            char* value11 = DAT_1459da120;
            BGSImpactManager_CleanCollisionSoundHistory(value11, value10);
        }
        return;
    }
}
}   // namespace f4m_140d39850

// @f4 0x140d398b0
// Main::OnIdle_TreeUpdate   main.cpp:4555
namespace f4m_140d398c0 {
// Source: disassembly of 0x140d398c0 + PC_PDB_2019 layout (pdb Main) + the map's decorated name of BSTreeManager::Update

class BSCullingProcess;
class BSTreeManager;

// the tree manager singleton's instance pointer
extern BSTreeManager* DAT_1458d0890;

// Game/Misc/BSTreeManager.h (only what is used here)
class BSTreeManager
{
public:
    // src: reasoned name (the singleton accessor; inline in the game). Q14: the call is spelled through the accessor
    // because the game reads the instance after the bool argument and before the camera call, which a direct read of
    // the global does not do (VS2012 then loads it after the call).
    static BSTreeManager* GetSingleton() { return DAT_1458d0890; }

    void Update(BSCullingProcess* apCuller, bool abPaused);   // PC_PDB_2019 0x140695b50
};

// DrawWorld::Q1stPersonCamera (named in the pack; the symbol map has no binding for it)
BSCullingProcess* DrawWorld_QGeometryListCullingProcess();

// Game/Misc/Main.h (PDB size 0x268; only the members used here)
class Main
{
public:
    void OnIdle_TreeUpdate();

    char cData00[0x2a];   // 0x0: what precedes sortedVisibleHighActorsA (0x8), uiLocalMapRenderDelay, bQuitGame .. bReloadContent
    bool bFreezeTime;   // 0x2a
    bool bFreezeNextFrame;   // 0x2b
    char cData2c[0x1a4];   // 0x2c: hWnd .. pPageCache
    bool bInMenuMode;   // 0x1d0
};

// src: PC_PDB_2019 0x140d398c0
void Main::OnIdle_TreeUpdate()
{
    BSTreeManager::GetSingleton()->Update(DrawWorld_QGeometryListCullingProcess(), bInMenuMode || bFreezeTime);
}
}   // namespace f4m_140d398c0

// @f4 0x140d39900
// Main::OnIdle_AI   main.cpp:4630
namespace f4m_140d39910 {
char* TES_GetSkyCell(char*);
void TESObjectCELL_CheckSkyCellActorsProcessLevel(char*);
void ProcessLists_ChangeProcessLevelTempList(char*);
void ProcessLists_UpdateFollowerTempList(char*);
void ProcessLists_ProcessInitPackageLocationsQueue(char*);
void ProcessLists_ProcessInitAnimPositionQueue(char*);
void ProcessLists_ProcessSyncPositionQueue(char*);
void ProcessLists_PopIdleChatterActorList(char*);
void ProcessLists_PopRandomDialogueActorList(char*);
extern char* DAT_1458cee98;
extern char* tes_f;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_OnIdle_AI(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x1D0));
    if (value1 == 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x2A));
        if (value2 == 0) {
            char* value3 = tes_f;
            char* result4 = TES_GetSkyCell(value3);
            if (result4 != 0) {
                TESObjectCELL_CheckSkyCellActorsProcessLevel(result4);
            }
            char* value7 = DAT_1458cee98;
            ProcessLists_ChangeProcessLevelTempList(value7);
            char* value9 = DAT_1458cee98;
            ProcessLists_UpdateFollowerTempList(value9);
            char* value11 = DAT_1458cee98;
            ProcessLists_ProcessInitPackageLocationsQueue(value11);
            char* value13 = DAT_1458cee98;
            ProcessLists_ProcessInitAnimPositionQueue(value13);
            char* value15 = DAT_1458cee98;
            ProcessLists_ProcessSyncPositionQueue(value15);
            char* value17 = DAT_1458cee98;
            ProcessLists_PopIdleChatterActorList(value17);
            char* value19 = DAT_1458cee98;
            ProcessLists_PopRandomDialogueActorList(value19);
        }
        return;
    }
}
}   // namespace f4m_140d39910

// @f4 0x140d399b0
// Main::OnIdle_UpdatePathingAndNavMesh   main.cpp:5391
namespace f4m_140d399c0 {
// src: PC_PDB_2019 0x140d399c0

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" unsigned int DAT_1458cd0c8;
extern "C" char DAT_1458cd0a8[];
extern "C" void QInstance_2_destroy_instance(void);

namespace BSJobs { class JobList; }
extern "C" void BSPathManager_ctor(void*);
extern "C" void BSPathManager_Update(void*, void*);

class Main {
public:
    void OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList* apPhysicsPathingJobList) throw();
    unsigned char pad0[0x2a];
    unsigned char byte2a;
    unsigned char pad2b[0x100];
};

void Main::OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList* apPhysicsPathingJobList) throw()
{
    typedef struct { unsigned int v; } Saved;
    Saved saved;
    saved.v = etMemContextS;
    etMemContextS = 0x4a;

    if (byte2a == 0)
    {
        unsigned int flags = DAT_1458cd0c8;
        if ((flags & 1) == 0)
        {
            DAT_1458cd0c8 = flags | 1;
            BSPathManager_ctor(DAT_1458cd0a8);
            atexit(QInstance_2_destroy_instance);
        }
        BSPathManager_Update(&DAT_1458cd0a8, apPhysicsPathingJobList);
    }

    etMemContextS = saved.v;
}
}   // namespace f4m_140d399c0

// @f4 0x140d39b20
// Main::OnIdle_ScaleLOD   main.cpp:4704
namespace f4m_140d39b30 {
extern "C" void* TES_GetWorldSpace(void* self);
extern "C" void* TESWorldSpace_GetParentWorld(void* self, int a);

extern "C" int Main_iSceneIsComplex;
extern "C" void* tes_f;
extern "C" void* pPlayer_f;
extern "C" float DAT_14378ec60;
extern "C" float DAT_14378ec78;
extern "C" float DAT_14378ec90;
extern "C" float DAT_14378eca8;
extern "C" float DAT_14378ecc0;
extern "C" float DAT_14378ecd8;
extern "C" float DAT_14378ecf0;
extern "C" float DAT_14378ed08;
extern "C" float DAT_14378ed20;
extern "C" float BSFadeNode_fLODFadeOutObjectMult;
extern "C" float BSFadeNode_fLODFadeOutItemMult;
extern "C" float BSFadeNode_fLODFadeOutActorMult;

struct Cls_140d39b30 {
    uint8_t unk00[0xb8];
    void* unk_b8;
};

struct Cls2_140d39b30 {
    uint8_t unk00[0x40];
    uint8_t flags;
};

extern "C" void Main_OnIdle_ScaleLOD()
{
    if (Main_iSceneIsComplex != 0) {
        BSFadeNode_fLODFadeOutObjectMult = DAT_14378ec60;
        BSFadeNode_fLODFadeOutItemMult = DAT_14378ec78;
        BSFadeNode_fLODFadeOutActorMult = DAT_14378ec90;
        return;
    }
    void* p = TES_GetWorldSpace(tes_f);
    if (p != nullptr) {
        void* q = TES_GetWorldSpace(tes_f);
        void* r = TESWorldSpace_GetParentWorld(q, 1);
        if (r != nullptr) {
            BSFadeNode_fLODFadeOutObjectMult = DAT_14378eca8;
            BSFadeNode_fLODFadeOutItemMult = DAT_14378ecc0;
            BSFadeNode_fLODFadeOutActorMult = DAT_14378ecd8;
            return;
        }
    }
    void* g = pPlayer_f;
    if (g != nullptr) {
        Cls_140d39b30* obj = static_cast<Cls_140d39b30*>(g);
        void* c = obj->unk_b8;
        if (c != nullptr) {
            Cls2_140d39b30* c2 = static_cast<Cls2_140d39b30*>(c);
            if ((c2->flags & 1) != 0) {
                BSFadeNode_fLODFadeOutObjectMult = DAT_14378ecf0;
                BSFadeNode_fLODFadeOutItemMult = DAT_14378ed08;
                BSFadeNode_fLODFadeOutActorMult = DAT_14378ed20;
                return;
            }
        }
    }
    BSFadeNode_fLODFadeOutObjectMult = 1.0f;
    BSFadeNode_fLODFadeOutItemMult = 1.0f;
    BSFadeNode_fLODFadeOutActorMult = 1.0f;
}
}   // namespace f4m_140d39b30

// @f4 0x140d39c50
// Main::OnIdle_UpdateMessageBox   main.cpp:4739
namespace f4m_140d39c60 {
// Does nothing (an empty override or callback).
void Main_OnIdle_UpdateMessageBox()
{
}
}   // namespace f4m_140d39c60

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

// @f4 0x140d39d40
// Main::OnIdle_PollControls   main.cpp:4791
namespace f4m_140d39d50 {
extern float DAT_145b5b6d4;
extern void* DAT_1459da218;
extern void* DAT_145a59238;
extern void* DAT_145a5f668;
extern void* DAT_145a5fa60;
extern void* DAT_145a62f40;
void GameUIModel_OnIdle_PollControls(void*);
void Console_ProcessHotkeyManagerInput();
void BSInputDeviceManager_PollInputDevices(void*, float);
void BSInputEventQueue_StartInputProcessing(void*, void*);

void Main_OnIdle_PollControls()
{
    BSInputDeviceManager_PollInputDevices(DAT_145a5f668, DAT_145b5b6d4);
    Console_ProcessHotkeyManagerInput();
    GameUIModel_OnIdle_PollControls(DAT_145a62f40);
    BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_1459da218);
    BSInputEventQueue_StartInputProcessing(DAT_145a5fa60, DAT_145a59238);
}
}   // namespace f4m_140d39d50

// @f4 0x140d39da0
// Main::OnIdle_UpdateAudio   main.cpp:4810
namespace f4m_140d39db0 {
extern float DAT_14378e5e8;
extern void* pPlayer_f;

void BGSAudioMonitors_Update(float);
void TESAudio_DoUpdates();
uint8_t Actor_IsPowerAttacking(void*);
void BSMusicManager_Update();

void Main_OnIdle_UpdateAudio()
{
    BSMusicManager_Update();
    TESAudio_DoUpdates();
    if (pPlayer_f != 0) {
        if (Actor_IsPowerAttacking(pPlayer_f) != 0) {
            BGSAudioMonitors_Update(DAT_14378e5e8);
            return;
        }
    }
    BGSAudioMonitors_Update(0.0f);
}
}   // namespace f4m_140d39db0

// @f4 0x140d39df0
// Main::OnIdle_UpdateProcessLists   main.cpp:4921
namespace f4m_140d39e00 {
extern void* DAT_1458cee98;
extern void* pPlayer_f;
void ProcessLists_UpdateProcessLists(void* p);
void PlayerCharacter_UpdateAutoAimActor(void* p, float f, int z);

struct Obj_140d39e00 {
    char pad[0x2a];
    bool b;
    char pad2[0x1d0 - 0x2b];
    bool a;
    void Main_OnIdle_UpdateProcessLists();
};

void Obj_140d39e00::Main_OnIdle_UpdateProcessLists() {
    if (!a && !b) {
        ProcessLists_UpdateProcessLists(DAT_1458cee98);
        return;
    }
    if (a || b) {
        PlayerCharacter_UpdateAutoAimActor(pPlayer_f, 0.0f, 0);
    }
}
}   // namespace f4m_140d39e00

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

// @f4 0x140d3a030
// Main::OnIdle_UpdateCurrentGridCell   main.cpp:5279
namespace f4m_140d3a040 {
extern "C" uint8_t UpdateCurrentGridCell_PlayerOnFlyingMount(void* self);
extern "C" void TES_UpdateCurrentGridCell(void* a, void* b, uint8_t c, uint32_t d);
extern "C" void* pPlayer_f;
extern "C" void* tes_f;

extern "C" void Main_OnIdle_UpdateCurrentGridCell(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[0x1D0] != 0) {
        return;
    }
    if (p[0x2A] != 0) {
        return;
    }
    if (UpdateCurrentGridCell_PlayerOnFlyingMount(self) != 0) {
        return;
    }
    void* rdx = reinterpret_cast<uint8_t*>(pPlayer_f) + 0xD0;
    void* rcx = tes_f;
    TES_UpdateCurrentGridCell(rcx, rdx, 1, 0);
}
}   // namespace f4m_140d3a040

// @f4 0x140d3a080
// Main::OnIdle_UpdateAnimationsAndEffects   main.cpp:5303
namespace f4m_140d3a090 {
void BSProceduralLightningController_Flush();

void Main_OnIdle_UpdateAnimationsAndEffects(void)
{
    BSProceduralLightningController_Flush();
    return;
}
}   // namespace f4m_140d3a090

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

// @f4 0x140d3a550
// Main::OnIdle_PostThreadsProcess   main.cpp:6051
namespace f4m_140d3a560 {
extern float DAT_14378e5d0;
extern void* TaskQueueInterface_pInstance;
void Script_RunDelayedScriptActionsOnReferences();
void TaskQueueInterface_ProcessQueues(void*, float, int);

void Main_OnIdle_PostThreadsProcess()
{
    Script_RunDelayedScriptActionsOnReferences();
    TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, DAT_14378e5d0 * 0.5f, 8);
}
}   // namespace f4m_140d3a560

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

// @f4 0x140d3b5b0
// Main::RequestQuitGame   main.cpp:11057
namespace f4m_140d3b5c0 {
// An object with a byte flag at +0x24.  src: reasoned name
struct Object {
    char unknown000[0x24];
    uint8_t flag;

    void Main_RequestQuitGame();
};

void InitGameDataThread_WaitFinished(Object* object);

// Runs the shared step, then sets the flag to 1.
void Object::Main_RequestQuitGame()
{
    InitGameDataThread_WaitFinished(this);
    flag = 1;
}
}   // namespace f4m_140d3b5c0

// @f4 0x140d3b6e0
// Main::OnSettingsLoaded   main.cpp:9280
namespace f4m_140d3b6f0 {
extern "C" {
void TESAudio_ApplyAllCategoryPrefSettings();
uint8_t BSAudioManager_QInitialized();
float* TESAudio_QMasterAudioVolumeSetting();
void* BSAudioManager_QInstance();
void BSAudioManager_SetMasterVolume(void* p, float f);
void Rumble_SetRumble(bool b);
void* UserEvents_QMove();
void ControlMap_RemapButton(void* a, void* b, int c, int d);
extern uint8_t DAT_14379a660;
extern uint8_t DAT_143846340;
extern uint8_t DAT_1437827d8;
extern void* DAT_1459da210;
}

extern "C" void Main_OnSettingsLoaded()
{
    TESAudio_ApplyAllCategoryPrefSettings();
    if (BSAudioManager_QInitialized()) {
        float v = TESAudio_QMasterAudioVolumeSetting()[2];
        BSAudioManager_SetMasterVolume(BSAudioManager_QInstance(), v);
    }
    Rumble_SetRumble(DAT_14379a660 && DAT_143846340);
    if (DAT_1437827d8) {
        void* p = DAT_1459da210;
        if (p) {
            ControlMap_RemapButton(p, UserEvents_QMove(), 2, 12);
        }
    }
}
}   // namespace f4m_140d3b6f0

// @f4 0x140d3b780
// Main::OnGameSettingsLoaded   main.cpp:9299
namespace f4m_140d3b790 {
// Does nothing (an empty override or callback).
void Main_OnGameSettingsLoaded()
{
}
}   // namespace f4m_140d3b790

// @f4 0x140d3b790
// Main::OnInitAllFormsStart   main.cpp:9307
namespace f4m_140d3b7a0 {
struct Target;
Target* BSTSingletonImplicit_QInstance();
void BSTEventSource_Notify(Target* target, uint32_t* value);

// Hands the shared target the value 1.
void Main_OnInitAllFormsStart()
{
    uint32_t value = 1;
    BSTEventSource_Notify(BSTSingletonImplicit_QInstance(), &value);
}
}   // namespace f4m_140d3b7a0

// @f4 0x140d3b7c0
// Main::CheckForExit   main.cpp:8870
namespace f4m_140d3b7d0 {
extern "C" {
    void* BSSystemUtility_QInstance();
}

struct TargetObject_140d3b7d0 {
    uint8_t unk00[0xbd];
    uint8_t flag;
};

extern "C" uint8_t Main_CheckForExit() {
    uint8_t result = 0;
    void* rax = BSSystemUtility_QInstance();
    TargetObject_140d3b7d0* self = reinterpret_cast<TargetObject_140d3b7d0*>(rax);

    if (self->flag != 0) {
        result = 1;
    }

    return result;
}
}   // namespace f4m_140d3b7d0

// @f4 0x140d3bee0
// Main::HandlePlayerWaitSleep   main.cpp:9203
namespace f4m_140d3bef0 {
// The four global singleton pointers the notification is forwarded to.  Each is
// loaded into rcx before the corresponding call.
extern void* DAT_145a6ad70;
extern void* DAT_145a6bd90;
extern void* DAT_1458d32f0;
extern void* DAT_145a6ab60;

void Explosion_Manager_Update_2(void* target, double value);
void Hazard_Manager_Update(void* target, double value);
void Projectile_Manager_Update(void* target, double value);
void NonActorMagicCaster_Manager_Update(void* target, double value, int mode);

// Stand-in for the class that owns this forwarding routine: `this` is unused,
// the only explicit argument is the double carried in xmm1.
struct NotificationForwarder {
    void Main_HandlePlayerWaitSleep(double value);
};

void NotificationForwarder::Main_HandlePlayerWaitSleep(double value) {
    Explosion_Manager_Update_2(DAT_145a6ad70, value);
    Hazard_Manager_Update(DAT_145a6bd90, value);
    Projectile_Manager_Update(DAT_1458d32f0, value);
    return NonActorMagicCaster_Manager_Update(DAT_145a6ab60, value, 0);
}
}   // namespace f4m_140d3bef0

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

// @f4 0x140d3c1e0
// Main::ForceFileCacheCallback   main.cpp:8441
namespace f4m_140d3c1f0 {
void* BSAudioManager_QInstance();
void BSAudioManager_KillAll(void*, int, int);

void Main_ForceFileCacheCallback(uint8_t value)
{
    if (value != 0) {
        BSAudioManager_KillAll(BSAudioManager_QInstance(), 0, 1000);
    }
}
}   // namespace f4m_140d3c1f0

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

// @f4 0x140d3c310
// Main::StartLoadGameData   main.cpp:9252
namespace f4m_140d3c320 {
void InitGameDataThread_Start();

void Main_StartLoadGameData(void)
{
    InitGameDataThread_Start();
    return;
}
}   // namespace f4m_140d3c320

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

// @f4 0x140d3c6a0
// Main::WorldRootCamera   main.cpp:6801
namespace f4m_140d3c6b0 {
extern "C" void* Main_spWorldRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_WorldRootCamera() { return ((Obj*)Main_spWorldRoot)->m_v; }
}   // namespace f4m_140d3c6b0

// @f4 0x140d3c6c0
// Main::MenuRootCamera   main.cpp:6811
namespace f4m_140d3c6d0 {
extern "C" void* Main_spMenuRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_MenuRootCamera() { return ((Obj*)Main_spMenuRoot)->m_v; }
}   // namespace f4m_140d3c6d0

// @f4 0x140d3c6e0
// Main::MenuRootCamera3D   main.cpp:6806
namespace f4m_140d3c6f0 {
extern "C" void* Main_sp3DMenuRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_MenuRootCamera3D() { return ((Obj*)Main_sp3DMenuRoot)->m_v; }
}   // namespace f4m_140d3c6f0

// @f4 0x140d3c700
// Main::FreeMenuRootNode   main.cpp:6833
namespace f4m_140d3c710 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* Main_spMenuRoot;

void Main_FreeMenuRootNode()
{
	RefCounted* pObject = Main_spMenuRoot;
	if (pObject)
	{
		Main_spMenuRoot = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140d3c710

// @f4 0x140d3c730
// Main::FreeMenuRootNode3D   main.cpp:6828
namespace f4m_140d3c740 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* Main_sp3DMenuRoot;

void Main_FreeMenuRootNode3D()
{
	RefCounted* pObject = Main_sp3DMenuRoot;
	if (pObject)
	{
		Main_sp3DMenuRoot = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140d3c740

// @f4 0x140d3c760
// Main::CreateMenuRootNode   main.cpp:6822
namespace f4m_140d3c770 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* SceneGraph_ctor(void* self, const char* name, bool a, uint32_t b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* Main_spMenuRoot;
extern "C" const char DAT_142d3d708[];

struct RefCounted_140d3c770 {
    void** vtbl;
    volatile long refCount;
};

extern "C" void Main_CreateMenuRootNode()
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* obj = static_cast<void*>(MemoryManager_Allocate(&DAT_1438cc980, 0x170, 0x10, true));
    if (obj != nullptr) {
        obj = SceneGraph_ctor(obj, DAT_142d3d708, true, 0);
    }
    void* old = Main_spMenuRoot;
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted_140d3c770*>(obj)->refCount);
        }
        Main_spMenuRoot = obj;
        if (old != nullptr) {
            RefCounted_140d3c770* rc = static_cast<RefCounted_140d3c770*>(old);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = rc->vtbl;
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_140d3c770

// @f4 0x140d3c800
// Main::CreateMenuRootNode3D   main.cpp:6816
#pragma push_macro("MemoryManager_140d3c810")
#pragma push_macro("SceneGraph_140d3c810")
namespace f4m_140d3c810 {
// addr: 0x140d3c810
// src: reasoned from PC_PDB_2019 0x140d3c810

#define MemoryManager_140d3c810 MemoryManager
#define SceneGraph_140d3c810 SceneGraph

class NiCamera;

class MemoryManager_140d3c810
{
public:
    static MemoryManager_140d3c810& GetSingleton();
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140d3c810 DAT_1438cc980;

inline MemoryManager_140d3c810& MemoryManager_140d3c810::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiRefObject_140d3c810
{
public:
    virtual ~NiRefObject_140d3c810();
    virtual void DeleteThis();
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        long l = _InterlockedDecrement(&refCount);
        if (l == 0)
            DeleteThis();
    }
    long refCount;
};

class SceneGraph_140d3c810 : public NiRefObject_140d3c810
{
public:
    static void* operator new(size_t auiSize)
    {
        return MemoryManager_140d3c810::GetSingleton().Allocate(auiSize, 0x10, true);
    }
    SceneGraph_140d3c810(const char* apName, bool abCreate, NiCamera* apCamera) throw();
    uint8_t unk[0x170 - 0x10];
};

class SceneGraphPtr_140d3c810
{
public:
    SceneGraphPtr_140d3c810& operator=(SceneGraph_140d3c810* apObject)
    {
        SceneGraph_140d3c810* old = pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (old)
                old->DecRef();
        }
        return *this;
    }
    SceneGraph_140d3c810* pObject;
};

extern SceneGraphPtr_140d3c810 Main_sp3DMenuRoot;

void Main_CreateMenuRootNode3D()
{
    Main_sp3DMenuRoot = new SceneGraph_140d3c810("3DMenu", false, 0);
}
}   // namespace f4m_140d3c810
#pragma pop_macro("MemoryManager_140d3c810")
#pragma pop_macro("SceneGraph_140d3c810")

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

// @f4 0x140d3ca20
// Main::GetCameraRootMultiBound   main.cpp:8777
namespace f4m_140d3ca30 {
char* DrawWorld_QGeometryListCullingProcess(void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* Main_GetCameraRootMultiBound(void* arg0)
{
    char* result1 = DrawWorld_QGeometryListCullingProcess(arg0);
    char* value2 = *reinterpret_cast<char**>((result1 + 0x150));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x30));
    return value3;
}
}   // namespace f4m_140d3ca30

// @f4 0x140d3ca40
// Main::GetCameraPortalGraphEntry   main.cpp:8782
namespace f4m_140d3ca50 {
struct UnkStruct_14006b1f0 {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk150;
};

extern "C" UnkStruct_14006b1f0* DrawWorld_QGeometryListCullingProcess();

extern "C" uint64_t Main_GetCameraPortalGraphEntry()
{
    UnkStruct_14006b1f0* ptr = DrawWorld_QGeometryListCullingProcess();
    return ptr->unk150;
}
}   // namespace f4m_140d3ca50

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

// @f4 0x140d3cb70
// Main::SaveGame   main.cpp:8951
namespace f4m_140d3cb80 {
// Does nothing (an empty override or callback).
void Main_SaveGame()
{
}
}   // namespace f4m_140d3cb80

// @f4 0x140d3cb80
// Main::LoadGame   main.cpp:8957
namespace f4m_140d3cb90 {
// Does nothing (an empty override or callback).
void Main_LoadGame()
{
}
}   // namespace f4m_140d3cb90

// @f4 0x140d3cb90
// Main::Revert   main.cpp:8963
namespace f4m_140d3cba0 {
// Does nothing (an empty override or callback).
void Main_Revert()
{
}
}   // namespace f4m_140d3cba0

// @f4 0x140d3cba0
// Main::ProcessEvent   main.cpp:8884
namespace f4m_140d3cbb0 {
class Main;

int Main_ProcessEvent(const Main*)
{
    return 0;
}
}   // namespace f4m_140d3cbb0

// @f4 0x140d3cbb0
// Main::RequestDeferredLocalMapRender   main.cpp:5719
namespace f4m_140d3cbc0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
void Main_RequestDeferredLocalMapRender(UnknownRecord* record, int value)
{
    record->unk20 = value;
}
}   // namespace f4m_140d3cbc0

// @f4 0x140d3cbc0
// Main::SendUptimeEvent   main.cpp:9173
namespace f4m_140d3cbd0 {
// Does nothing (an empty override or callback).
void Main_SendUptimeEvent()
{
}
}   // namespace f4m_140d3cbd0

// @f4 0x140d3ce00
// Main::Init_UI_Systems   main.cpp:10917
namespace f4m_140d3ce10 {
struct ServiceStorage;
struct Service;

extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint32_t DAT_146541f74;
extern uint32_t DAT_146541f70;
extern ServiceStorage DAT_145aa5010;
extern Service* DAT_1458de410;
Service* BSScaleformManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145aa48d0;
extern Service* DAT_145aa46f8;
Service* BSGFxEventBuffer_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc160;
extern Service* DAT_1459da118;
Service* HelpMessageManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145aa4740;
extern Service* DAT_145a5f668;
Service* BSInputDeviceManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc350;
extern Service* DAT_1458d0ad8;
Service* MenuControls_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc080;
extern Service* DAT_145a59238;
Service* BSIdleInputWatcher_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abd720;
extern Service* DAT_145aa4730;
Service* UI3DSceneManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abd840;
extern Service* DAT_145a73648;
Service* UIBlurManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc110;
extern Service* DAT_145a5f890;
Service* BackgroundScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc140;
extern Service* DAT_145a600f0;
Service* FlatScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc260;
extern Service* DAT_145a60168;
Service* HUDScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc3e0;
extern Service* DAT_145a5fc90;
Service* FavoritesManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc6b0;
extern Service* DAT_145a67e60;
Service* HolotapeDataManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc790;
extern Service* DAT_1458d0af0;
Service* PipboyDataManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145aa5050;
extern Service* DAT_145a67210;
Service* MenuCursor_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc740;
extern Service* DAT_1458d0ae8;
Service* MessageMenuManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc1b0;
extern Service* DAT_145a62f40;
Service* GameUIModel_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abc6e0;
extern Service* DAT_145a675a0;
Service* LooksMenuEventHelper_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abbd70;
extern Service* DAT_1459da218;
Service* PlayerControls_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abd4e0;
extern Service* DAT_1459d9dd0;
Service* PipboyManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145aa5250;
extern Service* DAT_145aa4708;
Service* BSResourceReloadManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145abd870;
extern Service* DAT_1459da208;
Service* UISaveLoadManager_ctor(ServiceStorage* storage);
extern ServiceStorage DAT_145ab37e0;
extern Service* DAT_145a65b00;
Service* MultiActivateManager_ctor(ServiceStorage* storage);

struct CompositeService {
    uintptr_t unknown;
    uint8_t first[16];
    uint8_t second[8];
    uint32_t setting;
    uint32_t reserved;
    uint8_t last[8];
};
extern CompositeService DAT_145abd6d0;
extern CompositeService* DAT_1458d0ae0;

struct EmptyService {
    uintptr_t unknown;
    void* entry;
    uint32_t size;
    uint32_t reserved;
    bool active;
};
extern EmptyService DAT_145abc3c0;
extern EmptyService* DAT_1458e0ae0;
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTValueEventSource_ctor(void*);
void BSScaleformFileOpener_InitSDM();
void Interface3D_Renderer_InitSDM();
void UI3DSceneManager_CreateUICamera(Service*);
void Console_InitSDM();
void MenuCursor_SetCursorBounds(Service*, unsigned, unsigned, unsigned, unsigned);

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    void Restore() const { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: initializes singleton services backed by static storage under a temporary thread context.
void InitializeStaticServices() {
    SavedThreadContext context(0x42);
    BSScaleformFileOpener_InitSDM();
    if (!DAT_1458de410)
        DAT_1458de410 = BSScaleformManager_ctor(&DAT_145aa5010);
    Interface3D_Renderer_InitSDM();
    if (!DAT_145aa46f8)
        DAT_145aa46f8 = BSGFxEventBuffer_ctor(&DAT_145aa48d0);
    if (!DAT_1459da118)
        DAT_1459da118 = HelpMessageManager_ctor(&DAT_145abc160);
    if (!DAT_145a5f668)
        DAT_145a5f668 = BSInputDeviceManager_ctor(&DAT_145aa4740);
    if (!DAT_1458d0ad8)
        DAT_1458d0ad8 = MenuControls_ctor(&DAT_145abc350);
    if (!DAT_145a59238)
        DAT_145a59238 = BSIdleInputWatcher_ctor(&DAT_145abc080);
    if (!DAT_145aa4730)
        DAT_145aa4730 = UI3DSceneManager_ctor(&DAT_145abd720);
    UI3DSceneManager_CreateUICamera(DAT_145aa4730);
    if (!DAT_145a73648)
        DAT_145a73648 = UIBlurManager_ctor(&DAT_145abd840);
    if (!DAT_145a5f890)
        DAT_145a5f890 = BackgroundScreenModel_ctor(&DAT_145abc110);
    if (!DAT_145a600f0)
        DAT_145a600f0 = FlatScreenModel_ctor(&DAT_145abc140);
    if (!DAT_145a60168)
        DAT_145a60168 = HUDScreenModel_ctor(&DAT_145abc260);
    if (!DAT_145a5fc90)
        DAT_145a5fc90 = FavoritesManager_ctor(&DAT_145abc3e0);
    if (!DAT_145a67e60)
        DAT_145a67e60 = HolotapeDataManager_ctor(&DAT_145abc6b0);
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = PipboyDataManager_ctor(&DAT_145abc790);
    if (!DAT_145a67210)
        DAT_145a67210 = MenuCursor_ctor(&DAT_145aa5050);
    if (!DAT_1458d0ae8)
        DAT_1458d0ae8 = MessageMenuManager_ctor(&DAT_145abc740);
    Console_InitSDM();
    if (!DAT_145a62f40)
        DAT_145a62f40 = GameUIModel_ctor(&DAT_145abc1b0);
    if (!DAT_145a675a0)
        DAT_145a675a0 = LooksMenuEventHelper_ctor(&DAT_145abc6e0);
    if (!DAT_1459da218)
        DAT_1459da218 = PlayerControls_ctor(&DAT_145abbd70);
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = PipboyManager_ctor(&DAT_145abd4e0);
    if (!DAT_145aa4708)
        DAT_145aa4708 = BSResourceReloadManager_ctor(&DAT_145aa5250);
    if (!DAT_1459da208)
        DAT_1459da208 = UISaveLoadManager_ctor(&DAT_145abd870);
    if (!DAT_1458d0ae0) {
        DAT_1458d0ae0 = &DAT_145abd6d0;
        BSTArrayHeapAllocator_ctor(DAT_145abd6d0.first);
        BSTArrayBase_ctor(DAT_145abd6d0.second);
        DAT_145abd6d0.setting = BSUntypedPointerHandle_hNull;
        BSTValueEventSource_ctor(DAT_145abd6d0.last);
        DAT_1458d0ae0 = &DAT_145abd6d0;
    }
    if (!DAT_1458e0ae0) {
        DAT_145abc3c0.entry = 0;
        DAT_145abc3c0.size = 0;
        DAT_145abc3c0.active = false;
        DAT_1458e0ae0 = &DAT_145abc3c0;
    }
    if (!DAT_145a65b00)
        DAT_145a65b00 = MultiActivateManager_ctor(&DAT_145ab37e0);
    MenuCursor_SetCursorBounds(DAT_145a67210, 0, 0, DAT_146541f70, DAT_146541f74);

    context.Restore();
}
}   // namespace f4m_140d3ce10

// @f4 0x140d3d1a0
// Main::Shutdown_UI_Systems   main.cpp:10984
namespace f4m_140d3d1b0 {
extern __declspec(thread) uint32_t etMemContextS;

struct CompositeService {
    uintptr_t unknown;
    uint8_t first[16];
    uint8_t second[8];
    uint32_t setting;
    uint32_t reserved;
    uint8_t last[8];
};
struct EmptyService {
    uintptr_t unknown;
    void* entry;
    uint32_t size;
    uint32_t reserved;
    bool active;
};

struct Service {
    virtual ~Service();
};
struct SubobjectService : Service {
    uintptr_t header;
    Service interfacePart;
};
struct EmbeddedService : Service {
    uint8_t member[8];
};
struct Manager {
    virtual void Unknown();
    virtual ~Manager();
};

extern Service* DAT_145a65b00;
extern EmptyService* DAT_1458e0ae0;
extern CompositeService* DAT_1458d0ae0;
extern Service* DAT_1458d0ae8;
extern Service* DAT_1459da208;
extern Service* DAT_145aa4708;
extern Service* DAT_1459d9dd0;
extern Service* DAT_1458d0af0;
extern Service* DAT_145a67e60;
extern Service* DAT_145a5fc90;
extern Service* DAT_1459da218;
extern Service* DAT_145a675a0;
extern Service* DAT_145a62f40;
extern Service* DAT_145a67210;
extern Service* DAT_145a600f0;
extern Service* DAT_145a60168;
extern Service* DAT_145a5f890;
extern Service* DAT_145a73648;
extern Service* DAT_145aa4730;
extern Service* DAT_145a59238;
extern Service* DAT_1458d0ad8;
extern Service* DAT_145a5f668;
extern Manager* DAT_1458d0898;
extern Service* DAT_1458d0ac8;
extern Service* DAT_1459da118;
extern Service* DAT_1458de410;
extern Service* DAT_145aa46f8;

void ConsoleLog_dtor(EmptyService*);
void BSTValueEventSource_dtor(void*);
void BSTArray_dtor(void*);
void MessageMenuManager_dtor(Service*);
void BSResourceReloadManager_dtor(Service*);
void PipboyDataManager_dtor(Service*);
void BSTEventSource_dtor(void*);
void BackgroundScreenModel_dtor(Service*);
void UI3DSceneManager_dtor(Service*);
void MenuControls_dtor(Service*);
void BSInputDeviceManager_dtor(Service*);
void UIMessageQueue_dtor(Service*);
void UI_PreShutdown_ForceCloseAllMenus(Manager*);
void InteractionUtils_KillSDM();
void Workshop_KillSDM();
void Console_KillSDM();
void Interface3D_Renderer_KillSDM();
void BSScaleformFileOpener_KillSDM();

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    void Restore() const { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: tears down the statically allocated services and clears their singleton pointers.
void ShutdownStaticServices() {
    SavedThreadContext context(0x42);
    UI_PreShutdown_ForceCloseAllMenus(DAT_1458d0898);
    InteractionUtils_KillSDM();
    Workshop_KillSDM();
    if (DAT_145a65b00) {
        DAT_145a65b00->~Service();
        DAT_145a65b00 = 0;
    }
    if (DAT_1458e0ae0) {
        ConsoleLog_dtor(DAT_1458e0ae0);
        DAT_1458e0ae0 = 0;
    }
    if (DAT_1458d0ae0) {
        CompositeService* service = DAT_1458d0ae0;
        BSTValueEventSource_dtor(service->last);
        BSTArray_dtor(service->first);
        DAT_1458d0ae0 = 0;
    }
    if (DAT_1458d0ae8) {
        MessageMenuManager_dtor(DAT_1458d0ae8);
        DAT_1458d0ae8 = 0;
    }
    if (DAT_1459da208) {
        DAT_1459da208->~Service();
        DAT_1459da208 = 0;
    }
    if (DAT_145aa4708) {
        BSResourceReloadManager_dtor(DAT_145aa4708);
        DAT_145aa4708 = 0;
    }
    if (DAT_1459d9dd0) {
        DAT_1459d9dd0->~Service();
        DAT_1459d9dd0 = 0;
    }
    if (DAT_1458d0af0) {
        PipboyDataManager_dtor(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
    if (DAT_145a67e60) {
        DAT_145a67e60->~Service();
        DAT_145a67e60 = 0;
    }
    if (DAT_145a5fc90) {
        static_cast<SubobjectService*>(DAT_145a5fc90)->interfacePart.~Service();
        DAT_145a5fc90 = 0;
    }
    if (DAT_1459da218) {
        static_cast<SubobjectService*>(DAT_1459da218)->interfacePart.~Service();
        DAT_1459da218 = 0;
    }
    if (DAT_145a675a0) {
        BSTEventSource_dtor(static_cast<EmbeddedService*>(DAT_145a675a0)->member);
        DAT_145a675a0 = 0;
    }
    if (DAT_145a62f40) {
        DAT_145a62f40->~Service();
        DAT_145a62f40 = 0;
    }
    Console_KillSDM();
    if (DAT_145a67210) {
        static_cast<SubobjectService*>(DAT_145a67210)->interfacePart.~Service();
        DAT_145a67210 = 0;
    }
    if (DAT_145a600f0) {
        DAT_145a600f0->~Service();
        DAT_145a600f0 = 0;
    }
    if (DAT_145a60168) {
        DAT_145a60168->~Service();
        DAT_145a60168 = 0;
    }
    if (DAT_145a5f890) {
        BackgroundScreenModel_dtor(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
    if (DAT_145a73648) {
        DAT_145a73648->~Service();
        DAT_145a73648 = 0;
    }
    if (DAT_145aa4730) {
        UI3DSceneManager_dtor(DAT_145aa4730);
        DAT_145aa4730 = 0;
    }
    if (DAT_145a59238) {
        static_cast<SubobjectService*>(DAT_145a59238)->interfacePart.~Service();
        DAT_145a59238 = 0;
    }
    if (DAT_1458d0ad8) {
        MenuControls_dtor(DAT_1458d0ad8);
        DAT_1458d0ad8 = 0;
    }
    if (DAT_145a5f668) {
        BSInputDeviceManager_dtor(DAT_145a5f668);
        DAT_145a5f668 = 0;
    }
    if (DAT_1458d0898) {
        DAT_1458d0898->~Manager();
        DAT_1458d0898 = 0;
    }
    if (DAT_1458d0ac8) {
        UIMessageQueue_dtor(DAT_1458d0ac8);
        DAT_1458d0ac8 = 0;
    }
    if (DAT_1459da118) {
        static_cast<SubobjectService*>(DAT_1459da118)->interfacePart.~Service();
        DAT_1459da118 = 0;
    }
    DAT_145aa46f8 = 0;
    if (DAT_1458de410) {
        DAT_1458de410->~Service();
        DAT_1458de410 = 0;
    }
    Interface3D_Renderer_KillSDM();
    BSScaleformFileOpener_KillSDM();
    context.Restore();
}
}   // namespace f4m_140d3d1b0

// @f4 0x140d3d4e0
// Main::Init_StreamingInstall   main.cpp:10876
namespace f4m_140d3d4f0 {
char* BSGameStreamUtility_QInstance();
extern uint8_t DAT_14378e4c8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_Init_StreamingInstall()
{
    uint8_t value1 = DAT_14378e4c8;
    char* result2 = BSGameStreamUtility_QInstance();
    char* value3 = *reinterpret_cast<char**>(result2);
    (*reinterpret_cast<void (***)(char*, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t, uint8_t)>(result2))[2](result2, value1, 0, 0, 0, 0, 0x0, 0x0);
}
}   // namespace f4m_140d3d4f0

// @f4 0x140d3d530
// Main::SetCameraFOV   main.cpp:8896
namespace f4m_140d3d540 {
uint64_t BSShaderUtil_SetCameraFOV(uint64_t, float, uint32_t, uint32_t, uint8_t);
uint64_t BSShaderManager_SetFOV(float);

extern uint64_t DAT_1458e2a30;
extern uint64_t Main_spWorldRoot;

uint64_t Main_SetCameraFOV(uint64_t arg1, float arg2)
{
    const uint64_t value1 = DAT_1458e2a30;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x40);
    if (value2 == 1) {
        return value1;
    }
    const uint64_t value3 = Main_spWorldRoot;
    BSShaderUtil_SetCameraFOV(value3, arg2, 0, 0, 1);
    const uint64_t callResult2 = BSShaderManager_SetFOV(arg2);
    return callResult2;
}
}   // namespace f4m_140d3d540

// @f4 0x140d3e1b0
// Main::CleanUpWorld   main.cpp:6575
namespace f4m_140d3e1c0 {
struct SystemA;
struct SystemB;
struct SystemC;
struct SystemD;
struct SystemE;

extern SystemA* BGSTerrainManager_pActiveManager;
extern SystemC* tes_f;
extern SystemD* DAT_1458d32f0;
extern SystemE* DAT_1458d0aa8;

void JobListManager_Reset();
void BGSTerrainManager_UnloadAll(SystemA* system, bool first, bool second);
SystemB* Sky_GetInstance();
void Sky_ResetWeather(SystemB* system);
void TES_UnloadAddonNodes(SystemC* system);
void TES_UnloadDefaultModels(SystemC* system);
void TES_UnPreloadForms(SystemC* system);
void TESQuest_DestroyAliasTestCharacter();
void TESQuest_ClearUnneededChildData();
void Main_ResetTextureUpdate();
void TES_PurgeBufferedCells(SystemC* system);
void Projectile_Manager_ForceCleanup(SystemD* system);
void BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData(SystemE* system);
void BSPrecomputedVisibility_MultiCellVisibilityData_Update(SystemE* system, uint32_t flags);

// Resets a fixed series of global systems in order.
void Main_CleanUpWorld()
{
    JobListManager_Reset();
    if (BGSTerrainManager_pActiveManager)
        BGSTerrainManager_UnloadAll(BGSTerrainManager_pActiveManager, true, true);
    Sky_ResetWeather(Sky_GetInstance());
    TES_UnloadAddonNodes(tes_f);
    TES_UnloadDefaultModels(tes_f);
    TES_UnPreloadForms(tes_f);
    TESQuest_DestroyAliasTestCharacter();
    TESQuest_ClearUnneededChildData();
    Main_ResetTextureUpdate();
    if (tes_f)
        TES_PurgeBufferedCells(tes_f);
    Projectile_Manager_ForceCleanup(DAT_1458d32f0);
    BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData(DAT_1458d0aa8);
    BSPrecomputedVisibility_MultiCellVisibilityData_Update(DAT_1458d0aa8, 0);
}
}   // namespace f4m_140d3e1c0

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

// @f4 0x140d3e470
// Main::BeginScaleformRender   main.cpp:6767
namespace f4m_140d3e480 {
extern void* DAT_1458d0898;
extern unsigned char BSGraphics_gRenderer[];

uint8_t JobListManager_CheckState(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(int, uint32_t);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);
void UI_BeginRender(void*);

void Main_BeginScaleformRender()
{
    if (JobListManager_CheckState(1) != 0) {
        BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
        BSThreadStagesManager_WaitOnThreadStage(0, 1);
        BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    }
    UI_BeginRender(DAT_1458d0898);
}
}   // namespace f4m_140d3e480

// @f4 0x140d3e4c0
// Main::EndScaleformRender   main.cpp:6781
namespace f4m_140d3e4d0 {
struct MenuManager;

extern MenuManager* DAT_1458d0898;

void UI_ScreenSpace_RenderMenus(MenuManager* manager);
void UI_EndRender(MenuManager* manager);

void Main_EndScaleformRender()
{
    UI_ScreenSpace_RenderMenus(DAT_1458d0898);
    return UI_EndRender(DAT_1458d0898);
}
}   // namespace f4m_140d3e4d0

// @f4 0x140d3e4f0
// Main::RenderUIFunc   main.cpp:11076
namespace f4m_140d3e500 {
extern void* DAT_1458d0898;
extern unsigned char BSGraphics_gRenderer[];

uint8_t JobListManager_CheckState(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(int, uint32_t);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);
void UI_BeginRender(void*);
void DrawWorld_Render_UI();

void Main_RenderUIFunc()
{
    if (JobListManager_CheckState(1) != 0) {
        BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
        BSThreadStagesManager_WaitOnThreadStage(0, 1);
        BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    }
    UI_BeginRender(DAT_1458d0898);
    DrawWorld_Render_UI();
}
}   // namespace f4m_140d3e500

// @f4 0x140d3e550
// MainStatus::RegisterForStageEvents   main.cpp:1335
namespace f4m_140d3e560 {
void* BSTSingletonImplicit_QInstance(void*);
void BSTEventSource_RegisterSink(void*, void*);

void MainStatus_RegisterForStageEvents(void* object)
{
    if (object != 0) {
        BSTEventSource_RegisterSink(BSTSingletonImplicit_QInstance(object), object);
    }
}
}   // namespace f4m_140d3e560

// @f4 0x140d3e580
// MainStatus::UnregisterForStageEvents   main.cpp:1341
namespace f4m_140d3e590 {
void* BSTSingletonImplicit_QInstance(void*);
void BSTEventSource_UnregisterSink(void*, void*);

void MainStatus_UnregisterForStageEvents(void* object)
{
    if (object != 0) {
        BSTEventSource_UnregisterSink(BSTSingletonImplicit_QInstance(object), object);
    }
}
}   // namespace f4m_140d3e590

// @f4 0x140d3e5d0
// `anonymous namespace'::WaitOnUIUpdate   main.cpp:997
namespace f4m_140d3e5e0 {
extern unsigned char BSGraphics_gRenderer[];
void BSThreadStagesManager_WaitOnThreadStage(int, int);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);

void WaitOnUIUpdate_f()
{
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    BSThreadStagesManager_WaitOnThreadStage(0, 1);
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
}
}   // namespace f4m_140d3e5e0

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

// @f4 0x140d3ede0
// `anonymous namespace'::Main_InitResourceSystem   main.cpp:7475
namespace f4m_140d3edf0 {
void BSResource_InitSDM(int);
void BSResource_RegisterGlobalPath(const char*);

void Main_InitResourceSystem_f()
{
    BSResource_InitSDM(0);
    BSResource_RegisterGlobalPath("DATA");
}
}   // namespace f4m_140d3edf0

// @f4 0x140d3ee10
// `anonymous namespace'::Main_InitSystemUtilities   main.cpp:7489
namespace f4m_140d3ee20 {
void* BSSystemUtility_QInstance();
void BSSystemUtility_Initialize(void*, int, int, int, uint8_t, uint8_t, int64_t, int64_t);

void Main_InitSystemUtilities_f()
{
    BSSystemUtility_Initialize(BSSystemUtility_QInstance(), 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_140d3ee20

// @f4 0x140d3ee50
// `anonymous namespace'::Main_InitFileCache   main.cpp:7495
namespace f4m_140d3ee60 {
extern "C" uint8_t DAT_14378e660;
extern "C" void* DAT_14378e678;
extern "C" void* DAT_14378e690;
extern "C" void Main_EnableTextureUpdate();
extern "C" void AppResourceCaching_Enable(uint8_t flag);
extern "C" void AppResourceCaching_RegisterFileList(void* ptr);

extern "C" void Main_InitFileCache_f()
{
    uint8_t flag = DAT_14378e660;
    if (flag == 0) {
        Main_EnableTextureUpdate();
        flag = DAT_14378e660;
    }
    AppResourceCaching_Enable(flag);
    AppResourceCaching_RegisterFileList(DAT_14378e678);
    AppResourceCaching_RegisterFileList(DAT_14378e690);
}
}   // namespace f4m_140d3ee60

// @f4 0x140d3eea0
// `anonymous namespace'::Main_InstallNewDLC   main.cpp:7532
namespace f4m_140d3eeb0 {
class FUN_140d3eeb0_Manager
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void SetEnabled(bool enabled); // 0x10
};

struct FUN_140d3eeb0_Other;
extern FUN_140d3eeb0_Other* DAT_1458cf080;
FUN_140d3eeb0_Manager* BSGameDataSystemUtility_QInstance();
void TESDataHandler_AddDownloadedContentToFileList(FUN_140d3eeb0_Other* other);

// Reasoned: enables the manager, then refreshes the other singleton.
void Main_InstallNewDLC_f()
{
    BSGameDataSystemUtility_QInstance()->SetEnabled(true);
    TESDataHandler_AddDownloadedContentToFileList(DAT_1458cf080);
}
}   // namespace f4m_140d3eeb0

// @f4 0x140d3eed0
// `anonymous namespace'::Main_InitArchive   main.cpp:7540
namespace f4m_140d3eee0 {
// src: reasoned name

void Main_RegisterResourceArchives_f();
void* BSTextureStreamer_RefreshFromSources();

void* Main_InitArchive_f()
{
    Main_RegisterResourceArchives_f();
    return BSTextureStreamer_RefreshFromSources();
}
}   // namespace f4m_140d3eee0

// @f4 0x140d3ef50
// `anonymous namespace'::Main_InitStartUpArchive   main.cpp:7546
namespace f4m_140d3ef60 {
struct Type_1436d51c0;

struct Type_1436d51c0
{
	unsigned char u0;
};

extern unsigned __int64 DAT_14378e798;
extern unsigned __int64 DAT_14378e720;
extern unsigned __int64 DAT_14378e6d8;
extern unsigned char DAT_14378ee58;
extern Type_1436d51c0* DAT_1436d51c0;
extern char DAT_142c5bef8[];
void BSResource_RegisterArchiveRetainFileNameList(unsigned __int64);
void BSResource_RegisterArchiveMemoryCacheList(unsigned __int64);
void BSResource_RegisterArchiveList(unsigned __int64, unsigned int, unsigned int);
void BSResource_RegisterPrefixList(Type_1436d51c0*, void*, unsigned int);
void BSTextureStreamer_RefreshFromSources();
void BSResource_RegisterPrefix(void*, void*, unsigned int);

void Main_InitStartUpArchive_f()
{
	BSResource_RegisterArchiveRetainFileNameList(DAT_14378e798);
	BSResource_RegisterArchiveMemoryCacheList(DAT_14378e720);
	BSResource_RegisterArchiveList(DAT_14378e6d8, 0, 0);
	if (DAT_14378ee58)
	{
	Type_1436d51c0* v0 = DAT_1436d51c0;
	if (v0)
	{
	if (v0->u0)
	{
	BSResource_RegisterPrefixList(v0, DAT_142c5bef8, 0);
	BSTextureStreamer_RefreshFromSources();
	return;
	}
	}
	BSResource_RegisterPrefix(DAT_142c5bef8, DAT_142c5bef8, 0);
	}
	BSTextureStreamer_RefreshFromSources();
}
}   // namespace f4m_140d3ef60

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

// @f4 0x140d3fae0
// `anonymous namespace'::Main_InitCompanion   main.cpp:8241
namespace f4m_140d3faf0 {
extern uint8_t DAT_14378e510;
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();
void BSSocket_InitSDM();

void Main_InitCompanion_f()
{
    if (DAT_14378e510 != 0) {
        BSSocket_InitSDM();
        if (DAT_14378e510 != 0) {
            if (DAT_145aa46f0 == 0) {
                BSCompanionAutodiscover_InitSDM();
            }
            if (DAT_145a5fe10 == 0) {
                PipboyCompanionService_InitSDM();
                return;
            }
        }
    }
}
}   // namespace f4m_140d3faf0

// @f4 0x140d3fb30
// `anonymous namespace'::Main_InitCompanionServices   main.cpp:8265
namespace f4m_140d3fb40 {
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();

void Main_InitCompanionServices_f()
{
    if (DAT_145aa46f0 == 0) {
        BSCompanionAutodiscover_InitSDM();
    }
    if (DAT_145a5fe10 == 0) {
        PipboyCompanionService_InitSDM();
    }
}
}   // namespace f4m_140d3fb40

// @f4 0x140d3fb70
// `anonymous namespace'::Main_ShutdownCompanionServices   main.cpp:8286
namespace f4m_140d3fb80 {
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void PipboyCompanionService_KillSDM();
void BSCompanionAutodiscover_KillSDM();
void BSSocket_KillSDM();

void Main_ShutdownCompanionServices_f()
{
    if (DAT_145aa46f0 != 0) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (DAT_145a5fe10 != 0) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}
}   // namespace f4m_140d3fb80

// @f4 0x140d3fbb0
// `anonymous namespace'::Main_OnCompanionEnabledSettingChanged   main.cpp:8312
namespace f4m_140d3fbc0 {
extern "C" void BSCompanionAutodiscover_KillSDM();
extern "C" void BSSocket_KillSDM();
extern "C" void PipboyCompanionService_KillSDM();
extern "C" void* DAT_145aa46f0;
extern "C" void* DAT_145a5fe10;

extern "C" void Main_OnCompanionEnabledSettingChanged_f(void* self)
{
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 8) != 0) {
        return;
    }
    if (DAT_145aa46f0 != nullptr) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (DAT_145a5fe10 != nullptr) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}
}   // namespace f4m_140d3fbc0

// @f4 0x140d3fbf0
// InitTESThread::ThreadProc   main.cpp:8829
namespace f4m_140d3fc00 {
void Main_InitTES(char*, char*);
void BSThread_Exit(char*, uint32_t);
void BSGraphics_Renderer_SetContext(char*, uint32_t);
extern char BSGraphics_gRenderer[];
extern char* appMain_f;
extern char* Main_spWorldRoot;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t InitTESThread_ThreadProc(char* arg0)
{
    BSGraphics_Renderer_SetContext(BSGraphics_gRenderer, 0);
    char* value2 = Main_spWorldRoot;
    char* value3 = appMain_f;
    Main_InitTES(value3, value2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x48)) = 0x0;
    BSThread_Exit(arg0, 0);
    return 0;
}
}   // namespace f4m_140d3fc00

// @f4 0x140d3fc40
// InitTESThread::WaitFinished   main.cpp:8844
namespace f4m_140d3fc50 {
extern bool DAT_14378e3ac;

struct MessagePump {
    void InitTESThread_WaitFinished();

    uint8_t unk00[0x48];
    volatile bool running;
};

// Pumps window messages while the pump is running.
void MessagePump::InitTESThread_WaitFinished() {
    while (running) {
        Sleep(0);
        MSG message;
        memset(&message, 0, sizeof(message));
        DAT_14378e3ac = false;
        while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
        DAT_14378e3ac = true;
    }
}
}   // namespace f4m_140d3fc50

// @f4 0x140d3fd00
// ShutdownModelLoaderAndIOManager   main.cpp:2150
namespace f4m_140d3fd10 {
// ShutdownModelLoaderAndIOManager  // src: PDB 1.10.155
extern unsigned __int64 DAT_1458cee90; // ModelLoader singleton instance  // src: PDB 1.10.155
extern unsigned __int64 pIOManager; // IOManager instance  // src: PDB 1.10.155

void ModelLoader_Shutdown(unsigned __int64); // ModelLoader::Shutdown
void IOManager_Shutdown(unsigned __int64); // IOManager::Shutdown
void IOManager_Pause(unsigned __int64); // IOManager::Pause

void ShutdownModelLoaderAndIOManager()
{
    unsigned __int64 ioManager = pIOManager;
    if (ioManager != 0)
    {
        IOManager_Pause(ioManager);
        ioManager = pIOManager;
    }

    unsigned __int64 modelLoader = DAT_1458cee90;
    if (modelLoader != 0)
    {
        ModelLoader_Shutdown(modelLoader);
        ioManager = pIOManager;
    }

    if (ioManager != 0)
        IOManager_Shutdown(ioManager);
}
}   // namespace f4m_140d3fd10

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

// @f4 0x140d400b0
// SystemUtilitySaveDataEventCallback   main.cpp:2347
namespace f4m_140d400c0 {
char* InterfaceStrings_QConsoleNativeUIMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char* DAT_1458d0ac8;
extern uint8_t Main_bSaveDataMenuPauseActive;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SystemUtilitySaveDataEventCallback_f(int32_t arg0)
{
    if (arg0 >= 0) {
        if (arg0 > 1) {
            if (arg0 == 2) {
                uint8_t value4 = Main_bSaveDataMenuPauseActive;
                if (value4 != 0) {
                    char* value5 = DAT_1458d0ac8;
                    if (value5 != 0) {
                        char* result6 = InterfaceStrings_QConsoleNativeUIMenu();
                        UIMessageQueue_AddMessage(value5, result6, 3);
                        Main_bSaveDataMenuPauseActive = 0;
                        return;
                    }
                    return;
                }
            }
        } else {
            uint8_t value1 = Main_bSaveDataMenuPauseActive;
            if (value1 == 0) {
                char* value2 = DAT_1458d0ac8;
                if (value2 != 0) {
                    Main_bSaveDataMenuPauseActive = 1;
                    char* result3 = InterfaceStrings_QConsoleNativeUIMenu();
                    UIMessageQueue_AddMessage(value2, result3, 1);
                }
                return;
            }
        }
    }
}
}   // namespace f4m_140d400c0

// @f4 0x140d40160
// SystemUtilityDialogIdleCallback   main.cpp:2378
namespace f4m_140d40170 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int SystemUtilityDialogIdleCallback_2()
{
    return 0;
}
}   // namespace f4m_140d40170

// @f4 0x140d40830
// `anonymous namespace'::ShaderTimer   main.cpp:2701
namespace f4m_140d40840 {
// `anonymous namespace'::ShaderTimer(int iDelta, bool abMenuMode)
// src: PC_PDB_2019 0x140d40840 (Game/Misc/Main.cpp)
// The time value a shader timer source reads: frame count, two engine timers (zero in menu mode),
// the millisecond clock in seconds, or the game hour in seconds.

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    float GetHour() const { return Calendar_GetHour(); }
    float Calendar_GetHour() const;   // GetHour (not bound yet)
};

extern Calendar* DAT_1458d0ac0;            // Calendar::pinstanceS
extern unsigned int uiframeCount_f;         // uiframeCount
extern float DAT_145b5b6d0;
extern float DAT_145b5b6d4;
extern unsigned __int64 DAT_145b5b6d8;

namespace
{
    float ShaderTimer(int iDelta, bool abMenuMode)
    {
        if (iDelta == 4)
            return (float)uiframeCount_f++;
        if (iDelta == 3)
            return DAT_145b5b6d4;
        if (iDelta == 2)
        {
            if (abMenuMode)
                return 0.0f;
            return (float)DAT_145b5b6d8 * 0.001f;
        }
        if (iDelta == 1)
        {
            if (abMenuMode)
                return 0.0f;
            return DAT_145b5b6d0;
        }
        if (iDelta == 0)
        {
            float fSeconds;
            if (DAT_1458d0ac0)
                fSeconds = DAT_1458d0ac0->GetHour() * 60.0f * 60.0f;
            else
                fSeconds = 0.0f;
            return fSeconds;
        }
        return 0.0f;
    }
}
}   // namespace f4m_140d40840

// @f4 0x140d40900
// `anonymous namespace'::ShaderGarbageCollectorAdd   main.cpp:2739
namespace f4m_140d40910 {
uint64_t NiObjectGarbage_Add(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140d40910_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t ShaderGarbageCollectorAdd_f(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    if (!(arg1 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg1)->value);
    }
    const uint64_t callResult231 = NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (value281 == 0) {
        return callResult231;
    } else {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (atomicValue381 != 0) {
            return callResult231;
        } else {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            const uint64_t callResult471 = reinterpret_cast<DispatchInterface140d40910_2f*>(value281)->Invoke();
            return callResult471;
        }
    }
}
}   // namespace f4m_140d40910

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

// @f4 0x140d40bf0
// `anonymous namespace'::NoWin32FaultHandler   main.cpp:3064
namespace f4m_140d40c00 {
// Same code as 0x142302720 (matched). Original name unknown.
int NoWin32FaultHandler_2(void* self) { return 1; }
}   // namespace f4m_140d40c00

// @f4 0x140d40c00
// `anonymous namespace'::ResetScaleformRenderTargets   main.cpp:3069
namespace f4m_140d40c10 {
class BSScaleformRenderer
{
public:
    void ClearRenderTargets();
};
struct ScaleformManagerInstance
{
    uint64_t unk00, unk08, unk10;
    BSScaleformRenderer* renderer;  // 0x18
};
extern ScaleformManagerInstance* DAT_1458de410;     // the Scaleform manager

// Renderer callback installed by Main_InitRenderer: clears the render targets of the interface.
void ResetScaleformRenderTargets_f()
{
    if (DAT_1458de410)
        DAT_1458de410->renderer->ClearRenderTargets();
}
}   // namespace f4m_140d40c10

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

// @f4 0x140d40d30
// `anonymous namespace'::UpdateSaveLoadQueue   main.cpp:3692
namespace f4m_140d40d40 {
extern void* DAT_1458d0888;
extern void* pSaveLoadManager;
void BGSDynamicPersistenceManager_DemoteQueuedActors(void*);
void BGSSaveLoadManager_UpdateQueuedTasks(void*);

void UpdateSaveLoadQueue_f()
{
    BGSDynamicPersistenceManager_DemoteQueuedActors(DAT_1458d0888);
    BGSSaveLoadManager_UpdateQueuedTasks(pSaveLoadManager);
}
}   // namespace f4m_140d40d40

// @f4 0x140d40d60
// PositionPlayerJob::JobFn   main.cpp:3740
namespace f4m_140d40d70 {
struct Object;

struct Object
{
	unsigned char u0;
};

extern unsigned __int64 pPlayer_f;
unsigned char PlayerCharacter_HandlePositionPlayerRequest(unsigned __int64);

void PositionPlayerJob_JobFn(Object* apThis)
{
	unsigned char r0 = PlayerCharacter_HandlePositionPlayerRequest(pPlayer_f);
	unsigned __int64 v0 = r0;
	apThis->u0 = (unsigned char)v0;
}
}   // namespace f4m_140d40d70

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

// @f4 0x140d424c0
// `anonymous namespace'::ThreadEntryFunc   main.cpp:9268
namespace f4m_140d424d0 {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_SetContext(void*, int);
void hknpBSWorld_RegisterDeferredCommandThread();

void ThreadEntryFunc_f()
{
    BSGraphics_Renderer_SetContext(BSGraphics_gRenderer, 0);
    hknpBSWorld_RegisterDeferredCommandThread();
}
}   // namespace f4m_140d424d0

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

// @f4 0x140d425c0
// <lambda_238b831309829a0ff20abda34a31cc2a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d425d0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_238b8313_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d425d0

// @f4 0x140d42640
// <lambda_27bec282a8b983c03e42e348e2d810ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d42650 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_27bec282_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42650

// @f4 0x140d426c0
// <lambda_c2a5c3a41cac73323cd2de3c243e8062>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d426d0 {
extern unsigned char* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c2a5c3a4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d08a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d426d0

// @f4 0x140d42740
// <lambda_f1fa02b40732e3e77df6d92c74d4463c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d42750 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f1fa02b4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42750

// @f4 0x140d427c0
// <lambda_15a9bc91d8f94cb100097aa612c55f31>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d427d0 {
extern unsigned char* DAT_1458d08a8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_15a9bc91_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458d08a8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d427d0

// @f4 0x140d42840
// <lambda_7349a79bfbcd45c0f1ae0493e52c0df5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d42850 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_6(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7349a79b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_6(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42850

// @f4 0x140d428c0
// <lambda_da074075c29b4d63d28928c6c793b89d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d428d0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_7(void* apList, void* apObject, unsigned int auiValue);

bool lambda_da074075_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_7(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d428d0

// @f4 0x140d42950
// <lambda_0a80aee67505eeb9f1ca7e743bf67178>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0a80aee6_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42960

// @f4 0x140d429a0
// <lambda_0a80aee67505eeb9f1ca7e743bf67178>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d429b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0a80aee6(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d429b0

// @f4 0x140d42a20
// <lambda_39a1ae92319441b60930946d9c21a64e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42a30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_39a1ae92_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d42a30

// @f4 0x140d42a40
// <lambda_39a1ae92319441b60930946d9c21a64e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42a50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_39a1ae92(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d42a50

// @f4 0x140d42b50
// <lambda_80c0d8a5418adb93ac1d5b66c7e772d0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42b60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80c0d8a5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42b60

// @f4 0x140d42ba0
// <lambda_80c0d8a5418adb93ac1d5b66c7e772d0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80c0d8a5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42bb0

// @f4 0x140d42c20
// <lambda_c3d5019208b773353995dcbe9e6c9842>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42c30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d42c30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d42c30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d42c30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140d42c30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c3d50192_op_call(void* context, Entry140d42c30** item)
{
    EntryManager140d42c30* manager = DAT_1458cd0a0;
    Entry140d42c30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d42c30

// @f4 0x140d42c70
// <lambda_c3d5019208b773353995dcbe9e6c9842>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c3d50192(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42c80

// @f4 0x140d42cf0
// <lambda_4f38cc69d14495c5c569784fe5da64c7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42d00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d42d00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d42d00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d42d00* DAT_1458d08a8;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_4(void* list, Entry140d42d00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4f38cc69_op_call(void* context, Entry140d42d00** item)
{
    EntryManager140d42d00* manager = DAT_1458d08a8;
    Entry140d42d00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_4(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d42d00

// @f4 0x140d42d40
// <lambda_4f38cc69d14495c5c569784fe5da64c7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_4(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4f38cc69(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_4(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42d50

// @f4 0x140d42dc0
// <lambda_175850e747ecb0ca07a57ea7f0c2b8c1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42dd0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_175850e7_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140d42dd0

// @f4 0x140d42de0
// <lambda_175850e747ecb0ca07a57ea7f0c2b8c1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42df0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_175850e7(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140d42df0

// @f4 0x140d42e10
// <lambda_4dd279542019435e59d7487989670ffb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42e20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_4dd27954_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140d42e20

// @f4 0x140d42e30
// <lambda_4dd279542019435e59d7487989670ffb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42e40 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* apManager, void* apArg);

bool lambda_4dd27954(void* apArg)
{
	BSResource_EntryDB_Force_3(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140d42e40

// @f4 0x140d42e80
// <lambda_108ae921c5ebca26a1483249e16ca95a>::operator()   aiprocess.h:1441
namespace f4m_140d42e90 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_108ae921_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140d42e90

// @f4 0x140d42ec0
// <lambda_af76e864a5bb5d9087d47fe586dea777>::operator()   aiprocess.h:1453
namespace f4m_140d42ed0 {
void BSTArray_Add_2(void* apArg1);

int lambda_af76e864_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140d42ed0

// @f4 0x140d42f00
// <lambda_466bf4bc601b366f8520f6164ba77f56>::operator()   aiprocess.h:1441
namespace f4m_140d42f10 {
struct Form_140d42f10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140d42f10
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140d42f10** form);

struct Functor_140d42f10
{
    const uint8_t* formType;
    Collector_140d42f10** collector;

    uint32_t operator()(Form_140d42f10** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_466bf4bc_op_call(Functor_140d42f10* self, Form_140d42f10** form)
{
    return (*self)(form);
}
}   // namespace f4m_140d42f10

// @f4 0x140d42f30
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::Add<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarray.inl:641
namespace f4m_140d42f40 {
// src: PC_PDB_2019 0x140d42f40

class Actor;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x140d42f40
template <>
template <>
unsigned int BSTArray<BSTTuple<float, BSPointerHandle<Actor> >, BSTArrayHeapAllocator>::Add<float, BSPointerHandle<Actor> >(float aP0, BSPointerHandle<Actor> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<float, BSPointerHandle<Actor> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<float, BSPointerHandle<Actor> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_140d42f40

// @f4 0x140d42fa0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::Add<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstobjectarena.h:207
namespace f4m_140d42fb0 {
struct Arg2;
struct Result0;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	float f0;
	unsigned int u4;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* BSTObjectArena_Reserve();

unsigned int BSTObjectArena_Add(Object* apThis, float afArg1, Arg2* apArg2)
{
	Result0* r0 = BSTObjectArena_Reserve();
	Result0* v0 = r0;
	if (v0)
	{
	unsigned int v1 = apArg2->u0;
	v0->f0 = afArg1;
	v0->u4 = v1;
	}
	return apThis->u38 - 1;
}
}   // namespace f4m_140d42fb0

// @f4 0x140d42fe0
// AddUnique<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_140d42ff0 {
template <class T>
class BSTPoint2Base
{
public:
    T x;
    T y;
};

template <class T>
class BSTPointDefaultOps
{
};

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, public Ops
{
public:
    bool operator==(const BSTPoint2& arOther) const { return this->x == arOther.x && this->y == arOther.y; }
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;      // 0x00
    void* pBuffer;              // 0x08
    uint32_t uiBufferSize;      // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return ((T*)this->pBuffer)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return ((const T*)this->pBuffer)[auiIndex]; }
    unsigned int Find(const T& arItem, unsigned int auiStart = 0) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = auiStart; i < size && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

typedef BSTPoint2<int, BSTPointDefaultOps<int> > BSTPoint2Int;

// src: PC_PDB_2019 0x140d42ff0
template <>
unsigned int AddUnique<BSTPoint2Int, BSScrapArrayAllocator>(BSTArray<BSTPoint2Int, BSScrapArrayAllocator>& arArray, const BSTPoint2Int& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == (unsigned int)-1)
        uiIndex = arArray.Add(arValue);
    return uiIndex;
}
}   // namespace f4m_140d42ff0

// @f4 0x140d43160
// ArrayQuickSortRecursive<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,TupleUtils::FirstObjectSortingFunctor<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArra   bstarrayalg.inl:75
namespace f4m_140d43170 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140d43170

// @f4 0x140d43430
// BSTSingletonSDMOpStaticBuffer<PlayerRegionState>::Create<NiPointer<PlayerCharacter> >   bstsingleton.h:220
namespace f4m_140d43440 {
extern "C" void* PlayerRegionState_ctor(void* a, void* b);
extern "C" char DAT_145ac6370;

struct Cls_140d43440 {
    void* unk00;
};

struct RefCounted_140d43440 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* BSTSingletonSDMOpStaticBuffer_Create_3(Cls_140d43440* self)
{
    void* rax = self->unk00;
    void* rdx;
    if (rax != nullptr) {
        rdx = reinterpret_cast<uint8_t*>(rax) + 0x4c8;
    } else {
        rdx = nullptr;
    }
    void* rbx = PlayerRegionState_ctor(&DAT_145ac6370, rdx);
    void* rcx = self->unk00;
    if (rcx != nullptr) {
        RefCounted_140d43440* rc = reinterpret_cast<RefCounted_140d43440*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return rbx;
}
}   // namespace f4m_140d43440

// @f4 0x140d434c0
// Find<BSTEventSink<BGSFootstepEvent> *,ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *,BSTEventSink<BGSFootstepEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BGSFootstepEvent> *>   bstarrayalg.h:197
namespace f4m_140d434d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d434d0

// @f4 0x140d43510
// Find<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator,BSTEventSink<BGSFootstepEvent> *>   bstarrayalg.h:220
namespace f4m_140d43520 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d43520

// @f4 0x140d43560
// Find<BSTEventSink<MainStatus::StageEvent> *,ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *,BSTEventSink<MainStatus::StageEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MainStatus::StageEvent>    bstarrayalg.h:197
namespace f4m_140d43570 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d43570

// @f4 0x140d435b0
// Find<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator,BSTEventSink<MainStatus::StageEvent> *>   bstarrayalg.h:220
namespace f4m_140d435c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d435c0

// @f4 0x140d43600
// Find<BSTPoint2<int,BSTPointDefaultOps<int> >,ArrayEqualFunctor<BSTPoint2<int,BSTPointDefaultOps<int> >,BSTPoint2<int,BSTPointDefaultOps<int> > >,BSScrapArrayAllocator,BSTPoint2<int,BSTPointDefaultOps<   bstarrayalg.h:197
namespace f4m_140d43610 {
struct KeyPair {
    uint32_t first;
    uint32_t second;
};

struct KeyCollection {
    char prefix[8];
    const KeyPair* keys;
    char state[8];
    uint32_t count;
};

int Find_5(const KeyCollection* collection, const KeyPair* key, uint32_t start)
{
    int result = -1;
    for (uint32_t i = start; i < collection->count && result == -1; ++i) {
        const KeyPair& candidate = collection->keys[i];
        if (candidate.first == key->first && candidate.second == key->second)
            result = i;
    }
    return result;
}
}   // namespace f4m_140d43610

// @f4 0x140d43660
// Find<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator,BSTPoint2<int,BSTPointDefaultOps<int> > >   bstarrayalg.h:220
namespace f4m_140d43670 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_6(SearchArray* array, const SearchValue* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = array->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = array->entries;
            if (entry[offset] == target->first && entry[offset + 1] == target->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_140d43670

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

// @f4 0x140d439e0
// ProcessLists::ForHighProcessArray<PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor>   processlists.h:413
namespace f4m_140d439f0 {
class Sink
{
public:
    virtual bool unknown000(uint32_t* value);
};

struct Source
{
    uint8_t unknown000[0x40];
    uint32_t* values;
    uint8_t unknown048[0x8];
    uint32_t count;
};

void ProcessLists_ForHighProcessArray(Source* object, Sink* sink)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
    {
        uint32_t value = object->values[index];
        keepGoing = sink->unknown000(&value);
    }
}
}   // namespace f4m_140d439f0

// @f4 0x140d43ae0
// BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState,BSTSingletonSDMOpStaticBuffer<PlayerRegionState> > >::InitSDM<NiPointer<PlayerCharacter> >   bstsingleton.h:111
namespace f4m_140d43af0 {
struct HandleRef_140d43af0
{
    virtual void Reserved();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Object_140d43af0
{
    char pad00[0x20];
    HandleRef_140d43af0 handleRef;      // 0x20
};

struct Smart_140d43af0
{
    Object_140d43af0* ptr;
};

extern void* DAT_1458d3300;

void* BSTSingletonSDMOpStaticBuffer_Create_3(Smart_140d43af0* arg);

void BSTSingletonSDMBase_InitSDM(Smart_140d43af0* self)
{
    if (!DAT_1458d3300)
    {
        Object_140d43af0* obj = self->ptr;
        if (obj)
            _InterlockedIncrement(&obj->handleRef.refCount);
        Smart_140d43af0 copy;
        copy.ptr = obj;
        DAT_1458d3300 = BSTSingletonSDMOpStaticBuffer_Create_3(&copy);
    }
    Object_140d43af0* obj = self->ptr;
    if (obj)
    {
        HandleRef_140d43af0* ref = &obj->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140d43af0

// @f4 0x140d43b50
// BSTSingletonSDM<BSThreadStagesManager,BSTSingletonSDMOpStaticBuffer>::InitSDM<enum THREAD_STAGE_INDEX>   bstsingleton.h:186
namespace f4m_140d43b60 {
extern unsigned char DAT_145ac61d0[];
extern void* DAT_145a6bda0;
void* BSThreadStagesManager_ctor(void*, int);

void BSTSingletonSDM_InitSDM(int apArg1)
{
    if (DAT_145a6bda0 == 0)
    {
        DAT_145a6bda0 = BSThreadStagesManager_ctor(DAT_145ac61d0, apArg1);
    }
}
}   // namespace f4m_140d43b60

// @f4 0x140d43b80
// BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager,BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager> > >::InitSDM<enum THREAD_STAGE_INDEX>   bstsingleton.h:111
namespace f4m_140d43b90 {
extern unsigned char DAT_145ac61d0[];
extern void* DAT_145a6bda0;
void* BSThreadStagesManager_ctor(void*, int);

void BSTSingletonSDMBase_InitSDM_2(int apArg1)
{
    if (DAT_145a6bda0 == 0)
    {
        DAT_145a6bda0 = BSThreadStagesManager_ctor(DAT_145ac61d0, apArg1);
    }
}
}   // namespace f4m_140d43b90

// @f4 0x140d43bb0
// BSTSingletonSDM<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer>::InitSDM<bool>   bstsingleton.h:186
namespace f4m_140d43bc0 {
extern void* DAT_1458d0780;
extern unsigned char DAT_145ac61f0[];

void* BSInputEnableManager_ctor(void*, uint32_t);

void BSTSingletonSDM_InitSDM_2(uint8_t value)
{
    if (DAT_1458d0780 == 0) {
        DAT_1458d0780 = BSInputEnableManager_ctor(DAT_145ac61f0, value);
    }
}
}   // namespace f4m_140d43bc0

// @f4 0x140d43be0
// BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer<BSInputEnableManager> > >::InitSDM<bool>   bstsingleton.h:111
namespace f4m_140d43bf0 {
extern void* DAT_1458d0780;
extern unsigned char DAT_145ac61f0[];

void* BSInputEnableManager_ctor(void*, uint32_t);

void BSTSingletonSDMBase_InitSDM_3(uint8_t value)
{
    if (DAT_1458d0780 == 0) {
        DAT_1458d0780 = BSInputEnableManager_ctor(DAT_145ac61f0, value);
    }
}
}   // namespace f4m_140d43bf0

// @f4 0x140d43c10
// IsInArray<BSTEventSink<BGSFootstepEvent> *,ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *,BSTEventSink<BGSFootstepEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BGSFootstepEvent> *>   bstarrayalg.h:305
namespace f4m_140d43c20 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140d43c20

// @f4 0x140d43c70
// IsInArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator,BSTEventSink<BGSFootstepEvent> *>   bstarrayalg.h:310
namespace f4m_140d43c80 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSFootstepEventPtrArray& array, BSTEventSinkBGSFootstepEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSFootstepEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43c80

// @f4 0x140d43cd0
// IsInArray<BSTEventSink<MainStatus::StageEvent> *,ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *,BSTEventSink<MainStatus::StageEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MainStatus::StageEv   bstarrayalg.h:305
namespace f4m_140d43ce0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent>*, BSTEventSink<MainStatus::StageEvent>*>: tells whether two items are the same.
struct BSTEventSinkMainStatus_StageEventEqualFunctor {
    bool operator()(const BSTEventSinkMainStatus_StageEvent* a, const BSTEventSinkMainStatus_StageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& array, BSTEventSinkMainStatus_StageEvent*& key, BSTEventSinkMainStatus_StageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMainStatus_StageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43ce0

// @f4 0x140d43d30
// IsInArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator,BSTEventSink<MainStatus::StageEvent> *>   bstarrayalg.h:310
namespace f4m_140d43d40 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& array, BSTEventSinkMainStatus_StageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMainStatus_StageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43d40

// @f4 0x140d43d90
// IsInArray<BSTPoint2<int,BSTPointDefaultOps<int> >,ArrayEqualFunctor<BSTPoint2<int,BSTPointDefaultOps<int> >,BSTPoint2<int,BSTPointDefaultOps<int> > >,BSScrapArrayAllocator,BSTPoint2<int,BSTPointDefaul   bstarrayalg.h:305
namespace f4m_140d43da0 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_2(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_140d43da0

// @f4 0x140d43df0
// IsInArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator,BSTPoint2<int,BSTPointDefaultOps<int> > >   bstarrayalg.h:310
namespace f4m_140d43e00 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_3(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_140d43e00

// @f4 0x140d43e50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:962
namespace f4m_140d43e60 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140d43e60

// @f4 0x140d43f10
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:962
namespace f4m_140d43f20 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_2(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140d43f20

// @f4 0x140d43fd0
// BSTGlobalEvent::Notify<DoBeforeNewOrLoadCompletedEvent>   bstglobalevent.h:86
namespace f4m_140d43fe0 {
struct Manager140d43fe0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140d43fe0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140d43fe0* DAT_145a642f8;
extern Source140d43fe0* DAT_1458cec18;
extern char DAT_145a64400[];
Manager140d43fe0* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140d43fe0* manager = DAT_145a642f8;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64400, DAT_1458cec18->data);
        DAT_145a642f8 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140d43fe0

// @f4 0x140d44020
// BSTGlobalEvent::Notify<PlayerUpdateEvent>   bstglobalevent.h:86
namespace f4m_140d44030 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a697b0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a697c0;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a697b0)
        DAT_145a697b0 = BSTGlobalEvent_EventSource_ctor(&DAT_145a697c0, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a697b0->part, item);
}
}   // namespace f4m_140d44030

// @f4 0x140d44070
// BSTGlobalEvent::Notify<HUDSubtitleDisplayEvent>   bstglobalevent.h:86
namespace f4m_140d44080 {
struct Manager140d44080 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140d44080 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140d44080* DAT_145a66968;
extern Source140d44080* DAT_1458cec18;
extern char DAT_145a669e0[];
Manager140d44080* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* source);
void BSTEventSource_Notify_4(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140d44080* manager = DAT_145a66968;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_3(DAT_145a669e0, DAT_1458cec18->data);
        DAT_145a66968 = manager;
    }
    BSTEventSource_Notify_4(manager->items, item);
}
}   // namespace f4m_140d44080

// @f4 0x140d440c0
// QuickSort<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,TupleUtils::FirstObjectSortingFunctor<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator   bstarrayalg.inl:99
namespace f4m_140d440d0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140d440d0

// @f4 0x140d441b0
// BSScrapArray<BSTPoint2<int,BSTPointDefaultOps<int> > >::BSScrapArray<BSTPoint2<int,BSTPointDefaultOps<int> > >   bsscraparray.inl:23
namespace f4m_140d441c0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140d441c0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject_140d441c0* BSScrapArray_ctor(UnkObject_140d441c0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d441c0

// @f4 0x140d441e0
// BSScrapHeapQueueElem<BSPackedTask>::BSScrapHeapQueueElem<BSPackedTask>   bstmessagequeue.h:542
namespace f4m_140d441f0 {
void memset_f(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScrapHeapQueueElem_ctor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = 0;
    memset_f((arg0 + 0x8), 0, 0x80);
    return arg0;
}
}   // namespace f4m_140d441f0

// @f4 0x140d44210
// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44220 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44220

// @f4 0x140d44230
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44240 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44240

// @f4 0x140d44250
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44260 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44260

// @f4 0x140d44270
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44280 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44280

// @f4 0x140d44290
// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d442a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d442a0

// @f4 0x140d442b0
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d442c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d442c0

// @f4 0x140d442d0
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAlloca   bstarray.inl:43
namespace f4m_140d442e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d442e0

// @f4 0x140d442f0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44300 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44300

// @f4 0x140d44310
// BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>::BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44320 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44320

// @f4 0x140d44330
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::BSTArray<SubtitleInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44340 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44340

// @f4 0x140d44350
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44360 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44360

// @f4 0x140d44370
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44380 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_12(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44380

// @f4 0x140d44390
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140d443a0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140d443a0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject_140d443a0* BSTArray_ctor_13(UnkObject_140d443a0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d443a0

// @f4 0x140d443c0
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d443d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_14(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d443d0

// @f4 0x140d443e0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d443f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_15(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d443f0

// @f4 0x140d445b0
// BSTEventSource<InventoryInterface::CountChangedEvent>::BSTEventSource<InventoryInterface::CountChangedEvent>   bstevent.h:126
namespace f4m_140d445c0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D445C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D445C0();
};

// Starts unlocked with empty lists.
LockedLists140D445C0::LockedLists140D445C0() : flag(false)
{
}
}   // namespace f4m_140d445c0

// @f4 0x140d44620
// BSTEventSource<ActorEquipManagerEvent::Event>::BSTEventSource<ActorEquipManagerEvent::Event>   bstevent.h:126
namespace f4m_140d44630 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44630 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44630();
};

// Starts unlocked with empty lists.
LockedLists140D44630::LockedLists140D44630() : flag(false)
{
}
}   // namespace f4m_140d44630

// @f4 0x140d44690
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::BSTEventSource<InventoryInterface::FavoriteChangedEvent>   bstevent.h:126
namespace f4m_140d446a0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D446A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D446A0();
};

// Starts unlocked with empty lists.
LockedLists140D446A0::LockedLists140D446A0() : flag(false)
{
}
}   // namespace f4m_140d446a0

// @f4 0x140d44700
// BSTEventSource<MainStatus::StageEvent>::BSTEventSource<MainStatus::StageEvent>   bstevent.h:126
namespace f4m_140d44710 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44710 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44710();
};

// Starts unlocked with empty lists.
LockedLists140D44710::LockedLists140D44710() : flag(false)
{
}
}   // namespace f4m_140d44710

// @f4 0x140d44770
// BSTEventSource<TESDataHandlerPostBuildFileListEvent>::BSTEventSource<TESDataHandlerPostBuildFileListEvent>   bstevent.h:126
namespace f4m_140d44780 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44780();
};

// Starts unlocked with empty lists.
LockedLists140D44780::LockedLists140D44780() : flag(false)
{
}
}   // namespace f4m_140d44780

// @f4 0x140d447e0
// BSTEventSource<LooksMenuEvent>::BSTEventSource<LooksMenuEvent>   bstevent.h:126
namespace f4m_140d447f0 {
// BSTEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140d447f0 {
    Array_140d447f0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_140d447f0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140d447f0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140d447f0 {
    Object_140d447f0* BSTEventSource_ctor();

    Lock_140d447f0  lock;    // 00
    Array_140d447f0 first;   // 08
    Array_140d447f0 second;  // 20
    Array_140d447f0 third;   // 38
    bool            flag;    // 50
};

Object_140d447f0* Object_140d447f0::BSTEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140d447f0::Array_140d447f0();
    second.Array_140d447f0::Array_140d447f0();
    third.Array_140d447f0::Array_140d447f0();
    flag = false;
    return this;
}
}   // namespace f4m_140d447f0

// @f4 0x140d44900
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerH   bstobjectarena.h:145
namespace f4m_140d44910 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140d44910

// @f4 0x140d44940
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140d44950 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140d44950

// @f4 0x140d44980
// BSTOptional<HUDSubtitleDisplayData>::BSTOptional<HUDSubtitleDisplayData>   bstoptional.h:155
namespace f4m_140d44990 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* BSTOptional_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d44990

// @f4 0x140d44f10
// BSTValueEvent<HUDSubtitleDisplayData>::BSTValueEvent<HUDSubtitleDisplayData>   bstvalueevent.h:133
namespace f4m_140d44f20 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* BSTValueEvent_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d44f20

// @f4 0x140d44f60
// BSTValueEventSource<HUDSubtitleDisplayEvent>::BSTValueEventSource<HUDSubtitleDisplayEvent>   bstvalueevent.h:323
namespace f4m_140d44f70 {
extern "C" void* DAT_142d3bb60[];
extern "C" uint8_t* DAT_145a66960;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a66970[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_4(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_4(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_140d44f70 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140d44f70() : owningThread(0), lockCount(0) {}
};

struct PadBase_140d44f70 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_140d44f70() { flag = 0; }
};

struct EventSink_140d44f70 {
    void* vtbl;
    EventSink_140d44f70() { vtbl = DAT_142d3bb60; }
};

struct EventSource_140d44f70 : EventSink_140d44f70, PadBase_140d44f70 {
    uint8_t pad_mid[0x7];
    LockFields_140d44f70 lock;
    EventSource_140d44f70();
};

// Constructs the 7_BSTValueEventSource_VHUDSubtitleDisplayEvent_6 value event source and registers it with its manager.
// src: reasoned name
EventSource_140d44f70::EventSource_140d44f70()
{
    if (!DAT_145a66960) {
        DAT_145a66960 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a66970, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_4(DAT_145a66960 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140d44f70

// @f4 0x140d45030
// SettingT<INISettingCollection>::SettingT<INISettingCollection>   setting.h:1028
namespace f4m_140d45040 {
void SettingT_InitCollection_2();
extern __declspec(thread) uint32_t etMemContextS;
extern char DAT_142c4a930[];
extern char* SettingT_pCollection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* SettingT_ctor(char* arg0, char* arg1, uint8_t arg2)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<char**>(arg0) = DAT_142c4a930;
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    char* value3 = SettingT_pCollection;
    char* value4 = *reinterpret_cast<char**>(value3);
    (*reinterpret_cast<void (***)(char*, char*)>(value3))[1](value3, arg0);
    etMemContextS = value1;
    return arg0;
}
}   // namespace f4m_140d45040

// @f4 0x140d450b0
// SettingT<RegSettingCollection>::SettingT<RegSettingCollection>   setting.h:992
namespace f4m_140d450c0 {
extern "C" {
    extern void* DAT_142d3d260[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_InitCollection();
}

struct _140d450c0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140d450c0_Coll* SettingT_pCollection_3;

struct _140d450c0_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _140d450c0_Setting(void* a2, void* a3);
};

_140d450c0_Setting::_140d450c0_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(DAT_142d3d260)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection_3->Register(this);
    etMemContextS = saved;
}
}   // namespace f4m_140d450c0

// @f4 0x140d45130
// ActorEquipManager::ActorEquipManager
namespace f4m_140d45140 {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* DAT_1459d75c8;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace ActorEquipManagerEvent { class Event {}; }

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        DAT_1459d75c8 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45140
class ActorEquipManager :
    public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<ActorEquipManagerEvent::Event>
{
public:
    ActorEquipManager();
};

ActorEquipManager::ActorEquipManager() {}
}   // namespace f4m_140d45140

// @f4 0x140d45270
// BGSInventoryInterface::BGSInventoryInterface   bgsinventoryinterface.h:127
namespace f4m_140d45280 {
extern unsigned __int64 DAT_1458d4980;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// An array holds its heap allocator first, then its element-count base.  src: PDB 1.10.155
struct EventArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EventArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// The lock of one event source starts out clear.  src: PDB 1.10.155
struct EventLock {
    BSSpinLock lock;

    EventLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        (void)lock;
    }
};

// One event source: a clear lock, three listener arrays and a notification flag.  src: PDB 1.10.155
struct EventSource : EventLock {
    EventArray sinks;
    EventArray pendingRegisters;
    EventArray pendingUnregisters;
    uint8_t notifying;

    EventSource() { notifying = 0; }
};

// The singleton base publishes the instance pointer.  src: PDB 1.10.155
struct SingletonBase {
    uint64_t reserved;

    SingletonBase() { DAT_1458d4980 = (unsigned __int64)this; }
};

// BGSInventoryInterface  // src: PC_PDB_2019 0x140d45280
struct BGSInventoryInterface : SingletonBase {
    EventSource countChanged;      // src: PDB 1.10.155
    EventSource favoriteChanged;   // src: PDB 1.10.155
    EventArray agentArray;         // src: PDB 1.10.155

    BGSInventoryInterface(); // src: PC_PDB_2019 0x140d45280
};

BGSInventoryInterface::BGSInventoryInterface() {} // src: PC_PDB_2019 0x140d45280
}   // namespace f4m_140d45280

// @f4 0x140d45350
// BGSRangeFormationsSingleton::BGSRangeFormationsSingleton
namespace f4m_140d45360 {
// src: PC_PDB_2019 0x140d45360
// BGSRangeFormationsSingleton::BGSRangeFormationsSingleton (Game/Misc/Main.cpp): registers the singleton, then
// constructs the maps lock and the two empty handle -> follower/leader info maps.

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    unsigned int uiWriterThread;   // 00
    volatile unsigned int uiLock;  // 04
};

class Actor;
struct RangeFollowerInfo;
struct RangeLeaderInfo;

// src: PC_PDB_2019 (BSPointerHandle<Actor>, reduced)
class ActorHandle
{
public:
    unsigned int uiHandle;
};

extern const unsigned int DAT_14378f314;   // 0xdeadbeef: end-of-chain sentinel of the follower map type
extern const unsigned int DAT_14378f318;   // 0xdeadbeef: end-of-chain sentinel of the leader map type

// the per-type sentinel of a BSTScatterTable instantiation
template <class V>
struct ScatterTableSentinel;

template <>
struct ScatterTableSentinel<RangeFollowerInfo*>
{
    static const void* Get() { return &DAT_14378f314; }
};

template <>
struct ScatterTableSentinel<RangeLeaderInfo*>
{
    static const void* Get() { return &DAT_14378f318; }
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced to its empty construction)
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(ScatterTableSentinel<V>::Get()), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;   // 0c
    unsigned int uiFree;       // 10
    unsigned int uiLastFree;   // 14
    const void* pSentinel;     // 18
    char pad20[0x28 - 0x20];
    void* pEntries;            // 28
};

class BGSRangeFormationsSingleton;
extern BGSRangeFormationsSingleton* DAT_1458ceb20;   // BSTSingletonSDM<BGSRangeFormationsSingleton>::pinstanceS

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>, reduced)
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_1458ceb20 = static_cast<T*>(this); }

    char bInitialized;   // 00
};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton>
{
public:
    BGSRangeFormationsSingleton();

    BSReadWriteLock MapsLock;                                // 04
    BSTHashMap<ActorHandle, RangeFollowerInfo*> FollowerInfoMap;   // 10
    BSTHashMap<ActorHandle, RangeLeaderInfo*> LeaderInfoMap;       // 40
};

BGSRangeFormationsSingleton::BGSRangeFormationsSingleton()
{
}
}   // namespace f4m_140d45360

// @f4 0x140d453b0
// BGSSceneFillerSingleton::BGSSceneFillerSingleton
namespace f4m_140d453c0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class BGSSceneFillerSingleton;
// The one BGSSceneFillerSingleton.  src: reasoned (.data)
extern BGSSceneFillerSingleton* DAT_145a057e0;

// Keeps the actors chosen to fill scenes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, &DAT_145a057e0> {
public:
    BGSSceneFillerSingleton();

    uint64_t unknown00;
    BSTArray fillers;
};

// src: modding community (Buffout 4 PDB)
BGSSceneFillerSingleton::BGSSceneFillerSingleton()
{
}
}   // namespace f4m_140d453c0

// @f4 0x140d45410
// BSAudioInit::BSAudioInit   bsaudiodefines.h:87
namespace f4m_140d45420 {
void BSFixedString_ctor(char*);
extern char BSAudioCallbacks_DoNothingPostProcessFunc[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSAudioInit_ctor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = BSAudioCallbacks_DoNothingPostProcessFunc;
    *reinterpret_cast<char**>(arg0) = 0;
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    BSFixedString_ctor((arg0 + 0x18));
    BSFixedString_ctor((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x38)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = 0x3F800000;
    *reinterpret_cast<uint16_t*>((arg0 + 0x48)) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x4A)) = static_cast<uint8_t>(0);
    return arg0;
}
}   // namespace f4m_140d45420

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

// @f4 0x140d455c0
// BSPackedTask::BSPackedTask   bspackedtaskqueue.h:48
namespace f4m_140d455d0 {
void memset_f(char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSPackedTask_ctor(char* arg0)
{
    memset_f(arg0, 0, 0x80);
    return arg0;
}
}   // namespace f4m_140d455d0

// @f4 0x140d45690
// `anonymous namespace'::FindStartingWorld::FindStartingWorld   main.cpp:7910
namespace f4m_140d456a0 {
void BSFixedString_ctor_2(void*, void*);

void* FindStartingWorld_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_2(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_140d456a0

// @f4 0x140d456f0
// HUDSubtitleDisplayEvent::HUDSubtitleDisplayEvent   subtitlemanager.h:42
namespace f4m_140d45700 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* HUDSubtitleDisplayEvent_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d45700

// @f4 0x140d45740
// HelpMessageManager::HelpMessageManager   helpmessagemanager.h:43
namespace f4m_140d45750 {
// addr: 0x140d45750
// src: reasoned; PC_PDB_2019 0x140d45750 (HelpMessageManager constructor)

extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern class Mid_140d45750* DAT_1459da118;
extern void* DAT_142d3bb20[];
extern void* DAT_142d3bb30[];

struct BSTArray_140d45750 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray_140d45750() throw() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};

struct SpinLock_140d45750 {
    BSSpinLock lock;
    SpinLock_140d45750() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

template <class T>
struct Singleton_140d45750 {
    void* pad18;
    Singleton_140d45750() throw() {
        DAT_1459da118 = static_cast<T*>(this);
    }
};

struct Receiver_140d45750 {
    void* vtable;
    int field08;
    int pad0c;
    void* sinkVtable;
};

class Mid_140d45750 : public Receiver_140d45750, public Singleton_140d45750<Mid_140d45750> {
public:
    Mid_140d45750() throw() {
        field08 = -1;
        vtable = DAT_142d3bb20;
        sinkVtable = DAT_142d3bb30;
    }
};

class HMM_140d45750 : public Mid_140d45750 {
public:
    HMM_140d45750() throw();

    BSTArray_140d45750 messages;  // +0x20
    int currentIndex;             // +0x38
    int currentGroup;             // +0x3c
    SpinLock_140d45750 arrayLock; // +0x40
    bool queueRefresh;            // +0x48
};

HMM_140d45750::HMM_140d45750() throw() : currentIndex(-1), currentGroup(0) {
    queueRefresh = false;
}
}   // namespace f4m_140d45750

// @f4 0x140d457f0
// BGSImpactManager::ImpactDebugDataManager::ImpactDebugDataManager   bgsimpactmanager.h:193
namespace f4m_140d45800 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace BGSImpactManager {
// Keeps impact data for debugging.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ImpactDebugDataManager {
public:
    ImpactDebugDataManager();

    BSTArray impacts;
    BSReadWriteLock lock;
    uint32_t count;
    uint32_t nextID;
    bool enabled;
    bool paused;
};

// src: modding community (Buffout 4 PDB)
ImpactDebugDataManager::ImpactDebugDataManager() : count(0), nextID(1), enabled(false), paused(false)
{
}
}
}   // namespace f4m_140d45800

// @f4 0x140d45830
// `anonymous namespace'::InitGameDataThread::InitGameDataThread   main.cpp:1232
namespace f4m_140d45840 {
extern "C" void BSThread_ctor(void* self);
extern "C" void* DAT_142d3bf18;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attr, int manualReset, int initialState, const char* name);

struct InitGameDataThread_140d45840 {
    void* vtable;
    uint64_t unk08[9];
    void* event;
};

extern "C" InitGameDataThread_140d45840* InitGameDataThread_ctor(InitGameDataThread_140d45840* self)
{
    BSThread_ctor(self);
    self->vtable = &DAT_142d3bf18;
    self->event = CreateEventA(nullptr, 1, 0, nullptr);
    return self;
}
}   // namespace f4m_140d45840

// @f4 0x140d45910
// LooksMenuEventHelper::LooksMenuEventHelper
namespace f4m_140d45920 {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* DAT_145a675a0;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

class LooksMenuEvent {};

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        DAT_145a675a0 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45920
class LooksMenuEventHelper :
    public BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<LooksMenuEvent>
{
public:
    LooksMenuEventHelper();
};

LooksMenuEventHelper::LooksMenuEventHelper() {}
}   // namespace f4m_140d45920

// @f4 0x140d459d0
// Explosion::Manager::Manager   explosion.h:224
namespace f4m_140d459e0 {
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

struct HandleLock {
    HandleLock() : owner(0), count(0) {}

    volatile uint32_t owner;
    volatile uint32_t count;
};

struct HandleManager;
extern HandleManager* DAT_145a6ad70;

struct HandleArray {
    HandleArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct HandleManager;
struct HandleManagerSingleton {
    HandleManagerSingleton();

    uint32_t unk00;
};

struct HandleManager : HandleManagerSingleton {
    HandleManager();

    HandleLock lock;
    HandleArray active;
    HandleArray freed;
};

inline HandleManagerSingleton::HandleManagerSingleton() {
    DAT_145a6ad70 = static_cast<HandleManager*>(this);
}

HandleManager::HandleManager() {
}
}   // namespace f4m_140d459e0

// @f4 0x140d45a30
// Hazard::Manager::Manager   hazard.h:81
namespace f4m_140d45a40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace Hazard {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* DAT_145a6bd90;

// Keeps the hazards in the world.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &DAT_145a6bd90> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray hazards;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace f4m_140d45a40

// @f4 0x140d45ae0
// MovementControllerSetDescriptions::MovementControllerSetDescriptions
namespace f4m_140d45af0 {
void LoadedSetForHighActorDescription_ctor(char*);
void LoadedSetForHighActorWithFlightDescription_ctor(char*);
void LoadedSetForLowActorDescription_ctor(char*);
void LoadedSetForLowActorWithFlightDescription_ctor(char*);
void ActiveSetForMotionDrivenActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor(char*);
void ActiveSetForNodeFollowingActorDescription_ctor(char*);
void ActiveSetForDirectControlActorDescription_ctor(char*);
void ActiveSetForPlannerDirectControlActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForMotionDrivenLandLowActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightLowActorDescription_ctor(char*);
void ActiveSetForStaticPathDescription_ctor(char*);
extern char* DAT_145aa4728;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MovementControllerSetDescriptions_ctor(char* arg0)
{
    DAT_145aa4728 = arg0;
    LoadedSetForHighActorDescription_ctor((arg0 + 0x8));
    LoadedSetForHighActorWithFlightDescription_ctor((arg0 + 0x168));
    LoadedSetForLowActorDescription_ctor((arg0 + 0x2C8));
    LoadedSetForLowActorWithFlightDescription_ctor((arg0 + 0x428));
    ActiveSetForMotionDrivenActorDescription_ctor((arg0 + 0x588));
    ActiveSetForMotionDrivenFlightActorDescription_ctor((arg0 + 0xBD0));
    ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor((arg0 + 0x11F0));
    ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor((arg0 + 0x1830));
    ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor((arg0 + 0x1E70));
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor((arg0 + 0x24A8));
    ActiveSetForNodeFollowingActorDescription_ctor((arg0 + 0x2AD0));
    ActiveSetForDirectControlActorDescription_ctor((arg0 + 0x30F0));
    ActiveSetForPlannerDirectControlActorDescription_ctor((arg0 + 0x3710));
    ActiveSetForMotionDrivenControlsActorDescription_ctor((arg0 + 0x3D40));
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor((arg0 + 0x4368));
    ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor((arg0 + 0x4990));
    ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor((arg0 + 0x4FD8));
    ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor((arg0 + 0x5620));
    ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor((arg0 + 0x5C48));
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor((arg0 + 0x6270));
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor((arg0 + 0x6890));
    ActiveSetForMotionDrivenLandLowActorDescription_ctor((arg0 + 0x6EB0));
    ActiveSetForMotionDrivenFlightLowActorDescription_ctor((arg0 + 0x73D0));
    ActiveSetForStaticPathDescription_ctor((arg0 + 0x78F0));
    return arg0;
}
}   // namespace f4m_140d45af0

// @f4 0x140d45d40
// `anonymous namespace'::StageEventSource::StageEventSource
namespace f4m_140d45d50 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D45D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D45D50();
};

// Starts unlocked with empty lists.
LockedLists140D45D50::LockedLists140D45D50() : flag(false)
{
}
}   // namespace f4m_140d45d50

// @f4 0x140d45db0
// SubtitleManager::SubtitleManager   subtitlemanager.h:64
namespace f4m_140d45dc0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class SubtitleManager;
// The one SubtitleManager.  src: reasoned (.data)
extern SubtitleManager* DAT_1458d0ae0;

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_hNull) {}

    uint32_t handle;
};

// The events this manager sends.  src: reasoned
class EventSource_140d44f70 {
public:
    EventSource_140d44f70();

    void* unknown00[10];
};

// Keeps the subtitles shown on screen.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SubtitleManager : public BSTSingletonSDM<SubtitleManager, &DAT_1458d0ae0> {
public:
    SubtitleManager();

    uint64_t unknown00;
    BSTArray subtitles;
    ObjectRefHandle speaker;
    EventSource_140d44f70 events;
};

// src: modding community (Buffout 4 PDB)
SubtitleManager::SubtitleManager()
{
}
}   // namespace f4m_140d45dc0

// @f4 0x140d45e20
// TESDataHandlerPostBuildFileListSource::TESDataHandlerPostBuildFileListSource
namespace f4m_140d45e30 {
extern void* DAT_1458d32e8;

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

struct TESDataHandlerPostBuildFileListSourceEventSourceSpinLock {
    TESDataHandlerPostBuildFileListSourceEventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct TESDataHandlerPostBuildFileListSourceSinkArray {
    TESDataHandlerPostBuildFileListSourceSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESDataHandlerPostBuildFileListSource {
public:
    TESDataHandlerPostBuildFileListSource();
    TESDataHandlerPostBuildFileListSourceEventSourceSpinLock lock;
    TESDataHandlerPostBuildFileListSourceSinkArray sinks;
    TESDataHandlerPostBuildFileListSourceSinkArray pendingRegisters;
    TESDataHandlerPostBuildFileListSourceSinkArray pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 0x140d45e30
TESDataHandlerPostBuildFileListSource::TESDataHandlerPostBuildFileListSource() : notifying(false)
{
    TESDataHandlerPostBuildFileListSource* self = reinterpret_cast<TESDataHandlerPostBuildFileListSource*>(reinterpret_cast<uint8_t*>(this) + 0x58);
    if (self)
        DAT_1458d32e8 = reinterpret_cast<uint8_t*>(self) - 0x58;
    else
        DAT_1458d32e8 = 0;
}
}   // namespace f4m_140d45e30

// @f4 0x140d45ec0
// UISaveLoadManager::UISaveLoadManager   uisaveloadmanager.h:47
namespace f4m_140d45ed0 {
extern "C" void* DAT_142d3bb78;
extern "C" void* DAT_1459da208;
extern "C" void BSScaleformExternalTexture_ctor(void* self);

struct UISaveLoadManager_140d45ed0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    uint32_t unk58;
};

extern "C" UISaveLoadManager_140d45ed0* UISaveLoadManager_ctor(UISaveLoadManager_140d45ed0* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rax = p + 8;
    if (rax != nullptr) {
        DAT_1459da208 = rax - 8;
    } else {
        DAT_1459da208 = nullptr;
    }
    self->vtable = &DAT_142d3bb78;
    BSScaleformExternalTexture_ctor(p + 0x10);
    self->unk28 = nullptr;
    (&self->unk30)[0] = 0;
    self->unk48 = 0;
    self->unk50 = nullptr;
    self->unk58 = 0;
    return self;
}
}   // namespace f4m_140d45ed0

// @f4 0x140d45f20
// `anonymous namespace'::VMInitThread::VMInitThread   main.cpp:1086
namespace f4m_140d45f30 {
void BSThread_ctor();
extern char DAT_142d3bef0[];
extern void* imp_CreateEventA;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* VMInitThread_ctor(char* arg0)
{
    BSThread_ctor();
    *reinterpret_cast<char**>(arg0) = DAT_142d3bef0;
    char* result2 = reinterpret_cast<char* (*)(uint32_t, uint32_t, uint32_t, uint32_t)>(imp_CreateEventA)(0, 0, 0, 0);
    *reinterpret_cast<char**>((arg0 + 0x50)) = result2;
    return arg0;
}
}   // namespace f4m_140d45f30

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

// @f4 0x140d45fa0
// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d45fb0 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d45fb0

// @f4 0x140d45fe0
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d45ff0 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d45ff0

// @f4 0x140d46020
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46030 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46030

// @f4 0x140d46060
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46070 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMainStatus_StageEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46070

// @f4 0x140d460a0
// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d460b0 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d460b0

// @f4 0x140d460e0
// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d460f0 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d460f0

// @f4 0x140d46120
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46130 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLooksMenuEventPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46130

// @f4 0x140d46160
// BSTArray<BSTEventSink<OtherEventEnabledEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<OtherEventEnabledEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46170 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOtherEventEnabledEventPtrArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46170

// @f4 0x140d461a0
// BSTArray<BSTEventSink<UserEventEnabledEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<UserEventEnabledEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d461b0 {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkUserEventEnabledEventPtrArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d461b0

// @f4 0x140d461e0
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAlloc   bstarray.inl:155
namespace f4m_140d461f0 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_11();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_11()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d461f0

// @f4 0x140d46220
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::~BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46230 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInventoryInterface_AgentArray::BSTArray_dtor_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46230

// @f4 0x140d46260
// BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>::~BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46270 {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_13();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSImpactManagerDebugDatumArray::BSTArray_dtor_13()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46270

// @f4 0x140d463c0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::~BSTArray<SubtitleInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d463d0 {
struct EntryName {
    void BSFixedStringCS_dtor();

    void* data;
};

struct Entry {
    uint64_t unk00;
    EntryName name;
    uint64_t unk10;
    uint64_t unk18;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();
};

// Destroys the array.
void EntryArray::BSTArray_dtor() {
    if (data) {
        uint32_t count = size;
        if (count) {
            Entry* current = static_cast<Entry*>(data);
            size_t remaining = count;
            do {
                current->name.BSFixedStringCS_dtor();
                ++current;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d463d0

// @f4 0x140d46430
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::~BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46440 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_14();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_Manager_TransientRefDataArray::BSTArray_dtor_14()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46440

// @f4 0x140d46470
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::~BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46480 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_15();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::BSTArray_dtor_15()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46480

// @f4 0x140d464b0
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::~BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140d464c0 {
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

    void BSTArray_dtor_16();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_16()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140d464c0

// @f4 0x140d464e0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocat   bstarray.inl:155
namespace f4m_140d464f0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_17(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140d464f0

// @f4 0x140d46510
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::~BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46520 {
struct BGSSceneFillerData;  // BGSSceneFillerData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_18();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSceneFillerDataArray::BSTArray_dtor_18()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46520

// @f4 0x140d46550
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:155
namespace f4m_140d46560 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _140d46560_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_140d46560 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[256];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140d46560();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140d46560::Clear_140d46560() {
    if (Data()) {
        uint32_t n = size;
        _140d46560_Elem* p = (_140d46560_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_140d46560

// @f4 0x140d465d0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:155
namespace f4m_140d465e0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Cls_140d465e0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x38];
    uint32_t count;
};

extern "C" void BSTArray_dtor_19(Cls_140d465e0* self)
{
    uint32_t flag = self->flags >> 31;
    void* ptr;
    if (flag != 0) {
        ptr = &self->data;
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        uint32_t count = self->count;
        void** items;
        if (flag != 0) {
            items = &self->data;
        } else {
            items = static_cast<void**>(self->data);
        }
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(items);
                ++items;
                --n;
            } while (n != 0);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
}
}   // namespace f4m_140d465e0

// @f4 0x140d46650
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::~BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46660 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_20(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = *argument1 + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140d46660

// @f4 0x140d466d0
// BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>::~BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d466e0 {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_21();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSInputEnableManager_EnableLayerArray::BSTArray_dtor_21()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d466e0

// @f4 0x140d467c0
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::~BSTCommonScrapHeapMessageQueue<BSPackedTask>   bstmessagequeue.h:616
namespace f4m_140d467d0 {
// One packed task (the queue element).
struct BSPackedTask
{
    uint8_t bytes[0x80];
};

// The message queue.
struct Self
{
    void** vtable;            // 0x00
    volatile long lock;       // 0x08
};

extern "C" void* DAT_142d3bc88[];
extern "C" void* DAT_142d3bc18[];

// Drains the queue through the derived process virtual.
extern "C" void BSTCommonScrapHeapMessageQueue_dtor(Self* self)
{
    self->vtable = DAT_142d3bc88;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));

    long zero = 0;
    bool more;
    do
    {
        bool acquired = _InterlockedCompareExchange((long*)(void*)&self->lock, 1, zero) == 0;
        if (!acquired)
            break;

        _mm_mfence();
        more = ((bool (*)(Self*, BSPackedTask*))self->vtable[6])(self, &task);
        _mm_mfence();
        _InterlockedCompareExchange((long*)(void*)&self->lock, zero, 1);
    }
    while (more);

    self->vtable = DAT_142d3bc18;
}
}   // namespace f4m_140d467d0

// @f4 0x140d468f0
// BSTEventSource<InventoryInterface::CountChangedEvent>::~BSTEventSource<InventoryInterface::CountChangedEvent>
namespace f4m_140d46900 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46900

// @f4 0x140d46990
// BSTEventSource<ActorEquipManagerEvent::Event>::~BSTEventSource<ActorEquipManagerEvent::Event>
namespace f4m_140d469a0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_3(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d469a0

// @f4 0x140d46a30
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::~BSTEventSource<InventoryInterface::FavoriteChangedEvent>
namespace f4m_140d46a40 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_4(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46a40

// @f4 0x140d46ad0
// BSTEventSource<MainStatus::StageEvent>::~BSTEventSource<MainStatus::StageEvent>
namespace f4m_140d46ae0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_5(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46ae0

// @f4 0x140d46b70
// BSTEventSource<TESDataHandlerPostBuildFileListEvent>::~BSTEventSource<TESDataHandlerPostBuildFileListEvent>
namespace f4m_140d46b80 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_6(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46b80

// @f4 0x140d46c10
// BSTEventSource<InputEnableLayerDestroyedEvent>::~BSTEventSource<InputEnableLayerDestroyedEvent>
namespace f4m_140d46c20 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_7(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46c20

// @f4 0x140d46cb0
// BSTEventSource<LooksMenuEvent>::~BSTEventSource<LooksMenuEvent>
namespace f4m_140d46cc0 {
// Releases the three guarded arrays held by the owner, from last to first.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

struct GuardedArray {
    BSTArrayHeapAllocator allocator; // 0x0
    BSSpinLock lock;                 // 0x10
};

struct Owner {
    uint64_t reserved;               // 0x0
    GuardedArray arrays[3];          // 0x8, 0x20, 0x38
};

void BSTEventSource_dtor(Owner* self)
{
    GuardedArray* a2 = &self->arrays[2];
    if (a2->allocator.data) {
        a2->allocator.Deallocate();
        a2->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a2->lock);
    BSTArrayHeapAllocator_dtor(&a2->allocator);

    GuardedArray* a1 = &self->arrays[1];
    if (a1->allocator.data) {
        a1->allocator.Deallocate();
        a1->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a1->lock);
    BSTArrayHeapAllocator_dtor(&a1->allocator);

    GuardedArray* a0 = &self->arrays[0];
    if (a0->allocator.data) {
        a0->allocator.Deallocate();
        a0->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a0->lock);
    BSTArrayHeapAllocator_dtor(&a0->allocator);
}
}   // namespace f4m_140d46cc0

// @f4 0x140d46d50
// BSTEventSource<OtherEventEnabledEvent>::~BSTEventSource<OtherEventEnabledEvent>
namespace f4m_140d46d60 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_8(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46d60

// @f4 0x140d46df0
// BSTEventSource<UserEventEnabledEvent>::~BSTEventSource<UserEventEnabledEvent>
namespace f4m_140d46e00 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_9(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46e00

// @f4 0x140d46ed0
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::~BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_140d46ee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor(void* apArg1)
{
    BSTList_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140d46ee0

// @f4 0x140d46f40
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointer   bstobjectarena.h:149
namespace f4m_140d46f50 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140d46f50

// @f4 0x140d47060
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140d47070 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page_140d47070 {
    uint32_t items[32];
    Page_140d47070* next;
};

struct ChunkQueue_140d47070 {
    uint64_t unk00;
    Page_140d47070* head;
    Page_140d47070** tailNext;
    Page_140d47070* tail;
    Page_140d47070* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_140d47070* cur, Page_140d47070* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_140d47070();
};

// Drains remaining uint32 items and releases all active and free-list pages.
// src: reasoned name
ChunkQueue_140d47070::~ChunkQueue_140d47070() {
    while (count != 0) {
        Page_140d47070* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140d47070* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140d47070

// @f4 0x140d471a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:1024
namespace f4m_140d471b0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140d471b0

// @f4 0x140d47270
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:1024
namespace f4m_140d47280 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_2(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_2(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140d47280

// @f4 0x140d47870
// BSTValueEvent<HUDSubtitleDisplayData>::~BSTValueEvent<HUDSubtitleDisplayData>
namespace f4m_140d47880 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEvent_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140d47880

// @f4 0x140d47930
// SettingT<RegSettingCollection>::~SettingT<RegSettingCollection>   setting.h:1033
namespace f4m_140d47940 {
void SettingT_InitCollection(char*);
void Setting_dtor(char*);
extern char DAT_142d3d260[];
extern char* SettingT_pCollection_3;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void SettingT_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d3d260;
    SettingT_InitCollection(arg0);
    char* value2 = SettingT_pCollection_3;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, arg0);
    Setting_dtor(arg0);
}
}   // namespace f4m_140d47940

// @f4 0x140d47970
// ActiveSetForAnimationDrivenAllowControlsRotationActorDescription::~ActiveSetForAnimationDrivenAllowControlsRotationActorDescription
namespace f4m_140d47980 {
extern void* DAT_145ac6198;

void BSTArray_dtor_22(uint8_t* field);
void BSTArray_dtor_23(void* object);

struct Object
{
    uint8_t unknown000[0x110];
    uint8_t unknown110;
};

void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor(Object* object)
{
    DAT_145ac6198 = 0;
    BSTArray_dtor_22(&object->unknown110);
    BSTArray_dtor_23(object);
}
}   // namespace f4m_140d47980

// @f4 0x140d479a0
// ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription::~ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription
namespace f4m_140d479b0 {
extern uint64_t DAT_145ac61a8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61a8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d479b0

// @f4 0x140d479d0
// ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription::~ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription
namespace f4m_140d479e0 {
extern uint64_t DAT_145ac6188;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6188 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d479e0

// @f4 0x140d47a00
// ActiveSetForDirectControlActorDescription::~ActiveSetForDirectControlActorDescription
namespace f4m_140d47a10 {
extern uint64_t DAT_145ac6168;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6168 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a10

// @f4 0x140d47a30
// ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription::~ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription
namespace f4m_140d47a40 {
extern uint64_t DAT_145ac6158;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6158 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a40

// @f4 0x140d47a60
// ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription
namespace f4m_140d47a70 {
extern uint64_t DAT_145ac61a0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61a0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a70

// @f4 0x140d47a90
// ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription
namespace f4m_140d47aa0 {
extern uint64_t DAT_145ac61b0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61b0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47aa0

// @f4 0x140d47ac0
// ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription
namespace f4m_140d47ad0 {
extern uint64_t DAT_145ac6190;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6190 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47ad0

// @f4 0x140d47af0
// ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription::~ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription
namespace f4m_140d47b00 {
extern uint64_t DAT_145ac6150;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6150 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b00

// @f4 0x140d47b20
// ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription::~ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription
namespace f4m_140d47b30 {
extern uint64_t DAT_145ac6140;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6140 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b30

// @f4 0x140d47b50
// ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription::~ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription
namespace f4m_140d47b60 {
struct RuntimeState {
    unsigned char ownerState[0x110];
    void* activeTask;
};

extern "C" {
    extern RuntimeState* DAT_145ac6148;
    void BSTArray_dtor_22(void**);
    void BSTArray_dtor_23(RuntimeState*);
}

void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor(RuntimeState* state)
{
    DAT_145ac6148 = 0;
    BSTArray_dtor_22(&state->activeTask);
    BSTArray_dtor_23(state);
}
}   // namespace f4m_140d47b60

// @f4 0x140d47b80
// ActiveSetForMotionDrivenActorDescription::~ActiveSetForMotionDrivenActorDescription
namespace f4m_140d47b90 {
extern uint64_t DAT_145ac6130;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6130 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b90

// @f4 0x140d47bb0
// ActiveSetForMotionDrivenControlsActorDescription::~ActiveSetForMotionDrivenControlsActorDescription
namespace f4m_140d47bc0 {
extern uint64_t DAT_145ac6178;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenControlsActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6178 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47bc0

// @f4 0x140d47be0
// ActiveSetForMotionDrivenControlsWithTweenerActorDescription::~ActiveSetForMotionDrivenControlsWithTweenerActorDescription
namespace f4m_140d47bf0 {
extern uint64_t DAT_145ac6180;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6180 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47bf0

// @f4 0x140d47c10
// ActiveSetForMotionDrivenFlightActorDescription::~ActiveSetForMotionDrivenFlightActorDescription
namespace f4m_140d47c20 {
struct CachedRecord
{
    const char* name;
    const char* source;
    uint64_t payload[2];
};

template<size_t Capacity>
struct InlineRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        CachedRecord* heapRecords;
        CachedRecord inlineRecords[Capacity];
    };
    uint32_t count;
};

struct RecordCache
{
    InlineRecordArray<8> primaryRecords;
    InlineRecordArray<32> secondaryRecords;

    void ActiveSetForMotionDrivenFlightActorDescription_dtor();
};

extern RecordCache* DAT_145ac6138;
void BSTArray_dtor_23(InlineRecordArray<8>* records);
void BSTArray_dtor_22(InlineRecordArray<32>* records);

void RecordCache::ActiveSetForMotionDrivenFlightActorDescription_dtor()
{
    DAT_145ac6138 = 0;
    BSTArray_dtor_22(&secondaryRecords);
    BSTArray_dtor_23(&primaryRecords);
}
}   // namespace f4m_140d47c20

// @f4 0x140d47c40
// ActiveSetForMotionDrivenFlightLowActorDescription::~ActiveSetForMotionDrivenFlightLowActorDescription
namespace f4m_140d47c50 {
extern uint64_t DAT_145ac61c0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenFlightLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61c0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47c50

// @f4 0x140d47c70
// ActiveSetForMotionDrivenLandLowActorDescription::~ActiveSetForMotionDrivenLandLowActorDescription
namespace f4m_140d47c80 {
extern uint64_t DAT_145ac61b8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenLandLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61b8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47c80

// @f4 0x140d47ca0
// ActiveSetForNodeFollowingActorDescription::~ActiveSetForNodeFollowingActorDescription
namespace f4m_140d47cb0 {
extern uint64_t DAT_145ac6160;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForNodeFollowingActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6160 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47cb0

// @f4 0x140d47cd0
// ActiveSetForPlannerDirectControlActorDescription::~ActiveSetForPlannerDirectControlActorDescription
namespace f4m_140d47ce0 {
extern uint64_t DAT_145ac6170;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForPlannerDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6170 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47ce0

// @f4 0x140d47d00
// ActiveSetForStaticPathDescription::~ActiveSetForStaticPathDescription
namespace f4m_140d47d10 {
extern uint64_t DAT_145ac61c8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForStaticPathDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61c8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47d10

// @f4 0x140d47d30
// ActorEquipManager::~ActorEquipManager
namespace f4m_140d47d40 {
extern "C" void BSTEventSource_dtor_3(void* arg1);

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

extern "C" void ActorEquipManager_dtor(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor_3((uint8_t*)self + 8);
    DAT_1459d75c8 = 0;
}
}   // namespace f4m_140d47d40

// @f4 0x140d47d70
// BGSImpactManager::~BGSImpactManager
namespace f4m_140d47d80 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140d47d80 : BSTArrayHeapAllocator {
    BSTArrayBase items;           // 0x10

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct SoundSinks_140d47d80 {
    void* footstepVtable;         // 0x00
    void* combatImpactVtable;     // 0x08
    void* collisionSoundVtable;   // 0x10
    uint8_t unk18[8];
    void* unk20;                  // 0x20
    ItemArray_140d47d80 items;    // 0x28
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1459da120;
extern void* DAT_142d3bb88[];
extern void* DAT_142d3bba0[];
extern void* DAT_142d3bbb8[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTList_Clear(void** slot);

void BGSImpactManager_dtor(SoundSinks_140d47d80* sinks)
{
    sinks->items.Destroy();
    BSTList_Clear(&sinks->unk20);
    void* block = sinks->unk20;
    if (block) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        sinks->unk20 = 0;
    }
    DAT_1459da120 = 0;
    sinks->collisionSoundVtable = DAT_142d3bbb8;
    sinks->combatImpactVtable = DAT_142d3bba0;
    sinks->footstepVtable = DAT_142d3bb88;
}
}   // namespace f4m_140d47d80

// @f4 0x140d47e30
// BGSInventoryInterface::~BGSInventoryInterface
namespace f4m_140d47e40 {
// Destructor of a singleton manager (class name unknown): shuts it down (ControlMap_ClearControlMap), destroys its array (+0x128)
// and its member at +0x110 (BSTArray_dtor_24), then the singleton base clears the instance pointer (DAT_1458d4980).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager140d47e40;
extern Manager140d47e40* DAT_1458d4980;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase140d47e40
{
    ~SingletonBase140d47e40() throw() { DAT_1458d4980 = 0; }
};

struct FirstPart140d47e40
{
    ~FirstPart140d47e40() throw() { BSTEventSource_dtor_2(); }
    void BSTEventSource_dtor_2() throw();

    char unk00[0x58];
};

struct SecondPart140d47e40
{
    ~SecondPart140d47e40() throw() { BSTEventSource_dtor_4(); }
    void BSTEventSource_dtor_4() throw();

    char unk00[0x58];
};

struct PodArray140d47e40
{
    ~PodArray140d47e40() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager140d47e40 : SingletonBase140d47e40
{
    ~Manager140d47e40();

    void* unk00;                  // 00
    FirstPart140d47e40 first;     // 08
    SecondPart140d47e40 second;   // 60
    PodArray140d47e40 items;      // b8
};

Manager140d47e40::~Manager140d47e40()
{
}
}   // namespace f4m_140d47e40

// @f4 0x140d47ea0
// BGSRangeFormationsSingleton::~BGSRangeFormationsSingleton
namespace f4m_140d47eb0 {
struct Part18_140d47eb0 { char data[0x30]; };
struct Part48_140d47eb0 { char data[8]; };

void BSTScatterTableBase_dtor_2(Part48_140d47eb0* part) throw();
void BSTScatterTableBase_dtor(Part18_140d47eb0* part) throw();

struct Manager_140d47eb0
{
    void BGSRangeFormationsSingleton_dtor();

    char pad00[0x18];
    Part18_140d47eb0 part18;    // 0x18
    Part48_140d47eb0 part48;    // 0x48
};

extern Manager_140d47eb0* DAT_1458ceb20;

// Shuts the manager down and clears the global instance pointer.
void Manager_140d47eb0::BGSRangeFormationsSingleton_dtor()
{
    BSTScatterTableBase_dtor_2(&part48);
    BSTScatterTableBase_dtor(&part18);
    DAT_1458ceb20 = 0;
}
}   // namespace f4m_140d47eb0

// @f4 0x140d47ed0
// BGSSceneFillerSingleton::~BGSSceneFillerSingleton
namespace f4m_140d47ee0 {
struct Array_140d47ee0
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct ArrayOwner_140d47ee0
{
    void* unknown00;                    // 0x00
    Array_140d47ee0 items;              // 0x08
};

extern void* DAT_145a057e0;

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

// Tears down the owner's array and clears the singleton pointer DAT_145a057e0.
void BGSSceneFillerSingleton_dtor(ArrayOwner_140d47ee0* owner)
{
    Array_140d47ee0* items = &owner->items;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    DAT_145a057e0 = 0;
}
}   // namespace f4m_140d47ee0

// @f4 0x140d47f20
// BSAudioInit::~BSAudioInit
namespace f4m_140d47f30 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x18 and +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    First first;
    char unknown019[0x7];
    Second second;

    void BSAudioInit_dtor();
};

void BSFixedString_dtor(Second* second);
void BSFixedString_dtor(First* first);

// Tears the members down, last first.
void Owner::BSAudioInit_dtor()
{
    BSFixedString_dtor(&second);
    BSFixedString_dtor(&first);
}
}   // namespace f4m_140d47f30

// @f4 0x140d47f50
// BSInputEnableManager::~BSInputEnableManager
namespace f4m_140d47f60 {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class FixedStringArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~FixedStringArray_140d47f60() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                BSFixedString* e = (BSFixedString*)data;
                uint64_t i = n;
                do {
                    e->~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class PlainArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~PlainArray_140d47f60() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class CustomArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void BSTArray_Clear(bool flag) throw();
    ~CustomArray_140d47f60() throw()
    {
        BSTArray_Clear(true);
    }
};

struct PartA_140d47f60 { ~PartA_140d47f60() throw(); };
struct PartB_140d47f60 { ~PartB_140d47f60() throw(); };
struct PartC_140d47f60 { ~PartC_140d47f60() throw(); };

extern void* DAT_1458d0780;

void BSTEventSource_dtor_7(void* p) throw();
void BSTEventSource_dtor_8(void* p) throw();
void BSTEventSource_dtor_9(void* p) throw();

struct Mgr_140d47f60
{
    char pad00[8];
    char partC[0x58];                       // 0x08
    char partB[0x58];                       // 0x60
    char partA[0x78];                       // 0xb8
    PlainArray_140d47f60 plain;             // 0x130
    CustomArray_140d47f60 custom;           // 0x148
    FixedStringArray_140d47f60 names;       // 0x160

    void BSInputEnableManager_dtor();
};

void Mgr_140d47f60::BSInputEnableManager_dtor()
{
    names.~FixedStringArray_140d47f60();
    custom.~CustomArray_140d47f60();
    plain.~PlainArray_140d47f60();
    BSTEventSource_dtor_7(partA);
    BSTEventSource_dtor_8(partB);
    BSTEventSource_dtor_9(partC);
    DAT_1458d0780 = 0;
}
}   // namespace f4m_140d47f60

// @f4 0x140d48050
// BSPackedTaskQueue::~BSPackedTaskQueue   bspackedtaskqueue.h:134
namespace f4m_140d48060 {
void* memset_f(void* destination, int value, size_t size); // memset (the statically linked CRT copy)

struct Reader_140d48060;
void BSTCommonScrapHeapMessageQueue_dtor(Reader_140d48060* reader);

struct Reader_140d48060
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual bool ReadLine(char* buffer); // slot 4

    void BSPackedTaskQueue_dtor(); // skip to the end
};

void Reader_140d48060::BSPackedTaskQueue_dtor()
{
    {
        char buffer[0x80];
        memset_f(buffer, 0, sizeof(buffer));
        while (ReadLine(buffer))
        {
        }
    }
    BSTCommonScrapHeapMessageQueue_dtor(this);
}
}   // namespace f4m_140d48060

// @f4 0x140d480c0
// ConsoleLog::~ConsoleLog
namespace f4m_140d480d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char* DAT_1458e0ae0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleLog_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
        DAT_1458e0ae0 = 0;
        return;
    }
    DAT_1458e0ae0 = 0;
}
}   // namespace f4m_140d480d0

// @f4 0x140d48130
// HelpMessageManager::Data::~Data
namespace f4m_140d48140 {
void BSFixedString_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_Data_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x18));
    BSFixedString_dtor((arg0 + 0x10));
    BSFixedString_dtor((arg0 + 0x8));
}
}   // namespace f4m_140d48140

// @f4 0x140d48160
// MovementControllerActiveSetDescription::Description::~Description
namespace f4m_140d48170 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void MovementControllerActiveSetDescription_Description_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_140d48170

// @f4 0x140d481a0
// HUDSubtitleDisplayEvent::~HUDSubtitleDisplayEvent
namespace f4m_140d481b0 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDSubtitleDisplayEvent_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140d481b0

// @f4 0x140d481d0
// HelpMessageManager::~HelpMessageManager
namespace f4m_140d481e0 {
void BSTArray_dtor_20(char*);
extern char DAT_142d18578[];
extern char* DAT_1459da118;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_dtor(char* arg0)
{
    BSTArray_dtor_20((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d18578;
    DAT_1459da118 = 0;
}
}   // namespace f4m_140d481e0

// @f4 0x140d48210
// BGSImpactManager::ImpactDebugDataManager::~ImpactDebugDataManager
namespace f4m_140d48220 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSImpactManager_ImpactDebugDataManager_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140d48220

// @f4 0x140d48250
// `anonymous namespace'::InitGameDataThread::~InitGameDataThread
namespace f4m_140d48260 {
void BSThread_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void InitGameDataThread_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x50));
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    BSThread_dtor(arg0);
}
}   // namespace f4m_140d48260

// @f4 0x140d48270
// LoadedSetForHighActorDescription::~LoadedSetForHighActorDescription
namespace f4m_140d48280 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6110;

void LoadedSetForHighActorDescription_dtor(void* param) {
    DAT_145ac6110 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d48280

// @f4 0x140d482a0
// LoadedSetForHighActorWithFlightDescription::~LoadedSetForHighActorWithFlightDescription
namespace f4m_140d482b0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6118;

void LoadedSetForHighActorWithFlightDescription_dtor(void* param) {
    DAT_145ac6118 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d482b0

// @f4 0x140d482d0
// LoadedSetForLowActorDescription::~LoadedSetForLowActorDescription
namespace f4m_140d482e0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6120;

void LoadedSetForLowActorDescription_dtor(void* param) {
    DAT_145ac6120 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d482e0

// @f4 0x140d48300
// LoadedSetForLowActorWithFlightDescription::~LoadedSetForLowActorWithFlightDescription
namespace f4m_140d48310 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6128;

void LoadedSetForLowActorWithFlightDescription_dtor(void* param) {
    DAT_145ac6128 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d48310

// @f4 0x140d48330
// LooksMenuEventHelper::~LooksMenuEventHelper
namespace f4m_140d48340 {
extern "C" void BSTEventSource_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_145a675a0;
}

extern "C" void LooksMenuEventHelper_dtor(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor((uint8_t*)self + 8);
    DAT_145a675a0 = 0;
}
}   // namespace f4m_140d48340

// @f4 0x140d48370
// Explosion::Manager::~Manager   explosion.h:225
namespace f4m_140d48380 {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Manager {
    uint8_t pad0[0x10];
    PtrArr listData;
    PtrArr TransientRefA;
};

extern void* DAT_145a6ad70;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    BSTArrayBase_dtor((BSTArrayBase*)a);
    BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)a);
}

void Explosion_Manager_dtor(Manager* apArg1)
{
    DestroyArr(&apArg1->TransientRefA);
    DestroyArr(&apArg1->listData);
    DAT_145a6ad70 = 0;
}
}   // namespace f4m_140d48380

// @f4 0x140d483f0
// Hazard::Manager::~Manager   hazard.h:82
namespace f4m_140d48400 {
// Hazard_Manager_dtor: tears down the given object, the one DAT_145a6bd90 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6bd90;

void Hazard_Manager_dtor(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6bd90 = 0;
}
}   // namespace f4m_140d48400

// @f4 0x140d48440
// NonActorMagicCaster::Manager::~Manager   nonactormagiccaster.h:64
namespace f4m_140d48450 {
// NonActorMagicCaster_Manager_dtor: tears down the given object, the one DAT_145a6ab60 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void NonActorMagicCaster_Manager_dtor(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6ab60 = 0;
}
}   // namespace f4m_140d48450

// @f4 0x140d484b0
// MovementControllerActiveSetDescription::~MovementControllerActiveSetDescription
namespace f4m_140d484c0 {
// MovementControllerActiveSetDescription_dtor: runs BSTArray_dtor_22 on its part at +0x110, then BSTArray_dtor_23 on itself.
// src: reasoned (name unknown)
struct Inner_140d484c0 {
    uint64_t unk00;  // 00

    void BSTArray_dtor_22();
};

struct Object_140d484c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    Inner_140d484c0 part;  // 110

    void BSTArray_dtor_23();
    void MovementControllerActiveSetDescription_dtor();
};

void Object_140d484c0::MovementControllerActiveSetDescription_dtor()
{
    part.BSTArray_dtor_22();
    BSTArray_dtor_23();
}
}   // namespace f4m_140d484c0

// @f4 0x140d484e0
// MovementControllerLoadedSetDescription::~MovementControllerLoadedSetDescription
namespace f4m_140d484f0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

void MovementControllerLoadedSetDescription_dtor(void* self) {
    BSTArray_dtor_25((uint8_t*)self + 0x50);
    BSTArray_dtor_19(self);
}
}   // namespace f4m_140d484f0

// @f4 0x140d48a20
// NiPointer<SceneGraph>::operator=   nismartpointer.h:155
namespace f4m_140d48a30 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140d48a30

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

// @f4 0x140d48d70
// `anonymous namespace'::MessageMenuCallback::operator()   main.cpp:2910
namespace f4m_140d48d80 {
void MessageMenuManager_DisableCurrentWarningContext(char*);
extern char* DAT_1458d0ae8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MessageMenuCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 2) {
        char* value1 = DAT_1458d0ae8;
        MessageMenuManager_DisableCurrentWarningContext(value1);
    }
}
}   // namespace f4m_140d48d80

// @f4 0x140d48d90
// PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor::operator()   main.cpp:1985
namespace f4m_140d48da0 {
struct Object_140d48da0;
struct Object2_140d48da0;
struct Object3_140d48da0;
struct Object5_140d48da0;

struct Object_140d48da0
{
    Object2_140d48da0* m0; 
};

struct Object2_140d48da0
{
    virtual void* unk0(int);
    int m8; 
    uint8_t padc[0x11c];
    unsigned char m128; 
};

struct Object3_140d48da0
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10();
};

struct Object5_140d48da0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};

struct Object4_140d48da0
{
    uint8_t pad0[0x20];
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
Object_140d48da0* Actor_QMovementControllerNPC(void*);
void* MovementControllerNPC_OnMoveToHigh(void*);

bool PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSetControllerFunctor_op_call(void* apArg1, void* apArg2)
{
    Object4_140d48da0* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apArg2, &tmp);
    if (tmp != 0)
    {
        Object_140d48da0* result2 = (Object_140d48da0*)Actor_QMovementControllerNPC(tmp);
        Object2_140d48da0* value4 = result2->m0;
        if (result2->m0 != 0)
        {
            void* value3 = result2->m0;
            _InterlockedIncrement((long*)&result2->m0->m8);
            value4 = (Object2_140d48da0*)value3;
        }
        if (value4 != 0)
        {
            MovementControllerNPC_OnMoveToHigh(value4);
            Object3_140d48da0* sub = (Object3_140d48da0*)&value4->m128;
            sub->unk10();
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->unk0(-1 + 2);
            }
        }
        Object5_140d48da0* sub2 = (Object5_140d48da0*)&tmp[1];
        long result6 = _InterlockedDecrement((long*)&sub2->m8);
        if ((result6 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
    return true;
}
}   // namespace f4m_140d48da0

// @f4 0x140d48e30
// PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor::operator()   main.cpp:2017
namespace f4m_140d48e40 {
void MovementControllerNPC_OnMoveToNotHigh(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_op_call(void* arg0, char* arg1)
{
    MovementControllerNPC_OnMoveToNotHigh(arg1);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x128));
    (*reinterpret_cast<void (***)(char*)>((arg1 + 0x128)))[2]((arg1 + 0x128));
    return 1;
}
}   // namespace f4m_140d48e40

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

// @f4 0x140d48f40
// BSScrapHeapQueueElem<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScrapHeapQueueElem_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d48f50

// @f4 0x140d48f90
// BSTCommonMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48fa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTCommonMessageQueue_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTCommonMessageQueue_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d48fa0

// @f4 0x140d48fe0
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48ff0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTCommonScrapHeapMessageQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTCommonScrapHeapMessageQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTCommonScrapHeapMessageQueue_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d48ff0

// @f4 0x140d49040
// BSTEventSink<BGSCollisionSoundEvent>::`scalar deleting destructor'
namespace f4m_140d49050 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCollisionSoundEvent;

// src: RTTI (BSTEventSink<BGSCollisionSoundEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCollisionSoundEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49050

// @f4 0x140d49090
// BSTEventSink<BGSCombatImpactEvent>::`scalar deleting destructor'
namespace f4m_140d490a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCombatImpactEvent;

// src: RTTI (BSTEventSink<BGSCombatImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCombatImpactEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d490a0

// @f4 0x140d490e0
// BSTEventSink<BGSFootstepEvent>::`scalar deleting destructor'
namespace f4m_140d490f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSFootstepEvent;

// src: RTTI (BSTEventSink<BGSFootstepEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<BGSFootstepEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d490f0

// @f4 0x140d49130
// BSTEventSink<TESSleepStartEvent>::`scalar deleting destructor'
namespace f4m_140d49140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStartEvent;

// src: RTTI (BSTEventSink<TESSleepStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStartEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49140

// @f4 0x140d49180
// BSTEventSink<TESSleepStopEvent>::`scalar deleting destructor'
namespace f4m_140d49190 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStopEvent;

// src: RTTI (BSTEventSink<TESSleepStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStopEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49190

// @f4 0x140d491d0
// BSTEventSink<TESWaitStartEvent>::`scalar deleting destructor'
namespace f4m_140d491e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStartEvent;

// src: RTTI (BSTEventSink<TESWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStartEvent>::BSTEventSink_scalar_deleting_destructor_6(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d491e0

// @f4 0x140d49220
// BSTEventSink<TESWaitStopEvent>::`scalar deleting destructor'
namespace f4m_140d49230 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStopEvent;

// src: RTTI (BSTEventSink<TESWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_7(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStopEvent>::BSTEventSink_scalar_deleting_destructor_7(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49230

// @f4 0x140d49270
// BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140d49280 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class HUDSubtitleDisplayEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VHUDSubtitleDisplayEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d49280

// @f4 0x140d492c0
// BSTMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d492d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTMessageQueue_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTMessageQueue_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d492d0

// @f4 0x140d49310
// BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140d49320 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
int BSInputEnableLayer_DecRef(void*, int);

Object* BSTSmartPointer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    if (apArg1->m0 != 0 && (BSInputEnableLayer_DecRef(apArg1->m0, apArg2)) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49320

// @f4 0x140d493b0
// BSTValueEventSource<HUDSubtitleDisplayEvent>::`scalar deleting destructor'
namespace f4m_140d493c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d493c0

// @f4 0x140d49410
// SettingT<RegSettingCollection>::`scalar deleting destructor'
namespace f4m_140d49420 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

extern Object2* SettingT_pCollection_3;
extern int DAT_1438cce00;
extern unsigned char DAT_142d3d260[];
extern unsigned char DAT_1438cc980[];
void* SettingT_InitCollection(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* Setting_dtor(void*);

void* SettingT_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3d260;
    SettingT_InitCollection(apArg1, apArg2);
    SettingT_pCollection_3->vf2(apArg1);
    Setting_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49420

// @f4 0x140d49490
// ActorEquipManager::`scalar deleting destructor'
namespace f4m_140d494a0 {
extern "C" void BSTEventSource_dtor_3(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_1459d75c8;

extern "C" void* ActorEquipManager_scalar_deleting_destructor(void* self, uint32_t flags)
{
    BSTEventSource_dtor_3(static_cast<uint8_t*>(self) + 8);
    DAT_1459d75c8 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d494a0

// @f4 0x140d49500
// AnimationObjects::`scalar deleting destructor'
namespace f4m_140d49510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AnimationObjects_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationObjects_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AnimationObjects_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49510

// @f4 0x140d49560
// AttractionObjectLOSManager::`scalar deleting destructor'
namespace f4m_140d49570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AttractionObjectLOSManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AttractionObjectLOSManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AttractionObjectLOSManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49570

// @f4 0x140d495c0
// BGSAIOperationsMeter::`scalar deleting destructor'
namespace f4m_140d495d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a01710;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSAIOperationsMeter_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    DAT_145a01710 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d495d0

// @f4 0x140d49610
// BGSDecalManager::`scalar deleting destructor'
namespace f4m_140d49620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSDecalManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSDecalManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49620

// @f4 0x140d49670
// BGSDismembermentManager::`scalar deleting destructor'
namespace f4m_140d49680 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSDismembermentManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDismembermentManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSDismembermentManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49680

// @f4 0x140d496d0
// BGSGrassManager::`scalar deleting destructor'
namespace f4m_140d496e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSGrassManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSGrassManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSGrassManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d496e0

// @f4 0x140d49730
// BGSImpactManager::`scalar deleting destructor'
namespace f4m_140d49740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSImpactManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSImpactManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSImpactManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49740

// @f4 0x140d49790
// BGSInventoryInterface::`scalar deleting destructor'
namespace f4m_140d497a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSInventoryInterface_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSInventoryInterface_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSInventoryInterface_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d497a0

// @f4 0x140d497f0
// BGSRangeFormationsSingleton::`scalar deleting destructor'
namespace f4m_140d49800 {
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_1458ceb20;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* BGSRangeFormationsSingleton_scalar_deleting_destructor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_2(p + 0x48);
    BSTScatterTableBase_dtor(p + 0x18);
    DAT_1458ceb20 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d49800

// @f4 0x140d49860
// BGSSceneFillerSingleton::`scalar deleting destructor'
namespace f4m_140d49870 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140d49870 : BSTArrayHeapAllocator {
    BSTArrayBase items;               

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct TargetObject_140d49870 {
    void* unk00;                      
    ItemArray_140d49870 items;        
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a057e0;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

TargetObject_140d49870* BGSSceneFillerSingleton_scalar_deleting_destructor(TargetObject_140d49870* object, int flags)
{
    object->items.Destroy();
    DAT_145a057e0 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140d49870

// @f4 0x140d498f0
// BSFaceGenManager::`scalar deleting destructor'
namespace f4m_140d49900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSFaceGenManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFaceGenManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49900

// @f4 0x140d49950
// BSGFxEventBuffer::`scalar deleting destructor'
namespace f4m_140d49960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145aa46f8;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSGFxEventBuffer_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    DAT_145aa46f8 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49960

// @f4 0x140d499a0
// BSInputDeviceManager::`scalar deleting destructor'
namespace f4m_140d499b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSInputDeviceManager_dtor(void*, int);

void* BSInputDeviceManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSInputDeviceManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d499b0

// @f4 0x140d49a00
// BSInputEnableManager::`scalar deleting destructor'
namespace f4m_140d49a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSInputEnableManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSInputEnableManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSInputEnableManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49a10

// @f4 0x140d49a60
// BSMaterialManager::`scalar deleting destructor'
namespace f4m_140d49a70 {
struct MemoryManager;
struct PhysicsObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSMaterialManager_dtor(PhysicsObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PhysicsObject
{
    PhysicsObject* BSMaterialManager_scalar_deleting_destructor(uint32_t flags);
};

PhysicsObject* PhysicsObject::BSMaterialManager_scalar_deleting_destructor(uint32_t flags)
{
    BSMaterialManager_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140d49a70

// @f4 0x140d49ac0
// BSResourceReloadManager::`scalar deleting destructor'
namespace f4m_140d49ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResourceReloadManager_dtor(void*, int);

void* BSResourceReloadManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResourceReloadManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49ad0

// @f4 0x140d49b20
// BSThreadStagesManager::`scalar deleting destructor'
namespace f4m_140d49b30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThreadStagesManager_dtor(void*, int);

void* BSThreadStagesManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSThreadStagesManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49b30

// @f4 0x140d49b80
// BSTreeManager::`scalar deleting destructor'
namespace f4m_140d49b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTreeManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTreeManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTreeManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49b90

// @f4 0x140d49be0
// BackgroundScreenModel::`scalar deleting destructor'
namespace f4m_140d49bf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BackgroundScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BackgroundScreenModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BackgroundScreenModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49bf0

// @f4 0x140d49c40
// Calendar::`scalar deleting destructor'
namespace f4m_140d49c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Calendar_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Calendar_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Calendar_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49c50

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

// @f4 0x140d49cf0
// CombatManager::`scalar deleting destructor'
namespace f4m_140d49d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49d00

// @f4 0x140d49d50
// ConsoleLog::`scalar deleting destructor'
namespace f4m_140d49d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ConsoleLog_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleLog_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ConsoleLog_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49d60

// @f4 0x140d49db0
// ControlMap::`scalar deleting destructor'
namespace f4m_140d49dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ControlMap_dtor(void*, int);

void* ControlMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ControlMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49dc0

// @f4 0x140d49e10
// HelpMessageManager::Data::`scalar deleting destructor'
namespace f4m_140d49e20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* HelpMessageManager_Data_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49e20

// @f4 0x140d49e80
// MovementControllerActiveSetDescription::Description::`scalar deleting destructor'
namespace f4m_140d49e90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementControllerActiveSetDescription_Description_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d49e90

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

// @f4 0x140d49f40
// DynamicNavmesh::`scalar deleting destructor'
namespace f4m_140d49f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_dtor(void*, int);

void* DynamicNavmesh_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DynamicNavmesh_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49f50

// @f4 0x140d49fa0
// FileFinder::`scalar deleting destructor'
namespace f4m_140d49fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void FileFinder_dtor(void*, int);

void* FileFinder_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FileFinder_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49fb0

// @f4 0x140d4a000
// HelpMessageManager::`scalar deleting destructor'
namespace f4m_140d4a010 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d18578[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459da118;
void* BSTArray_dtor_20(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* HelpMessageManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTArray_dtor_20(&apArg1->m20, apArg2);
    apArg1->m10 = DAT_142d18578;
    DAT_1459da118 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a010

// @f4 0x140d4a070
// IMovementControllerNPCFunctor::`scalar deleting destructor'
namespace f4m_140d4a080 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void IMovementControllerNPCFunctor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IMovementControllerNPCFunctor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IMovementControllerNPCFunctor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a080

// @f4 0x140d4a0d0
// BSTreeManager::IQueryCullingCamera::`scalar deleting destructor'
namespace f4m_140d4a0e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIQueryCullingCamera@BSTreeManager@@)
namespace BSTreeManager {
    class IQueryCullingCamera {
    public:
        virtual ~IQueryCullingCamera() {}
    };
}

// src: RTTI (slot 0 of BSTreeManager::IQueryCullingCamera's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTreeManager::IQueryCullingCamera* object, unsigned int flags)
{
    object->BSTreeManager::IQueryCullingCamera::~IQueryCullingCamera();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d4a0e0

// @f4 0x140d4a120
// `anonymous namespace'::InitGameDataThread::`scalar deleting destructor'
namespace f4m_140d4a130 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* InitGameDataThread_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    CloseHandle(apArg1->m50);
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a130

// @f4 0x140d4a190
// LooksMenuEventHelper::`scalar deleting destructor'
namespace f4m_140d4a1a0 {
extern "C" void BSTEventSource_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_145a675a0;

extern "C" void* LooksMenuEventHelper_scalar_deleting_destructor(void* self, uint32_t flags)
{
    BSTEventSource_dtor(static_cast<uint8_t*>(self) + 8);
    DAT_145a675a0 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d4a1a0

// @f4 0x140d4a200
// Main::`scalar deleting destructor'
namespace f4m_140d4a210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Main_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Main_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Main_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a210

// @f4 0x140d4a260
// `anonymous namespace'::MainCullingCamera::`scalar deleting destructor'
namespace f4m_140d4a270 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d3baf0[];
extern char* DAT_145aa4738;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MainCullingCamera_scalar_deleting_destructor(char* arg0, uint8_t arg1)
{
    DAT_145aa4738 = 0;
    *reinterpret_cast<char**>(arg0) = DAT_142d3baf0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140d4a270

// @f4 0x140d4a2c0
// Explosion::Manager::`scalar deleting destructor'
namespace f4m_140d4a2d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Explosion_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Explosion_Manager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Explosion_Manager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a2d0

// @f4 0x140d4a320
// Hazard::Manager::`scalar deleting destructor'
namespace f4m_140d4a330 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140d4a330 : BSTArrayHeapAllocator {
    BSTArrayBase items;           

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Object_140d4a330 {
    uint64_t unk00;               
    ItemArray_140d4a330 array;    
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a6bd90;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

Object_140d4a330* Hazard_Manager_scalar_deleting_destructor(Object_140d4a330* object, int flags)
{
    object->array.Destroy();
    DAT_145a6bd90 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140d4a330

// @f4 0x140d4a3b0
// NonActorMagicCaster::Manager::`scalar deleting destructor'
namespace f4m_140d4a3c0 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a6ab60;

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct ArrayHolder_140d4a3c0 : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Owner_140d4a3c0 {
    void* unk00;
    ArrayHolder_140d4a3c0 array;
};

Owner_140d4a3c0* NonActorMagicCaster_Manager_scalar_deleting_destructor(Owner_140d4a3c0* owner, int flags)
{
    owner->array.Destroy();

    DAT_145a6ab60 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(owner, false);
    }

    return owner;
}
}   // namespace f4m_140d4a3c0

// @f4 0x140d4a440
// Projectile::Manager::`scalar deleting destructor'
namespace f4m_140d4a450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Projectile_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Projectile_Manager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Projectile_Manager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a450

// @f4 0x140d4a4a0
// MenuControls::`scalar deleting destructor'
namespace f4m_140d4a4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MenuControls_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MenuControls_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MenuControls_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a4b0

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

// @f4 0x140d4a550
// MessageMenuManager::`scalar deleting destructor'
namespace f4m_140d4a560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MessageMenuManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MessageMenuManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MessageMenuManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a560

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

// @f4 0x140d4a600
// MovementAvoidBoxManager::`scalar deleting destructor'
namespace f4m_140d4a610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAvoidBoxManager_dtor(void*, int);

void* MovementAvoidBoxManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementAvoidBoxManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a610

// @f4 0x140d4a660
// MovementControllerSetDescriptions::`scalar deleting destructor'
namespace f4m_140d4a670 {
extern void MovementControllerSetDescriptions_dtor(void *thisPtr);                          // MovementControllerSetDescriptions::~MovementControllerSetDescriptions  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);     // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];   // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;      // MemoryManager initFence

// MovementControllerSetDescriptions::`scalar deleting destructor'  // src: PDB 1.10.155
void *MovementControllerSetDescriptions_scalar_deleting_destructor(void *thisPtr, int shouldDeallocate)
{
    MovementControllerSetDescriptions_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace f4m_140d4a670

// @f4 0x140d4a6c0
// MovementNavmeshBoundsManager::`scalar deleting destructor'
namespace f4m_140d4a6d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementNavmeshBoundsManager_dtor(void*, int);

void* MovementNavmeshBoundsManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementNavmeshBoundsManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a6d0

// @f4 0x140d4a720
// NavMeshObstacleManager::`scalar deleting destructor'
namespace f4m_140d4a730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NavMeshObstacleManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshObstacleManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NavMeshObstacleManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a730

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

// @f4 0x140d4a800
// PipboyDataManager::`scalar deleting destructor'
namespace f4m_140d4a810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyDataManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyDataManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyDataManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a810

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

// @f4 0x140d4a8e0
// RegSettingCollection::`scalar deleting destructor'
namespace f4m_140d4a8f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void SettingCollectionList_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RegSettingCollection_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    SettingCollectionList_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a8f0

// @f4 0x140d4a940
// SubtitleInfo::`scalar deleting destructor'
namespace f4m_140d4a950 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* SubtitleInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a950

// @f4 0x140d4a9a0
// SubtitleManager::`scalar deleting destructor'
namespace f4m_140d4a9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0ae0;
void* BSTArray_dtor(void*);
void* BSTValueEventSource_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SubtitleManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(&apArg1->m28, apArg2);
    BSTArray_dtor(&apArg1->m8);
    DAT_1458d0ae0 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a9b0

// @f4 0x140d4aa10
// PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor::`scalar deleting destructor'
namespace f4m_140d4aa20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementControllerNPCFunctor_dtor(void* object);

namespace PlayerSleepWaitMovementControllerAdapter
{
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor, vtable slot 0 is its scalar deleting destructor)
	class SwitchToUnloadedSetControllerFunctor
	{
	public:
		virtual ~SwitchToUnloadedSetControllerFunctor() { IMovementControllerNPCFunctor_dtor(this); }

		void* PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_delet(unsigned int flags);
	};

	void* SwitchToUnloadedSetControllerFunctor::PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_delet(unsigned int flags)
	{
		this->SwitchToUnloadedSetControllerFunctor::~SwitchToUnloadedSetControllerFunctor();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_140d4aa20

// @f4 0x140d4aa70
// TESPageCache::`scalar deleting destructor'
namespace f4m_140d4aa80 {
struct MemoryManager;
struct SharedResourceOwner;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void TESPageCache_dtor(SharedResourceOwner* function);

struct SharedResourceOwner
{
    SharedResourceOwner* TESPageCache_scalar_deleting_destructor(uint32_t deleteFlags);
};

SharedResourceOwner* SharedResourceOwner::TESPageCache_scalar_deleting_destructor(uint32_t deleteFlags)
{
    TESPageCache_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_140d4aa80

// @f4 0x140d4aad0
// UI3DSceneManager::`scalar deleting destructor'
namespace f4m_140d4aae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void UI3DSceneManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* UI3DSceneManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UI3DSceneManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4aae0

// @f4 0x140d4ab30
// UIMessageQueue::`scalar deleting destructor'
namespace f4m_140d4ab40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UIMessageQueue_dtor(void*, int);

void* UIMessageQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UIMessageQueue_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4ab40

// @f4 0x140d4ab90
// UISaveLoadManager::`scalar deleting destructor'
namespace f4m_140d4aba0 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d3bb78[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSScaleformExternalTexture
{
public:
    ~BSScaleformExternalTexture();

private:
    uint64_t textureState[3];
};

class UISaveLoadManager;
extern UISaveLoadManager* DAT_1459da208;

class UISaveLoadManager
{
public:
    void* Destroy(unsigned int flags);

private:
    const void* const* managerVtable;
    uint64_t singletonBase;
    BSScaleformExternalTexture ScreenshotTexture;
    Scaleform::GFx::Value SaveLoadEntryList;
};

// src: PC_PDB_2019 0x140d4aba0 (UISaveLoadManager scalar deleting destructor)
void* UISaveLoadManager::Destroy(unsigned int flags)
{
    managerVtable = DAT_142d3bb78;
    SaveLoadEntryList.Reset();
    ScreenshotTexture.~BSScaleformExternalTexture();
    DAT_1459da208 = 0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140d4aba0

// @f4 0x140d4ac40
// `anonymous namespace'::VMInitThread::`scalar deleting destructor'
namespace f4m_140d4ac50 {
typedef void* Handle;
extern "C" __declspec(dllimport) int CloseHandle(Handle handle);

struct CriticalSection
{
    void* debugInfo;
    int32_t lockCount;
    int32_t recursionCount;
    Handle owningThread;
    Handle lockSemaphore;
    size_t spinCount;
};

struct ThreadState
{
    const void* vtable;
    CriticalSection handleLock;
    Handle threadHandle;
    uint32_t threadId;
    uint32_t affinityMask;
    const char* name;
    bool running;
};

struct WorkerThread : ThreadState
{
    Handle wakeEvent;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSThread_dtor(ThreadState* thread);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

WorkerThread* VMInitThread_scalar_deleting_destructor(WorkerThread* worker, uint32_t deleteFlags)
{
    CloseHandle(worker->wakeEvent);
    BSThread_dtor(worker);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, worker, false);
    }
    return worker;
}
}   // namespace f4m_140d4ac50

// @f4 0x140d4acd0
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d4ace0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d4ace0

// @f4 0x140d4ad30
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d4ad40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d4ad40

// @f4 0x140d4ad90
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140d4ada0 {
// BSTPoint2<int,BSTPointDefaultOps<int>>
struct BSTPoint2IntBSTPointDefaultOpsInt {
    BSTPoint2IntBSTPointDefaultOpsInt(const BSTPoint2IntBSTPointDefaultOpsInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTPoint2IntBSTPointDefaultOpsInt& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::Add(const BSTPoint2IntBSTPointDefaultOpsInt& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTPoint2IntBSTPointDefaultOpsInt));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTPoint2IntBSTPointDefaultOpsInt*>(data)[index]) BSTPoint2IntBSTPointDefaultOpsInt(item);
    }
    return index;
}
}   // namespace f4m_140d4ada0

// @f4 0x140d4ae00
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_140d4ae10 {
void* BSTObjectArena_Reserve_2(void*, void*);

int BSTObjectArena_Add_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_2(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140d4ae10

// @f4 0x140d4ae30
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140d4ae40 {
void* BSTObjectArena_Reserve_2(void*, void*);

int BSTObjectArena_Add_3(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_2(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140d4ae40

// @f4 0x140d4ae80
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d4ae90 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSFootstepEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace f4m_140d4ae90

// @f4 0x140d4aec0
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d4aed0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMainStatus_StageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace f4m_140d4aed0

// @f4 0x140d4af00
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d4af10 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>) */);
}
}   // namespace f4m_140d4af10

// @f4 0x140d4af40
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d4af50 {
struct BSTPoint2IntBSTPointDefaultOpsInt;  // BSTPoint2<int,BSTPointDefaultOps<int>>
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTPoint2<int,BSTPointDefaultOps<int>>) */);
}
}   // namespace f4m_140d4af50

// @f4 0x140d4af80
// BSFlattenedBoneTree::AdjustBonesWorldTranslate   bsflattenedbonetree.h:1110
namespace f4m_140d4af90 {
struct Vec3_140d4af90 {
    float x, y, z;
    void Add(const float* d) {
        x += d[0];
        y += d[1];
        z += d[2];
    }
};

struct Elem_140d4af90 {
    char pad[0x70];
    Vec3_140d4af90 pos;
    char pad2[0xa0 - 0x7c];
};

struct Owner_140d4af90 {
    char pad[0x140];
    int count;
    int pad2;
    Elem_140d4af90* elems;

    void BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta);
};

void Owner_140d4af90::BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta) {
    for (int i = 0; i < count; ++i) {
        Elem_140d4af90* e = &elems[i];
        e->pos.Add(delta);
    }
}
}   // namespace f4m_140d4af90

// @f4 0x140d4aff0
// BSCopyFile   bscoreutils_win32.inl:397
namespace f4m_140d4b000 {
extern "C" __declspec(dllimport) int __stdcall CopyFileA(const char*, const char*, int);

// src: PC_PDB_2019 0x140d4b000
int BSCopyFile(const char* apExistingFileNameC, const char* apNewFileNameC, int abFailIfExists)
{
    return CopyFileA(apExistingFileNameC, apNewFileNameC, abFailIfExists);
}
}   // namespace f4m_140d4b000

// @f4 0x140d4b000
// BSFindWindow   bscoreutils_win32.inl:916
namespace f4m_140d4b010 {
struct HWND__;
extern "C" __declspec(dllimport) HWND__* __stdcall FindWindowA(const char*, const char*);

// src: PC_PDB_2019 0x140d4b010
HWND__* BSFindWindow(const char* apClassNameC, const char* apWindowNameC)
{
    return FindWindowA(apClassNameC, apWindowNameC);
}
}   // namespace f4m_140d4b010

// @f4 0x140d4b010
// BSGetDriveType   bscoreutils_win32.inl:898
namespace f4m_140d4b020 {
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char*);

// src: reasoned from GetDriveTypeA and PC_PDB_2019 BSGetDriveType
unsigned int BSGetDriveTypeA(const char* apRootPathNameC)
{
    return GetDriveTypeA(apRootPathNameC);
}
}   // namespace f4m_140d4b020

// @f4 0x140d4b020
// BSGetLogicalDriveStrings   bscoreutils_win32.inl:1017
namespace f4m_140d4b030 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLogicalDriveStringsA(unsigned long, char*);

// src: PC_PDB_2019 0x140d4b030
unsigned long BSGetLogicalDriveStrings(unsigned long auiBufferLength, char* apBuffer)
{
    return GetLogicalDriveStringsA(auiBufferLength, apBuffer);
}
}   // namespace f4m_140d4b030

// @f4 0x140d4b030
// BSIsDebuggerPresent   bscoreutils_win32.inl:140
namespace f4m_140d4b040 {
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent(void);

// Returns whether a debugger is attached.
bool BSIsDebuggerPresent()
{
    return IsDebuggerPresent() == 1;
}
}   // namespace f4m_140d4b040

// @f4 0x140d4b060
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140d4b070 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140d4b070

// @f4 0x140d4b0d0
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140d4b0e0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140d4b0e0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140d4b0e0

// @f4 0x140d4b140
// BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140d4b150 {
extern "C" {
    void __fastcall BSFixedStringCS_ctor(void* dst, const void* src); // BSFixedStringCS copy ctor
    void __fastcall BSFixedStringCS_dtor(void* s); // BSFixedStringCS dtor
    void* __fastcall BSTGlobalEvent_EventSource_ctor_3(void* mem, void* arg); // EventSource<HUDSubtitleDisplayEvent> ctor
    void __fastcall BSTEventSource_Notify_4(void* src, const void* ev); // Notify

    extern void* DAT_145a66968;
    extern uint8_t* DAT_1458cec18;
    extern uint8_t DAT_145a669e0[];
}

struct BSFixedStringCS {
    const char* data;
    inline BSFixedStringCS(const BSFixedStringCS& o) { BSFixedStringCS_ctor(this, &o); }
    inline ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

struct SubtitleData {
    BSFixedStringCS s1;
    BSFixedStringCS s2;
};

struct OptionalSubtitle {
    uint8_t buf[sizeof(SubtitleData)];
    bool bSet;
    uint8_t unk[7];

    inline SubtitleData* ptr() { return reinterpret_cast<SubtitleData*>(buf); }
    inline ~OptionalSubtitle() {
        if (bSet) {
            ptr()->~SubtitleData();
        }
    }
};

struct SubtitleSource_140d4b150 {
    uint64_t unk0;
    SubtitleData m_08;
    uint8_t m_18;
    uint8_t unk1[7];
    BSSpinLock m_20;

    inline void* GetEventSource() {
        if (!DAT_145a66968) {
            DAT_145a66968 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a669e0, DAT_1458cec18 + 0x10);
        }
        return DAT_145a66968;
    }

    void BroadcastEvent();
};

// src: PC_PDB_2019 0x140d4b150
void SubtitleSource_140d4b150::BroadcastEvent() {
    BSAutoLock<BSSpinLock> guard(m_20);
    if (m_18) {
        OptionalSubtitle ev;
        ev.bSet = false;
        new (ev.ptr()) SubtitleData(m_08);
        ev.bSet = true;
        void* src = GetEventSource();
        BSTEventSource_Notify_4(static_cast<uint8_t*>(src) + 0x10, &ev);
    } else {
        OptionalSubtitle ev;
        ev.bSet = false;
        void* src = GetEventSource();
        BSTEventSource_Notify_4(static_cast<uint8_t*>(src) + 0x10, &ev);
    }
}
}   // namespace f4m_140d4b150

// @f4 0x140d4b2b0
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b2c0 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b2c0

// @f4 0x140d4b2e0
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b2f0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMainStatus_StageEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b2f0

// @f4 0x140d4b310
// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b320 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b320

// @f4 0x140d4b340
// BSTArray<BSTEventSink<OtherEventEnabledEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b350 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOtherEventEnabledEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b350

// @f4 0x140d4b370
// BSTArray<BSTEventSink<UserEventEnabledEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b380 {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkUserEventEnabledEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b380

// @f4 0x140d4b3a0
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b3b0 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b3b0

// @f4 0x140d4b3d0
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >::Clear   bstarray.inl:1188
namespace f4m_140d4b3e0 {
struct BSFixedString_FUN_141b41e60
{
	~BSFixedString_FUN_141b41e60() throw();
	const char* data;
};

struct Pair_140d4b3e0
{
	BSFixedString_FUN_141b41e60 first;      // 0x00
	BSFixedString_FUN_141b41e60 second;     // 0x08
	char pad[0x10];
};

// Heap block or inline storage for 8 elements (bit 31 of the capacity word = inline).
struct SmallAllocator_140d4b3e0
{
	void* GetData() { return (capacity >> 31) ? (void*)&storage : storage.heap; }

	uint32_t capacity;                      // 0x00
	uint32_t pad04;
	union {
		void* heap;                         // 0x08
		char local[0x100];
	} storage;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator_140d4b3e0* self) throw();

template <class T>
struct SmallArray_140d4b3e0 : public SmallAllocator_140d4b3e0, public BSTArrayBase
{
	T* data() { return (T*)GetData(); }
	void BSTArray_Clear_2(bool freeStorage);
};

template <class T>
void SmallArray_140d4b3e0<T>::BSTArray_Clear_2(bool freeStorage)
{
	if (data())
	{
		uint32_t count = size;
		T* items = data();
		for (uint32_t i = 0; i < count; ++i)
			items[i].~T();
		if (freeStorage)
			BSTSmallArrayHeapAllocatorCore_Deallocate(this);
		size = 0;
	}
}

template struct SmallArray_140d4b3e0<Pair_140d4b3e0>;
}   // namespace f4m_140d4b3e0

// @f4 0x140d4b4f0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b500 {
extern "C" void BSFixedStringCS_dtor(void* member);

struct _140d4b500_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x18];
    ~_140d4b500_Elem() { BSFixedStringCS_dtor(member); }
};

struct _ElementArray_140d4b500 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_140d4b500_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_140d4b500_Elem();
            ++p;
        }
    }

    void ClearElements_140d4b500(bool dealloc);
};

// Destroys all array elements via BSFixedStringCS_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_140d4b500::ClearElements_140d4b500(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_140d4b500_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b500

// @f4 0x140d4b560
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b570 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_Manager_TransientRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b570

// @f4 0x140d4b590
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b5a0 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b5a0

// @f4 0x140d4b5c0
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b5d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140d4b5d0

// @f4 0x140d4b5f0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b600 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern uint32_t BSInputEnableLayer_DecRef(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)
{
  int64_t value1;
  int value2;
  int64_t *value3;
  uint64_t value4;

  value3 = (int64_t *)*argument1;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value4 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value3;
        if ((value1 != 0) && (value2 = BSInputEnableLayer_DecRef((uint64_t)(value1)), value2 == 0)) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
          }
          MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
        }
        value3 = value3 + 1;
        value4 = value4 - 1;
      } while (value4 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140d4b600

// @f4 0x140d4b6a0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::Clear   bstarray.inl:1188
namespace f4m_140d4b6b0 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140d4b6b0 {
    uint8_t raw[0x8];
    ~_Elem_140d4b6b0() { BSFixedString_dtor(this); }
};

struct _SmallArr_140d4b6b0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x100];
    };
    uint32_t size;

    _Elem_140d4b6b0* Data() {
        return local ? (_Elem_140d4b6b0*)inlineBuf : (_Elem_140d4b6b0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140d4b6b0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140d4b6b0();
            ++p;
        }
    }

    void ClearElements_140d4b6b0(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140d4b6b0::ClearElements_140d4b6b0(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140d4b6b0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b6b0

// @f4 0x140d4b730
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::Clear   bstarray.inl:1188
namespace f4m_140d4b740 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct SmallArray_140d4b740
{
    uint32_t flags;                 // 0x00: bit 31 = elements are stored inline
    uint32_t pad04;
    BSFixedString_FUN_141b41e60* storage;   // 0x08: pointer, or the inline elements
    char pad10[0x48 - 0x10];
    uint32_t size;                  // 0x48

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_Clear_4(bool freeMemory) throw();
};

void SmallArray_140d4b740::BSTArray_Clear_4(bool freeMemory) throw()
{
    uint32_t local = flags >> 31;
    BSFixedString_FUN_141b41e60* first = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        BSFixedString_FUN_141b41e60* it = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].~BSFixedString_FUN_141b41e60();
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140d4b740

// @f4 0x140d4b7b0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b7c0 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_5(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = *argument1 + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140d4b7c0

// @f4 0x140d4b830
// BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b840 {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSInputEnableManager_EnableLayerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b840

// @f4 0x140d4b860
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,Setting *,BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0> > >::Clear   bsthashmap.h:283
namespace f4m_140d4b870 {
// src: reasoned name — releases the embedded block and frees the tracked node list.
// Stand-in for a node of the linked list owned by the block.
struct DisposeNode {
    char reserved[0x40];
    DisposeNode* next;   // +0x40
};

// Stand-in for the block embedded in the owner at offset +8.
struct DisposeBlock {
    uint32_t count;          // +0
    uint32_t reserved04;
    void* recycler;          // +8, in/out pointer consumed by the release helper
    DisposeNode* head;       // +0x10, head of the node list
};

struct DisposeOwner {
    uint32_t reserved0;
    DisposeBlock block;      // +8
};

void BSTBTreePolicy_ClearNode(void* context, void** inOut, void* state, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(void* context, void* node);

void ReleaseDisposeBlock(DisposeOwner* owner, bool flag)
{
    DisposeBlock* block = &owner->block;
    uint32_t state;
    BSTBTreePolicy_ClearNode(block, &block->recycler, &state, flag);
    if (flag) {
        DisposeNode* node = block->head;
        while (node) {
            DisposeNode* old = node;
            node = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(block, old);
        }
    }
    block->count = 0;
}
}   // namespace f4m_140d4b870

// @f4 0x140d4b8d0
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_140d4b8e0 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void BSTList_Clear(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_140d4b8e0

// @f4 0x140d4b950
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140d4b960 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140d4b960

// @f4 0x140d4baa0
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140d4bab0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_2(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140d4bab0

// @f4 0x140d4bbf0
// SettingCollectionMap<Setting>::Clear   setting.h:584
namespace f4m_140d4bc00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x120];
    uint8_t m120;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
    uint8_t pad48[0x20];
    uint32_t m68;
};

void BSTBTreePolicy_ClearNode(Object2*, void*, void*, int);
void BSFixedString_dtor(Object3*);

void SettingCollectionMap_Clear(Object* apArg1)
{
    void* allocatorUD;
    Object2* tree = (Object2*)((uint8_t*)apArg1 + 0x120);
    Object3* root = tree->m8;
    if (root != 0)
    {
        uint32_t count = root->m68;
        if (count != 0)
        {
            void** child = (void**)((uint8_t*)root + 0x40);
            Object3* key = root;
            do
            {
                BSTBTreePolicy_ClearNode(tree, child, &allocatorUD, 0);
                BSFixedString_dtor(key);
                key = (Object3*)((uint8_t*)key + 0x10);
                child = (void**)((uint8_t*)child + 8);
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(tree, child, &allocatorUD, 0);
        }
        root->m40 = tree->m10;
        root->m68 = 0;
        tree->m10 = root;
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
    else
    {
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
}
}   // namespace f4m_140d4bc00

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

// @f4 0x140d4be70
// FileFinder::Close   filefinder.h:160
namespace f4m_140d4be80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* FileFinder_pFinder;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void FileFinder_dtor(void*);

void FileFinder_Close()
{
    void* value = FileFinder_pFinder;
    if (value != 0) {
        FileFinder_dtor(value);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
}
}   // namespace f4m_140d4be80

// @f4 0x140d4bfa0
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create   bstsingleton.h:217
namespace f4m_140d4bfb0 {
// src: PC_PDB_2019 0x140d4bfb0
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create: builds the range-formations singleton in its
// static buffer (a lock and two empty handle-keyed maps) and records it as the instance.

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    volatile int iWriterThread;
    volatile int iLockCount;
};

template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    explicit BSTHashMap(const uint32_t* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t pad20;
    Entry* pEntries;

};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static T* Create();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM
{
    static T* pSingleton;
};

extern const uint32_t DAT_14378f314;  // deadbeef sentinel
extern const uint32_t DAT_14378f318;  // deadbeef sentinel

struct RangeFollowerInfo;
struct RangeLeaderInfo;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    uint32_t pad00;
    BSReadWriteLock MapsLock;
    BSTHashMap<uint32_t, RangeFollowerInfo*> FollowerInfoMap;
    BSTHashMap<uint32_t, RangeLeaderInfo*> LeaderInfoMap;

    BGSRangeFormationsSingleton() : FollowerInfoMap(&DAT_14378f314), LeaderInfoMap(&DAT_14378f318) {}
};

extern char DAT_145aa52d0[sizeof(BGSRangeFormationsSingleton)];  // cBuffer
extern BGSRangeFormationsSingleton* DAT_1458ceb20;  // pinstanceS

template <>
BGSRangeFormationsSingleton* BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create()
{
    BGSRangeFormationsSingleton* pSingleton = (BGSRangeFormationsSingleton*)DAT_145aa52d0;
    DAT_1458ceb20 = pSingleton;
    new (pSingleton) BGSRangeFormationsSingleton;
    return pSingleton;
}
}   // namespace f4m_140d4bfb0

// @f4 0x140d4c020
// BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::Create   bstsingleton.h:217
namespace f4m_140d4c030 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create_4()
{
    DAT_145a057e0 = DAT_145aa5340;
    BSTArrayHeapAllocator_ctor(DAT_145aa5348);
    BSTArrayBase_ctor(DAT_145aa5358);
    return DAT_145aa5340;
}
}   // namespace f4m_140d4c030

// @f4 0x140d4c230
// BSTSingletonSDMOpStaticBuffer<Explosion::Manager>::Create   bstsingleton.h:217
namespace f4m_140d4c240 {
extern unsigned char DAT_145ab3ab0[];
union LockStorage {
    volatile uint64_t whole;
    volatile uint32_t parts[2];
};
extern LockStorage DAT_145ab3ab4;
extern volatile uint32_t DAT_145ab3ab8;
extern unsigned char DAT_145ab3ac0[];
extern unsigned char DAT_145ab3ad0[];
extern unsigned char DAT_145ab3ad8[];
extern unsigned char DAT_145ab3ae8[];
extern volatile void* DAT_145a6ad70;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create_2(void)
{
    uint8_t* buffer = (uint8_t*)DAT_145ab3ab0;
    DAT_145ab3ab4.parts[0] = 0;
    DAT_145a6ad70 = buffer;
    DAT_145ab3ab8 = 0;
    (void)DAT_145ab3ab4.whole;
    BSTArrayHeapAllocator_ctor((void*)DAT_145ab3ac0);
    BSTArrayBase_ctor((void*)DAT_145ab3ad0);
    BSTArrayHeapAllocator_ctor((void*)DAT_145ab3ad8);
    BSTArrayBase_ctor((void*)DAT_145ab3ae8);
    return buffer;
}
}   // namespace f4m_140d4c240

// @f4 0x140d4c2a0
// BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::Create   bstsingleton.h:217
namespace f4m_140d4c2b0 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create_5()
{
    DAT_145a6bd90 = DAT_145ab3af0;
    BSTArrayHeapAllocator_ctor(DAT_145ab3af8);
    BSTArrayBase_ctor(DAT_145ab3b08);
    return DAT_145ab3af0;
}
}   // namespace f4m_140d4c2b0

// @f4 0x140d4c3f0
// BSTSingletonSDMOpStaticBuffer<SubtitleManager>::Create   bstsingleton.h:217
namespace f4m_140d4c400 {
extern int BSUntypedPointerHandle_hNull;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void BSTValueEventSource_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create_6()
{
    DAT_1458d0ae0 = DAT_145abd6d0;
    BSTArrayHeapAllocator_ctor(DAT_145abd6d8);
    BSTArrayBase_ctor(DAT_145abd6e8);
    DAT_145abd6f0 = BSUntypedPointerHandle_hNull;
    BSTValueEventSource_ctor(DAT_145abd6f8);
    return DAT_145abd6d0;
}
}   // namespace f4m_140d4c400

// @f4 0x140d4c480
// BGSTerrainManager::DeallocateStaticNodes   bgsterrainmanager.h:76
namespace f4m_140d4c490 {
// A reference-counted engine object: the vtable, then the shared count.
// src: reasoned name (??_7NiRefObject@@6B@: deleting destructor, DeleteThis)
struct NiRefObject {
    virtual void Unknown0();
    virtual void Release();
    long refCount;  // 0x08
};

// The module singletons cleared at shutdown.  src: reasoned name
extern "C" NiRefObject* BGSTerrainManager_spTreeNode;
extern "C" NiRefObject* BGSTerrainManager_spLODLandRoot;
extern "C" NiRefObject* BGSTerrainManager_spLODObjectRoot;
extern "C" NiRefObject* BGSTerrainManager_spWaterNode;

// Drops the global's reference and clears the slot.  src: reasoned name
static inline void ReleaseSlot(NiRefObject*& slot)
{
    NiRefObject* object = slot;
    if (object != NULL) {
        slot = NULL;
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->Release();
    }
}

void BGSTerrainManager_DeallocateStaticNodes()
{
    ReleaseSlot(BGSTerrainManager_spTreeNode);
    ReleaseSlot(BGSTerrainManager_spLODLandRoot);
    ReleaseSlot(BGSTerrainManager_spLODObjectRoot);
    ReleaseSlot(BGSTerrainManager_spWaterNode);
}
}   // namespace f4m_140d4c490

// @f4 0x140d4c520
// Sky::DeleteInstance   sky.h:441
namespace f4m_140d4c530 {
// Reference: saved FNV singleton material teardown. Target singleton independently bound; concrete type unknown.
struct Child {virtual ~Child();};extern Child* Sky_pInstance;
void Sky_DeleteInstance(){delete Sky_pInstance;Sky_pInstance=0;}
}   // namespace f4m_140d4c530

// @f4 0x140d4c560
// BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::Destroy   bstsingleton.h:225
namespace f4m_140d4c570 {
extern "C" void BSTEventSource_dtor_3(void* arg1);

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_Destroy(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor_3((uint8_t*)self + 8);
    DAT_1459d75c8 = 0;
}
}   // namespace f4m_140d4c570

// @f4 0x140d4c620
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Destroy   bstsingleton.h:225
namespace f4m_140d4c630 {
void BSTScatterTableBase_dtor(char*);
void BSTScatterTableBase_dtor_2(char*);
extern char* DAT_1458ceb20;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMOpStaticBuffer_Destroy_2(char* arg0)
{
    BSTScatterTableBase_dtor_2((arg0 + 0x48));
    BSTScatterTableBase_dtor((arg0 + 0x18));
    DAT_1458ceb20 = 0;
}
}   // namespace f4m_140d4c630

// @f4 0x140d4c650
// BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::Destroy   bstsingleton.h:225
namespace f4m_140d4c660 {
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" uint64_t DAT_145a057e0;

struct SubObj {
    BSTArrayHeapAllocator alloc;     // 0x00
    uint32_t lock;                   // 0x10
};

struct AllocatorPool {
    char pad0[8];                    // 0x00
    SubObj sub;                      // 0x08
};

void BSTSingletonSDMOpStaticBuffer_Destroy_3(AllocatorPool* pool) {
    SubObj* s = &pool->sub;
    if (s->alloc.data != nullptr) {
        s->alloc.Deallocate();
        s->lock = 0;
    }
    BSTArrayBase_dtor(&s->lock);
    BSTArrayHeapAllocator_dtor(&s->alloc);
    DAT_145a057e0 = 0;
}
}   // namespace f4m_140d4c660

// @f4 0x140d4c860
// BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::Destroy   bstsingleton.h:225
namespace f4m_140d4c870 {
extern "C" void BSTEventSource_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_145a675a0;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_Destroy_4(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor((uint8_t*)self + 8);
    DAT_145a675a0 = 0;
}
}   // namespace f4m_140d4c870

// @f4 0x140d4c8a0
// BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::Destroy   bstsingleton.h:225
namespace f4m_140d4c8b0 {
// Resets the array's size field.  src: reasoned name
void BSTArrayBase_dtor(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void BSTArrayHeapAllocator_dtor(void* array);

// Global array pointer cleared when the array is released.  src: reasoned name
extern "C" void* DAT_145a6bd90;

// Heap array of pointers.  src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Object holding the array at +8.  src: reasoned name
struct ArrayOwner {
    char pad000[8];
    PointerArray array;     // +8
};

// Releases the object's array and clears the global.  src: reasoned name
void BSTSingletonSDMOpStaticBuffer_Destroy_5(ArrayOwner* self)
{
    PointerArray* array = &self->array;
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
    DAT_145a6bd90 = 0;
}
}   // namespace f4m_140d4c8b0

// @f4 0x140d4c8f0
// BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>::Destroy   bstsingleton.h:225
namespace f4m_140d4c900 {
// BSTSingletonSDMOpStaticBuffer_Destroy_6: tears down the given object, the one DAT_145a6ab60 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void BSTSingletonSDMOpStaticBuffer_Destroy_6(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6ab60 = 0;
}
}   // namespace f4m_140d4c900

// @f4 0x140d4ca40
// BSTSingletonSDMOpStaticBuffer<SubtitleManager>::Destroy   bstsingleton.h:225
namespace f4m_140d4ca50 {
struct SubtitleEntry;

struct SubtitleArray
{
    SubtitleEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct SubtitleDisplayEventSource
{
    const void* dispatch;
};

struct SubtitleManager
{
    const void* dispatch;
    SubtitleArray subtitles;
    void* displayContext;
    SubtitleDisplayEventSource displayEvents;
};

extern SubtitleManager* DAT_1458d0ae0;
void BSTValueEventSource_dtor(SubtitleDisplayEventSource* events);
void BSTArray_dtor(SubtitleArray* subtitles);

void BSTSingletonSDMOpStaticBuffer_Destroy_7(SubtitleManager* manager)
{
    BSTValueEventSource_dtor(&manager->displayEvents);
    BSTArray_dtor(&manager->subtitles);
    DAT_1458d0ae0 = 0;
}
}   // namespace f4m_140d4ca50

// @f4 0x140d4caf0
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_140d4cb00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_140d4cb00

// @f4 0x140d4cba0
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >::DestructItems   bstarray.inl:1452
namespace f4m_140d4cbb0 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cbb0
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4cbb0

// @f4 0x140d4cc00
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >::DestructItems   bstarray.inl:1452
namespace f4m_140d4cc10 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cc10
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4cc10

// @f4 0x140d4cc60
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d4cc70 {
void BSFixedStringCS_dtor(void* str); // destroys a fixed string

// src: reasoned (a 32-byte entry named at 0x08)
struct Entry_140d4cc70
{
    uint64_t key;     // 0x00
    uint8_t  name[8]; // 0x08
    uint64_t unk10[2];
};

// src: reasoned
struct EntryArray_140d4cc70
{
    void BSTArray_DestructItems(uint32_t start, uint32_t count);

    Entry_140d4cc70* data; // 0x00
};

// Destroys the names of count entries from the start index.
void EntryArray_140d4cc70::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    Entry_140d4cc70* entry = &data[start];
    for (uint32_t i = 0; i < count; ++i, ++entry)
    {
        BSFixedStringCS_dtor(entry->name);
    }
}
}   // namespace f4m_140d4cc70

// @f4 0x140d4ccd0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d4cce0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSInputEnableLayer {
public:
    unsigned BSInputEnableLayer_DecRef();

    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->BSInputEnableLayer_DecRef() == 0)
            delete previous;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template <class T, class Allocator>
// src: PC_PDB_2019 0x140d4cce0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>,
                       BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_140d4cce0

// @f4 0x140d4cd50
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::DestructItems   bstarray.inl:1452
namespace f4m_140d4cd60 {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_DestructItems_2(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_DestructItems_2(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d4cd60

// @f4 0x140d4cda0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::DestructItems   bstarray.inl:1452
namespace f4m_140d4cdb0 {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_DestructItems_3(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_DestructItems_3(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d4cdb0

// @f4 0x140d4cdf0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d4ce00 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class HelpMessageManager {
public:
    class Data {
        unsigned char prefix[8];
        BSFixedString firstString;
        BSFixedString secondString;
        BSFixedString thirdString;
        unsigned char suffix[32];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4ce00
void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef HelpMessageManager::Data Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4ce00

// @f4 0x140d4ce60
// BSAudioCallbacks::DoNothingPostProcessFunc   bsaudiodefines.h:46
namespace f4m_140d4ce70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSAudioCallbacks_DoNothingPostProcessFunc_2()
{
}
}   // namespace f4m_140d4ce70

// @f4 0x140d4ce70
// BSTCommonMessageQueue<BSPackedTask>::DoTryPop   bstmessagequeue.h:85
namespace f4m_140d4ce80 {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 6 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool BSTCommonMessageQueue_DoTryPop(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace f4m_140d4ce80

// @f4 0x140d4ce80
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPop   bstmessagequeue.h:655
namespace f4m_140d4ce90 {
class ScrapHeap
{
public:
    void ScrapHeap_Deallocate(void* memory);
};

struct BSPackedTask
{
    uint64_t data[16];
};

struct BSPackedTaskNode
{
    BSPackedTaskNode* next;  // 00
    BSPackedTask value;      // 08
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message);
    virtual bool TryPush(const T& message);
    virtual bool Pop(T& message);
    virtual bool TryPop(T& message);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    BSSpinLock lock;  // 08
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    ScrapHeap* scrapHeap;     // 10
    BSPackedTaskNode* head;   // 18
};

// Takes the first queued task, if any, and returns its node to the scrap heap.
// src: RTTI (vtable slot 6 of BSTCommonScrapHeapMessageQueue<BSPackedTask>); DoTryPop is a reasoned name, the
// non-locking pop that TryPop forwards to.
template <>
bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPop(BSPackedTask& message)
{
    BSPackedTaskNode* node = head;
    if (node) {
        message = node->value;
        head = node->next;
        scrapHeap->ScrapHeap_Deallocate(node);
        return true;
    }
    return false;
}
}   // namespace f4m_140d4ce90

// @f4 0x140d4cf40
// BSTCommonMessageQueue<BSPackedTask>::DoTryPush   bstmessagequeue.h:84
namespace f4m_140d4cf50 {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 5 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool BSTCommonMessageQueue_DoTryPush(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace f4m_140d4cf50

// @f4 0x140d4cf50
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPush   bstmessagequeue.h:630
namespace f4m_140d4cf60 {
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t size, uint32_t align);
extern "C" void* memset_f(void* dst, int val, size_t size);

struct Cls_140d4cf60 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Node_140d4cf60 {
    Node_140d4cf60* next;
    uint8_t data[0x80];
};

extern "C" bool BSTCommonScrapHeapMessageQueue_DoTryPush(Cls_140d4cf60* self, const void* src)
{
    Node_140d4cf60* node = static_cast<Node_140d4cf60*>(ScrapHeap_Allocate(self->unk10, 0x88, 8));
    if (node != nullptr) {
        node->next = nullptr;
        memset_f(node->data, 0, 0x80);
    }
    memcpy(node->data, src, 0x80);
    if (self->unk18 == nullptr) {
        self->unk20 = &self->unk18;
    }
    void** tail = static_cast<void**>(self->unk20);
    *tail = node;
    node->next = nullptr;
    self->unk20 = node;
    return true;
}
}   // namespace f4m_140d4cf60

// @f4 0x140d4d100
// BSParticleSystemManager::FreeMasterParticleSystemManager   bsparticlesystemmanager.h:93
namespace f4m_140d4d110 {
class RefCounted_140d4d110
{
public:
    virtual void Unk00();
    virtual void DeleteThis();          // 0x08

    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;                  // 0x08
};

extern RefCounted_140d4d110* BSParticleSystemManager_spInstance;

void NiAVObject_AttachParent(RefCounted_140d4d110* object, void* arg);

void BSParticleSystemManager_FreeMasterParticleSystemManager()
{
    NiAVObject_AttachParent(BSParticleSystemManager_spInstance, 0);
    RefCounted_140d4d110* old = BSParticleSystemManager_spInstance;
    if (old)
    {
        BSParticleSystemManager_spInstance = 0;
        old->DecRef();
    }
}
}   // namespace f4m_140d4d110

// @f4 0x140d4d160
// `anonymous namespace'::MainCullingCamera::GetCamera   main.cpp:1015
namespace f4m_140d4d170 {
extern "C" void* Main_spWorldRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* MainCullingCamera_GetCamera() { return ((Obj*)Main_spWorldRoot)->m_v; }
}   // namespace f4m_140d4d170

// @f4 0x140d4d170
// ScreenSplatter::GetCamera   screensplatter.h:137
namespace f4m_140d4d180 {
extern void* ScreenSplatter_spCamera;

void* ScreenSplatter_GetCamera()
{
    return ScreenSplatter_spCamera;
}
}   // namespace f4m_140d4d180

// @f4 0x140d4d180
// BSPathingRequest::GetCenter   bspathingrequest.h:161
namespace f4m_140d4d190 {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_GetCenter(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_140d4d190

// @f4 0x140d4d190
// Sun::GetCloudSunLight   sun.h:102
namespace f4m_140d4d1a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* Sun_GetCloudSunLight(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_140d4d1a0

// @f4 0x140d4d1a0
// BSSceneGraph::GetCullingProcess   bsscenegraph.h:78
namespace f4m_140d4d1b0 {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* BSSceneGraph_GetCullingProcess(Obj* self) { return self->m_value; }
}   // namespace f4m_140d4d1b0

// @f4 0x140d4d1b0
// TESImageSpaceModifier::GetEnable   tesimagespacemodifier.h:383
namespace f4m_140d4d1c0 {
extern uint8_t TESImageSpaceModifier_bEnable;

uint32_t TESImageSpaceModifier_GetEnable()
{
    return TESImageSpaceModifier_bEnable;
}
}   // namespace f4m_140d4d1c0

// @f4 0x140d4d1c0
// Main::GetFreezeNextFrame   main.h:309
namespace f4m_140d4d1d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
};

unsigned int Main_GetFreezeNextFrame(UnkObject* self) {
    return self->unk2B;
}
}   // namespace f4m_140d4d1d0

// @f4 0x140d4d1d0
// IAnimationGraphManagerHolder::GetGraphVariable   ianimationgraphmanagerholder.h:77
namespace f4m_140d4d1e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void IAnimationGraphManagerHolder_GetGraphVariable(Object* apArg1)
{
    apArg1->vf17();
}
}   // namespace f4m_140d4d1e0

// @f4 0x140d4d1e0
// IOManager::GetPaused   iomanager.h:319
namespace f4m_140d4d1f0 {
// movzx eax, byte ptr [rcx + 0x1438]. // src: reasoned name

unsigned char IOManager_GetPaused(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x1438);
}
}   // namespace f4m_140d4d1f0

// @f4 0x140d4d1f0
// MenuCursor::GetShouldForceOSCursor   menucursor.h:59
namespace f4m_140d4d200 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t MenuCursor_GetShouldForceOSCursor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x54));
    *reinterpret_cast<uint8_t*>((arg0 + 0x54)) = 0x0;
    return value1;
}
}   // namespace f4m_140d4d200

// @f4 0x140d4d200
// TESObjectCELL::GetSkyLightShadows   tesobjectcell.h:701
namespace f4m_140d4d210 {
// TESObjectCELL_GetSkyLightShadows: tests two status bits packed into the 16-bit word at offset 0x40.
// src: reasoned name (the word holds flag bits 8 and 11 of the object's status).
bool TESObjectCELL_GetSkyLightShadows(const void* object) {
    uint16_t flags = *reinterpret_cast<const uint16_t*>(
        static_cast<const char*>(object) + 0x40);

    uint8_t first = static_cast<uint8_t>(flags >> 8);
    uint8_t second = static_cast<uint8_t>(flags >> 11);
    return (first & 1) && (second & 1);
}
}   // namespace f4m_140d4d210

// @f4 0x140d4d220
// Sun::GetSunQueryGeo   sun.h:110
namespace f4m_140d4d230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* Sun_GetSunQueryGeo(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_140d4d230

// @f4 0x140d4d260
// BSFadeNode::IncFadeCounter   bsfadenode.h:233
namespace f4m_140d4d270 {
extern unsigned int BSFadeNode_iFadeCounter;
void BSFadeNode_IncFadeCounter()
{
    ++BSFadeNode_iFadeCounter;
}
}   // namespace f4m_140d4d270

// @f4 0x140d4d270
// BSSearchPath::InitCallback   bssearchpath.h:62
namespace f4m_140d4d280 {
extern char BSSearchPath_GetBSSearchPath_2[];
extern char* NiSearchPath_spSearchPathCreateCallback;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSSearchPath_InitCallback()
{
    NiSearchPath_spSearchPathCreateCallback = BSSearchPath_GetBSSearchPath_2;
}
}   // namespace f4m_140d4d280

// @f4 0x140d4d280
// SettingT<RegSettingCollection>::InitCollection   setting.h:1137
namespace f4m_140d4d290 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void* SettingT_pCollection_3;
extern "C" uint8_t DAT_142d3ba98[];

struct RegSettingCollection_140d4d290 {
    void* vftable;
    uint8_t unk08;
    uint8_t unk09[0x107];
    void* unk110;
    void* unk118;
    void* unk120;
};

extern "C" void SettingT_InitCollection()
{
    if (SettingT_pCollection_3 != nullptr) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    RegSettingCollection_140d4d290* obj = static_cast<RegSettingCollection_140d4d290*>(
        MemoryManager_Allocate(DAT_1438cc980, 0x128, false, false));
    if (obj != nullptr) {
        obj->unk110 = nullptr;
        obj->unk08 = 0;
        obj->unk118 = nullptr;
        obj->unk120 = nullptr;
        obj->vftable = DAT_142d3ba98;
        SettingT_pCollection_3 = obj;
    } else {
        SettingT_pCollection_3 = nullptr;
    }
}
}   // namespace f4m_140d4d290

// @f4 0x140d4d310
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::InitSDM   bspointerhandlemanager.h:124
namespace f4m_140d4d320 {
extern uint32_t BSPointerHandleManager_iFreeListHead;
extern uint32_t BSPointerHandleManager_iFreeListTail;
extern uint8_t BSPointerHandleManager_HandleEntries[];
void memset_f(uint64_t, uint64_t, uint64_t);

void BSPointerHandleManager_InitSDM(void)

{
  uint32_t value1;
  uint32_t value2;
  uint32_t *destination3;
  
  BSPointerHandleManager_iFreeListHead = 0;
  memset_f((uint64_t)(reinterpret_cast<uintptr_t>(BSPointerHandleManager_HandleEntries)),(uint64_t)(0),(uint64_t)(0x2000000));
  destination3 = (uint32_t *)reinterpret_cast<uintptr_t>(BSPointerHandleManager_HandleEntries);
  value2 = 0;
  do {
    value1 = value2 + 1;
    if (value1 < 0x200000) {
      value2 = value1;
    }
    *destination3 = *destination3 & 0xffe00000;
    *destination3 = *destination3 | value2 & 0x1fffff;
    destination3 = destination3 + 4;
    value2 = value1;
  } while (value1 < 0x200000);
  BSPointerHandleManager_iFreeListTail = 0x1fffff;
  return;
}
}   // namespace f4m_140d4d320

// @f4 0x140d4d380
// BSTSingletonSDM<MovementControllerSetDescriptions,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d390 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4728;
extern SingletonSource DAT_145ab3e50;
Singleton* MovementControllerSetDescriptions_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_3()
{
    if (!DAT_145aa4728)
        DAT_145aa4728 = MovementControllerSetDescriptions_ctor(&DAT_145ab3e50);
}
}   // namespace f4m_140d4d390

// @f4 0x140d4d3b0
// BSTSingletonSDM<ActorEquipManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d3c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c8;
extern SingletonSource DAT_145ab38d0;
Singleton* ActorEquipManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_4()
{
    if (!DAT_1459d75c8)
        DAT_1459d75c8 = ActorEquipManager_ctor(&DAT_145ab38d0);
}
}   // namespace f4m_140d4d3c0

// @f4 0x140d4d3e0
// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d3f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4710;
extern SingletonSource DAT_145ab3930;
Singleton* ActorMediator_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_5()
{
    if (!DAT_145aa4710)
        DAT_145aa4710 = ActorMediator_ctor(&DAT_145ab3930);
}
}   // namespace f4m_140d4d3f0

// @f4 0x140d4d410
// BSTSingletonSDM<AnimationObjects,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c0;
extern SingletonSource DAT_145ab3950;
Singleton* AnimationObjects_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_6()
{
    if (!DAT_1459d75c0)
        DAT_1459d75c0 = AnimationObjects_ctor(&DAT_145ab3950);
}
}   // namespace f4m_140d4d420

// @f4 0x140d4d440
// BSTSingletonSDM<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d450 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59110;
extern SingletonSource DAT_145ab3980;
Singleton* AttractionObjectLOSManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_7()
{
    if (!DAT_145a59110)
        DAT_145a59110 = AttractionObjectLOSManager_ctor(&DAT_145ab3980);
}
}   // namespace f4m_140d4d450

// @f4 0x140d4d470
// BSTSingletonSDM<BGSAIOperationsMeter,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d480 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a01710;
extern SingletonSource DAT_145aa5280;
Singleton* BGSAIOperationsMeter_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_8()
{
    if (!DAT_145a01710)
        DAT_145a01710 = BGSAIOperationsMeter_ctor(&DAT_145aa5280);
}
}   // namespace f4m_140d4d480

// @f4 0x140d4d4a0
// BSTSingletonSDM<BGSCreatedObjectManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d4b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0788;
extern SingletonSource DAT_145abc280;
Singleton* BGSCreatedObjectManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_9()
{
    if (!DAT_1458d0788)
        DAT_1458d0788 = BGSCreatedObjectManager_ctor(&DAT_145abc280);
}
}   // namespace f4m_140d4d4b0

// @f4 0x140d4d4d0
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_10()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = BGSDecalManager_ctor(&DAT_145aa8960);
}
}   // namespace f4m_140d4d4e0

// @f4 0x140d4d500
// BSTSingletonSDM<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bd0;
extern SingletonSource DAT_145aaac60;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_11()
{
    if (!DAT_1458d4bd0)
        DAT_1458d4bd0 = BGSDismembermentManager_ctor(&DAT_145aaac60);
}
}   // namespace f4m_140d4d510

// @f4 0x140d4d530
// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4718;
extern SingletonSource DAT_145ab39e0;
Singleton* BGSFootstepManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_12()
{
    if (!DAT_145aa4718)
        DAT_145aa4718 = BGSFootstepManager_ctor(&DAT_145ab39e0);
}
}   // namespace f4m_140d4d540

// @f4 0x140d4d560
// BSTSingletonSDM<BGSGrassManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d570 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0a98;
extern SingletonSource DAT_145ab30e0;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_13()
{
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = BGSGrassManager_ctor(&DAT_145ab30e0);
}
}   // namespace f4m_140d4d570

// @f4 0x140d4d590
// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d5a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da120;
extern SingletonSource DAT_145ac60a0;
Singleton* BGSImpactManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_14()
{
    if (!DAT_1459da120)
        DAT_1459da120 = BGSImpactManager_ctor(&DAT_145ac60a0);
}
}   // namespace f4m_140d4d5a0

// @f4 0x140d4d5c0
// BSTSingletonSDM<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d5d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4980;
extern SingletonSource DAT_145aa8860;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_15()
{
    if (!DAT_1458d4980)
        DAT_1458d4980 = BGSInventoryInterface_ctor(&DAT_145aa8860);
}
}   // namespace f4m_140d4d5d0

// @f4 0x140d4d5f0
// BSTSingletonSDM<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d600 {
extern void* DAT_1458ceb20;
void* BSTSingletonSDMOpStaticBuffer_Create();

void BSTSingletonSDM_InitSDM_16()
{
    if (DAT_1458ceb20 == 0)
    {
        DAT_1458ceb20 = BSTSingletonSDMOpStaticBuffer_Create();
    }
}
}   // namespace f4m_140d4d600

// @f4 0x140d4d610
// BSTSingletonSDM<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d620 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_InitSDM_17()
{
    if (DAT_145a057e0 == 0)
    {
        DAT_145a057e0 = DAT_145aa5340;
        BSTArrayHeapAllocator_ctor(DAT_145aa5348);
        BSTArrayBase_ctor(DAT_145aa5358);
        DAT_145a057e0 = DAT_145aa5340;
    }
}
}   // namespace f4m_140d4d620

// @f4 0x140d4d660
// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d670 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f8;
extern SingletonSource DAT_145ab35e0;
Singleton* BGSStoryManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_18()
{
    if (!DAT_1458d32f8)
        DAT_1458d32f8 = BGSStoryManager_ctor(&DAT_145ab35e0);
}
}   // namespace f4m_140d4d670

// @f4 0x140d4d690
// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d6a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0778;
extern SingletonSource DAT_145ab3640;
Singleton* BGSStoryTeller_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_19()
{
    if (!DAT_1458d0778)
        DAT_1458d0778 = BGSStoryTeller_ctor(&DAT_145ab3640);
}
}   // namespace f4m_140d4d6a0

// @f4 0x140d4d6c0
// BSTSingletonSDM<BSFaceGenManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d6d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0880;
extern SingletonSource DAT_145aa5360;
Singleton* BSFaceGenManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_20()
{
    if (!DAT_1458d0880)
        DAT_1458d0880 = BSFaceGenManager_ctor(&DAT_145aa5360);
}
}   // namespace f4m_140d4d6d0

// @f4 0x140d4d6f0
// BSTSingletonSDM<BSGFxEventBuffer,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d700 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa46f8;
extern SingletonSource DAT_145aa48d0;
Singleton* BSGFxEventBuffer_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_21()
{
    if (!DAT_145aa46f8)
        DAT_145aa46f8 = BSGFxEventBuffer_ctor(&DAT_145aa48d0);
}
}   // namespace f4m_140d4d700

// @f4 0x140d4d720
// BSTSingletonSDM<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d730 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59238;
extern SingletonSource DAT_145abc080;
Singleton* BSIdleInputWatcher_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_22()
{
    if (!DAT_145a59238)
        DAT_145a59238 = BSIdleInputWatcher_ctor(&DAT_145abc080);
}
}   // namespace f4m_140d4d730

// @f4 0x140d4d750
// BSTSingletonSDM<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d760 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f668;
extern SingletonSource DAT_145aa4740;
Singleton* BSInputDeviceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_23()
{
    if (!DAT_145a5f668)
        DAT_145a5f668 = BSInputDeviceManager_ctor(&DAT_145aa4740);
}
}   // namespace f4m_140d4d760

// @f4 0x140d4d780
// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d790 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4700;
extern SingletonSource DAT_145aa5150;
Singleton* BSPathEventManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_24()
{
    if (!DAT_145aa4700)
        DAT_145aa4700 = BSPathEventManager_ctor(&DAT_145aa5150);
}
}   // namespace f4m_140d4d790

// @f4 0x140d4d7b0
// BSTSingletonSDM<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d7c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4708;
extern SingletonSource DAT_145aa5250;
Singleton* BSResourceReloadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_25()
{
    if (!DAT_145aa4708)
        DAT_145aa4708 = BSResourceReloadManager_ctor(&DAT_145aa5250);
}
}   // namespace f4m_140d4d7c0

// @f4 0x140d4d7e0
// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d7f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458de410;
extern SingletonSource DAT_145aa5010;
Singleton* BSScaleformManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_26()
{
    if (!DAT_1458de410)
        DAT_1458de410 = BSScaleformManager_ctor(&DAT_145aa5010);
}
}   // namespace f4m_140d4d7f0

// @f4 0x140d4d810
// BSTSingletonSDM<BSTreeManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d820 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0890;
extern SingletonSource DAT_145ab3750;
Singleton* BSTreeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_27()
{
    if (!DAT_1458d0890)
        DAT_1458d0890 = BSTreeManager_ctor(&DAT_145ab3750);
}
}   // namespace f4m_140d4d820

// @f4 0x140d4d840
// BSTSingletonSDM<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d850 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f890;
extern SingletonSource DAT_145abc110;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_28()
{
    if (!DAT_145a5f890)
        DAT_145a5f890 = BackgroundScreenModel_ctor(&DAT_145abc110);
}
}   // namespace f4m_140d4d850

// @f4 0x140d4d870
// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d880 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4720;
extern SingletonSource DAT_145ab3e10;
Singleton* CharacterCollisionHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_29()
{
    if (!DAT_145aa4720)
        DAT_145aa4720 = CharacterCollisionHandler_ctor(&DAT_145ab3e10);
}
}   // namespace f4m_140d4d880

// @f4 0x140d4d8a0
// BSTSingletonSDM<CombatManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d8b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dc8;
extern SingletonSource DAT_145ab3a50;
Singleton* CombatManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_30()
{
    if (!DAT_1459d9dc8)
        DAT_1459d9dc8 = CombatManager_ctor(&DAT_145ab3a50);
}
}   // namespace f4m_140d4d8b0

// @f4 0x140d4d900
// BSTSingletonSDM<ControlMap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d910 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da210;
extern SingletonSource DAT_145aa4780;
Singleton* ControlMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_31()
{
    if (!DAT_1459da210)
        DAT_1459da210 = ControlMap_ctor(&DAT_145aa4780);
}
}   // namespace f4m_140d4d910

// @f4 0x140d4d930
// BSTSingletonSDM<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d940 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e0ae8;
extern SingletonSource DAT_145aa50b0;
Singleton* DynamicNavmesh_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_32()
{
    if (!DAT_1458e0ae8)
        DAT_1458e0ae8 = DynamicNavmesh_ctor(&DAT_145aa50b0);
}
}   // namespace f4m_140d4d940

// @f4 0x140d4d960
// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d970 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad0;
extern SingletonSource DAT_145aa8930;
Singleton* FOCollisionListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_33()
{
    if (!DAT_1458d0ad0)
        DAT_1458d0ad0 = FOCollisionListener_ctor(&DAT_145aa8930);
}
}   // namespace f4m_140d4d970

// @f4 0x140d4d990
// BSTSingletonSDM<FavoritesManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d9a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5fc90;
extern SingletonSource DAT_145abc3e0;
Singleton* FavoritesManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_34()
{
    if (!DAT_145a5fc90)
        DAT_145a5fc90 = FavoritesManager_ctor(&DAT_145abc3e0);
}
}   // namespace f4m_140d4d9a0

// @f4 0x140d4d9c0
// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d9d0 {
extern unsigned char DAT_145abc140[];
extern void* DAT_145a600f0;
void* FlatScreenModel_ctor(void*);

void BSTSingletonSDM_InitSDM_35()
{
    if (DAT_145a600f0 == 0)
    {
        DAT_145a600f0 = FlatScreenModel_ctor(DAT_145abc140);
    }
}
}   // namespace f4m_140d4d9d0

// @f4 0x140d4d9f0
// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da00 {
struct GameUIModel;

extern GameUIModel* DAT_145a62f40;
extern GameUIModel DAT_145abc1b0;
GameUIModel* GameUIModel_ctor(GameUIModel* storage);

void BSTSingletonSDM_InitSDM_36()
{
    if (DAT_145a62f40 == 0)
    {
        DAT_145a62f40 = GameUIModel_ctor(&DAT_145abc1b0);
    }
}
}   // namespace f4m_140d4da00

// @f4 0x140d4da20
// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d3308;
extern SingletonSource DAT_145abd8f0;
Singleton* GameVM_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_37()
{
    if (!DAT_1458d3308)
        DAT_1458d3308 = GameVM_ctor(&DAT_145abd8f0);
}
}   // namespace f4m_140d4da30

// @f4 0x140d4da50
// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a60168;
extern SingletonSource DAT_145abc260;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_38()
{
    if (!DAT_145a60168)
        DAT_145a60168 = HUDScreenModel_ctor(&DAT_145abc260);
}
}   // namespace f4m_140d4da60

// @f4 0x140d4da80
// BSTSingletonSDM<HelpMessageManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da90 {
// BSTSingletonSDM_InitSDM_39: lazily creates the cached singleton the first time it is needed.

struct SingletonStorage
{
    unsigned char pad00[0x8];
};

extern SingletonStorage DAT_145abc160;
extern void* DAT_1459da118;

void* HelpMessageManager_ctor(SingletonStorage* a_storage);

void BSTSingletonSDM_InitSDM_39()
{
    if (!DAT_1459da118) {
        DAT_1459da118 = HelpMessageManager_ctor(&DAT_145abc160);
    }
}
}   // namespace f4m_140d4da90

// @f4 0x140d4dab0
// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dac0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67e60;
extern SingletonSource DAT_145abc6b0;
Singleton* HolotapeDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_40()
{
    if (!DAT_145a67e60)
        DAT_145a67e60 = HolotapeDataManager_ctor(&DAT_145abc6b0);
}
}   // namespace f4m_140d4dac0

// @f4 0x140d4dae0
// BSTSingletonSDM<LooksMenuEventHelper,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4daf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a675a0;
extern SingletonSource DAT_145abc6e0;
Singleton* LooksMenuEventHelper_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_41()
{
    if (!DAT_145a675a0)
        DAT_145a675a0 = LooksMenuEventHelper_ctor(&DAT_145abc6e0);
}
}   // namespace f4m_140d4daf0

// @f4 0x140d4db40
// BSTSingletonSDM<Explosion::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4db50 {
extern void* DAT_145a6ad70;
void* BSTSingletonSDMOpStaticBuffer_Create_2();

void BSTSingletonSDM_InitSDM_42()
{
    if (DAT_145a6ad70 == 0)
    {
        DAT_145a6ad70 = BSTSingletonSDMOpStaticBuffer_Create_2();
    }
}
}   // namespace f4m_140d4db50

// @f4 0x140d4db60
// BSTSingletonSDM<Hazard::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4db70 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_InitSDM_43()
{
    if (DAT_145a6bd90 == 0)
    {
        DAT_145a6bd90 = DAT_145ab3af0;
        BSTArrayHeapAllocator_ctor(DAT_145ab3af8);
        BSTArrayBase_ctor(DAT_145ab3b08);
        DAT_145a6bd90 = DAT_145ab3af0;
    }
}
}   // namespace f4m_140d4db70

// @f4 0x140d4dbb0
// BSTSingletonSDM<NonActorMagicCaster::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dbc0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6ab60;
extern SingletonSource DAT_145abd8d0;
Singleton* NonActorMagicCaster_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_44()
{
    if (!DAT_145a6ab60)
        DAT_145a6ab60 = NonActorMagicCaster_Manager_ctor(&DAT_145abd8d0);
}
}   // namespace f4m_140d4dbc0

// @f4 0x140d4dbe0
// BSTSingletonSDM<Projectile::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dbf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f0;
extern SingletonSource DAT_145ab3170;
Singleton* Projectile_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_45()
{
    if (!DAT_1458d32f0)
        DAT_1458d32f0 = Projectile_Manager_ctor(&DAT_145ab3170);
}
}   // namespace f4m_140d4dbf0

// @f4 0x140d4dc10
// BSTSingletonSDM<MenuControls,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dc20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad8;
extern SingletonSource DAT_145abc350;
Singleton* MenuControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_46()
{
    if (!DAT_1458d0ad8)
        DAT_1458d0ad8 = MenuControls_ctor(&DAT_145abc350);
}
}   // namespace f4m_140d4dc20

// @f4 0x140d4dc40
// BSTSingletonSDM<MenuCursor,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dc50 {
// One-time initializer for the MenuCursor singleton: constructs it into the
// static buffer on first use.  // src: PDB 1.10.155
// MenuCursor::MenuCursor(buffer)  // src: PDB 1.10.155

extern unsigned __int64 DAT_145a67210;
extern unsigned char DAT_145aa5050[];
extern unsigned char* MenuCursor_ctor(unsigned char* buffer);

void BSTSingletonSDM_InitSDM_47()
{
	if (DAT_145a67210 == 0)
		DAT_145a67210 = (unsigned __int64)MenuCursor_ctor(DAT_145aa5050);
}
}   // namespace f4m_140d4dc50

// @f4 0x140d4dc70
// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dc80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458ceb30;
extern SingletonSource DAT_145abc020;
Singleton* MenuTopicManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_48()
{
    if (!DAT_1458ceb30)
        DAT_1458ceb30 = MenuTopicManager_ctor(&DAT_145abc020);
}
}   // namespace f4m_140d4dc80

// @f4 0x140d4dca0
// BSTSingletonSDM<MessageMenuManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dcb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ae8;
extern SingletonSource DAT_145abc740;
Singleton* MessageMenuManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_49()
{
    if (!DAT_1458d0ae8)
        DAT_1458d0ae8 = MessageMenuManager_ctor(&DAT_145abc740);
}
}   // namespace f4m_140d4dcb0

// @f4 0x140d4dcd0
// BSTSingletonSDM<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dce0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bda8;
extern SingletonSource DAT_145aa51f0;
Singleton* MovementAvoidBoxManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_50()
{
    if (!DAT_145a6bda8)
        DAT_145a6bda8 = MovementAvoidBoxManager_ctor(&DAT_145aa51f0);
}
}   // namespace f4m_140d4dce0

// @f4 0x140d4dd00
// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dd10 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd98;
extern SingletonSource DAT_145ab3e20;
Singleton* MovementAvoidanceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_51()
{
    if (!DAT_145a6bd98)
        DAT_145a6bd98 = MovementAvoidanceManager_ctor(&DAT_145ab3e20);
}
}   // namespace f4m_140d4dd10

// @f4 0x140d4dd30
// BSTSingletonSDM<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dd40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bdb0;
extern SingletonSource DAT_145aa5220;
Singleton* MovementNavmeshBoundsManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_52()
{
    if (!DAT_145a6bdb0)
        DAT_145a6bdb0 = MovementNavmeshBoundsManager_ctor(&DAT_145aa5220);
}
}   // namespace f4m_140d4dd40

// @f4 0x140d4dd60
// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dd70 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a65b00;
extern SingletonSource DAT_145ab37e0;
Singleton* MultiActivateManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_53()
{
    if (!DAT_145a65b00)
        DAT_145a65b00 = MultiActivateManager_ctor(&DAT_145ab37e0);
}
}   // namespace f4m_140d4dd70

// @f4 0x140d4dd90
// BSTSingletonSDM<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dda0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af8;
extern SingletonSource DAT_145ab3240;
Singleton* NavMeshObstacleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_54()
{
    if (!DAT_1458d0af8)
        DAT_1458d0af8 = NavMeshObstacleManager_ctor(&DAT_145ab3240);
}
}   // namespace f4m_140d4dda0

// @f4 0x140d4ddc0
// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4ddd0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cd038;
extern SingletonSource DAT_145ab3500;
Singleton* Pathing_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_55()
{
    if (!DAT_1458cd038)
        DAT_1458cd038 = Pathing_ctor(&DAT_145ab3500);
}
}   // namespace f4m_140d4ddd0

// @f4 0x140d4ddf0
// BSTSingletonSDM<PipboyDataManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af0;
extern SingletonSource DAT_145abc790;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_56()
{
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = PipboyDataManager_ctor(&DAT_145abc790);
}
}   // namespace f4m_140d4de00

// @f4 0x140d4de20
// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dd0;
extern SingletonSource DAT_145abd4e0;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_57()
{
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = PipboyManager_ctor(&DAT_145abd4e0);
}
}   // namespace f4m_140d4de30

// @f4 0x140d4de50
// BSTSingletonSDM<PlayerControls,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da218;
extern SingletonSource DAT_145abbd70;
Singleton* PlayerControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_58()
{
    if (!DAT_1459da218)
        DAT_1459da218 = PlayerControls_ctor(&DAT_145abbd70);
}
}   // namespace f4m_140d4de60

// @f4 0x140d4de80
// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee98;
extern SingletonSource DAT_145ab3bf0;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_59()
{
    if (!DAT_1458cee98)
        DAT_1458cee98 = ProcessLists_ctor(&DAT_145ab3bf0);
}
}   // namespace f4m_140d4de90

// @f4 0x140d4deb0
// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dec0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5cd60;
extern SingletonSource DAT_145abbfd0;
Singleton* StaticAvoidNodeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_60()
{
    if (!DAT_145a5cd60)
        DAT_145a5cd60 = StaticAvoidNodeManager_ctor(&DAT_145abbfd0);
}
}   // namespace f4m_140d4dec0

// @f4 0x140d4dee0
// BSTSingletonSDM<SubtitleManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4def0 {
extern int BSUntypedPointerHandle_hNull;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void BSTValueEventSource_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_InitSDM_61()
{
    if (DAT_1458d0ae0 == 0)
    {
        DAT_1458d0ae0 = DAT_145abd6d0;
        BSTArrayHeapAllocator_ctor(DAT_145abd6d8);
        BSTArrayBase_ctor(DAT_145abd6e8);
        DAT_145abd6f0 = BSUntypedPointerHandle_hNull;
        BSTValueEventSource_ctor(DAT_145abd6f8);
        DAT_1458d0ae0 = DAT_145abd6d0;
    }
}
}   // namespace f4m_140d4def0

// @f4 0x140d4df50
// BSTSingletonSDM<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4df60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4730;
extern SingletonSource DAT_145abd720;
Singleton* UI3DSceneManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_62()
{
    if (!DAT_145aa4730)
        DAT_145aa4730 = UI3DSceneManager_ctor(&DAT_145abd720);
}
}   // namespace f4m_140d4df60

// @f4 0x140d4df80
// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4df90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73648;
extern SingletonSource DAT_145abd840;
Singleton* UIBlurManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_63()
{
    if (!DAT_145a73648)
        DAT_145a73648 = UIBlurManager_ctor(&DAT_145abd840);
}
}   // namespace f4m_140d4df90

// @f4 0x140d4dfb0
// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dfc0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da208;
extern SingletonSource DAT_145abd870;
Singleton* UISaveLoadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_64()
{
    if (!DAT_1459da208)
        DAT_1459da208 = UISaveLoadManager_ctor(&DAT_145abd870);
}
}   // namespace f4m_140d4dfc0

// @f4 0x140d4dfe0
// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dff0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2a30;
extern SingletonSource DAT_145ab3b10;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_65()
{
    if (!DAT_1458e2a30)
        DAT_1458e2a30 = VATS_ctor(&DAT_145ab3b10);
}
}   // namespace f4m_140d4dff0

// @f4 0x140d4e010
// BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions,BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e020 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4728;
extern SingletonSource DAT_145ab3e50;
Singleton* MovementControllerSetDescriptions_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_4()
{
    if (!DAT_145aa4728)
        DAT_145aa4728 = MovementControllerSetDescriptions_ctor(&DAT_145ab3e50);
}
}   // namespace f4m_140d4e020

// @f4 0x140d4e040
// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager,BSTSingletonSDMOpStaticBuffer<ActorEquipManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e050 {
extern unsigned __int64 DAT_1459d75c8;
extern unsigned char DAT_145ab38d0[];

// Constructs the singleton object in the supplied static buffer, returning it.
extern unsigned __int64 ActorEquipManager_ctor(unsigned char* buffer);

// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, ...> >::InitSDM  // src: PDB 1.10.155
void BSTSingletonSDMBase_InitSDM_5()
{
    if (DAT_1459d75c8 == 0)
        DAT_1459d75c8 = ActorEquipManager_ctor(DAT_145ab38d0);
}
}   // namespace f4m_140d4e050

// @f4 0x140d4e070
// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e080 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4710;
extern SingletonSource DAT_145ab3930;
Singleton* ActorMediator_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_6()
{
    if (!DAT_145aa4710)
        DAT_145aa4710 = ActorMediator_ctor(&DAT_145ab3930);
}
}   // namespace f4m_140d4e080

// @f4 0x140d4e0a0
// BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects,BSTSingletonSDMOpStaticBuffer<AnimationObjects> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e0b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c0;
extern SingletonSource DAT_145ab3950;
Singleton* AnimationObjects_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_7()
{
    if (!DAT_1459d75c0)
        DAT_1459d75c0 = AnimationObjects_ctor(&DAT_145ab3950);
}
}   // namespace f4m_140d4e0b0

// @f4 0x140d4e0d0
// BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e0e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59110;
extern SingletonSource DAT_145ab3980;
Singleton* AttractionObjectLOSManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_8()
{
    if (!DAT_145a59110)
        DAT_145a59110 = AttractionObjectLOSManager_ctor(&DAT_145ab3980);
}
}   // namespace f4m_140d4e0e0

// @f4 0x140d4e100
// BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter,BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e110 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a01710;
extern SingletonSource DAT_145aa5280;
Singleton* BGSAIOperationsMeter_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_9()
{
    if (!DAT_145a01710)
        DAT_145a01710 = BGSAIOperationsMeter_ctor(&DAT_145aa5280);
}
}   // namespace f4m_140d4e110

// @f4 0x140d4e130
// BSTSingletonSDMBase<BSTSDMTraits<BGSCreatedObjectManager,BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e140 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0788;
extern SingletonSource DAT_145abc280;
Singleton* BGSCreatedObjectManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_10()
{
    if (!DAT_1458d0788)
        DAT_1458d0788 = BGSCreatedObjectManager_ctor(&DAT_145abc280);
}
}   // namespace f4m_140d4e140

// @f4 0x140d4e160
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e170 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_11()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = BGSDecalManager_ctor(&DAT_145aa8960);
}
}   // namespace f4m_140d4e170

// @f4 0x140d4e190
// BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e1a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bd0;
extern SingletonSource DAT_145aaac60;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_12()
{
    if (!DAT_1458d4bd0)
        DAT_1458d4bd0 = BGSDismembermentManager_ctor(&DAT_145aaac60);
}
}   // namespace f4m_140d4e1a0

// @f4 0x140d4e1c0
// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e1d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4718;
extern SingletonSource DAT_145ab39e0;
Singleton* BGSFootstepManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_13()
{
    if (!DAT_145aa4718)
        DAT_145aa4718 = BGSFootstepManager_ctor(&DAT_145ab39e0);
}
}   // namespace f4m_140d4e1d0

// @f4 0x140d4e1f0
// BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager,BSTSingletonSDMOpStaticBuffer<BGSGrassManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e200 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0a98;
extern SingletonSource DAT_145ab30e0;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_14()
{
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = BGSGrassManager_ctor(&DAT_145ab30e0);
}
}   // namespace f4m_140d4e200

// @f4 0x140d4e220
// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e230 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da120;
extern SingletonSource DAT_145ac60a0;
Singleton* BGSImpactManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_15()
{
    if (!DAT_1459da120)
        DAT_1459da120 = BGSImpactManager_ctor(&DAT_145ac60a0);
}
}   // namespace f4m_140d4e230

// @f4 0x140d4e250
// BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e260 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4980;
extern SingletonSource DAT_145aa8860;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_16()
{
    if (!DAT_1458d4980)
        DAT_1458d4980 = BGSInventoryInterface_ctor(&DAT_145aa8860);
}
}   // namespace f4m_140d4e260

// @f4 0x140d4e280
// BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e290 {
extern void* DAT_1458ceb20;
void* BSTSingletonSDMOpStaticBuffer_Create();

void BSTSingletonSDMBase_InitSDM_17()
{
    if (DAT_1458ceb20 == 0)
    {
        DAT_1458ceb20 = BSTSingletonSDMOpStaticBuffer_Create();
    }
}
}   // namespace f4m_140d4e290

// @f4 0x140d4e2a0
// BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e2b0 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_18()
{
    if (DAT_145a057e0 == 0)
    {
        DAT_145a057e0 = DAT_145aa5340;
        BSTArrayHeapAllocator_ctor(DAT_145aa5348);
        BSTArrayBase_ctor(DAT_145aa5358);
        DAT_145a057e0 = DAT_145aa5340;
    }
}
}   // namespace f4m_140d4e2b0

// @f4 0x140d4e2f0
// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e300 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f8;
extern SingletonSource DAT_145ab35e0;
Singleton* BGSStoryManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_19()
{
    if (!DAT_1458d32f8)
        DAT_1458d32f8 = BGSStoryManager_ctor(&DAT_145ab35e0);
}
}   // namespace f4m_140d4e300

// @f4 0x140d4e320
// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e330 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0778;
extern SingletonSource DAT_145ab3640;
Singleton* BGSStoryTeller_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_20()
{
    if (!DAT_1458d0778)
        DAT_1458d0778 = BGSStoryTeller_ctor(&DAT_145ab3640);
}
}   // namespace f4m_140d4e330

// @f4 0x140d4e350
// BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager,BSTSingletonSDMOpStaticBuffer<BSFaceGenManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e360 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0880;
extern SingletonSource DAT_145aa5360;
Singleton* BSFaceGenManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_21()
{
    if (!DAT_1458d0880)
        DAT_1458d0880 = BSFaceGenManager_ctor(&DAT_145aa5360);
}
}   // namespace f4m_140d4e360

// @f4 0x140d4e380
// BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer,BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e390 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa46f8;
extern SingletonSource DAT_145aa48d0;
Singleton* BSGFxEventBuffer_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_22()
{
    if (!DAT_145aa46f8)
        DAT_145aa46f8 = BSGFxEventBuffer_ctor(&DAT_145aa48d0);
}
}   // namespace f4m_140d4e390

// @f4 0x140d4e3b0
// BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e3c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59238;
extern SingletonSource DAT_145abc080;
Singleton* BSIdleInputWatcher_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_23()
{
    if (!DAT_145a59238)
        DAT_145a59238 = BSIdleInputWatcher_ctor(&DAT_145abc080);
}
}   // namespace f4m_140d4e3c0

// @f4 0x140d4e3e0
// BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e3f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f668;
extern SingletonSource DAT_145aa4740;
Singleton* BSInputDeviceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_24()
{
    if (!DAT_145a5f668)
        DAT_145a5f668 = BSInputDeviceManager_ctor(&DAT_145aa4740);
}
}   // namespace f4m_140d4e3f0

// @f4 0x140d4e410
// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4700;
extern SingletonSource DAT_145aa5150;
Singleton* BSPathEventManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_25()
{
    if (!DAT_145aa4700)
        DAT_145aa4700 = BSPathEventManager_ctor(&DAT_145aa5150);
}
}   // namespace f4m_140d4e420

// @f4 0x140d4e440
// BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e450 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4708;
extern SingletonSource DAT_145aa5250;
Singleton* BSResourceReloadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_26()
{
    if (!DAT_145aa4708)
        DAT_145aa4708 = BSResourceReloadManager_ctor(&DAT_145aa5250);
}
}   // namespace f4m_140d4e450

// @f4 0x140d4e470
// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e480 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458de410;
extern SingletonSource DAT_145aa5010;
Singleton* BSScaleformManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_27()
{
    if (!DAT_1458de410)
        DAT_1458de410 = BSScaleformManager_ctor(&DAT_145aa5010);
}
}   // namespace f4m_140d4e480

// @f4 0x140d4e4a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager,BSTSingletonSDMOpStaticBuffer<BSTreeManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e4b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0890;
extern SingletonSource DAT_145ab3750;
Singleton* BSTreeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_28()
{
    if (!DAT_1458d0890)
        DAT_1458d0890 = BSTreeManager_ctor(&DAT_145ab3750);
}
}   // namespace f4m_140d4e4b0

// @f4 0x140d4e4d0
// BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f890;
extern SingletonSource DAT_145abc110;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_29()
{
    if (!DAT_145a5f890)
        DAT_145a5f890 = BackgroundScreenModel_ctor(&DAT_145abc110);
}
}   // namespace f4m_140d4e4e0

// @f4 0x140d4e500
// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4720;
extern SingletonSource DAT_145ab3e10;
Singleton* CharacterCollisionHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_30()
{
    if (!DAT_145aa4720)
        DAT_145aa4720 = CharacterCollisionHandler_ctor(&DAT_145ab3e10);
}
}   // namespace f4m_140d4e510

// @f4 0x140d4e530
// BSTSingletonSDMBase<BSTSDMTraits<CombatManager,BSTSingletonSDMOpStaticBuffer<CombatManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dc8;
extern SingletonSource DAT_145ab3a50;
Singleton* CombatManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_31()
{
    if (!DAT_1459d9dc8)
        DAT_1459d9dc8 = CombatManager_ctor(&DAT_145ab3a50);
}
}   // namespace f4m_140d4e540

// @f4 0x140d4e590
// BSTSingletonSDMBase<BSTSDMTraits<ControlMap,BSTSingletonSDMOpStaticBuffer<ControlMap> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e5a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da210;
extern SingletonSource DAT_145aa4780;
Singleton* ControlMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_32()
{
    if (!DAT_1459da210)
        DAT_1459da210 = ControlMap_ctor(&DAT_145aa4780);
}
}   // namespace f4m_140d4e5a0

// @f4 0x140d4e5c0
// BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer<DynamicNavmesh> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e5d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e0ae8;
extern SingletonSource DAT_145aa50b0;
Singleton* DynamicNavmesh_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_33()
{
    if (!DAT_1458e0ae8)
        DAT_1458e0ae8 = DynamicNavmesh_ctor(&DAT_145aa50b0);
}
}   // namespace f4m_140d4e5d0

// @f4 0x140d4e5f0
// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e600 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad0;
extern SingletonSource DAT_145aa8930;
Singleton* FOCollisionListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_34()
{
    if (!DAT_1458d0ad0)
        DAT_1458d0ad0 = FOCollisionListener_ctor(&DAT_145aa8930);
}
}   // namespace f4m_140d4e600

// @f4 0x140d4e620
// BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager,BSTSingletonSDMOpStaticBuffer<FavoritesManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e630 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5fc90;
extern SingletonSource DAT_145abc3e0;
Singleton* FavoritesManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_35()
{
    if (!DAT_145a5fc90)
        DAT_145a5fc90 = FavoritesManager_ctor(&DAT_145abc3e0);
}
}   // namespace f4m_140d4e630

// @f4 0x140d4e650
// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e660 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a600f0;
extern SingletonSource DAT_145abc140;
Singleton* FlatScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_36()
{
    if (!DAT_145a600f0)
        DAT_145a600f0 = FlatScreenModel_ctor(&DAT_145abc140);
}
}   // namespace f4m_140d4e660

// @f4 0x140d4e680
// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e690 {
struct GameUIModel;

extern GameUIModel* DAT_145a62f40;
extern GameUIModel DAT_145abc1b0;
GameUIModel* GameUIModel_ctor(GameUIModel* storage);

void BSTSingletonSDMBase_InitSDM_37()
{
    if (DAT_145a62f40 == 0)
    {
        DAT_145a62f40 = GameUIModel_ctor(&DAT_145abc1b0);
    }
}
}   // namespace f4m_140d4e690

// @f4 0x140d4e6b0
// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e6c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d3308;
extern SingletonSource DAT_145abd8f0;
Singleton* GameVM_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_38()
{
    if (!DAT_1458d3308)
        DAT_1458d3308 = GameVM_ctor(&DAT_145abd8f0);
}
}   // namespace f4m_140d4e6c0

// @f4 0x140d4e6e0
// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e6f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a60168;
extern SingletonSource DAT_145abc260;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_39()
{
    if (!DAT_145a60168)
        DAT_145a60168 = HUDScreenModel_ctor(&DAT_145abc260);
}
}   // namespace f4m_140d4e6f0

// @f4 0x140d4e710
// BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager,BSTSingletonSDMOpStaticBuffer<HelpMessageManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e720 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da118;
extern SingletonSource DAT_145abc160;
Singleton* HelpMessageManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_40()
{
    if (!DAT_1459da118)
        DAT_1459da118 = HelpMessageManager_ctor(&DAT_145abc160);
}
}   // namespace f4m_140d4e720

// @f4 0x140d4e740
// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e750 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67e60;
extern SingletonSource DAT_145abc6b0;
Singleton* HolotapeDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_41()
{
    if (!DAT_145a67e60)
        DAT_145a67e60 = HolotapeDataManager_ctor(&DAT_145abc6b0);
}
}   // namespace f4m_140d4e750

// @f4 0x140d4e770
// BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper,BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e780 {
struct LookupTable;
struct LookupEntry;

extern LookupEntry* DAT_145a675a0;
extern LookupTable DAT_145abc6e0;

LookupEntry* LooksMenuEventHelper_ctor(LookupTable* table);

// Fetches the cached entry from the table the first time it is needed.
void BSTSingletonSDMBase_InitSDM_42()
{
    if (!DAT_145a675a0)
        DAT_145a675a0 = LooksMenuEventHelper_ctor(&DAT_145abc6e0);
}
}   // namespace f4m_140d4e780

// @f4 0x140d4e7d0
// BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager,BSTSingletonSDMOpStaticBuffer<Explosion::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e7e0 {
extern void* DAT_145a6ad70;
void* BSTSingletonSDMOpStaticBuffer_Create_2();

void BSTSingletonSDMBase_InitSDM_43()
{
    if (DAT_145a6ad70 == 0)
    {
        DAT_145a6ad70 = BSTSingletonSDMOpStaticBuffer_Create_2();
    }
}
}   // namespace f4m_140d4e7e0

// @f4 0x140d4e7f0
// BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager,BSTSingletonSDMOpStaticBuffer<Hazard::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e800 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_44()
{
    if (DAT_145a6bd90 == 0)
    {
        DAT_145a6bd90 = DAT_145ab3af0;
        BSTArrayHeapAllocator_ctor(DAT_145ab3af8);
        BSTArrayBase_ctor(DAT_145ab3b08);
        DAT_145a6bd90 = DAT_145ab3af0;
    }
}
}   // namespace f4m_140d4e800

// @f4 0x140d4e840
// BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager,BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e850 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6ab60;
extern SingletonSource DAT_145abd8d0;
Singleton* NonActorMagicCaster_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_45()
{
    if (!DAT_145a6ab60)
        DAT_145a6ab60 = NonActorMagicCaster_Manager_ctor(&DAT_145abd8d0);
}
}   // namespace f4m_140d4e850

// @f4 0x140d4e870
// BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager,BSTSingletonSDMOpStaticBuffer<Projectile::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e880 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f0;
extern SingletonSource DAT_145ab3170;
Singleton* Projectile_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_46()
{
    if (!DAT_1458d32f0)
        DAT_1458d32f0 = Projectile_Manager_ctor(&DAT_145ab3170);
}
}   // namespace f4m_140d4e880

// @f4 0x140d4e8a0
// BSTSingletonSDMBase<BSTSDMTraits<MenuControls,BSTSingletonSDMOpStaticBuffer<MenuControls> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e8b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad8;
extern SingletonSource DAT_145abc350;
Singleton* MenuControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_47()
{
    if (!DAT_1458d0ad8)
        DAT_1458d0ad8 = MenuControls_ctor(&DAT_145abc350);
}
}   // namespace f4m_140d4e8b0

// @f4 0x140d4e8d0
// BSTSingletonSDMBase<BSTSDMTraits<MenuCursor,BSTSingletonSDMOpStaticBuffer<MenuCursor> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e8e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67210;
extern SingletonSource DAT_145aa5050;
Singleton* MenuCursor_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_48()
{
    if (!DAT_145a67210)
        DAT_145a67210 = MenuCursor_ctor(&DAT_145aa5050);
}
}   // namespace f4m_140d4e8e0

// @f4 0x140d4e900
// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e910 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458ceb30;
extern SingletonSource DAT_145abc020;
Singleton* MenuTopicManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_49()
{
    if (!DAT_1458ceb30)
        DAT_1458ceb30 = MenuTopicManager_ctor(&DAT_145abc020);
}
}   // namespace f4m_140d4e910

// @f4 0x140d4e930
// BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager,BSTSingletonSDMOpStaticBuffer<MessageMenuManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e940 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ae8;
extern SingletonSource DAT_145abc740;
Singleton* MessageMenuManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_50()
{
    if (!DAT_1458d0ae8)
        DAT_1458d0ae8 = MessageMenuManager_ctor(&DAT_145abc740);
}
}   // namespace f4m_140d4e940

// @f4 0x140d4e960
// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e970 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bda8;
extern SingletonSource DAT_145aa51f0;
Singleton* MovementAvoidBoxManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_51()
{
    if (!DAT_145a6bda8)
        DAT_145a6bda8 = MovementAvoidBoxManager_ctor(&DAT_145aa51f0);
}
}   // namespace f4m_140d4e970

// @f4 0x140d4e990
// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e9a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd98;
extern SingletonSource DAT_145ab3e20;
Singleton* MovementAvoidanceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_52()
{
    if (!DAT_145a6bd98)
        DAT_145a6bd98 = MovementAvoidanceManager_ctor(&DAT_145ab3e20);
}
}   // namespace f4m_140d4e9a0

// @f4 0x140d4e9c0
// BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e9d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bdb0;
extern SingletonSource DAT_145aa5220;
Singleton* MovementNavmeshBoundsManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_53()
{
    if (!DAT_145a6bdb0)
        DAT_145a6bdb0 = MovementNavmeshBoundsManager_ctor(&DAT_145aa5220);
}
}   // namespace f4m_140d4e9d0

// @f4 0x140d4e9f0
// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a65b00;
extern SingletonSource DAT_145ab37e0;
Singleton* MultiActivateManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_54()
{
    if (!DAT_145a65b00)
        DAT_145a65b00 = MultiActivateManager_ctor(&DAT_145ab37e0);
}
}   // namespace f4m_140d4ea00

// @f4 0x140d4ea20
// BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af8;
extern SingletonSource DAT_145ab3240;
Singleton* NavMeshObstacleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_55()
{
    if (!DAT_1458d0af8)
        DAT_1458d0af8 = NavMeshObstacleManager_ctor(&DAT_145ab3240);
}
}   // namespace f4m_140d4ea30

// @f4 0x140d4ea50
// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cd038;
extern SingletonSource DAT_145ab3500;
Singleton* Pathing_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_56()
{
    if (!DAT_1458cd038)
        DAT_1458cd038 = Pathing_ctor(&DAT_145ab3500);
}
}   // namespace f4m_140d4ea60

// @f4 0x140d4ea80
// BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager,BSTSingletonSDMOpStaticBuffer<PipboyDataManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af0;
extern SingletonSource DAT_145abc790;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_57()
{
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = PipboyDataManager_ctor(&DAT_145abc790);
}
}   // namespace f4m_140d4ea90

// @f4 0x140d4eab0
// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eac0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dd0;
extern SingletonSource DAT_145abd4e0;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_58()
{
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = PipboyManager_ctor(&DAT_145abd4e0);
}
}   // namespace f4m_140d4eac0

// @f4 0x140d4eae0
// BSTSingletonSDMBase<BSTSDMTraits<PlayerControls,BSTSingletonSDMOpStaticBuffer<PlayerControls> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eaf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da218;
extern SingletonSource DAT_145abbd70;
Singleton* PlayerControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_59()
{
    if (!DAT_1459da218)
        DAT_1459da218 = PlayerControls_ctor(&DAT_145abbd70);
}
}   // namespace f4m_140d4eaf0

// @f4 0x140d4eb10
// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eb20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee98;
extern SingletonSource DAT_145ab3bf0;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_60()
{
    if (!DAT_1458cee98)
        DAT_1458cee98 = ProcessLists_ctor(&DAT_145ab3bf0);
}
}   // namespace f4m_140d4eb20

// @f4 0x140d4eb40
// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eb50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5cd60;
extern SingletonSource DAT_145abbfd0;
Singleton* StaticAvoidNodeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_61()
{
    if (!DAT_145a5cd60)
        DAT_145a5cd60 = StaticAvoidNodeManager_ctor(&DAT_145abbfd0);
}
}   // namespace f4m_140d4eb50

// @f4 0x140d4eb70
// BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager,BSTSingletonSDMOpStaticBuffer<SubtitleManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eb80 {
extern int BSUntypedPointerHandle_hNull;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void BSTValueEventSource_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_62()
{
    if (DAT_1458d0ae0 == 0)
    {
        DAT_1458d0ae0 = DAT_145abd6d0;
        BSTArrayHeapAllocator_ctor(DAT_145abd6d8);
        BSTArrayBase_ctor(DAT_145abd6e8);
        DAT_145abd6f0 = BSUntypedPointerHandle_hNull;
        BSTValueEventSource_ctor(DAT_145abd6f8);
        DAT_1458d0ae0 = DAT_145abd6d0;
    }
}
}   // namespace f4m_140d4eb80

// @f4 0x140d4ebe0
// BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer<UI3DSceneManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ebf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4730;
extern SingletonSource DAT_145abd720;
Singleton* UI3DSceneManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_63()
{
    if (!DAT_145aa4730)
        DAT_145aa4730 = UI3DSceneManager_ctor(&DAT_145abd720);
}
}   // namespace f4m_140d4ebf0

// @f4 0x140d4ec10
// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ec20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73648;
extern SingletonSource DAT_145abd840;
Singleton* UIBlurManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_64()
{
    if (!DAT_145a73648)
        DAT_145a73648 = UIBlurManager_ctor(&DAT_145abd840);
}
}   // namespace f4m_140d4ec20

// @f4 0x140d4ec40
// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ec50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da208;
extern SingletonSource DAT_145abd870;
Singleton* UISaveLoadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_65()
{
    if (!DAT_1459da208)
        DAT_1459da208 = UISaveLoadManager_ctor(&DAT_145abd870);
}
}   // namespace f4m_140d4ec50

// @f4 0x140d4ec70
// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ec80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2a30;
extern SingletonSource DAT_145ab3b10;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_66()
{
    if (!DAT_1458e2a30)
        DAT_1458e2a30 = VATS_ctor(&DAT_145ab3b10);
}
}   // namespace f4m_140d4ec80

// @f4 0x140d4ecb0
// BSAwardsSystemUtility::Initialize   bsawardssystemutility.h:30
namespace f4m_140d4ecc0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSAwardsSystemUtility_Initialize(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[3](arg0);
    char* value3 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[1](arg0);
}
}   // namespace f4m_140d4ecc0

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

// @f4 0x140d4ed70
// BSPackedTaskQueue::Kill   bspackedtaskqueue.h:189
namespace f4m_140d4ed80 {
class Enumerator {
public:
    virtual ~Enumerator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool Next(void* item);

    void BSPackedTaskQueue_Kill();
};

// Steps the enumerator to its end, discarding every item.
void Enumerator::BSPackedTaskQueue_Kill()
{
    char item[0x80];
    memset(item, 0, sizeof(item));
    while (Next(item)) {
    }
}
}   // namespace f4m_140d4ed80

// @f4 0x140d4edb0
// BSTSingletonSDM<MovementControllerSetDescriptions,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4edc0 {
extern void* DAT_145aa4728;
void MovementControllerSetDescriptions_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145aa4728 != 0)
    {
        MovementControllerSetDescriptions_dtor(DAT_145aa4728);
        DAT_145aa4728 = 0;
    }
}
}   // namespace f4m_140d4edc0

// @f4 0x140d4ede0
// BSTSingletonSDM<ActorEquipManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4edf0 {
extern "C" {
    void BSTEventSource_dtor_3(void* arg1);
}

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

void BSTSingletonSDM_KillSDM_2()
{
    uint64_t val = DAT_1459d75c8;

    if (val != 0)
    {
        BSTEventSource_dtor_3((void*)((uint8_t*)val + 8));
        DAT_1459d75c8 = 0;
    }
}
}   // namespace f4m_140d4edf0

// @f4 0x140d4ee10
// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ee20 {
// ActorMediator: the singleton object (destroyed through its virtual destructor).
class ActorMediator {
public:
    virtual ~ActorMediator();
};

extern ActorMediator* g_145aa4710;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>
struct ActorMediatorSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDM::KillSDM()
{
    if (g_145aa4710) {
        g_145aa4710->~ActorMediator();
        g_145aa4710 = nullptr;
    }
}
}   // namespace f4m_140d4ee20

// @f4 0x140d4ee40
// BSTSingletonSDM<AnimationObjects,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ee50 {
extern void* DAT_1459d75c0;
void AnimationObjects_dtor(void*);

void BSTSingletonSDM_KillSDM_3()
{
    if (DAT_1459d75c0 != 0)
    {
        AnimationObjects_dtor(DAT_1459d75c0);
        DAT_1459d75c0 = 0;
    }
}
}   // namespace f4m_140d4ee50

// @f4 0x140d4ee70
// BSTSingletonSDM<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ee80 {
extern void* DAT_145a59110;
void AttractionObjectLOSManager_dtor(void*);

void BSTSingletonSDM_KillSDM_4()
{
    if (DAT_145a59110 != 0)
    {
        AttractionObjectLOSManager_dtor(DAT_145a59110);
        DAT_145a59110 = 0;
    }
}
}   // namespace f4m_140d4ee80

// @f4 0x140d4eeb0
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4eec0 {
extern void* DAT_1458d4660;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDM_KillSDM_5()
{
    if (DAT_1458d4660 != 0)
    {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4eec0

// @f4 0x140d4eee0
// BSTSingletonSDM<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4eef0 {
extern void* DAT_1458d4bd0;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDM_KillSDM_6()
{
    if (DAT_1458d4bd0 != 0)
    {
        BGSDismembermentManager_dtor(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
}
}   // namespace f4m_140d4eef0

// @f4 0x140d4ef10
// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ef20 {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* g_145aa4718;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>
struct BGSFootstepManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDM::KillSDM()
{
    if (g_145aa4718) {
        g_145aa4718->~BGSFootstepManager();
        g_145aa4718 = nullptr;
    }
}
}   // namespace f4m_140d4ef20

// @f4 0x140d4ef40
// BSTSingletonSDM<BGSGrassManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ef50 {
extern void* DAT_1458d0a98;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDM_KillSDM_7()
{
    if (DAT_1458d0a98 != 0)
    {
        BGSGrassManager_dtor(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
}
}   // namespace f4m_140d4ef50

// @f4 0x140d4ef70
// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ef80 {
// BGSImpactManager: the singleton object (destroyed through its virtual destructor).
class BGSImpactManager {
public:
    virtual ~BGSImpactManager();
};

extern BGSImpactManager* g_1459da120;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>
struct BGSImpactManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDM::KillSDM()
{
    if (g_1459da120) {
        g_1459da120->~BGSImpactManager();
        g_1459da120 = nullptr;
    }
}
}   // namespace f4m_140d4ef80

// @f4 0x140d4efa0
// BSTSingletonSDM<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4efb0 {
extern void* DAT_1458d4980;
void BGSInventoryInterface_dtor(void*);

void BSTSingletonSDM_KillSDM_8()
{
    if (DAT_1458d4980 != 0)
    {
        BGSInventoryInterface_dtor(DAT_1458d4980);
        DAT_1458d4980 = 0;
    }
}
}   // namespace f4m_140d4efb0

// @f4 0x140d4efd0
// BSTSingletonSDM<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4efe0 {
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void* DAT_1458ceb20;

extern "C" void BSTSingletonSDM_KillSDM_9()
{
    void* p = DAT_1458ceb20;
    if (p != nullptr) {
        BSTScatterTableBase_dtor_2(reinterpret_cast<uint8_t*>(p) + 0x48);
        BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(p) + 0x18);
        DAT_1458ceb20 = nullptr;
    }
}
}   // namespace f4m_140d4efe0

// @f4 0x140d4f010
// BSTSingletonSDM<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f020 {
// BSTSingletonSDM_KillSDM_10: tears down the object that DAT_145a057e0 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a057e0;

void BSTSingletonSDM_KillSDM_10()
{
    if (DAT_145a057e0)
    {
        DAT_145a057e0->~ItemRegistry();
        DAT_145a057e0 = 0;
    }
}
}   // namespace f4m_140d4f020

// @f4 0x140d4f060
// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f070 {
// BGSStoryManager: the singleton object (destroyed through its virtual destructor).
class BGSStoryManager {
public:
    virtual ~BGSStoryManager();
};

extern BGSStoryManager* g_1458d32f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDM::KillSDM()
{
    if (g_1458d32f8) {
        g_1458d32f8->~BGSStoryManager();
        g_1458d32f8 = nullptr;
    }
}
}   // namespace f4m_140d4f070

// @f4 0x140d4f090
// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f0a0 {
// BGSStoryTeller: the singleton object (destroyed through its virtual destructor).
class BGSStoryTeller {
public:
    virtual ~BGSStoryTeller();
};

extern BGSStoryTeller* g_1458d0778;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryTellerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDM::KillSDM()
{
    if (g_1458d0778) {
        g_1458d0778->~BGSStoryTeller();
        g_1458d0778 = nullptr;
    }
}
}   // namespace f4m_140d4f0a0

// @f4 0x140d4f0c0
// BSTSingletonSDM<BSFaceGenManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f0d0 {
extern void* DAT_1458d0880;
void BSFaceGenManager_dtor(void*);

void BSTSingletonSDM_KillSDM_11()
{
    if (DAT_1458d0880 != 0)
    {
        BSFaceGenManager_dtor(DAT_1458d0880);
        DAT_1458d0880 = 0;
    }
}
}   // namespace f4m_140d4f0d0

// @f4 0x140d4f100
// BSTSingletonSDM<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f110 {
struct SubObject
{
    virtual void unknown000(bool value);
};

struct Container
{
    uint8_t unknown000[0x10];
    SubObject unknown010;
};

extern Container* DAT_145a59238;

void BSTSingletonSDM_KillSDM_12()
{
    Container* object = DAT_145a59238;
    if (object != NULL)
    {
        object->unknown010.unknown000(false);
        DAT_145a59238 = NULL;
    }
}
}   // namespace f4m_140d4f110

// @f4 0x140d4f130
// BSTSingletonSDM<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f140 {
extern void* DAT_145a5f668;
void BSInputDeviceManager_dtor(void*);

void BSTSingletonSDM_KillSDM_13()
{
    if (DAT_145a5f668 != 0)
    {
        BSInputDeviceManager_dtor(DAT_145a5f668);
        DAT_145a5f668 = 0;
    }
}
}   // namespace f4m_140d4f140

// @f4 0x140d4f160
// BSTSingletonSDM<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f170 {
extern void* DAT_1458d0780;
void BSInputEnableManager_dtor(void*);

void BSTSingletonSDM_KillSDM_14()
{
    if (DAT_1458d0780 != 0)
    {
        BSInputEnableManager_dtor(DAT_1458d0780);
        DAT_1458d0780 = 0;
    }
}
}   // namespace f4m_140d4f170

// @f4 0x140d4f190
// BSTSingletonSDM<BSMaterialManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f1a0 {
extern void* DAT_1459d96a0;
void BSMaterialManager_dtor(void*);

void BSTSingletonSDM_KillSDM_15()
{
    if (DAT_1459d96a0 != 0)
    {
        BSMaterialManager_dtor(DAT_1459d96a0);
        DAT_1459d96a0 = 0;
    }
}
}   // namespace f4m_140d4f1a0

// @f4 0x140d4f1c0
// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f1d0 {
// BSPathEventManager: the singleton object (destroyed through its virtual destructor).
class BSPathEventManager {
public:
    virtual ~BSPathEventManager();
};

extern BSPathEventManager* g_145aa4700;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>
struct BSPathEventManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDM::KillSDM()
{
    if (g_145aa4700) {
        g_145aa4700->~BSPathEventManager();
        g_145aa4700 = nullptr;
    }
}
}   // namespace f4m_140d4f1d0

// @f4 0x140d4f1f0
// BSTSingletonSDM<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f200 {
extern void* DAT_145aa4708;
void BSResourceReloadManager_dtor(void*);

void BSTSingletonSDM_KillSDM_16()
{
    if (DAT_145aa4708 != 0)
    {
        BSResourceReloadManager_dtor(DAT_145aa4708);
        DAT_145aa4708 = 0;
    }
}
}   // namespace f4m_140d4f200

// @f4 0x140d4f220
// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f230 {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* g_1458de410;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>
struct BSScaleformManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDM::KillSDM()
{
    if (g_1458de410) {
        g_1458de410->~BSScaleformManager();
        g_1458de410 = nullptr;
    }
}
}   // namespace f4m_140d4f230

// @f4 0x140d4f250
// BSTSingletonSDM<BSThreadStagesManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f260 {
extern void* DAT_145a6bda0;
void BSThreadStagesManager_dtor(void*);

void BSTSingletonSDM_KillSDM_17()
{
    if (DAT_145a6bda0 != 0)
    {
        BSThreadStagesManager_dtor(DAT_145a6bda0);
        DAT_145a6bda0 = 0;
    }
}
}   // namespace f4m_140d4f260

// @f4 0x140d4f280
// BSTSingletonSDM<BSTreeManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f290 {
extern void* DAT_1458d0890;
void BSTreeManager_dtor(void*);

void BSTSingletonSDM_KillSDM_18()
{
    if (DAT_1458d0890 != 0)
    {
        BSTreeManager_dtor(DAT_1458d0890);
        DAT_1458d0890 = 0;
    }
}
}   // namespace f4m_140d4f290

// @f4 0x140d4f2b0
// BSTSingletonSDM<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f2c0 {
extern void* DAT_145a5f890;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDM_KillSDM_19()
{
    if (DAT_145a5f890 != 0)
    {
        BackgroundScreenModel_dtor(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
}
}   // namespace f4m_140d4f2c0

// @f4 0x140d4f2e0
// BSTSingletonSDM<Calendar,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f2f0 {
extern void* DAT_1458d0ac0;
void Calendar_dtor(void*);

void BSTSingletonSDM_KillSDM_20()
{
    if (DAT_1458d0ac0 != 0)
    {
        Calendar_dtor(DAT_1458d0ac0);
        DAT_1458d0ac0 = 0;
    }
}
}   // namespace f4m_140d4f2f0

// @f4 0x140d4f310
// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f320 {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* g_145aa4720;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>
struct CharacterCollisionHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDM::KillSDM()
{
    if (g_145aa4720) {
        g_145aa4720->~CharacterCollisionHandler();
        g_145aa4720 = nullptr;
    }
}
}   // namespace f4m_140d4f320

// @f4 0x140d4f340
// BSTSingletonSDM<CombatManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f350 {
extern void* DAT_1459d9dc8;
void CombatManager_dtor(void*);

void BSTSingletonSDM_KillSDM_21()
{
    if (DAT_1459d9dc8 != 0)
    {
        CombatManager_dtor(DAT_1459d9dc8);
        DAT_1459d9dc8 = 0;
    }
}
}   // namespace f4m_140d4f350

// @f4 0x140d4f370
// BSTSingletonSDM<ConsoleLog,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f380 {
extern void* DAT_1458e0ae0;
void ConsoleLog_dtor(void*);

void BSTSingletonSDM_KillSDM_22()
{
    if (DAT_1458e0ae0 != 0)
    {
        ConsoleLog_dtor(DAT_1458e0ae0);
        DAT_1458e0ae0 = 0;
    }
}
}   // namespace f4m_140d4f380

// @f4 0x140d4f3a0
// BSTSingletonSDM<ControlMap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f3b0 {
extern void* DAT_1459da210;
void ControlMap_dtor(void*);

void BSTSingletonSDM_KillSDM_23()
{
    if (DAT_1459da210 != 0)
    {
        ControlMap_dtor(DAT_1459da210);
        DAT_1459da210 = 0;
    }
}
}   // namespace f4m_140d4f3b0

// @f4 0x140d4f3d0
// BSTSingletonSDM<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f3e0 {
extern void* DAT_1458e0ae8;
void DynamicNavmesh_dtor(void*);

void BSTSingletonSDM_KillSDM_24()
{
    if (DAT_1458e0ae8 != 0)
    {
        DynamicNavmesh_dtor(DAT_1458e0ae8);
        DAT_1458e0ae8 = 0;
    }
}
}   // namespace f4m_140d4f3e0

// @f4 0x140d4f400
// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f410 {
// FOCollisionListener: the singleton object (destroyed through its virtual destructor).
class FOCollisionListener {
public:
    virtual ~FOCollisionListener();
};

extern FOCollisionListener* g_1458d0ad0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>
struct FOCollisionListenerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDM::KillSDM()
{
    if (g_1458d0ad0) {
        g_1458d0ad0->~FOCollisionListener();
        g_1458d0ad0 = nullptr;
    }
}
}   // namespace f4m_140d4f410

// @f4 0x140d4f430
// BSTSingletonSDM<FavoritesManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f440 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a5fc90;

void BSTSingletonSDM_KillSDM_25()
{
	if (DAT_145a5fc90)
	{
		reinterpret_cast<Virtual1*>(DAT_145a5fc90 + 0x10)->Dtor(0);
		DAT_145a5fc90 = 0;
	}
}
}   // namespace f4m_140d4f440

// @f4 0x140d4f460
// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f470 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* g_145a600f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>
struct FlatScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDM::KillSDM()
{
    if (g_145a600f0) {
        g_145a600f0->~FlatScreenModel();
        g_145a600f0 = nullptr;
    }
}
}   // namespace f4m_140d4f470

// @f4 0x140d4f490
// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f4a0 {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* g_145a62f40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>
struct GameUIModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDM::KillSDM()
{
    if (g_145a62f40) {
        g_145a62f40->~GameUIModel();
        g_145a62f40 = nullptr;
    }
}
}   // namespace f4m_140d4f4a0

// @f4 0x140d4f4c0
// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f4d0 {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* g_1458d3308;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>
struct GameVMSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDM::KillSDM()
{
    if (g_1458d3308) {
        g_1458d3308->~GameVM();
        g_1458d3308 = nullptr;
    }
}
}   // namespace f4m_140d4f4d0

// @f4 0x140d4f4f0
// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f500 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* g_145a60168;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>
struct HUDScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDM::KillSDM()
{
    if (g_145a60168) {
        g_145a60168->~HUDScreenModel();
        g_145a60168 = nullptr;
    }
}
}   // namespace f4m_140d4f500

// @f4 0x140d4f520
// BSTSingletonSDM<HelpMessageManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f530 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da118;

void BSTSingletonSDM_KillSDM_26()
{
	if (DAT_1459da118)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da118 + 0x10)->Dtor(0);
		DAT_1459da118 = 0;
	}
}
}   // namespace f4m_140d4f530

// @f4 0x140d4f550
// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f560 {
// HolotapeDataManager: the singleton object (destroyed through its virtual destructor).
class HolotapeDataManager {
public:
    virtual ~HolotapeDataManager();
};

extern HolotapeDataManager* g_145a67e60;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>
struct HolotapeDataManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDM::KillSDM()
{
    if (g_145a67e60) {
        g_145a67e60->~HolotapeDataManager();
        g_145a67e60 = nullptr;
    }
}
}   // namespace f4m_140d4f560

// @f4 0x140d4f580
// BSTSingletonSDM<LooksMenuEventHelper,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f590 {
extern "C" {
    void BSTEventSource_dtor(void* arg1);
}

extern "C" {
    extern uint64_t DAT_145a675a0;
}

void BSTSingletonSDM_KillSDM_27()
{
    uint64_t val = DAT_145a675a0;

    if (val != 0)
    {
        BSTEventSource_dtor((void*)((uint8_t*)val + 8));
        DAT_145a675a0 = 0;
    }
}
}   // namespace f4m_140d4f590

// @f4 0x140d4f5b0
// BSTSingletonSDM<`anonymous namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f5c0 {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_MainCullingCamera {
public:
    virtual ~Anonymous_namespace_MainCullingCamera();
};

extern Anonymous_namespace_MainCullingCamera* g_145aa4738;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_MainCullingCameraSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDM::KillSDM()
{
    if (g_145aa4738) {
        g_145aa4738->~Anonymous_namespace_MainCullingCamera();
        g_145aa4738 = nullptr;
    }
}
}   // namespace f4m_140d4f5c0

// @f4 0x140d4f5e0
// BSTSingletonSDM<Explosion::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f5f0 {
extern void* DAT_145a6ad70;
void Explosion_Manager_dtor(void*);

void BSTSingletonSDM_KillSDM_28()
{
    if (DAT_145a6ad70 != 0)
    {
        Explosion_Manager_dtor(DAT_145a6ad70);
        DAT_145a6ad70 = 0;
    }
}
}   // namespace f4m_140d4f5f0

// @f4 0x140d4f610
// BSTSingletonSDM<Hazard::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f620 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayOwner {
    void* unk00;
    PointerArray items;
};

extern ArrayOwner* DAT_145a6bd90;

// Tears down the owner's array and clears the global pointer to it.
void BSTSingletonSDM_KillSDM_29()
{
    ArrayOwner* owner = DAT_145a6bd90;
    if (owner) {
        owner->items.Destroy();
        DAT_145a6bd90 = 0;
    }
}
}   // namespace f4m_140d4f620

// @f4 0x140d4f660
// BSTSingletonSDM<NonActorMagicCaster::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f670 {
// BSTSingletonSDM_KillSDM_30: tears down the object that DAT_145a6ab60 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void BSTSingletonSDM_KillSDM_30()
{
    if (DAT_145a6ab60)
    {
        DAT_145a6ab60->~ItemRegistry();
        DAT_145a6ab60 = 0;
    }
}
}   // namespace f4m_140d4f670

// @f4 0x140d4f6b0
// BSTSingletonSDM<Projectile::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f6c0 {
extern void* DAT_1458d32f0;
void Projectile_Manager_dtor(void*);

void BSTSingletonSDM_KillSDM_31()
{
    if (DAT_1458d32f0 != 0)
    {
        Projectile_Manager_dtor(DAT_1458d32f0);
        DAT_1458d32f0 = 0;
    }
}
}   // namespace f4m_140d4f6c0

// @f4 0x140d4f6e0
// BSTSingletonSDM<MenuControls,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f6f0 {
extern void* DAT_1458d0ad8;
void MenuControls_dtor(void*);

void BSTSingletonSDM_KillSDM_32()
{
    if (DAT_1458d0ad8 != 0)
    {
        MenuControls_dtor(DAT_1458d0ad8);
        DAT_1458d0ad8 = 0;
    }
}
}   // namespace f4m_140d4f6f0

// @f4 0x140d4f710
// BSTSingletonSDM<MenuCursor,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f720 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a67210;

void BSTSingletonSDM_KillSDM_33()
{
	if (DAT_145a67210)
	{
		reinterpret_cast<Virtual1*>(DAT_145a67210 + 0x10)->Dtor(0);
		DAT_145a67210 = 0;
	}
}
}   // namespace f4m_140d4f720

// @f4 0x140d4f740
// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f750 {
// MenuTopicManager: the singleton object (destroyed through its virtual destructor).
class MenuTopicManager {
public:
    virtual ~MenuTopicManager();
};

extern MenuTopicManager* g_1458ceb30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>
struct MenuTopicManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDM::KillSDM()
{
    if (g_1458ceb30) {
        g_1458ceb30->~MenuTopicManager();
        g_1458ceb30 = nullptr;
    }
}
}   // namespace f4m_140d4f750

// @f4 0x140d4f770
// BSTSingletonSDM<MessageMenuManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f780 {
extern void* DAT_1458d0ae8;
void MessageMenuManager_dtor(void*);

void BSTSingletonSDM_KillSDM_34()
{
    if (DAT_1458d0ae8 != 0)
    {
        MessageMenuManager_dtor(DAT_1458d0ae8);
        DAT_1458d0ae8 = 0;
    }
}
}   // namespace f4m_140d4f780

// @f4 0x140d4f7a0
// BSTSingletonSDM<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f7b0 {
extern void* DAT_145a6bda8;
void MovementAvoidBoxManager_dtor(void*);

void BSTSingletonSDM_KillSDM_35()
{
    if (DAT_145a6bda8 != 0)
    {
        MovementAvoidBoxManager_dtor(DAT_145a6bda8);
        DAT_145a6bda8 = 0;
    }
}
}   // namespace f4m_140d4f7b0

// @f4 0x140d4f7d0
// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f7e0 {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* g_145a6bd98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>
struct MovementAvoidanceManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDM::KillSDM()
{
    if (g_145a6bd98) {
        g_145a6bd98->~MovementAvoidanceManager();
        g_145a6bd98 = nullptr;
    }
}
}   // namespace f4m_140d4f7e0

// @f4 0x140d4f800
// BSTSingletonSDM<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f810 {
extern void* DAT_145a6bdb0;
void MovementNavmeshBoundsManager_dtor(void*);

void BSTSingletonSDM_KillSDM_36()
{
    if (DAT_145a6bdb0 != 0)
    {
        MovementNavmeshBoundsManager_dtor(DAT_145a6bdb0);
        DAT_145a6bdb0 = 0;
    }
}
}   // namespace f4m_140d4f810

// @f4 0x140d4f830
// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f840 {
// MultiActivateManager: the singleton object (destroyed through its virtual destructor).
class MultiActivateManager {
public:
    virtual ~MultiActivateManager();
};

extern MultiActivateManager* g_145a65b00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>
struct MultiActivateManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDM::KillSDM()
{
    if (g_145a65b00) {
        g_145a65b00->~MultiActivateManager();
        g_145a65b00 = nullptr;
    }
}
}   // namespace f4m_140d4f840

// @f4 0x140d4f860
// BSTSingletonSDM<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f870 {
extern void* DAT_1458d0af8;
void NavMeshObstacleManager_dtor(void*);

void BSTSingletonSDM_KillSDM_37()
{
    if (DAT_1458d0af8 != 0)
    {
        NavMeshObstacleManager_dtor(DAT_1458d0af8);
        DAT_1458d0af8 = 0;
    }
}
}   // namespace f4m_140d4f870

// @f4 0x140d4f890
// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f8a0 {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* g_1458cd038;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>
struct PathingSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDM::KillSDM()
{
    if (g_1458cd038) {
        g_1458cd038->~Pathing();
        g_1458cd038 = nullptr;
    }
}
}   // namespace f4m_140d4f8a0

// @f4 0x140d4f8c0
// BSTSingletonSDM<PipboyDataManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f8d0 {
extern void* DAT_1458d0af0;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDM_KillSDM_38()
{
    if (DAT_1458d0af0 != 0)
    {
        PipboyDataManager_dtor(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
}
}   // namespace f4m_140d4f8d0

// @f4 0x140d4f8f0
// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f900 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* g_1459d9dd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>
struct PipboyManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDM::KillSDM()
{
    if (g_1459d9dd0) {
        g_1459d9dd0->~PipboyManager();
        g_1459d9dd0 = nullptr;
    }
}
}   // namespace f4m_140d4f900

// @f4 0x140d4f920
// BSTSingletonSDM<PlayerControls,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f930 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da218;

void BSTSingletonSDM_KillSDM_39()
{
	if (DAT_1459da218)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da218 + 0x10)->Dtor(0);
		DAT_1459da218 = 0;
	}
}
}   // namespace f4m_140d4f930

// @f4 0x140d4f950
// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f960 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* g_1458cee98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>
struct ProcessListsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDM::KillSDM()
{
    if (g_1458cee98) {
        g_1458cee98->~ProcessLists();
        g_1458cee98 = nullptr;
    }
}
}   // namespace f4m_140d4f960

// @f4 0x140d4f980
// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f990 {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* g_145a5cd60;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>
struct StaticAvoidNodeManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDM::KillSDM()
{
    if (g_145a5cd60) {
        g_145a5cd60->~StaticAvoidNodeManager();
        g_145a5cd60 = nullptr;
    }
}
}   // namespace f4m_140d4f990

// @f4 0x140d4f9b0
// BSTSingletonSDM<SubtitleManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f9c0 {
extern "C" void* DAT_1458d0ae0;
extern "C" void BSTValueEventSource_dtor(void* self);
extern "C" void BSTArray_dtor(void* self);

extern "C" void BSTSingletonSDM_KillSDM_40()
{
    void* p = DAT_1458d0ae0;
    if (p != nullptr) {
        BSTValueEventSource_dtor(reinterpret_cast<uint8_t*>(p) + 0x28);
        BSTArray_dtor(reinterpret_cast<uint8_t*>(p) + 8);
        DAT_1458d0ae0 = nullptr;
    }
}
}   // namespace f4m_140d4f9c0

// @f4 0x140d4f9f0
// BSTSingletonSDM<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fa00 {
extern void* DAT_145aa4730;
void UI3DSceneManager_dtor(void*);

void BSTSingletonSDM_KillSDM_41()
{
    if (DAT_145aa4730 != 0)
    {
        UI3DSceneManager_dtor(DAT_145aa4730);
        DAT_145aa4730 = 0;
    }
}
}   // namespace f4m_140d4fa00

// @f4 0x140d4fa20
// BSTSingletonSDM<UI,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fa30 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008(bool value);
};

extern Object* DAT_1458d0898;

void BSTSingletonSDM_KillSDM_42()
{
    Object* object = DAT_1458d0898;
    if (object != NULL)
    {
        object->unknown008(false);
        DAT_1458d0898 = NULL;
    }
}
}   // namespace f4m_140d4fa30

// @f4 0x140d4fa50
// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fa60 {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* g_145a73648;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>
struct UIBlurManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDM::KillSDM()
{
    if (g_145a73648) {
        g_145a73648->~UIBlurManager();
        g_145a73648 = nullptr;
    }
}
}   // namespace f4m_140d4fa60

// @f4 0x140d4fa80
// BSTSingletonSDM<UIMessageQueue,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fa90 {
extern void* DAT_1458d0ac8;
void UIMessageQueue_dtor(void*);

void BSTSingletonSDM_KillSDM_43()
{
    if (DAT_1458d0ac8 != 0)
    {
        UIMessageQueue_dtor(DAT_1458d0ac8);
        DAT_1458d0ac8 = 0;
    }
}
}   // namespace f4m_140d4fa90

// @f4 0x140d4fab0
// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fac0 {
// UISaveLoadManager: the singleton object (destroyed through its virtual destructor).
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();
};

extern UISaveLoadManager* g_1459da208;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>
struct UISaveLoadManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDM::KillSDM()
{
    if (g_1459da208) {
        g_1459da208->~UISaveLoadManager();
        g_1459da208 = nullptr;
    }
}
}   // namespace f4m_140d4fac0

// @f4 0x140d4fae0
// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4faf0 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* g_1458e2a30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>
struct VATSSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDM::KillSDM()
{
    if (g_1458e2a30) {
        g_1458e2a30->~VATS();
        g_1458e2a30 = nullptr;
    }
}
}   // namespace f4m_140d4faf0

// @f4 0x140d4fb10
// BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions,BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fb20 {
extern void* DAT_145aa4728;
void MovementControllerSetDescriptions_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145aa4728 != 0)
    {
        MovementControllerSetDescriptions_dtor(DAT_145aa4728);
        DAT_145aa4728 = 0;
    }
}
}   // namespace f4m_140d4fb20

// @f4 0x140d4fb40
// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager,BSTSingletonSDMOpStaticBuffer<ActorEquipManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fb50 {
extern "C" {
    void BSTEventSource_dtor_3(void* arg1);
}

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

void BSTSingletonSDMBase_KillSDM_2()
{
    uint64_t val = DAT_1459d75c8;

    if (val != 0)
    {
        BSTEventSource_dtor_3((void*)((uint8_t*)val + 8));
        DAT_1459d75c8 = 0;
    }
}
}   // namespace f4m_140d4fb50

// @f4 0x140d4fb70
// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fb80 {
// ActorMediator: the singleton object (destroyed through its virtual destructor).
class ActorMediator {
public:
    virtual ~ActorMediator();
};

extern ActorMediator* g_145aa4710;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator>>>
struct ActorMediatorSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDMBase::KillSDM()
{
    if (g_145aa4710) {
        g_145aa4710->~ActorMediator();
        g_145aa4710 = nullptr;
    }
}
}   // namespace f4m_140d4fb80

// @f4 0x140d4fba0
// BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects,BSTSingletonSDMOpStaticBuffer<AnimationObjects> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fbb0 {
extern void* DAT_1459d75c0;
void AnimationObjects_dtor(void*);

void BSTSingletonSDMBase_KillSDM_3()
{
    if (DAT_1459d75c0 != 0)
    {
        AnimationObjects_dtor(DAT_1459d75c0);
        DAT_1459d75c0 = 0;
    }
}
}   // namespace f4m_140d4fbb0

// @f4 0x140d4fbd0
// BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fbe0 {
extern void* DAT_145a59110;
void AttractionObjectLOSManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_4()
{
    if (DAT_145a59110 != 0)
    {
        AttractionObjectLOSManager_dtor(DAT_145a59110);
        DAT_145a59110 = 0;
    }
}
}   // namespace f4m_140d4fbe0

// @f4 0x140d4fc10
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc20 {
extern void* DAT_1458d4660;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_5()
{
    if (DAT_1458d4660 != 0)
    {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4fc20

// @f4 0x140d4fc40
// BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc50 {
extern void* DAT_1458d4bd0;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_6()
{
    if (DAT_1458d4bd0 != 0)
    {
        BGSDismembermentManager_dtor(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
}
}   // namespace f4m_140d4fc50

// @f4 0x140d4fc70
// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc80 {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* g_145aa4718;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>
struct BGSFootstepManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDMBase::KillSDM()
{
    if (g_145aa4718) {
        g_145aa4718->~BGSFootstepManager();
        g_145aa4718 = nullptr;
    }
}
}   // namespace f4m_140d4fc80

// @f4 0x140d4fca0
// BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager,BSTSingletonSDMOpStaticBuffer<BGSGrassManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fcb0 {
extern void* DAT_1458d0a98;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_7()
{
    if (DAT_1458d0a98 != 0)
    {
        BGSGrassManager_dtor(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
}
}   // namespace f4m_140d4fcb0

// @f4 0x140d4fcd0
// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fce0 {
// BGSImpactManager: the singleton object (destroyed through its virtual destructor).
class BGSImpactManager {
public:
    virtual ~BGSImpactManager();
};

extern BGSImpactManager* g_1459da120;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>
struct BGSImpactManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDMBase::KillSDM()
{
    if (g_1459da120) {
        g_1459da120->~BGSImpactManager();
        g_1459da120 = nullptr;
    }
}
}   // namespace f4m_140d4fce0

// @f4 0x140d4fd00
// BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fd10 {
extern void* DAT_1458d4980;
void BGSInventoryInterface_dtor(void* arg);

void BSTSingletonSDMBase_KillSDM_8()
{
    void* p = DAT_1458d4980;
    if (p) {
        BGSInventoryInterface_dtor(p);
        DAT_1458d4980 = 0;
    }
}
}   // namespace f4m_140d4fd10

// @f4 0x140d4fd30
// BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fd40 {
void BSTScatterTableBase_dtor_2(char*);
void BSTScatterTableBase_dtor(char*);
extern char* DAT_1458ceb20;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_9()
{
    char* value1 = DAT_1458ceb20;
    if (value1 != 0) {
        BSTScatterTableBase_dtor_2((value1 + 0x48));
        BSTScatterTableBase_dtor((value1 + 0x18));
        DAT_1458ceb20 = 0;
    }
}
}   // namespace f4m_140d4fd40

// @f4 0x140d4fd70
// BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fd80 {
// BSTSingletonSDMBase_KillSDM_10: tears down the object that DAT_145a057e0 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a057e0;

void BSTSingletonSDMBase_KillSDM_10()
{
    if (DAT_145a057e0)
    {
        DAT_145a057e0->~ItemRegistry();
        DAT_145a057e0 = 0;
    }
}
}   // namespace f4m_140d4fd80

// @f4 0x140d4fdc0
// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fdd0 {
// BGSStoryManager: the singleton object (destroyed through its virtual destructor).
class BGSStoryManager {
public:
    virtual ~BGSStoryManager();
};

extern BGSStoryManager* g_1458d32f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>
struct BGSStoryManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDMBase::KillSDM()
{
    if (g_1458d32f8) {
        g_1458d32f8->~BGSStoryManager();
        g_1458d32f8 = nullptr;
    }
}
}   // namespace f4m_140d4fdd0

// @f4 0x140d4fdf0
// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fe00 {
// BGSStoryTeller: the singleton object (destroyed through its virtual destructor).
class BGSStoryTeller {
public:
    virtual ~BGSStoryTeller();
};

extern BGSStoryTeller* g_1458d0778;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>
struct BGSStoryTellerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDMBase::KillSDM()
{
    if (g_1458d0778) {
        g_1458d0778->~BGSStoryTeller();
        g_1458d0778 = nullptr;
    }
}
}   // namespace f4m_140d4fe00

// @f4 0x140d4fe20
// BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager,BSTSingletonSDMOpStaticBuffer<BSFaceGenManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fe30 {
extern void* DAT_1458d0880;
void BSFaceGenManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_11()
{
    if (DAT_1458d0880 != 0)
    {
        BSFaceGenManager_dtor(DAT_1458d0880);
        DAT_1458d0880 = 0;
    }
}
}   // namespace f4m_140d4fe30

// @f4 0x140d4fe60
// BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fe70 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a59238;

void BSTSingletonSDMBase_KillSDM_12()
{
	if (DAT_145a59238)
	{
		reinterpret_cast<Virtual1*>(DAT_145a59238 + 0x10)->Dtor(0);
		DAT_145a59238 = 0;
	}
}
}   // namespace f4m_140d4fe70

// @f4 0x140d4fe90
// BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fea0 {
extern void* DAT_145a5f668;
void BSInputDeviceManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_13()
{
    if (DAT_145a5f668 != 0)
    {
        BSInputDeviceManager_dtor(DAT_145a5f668);
        DAT_145a5f668 = 0;
    }
}
}   // namespace f4m_140d4fea0

// @f4 0x140d4fec0
// BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer<BSInputEnableManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fed0 {
extern void* DAT_1458d0780;
void BSInputEnableManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_14()
{
    if (DAT_1458d0780 != 0)
    {
        BSInputEnableManager_dtor(DAT_1458d0780);
        DAT_1458d0780 = 0;
    }
}
}   // namespace f4m_140d4fed0

// @f4 0x140d4fef0
// BSTSingletonSDMBase<BSTSDMTraits<BSMaterialManager,BSTSingletonSDMOpStaticBuffer<BSMaterialManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ff00 {
extern void* DAT_1459d96a0;
void BSMaterialManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_15()
{
    if (DAT_1459d96a0 != 0)
    {
        BSMaterialManager_dtor(DAT_1459d96a0);
        DAT_1459d96a0 = 0;
    }
}
}   // namespace f4m_140d4ff00

// @f4 0x140d4ff20
// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ff30 {
// BSPathEventManager: the singleton object (destroyed through its virtual destructor).
class BSPathEventManager {
public:
    virtual ~BSPathEventManager();
};

extern BSPathEventManager* g_145aa4700;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>
struct BSPathEventManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDMBase::KillSDM()
{
    if (g_145aa4700) {
        g_145aa4700->~BSPathEventManager();
        g_145aa4700 = nullptr;
    }
}
}   // namespace f4m_140d4ff30

// @f4 0x140d4ff50
// BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ff60 {
extern void* DAT_145aa4708;
void BSResourceReloadManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_16()
{
    if (DAT_145aa4708 != 0)
    {
        BSResourceReloadManager_dtor(DAT_145aa4708);
        DAT_145aa4708 = 0;
    }
}
}   // namespace f4m_140d4ff60

// @f4 0x140d4ff80
// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ff90 {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* g_1458de410;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>
struct BSScaleformManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDMBase::KillSDM()
{
    if (g_1458de410) {
        g_1458de410->~BSScaleformManager();
        g_1458de410 = nullptr;
    }
}
}   // namespace f4m_140d4ff90

// @f4 0x140d4ffb0
// BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager,BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ffc0 {
extern void* DAT_145a6bda0;
void BSThreadStagesManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_17()
{
    if (DAT_145a6bda0 != 0)
    {
        BSThreadStagesManager_dtor(DAT_145a6bda0);
        DAT_145a6bda0 = 0;
    }
}
}   // namespace f4m_140d4ffc0

// @f4 0x140d4ffe0
// BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager,BSTSingletonSDMOpStaticBuffer<BSTreeManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fff0 {
extern void* DAT_1458d0890;
void BSTreeManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_18()
{
    if (DAT_1458d0890 != 0)
    {
        BSTreeManager_dtor(DAT_1458d0890);
        DAT_1458d0890 = 0;
    }
}
}   // namespace f4m_140d4fff0

// @f4 0x140d50010
// BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50020 {
extern void* DAT_145a5f890;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDMBase_KillSDM_19()
{
    if (DAT_145a5f890 != 0)
    {
        BackgroundScreenModel_dtor(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
}
}   // namespace f4m_140d50020

// @f4 0x140d50040
// BSTSingletonSDMBase<BSTSDMTraits<Calendar,BSTSingletonSDMOpStaticBuffer<Calendar> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50050 {
extern void* DAT_1458d0ac0;
void Calendar_dtor(void*);

void BSTSingletonSDMBase_KillSDM_20()
{
    if (DAT_1458d0ac0 != 0)
    {
        Calendar_dtor(DAT_1458d0ac0);
        DAT_1458d0ac0 = 0;
    }
}
}   // namespace f4m_140d50050

// @f4 0x140d50070
// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50080 {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* g_145aa4720;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>
struct CharacterCollisionHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDMBase::KillSDM()
{
    if (g_145aa4720) {
        g_145aa4720->~CharacterCollisionHandler();
        g_145aa4720 = nullptr;
    }
}
}   // namespace f4m_140d50080

// @f4 0x140d500a0
// BSTSingletonSDMBase<BSTSDMTraits<CombatManager,BSTSingletonSDMOpStaticBuffer<CombatManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d500b0 {
extern void* DAT_1459d9dc8;
void CombatManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_21()
{
    if (DAT_1459d9dc8 != 0)
    {
        CombatManager_dtor(DAT_1459d9dc8);
        DAT_1459d9dc8 = 0;
    }
}
}   // namespace f4m_140d500b0

// @f4 0x140d500d0
// BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog,BSTSingletonSDMOpStaticBuffer<ConsoleLog> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d500e0 {
extern void* DAT_1458e0ae0;
void ConsoleLog_dtor(void*);

void BSTSingletonSDMBase_KillSDM_22()
{
    if (DAT_1458e0ae0 != 0)
    {
        ConsoleLog_dtor(DAT_1458e0ae0);
        DAT_1458e0ae0 = 0;
    }
}
}   // namespace f4m_140d500e0

// @f4 0x140d50100
// BSTSingletonSDMBase<BSTSDMTraits<ControlMap,BSTSingletonSDMOpStaticBuffer<ControlMap> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50110 {
extern void* DAT_1459da210;
void ControlMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_23()
{
    if (DAT_1459da210 != 0)
    {
        ControlMap_dtor(DAT_1459da210);
        DAT_1459da210 = 0;
    }
}
}   // namespace f4m_140d50110

// @f4 0x140d50130
// BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer<DynamicNavmesh> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50140 {
extern void* DAT_1458e0ae8;
void DynamicNavmesh_dtor(void*);

void BSTSingletonSDMBase_KillSDM_24()
{
    if (DAT_1458e0ae8 != 0)
    {
        DynamicNavmesh_dtor(DAT_1458e0ae8);
        DAT_1458e0ae8 = 0;
    }
}
}   // namespace f4m_140d50140

// @f4 0x140d50160
// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50170 {
// FOCollisionListener: the singleton object (destroyed through its virtual destructor).
class FOCollisionListener {
public:
    virtual ~FOCollisionListener();
};

extern FOCollisionListener* g_1458d0ad0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>
struct FOCollisionListenerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDMBase::KillSDM()
{
    if (g_1458d0ad0) {
        g_1458d0ad0->~FOCollisionListener();
        g_1458d0ad0 = nullptr;
    }
}
}   // namespace f4m_140d50170

// @f4 0x140d50190
// BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager,BSTSingletonSDMOpStaticBuffer<FavoritesManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d501a0 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a5fc90;

void BSTSingletonSDMBase_KillSDM_25()
{
	if (DAT_145a5fc90)
	{
		reinterpret_cast<Virtual1*>(DAT_145a5fc90 + 0x10)->Dtor(0);
		DAT_145a5fc90 = 0;
	}
}
}   // namespace f4m_140d501a0

// @f4 0x140d501c0
// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d501d0 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* g_145a600f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>
struct FlatScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDMBase::KillSDM()
{
    if (g_145a600f0) {
        g_145a600f0->~FlatScreenModel();
        g_145a600f0 = nullptr;
    }
}
}   // namespace f4m_140d501d0

// @f4 0x140d501f0
// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50200 {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* g_145a62f40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel>>>
struct GameUIModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDMBase::KillSDM()
{
    if (g_145a62f40) {
        g_145a62f40->~GameUIModel();
        g_145a62f40 = nullptr;
    }
}
}   // namespace f4m_140d50200

// @f4 0x140d50220
// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50230 {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* g_1458d3308;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM>>>
struct GameVMSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDMBase::KillSDM()
{
    if (g_1458d3308) {
        g_1458d3308->~GameVM();
        g_1458d3308 = nullptr;
    }
}
}   // namespace f4m_140d50230

// @f4 0x140d50250
// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50260 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* g_145a60168;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>
struct HUDScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDMBase::KillSDM()
{
    if (g_145a60168) {
        g_145a60168->~HUDScreenModel();
        g_145a60168 = nullptr;
    }
}
}   // namespace f4m_140d50260

// @f4 0x140d50280
// BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager,BSTSingletonSDMOpStaticBuffer<HelpMessageManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50290 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da118;

void BSTSingletonSDMBase_KillSDM_26()
{
	if (DAT_1459da118)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da118 + 0x10)->Dtor(0);
		DAT_1459da118 = 0;
	}
}
}   // namespace f4m_140d50290

// @f4 0x140d502b0
// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d502c0 {
// HolotapeDataManager: the singleton object (destroyed through its virtual destructor).
class HolotapeDataManager {
public:
    virtual ~HolotapeDataManager();
};

extern HolotapeDataManager* g_145a67e60;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>
struct HolotapeDataManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDMBase::KillSDM()
{
    if (g_145a67e60) {
        g_145a67e60->~HolotapeDataManager();
        g_145a67e60 = nullptr;
    }
}
}   // namespace f4m_140d502c0

// @f4 0x140d502e0
// BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper,BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d502f0 {
extern void* DAT_145a675a0;
void BSTEventSource_dtor(void*);

void BSTSingletonSDMBase_KillSDM_27()
{
    if (DAT_145a675a0 != 0)
    {
        void* v1 = (void*)((uintptr_t)DAT_145a675a0 + 8);
        BSTEventSource_dtor(v1);
        DAT_145a675a0 = 0;
    }
}
}   // namespace f4m_140d502f0

// @f4 0x140d50310
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::MainCullingCamera> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50320 {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_MainCullingCamera {
public:
    virtual ~Anonymous_namespace_MainCullingCamera();
};

extern Anonymous_namespace_MainCullingCamera* g_145aa4738;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::MainCullingCamera>>>
struct Anonymous_namespace_MainCullingCameraSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDMBase::KillSDM()
{
    if (g_145aa4738) {
        g_145aa4738->~Anonymous_namespace_MainCullingCamera();
        g_145aa4738 = nullptr;
    }
}
}   // namespace f4m_140d50320

// @f4 0x140d50340
// BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager,BSTSingletonSDMOpStaticBuffer<Explosion::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50350 {
extern void* DAT_145a6ad70;
void Explosion_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_28()
{
    if (DAT_145a6ad70 != 0)
    {
        Explosion_Manager_dtor(DAT_145a6ad70);
        DAT_145a6ad70 = 0;
    }
}
}   // namespace f4m_140d50350

// @f4 0x140d50370
// BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager,BSTSingletonSDMOpStaticBuffer<Hazard::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50380 {
// BSTSingletonSDMBase_KillSDM_29: tears down the object that DAT_145a6bd90 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6bd90;

void BSTSingletonSDMBase_KillSDM_29()
{
    if (DAT_145a6bd90)
    {
        DAT_145a6bd90->~ItemRegistry();
        DAT_145a6bd90 = 0;
    }
}
}   // namespace f4m_140d50380

// @f4 0x140d503c0
// BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager,BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d503d0 {
// BSTSingletonSDMBase_KillSDM_30: tears down the object that DAT_145a6ab60 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void BSTSingletonSDMBase_KillSDM_30()
{
    if (DAT_145a6ab60)
    {
        DAT_145a6ab60->~ItemRegistry();
        DAT_145a6ab60 = 0;
    }
}
}   // namespace f4m_140d503d0

// @f4 0x140d50410
// BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager,BSTSingletonSDMOpStaticBuffer<Projectile::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50420 {
extern void* DAT_1458d32f0;
void Projectile_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_31()
{
    if (DAT_1458d32f0 != 0)
    {
        Projectile_Manager_dtor(DAT_1458d32f0);
        DAT_1458d32f0 = 0;
    }
}
}   // namespace f4m_140d50420

// @f4 0x140d50440
// BSTSingletonSDMBase<BSTSDMTraits<MenuControls,BSTSingletonSDMOpStaticBuffer<MenuControls> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50450 {
extern void* DAT_1458d0ad8;
void MenuControls_dtor(void*);

void BSTSingletonSDMBase_KillSDM_32()
{
    if (DAT_1458d0ad8 != 0)
    {
        MenuControls_dtor(DAT_1458d0ad8);
        DAT_1458d0ad8 = 0;
    }
}
}   // namespace f4m_140d50450

// @f4 0x140d50470
// BSTSingletonSDMBase<BSTSDMTraits<MenuCursor,BSTSingletonSDMOpStaticBuffer<MenuCursor> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50480 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a67210;

void BSTSingletonSDMBase_KillSDM_33()
{
	if (DAT_145a67210)
	{
		reinterpret_cast<Virtual1*>(DAT_145a67210 + 0x10)->Dtor(0);
		DAT_145a67210 = 0;
	}
}
}   // namespace f4m_140d50480

// @f4 0x140d504a0
// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d504b0 {
// MenuTopicManager: the singleton object (destroyed through its virtual destructor).
class MenuTopicManager {
public:
    virtual ~MenuTopicManager();
};

extern MenuTopicManager* g_1458ceb30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>
struct MenuTopicManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDMBase::KillSDM()
{
    if (g_1458ceb30) {
        g_1458ceb30->~MenuTopicManager();
        g_1458ceb30 = nullptr;
    }
}
}   // namespace f4m_140d504b0

// @f4 0x140d504d0
// BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager,BSTSingletonSDMOpStaticBuffer<MessageMenuManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d504e0 {
extern void* DAT_1458d0ae8;
void MessageMenuManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_34()
{
    if (DAT_1458d0ae8 != 0)
    {
        MessageMenuManager_dtor(DAT_1458d0ae8);
        DAT_1458d0ae8 = 0;
    }
}
}   // namespace f4m_140d504e0

// @f4 0x140d50500
// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50510 {
extern void* DAT_145a6bda8;
void MovementAvoidBoxManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_35()
{
    if (DAT_145a6bda8 != 0)
    {
        MovementAvoidBoxManager_dtor(DAT_145a6bda8);
        DAT_145a6bda8 = 0;
    }
}
}   // namespace f4m_140d50510

// @f4 0x140d50530
// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50540 {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* g_145a6bd98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>
struct MovementAvoidanceManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDMBase::KillSDM()
{
    if (g_145a6bd98) {
        g_145a6bd98->~MovementAvoidanceManager();
        g_145a6bd98 = nullptr;
    }
}
}   // namespace f4m_140d50540

// @f4 0x140d50560
// BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50570 {
extern void* DAT_145a6bdb0;
void MovementNavmeshBoundsManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_36()
{
    if (DAT_145a6bdb0 != 0)
    {
        MovementNavmeshBoundsManager_dtor(DAT_145a6bdb0);
        DAT_145a6bdb0 = 0;
    }
}
}   // namespace f4m_140d50570

// @f4 0x140d50590
// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d505a0 {
// MultiActivateManager: the singleton object (destroyed through its virtual destructor).
class MultiActivateManager {
public:
    virtual ~MultiActivateManager();
};

extern MultiActivateManager* g_145a65b00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>
struct MultiActivateManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDMBase::KillSDM()
{
    if (g_145a65b00) {
        g_145a65b00->~MultiActivateManager();
        g_145a65b00 = nullptr;
    }
}
}   // namespace f4m_140d505a0

// @f4 0x140d505c0
// BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d505d0 {
extern void* DAT_1458d0af8;
void NavMeshObstacleManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_37()
{
    if (DAT_1458d0af8 != 0)
    {
        NavMeshObstacleManager_dtor(DAT_1458d0af8);
        DAT_1458d0af8 = 0;
    }
}
}   // namespace f4m_140d505d0

// @f4 0x140d505f0
// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50600 {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* g_1458cd038;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing>>>
struct PathingSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDMBase::KillSDM()
{
    if (g_1458cd038) {
        g_1458cd038->~Pathing();
        g_1458cd038 = nullptr;
    }
}
}   // namespace f4m_140d50600

// @f4 0x140d50620
// BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager,BSTSingletonSDMOpStaticBuffer<PipboyDataManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50630 {
extern void* DAT_1458d0af0;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_38()
{
    if (DAT_1458d0af0 != 0)
    {
        PipboyDataManager_dtor(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
}
}   // namespace f4m_140d50630

// @f4 0x140d50650
// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50660 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* g_1459d9dd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager>>>
struct PipboyManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDMBase::KillSDM()
{
    if (g_1459d9dd0) {
        g_1459d9dd0->~PipboyManager();
        g_1459d9dd0 = nullptr;
    }
}
}   // namespace f4m_140d50660

// @f4 0x140d50680
// BSTSingletonSDMBase<BSTSDMTraits<PlayerControls,BSTSingletonSDMOpStaticBuffer<PlayerControls> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50690 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da218;

void BSTSingletonSDMBase_KillSDM_39()
{
	if (DAT_1459da218)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da218 + 0x10)->Dtor(0);
		DAT_1459da218 = 0;
	}
}
}   // namespace f4m_140d50690

// @f4 0x140d506b0
// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d506c0 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* g_1458cee98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists>>>
struct ProcessListsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDMBase::KillSDM()
{
    if (g_1458cee98) {
        g_1458cee98->~ProcessLists();
        g_1458cee98 = nullptr;
    }
}
}   // namespace f4m_140d506c0

// @f4 0x140d506e0
// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d506f0 {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* g_145a5cd60;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>
struct StaticAvoidNodeManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDMBase::KillSDM()
{
    if (g_145a5cd60) {
        g_145a5cd60->~StaticAvoidNodeManager();
        g_145a5cd60 = nullptr;
    }
}
}   // namespace f4m_140d506f0

// @f4 0x140d50710
// BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager,BSTSingletonSDMOpStaticBuffer<SubtitleManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50720 {
void BSTValueEventSource_dtor(char*);
void BSTArray_dtor(char*);
extern char* DAT_1458d0ae0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_40()
{
    char* value1 = DAT_1458d0ae0;
    if (value1 != 0) {
        BSTValueEventSource_dtor((value1 + 0x28));
        BSTArray_dtor((value1 + 0x8));
        DAT_1458d0ae0 = 0;
    }
}
}   // namespace f4m_140d50720

// @f4 0x140d50750
// BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer<UI3DSceneManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50760 {
extern void* DAT_145aa4730;
void UI3DSceneManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_41()
{
    if (DAT_145aa4730 != 0)
    {
        UI3DSceneManager_dtor(DAT_145aa4730);
        DAT_145aa4730 = 0;
    }
}
}   // namespace f4m_140d50760

// @f4 0x140d50780
// BSTSingletonSDMBase<BSTSDMTraits<UI,BSTSingletonSDMOpStaticBuffer<UI> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50790 {
extern char* DAT_1458d0898;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_42()
{
    char* value1 = DAT_1458d0898;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[1](value1, 0);
        DAT_1458d0898 = 0;
    }
}
}   // namespace f4m_140d50790

// @f4 0x140d507b0
// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d507c0 {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* g_145a73648;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>
struct UIBlurManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDMBase::KillSDM()
{
    if (g_145a73648) {
        g_145a73648->~UIBlurManager();
        g_145a73648 = nullptr;
    }
}
}   // namespace f4m_140d507c0

// @f4 0x140d507e0
// BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue,BSTSingletonSDMOpStaticBuffer<UIMessageQueue> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d507f0 {
extern void* DAT_1458d0ac8;
void UIMessageQueue_dtor(void*);

void BSTSingletonSDMBase_KillSDM_43()
{
    if (DAT_1458d0ac8 != 0)
    {
        UIMessageQueue_dtor(DAT_1458d0ac8);
        DAT_1458d0ac8 = 0;
    }
}
}   // namespace f4m_140d507f0

// @f4 0x140d50810
// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50820 {
// UISaveLoadManager: the singleton object (destroyed through its virtual destructor).
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();
};

extern UISaveLoadManager* g_1459da208;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>
struct UISaveLoadManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDMBase::KillSDM()
{
    if (g_1459da208) {
        g_1459da208->~UISaveLoadManager();
        g_1459da208 = nullptr;
    }
}
}   // namespace f4m_140d50820

// @f4 0x140d50840
// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50850 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* g_1458e2a30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS>>>
struct VATSSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDMBase::KillSDM()
{
    if (g_1458e2a30) {
        g_1458e2a30->~VATS();
        g_1458e2a30 = nullptr;
    }
}
}   // namespace f4m_140d50850

// @f4 0x140d508b0
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d508c0 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSFootstepEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace f4m_140d508c0

// @f4 0x140d508e0
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d508f0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMainStatus_StageEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace f4m_140d508f0

// @f4 0x140d50910
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:148
namespace f4m_140d50920 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140d50920

// @f4 0x140d50920
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:148
namespace f4m_140d50930 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140d50930

// @f4 0x140d50930
// BSTEventSource<DoBeforeNewOrLoadCompletedEvent>::Notify   bstevent.h:207
namespace f4m_140d50940 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50940Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50940Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50940;
class Unknown140d50940;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50940 {
public:
    virtual ~UnknownSink140d50940();
    virtual int ProcessEvent(const UnknownEvent140d50940* event, Unknown140d50940* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50940 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50940*> sinks;
    BSTArray<UnknownSink140d50940*> pendingRegisters;
    BSTArray<UnknownSink140d50940*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140d50940* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50940::BSTEventSource_Notify_3(const UnknownEvent140d50940* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50940

// @f4 0x140d50c30
// BSTEventSource<PlayerUpdateEvent>::Notify   bstevent.h:207
namespace f4m_140d50c40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50c40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50c40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50c40;
class Unknown140d50c40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50c40 {
public:
    virtual ~UnknownSink140d50c40();
    virtual int ProcessEvent(const UnknownEvent140d50c40* event, Unknown140d50c40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50c40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50c40*> sinks;
    BSTArray<UnknownSink140d50c40*> pendingRegisters;
    BSTArray<UnknownSink140d50c40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140d50c40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50c40::BSTEventSource_Notify_2(const UnknownEvent140d50c40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50c40

// @f4 0x140d50f30
// BSTEventSource<MainStatus::StageEvent>::Notify   bstevent.h:207
namespace f4m_140d50f40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50f40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50f40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50f40;
class Unknown140d50f40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50f40 {
public:
    virtual ~UnknownSink140d50f40();
    virtual int ProcessEvent(const UnknownEvent140d50f40* event, Unknown140d50f40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50f40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50f40*> sinks;
    BSTArray<UnknownSink140d50f40*> pendingRegisters;
    BSTArray<UnknownSink140d50f40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140d50f40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50f40::BSTEventSource_Notify(const UnknownEvent140d50f40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50f40

// @f4 0x140d51230
// BSTEventSource<HUDSubtitleDisplayEvent>::Notify   bstevent.h:207
namespace f4m_140d51240 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d51240Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d51240Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d51240;
class Unknown140d51240;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d51240 {
public:
    virtual ~UnknownSink140d51240();
    virtual int ProcessEvent(const UnknownEvent140d51240* event, Unknown140d51240* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d51240 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d51240*> sinks;
    BSTArray<UnknownSink140d51240*> pendingRegisters;
    BSTArray<UnknownSink140d51240*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140d51240* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d51240::BSTEventSource_Notify_4(const UnknownEvent140d51240* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d51240

// @f4 0x140d51580
// BSTCommonMessageQueue<BSPackedTask>::Pop   bstmessagequeue.h:119
namespace f4m_140d51590 {
struct LockedCaller_140d51590;
typedef bool (*Fn_140d51590)(LockedCaller_140d51590* self, void* arg);
struct LockedCaller_140d51590 { Fn_140d51590* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller_140d51590::CallLocked(void* arg) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, arg); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace f4m_140d51590

// @f4 0x140d516c0
// CharacterCollisionMessagePlayerAdapter::ProcessEvent   main.cpp:1946
namespace f4m_140d516d0 {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
struct Unknown140d516d0ContextScope {
    explicit Unknown140d516d0ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown140d516d0ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// Sent when the player is moved.  src: PC_PDB_2019 (PositionPlayerEvent)
struct PositionPlayerEvent {
    // The real value names are not known; 0 is sent before the move and 3 after it.
    enum EVENT_TYPE {
        EVENT_TYPE_0 = 0,
        EVENT_TYPE_3 = 3
    };

    EVENT_TYPE eType;
    bool bNoLoadScreen;
};

// The character collision message handler; the class is not identified yet.
struct Unknown140d516d0Handler {
    uint64_t unk00;
    uint16_t unk08;
    bool unk0a;
};

extern Unknown140d516d0Handler* DAT_145aa4720;

// Pauses character collision messages while the player is repositioned.  src: PC_PDB_2019
class CharacterCollisionMessagePlayerAdapter : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

// src: PC_PDB_2019 0x140d516d0
BSEventNotifyControl CharacterCollisionMessagePlayerAdapter::ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*)
{
    Unknown140d516d0ContextScope scope(0x47);
    if (arEvent.eType == PositionPlayerEvent::EVENT_TYPE_0) {
        DAT_145aa4720->unk0a = false;
    } else if (arEvent.eType == PositionPlayerEvent::EVENT_TYPE_3) {
        DAT_145aa4720->unk0a = true;
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140d516d0

// @f4 0x140d51800
// MovementAvoidBoxEventAdapter::ProcessEvent   main.cpp:1850
namespace f4m_140d51810 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d51810
{
    explicit ScopedMemoryContext_140d51810(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d51810() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Event_140d51810
{
    uint32_t type;
};

struct Manager_140d51810;
extern Manager_140d51810* DAT_145a6bda8;
void MovementAvoidBoxManager_RemoveAllPendingOperations(Manager_140d51810* manager, uint32_t flag) throw();

// src: RTTI (class name)
class MovementAvoidBoxEventAdapter
{
public:
    virtual void Slot0();
    virtual uint32_t MovementAvoidBoxEventAdapter_ProcessEvent(const Event_140d51810* event);
};

uint32_t MovementAvoidBoxEventAdapter::MovementAvoidBoxEventAdapter_ProcessEvent(const Event_140d51810* event)
{
    ScopedMemoryContext_140d51810 scope(0x47);
    if (event->type == 3)
        MovementAvoidBoxManager_RemoveAllPendingOperations(DAT_145a6bda8, 1);
    return 0;
}
}   // namespace f4m_140d51810

// @f4 0x140d51960
// PathManagerPositionPlayerAdapter::ProcessEvent   main.cpp:1898
namespace f4m_140d51970 {
// src: PC_PDB_2019 0x140d51970

enum BSEventNotifyControl
{
    kControlContinue = 0
};

struct TESSleepStartEvent
{
    float fStartTime;
    float fDesiredEndTime;
    int   hBed;
};

class PositionPlayerEvent;
class TESSleepStopEvent;
class TESWaitStartEvent;
class TESWaitStopEvent;

template <class T>
class BSTEventSource
{
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSPathManager
{
public:
    BSPathManager() throw();
};

extern __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern unsigned int  DAT_1458cd0c8;
    extern unsigned char DAT_1458cd0c1;
    void QInstance_2_destroy_instance(void);
}

extern BSPathManager DAT_1458cd0a8;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = etMemContextS; etMemContextS = 0x47; }
    ~TlsGuard() { etMemContextS = saved; }
};

class PathManagerPositionPlayerAdapter
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTEventSink<TESSleepStartEvent>
    , public BSTEventSink<TESSleepStopEvent>
    , public BSTEventSink<TESWaitStartEvent>
    , public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESSleepStartEvent const&, BSTEventSource<TESSleepStartEvent>*);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(TESSleepStartEvent const&, BSTEventSource<TESSleepStartEvent>*)
{
    {
        TlsGuard guard;
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 |= 1;
            ::new (&DAT_1458cd0a8) BSPathManager();
            atexit(QInstance_2_destroy_instance);
        }
    }
    DAT_1458cd0c1 = 1;
    return kControlContinue;
}
}   // namespace f4m_140d51970

// @f4 0x140d519d0
// PathManagerPositionPlayerAdapter::ProcessEvent   main.cpp:1908
namespace f4m_140d519e0 {
// src: PC_PDB_2019 0x140d519e0

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" unsigned int DAT_1458cd0c8;
extern "C" unsigned char DAT_1458cd0c1;
extern "C" char DAT_1458cd0a8[];
extern "C" void* BSPathManager_ctor(void*);
extern "C" void QInstance_2_destroy_instance(void);

enum BSEventNotifyControl { kBSEventNotifyControl_Continue = 0 };

struct TESSleepStopEvent;
template <class T> class BSTEventSource;

class PathManagerPositionPlayerAdapter {
public:
    virtual BSEventNotifyControl ProcessEvent(TESSleepStopEvent const& arEvent,
                                              BSTEventSource<TESSleepStopEvent>* apSource);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(
    TESSleepStopEvent const& arEvent, BSTEventSource<TESSleepStopEvent>* apSource)
{
    typedef struct { unsigned int v; } Saved;

    Saved saved;
    saved.v = etMemContextS;
    etMemContextS = 0x47;

    unsigned int flags = DAT_1458cd0c8;
    if ((flags & 1) == 0)
    {
        DAT_1458cd0c8 = flags | 1;
        BSPathManager_ctor(DAT_1458cd0a8);
        atexit(QInstance_2_destroy_instance);
    }

    etMemContextS = saved.v;
    DAT_1458cd0c1 = 0;
    return kBSEventNotifyControl_Continue;
}
}   // namespace f4m_140d519e0

// @f4 0x140d51a40
// PathManagerPositionPlayerAdapter::ProcessEvent   main.cpp:1918
namespace f4m_140d51a50 {
struct RegistryState
{
    void* entries;
    size_t count;
    size_t capacity;
    bool initialized;
    bool ready;
};

extern __declspec(thread) int32_t etMemContextS;
extern RegistryState DAT_1458cd0a8;
extern uint32_t DAT_1458cd0c8;

RegistryState* BSPathManager_ctor(RegistryState* registry);
int atexit_f(void (*cleanup)());
void QInstance_2_destroy_instance_2();

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t current)
    {
        previous = etMemContextS;
        etMemContextS = current;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

int32_t PathManagerPositionPlayerAdapter_ProcessEvent()
{
    AllocationContext context;
    context.Enter(0x47);
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        BSPathManager_ctor(&DAT_1458cd0a8);
        atexit_f(QInstance_2_destroy_instance_2);
    }
    context.Leave();
    DAT_1458cd0a8.ready = true;
    return 0;
}
}   // namespace f4m_140d51a50

// @f4 0x140d51ab0
// PathManagerPositionPlayerAdapter::ProcessEvent   main.cpp:1928
namespace f4m_140d51ac0 {
// src: PC_PDB_2019 0x140d51ac0

enum BSEventNotifyControl
{
    kControlContinue = 0
};

struct TESSleepStartEvent
{
    float fStartTime;
    float fDesiredEndTime;
    int   hBed;
};

class PositionPlayerEvent;
class TESSleepStopEvent;
class TESWaitStartEvent;
struct TESWaitStopEvent
{
    bool bInterrupted;
};

template <class T>
class BSTEventSource
{
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSPathManager
{
public:
    BSPathManager() throw();
};

extern __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern unsigned int  DAT_1458cd0c8;
    extern unsigned char DAT_1458cd0c1;
    void QInstance_2_destroy_instance(void);
}

extern BSPathManager DAT_1458cd0a8;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = etMemContextS; etMemContextS = 0x47; }
    ~TlsGuard() { etMemContextS = saved; }
};

class PathManagerPositionPlayerAdapter
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTEventSink<TESSleepStartEvent>
    , public BSTEventSink<TESSleepStopEvent>
    , public BSTEventSink<TESWaitStartEvent>
    , public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESWaitStopEvent const&, BSTEventSource<TESWaitStopEvent>*);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(TESWaitStopEvent const&, BSTEventSource<TESWaitStopEvent>*)
{
    {
        TlsGuard guard;
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 |= 1;
            ::new (&DAT_1458cd0a8) BSPathManager();
            atexit(QInstance_2_destroy_instance);
        }
    }
    DAT_1458cd0c1 = 0;
    return kControlContinue;
}
}   // namespace f4m_140d51ac0

// @f4 0x140d51b20
// PlayerSleepWaitMovementControllerAdapter::ProcessEvent   main.cpp:2060
namespace f4m_140d51b30 {
struct Message_140d51b30
{
    int type;
};

class __declspec(novtable) Functor_FUN_140f02db0
{
public:
    ~Functor_FUN_140f02db0() throw();
    virtual void Call() = 0;
};

extern void* DAT_1458cee98;
void ProcessLists_ForEachMovementController(void* owner, Functor_FUN_140f02db0* functor) throw();
void PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet(void* self) throw();

class PlayerSleepWaitMovementControllerAdapter
{
public:
    class SwitchToUnloadedSetControllerFunctor : public Functor_FUN_140f02db0
    {
    public:
        SwitchToUnloadedSetControllerFunctor() throw() {}
        ~SwitchToUnloadedSetControllerFunctor() throw() {}
        virtual void Call();
    };

    virtual void v0();
    virtual int PlayerSleepWaitMovementControllerAdapter_ProcessEvent(Message_140d51b30* msg);
};

int PlayerSleepWaitMovementControllerAdapter::PlayerSleepWaitMovementControllerAdapter_ProcessEvent(Message_140d51b30* msg)
{
    int type = msg->type;
    if (type == 1)
    {
        SwitchToUnloadedSetControllerFunctor functor;
        ProcessLists_ForEachMovementController(DAT_1458cee98, &functor);
    }
    else if (type == 2)
    {
        PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet((char*)this - 0x20);
    }
    return 0;
}
}   // namespace f4m_140d51b30

// @f4 0x140d51b80
// PlayerSleepWaitMovementControllerAdapter::ProcessEvent   main.cpp:2027
namespace f4m_140d51b90 {
extern "C" const unsigned char DAT_142d3d3d8[];
extern unsigned __int64 DAT_1458cee98;

void ProcessLists_ForEachMovementController(unsigned __int64 instance, const unsigned char** functor);  // ProcessLists::ForEachMovementController  // src: PDB 1.10.155
void IMovementControllerNPCFunctor_dtor(const unsigned char** functor);  // IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor  // src: PDB 1.10.155

// PlayerSleepWaitMovementControllerAdapter::ProcessEvent  // src: PDB 1.10.155
__int64 PlayerSleepWaitMovementControllerAdapter_ProcessEvent_2(void* self, void* event, void* source)
{
    const unsigned char* functor = DAT_142d3d3d8;
    ProcessLists_ForEachMovementController(DAT_1458cee98, &functor);
    functor = DAT_142d3d3d8;
    IMovementControllerNPCFunctor_dtor(&functor);
    return 0;
}
}   // namespace f4m_140d51b90

// @f4 0x140d51bc0
// PlayerSleepWaitMovementControllerAdapter::ProcessEvent   main.cpp:2035
namespace f4m_140d51bd0 {
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor)
struct PlayerSleepWaitMovementControllerAdapter
{
    class SwitchToLoadedSetControllerFunctor
    {
    public:
        virtual bool operator()(const uint32_t& handle);
    };
};

// Reasoned: the list of actor handles the functor runs over (BSTArray: data at 0x40, size at 0x50).
struct FUN_140d51bd0_Manager
{
    uint8_t   unk00[0x40];
    uint32_t* handles; // 0x40
    uint64_t  unk48;
    uint32_t  count;   // 0x50
};

extern FUN_140d51bd0_Manager* DAT_1458cee98;

// A callback (its three arguments are not used). Switches every listed actor to its loaded-set movement controller, stopping when the functor says so.
int32_t PlayerSleepWaitMovementControllerAdapter_ProcessEvent_3(void*, void*, void*)
{
    FUN_140d51bd0_Manager* manager = DAT_1458cee98;
    PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor functor;
    bool keepGoing = true;
    for (uint32_t i = 0; i < manager->count && keepGoing; ++i)
    {
        uint32_t handle = manager->handles[i];
        keepGoing = functor(handle);
    }
    return 0;
}
}   // namespace f4m_140d51bd0

// @f4 0x140d51c20
// PlayerSleepWaitMovementControllerAdapter::ProcessEvent   main.cpp:2043
namespace f4m_140d51c30 {
// The movement controller manager pointer.  src: reasoned name
extern "C" void* DAT_1458cee98;

// The functor's vtable.  src: RTTI (SwitchToUnloadedSetControllerFunctor)
extern "C" char DAT_142d3d3d8[];

// Applies the functor to the manager.  src: traced callee
extern "C" void ProcessLists_ForEachMovementController(void* pManager, void* pFunctor);

// The functor's base destructor.  src: traced callee
extern "C" void IMovementControllerNPCFunctor_dtor(void* pFunctor);

// The functor object; only its vtable pointer is stored.  src: RTTI
struct SwitchToUnloadedSetControllerFunctor {
    void* m_pVTable;   // +0x00
};

// Applies the switch-to-unloaded functor and destroys it.
// src: RTTI (PlayerSleepWaitMovementControllerAdapter, virtual slot 1)
uint32_t PlayerSleepWaitMovementControllerAdapter_ProcessEvent_4(void* self, void* pArg1, void* pArg2)
{
    SwitchToUnloadedSetControllerFunctor functor;
    functor.m_pVTable = DAT_142d3d3d8;

    ProcessLists_ForEachMovementController(DAT_1458cee98, &functor);

    functor.m_pVTable = DAT_142d3d3d8;
    IMovementControllerNPCFunctor_dtor(&functor);
    return 0;
}
}   // namespace f4m_140d51c30

// @f4 0x140d51c60
// PlayerSleepWaitMovementControllerAdapter::ProcessEvent   main.cpp:2051
namespace f4m_140d51c70 {
class Actor;

// A handle to a reference: index and age bits.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}

    uint32_t iHandle;
};

// A typed reference handle.  src: PC_PDB_2019 (BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
struct PositionPlayerEvent;

// A BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>.
struct Unknown140d51c70HandleArray {
    BSPointerHandle<Actor>& operator[](uint32_t index) { return static_cast<BSPointerHandle<Actor>*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The lists of actors by process level.  src: PC_PDB_2019 (ProcessLists, 536 bytes)
class ProcessLists {
public:
    // Calls the functor for each high-process actor until it returns false.
    template <class Functor>
    void ForEachHighActor(Functor& functor)
    {
        bool keepGoing = true;
        for (uint32_t i = 0; i < HighActorHandleArray.base.size && keepGoing; ++i) {
            keepGoing = functor(HighActorHandleArray[i]);
        }
    }

    void* vtable;
    uint64_t unk08;
    uint64_t MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    uint32_t hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    Unknown140d51c70HandleArray HighActorHandleArray;
};

extern ProcessLists* DAT_1458cee98;

// Switches the player's movement controllers around sleeping and waiting.  src: PC_PDB_2019
class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>,
                                                 public BSTEventSink<TESSleepStopEvent>,
                                                 public BSTEventSink<TESWaitStartEvent>,
                                                 public BSTEventSink<TESWaitStopEvent>,
                                                 public BSTEventSink<PositionPlayerEvent> {
public:
    // Moves an actor back to its loaded movement controller set.  src: RTTI
    struct SwitchToLoadedSetControllerFunctor {
        virtual bool operator()(BSPointerHandle<Actor> hActor);  // src: PC_PDB_2019 0x140d48da0
    };

    virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent& arEvent, BSTEventSource<TESSleepStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent& arEvent, BSTEventSource<TESSleepStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStartEvent& arEvent, BSTEventSource<TESWaitStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStopEvent& arEvent, BSTEventSource<TESWaitStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

// src: PC_PDB_2019 0x140d51c70
BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const TESWaitStopEvent&, BSTEventSource<TESWaitStopEvent>*)
{
    SwitchToLoadedSetControllerFunctor functor;
    DAT_1458cee98->ForEachHighActor(functor);
    return BSEventNotify_Continue;
}
}   // namespace f4m_140d51c70

// @f4 0x140d51cc0
// BSTCommonMessageQueue<BSPackedTask>::Push   bstmessagequeue.h:97
#pragma push_macro("ENGINE_LOCKS_H")
namespace f4m_140d51cd0 {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8

// 8 bytes: the writing thread's id, then the reader count with the write flag 0x80000000. All four are calls.
class BSReadWriteLock {
public:
    void LockForRead();     // 0x141b10930
    void LockForWrite();    // 0x141b109b0
    void UnlockRead();      // 0x141b10bf0
    void UnlockWrite();     // 0x141b10c00

    uint32_t writerThread;
    uint32_t lockState;
};

// 4 bytes, one word: 0 free, 1 taken. Both halves are inline in the game; Lock below is byte for byte the
// out-of-line copy at 0x140004c90.
class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t tries = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) != 0) {
            if (tries < 10000) {
                ++tries;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&word), 0);
    }

    uint32_t word;
};

// The scoped guard BSAutoLock<T, Policy> and its BSAutoLockDefaultPolicy come from the shared BSSpinLock.h (kit
// 2026-11-23.3; Q5 refuses private copies). Its reference constructor locks without a test, its pointer constructor
// locks only a non-null lock, and its destructor unlocks only a non-null lock: the `test reg,reg; je` before every
// unlock. Construct from the lock object (reference) where the game shows no test before the lock call.
//
// The read and write policies over BSReadWriteLock (BSAutoLock*Policy<M>::Lock in the symbols) are ours.
template <class M>
struct BSAutoLockReadLockPolicy {
    static void Lock(M& m) { m.LockForRead(); }
    static void Unlock(M& m) { m.UnlockRead(); }
};

template <class M>
struct BSAutoLockWriteLockPolicy {
    static void Lock(M& m) { m.LockForWrite(); }
    static void Unlock(M& m) { m.UnlockWrite(); }
};

typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

struct BSPackedTask;

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message) = 0;
    virtual bool TryPush(const T& message) = 0;
    virtual bool Pop(T& message) = 0;
    virtual bool TryPop(T& message) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool Push(const T& message);
    bool TryPush(const T& message);
    bool Pop(T& message);
    bool TryPop(T& message);
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    uint32_t queueLock;
};

template <class T>
bool BSTCommonMessageQueue<T>::Push(const T& message)
{
    LockWord(queueLock);
    bool pushed = DoTryPush(message);
    UnlockWord(queueLock);
    return pushed;
}

// src: PC_PDB_2019 0x140d51cd0
template bool BSTCommonMessageQueue<BSPackedTask>::Push(const BSPackedTask& message);
}   // namespace f4m_140d51cd0
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x140d52180
// SettingT<RegSettingCollection>::QCollection   setting.h:1131
namespace f4m_140d52190 {
extern void* SettingT_pCollection_3;
void SettingT_InitCollection();

void* SettingT_QCollection()
{
    SettingT_InitCollection();
    return SettingT_pCollection_3;
}
}   // namespace f4m_140d52190

// @f4 0x140d52280
// BSTSingletonImplicit<`anonymous namespace'::StageEventSource>::QInstance   bstsingleton.h:412
namespace f4m_140d52290 {
// src: PC_PDB_2019 0x140d52290

extern uint32_t DAT_145aa4680;
extern uint8_t DAT_145aa46e0;
extern uint32_t DAT_145aa46e8;
extern uint8_t QInstance_10_destroy_instance;

namespace {
struct StageEventSource {
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

extern StageEventSource DAT_145aa4690_src;
extern uint8_t DAT_145aa46a8;
extern uint8_t DAT_145aa46b0;
extern uint8_t DAT_145aa46c0;
extern uint8_t DAT_145aa46c8;
extern uint8_t DAT_145aa46d8;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);
void atexit_f(void* context);

uint32_t* BSTSingletonImplicit_QInstance()
{
    uint32_t state = DAT_145aa4680;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&DAT_145aa4680, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
            {
                if (spinCount < 10000)
                {
                    ++spinCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uint32_t observed = DAT_145aa4680;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((DAT_145aa46e8 & 1) == 0)
    {
        uint32_t flags = DAT_145aa46e8 | 1;
        DAT_145aa4690_src.m_src[0] = 0;
        void* alloc1 = &DAT_145aa4690_src.m_allocator1;
        DAT_145aa46e8 = flags;
        DAT_145aa4690_src.m_src[1] = 0;
        uint64_t source = DAT_145aa4690_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&DAT_145aa4690_src.m_allocator1);
        BSTArrayBase_ctor(&DAT_145aa4690_src.m_array1);
        BSTArrayHeapAllocator_ctor(&DAT_145aa4690_src.m_allocator2);
        BSTArrayBase_ctor(&DAT_145aa4690_src.m_array2);
        BSTArrayHeapAllocator_ctor(&DAT_145aa4690_src.m_allocator3);
        BSTArrayBase_ctor(&DAT_145aa4690_src.m_array3);
        DAT_145aa4690_src.m_bRegistered = 0;
        atexit_f(&QInstance_10_destroy_instance);
    }

    uint32_t* result = (uint32_t*)&DAT_145aa4690_src;
    if (state == 0)
    {
        _mm_mfence();
        DAT_145aa4680 = 2;
    }
    return result;
}
}   // namespace f4m_140d52290

// @f4 0x140d52790
// BSTEventSource<BGSFootstepEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d527a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_5(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d527a0

// @f4 0x140d52940
// BSTEventSource<MainStatus::StageEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d52950 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d52950

// @f4 0x140d52af0
// BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140d52b00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_4(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d52b00

// @f4 0x140d52ce0
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d52cf0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d52cf0

// @f4 0x140d52d40
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d52d50 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d52d50

// @f4 0x140d52da0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d52db0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140d52db0

// @f4 0x140d52e20
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d52e30 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_2(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140d52e30

// @f4 0x140d52ea0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140d52eb0 {
struct PoolBlock_140d52eb0
{
    void* items[32];
    PoolBlock_140d52eb0* next;
};

struct BlockPool_140d52eb0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140d52eb0** tailLink;
    PoolBlock_140d52eb0* current;
    PoolBlock_140d52eb0* freeList;
    void** cursor;
    PoolBlock_140d52eb0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140d52eb0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_140d52eb0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140d52eb0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140d52eb0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140d52eb0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140d52eb0

// @f4 0x140d52f30
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140d52f40 {
// One 32-entry block of a ChunkedQueue140d52f40.
struct ChunkedQueueBlock140d52f40 {
    uint32_t items[32];
    ChunkedQueueBlock140d52f40* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator140d52f40 {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue140d52f40 {
    ChunkedQueueAllocator140d52f40 allocator;
    ChunkedQueueBlock140d52f40** tailLink;
    ChunkedQueueBlock140d52f40* writeBlock;
    ChunkedQueueBlock140d52f40* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock140d52f40* headBlock;
    uint32_t count;

    uint32_t* AddEntry_140d52f40();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue140d52f40::AddEntry_140d52f40()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock140d52f40* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock140d52f40*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock140d52f40)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_140d52f40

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

// @f4 0x140d53410
// `anonymous namespace'::VMInitThread::Start   main.cpp:1120
namespace f4m_140d53420 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// VMInitThread (anonymous namespace) vtable.  src: RTTI
extern const void* DAT_142d3bef0[];

struct InitThread
{
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* event;
};

void BSThread_ctor(InitThread* thread);
void BSThread_Initialize(InitThread* thread, uint32_t stackSize, const char* name);

extern InitThread* DAT_145aa4280;

// Creates the VM initialisation thread and starts it.
void VMInitThread_Start()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(InitThread), 0, false);
    InitThread* thread;
    if (memory)
    {
        thread = static_cast<InitThread*>(memory);
        BSThread_ctor(thread);
        thread->vtable = DAT_142d3bef0;
        thread->event = CreateEventA(0, 0, 0, 0);
    }
    else
    {
        thread = 0;
    }
    DAT_145aa4280 = thread;
    BSThread_Initialize(thread, 0x10000, "VMInitThread");
}
}   // namespace f4m_140d53420

// @f4 0x140d534d0
// PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSet   main.cpp:2071
namespace f4m_140d534e0 {
struct IdArray_140d534e0
{
    uint8_t pad00[0x40];
    uint32_t* data;         // 0x40
    uint8_t pad48[8];
    uint32_t size;          // 0x50
};

extern IdArray_140d534e0* DAT_1458cee98;

class PlayerSleepWaitMovementControllerAdapter
{
public:
    // src: RTTI (nested functor vtable)
    struct SwitchToLoadedSetControllerFunctor
    {
        virtual bool operator()(const uint32_t* id);
    };
};

void PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet(void* unused)
{
    IdArray_140d534e0* array = DAT_1458cee98;
    PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor functor;
    bool keepGoing = true;
    for (uint32_t i = 0; i < array->size && keepGoing; ++i)
    {
        uint32_t id = array->data[i];
        keepGoing = functor(&id);
    }
}
}   // namespace f4m_140d534e0

// @f4 0x140d53530
// PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSet   main.cpp:2078
namespace f4m_140d53540 {
extern const void* const DAT_142d3d3d8[];
extern void* DAT_1458cee98;

struct Functor_140d53540 {
    const void* const* vtable;   
};

void ProcessLists_ForEachMovementController(void* state, Functor_140d53540* functor);
void IMovementControllerNPCFunctor_dtor(Functor_140d53540* functor);

void PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSet(void* unused)
{
    Functor_140d53540 functor;
    functor.vtable = DAT_142d3d3d8;
    ProcessLists_ForEachMovementController(DAT_1458cee98, &functor);
    functor.vtable = DAT_142d3d3d8;
    IMovementControllerNPCFunctor_dtor(&functor);
}
}   // namespace f4m_140d53540

// @f4 0x140d53570
// `anonymous namespace'::InitGameDataThread::ThreadProc   main.cpp:1235
namespace f4m_140d53580 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Global_140d53580;
struct Manager_140d53580;
struct Queue_140d53580;

extern Global_140d53580 BSGraphics_gRenderer;
extern Manager_140d53580* DAT_1458cf080;

void BSGraphics_Renderer_SetContext(Global_140d53580* global, int value);
void Main_InitGameData_f();
void ArchiveManager_SetStartupFinished();
void TESDataHandler_SetMasterFileLargeBuffer(Manager_140d53580* manager, int value);
Queue_140d53580* BSTSingletonImplicit_QInstance();
void BSTEventSource_Notify(Queue_140d53580* queue, const uint32_t* value);

class InitGameDataThread_140d53580
{
public:
    uint32_t InitGameDataThread_ThreadProc();
    void BSThread_SetThreadProcessor(uint32_t value);

    char pad[0x50];
    void* doneEvent;        // 0x50
};

uint32_t InitGameDataThread_140d53580::InitGameDataThread_ThreadProc()
{
    BSGraphics_Renderer_SetContext(&BSGraphics_gRenderer, 0);
    BSThread_SetThreadProcessor(2);
    Main_InitGameData_f();
    ArchiveManager_SetStartupFinished();
    TESDataHandler_SetMasterFileLargeBuffer(DAT_1458cf080, -1);
    SetEvent(doneEvent);
    uint32_t message = 2;
    BSTEventSource_Notify(BSTSingletonImplicit_QInstance(), &message);
    return 0;
}
}   // namespace f4m_140d53580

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

// @f4 0x140d536b0
// BSTCommonMessageQueue<BSPackedTask>::TryPop   bstmessagequeue.h:160
namespace f4m_140d536c0 {
struct BSPackedTask
{
    char pTaskDataA[128];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool TryPop(T& aMessage);
    virtual bool PushInternal(const T& aMessage);
    virtual bool PopInternal(T& aMessage);

    unsigned int uiLock;    // 0x08
};

// src: PC_PDB_2019 0x140d536c0
template <>
bool BSTCommonMessageQueue<BSPackedTask>::TryPop(BSPackedTask& aMessage)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = PopInternal(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140d536c0

// @f4 0x140d53710
// BSTCommonMessageQueue<BSPackedTask>::TryPush   bstmessagequeue.h:142
namespace f4m_140d53720 {
struct BSPackedTask;

// BSTCommonMessageQueue<BSPackedTask>: try-lock wrapper around the queue's locked pop (slot 5).
struct MessageQueue_140d53720
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool DoTryPop(BSPackedTask& task);

    long lock;      // 0x08

    bool BSTCommonMessageQueue_TryPush(BSPackedTask& task);
};

bool MessageQueue_140d53720::BSTCommonMessageQueue_TryPush(BSPackedTask& task)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = DoTryPop(task);
        _mm_mfence();
        _InterlockedCompareExchange(&lock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140d53720

// @f4 0x140d53780
// BSTEventSource<BGSFootstepEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d53790 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53790

// @f4 0x140d53920
// BSTEventSource<MainStatus::StageEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d53930 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53930

// @f4 0x140d53ac0
// BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140d53ad0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53ad0

// @f4 0x140d53cb0
// `anonymous namespace'::VMInitThread::WaitEnd   main.cpp:1106
namespace f4m_140d53cc0 {
extern char* DAT_145aa4280;
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool VMInitThread_WaitEnd(char* arg0, uint32_t arg1)
{
    char* value1 = DAT_145aa4280;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x50));
        uint32_t value3 = arg1 | 0xffffffff;
        reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value2, value3, 0);
        char* value5 = DAT_145aa4280;
        if (value5 != 0) {
            char* value6 = *reinterpret_cast<char**>(value5);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value5))[0](value5, 1);
        }
        DAT_145aa4280 = 0;
    }
    return true;
}
}   // namespace f4m_140d53cc0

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

// @f4 0x140d53ea0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140d53eb0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140d53eb0

// @f4 0x142a9f210
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9f220 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a9f220

// @f4 0x142a9f240
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9f250 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9f250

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

// @f4 0x142a9f2a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9f2b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9f2b0

// @f4 0x142a9f2b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9f2c0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9f2c0

// @f4 0x142a9f2c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_142a9f2d0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9f2d0

// @f4 0x142a9f2d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_142a9f2e0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9f2e0

// @f4 0x142a9f2e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9f2f0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9f2f0

// @f4 0x142a9f2f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9f300 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a9f300

// @f4 0x142a9f300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a9f310 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a9f310

// @f4 0x142a9f310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_142a9f320 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142a9f320

// @f4 0x142a9f320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9f330 {
void destroy_MaxKeyValue_9();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_9()
{
    atexit_f(destroy_MaxKeyValue_9);
}
}   // namespace f4m_142a9f330

// @f4 0x142a9f330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_142a9f340 {
void destroy_MaxKeyValue_10();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_10()
{
    atexit_f(destroy_MaxKeyValue_10);
}
}   // namespace f4m_142a9f340

// @f4 0x142a9f340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9f350 {
void destroy_MaxKeyValue_11();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_11()
{
    atexit_f(destroy_MaxKeyValue_11);
}
}   // namespace f4m_142a9f350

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

// @f4 0x142a9f390
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9f3a0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a9f3a0

// @f4 0x142a9f3b0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9f3c0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a9f3c0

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

// @f4 0x142a9f3f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f400 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a9f400

// @f4 0x142a9f410
// `dynamic initializer for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f420 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a9f420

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

// @f4 0x142a9f5e0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a9f5f0 {
void BSAttachTechniques_destroy_AttachTechniqueM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a9f5f0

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

// @f4 0x142a9f650
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9f660 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9f660

// @f4 0x142a9f670
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9f680 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9f680

// @f4 0x142a9f690
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9f6a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9f6a0

// @f4 0x142a9f710
// `dynamic initializer for 'NiParticleSDMObject''   niparticle.h:25
namespace f4m_142a9f720 {
extern unsigned char NiParticleSDMObject_f[];
void NiParticleSDM_ctor(void*);

void init_NiParticleSDMObject()
{
    NiParticleSDM_ctor(NiParticleSDMObject_f);
}
}   // namespace f4m_142a9f720

// @f4 0x142aa03e0
// `dynamic initializer for 'bPauseOnAltTab''   main.cpp:1432
namespace f4m_142aa03f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bPauseOnAltTab_f;   // INISetting "bPauseOnAltTab:General"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bPauseOnAltTab();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPauseOnAltTab:General": registers it with the INISettingCollection.
// src: STRING "bPauseOnAltTab:General" (the key of the setting at bPauseOnAltTab_f)
void InitINISetting_bPauseOnAltTab_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&bPauseOnAltTab_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bPauseOnAltTab);
}
}   // namespace f4m_142aa03f0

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

// @f4 0x142aa0b10
// `anonymous namespace'::`dynamic initializer for 'dataHandlerPostBuildFileListSource''   main.cpp:991
namespace f4m_142aa0b20 {
struct FileListEventQueue
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

union FileListEventLock
{
    BSSpinLock fields;
    volatile uint64_t state;
};

struct FileListEventSource
{
    FileListEventLock lock;
    FileListEventQueue sinks;
    FileListEventQueue pendingRegistrations;
    FileListEventQueue pendingRemovals;
    uint8_t notifyDepth;
};

extern FileListEventSource DAT_145aa4300;
extern FileListEventSource* DAT_1458d32e8;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);
void destroy_dataHandlerPostBuildFileListSource();
void atexit_f(void (*destroy)());

// src: PC_PDB_2019 0x142aa0b20
void InitDataHandlerPostBuildFileListSource()
{
    FileListEventSource& source = DAT_145aa4300;
    source.lock.fields.lockCount = 0;
    source.lock.state;
    BSTArrayHeapAllocator_ctor(&source.sinks.allocator);
    BSTArrayBase_ctor(&source.sinks.array);
    BSTArrayHeapAllocator_ctor(&source.pendingRegistrations.allocator);
    BSTArrayBase_ctor(&source.pendingRegistrations.array);
    BSTArrayHeapAllocator_ctor(&source.pendingRemovals.allocator);
    BSTArrayBase_ctor(&source.pendingRemovals.array);
    DAT_1458d32e8 = &source;
    source.notifyDepth = 0;
    atexit_f(destroy_dataHandlerPostBuildFileListSource);
}
}   // namespace f4m_142aa0b20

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

// @f4 0x142aa0c20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa0c30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa0c30

// @f4 0x142aa1340
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa1350 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa1350

// @f4 0x142aa1360
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa1370 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa1370

// @f4 0x142aa1540
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa1550 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa1550

// @f4 0x142aa1560
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa1570 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa1570

// @f4 0x142aa1920
// `dynamic initializer for 'iFileLogging''   main.cpp:1642
namespace f4m_142aa1930 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting iFileLogging_f;   // INISetting "iFileLogging:MESSAGES"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_iFileLogging();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iFileLogging:MESSAGES": registers it with the INISettingCollection.
// src: STRING "iFileLogging:MESSAGES" (the key of the setting at iFileLogging_f)
void InitINISetting_iFileLogging_MESSAGES()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&iFileLogging_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_iFileLogging);
}
}   // namespace f4m_142aa1930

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

// @f4 0x142aa20d0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142aa20e0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142aa20e0

// @f4 0x142aa2100
// `dynamic initializer for 'sBasePathS''   main.cpp:1713
namespace f4m_142aa2110 {
struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Register(Setting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern SettingCollection* SettingT_pCollection_3;
extern Setting sBasePathS_f;

void SettingT_InitCollection();
void destroy_sBasePathS();
int atexit_f(void (*cleanup)());

int init_sBasePathS()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection_3->Register(&sBasePathS_f);
    *context = previous;
    return atexit_f(destroy_sBasePathS);
}
}   // namespace f4m_142aa2110

// @f4 0x142aa2280
// `anonymous namespace'::`dynamic initializer for 'sCellResourceIndexFileList''   main.cpp:1471
namespace f4m_142aa2290 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14378e778;   // INISetting "sCellResourceIndexFileList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sCellResourceIndexFileList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sCellResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sCellResourceIndexFileList:Archive" (the key of the setting at DAT_14378e778)
void InitINISetting_sCellResourceIndexFileList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e778);
    etMemContextS = uiSaved;
    atexit_f(destroy_sCellResourceIndexFileList);
}
}   // namespace f4m_142aa2290

// @f4 0x142aa24c0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142aa24d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142aa24d0

// @f4 0x142aa25b0
// `anonymous namespace'::`dynamic initializer for 'sGeometryPackageList''   main.cpp:1470
namespace f4m_142aa25c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14378e760;   // INISetting "sGeometryPackageList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sGeometryPackageList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sGeometryPackageList:Archive": registers it with the INISettingCollection.
// src: STRING "sGeometryPackageList:Archive" (the key of the setting at DAT_14378e760)
void InitINISetting_sGeometryPackageList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e760);
    etMemContextS = uiSaved;
    atexit_f(destroy_sGeometryPackageList);
}
}   // namespace f4m_142aa25c0

// @f4 0x142aa2730
// `anonymous namespace'::`dynamic initializer for 'sResourceArchive2List''   main.cpp:1456
namespace f4m_142aa2740 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14378e700;   // INISetting "sResourceArchive2List:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchive2List();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchive2List:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchive2List:Archive" (the key of the setting at DAT_14378e700)
void InitINISetting_sResourceArchive2List_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e700);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchive2List);
}
}   // namespace f4m_142aa2740

// @f4 0x142aa2790
// `anonymous namespace'::`dynamic initializer for 'sResourceArchiveList2''   main.cpp:1461
namespace f4m_142aa27a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14378e730;   // INISetting "sResourceArchiveList2:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchiveList2();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList2:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList2:Archive" (the key of the setting at DAT_14378e730)
void InitINISetting_sResourceArchiveList2_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e730);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchiveList2);
}
}   // namespace f4m_142aa27a0

// @f4 0x142aa27f0
// `anonymous namespace'::`dynamic initializer for 'sResourceArchiveList''   main.cpp:1455
namespace f4m_142aa2800 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14378e6e8;   // INISetting "sResourceArchiveList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchiveList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList:Archive" (the key of the setting at DAT_14378e6e8)
void InitINISetting_sResourceArchiveList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e6e8);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchiveList);
}
}   // namespace f4m_142aa2800

// @f4 0x142aa2850
// `anonymous namespace'::`dynamic initializer for 'sResourceArchiveMemoryCacheList''   main.cpp:1457
namespace f4m_142aa2860 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14378e718;   // INISetting "sResourceArchiveMemoryCacheList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchiveMemoryCacheList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveMemoryCacheList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveMemoryCacheList:Archive" (the key of the setting at DAT_14378e718)
void InitINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e718);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchiveMemoryCacheList);
}
}   // namespace f4m_142aa2860

// @f4 0x142aa28b0
// `dynamic initializer for 'sResourceArchiveRetainFileNameList''   main.cpp:1473
namespace f4m_142aa28c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveRetainFileNameList_f;   // INISetting "sResourceArchiveRetainFileNameList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchiveRetainFileNameList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveRetainFileNameList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveRetainFileNameList:Archive" (the key of the setting at sResourceArchiveRetainFileNameList_f)
void InitINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&sResourceArchiveRetainFileNameList_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchiveRetainFileNameList);
}
}   // namespace f4m_142aa28c0

// @f4 0x142aa2910
// `anonymous namespace'::`dynamic initializer for 'sResourceDataDirsFinal''   main.cpp:1466
namespace f4m_142aa2920 {
struct Registration;
struct Registry
{
    virtual void Reset();
    virtual void Register(Registration* registration);
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_pCollection;
extern Registration DAT_14378e748;

void SettingT_InitCollection_2();
void destroy_sResourceDataDirsFinal();
void atexit_f(void (*cleanup)());

void init_sResourceDataDirsFinal()
{
    
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Register(&DAT_14378e748);
    etMemContextS = previousContext;
    atexit_f(destroy_sResourceDataDirsFinal);
}
}   // namespace f4m_142aa2920

// @f4 0x142aa2970
// `anonymous namespace'::`dynamic initializer for 'sResourceIndexFileList''   main.cpp:1445
namespace f4m_142aa2980 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14378e6b8;   // INISetting "sResourceIndexFileList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceIndexFileList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceIndexFileList:Archive" (the key of the setting at DAT_14378e6b8)
void InitINISetting_sResourceIndexFileList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e6b8);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceIndexFileList);
}
}   // namespace f4m_142aa2980

// @f4 0x142aa29d0
// `anonymous namespace'::`dynamic initializer for 'sResourceStartUpArchiveList''   main.cpp:1451
namespace f4m_142aa29e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14378e6d0;   // INISetting "sResourceStartUpArchiveList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceStartUpArchiveList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceStartUpArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceStartUpArchiveList:Archive" (the key of the setting at DAT_14378e6d0)
void InitINISetting_sResourceStartUpArchiveList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e6d0);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceStartUpArchiveList);
}
}   // namespace f4m_142aa29e0

// @f4 0x142aa2a30
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142aa2a40 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142aa2a40

// @f4 0x142aa2c40
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142aa2c50 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142aa2c50

// @f4 0x142aa3090
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142aa30a0 {
struct FixedString
{
    const void* entry;
};

extern FixedString sUngroupedPropertyGroupNameC_f;

void BSFixedString_ctor_2(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

int BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(&sUngroupedPropertyGroupNameC_f, "");
    return atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142aa30a0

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

// @f4 0x142aa3320
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa3330 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145aa43d4;
extern float DAT_145aa43d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145aa43d4 = fBS2HkScaleSC_f;
	DAT_145aa43d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa3330

// @f4 0x142aa3350
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa3360 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145aa43c4;
extern float DAT_145aa43c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145aa43c4 = fHk2BSScaleSC;
	DAT_145aa43c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa3360

// @f4 0x142bd96a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd96b0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd96b0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd96b0

// @f4 0x142bd9700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd9710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd9710

// @f4 0x142bd9710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142bd9720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd9720

// @f4 0x142bd9720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bd9730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd9730

// @f4 0x142bd9730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142bd9740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd9740

// @f4 0x142bd9740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd9750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd9750

// @f4 0x142bd9750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd9760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd9760

// @f4 0x142bd9760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bd9770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bd9770

// @f4 0x142bd9770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142bd9780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bd9780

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

// @f4 0x142bd97f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bd9800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bd9800

// @f4 0x142bd9800
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''
namespace f4m_142bd9810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bd9810

// @f4 0x142bd9810
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''
namespace f4m_142bd9820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bd9820

// @f4 0x142bd9820
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd9830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bd9830

// @f4 0x142bd9830
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd9840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bd9840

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

// @f4 0x142bd99a0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bd99b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14378e480;
void BSTScatterTableBase_dtor_3(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor_3(&DAT_14378e480); }
}   // namespace f4m_142bd99b0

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

// @f4 0x142bda2d0
// `dynamic atexit destructor for 'bPauseOnAltTab''
namespace f4m_142bda2e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* bPauseOnAltTab_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "bPauseOnAltTab:General" (the key of the setting at bPauseOnAltTab_f)
void DestroyINISetting_bPauseOnAltTab_General()
{
	bPauseOnAltTab_f = DAT_142c4a930;
	SettingT_InitCollection_2();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bPauseOnAltTab_f));
	Setting_dtor(&bPauseOnAltTab_f);
}
}   // namespace f4m_142bda2e0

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

// @f4 0x142bda7b0
// `anonymous namespace'::`dynamic atexit destructor for 'dataHandlerPostBuildFileListSource''
namespace f4m_142bda7c0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_145aa4300[];
extern void* DAT_1458d32e8;
void BSTEventSource_dtor_6(void*);

void destroy_dataHandlerPostBuildFileListSource()
{
    DAT_1458d32e8 = 0;
    BSTEventSource_dtor_6(DAT_145aa4300);
}
}   // namespace f4m_142bda7c0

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

// @f4 0x142bda7e0
// `anonymous namespace'::`dynamic atexit destructor for 'fAudioRumblePowerAttackAdj''
namespace f4m_142bda7f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14378e5e0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "fAudioRumblePowerAttackAdj:audio" (the key of the setting at DAT_14378e5e0)
void DestroyINISetting_fAudioRumblePowerAttackAdj_audio()
{
	DAT_14378e5e0 = DAT_142c4a930;
	SettingT_InitCollection_2();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14378e5e0));
	Setting_dtor(&DAT_14378e5e0);
}
}   // namespace f4m_142bda7f0

// @f4 0x142bda860
// `dynamic atexit destructor for 'fHavokTauRatio''
namespace f4m_142bda870 {
class Setting;

void SettingT_InitCollection_4();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_4;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_4();
        SettingT_pCollection_4->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fHavokTauRatio".
extern SettingT<GameSettingCollection> fHavokTauRatio_f;

// Exit-time destructor of the game setting "fHavokTauRatio".  src: STRING "fHavokTauRatio" (the setting's key)
void DestroyGameSetting_fHavokTauRatio()
{
    fHavokTauRatio_f.~SettingT();
}
}   // namespace f4m_142bda870

// @f4 0x142bdabe0
// `dynamic atexit destructor for 'fMaxActorVegetationCollisionDistance''
namespace f4m_142bdabf0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fMaxActorVegetationCollisionDistance_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxActorVegetationCollisionDistance:General" (the key of the setting at fMaxActorVegetationCollisionDistance_f)
void DestroyINISetting_fMaxActorVegetationCollisionDistance_General()
{
	fMaxActorVegetationCollisionDistance_f = DAT_142c4a930;
	SettingT_InitCollection_2();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxActorVegetationCollisionDistance_f));
	Setting_dtor(&fMaxActorVegetationCollisionDistance_f);
}
}   // namespace f4m_142bdabf0

// @f4 0x142bdaf60
// `dynamic atexit destructor for 'iFileLogging''
namespace f4m_142bdaf70 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iFileLogging:MESSAGES".
extern SettingT<INISettingCollection> iFileLogging_f;

// Exit-time destructor of the INI setting "iFileLogging:MESSAGES".  src: STRING "iFileLogging:MESSAGES" (the setting's key)
void DestroyINISetting_iFileLogging_MESSAGES()
{
    iFileLogging_f.~SettingT();
}
}   // namespace f4m_142bdaf70

// @f4 0x142bdb1e0
// `BSTSingletonImplicit<`anonymous namespace'::StageEventSource>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bdb1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa4690;
void BSTEventSource_dtor_5(void *object);

void QInstance_10_destroy_instance_2() { BSTEventSource_dtor_5(&DAT_145aa4690); }
}   // namespace f4m_142bdb1f0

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

// @f4 0x142bdb500
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bdb510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bdb510

// @f4 0x142bdb510
// `dynamic atexit destructor for 'sBasePathS''
namespace f4m_142bdb520 {
class Setting;

// src: RTTI (RegSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class RegSettingCollection
{
public:
	virtual ~RegSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern RegSettingCollection* SettingT_pCollection_3;
extern void* sBasePathS_f;
extern unsigned char DAT_142d3d260[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sBasePath" (the key of the setting at sBasePathS_f)
void DestroyRegSetting_sBasePath()
{
	sBasePathS_f = DAT_142d3d260;
	SettingT_InitCollection();
	SettingT_pCollection_3->Remove(reinterpret_cast<Setting*>(&sBasePathS_f));
	Setting_dtor(&sBasePathS_f);
}
}   // namespace f4m_142bdb520

// @f4 0x142bdb610
// `anonymous namespace'::`dynamic atexit destructor for 'sCellResourceIndexFileList''
namespace f4m_142bdb620 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sCellResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> DAT_14378e778;

// Exit-time destructor of the INI setting "sCellResourceIndexFileList:Archive".  src: STRING "sCellResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sCellResourceIndexFileList_Archive()
{
    DAT_14378e778.~SettingT();
}
}   // namespace f4m_142bdb620

// @f4 0x142bdb790
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bdb7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bdb7a0

// @f4 0x142bdb820
// `anonymous namespace'::`dynamic atexit destructor for 'sGeometryPackageList''
namespace f4m_142bdb830 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sGeometryPackageList:Archive".
extern SettingT<INISettingCollection> DAT_14378e760;

// Exit-time destructor of the INI setting "sGeometryPackageList:Archive".  src: STRING "sGeometryPackageList:Archive" (the setting's key)
void DestroyINISetting_sGeometryPackageList_Archive()
{
    DAT_14378e760.~SettingT();
}
}   // namespace f4m_142bdb830

// @f4 0x142bdb920
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceArchive2List''
namespace f4m_142bdb930 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchive2List:Archive".
extern SettingT<INISettingCollection> DAT_14378e700;

// Exit-time destructor of the INI setting "sResourceArchive2List:Archive".  src: STRING "sResourceArchive2List:Archive" (the setting's key)
void DestroyINISetting_sResourceArchive2List_Archive()
{
    DAT_14378e700.~SettingT();
}
}   // namespace f4m_142bdb930

// @f4 0x142bdb960
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceArchiveList2''
namespace f4m_142bdb970 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveList2:Archive".
extern SettingT<INISettingCollection> DAT_14378e730;

// Exit-time destructor of the INI setting "sResourceArchiveList2:Archive".  src: STRING "sResourceArchiveList2:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList2_Archive()
{
    DAT_14378e730.~SettingT();
}
}   // namespace f4m_142bdb970

// @f4 0x142bdb9a0
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceArchiveList''
namespace f4m_142bdb9b0 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6e8;

// Exit-time destructor of the INI setting "sResourceArchiveList:Archive".  src: STRING "sResourceArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList_Archive()
{
    DAT_14378e6e8.~SettingT();
}
}   // namespace f4m_142bdb9b0

// @f4 0x142bdb9e0
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceArchiveMemoryCacheList''
namespace f4m_142bdb9f0 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveMemoryCacheList:Archive".
extern SettingT<INISettingCollection> DAT_14378e718;

// Exit-time destructor of the INI setting "sResourceArchiveMemoryCacheList:Archive".  src: STRING "sResourceArchiveMemoryCacheList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    DAT_14378e718.~SettingT();
}
}   // namespace f4m_142bdb9f0

// @f4 0x142bdba20
// `dynamic atexit destructor for 'sResourceArchiveRetainFileNameList''
namespace f4m_142bdba30 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveRetainFileNameList:Archive".
extern SettingT<INISettingCollection> sResourceArchiveRetainFileNameList_f;

// Exit-time destructor of the INI setting "sResourceArchiveRetainFileNameList:Archive".  src: STRING "sResourceArchiveRetainFileNameList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    sResourceArchiveRetainFileNameList_f.~SettingT();
}
}   // namespace f4m_142bdba30

// @f4 0x142bdba60
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceDataDirsFinal''
namespace f4m_142bdba70 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceDataDirsFinal:Archive".
extern SettingT<INISettingCollection> DAT_14378e748;

// Exit-time destructor of the INI setting "sResourceDataDirsFinal:Archive".  src: STRING "sResourceDataDirsFinal:Archive" (the setting's key)
void DestroyINISetting_sResourceDataDirsFinal_Archive()
{
    DAT_14378e748.~SettingT();
}
}   // namespace f4m_142bdba70

// @f4 0x142bdbaa0
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceIndexFileList''
namespace f4m_142bdbab0 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6b8;

// Exit-time destructor of the INI setting "sResourceIndexFileList:Archive".  src: STRING "sResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sResourceIndexFileList_Archive()
{
    DAT_14378e6b8.~SettingT();
}
}   // namespace f4m_142bdbab0

// @f4 0x142bdbae0
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceStartUpArchiveList''
namespace f4m_142bdbaf0 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceStartUpArchiveList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6d0;

// Exit-time destructor of the INI setting "sResourceStartUpArchiveList:Archive".  src: STRING "sResourceStartUpArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceStartUpArchiveList_Archive()
{
    DAT_14378e6d0.~SettingT();
}
}   // namespace f4m_142bdbaf0

// @f4 0x142bdbb20
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bdbb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bdbb30

// @f4 0x142bdbc70
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bdbc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bdbc80

// @f4 0x142bdbf40
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bdbf50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC_2() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bdbf50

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
