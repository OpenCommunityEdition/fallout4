#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <stdlib.h>

// @f4 0x140d35c00
// Main::Main   main.cpp:3197
namespace f4m_140d35c10 {
// src: PC_PDB_2019 0x140d35c10

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct PositionPlayerEvent;
struct BGSFootstepEvent;
struct Actor;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ScrapHeap {
public:
    ScrapHeap(size_t auiMaxSize, size_t auiPageSize);
    virtual ~ScrapHeap();
    static uint32_t QMaxMemory();

    char pad08[0x88];
};

struct BSPackedTask {
    char data[0x80];
};

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    BSTCommonMessageQueue() : uiLock(0) {}

    uint32_t uiLock;
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T> {
public:
    struct Node;

    BSTCommonScrapHeapMessageQueue(ScrapHeap* apHeap) : pHeap(apHeap), pHead(0), ppTail(&pHead) {}
    virtual ~BSTCommonScrapHeapMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    ScrapHeap* pHeap;
    Node* pHead;
    Node** ppTail;
};

class BSPackedTaskQueue {
public:
    typedef void (*UnpackFunc)(const BSPackedTask&);

    BSPackedTaskQueue(ScrapHeap* apHeap, UnpackFunc apUnpackFunc) : kQueue(apHeap), pUnpackFunc(apUnpackFunc) {}

    BSTCommonScrapHeapMessageQueue<BSPackedTask> kQueue;
    UnpackFunc pUnpackFunc;
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    static void Instantiate(BSPackedTaskQueue& arQueue, BSPackedTaskQueue& arSecondaryQueue);
};

namespace DrawWorld {
    void Init();
}

namespace BSMusicManager {
    void InitSDM();
}

namespace BGSAudioMonitors {
    void InitSDM();
}

namespace RadioManager {
    void InitSDM();
}

void SetThreadName(unsigned long auiThreadID, const char* const apName);

class TESPageCache;

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent> {
public:
    BGSImpactManager();
    virtual int ProcessEvent(const BGSFootstepEvent& arEvent, void* apSource);
};

class BGSFootstepManager {
public:
    BGSFootstepManager();
    virtual ~BGSFootstepManager();

    BSTEventSource<BGSFootstepEvent> FootstepEventSource;
};

extern BGSFootstepManager* DAT_145aa4718;
extern BGSImpactManager* DAT_1459da120;
extern char DAT_145ab39e0[];
extern char DAT_145ac60a0[];

struct BSSaveDataSystemUtilityImage {
    BSSaveDataSystemUtilityImage() : pData(0), uiSize(0), pTexture(0) {}

    void* pData;
    uint32_t uiSize;
    void* pTexture;
};

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    Main(HWND__* ahWnd, HINSTANCE__* ahInstance);
    virtual ~Main();
    virtual int ProcessEvent(const PositionPlayerEvent& arEvent, void* apSource);

    void Main_AudioInit();

    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    uint32_t uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    uint32_t iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache* pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

Main::Main(HWND__* ahWnd, HINSTANCE__* ahInstance)
    : PackedTaskHeap(ScrapHeap::QMaxMemory(), 0x10000),
      TaskQueue(&PackedTaskHeap, TaskQueueInterface::TaskUnpackFunc),
      SecondaryPackedTaskHeap(ScrapHeap::QMaxMemory(), 0x10000),
      SecondaryTaskQueue(&SecondaryPackedTaskHeap, TaskQueueInterface::TaskUnpackFunc),
      pPageCache(0),
      bInMenuMode(false),
      bInDialog(false),
      bRenderingMenuBG(false),
      bSignOutPending(false)
{
    uiLocalMapRenderDelay = 0;
    bQuitGame = false;
    bResetGame = false;
    bFullReset = false;
    bGameActive = false;
    bOnIdle = false;
    bReloadContent = false;
    bFreezeTime = false;
    bFreezeNextFrame = false;
    DrawWorld::Init();
    TaskQueueInterface::Instantiate(TaskQueue, SecondaryTaskQueue);
    iThreadID = GetCurrentThreadId();
    hWnd = ahWnd;
    hInstance = ahInstance;
    SetThreadName(iThreadID, "Main");
    {
        MemoryContextScope context(0x2f);
        if (!DAT_145aa4718)
            DAT_145aa4718 = new (DAT_145ab39e0) BGSFootstepManager;
        if (!DAT_1459da120)
            DAT_1459da120 = new (DAT_145ac60a0) BGSImpactManager;
        DAT_145aa4718->FootstepEventSource.RegisterSink(DAT_1459da120);
    }
    {
        MemoryContextScope context(0x2e);
        Main_AudioInit();
        BSMusicManager::InitSDM();
        BGSAudioMonitors::InitSDM();
        RadioManager::InitSDM();
    }
}
}   // namespace f4m_140d35c10

// @f4 0x140d35e50
// Main::~Main   main.cpp:3272
namespace f4m_140d35e60 {
// src: PC_PDB_2019 0x140d35e60

void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        if (this->data) {
            Deallocate();
            size = 0;
        }
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* pObject;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

struct PositionPlayerEvent;
struct BGSFootstepEvent;
struct Actor;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ScrapHeap {
public:
    virtual ~ScrapHeap();

    char pad08[0x88];
};

struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(*this)); }

    char data[0x80];
};

template <class T>
class BSTCommonScrapHeapMessageQueue {
public:
    virtual ~BSTCommonScrapHeapMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    char pad08[0x28];
};

class BSPackedTaskQueue {
public:
    ~BSPackedTaskQueue() {
        BSPackedTask task;
        while (kQueue.TryPop(task)) {
        }
    }

    BSTCommonScrapHeapMessageQueue<BSPackedTask> kQueue;
};

class TESPageCache {
public:
    ~TESPageCache();
    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent> {
public:
    virtual ~BGSImpactManager();
};

class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();

    BSTEventSource<BGSFootstepEvent> FootstepEventSource;
};

extern BGSFootstepManager* DAT_145aa4718;
extern BGSImpactManager* DAT_1459da120;
extern void* Main_pLandLOD;
extern void* Main_pObjectLOD;
extern void* Main_pWaterLOD;
extern NiPointer<NiRefObject> Main_spWorldRoot;
extern NiPointer<NiRefObject> Main_spSkyRoot;
extern NiPointer<NiRefObject> Main_spWeatherRoot;
extern NiPointer<NiRefObject> Main_spFog;

class ArchiveManager {
public:
    static void CloseAll();
};

namespace BGSAnimSoundStateManager {
    void KillSDM();
}

class TaskQueueInterface {
public:
    static void Shutdown();
};

namespace DrawWorld {
    void Shutdown();
}

struct BSSaveDataSystemUtilityImage {
    char pad00[0x18];
};

struct HWND__;
struct HINSTANCE__;

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~Main();
    virtual int ProcessEvent(const PositionPlayerEvent& arEvent, void* apSource);

    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    uint32_t uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    uint32_t iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache* pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

Main::~Main()
{
    ArchiveManager::CloseAll();
    Main_pLandLOD = 0;
    Main_pObjectLOD = 0;
    Main_pWaterLOD = 0;
    DAT_145aa4718->FootstepEventSource.UnregisterSink(DAT_1459da120);
    if (DAT_145aa4718) {
        DAT_145aa4718->~BGSFootstepManager();
        DAT_145aa4718 = 0;
    }
    if (DAT_1459da120) {
        DAT_1459da120->~BGSImpactManager();
        DAT_1459da120 = 0;
    }
    BGSAnimSoundStateManager::KillSDM();
    Main_spWorldRoot = 0;
    Main_spSkyRoot = 0;
    Main_spWeatherRoot = 0;
    Main_spFog = 0;
    TaskQueueInterface::Shutdown();
    DrawWorld::Shutdown();
    delete pPageCache;
}
}   // namespace f4m_140d35e60

// @f4 0x140d37820
// Main::Main_AudioInit   main.cpp:3319
namespace f4m_140d37830 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char *apString);
    ~BSFixedString();
    BSFixedString &operator=(BSFixedString &&aRhs);

    void *pData;
};

extern void BSAudioCallbacks_DoNothingPostProcessFunc();
extern void TESAudio_AudioThreadPostProc();
extern void BGSAudio_ResolveSoundID();
extern void BGSAudio_ResolveSoundName();

struct BSAudioCallbacks
{
    void (*pGetSoundByID)();
    void (*pGetSoundByName)();
    void (*pPostProcess)();
    BSAudioCallbacks() : pGetSoundByID(0), pGetSoundByName(0), pPostProcess(BSAudioCallbacks_DoNothingPostProcessFunc) {}
};

extern const float DAT_142c48d60;

struct BSAudioInit
{
    BSAudioCallbacks Callbacks;
    BSFixedString SystemName;
    BSFixedString MissingAssetSoundFile;
    void *pUserData;
    unsigned int uiAudioCacheSize;
    unsigned int uiMaxAudioCacheSize;
    unsigned int uiMaxSizeForCachedSound;
    unsigned int uiAudioHWThread;
    unsigned int uiStreamingThreshold;
    float fMasterVolume;
    bool bUseNullImpl;
    bool bDisableAudioCache;
    bool bAsyncLoads;
    BSAudioInit()
        : pUserData(0), uiAudioCacheSize(0), uiMaxAudioCacheSize(0), uiMaxSizeForCachedSound(0),
          uiAudioHWThread(0), uiStreamingThreshold(0xffffffff), fMasterVolume(DAT_142c48d60),
          bUseNullImpl(false), bDisableAudioCache(false), bAsyncLoads(false) {}
};

class BSAudioManager
{
public:
    static void InitSDM();
    void Initialize(BSAudioInit &arAudioInitializer);
    void SetMasterVolume(float afNewVol);
    unsigned char pad[0x214];
    unsigned char ucMaxSounds;
};
extern BSAudioManager &BSAudioManager_QInstance();   // BSAudioManager::QPlatformInstance

namespace LipSynchAnimDB {
class LipAudioInterface;
LipAudioInterface *QLipAudioInterface();
}

namespace TESAudio {
SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting();
}

extern SettingT<INISettingCollection> sAudioAPI;
extern SettingT<INISettingCollection> bEnableAudio;
extern SettingT<INISettingCollection> bEnableFileStreamer;
extern SettingT<INISettingCollection> bEnableAsyncLoads;
extern SettingT<INISettingCollection> uMaxSizeForCachedSound;
extern SettingT<INISettingCollection> fDefaultMasterVolume;
extern SettingT<INISettingCollection> uiAudioHWThread;
extern SettingT<INISettingCollection> uiInitialCacheSize;
extern SettingT<INISettingCollection> uiMaxAudioCacheSize;
extern SettingT<INISettingCollection> sMissingAssetSoundFile;
extern SettingT<INISettingCollection> uStreamingThreshold;
extern SettingT<INISettingCollection> hAsyncReadPriorityThreshold;

class Main
{
public:
    void Main_AudioInit();
};

// src: PC_PDB_2019 0x140d37830
void Main::Main_AudioInit()
{
    BSAudioInit audioInit;
    audioInit.SystemName = BSFixedString(sAudioAPI.uValue.str);
    audioInit.bAsyncLoads = bEnableAsyncLoads.uValue.b;
    audioInit.uiAudioCacheSize = uiInitialCacheSize.uValue.u;
    audioInit.uiMaxAudioCacheSize = uiMaxAudioCacheSize.uValue.u;
    audioInit.uiAudioHWThread = uiAudioHWThread.uValue.u;
    audioInit.uiMaxSizeForCachedSound = uMaxSizeForCachedSound.uValue.u;
    audioInit.uiStreamingThreshold = uStreamingThreshold.uValue.u;
    audioInit.fMasterVolume = fDefaultMasterVolume.uValue.f;
    audioInit.bUseNullImpl = !bEnableAudio.uValue.b;
    audioInit.bDisableAudioCache = !bEnableFileStreamer.uValue.b;
    audioInit.MissingAssetSoundFile = BSFixedString(sMissingAssetSoundFile.uValue.str);
    audioInit.pUserData = LipSynchAnimDB::QLipAudioInterface();
    audioInit.Callbacks.pGetSoundByID = BGSAudio_ResolveSoundID;
    audioInit.Callbacks.pGetSoundByName = BGSAudio_ResolveSoundName;
    audioInit.Callbacks.pPostProcess = TESAudio_AudioThreadPostProc;
    BSAudioManager::InitSDM();
    BSAudioManager_QInstance().Initialize(audioInit);
    unsigned char ucMaxSounds = hAsyncReadPriorityThreshold.uValue.h < 0xff ? hAsyncReadPriorityThreshold.uValue.h : 0xff;
    BSAudioManager_QInstance().ucMaxSounds = ucMaxSounds;
    float fMasterVolume = TESAudio::QMasterAudioVolumeSetting().uValue.f;
    BSAudioManager_QInstance().SetMasterVolume(fMasterVolume);
}
}   // namespace f4m_140d37830

// @f4 0x140d37da0
// Main::InitSceneGraph   main.cpp:3540
namespace f4m_140d37db0 {
// Builds the world scene graph at start-up: the world root, the shadow scene
// node, the sky and weather nodes, and the LOD root nodes.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = old; }
    uint32_t old;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);

static inline void* HeapAllocate(size_t size, uint32_t alignment, bool aligned)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, aligned);
}

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

struct Flags64 { void Set(uint64_t m) { bits |= m; } uint64_t bits; };
struct SceneObj
{
    void NiObjectNET_SetName(const BSFixedString& name);
    void SetName(const char* name) { NiObjectNET_SetName(BSFixedString(name)); }
    void SetFadeNode() { flags.Set(0x800); fade = 1.0f; }
    void SetNoCull() { flags.Set(0x2000); }
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            ((void (*)(SceneObj*))vtbl[1])(this);
    }
    void AttachChild(SceneObj* child, bool first) { ((void (*)(SceneObj*, SceneObj*, bool))vtbl[58])(this, child, first); }
    void SetAt(int index, SceneObj* child) { ((void (*)(SceneObj*, int, SceneObj*))vtbl[65])(this, index, child); }
    SceneObj* GetAt(uint16_t index) { return count <= index ? 0 : children[index]; }

    void**     vtbl;             // +0x00
    long       refCount;         // +0x08
    uint8_t    unk0c[0x1c];
    uint16_t   flags28;          // +0x28
    uint8_t    unk2a[0x36];
    float      translate[3];     // +0x60
    uint8_t    unk6c[0x50];
    float      fade;             // +0xbc
    uint8_t    unkc0[0x48];
    Flags64    flags;            // +0x108
    uint8_t    unk110[0x10];
    uint8_t    unk120[8];        // +0x120
    SceneObj** children;         // +0x128
    uint16_t   capacity;         // +0x130
    uint16_t   count;            // +0x132
    uint8_t    unk134[0xc];
    SceneObj*  camera;           // +0x140
    uint32_t   unk148;           // +0x148
    uint8_t    unk14c[0x38];
    uint32_t   viewport[4];      // +0x184
    uint8_t    unk194[0x90];
    uint8_t    unk224;           // +0x224
};

struct ObjPtr
{
    SceneObj* operator->() const { return ptr; }
    operator SceneObj*() const { return ptr; }
    void Set(SceneObj* obj)
    {
        if (ptr != obj)
        {
            SceneObj* old = ptr;
            if (obj)
                obj->IncRef();
            ptr = obj;
            if (old)
                old->DecRef();
        }
    }
    SceneObj* ptr;
};

struct UpdateData
{
    UpdateData() : time(0.0f), unk08(0), unk10(0), flags(0) {}
    float    time;
    void*    unk08;
    void*    unk10;
    uint32_t flags;
};

extern ObjPtr Main_spWorldRoot;
extern ObjPtr BSShaderManager_spMainCamera;
extern ObjPtr Main_spFog;
extern ObjPtr Main_spSkyRoot;
extern ObjPtr Main_spWeatherRoot;
extern ObjPtr BGSTerrainManager_spWaterNode;
extern ObjPtr BGSTerrainManager_spTreeNode;
extern ObjPtr BSParticleSystemManager_spInstance;
extern SceneObj* Main_pLandLOD;
extern SceneObj* Main_pWaterLOD;
extern SceneObj* Main_pObjectLOD;
extern uint32_t BSShaderManager_kFramebufferViewport;
extern uint32_t DAT_1438c50fc;
extern uint32_t DAT_1438c5100;
extern uint32_t DAT_1438c5104;
extern float DAT_14378ec48;
extern float BSShaderManager_fLODLandDrop;

SceneObj* SceneGraph_ctor(void* mem, const char* name, int a, int b);
SceneObj* ShadowSceneNode_ctor(void* mem, int a, int b);
SceneObj* BSFogProperty_ctor(void* mem);
SceneObj* BSMultiBoundNode_ctor(void* mem);
SceneObj* NiNode_ctor(void* mem, int count);
SceneObj* BSClearZNode_ctor(void* mem);
SceneObj* BSParticleSystemManager_ctor(void* mem);
void NiTArray_SetSize(void* a, int b);
void BSShaderManager_Initialize();
void BSShaderManager_SetShadowSceneNode(int index, SceneObj* node);
void DrawWorld_InitShadowSceneNode(SceneObj* node);
void BSFogProperty_SetDepth(SceneObj* node, float a);
void BSShaderManager_SetFogProperty(int index, SceneObj* node);
void Main_CreateMenuRootNode();
void Main_CreateMenuRootNode3D();
void NiAVObject_Update(SceneObj* node, UpdateData* data);

void Main_InitSceneGraph(void* owner, void* arg)
{
    ContextScope scope(0x68);

    void* mem = HeapAllocate(0x170, 0x10, true);
    SceneObj* world = mem ? SceneGraph_ctor(mem, "World", 0, 0) : 0;
    Main_spWorldRoot.Set(world);

    mem = HeapAllocate(0x330, 0x10, true);
    SceneObj* shadow = mem ? ShadowSceneNode_ctor(mem, 0x100, 4) : 0;
    NiTArray_SetSize(shadow->unk120, 0xb);
    BSShaderManager_Initialize();
    SceneObj* camera = Main_spWorldRoot->camera;
    camera->viewport[0] = BSShaderManager_kFramebufferViewport;
    camera->viewport[1] = DAT_1438c50fc;
    camera->viewport[2] = DAT_1438c5100;
    camera->viewport[3] = DAT_1438c5104;
    shadow->unk224 = 0;
    BSShaderManager_SetShadowSceneNode(0, shadow);
    BSShaderManager_SetShadowSceneNode(0, shadow);
    DrawWorld_InitShadowSceneNode(shadow);
    BSShaderManager_spMainCamera.Set(Main_spWorldRoot->camera);
    Main_spWorldRoot->AttachChild(shadow, true);

    mem = HeapAllocate(0x88, 0, false);
    Main_spFog.Set(mem ? BSFogProperty_ctor(mem) : 0);
    Main_spFog->flags28 |= 1;
    BSFogProperty_SetDepth(Main_spFog, 1.0f);
    BSShaderManager_SetFogProperty(0, Main_spFog);

    mem = HeapAllocate(0x150, 0x10, true);
    Main_spSkyRoot.Set(mem ? BSMultiBoundNode_ctor(mem) : 0);
    Main_spSkyRoot->unk148 = 1;
    Main_spSkyRoot->SetNoCull();
    Main_spSkyRoot->NiObjectNET_SetName(BSFixedString("Sky"));
    shadow->SetAt(0, Main_spSkyRoot);

    mem = HeapAllocate(0x140, 0x10, true);
    Main_spWeatherRoot.Set(mem ? NiNode_ctor(mem, 0) : 0);
    Main_spWeatherRoot->SetFadeNode();
    Main_spWeatherRoot->SetNoCull();
    Main_spWeatherRoot->NiObjectNET_SetName(BSFixedString("Weather"));
    shadow->SetAt(1, Main_spWeatherRoot);

    Main_CreateMenuRootNode();
    Main_CreateMenuRootNode3D();

    mem = HeapAllocate(0x150, 0x10, true);
    Main_pLandLOD = mem ? BSClearZNode_ctor(mem) : 0;
    Main_pLandLOD->NiObjectNET_SetName(BSFixedString("LODRoot"));
    shadow->SetAt(2, Main_pLandLOD);

    mem = HeapAllocate(0x140, 0x10, true);
    SceneObj* landLOD = mem ? NiNode_ctor(mem, 0) : 0;
    landLOD->SetFadeNode();
    landLOD->SetNoCull();
    landLOD->NiObjectNET_SetName(BSFixedString("LandAndObjectLOD"));
    Main_pLandLOD->AttachChild(landLOD, true);

    BSShaderManager_fLODLandDrop = DAT_14378ec48;

    mem = HeapAllocate(0x140, 0x10, true);
    Main_pWaterLOD = mem ? NiNode_ctor(mem, 0) : 0;
    Main_pWaterLOD->SetFadeNode();
    Main_pWaterLOD->SetNoCull();
    Main_pWaterLOD->NiObjectNET_SetName(BSFixedString("WaterLOD"));
    Main_pLandLOD->AttachChild(Main_pWaterLOD, true);
    BGSTerrainManager_spWaterNode.Set(Main_pWaterLOD);

    mem = HeapAllocate(0x140, 0x10, true);
    SceneObj* trees = mem ? NiNode_ctor(mem, 0) : 0;
    trees->SetFadeNode();
    trees->SetNoCull();
    trees->NiObjectNET_SetName(BSFixedString("LOD Trees"));
    landLOD->AttachChild(trees, true);
    BGSTerrainManager_spTreeNode.Set(trees);

    mem = HeapAllocate(0x140, 0x10, true);
    Main_pObjectLOD = mem ? NiNode_ctor(mem, 0) : 0;
    Main_pObjectLOD->SetFadeNode();
    Main_pObjectLOD->SetNoCull();
    Main_pObjectLOD->NiObjectNET_SetName(BSFixedString("ObjectLODRoot"));
    shadow->SetAt(3, Main_pObjectLOD);

    mem = HeapAllocate(0x160, 0x10, true);
    SceneObj* extra = mem ? BSParticleSystemManager_ctor(mem) : 0;
    extra->SetFadeNode();
    BSParticleSystemManager_spInstance.Set(extra);
    shadow->SetAt(5, extra);

    SceneObj* first = Main_spWorldRoot->GetAt(0);
    first->translate[0] = 0.0f;
    first->translate[1] = 0.0f;
    first->translate[2] = 128.0f;

    UpdateData data;
    NiAVObject_Update(Main_spWorldRoot, &data);
}
}   // namespace f4m_140d37db0

// @f4 0x140d39a50
// Main::OnIdle_MultiBoundCulling   main.cpp:4653
namespace f4m_140d39a60 {
class NiFrustum {
public:
    float left;
};

class NiCamera {
public:
    uint64_t fields00[44];
    NiFrustum frustum;
};

class NiCullingProcess {
public:
    uint64_t fields00[3];
    NiCamera* pCamera;

    void SetFrustum(const NiFrustum& frustum);
};

class BSCullingProcess : public NiCullingProcess {
};

class TES {
public:
    void ResetAllMultiBoundNodes(BSCullingProcess* apCuller, bool abResetVisible, bool abResetFrustum);
    void UpdateMultiBoundVisibility(BSCullingProcess* apCuller);
};

class ShadowSceneNode {
public:
    void UpdateOcclusionPlaneVisibility(NiCamera* apCamera);
};

struct SceneGraphRoot {
    uint64_t fields00[40];
    NiCamera* pCamera;
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern SceneGraphRoot* Main_spWorldRoot;
    extern TES* tes_f;
    extern bool Main_bGameSystemsShouldUpdate;
    extern ShadowSceneNode* BSShaderManager_St;
    extern bool BSCompoundFrustum_bAllocateFromCache;
    BSCullingProcess* DrawWorld_QGeometryListCullingProcess();
}

class Main {
public:
    void OnIdle_MultiBoundCulling();
};

struct ScopedContextGuard {
    uint32_t oldContext;
    ScopedContextGuard(uint32_t newContext) : oldContext(etMemContextS) {
        etMemContextS = newContext;
    }
    ~ScopedContextGuard() {
        etMemContextS = oldContext;
    }
};

// src: PC_PDB_2019 0x140d39a60
void Main::OnIdle_MultiBoundCulling() {
    ScopedContextGuard guard(30);
    NiCamera* camera = Main_spWorldRoot->pCamera;
    BSCullingProcess* culler = DrawWorld_QGeometryListCullingProcess();
    tes_f->ResetAllMultiBoundNodes(culler, true, true);
    if (Main_bGameSystemsShouldUpdate) {
        BSShaderManager_St->UpdateOcclusionPlaneVisibility(camera);
        culler->pCamera = camera;
        culler->SetFrustum(camera->frustum);
        BSCompoundFrustum_bAllocateFromCache = true;
        tes_f->UpdateMultiBoundVisibility(culler);
        BSCompoundFrustum_bAllocateFromCache = false;
    }
}
}   // namespace f4m_140d39a60

// @f4 0x140d3a590
// Main::OnIdle_UpdateVegetationCollisions   main.cpp:6128
namespace f4m_140d3a5a0 {
class HandleManager;
class TESBoundObject;
class TESObjectREFR;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void Release() {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->Release();
    }
    void Set(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old)
                old->Release();
        }
    }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
    BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xd0 - 0x30];
    float fPosX;
    float fPosY;
    char padd8[0xe0 - 0xd8];
    TESBoundObject *pBaseObject;
    bool GetInterior() const;
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class Actor : public TESObjectREFR {
public:
    ActorHandle GetActorHandle();
    bool IsRunning() const;
};

class TESBoundObject {
public:
    float GetBoundSize() const;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor &arActor);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle, NiPointer<T> &out) {
        if (handle.value) {
            unsigned index = handle.value & 0x1fffff;
            unsigned age = handle.value & 0x3e00000;
            HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
            out.Set(static_cast<T *>(entry.object));
            if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
                out.Set(0);
                handle.value = 0;
            }
        } else
            out.Set(0);
        return out.ptr != 0;
    }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

struct BSTObjectArenaScrapAllocBase {
    void *allocator;
    BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned auiSize) const;
};

template <class T>
struct ArenaPage {
    T entries[32];
    ArenaPage *next;
};

struct VisibleActorEntry {
    float fDistance;
    ActorHandle hActor;
};

template <class T>
struct ActorArena : BSTObjectArenaScrapAlloc {
    typedef ArenaPage<T> Page;
    Page *head;
    Page **tailLink;
    Page *tail;
    Page *spare;
    T *write;
    T *read;
    unsigned count;
    struct Iterator {
        T *entry;
        Page *block;
        Iterator(T *p, Page *b) : entry(p), block(b) {}
        Iterator(const Iterator &other) : entry(other.entry), block(other.block) {}
        void advance() {
            if (++entry >= block->entries + 32) {
                block = block->next;
                if (block)
                    entry = block->entries;
            }
        }
    };
    __forceinline ActorArena() : head(0), tailLink(&head), tail(0), spare(0), write(0), read(0), count(0) {}
    __forceinline void Push(const T &value) {
        if (!tail || write == tail->entries + 32) {
            Page *page = spare;
            if (page)
                spare = page->next;
            else
                page = static_cast<Page *>(Allocate(sizeof(Page)));
            if (page) {
                page->next = 0;
                *tailLink = page;
                tailLink = &page->next;
                tail = page;
            } else {
                page = 0;
                tail = 0;
            }
            write = tail->entries;
            if (!read)
                read = tail->entries;


        }
        T *slot = write++;
        ++count;
        if (slot)
            new (slot) T(value);
    }
    __forceinline Iterator end() const {
        T *limit = write;
        if (tail && limit >= tail->entries + 32 && tail->next)
            limit = tail->next->entries;
        return Iterator(limit, 0);
    }
    __forceinline Iterator begin() const {
        return read == write ? end() : Iterator(head ? read : 0, head);
    }
};

extern void BSTObjectArena_dtor(void *self);

struct VegetationCollisionSlot {
    float fX;
    float fY;
    float fRadius;
    float fHeight;
};

class Main {
public:
    virtual ~Main();
    BSTArrayHeapAllocator sortedVisibleHighActorsAAlloc;
    BSTArrayBase sortedVisibleHighActorsABase;
    char pad1c[0x1d0 - 0x1c];
    bool bFlag1d0;
    void OnIdle_UpdateVegetationCollisions();
};

extern bool Main_bGameDataLoaded;
extern Actor *pPlayer;
extern VegetationCollisionSlot BSShaderManager_actorVegetationCollisionsS[4];
extern float DAT_14378e528;
extern float DAT_14378e570;
extern float DAT_14378e540;
extern float DAT_14378e558;

// src: PC_PDB_2019 0x140d3a5a0
void Main::OnIdle_UpdateVegetationCollisions() {
    if (!Main_bGameDataLoaded || bFlag1d0 || pPlayer->GetInterior()) {
        for (unsigned i = 0; i < 4; ++i) {
            BSShaderManager_actorVegetationCollisionsS[i].fRadius = 1.0f;
            BSShaderManager_actorVegetationCollisionsS[i].fHeight = -1.0f;
        }
        return;
    }
    ActorArena<ActorHandle> actorsA;
    actorsA.Push(pPlayer->GetActorHandle());
    float fMaxDistSq = DAT_14378e528 * DAT_14378e528;
    unsigned uiSize = sortedVisibleHighActorsABase.size;
    if (uiSize) {
        unsigned uiCount = uiSize < 4 ? uiSize : 4;
        for (unsigned i = 0; i < uiCount; ++i) {
            if (fMaxDistSq > static_cast<VisibleActorEntry *>(sortedVisibleHighActorsAAlloc.data)[i].fDistance)
                actorsA.Push(static_cast<VisibleActorEntry *>(sortedVisibleHighActorsAAlloc.data)[i].hActor);
        }
    }
    ActorArena<ActorHandle>::Iterator it = actorsA.begin();
    for (unsigned i = 0; i < 4; ++i) {
        VegetationCollisionSlot &slot = BSShaderManager_actorVegetationCollisionsS[i];
        if (i < actorsA.count) {
            NiPointer<Actor> spActor;
            ActorManager::GetSmartPointer(*it.entry, spActor);
            Actor *pActor = spActor.ptr;
            if (pActor) {
                slot.fX = pActor->fPosX;
                slot.fY = pActor->fPosY;
                slot.fRadius = DAT_14378e570;
                slot.fHeight = pActor->pBaseObject->GetBoundSize();
                if (pActor->IsRunning())
                    slot.fRadius -= DAT_14378e540;
                if (PowerArmor::QActorInPowerArmor(*pActor))
                    slot.fHeight *= DAT_14378e558;
            }
            it.advance();
        } else {
            slot.fRadius = 1.0f;
            slot.fHeight = -1.0f;
        }
    }
    BSTObjectArena_dtor(&actorsA);
}
}   // namespace f4m_140d3a5a0

// @f4 0x140d3b5f0
// Main::ChangeSignedInPlayer   main.cpp:8404
namespace f4m_140d3b600 {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char* path, void* attributes);

extern const char BSUtilities_pPersonalPath[];
extern const char* DAT_1436d5168;
extern const char* pAppPrefININame;

class Main
{
public:
    void ChangeSignedInPlayer();
};

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

struct INIPrefReader : INIPrefSettingCollection
{
    void ReadAll() { ReadSettings(); }
};

struct ScopedMemoryContext_140d3b600
{
    explicit ScopedMemoryContext_140d3b600(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d3b600() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 0x140d3b600
void Main::ChangeSignedInPlayer()
{
    char piniPath[260];
    strcpy_s(piniPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(piniPath, 0x104, DAT_1436d5168);
    CreateDirectoryA(piniPath, 0);
    strcat_s(piniPath, 0x104, pAppPrefININame);
    INIPrefSettingCollection* pCollection = INIPrefAccess::Get();
    ScopedMemoryContext_140d3b600 scope(0x63);
    if (piniPath != pCollection->pSettingFile)
        strcpy_s(pCollection->pSettingFile, 0x104, piniPath);
    if (pCollection->Open(false))
    {
        static_cast<INIPrefReader*>(pCollection)->ReadAll();
        pCollection->Close();
    }
}
}   // namespace f4m_140d3b600

// @f4 0x140d3b7f0
// Main::PerformGameReset   main.cpp:8451
#pragma push_macro("SLOTS8")
namespace f4m_140d3b800 {
#define SLOTS8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7();

class BGSLocation;
class NiNode;
class bhkCharacterController;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
	unsigned short GetSize() const { return m_usSize; }
	T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

	void* m_pVtable;             // 0x00 (the array's vtable; not modelled)
	T* m_pBase;                  // 0x08
	unsigned short m_usMaxSize;  // 0x10
	unsigned short m_usSize;     // 0x12
	unsigned short m_usESize;    // 0x14
	unsigned short m_usGrowBy;   // 0x16
};

class NiAVObject
{
public:
	virtual void Slot00();
	virtual void Slot01();
	virtual void Slot02();
	virtual void Slot03();
	virtual NiNode* IsNode();

	char unk08[0x20];
	NiNode* pParent;
};

class NiNode : public NiAVObject
{
public:
	virtual void Slot05();
	virtual void Slot06();
	virtual void Slot07();
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	virtual void Slot56();
	virtual void Slot57();
	virtual void Slot58();
	virtual void Slot59();
	virtual void Slot60();
	virtual void DetachChild(NiAVObject* apChild);

	void DetachAllChildren();

	unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
	NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

	char unk30[0xF0];
	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class bhkWorld
{
public:
	bool UnregisterCharacterForNextUpdate(bhkCharacterController& arController);
};

class bhkCharacterController
{
public:
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	SLOTS8(SlotG)
	SLOTS8(SlotH)
	virtual bhkWorld* GetWorld();
};

class TESObjectCELL
{
public:
	void RemoveReference(TESObjectREFR* apReference);
};

class TESObjectREFR
{
public:
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	SLOTS8(SlotG)
	SLOTS8(SlotH)
	SLOTS8(SlotI)
	SLOTS8(SlotJ)
	SLOTS8(SlotK)
	SLOTS8(SlotL)
	SLOTS8(SlotM)
	SLOTS8(SlotN)
	SLOTS8(SlotO)
	SLOTS8(SlotP)
	SLOTS8(SlotQ)
	virtual void Set3D(NiAVObject* apObject, bool abQueueTasks);
	virtual void Slot137();
	virtual void Slot138();
	virtual NiAVObject* Get3D(bool abFirstPerson);

	void InitScripts();

	char unk08[0xB0];
	TESObjectCELL* pParentCell;
};

class Actor : public TESObjectREFR
{
public:
	bhkCharacterController* GetCharController() const;
};

class PlayerCharacter : public Actor
{
public:
	void StopLowHealthIMod();
	void Show1stPerson(bool abShow);
	static void ClearLowHealthIMod();
};

namespace SendHUDMessage
{
	void CloseHUD();
}

namespace TESAudio
{
	void StopPlayerHeartbeatSound();
}

namespace TESObjectREFRSync
{
	void ClearSyncControllerFrom3D(NiAVObject* apObject);
}

namespace DeferredDeleter
{
	void DeleteAll();
}

namespace BSMusicManager
{
	void Reset();
}

namespace BGSAudio
{
	void SetESMDataReady(bool abReady);
}

namespace BreakableFXManager
{
	void KillSDM();
	void InitSDM();
}

namespace BSSystemFileStreamer
{
	void UncacheAll(bool abForce);
}

namespace BSTextureStreamer
{
	void RefreshFromSources();
}

namespace BSResource
{
	namespace Archive2
	{
		struct ClearRegistryEvent
		{
			ClearRegistryEvent()
			{
			}
		};
	}

	void NotifyClearArchiveRegistry(const Archive2::ClearRegistryEvent& arEvent);
}

class PipboyDataManager
{
public:
	void Clear();
};

class TES
{
public:
	void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag, bool abFullReset);
	void HideLoadingMenu(BGSLocation* apLocation, bool abFlag, float afDelay, bool abOther);
	void CancelMasterFileLoads();
	void ResumeMasterFileLoads();
	void ClearAllCells(bool abFirst, bool abSecond);
	void ClearTransitionCells();
	void CleanupTemporaryParticleCache();
	void PurgeBufferedCells();
	static void ClearOptimizationData();

	char unk00[0x48];
	int iCurrentGridX;
	int iCurrentGridY;
};

enum IO_TASK_PRIORITY
{
	IO_TASK_PRIORITY_5 = 5
};

class IOManager
{
public:
	void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class GameVM
{
public:
	GameVM();
	virtual ~GameVM();
	void StartSaveLoad();
	void EndSaveLoad();
	static void PostThreadInit();
};

class BSAudioManager
{
public:
	void KillAll(bool abImmediate, unsigned __int64 aullTime);
	bool GetCacheEnabled() const;
	void SetCacheEnabled(bool abEnabled);
};

class VATS
{
public:
	enum VATS_MODE_ENUM
	{
		VATS_MODE_NONE = 0
	};

	void SetMode(VATS_MODE_ENUM aeMode);
	void ClearVATSActors();
};

// BSPathManager's function-local static instance, written by hand at its game addresses (the map names neither):
// the object's buffer and its construction guard
extern char DAT_1458cd0a8[];
extern unsigned int DAT_1458cd0c8;
void QInstance_2_destroy_instance();   // the instance's atexit destructor stub

class BSPathManager
{
public:
	BSPathManager();

	~BSPathManager();

	static BSPathManager& QInstance()
	{
		if (!(DAT_1458cd0c8 & 1)) {
			DAT_1458cd0c8 |= 1;
			new (DAT_1458cd0a8) BSPathManager;
			atexit(&QInstance_2_destroy_instance);
		}
		return *reinterpret_cast<BSPathManager*>(DAT_1458cd0a8);
	}

	void CancelCurrentPathsAndPause();
	void Resume();

	char unk00[0x20];
};

class ProcessLists
{
public:
	void ChangeProcessLevelTempList();
	void ProcessInitPackageLocationsQueue();
};

class NavMeshObstacleManager
{
public:
	void ClearAllObstacles();
};

class NiObjectGarbage
{
public:
	static void ClearAll(bool abFlag);
};

class BGSSaveLoadGame
{
public:
	void RevertAllChanges();

	bool GetChangesAllowed() const
	{
		return !(uiFlags & 1);
	}

	void SetChangesBlocked(bool abBlocked)
	{
		if (abBlocked) {
			uiFlags |= 1;
		} else {
			uiFlags &= ~1;
		}
	}

	char unk00[0x360];
	unsigned int uiFlags;
};

class TESDataHandler
{
public:
	void UpdateAutoCalcNPCs();
	bool ClearData();
	void CloseAllTES(bool abForce);
	void AddDownloadedContentToFileList();
	bool CompileFiles(bool abFlag);
};

class BGSTerrainManager
{
public:
	void UnloadAll(bool abFirst, bool abSecond);
};

class TaskQueueInterface
{
public:
	void FlushQueues();
};

class EffectSettingCollection
{
public:
	static void Reset();
};



namespace BSFile
{
	class PageCache;
}

class TESPageCache
{
public:
	explicit TESPageCache(unsigned int auiSize);
	~TESPageCache();

	static void* operator new(size_t auiSize)
	{
		return MemoryManager::Instance().Allocate(auiSize, 0, false);
	}

	static void operator delete(void* apMemory)
	{
		MemoryManager::Instance().Deallocate(apMemory, false);
	}

	BSFile::PageCache* spPageCache;   // 0x0 (held through a reference-counting smart pointer: its constructor 0x14012d650
	                                  // stores it and increments the count)
};

class DynamicNavmesh
{
public:
	DynamicNavmesh();
	~DynamicNavmesh();
};

class Calendar
{
public:
	~Calendar();
};

class TESWaterSystem
{
public:
	bool DisableWaterSystem(bool abFirst, bool abSecond);
};

class MovementNavmeshBoundsManager
{
public:
	void RemoveAllPendingOperations();
};

class TESImageSpaceModifier
{
public:
	static void ClearCachedModifiers();
};

class BSGameDataSystemUtility
{
public:
	virtual void Slot00();
	virtual void Slot01();
	virtual void Reset(bool abFlag);

	static BSGameDataSystemUtility& QInstance();
};

template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
	void RegisterActorValues();
};

class PlayerCamera
{
public:
	virtual void Slot00();
	virtual void SetCameraRoot(NiAVObject* apRoot);
};

namespace MainStatus
{
	struct StageEvent
	{
		StageEvent(int aeStage) :
			eStage(aeStage)
		{
		}

		int eStage;
	};
}

template <class T>
class BSTEventSource
{
public:
	void Notify(const T& arEvent);
};

class MainMenu
{
public:
	static void OpenMainMenu(bool abFlag);
};

class Main
{
public:
	void PerformGameReset();

	void ClearResetRequest()
	{
		bResetGame = false;
		bReloadContent = false;
	}

	char unk00[0x25];
	bool bResetGame;
	bool bFullReset;
	bool bGameActive;
	bool bOnIdle;
	bool bReloadContent;
	char unk2A[0x19E];
	TESPageCache* pPageCache;

protected:
	void CleanUpWorld();
};

BSAudioManager* BSAudioManager_QInstance();
void BSResource_RegisterArchiveList(void*, void*, void*);
namespace
{
	void Main_RegisterResourceArchives();
	void Main_CreatePlayerCharacter();
	void Main_InitPlayerCharacter();
	void Main_RegisterPlayerForEvents();
}
namespace
{
	struct StageEventSource : public BSTEventSource<MainStatus::StageEvent>
	{
	};
}

extern PipboyDataManager* DAT_1458d0af0;
extern TES* tes_f;
extern IOManager* pIOManager;
extern GameVM* DAT_1458d3308;
extern PlayerCharacter* pPlayer;
extern BGSSaveLoadGame* pSaveLoadGame;
extern VATS* DAT_1458e2a30;
extern ProcessLists* DAT_1458cee98;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern TESDataHandler* DAT_1458cf080;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;
extern Main* appMain;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern unsigned int DAT_14378e9c0;
extern DynamicNavmesh* DAT_1458e0ae8;
extern Calendar* DAT_1458d0ac0;
extern TESWaterSystem* DAT_1458d0ab0;
extern MovementNavmeshBoundsManager* DAT_145a6bdb0;
extern NiNode* BSParticleSystemManager_spInstance;
extern void* DAT_14378e6d8;
extern char DAT_145abd8f0[];
extern char DAT_145aa50b0[];
// The scene root the camera attaches to.  src: reasoned (a smart-pointer global: its child is read through
// NiPointer's operator->, as the engine's scene-graph roots are held)
// Q14: declared as NiPointer<NiNode> because the raw-pointer form gives a different temporary register (rax for rdx)
extern NiPointer<NiNode> Main_spWorldRoot;
extern PlayerCamera* DAT_1458ceb28;
extern bool Main_bDoneNewOrLoad;
extern __declspec(thread) unsigned int etMemContextS;
extern const float DAT_142c4b1f0;

// Detaches the player's 3D from its parent and clears its sync controller.  src: reasoned name (inline helper used
// for both the first- and third-person 3D)
inline void DetachPlayer3D(NiAVObject* apObject)
{
	if (apObject) {
		NiNode* pNode = apObject->IsNode();
		if (pNode && pNode->pParent) {
			pNode->pParent->DetachChild(apObject);
		}
	}
	TESObjectREFRSync::ClearSyncControllerFrom3D(apObject);
}

// src: PC_PDB_2019 0x140d3b800
void Main::PerformGameReset()
{
	bool bWasOnIdle = bOnIdle;
	bOnIdle = false;
	SendHUDMessage::CloseHUD();
	DAT_1458d0af0->Clear();
	tes_f->ShowLoadingMenu(0, false, bFullReset);
	if (bFullReset) {
		pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_5);
	}
	tes_f->CancelMasterFileLoads();
	DAT_1458d3308->StartSaveLoad();
	TESAudio::StopPlayerHeartbeatSound();
	pPlayer->StopLowHealthIMod();
	bool bChangesAllowed = pSaveLoadGame->GetChangesAllowed();
	pSaveLoadGame->SetChangesBlocked(true);
	BSAudioManager_QInstance()->KillAll(false, 1000);
	DAT_1458e2a30->SetMode(VATS::VATS_MODE_NONE);
	BSPathManager::QInstance().CancelCurrentPathsAndPause();
	if (pPlayer->pParentCell) {
		pPlayer->pParentCell->RemoveReference(pPlayer);
	}
	DetachPlayer3D(pPlayer->Get3D(true));
	DetachPlayer3D(pPlayer->Get3D(false));
	bhkCharacterController* pController = pPlayer->GetCharController();
	if (pController && pController->GetWorld()) {
		pController->GetWorld()->UnregisterCharacterForNextUpdate(*pController);
	}
	tes_f->ClearAllCells(false, false);
	tes_f->ClearTransitionCells();
	DAT_1458cee98->ChangeProcessLevelTempList();
	tes_f->iCurrentGridX = 0x7FFFFFFF;
	tes_f->iCurrentGridY = 0x7FFFFFFF;
	unsigned int uiOldContext = etMemContextS;
	etMemContextS = 0x4B;
	DAT_1458d0af8->ClearAllObstacles();
	etMemContextS = uiOldContext;
	DeferredDeleter::DeleteAll();
	NiObjectGarbage::ClearAll(false);
	pPlayer->Show1stPerson(true);
	pPlayer->Set3D(0, true);
	if (!bFullReset) {
		pSaveLoadGame->RevertAllChanges();
		DAT_1458cee98->ChangeProcessLevelTempList();
		DAT_1458cee98->ProcessInitPackageLocationsQueue();
		DAT_1458cf080->UpdateAutoCalcNPCs();
	}
	tes_f->CleanupTemporaryParticleCache();
	if (BGSTerrainManager_pActiveManager) {
		BGSTerrainManager_pActiveManager->UnloadAll(true, false);
	}
	tes_f->PurgeBufferedCells();
	pSaveLoadGame->SetChangesBlocked(!bChangesAllowed);
	appMain->ClearResetRequest();
	appMain->bOnIdle = bWasOnIdle;
	DAT_1458d3308->EndSaveLoad();
	tes_f->ResumeMasterFileLoads();
	if (bFullReset) {
		TaskQueueInterface_pInstance->FlushQueues();
		pSaveLoadGame->SetChangesBlocked(true);
		BSMusicManager::Reset();
		BSAudioManager_QInstance()->KillAll(true, 5000);
		bool bCacheEnabled = BSAudioManager_QInstance()->GetCacheEnabled();
		BSAudioManager_QInstance()->SetCacheEnabled(false);
		BSAudioManager_QInstance()->SetCacheEnabled(bCacheEnabled);
		BGSAudio::SetESMDataReady(false);
		DAT_1458e2a30->ClearVATSActors();
		BreakableFXManager::KillSDM();
		DAT_1458cf080->ClearData();
		EffectSettingCollection::Reset();
		if (DAT_1458d3308) {
			DAT_1458d3308->~GameVM();
			DAT_1458d3308 = 0;
		}
		DAT_1458cf080->CloseAllTES(true);
		BSSystemFileStreamer::UncacheAll(true);
		TESPageCache* pCache = appMain->pPageCache;
		if (pCache) {
			delete pCache;
			appMain->pPageCache = 0;
		}
		if (DAT_14378e9c0 != 0) {
			appMain->pPageCache = new TESPageCache(DAT_14378e9c0);
		}
		if (DAT_1458e0ae8) {
			DAT_1458e0ae8->~DynamicNavmesh();
			DAT_1458e0ae8 = 0;
		}
		if (DAT_1458d0ac0) {
			DAT_1458d0ac0->~Calendar();
			DAT_1458d0ac0 = 0;
		}
		DAT_1458d0ab0->DisableWaterSystem(true, true);
		DAT_145a6bdb0->RemoveAllPendingOperations();
		BSParticleSystemManager_spInstance->DetachAllChildren();
		TES::ClearOptimizationData();
		TESImageSpaceModifier::ClearCachedModifiers();
		PlayerCharacter::ClearLowHealthIMod();
		BSGameDataSystemUtility::QInstance().Reset(true);
		DAT_1458cf080->AddDownloadedContentToFileList();
		BSResource::NotifyClearArchiveRegistry(BSResource::Archive2::ClearRegistryEvent());
		BSResource_RegisterArchiveList(DAT_14378e6d8, 0, 0);
		Main_RegisterResourceArchives();
		BSTextureStreamer::RefreshFromSources();
		if (!DAT_1458d3308) {
			DAT_1458d3308 = new (DAT_145abd8f0) GameVM;
		}
		GameVM::PostThreadInit();
		ActorValue::QInstance().RegisterActorValues();
		Main_CreatePlayerCharacter();
		DAT_1458cf080->CompileFiles(false);
		BGSAudio::SetESMDataReady(true);
		Main_InitPlayerCharacter();
		Main_RegisterPlayerForEvents();
		PlayerCamera* pCamera = DAT_1458ceb28;
		NiAVObject* pChild = 0;
		if (Main_spWorldRoot->GetArrayCount() > 0)
			pChild = Main_spWorldRoot->GetAt(0);
		pCamera->SetCameraRoot(pChild);
		pPlayer->InitScripts();
		BSTextureStreamer::RefreshFromSources();
		BSTSingletonImplicit<StageEventSource>::QInstance().Notify(MainStatus::StageEvent(2));
		if (!DAT_1458e0ae8) {
			DAT_1458e0ae8 = new (DAT_145aa50b0) DynamicNavmesh;
		}
		BreakableFXManager::InitSDM();
		pSaveLoadGame->SetChangesBlocked(!bChangesAllowed);
		bResetGame = false;
		bFullReset = false;
	}
	MainMenu::OpenMainMenu(false);
	tes_f->HideLoadingMenu(0, false, DAT_142c4b1f0, false);
	BSPathManager::QInstance().Resume();
	CleanUpWorld();
	Main_bDoneNewOrLoad = false;
}
}   // namespace f4m_140d3b800
#pragma pop_macro("SLOTS8")

// @f4 0x140d3c370
// Main::InitSky   main.cpp:8745
namespace f4m_140d3c380 {
class NiDirectionalLight {
public:
  virtual ~NiDirectionalLight();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      _InterlockedIncrement(&p->m_uiRefCount);
  }
  NiPointer(const NiPointer &rhs) {
    T *p = rhs.m_pObject;
    if (p)
      _InterlockedIncrement(&p->m_uiRefCount);
    m_pObject = p;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

class BSFogProperty;
class ShadowSceneNode;
class NiAVObject;
struct NiUpdateData {
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
};
class BSMultiBoundNode;
struct NiNodeOps {
  void *objectMethods[58];
  void (*AttachChild)(BSMultiBoundNode *, NiAVObject *, bool);
};
class BSMultiBoundNode {
public:
  NiNodeOps *ops;
};
struct Sun {
  void *skyObject[2];
  NiAVObject *spSunBaseNode, *spSunGlareNode, *spSunBase, *spSunQuery,
      *spSunGlare;
  NiPointer<NiDirectionalLight> spLight, spCloudLight;
};
struct Sky {
  char rootAndWeather[128];
  Sun *pSun;
};
extern Sky *Main_pSky;
extern BSMultiBoundNode *Main_spSkyRoot, *Main_spWeatherRoot;
extern BSFogProperty *Main_spFog;
extern ShadowSceneNode *BSShaderManager_St;
extern void Sky_Initialize(Sky *, BSMultiBoundNode *, BSFogProperty *);
extern void ShadowSceneNode_SetSunLight(ShadowSceneNode *, NiDirectionalLight *);
extern void ShadowSceneNode_SetCloudSunLight(ShadowSceneNode *, NiDirectionalLight *);
extern void NiAVObject_Update(BSMultiBoundNode *, NiUpdateData &);
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned c) : previous(etMemContextS) { etMemContextS = c; }
  ~MemoryContext() { etMemContextS = previous; }
};
class Main {
public:
  static void InitSky();
};

// src: PC_PDB_2019 0x140d3c380
void Main::InitSky() {
  MemoryContext context(90);
  Sky_Initialize(Main_pSky, Main_spSkyRoot, Main_spFog);
  Main_spWeatherRoot->ops->AttachChild(Main_spWeatherRoot,
                                  Main_pSky->pSun->spSunGlareNode, true);
  ShadowSceneNode_SetSunLight(BSShaderManager_St, Main_pSky->pSun
                                   ? Main_pSky->pSun->spLight
                                   : NiPointer<NiDirectionalLight>());
  ShadowSceneNode_SetCloudSunLight(BSShaderManager_St, Main_pSky->pSun
                                   ? Main_pSky->pSun->spCloudLight
                                   : NiPointer<NiDirectionalLight>());
  NiUpdateData SkyUpdateData;
  NiAVObject_Update(Main_spSkyRoot, SkyUpdateData);
  NiUpdateData WeatherUpdateData;
  NiAVObject_Update(Main_spWeatherRoot, WeatherUpdateData);
}
}   // namespace f4m_140d3c380

// @f4 0x140d3cbd0
// Main::DrawWorld_And_UI   main.cpp:6439
namespace f4m_140d3cbe0 {
extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_RENDER = 0x18 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class BSFixedString;

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& arMenu);

    void BeginRender();
    void ScreenSpace_RenderMenus();
    void EndRender();
};

extern UI* DAT_1458d0898;

bool IsDwordAt1ECPositive(const unsigned int* apValue);


namespace InterfaceStrings { const BSFixedString& QPipboyMenu(); }
namespace nsPipboy_LocalMap { void RenderLocalMap(); }

namespace DrawWorld
{
    void Begin();
    void Render_PreUI();
    void NotifyDoneRendering();
    void DrawWorld_Render_UI();
    void DrawWorld_Render_PostUI();
    void ClearSunShadowFocusTargets();
}

class ImageSpaceManager
{
public:
    static void Copy(int aiSource, int aiTarget);
};

namespace JobListManager
{
    enum RUNNING_STATE { RS_NONE = 0, RS_RUNNING = 1 };
    bool CheckState(RUNNING_STATE aeState);
}

class BSThreadStagesManager
{
public:
    static void SetThreadStage(unsigned int auiStage);
    static void WaitOnThreadStage(unsigned int auiThread, unsigned int auiStage);
};

class Renderer_DAT_1461e0900
{
public:
    void BSGraphics_Renderer_Unlock();
    void BSGraphics_Renderer_Lock();
};

extern Renderer_DAT_1461e0900 BSGraphics_gRenderer;

class ScrapHeap
{
public:
    void ClearKeepPages();
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
    static char DAT_1438cc980[];
    static unsigned int DAT_1438cce00;
};

extern bool BSCompoundFrustum_bAllocateFromCache;
extern bool DAT_14378e4f8;
extern bool DAT_145aa42ac;
extern bool taaSavedS;
extern bool DAT_145aa4267;
extern int taaPreviousValueS;
extern int DAT_146541f98;

class Main
{
public:
    void DrawWorld_And_UI(bool abBackground);
protected:
    bool DrawGamePause();

    void* pVTable;
    char pad08[0x18];
    unsigned int uiLocalMapRenderDelay;
};

// src: PC_PDB_2019 0x140d3cbe0
void Main::DrawWorld_And_UI(bool abBackground)
{
    {
        AutoMemContext context(MEM_CONTEXT_RENDER);
        BSCompoundFrustum_bAllocateFromCache = true;
        if (!DrawGamePause())
        {
            DrawWorld::Begin();
            bool bFreezeFrame;
            if (!(DAT_14378e4f8 && IsDwordAt1ECPositive((const unsigned int*)DAT_1458d0898)) && !DAT_145aa42ac)
            {
                bFreezeFrame = false;
                if (taaSavedS)
                {
                    taaSavedS = false;
                    DAT_146541f98 = taaPreviousValueS;
                }
            }
            else
            {
                bFreezeFrame = true;
                if (!taaSavedS)
                {
                    taaSavedS = true;
                    taaPreviousValueS = DAT_146541f98;
                    DAT_146541f98 = 0;
                }
            }
            if (!bFreezeFrame || !DAT_145aa4267)
            {
                DrawWorld::Render_PreUI();
                if (bFreezeFrame)
                    ImageSpaceManager::Copy(1, 15);
            }
            DAT_145aa4267 = bFreezeFrame;
            if (!abBackground)
            {
                DrawWorld::NotifyDoneRendering();
                BSThreadStagesManager::SetThreadStage(5);
            }
            if (DAT_145aa4267)
                ImageSpaceManager::Copy(15, 1);
            if (JobListManager::CheckState(JobListManager::RS_RUNNING))
            {
                BSGraphics_gRenderer.BSGraphics_Renderer_Unlock();
                BSThreadStagesManager::WaitOnThreadStage(0, 1);
                BSGraphics_gRenderer.BSGraphics_Renderer_Lock();
            }
            DAT_1458d0898->BeginRender();
            DrawWorld::DrawWorld_Render_UI();
            if (uiLocalMapRenderDelay && --uiLocalMapRenderDelay == 0)
            {
                UI* pUI = DAT_1458d0898;
                if (pUI->GetMenuOpen(InterfaceStrings::QPipboyMenu()))
                    nsPipboy_LocalMap::RenderLocalMap();
            }
            DrawWorld::DrawWorld_Render_PostUI();
            DrawWorld::ClearSunShadowFocusTargets();
        }
        else
        {
            DrawGamePause();
        }
    }
    BSCompoundFrustum_bAllocateFromCache = false;
    if (!abBackground)
        MemoryManager::GetSingleton().GetThreadScrapHeap()->ClearKeepPages();
    DAT_1458d0898->ScreenSpace_RenderMenus();
    DAT_1458d0898->EndRender();
}
}   // namespace f4m_140d3cbe0

// @f4 0x140d3e610
// `anonymous namespace'::Main_CreatePlayerCharacter   main.cpp:7132
namespace f4m_140d3e620 {
extern __declspec(thread) uint32_t etMemContextS;

struct AllocatorContext
{
    AllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocatorContext() { etMemContextS = saved; }

    uint32_t saved;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

template <class T>
class NiPointer
{
public:
    NiPointer(T* object = 0)
    {
        if (object) object->IncRef();
        ptr = object;
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRef(); }
    ~NiPointer() { if (ptr) ptr->DecRef(); }

    NiPointer& operator=(T* object)
    {
        if (ptr != object) {
            T* old = ptr;
            if (object) object->IncRef();
            ptr = object;
            if (old) old->DecRef();
        }
        return *this;
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41(uint32_t flag, bool set);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
};

class UnkActorSink
{
public:
    virtual ~UnkActorSink();
};

class ObjectRefHandle
{
public:
    ObjectRefHandle();

    uint32_t handle;
};

class PlayerCharacter : public Actor, public UnkActorSink
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0x10, true);
    }
    void operator delete(void* memory);

    PlayerCharacter();

    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint16_t unkE00;
    bool unkE02_0 : 1;
    bool unkE02_1 : 1;
    bool unkE02_2 : 1;
    bool unkE02_3 : 1;
    bool unkE02_4 : 1;
    bool unkE02_5 : 1;
    bool unkE02_6 : 1;
    bool unkE02_7 : 1;
    uint8_t unkE03;
    uint32_t unkE04;
    uint64_t unkE08;
};

class UnkDisposable
{
public:
    virtual void Unk00(uint32_t flags);
};

class UnkManager_140c9ce60;

extern NiPointer<PlayerCharacter> pPlayer;
extern ObjectRefHandle hPlayer;
extern UnkDisposable* DAT_1458d3300;
extern void* DAT_1458cf080;

void TESForm_SetInGameFormFlags(TESForm* form, uint16_t flags, bool set);
ObjectRefHandle BSPointerHandleManagerInterface_CreateHandle(Actor* actor);
void BSTSingletonSDM_InitSDM(NiPointer<PlayerCharacter> player);
UnkManager_140c9ce60* BSTSingletonImplicit_QInstance();
void BGSPlayerMusicChanger_SetPlayer(UnkManager_140c9ce60* manager, PlayerCharacter* player);
void TESAudio_InitSDM(UnkActorSink* sink);
bool TESDataHandler_CheckModsLoaded(void* object, uint32_t arg);

void Main_CreatePlayerCharacter_f()
{
    AllocatorContext context(0x66);
    pPlayer = new PlayerCharacter();
    TESForm_SetInGameFormFlags(pPlayer, 0x40, true);
    hPlayer = BSPointerHandleManagerInterface_CreateHandle(pPlayer);
    pPlayer->Unk41(0x14, true);
    if (DAT_1458d3300) {
        DAT_1458d3300->Unk00(0);
        DAT_1458d3300 = 0;
    }
    BSTSingletonSDM_InitSDM(pPlayer.ptr);
    BGSPlayerMusicChanger_SetPlayer(BSTSingletonImplicit_QInstance(), pPlayer);
    TESAudio_InitSDM(pPlayer);
    PlayerCharacter* player = pPlayer;
    player->unkE02_6 = TESDataHandler_CheckModsLoaded(DAT_1458cf080, 0);
}
}   // namespace f4m_140d3e620

// @f4 0x140d3f280
// `anonymous namespace'::Main_RegisterResourceArchives   main.cpp:7784
namespace f4m_140d3f290 {

class BSFixedString
{
public:
	const char* QString() const;

	void* pData;   // 00
};

class FixedLengthMemoryManagementPol;

// A string in a fixed buffer of N characters.
template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

	bool Set(const T* apString, unsigned __int64 auiLength);
	void MakeLowerCase()
	{
		if (pString)
			_strlwr_s(pString, sLen + 1);
	}
	const T* c_str() const { return pString ? pString : ""; }

	T cBuffer[N];             // 000
	T* pString;               // 108
	unsigned short sLen;      // 110
	unsigned short sMaxLen;   // 112
};

namespace BSResource
{
	class Location;
	class ArchiveFoundStreamCB;

	void RegisterArchive(const char* apName, Location* apLocation, ArchiveFoundStreamCB* apCallback);
	void RegisterArchive2(const char* apName, Location* apLocation, ArchiveFoundStreamCB* apCallback);
	bool Exists(const char* apName, Location* apLocation);
	void RegisterPrefix(const char* apPrefix, const char* apPath, Location* apLocation);
	void RegisterPrefixList(const char* apPrefixList, const char* apPath, Location* apLocation);
}

namespace BSStaticTriShapeDB
{
	void RegisterList(const char* apList);
}

namespace BGSCombinedCellGeometryDB
{
	void RegisterResourceIndexList(const char* apList, unsigned __int64 auiUnknown);
}

namespace NVFlex
{
	bool IsEnabled();
}

void RegisterBSAsFromPluginFile();

class BSSystemUtility
{
public:
	static BSSystemUtility& QInstance();
};

class BSGameDataSystemUtility
{
public:
	static BSGameDataSystemUtility& QInstance();
	static unsigned int GetCCFileCount();
	static const char* GetCCFile(unsigned int auiIndex);

	unsigned char unk000[0x6b0];                                    // 000
	BSTArray<BSFixedString, BSTArrayHeapAllocator> ArchiveNamesA;   // 6B0
};

class TESDataHandler
{
public:
	static void RegisterBaseArchivesForFile(const char* apFileName);

	// Listens for archives being registered while the game registers its archives.
	struct ArchiveRegistrationListener
	{
		virtual int ProcessEvent(const void* apEvent, void* apSource);
	};
};

class BSThread
{
public:
	enum StackSize : int
	{
	};

	BSThread();
	virtual ~BSThread();
	virtual unsigned int ThreadProc();

	bool Initialize(StackSize aeStackSize, const char* apName);

	void* unk08;   // 08
	void* unk10;   // 10
	void* unk18;   // 18
	void* unk20;   // 20
	void* unk28;   // 28
	void* unk30;   // 30
	void* unk38;   // 38
	void* unk40;   // 40
	void* unk48;   // 48
};

namespace
{
	// The thread that starts the script virtual machine while the game loads.
	class VMInitThread : public BSThread
	{
	public:
		void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
		void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

		VMInitThread() { hDoneEvent = CreateEventA(0, FALSE, FALSE, 0); }
		virtual ~VMInitThread();
		virtual unsigned int ThreadProc();

		HANDLE hDoneEvent;   // 50
	};
}

extern SettingT<INISettingCollection> bInvalidateOlderFiles;
extern SettingT<INISettingCollection> sResourcePrefixList;

// archive and file list settings whose names are not in the symbol map (their string values)
extern const char* DAT_14378e6c0;
extern const char* DAT_14378e6f0;
extern const char* DAT_14378e708;
extern const char* DAT_14378e738;
extern const char* DAT_14378e750;
extern const char* DAT_14378e768;
extern const char* DAT_14378e780;

extern bool bfirstinit;              // the VM init thread still has to be started
extern VMInitThread* DAT_145aa4280;     // the VM init thread


inline BSFixedString* begin(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray)
{
	BSFixedString* pItem = 0;
	if (arArray.size)
		pItem = static_cast<BSFixedString*>(arArray.data);
	return pItem;
}
inline BSFixedString* end(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray)
{
	if (!arArray.size)
		return 0;
	return static_cast<BSFixedString*>(arArray.data) + arArray.size;
}

void BSResource_RegisterArchiveList(const char* apList, void* apUnknown1, void* apUnknown2);
void BSResource_RegisterArchive2List(const char* apList, void* apUnknown1, void* apUnknown2);
void BSResource_RegisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* apListener);
void BSResource_UnregisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* apListener);
void MemoryManager_CleanCompactingStore(MemoryManager* apManager, bool abUnknown);   // MemoryManager::CleanCompactingStore

namespace
{
	// src: PC_PDB_2019 0x140d3f290
	void Main_RegisterResourceArchives()
	{
		BSResource_RegisterArchiveList(DAT_14378e6f0, 0, 0);
		BSResource_RegisterArchiveList(DAT_14378e738, 0, 0);
		BSResource_RegisterArchive2List(DAT_14378e6c0, 0, 0);
		BSResource_RegisterArchive2List(DAT_14378e708, 0, 0);

		{
			TESDataHandler::ArchiveRegistrationListener registrationListener;
			BSResource_RegisterArchive2RegisteredEvent(&registrationListener);

			BSSystemUtility::QInstance();
			BSGameDataSystemUtility& rUtility = BSGameDataSystemUtility::QInstance();
			for (BSFixedString& rName : rUtility.ArchiveNamesA)
				BSResource::RegisterArchive2(rName.QString(), 0, 0);

			for (unsigned int i = 0; i < BSGameDataSystemUtility::GetCCFileCount(); ++i)
			{
				const char* pFile = BSGameDataSystemUtility::GetCCFile(i);
				BSStringT<char, 260, FixedLengthMemoryManagementPol> dataName;
				dataName.Set(pFile, 0);
				dataName.MakeLowerCase();
				if (BSResource::Exists(dataName.c_str(), 0))
					TESDataHandler::RegisterBaseArchivesForFile(pFile);
			}

			BSResource_UnregisterArchive2RegisteredEvent(&registrationListener);
		}

		RegisterBSAsFromPluginFile();
		BSStaticTriShapeDB::RegisterList(DAT_14378e768);
		BGSCombinedCellGeometryDB::RegisterResourceIndexList(DAT_14378e780, 0);
		if (NVFlex::IsEnabled())
			BSResource::RegisterArchive("Fallout4 - Nvflex.ba2", 0, 0);

		if (bInvalidateOlderFiles.uValue.b)
		{
			const char* pPrefixList = sResourcePrefixList.uValue.str;
			if (pPrefixList && *pPrefixList)
				BSResource::RegisterPrefixList(pPrefixList, "data\\", 0);
			else
				BSResource::RegisterPrefix("data\\", "data\\", 0);
		}
		else
		{
			const char* pPrefixList = DAT_14378e750;
			if (pPrefixList && *pPrefixList)
				BSResource::RegisterPrefixList(pPrefixList, "data\\", 0);
		}

		if (bfirstinit)
		{
			DAT_145aa4280 = new VMInitThread;
			DAT_145aa4280->Initialize(static_cast<BSThread::StackSize>(0x10000), "VMInitThread");
			bfirstinit = false;
		}

		MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);

	}
}
}   // namespace f4m_140d3f290

// @f4 0x140d41160
// `anonymous namespace'::PreloadCellsOnPath   main.cpp:5061
namespace f4m_140d41170 {
namespace {

struct CellList;
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(CellList* list);

struct RefObject {
    virtual void Release(uint32_t flags);

    void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            Release(1);
        }
    }

    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    long refCount;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder()
    {
        if (object) {
            object->DecRef();
        }
    }

    RefObject* object;
};

struct CellList {
    CellList() : field_00(0)
    {
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~CellList()
    {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void* field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Combo {
    RefObject* file;
    CellList cells;
};

struct CellKey {
    uint32_t cellX;
    uint32_t cellY;
};

struct RegionEntry {
    float x;
    float y;
    char field_08[0x40];
};

struct RegionSet {
    char field_00[0x90];
    RegionEntry* entries;
    uint32_t field_98;
    uint32_t field_9c;
    uint32_t entryCount;
};

class Shape {
public:
    virtual void vfunc00();
    virtual uint32_t GetKind();

    char field_08[0x98];
    float firstPoint;
    char field_a4[0xbc];
    float secondPoint;
    float thirdPoint;
};

class Walker {
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual uint32_t GetStartIndex();
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint32_t field_10;
    uint32_t id;
};

} // namespace

extern uint32_t DAT_14378f020;

uint32_t PathingRequestFlyOrbit_GetClassType();
uint32_t PathingRequestFlyHover_GetClassType();
uint32_t PathingRequestFlyLand_GetClassType();
void PreloadCellAtLocation(const float* point, CellList* list);
void BGSCombinedCellGeometryDB_RequestPreload(uint32_t id, uint32_t cellX, uint32_t cellY, Context* context, RefObject** result, uint32_t flags);

// src: PC_PDB_2019 0x140d41170
void PreloadCellsOnPath_f(Walker* walker, RegionSet** regionsRef, Shape** shapeRef, Context* context)
{
    if (!walker) {
        return;
    }
    if (!*regionsRef || !*shapeRef) {
        return;
    }
    uint32_t limit = DAT_14378f020;
    Combo combo;
    for (uint32_t index = walker->GetStartIndex(); index < (*regionsRef)->entryCount && combo.cells.base.size < limit; ++index) {
        PreloadCellAtLocation(&(*regionsRef)->entries[index].x, &combo.cells);
    }
    if ((*shapeRef)->GetKind() == PathingRequestFlyOrbit_GetClassType()) {
        PreloadCellAtLocation(&(*shapeRef)->firstPoint, &combo.cells);
    } else if ((*shapeRef)->GetKind() == PathingRequestFlyHover_GetClassType()) {
        PreloadCellAtLocation(&(*shapeRef)->secondPoint, &combo.cells);
    } else if ((*shapeRef)->GetKind() == PathingRequestFlyLand_GetClassType()) {
        PreloadCellAtLocation(&(*shapeRef)->thirdPoint, &combo.cells);
    }
    for (uint32_t index = 0; index < combo.cells.base.size; ++index) {
        combo.file = 0;
        const CellKey* keys = static_cast<const CellKey*>(combo.cells.allocator.data);
        BGSCombinedCellGeometryDB_RequestPreload(context->id, keys[index].cellX, keys[index].cellY, context, &combo.file, 5);
        if (combo.file) {
            combo.file->DecRef();
        }
    }
}
}   // namespace f4m_140d41170

// @f4 0x140d41320
// `anonymous namespace'::ApplyPlayerFlyMountSpeedScaling   main.cpp:5100
namespace f4m_140d41330 {
namespace {

struct Vec3_140d41330
{
    float x; 
    float y; 
    float z; 
};

struct Target_140d41330
{
    virtual void Release(uint32_t flags) = 0;
    virtual void unk08() = 0;
    virtual float unk10() = 0;
    virtual float unk18() = 0;
    virtual float unk20() = 0;
    virtual void unk28(Vec3_140d41330* out) = 0;

    long refCount; 
    uint32_t unk0c; 
    float positionX; 
    float positionY; 
    float positionZ; 
    float blend; 
    float value20; 
    float value24; 
    float value28; 
};

struct TargetRef_140d41330
{
    TargetRef_140d41330(Target_140d41330* object) : target(object)
    {
        if (target)
            _InterlockedIncrement(&target->refCount);
    }
    ~TargetRef_140d41330()
    {
        if (_InterlockedDecrement(&target->refCount) == 0)
            target->Release(1);
    }
    Target_140d41330* target; 
};

struct Source_140d41330
{
    void* provider; 
};

struct Link_140d41330
{
    uint8_t unk00[0x100]; 
    Target_140d41330* target; 
};

struct Holder_140d41330
{
    Link_140d41330* link; 
};

struct CountRef_140d41330
{
    uint32_t* count; 
};

} // namespace

extern "C" {
extern uint8_t DAT_14378f038;
extern float DAT_14378f068;
extern float DAT_142c48d60;
extern int32_t DAT_14378f050;
extern void* tes_f;
float Actor_GetNormalizedSpeedFromMoveMode(void* provider, uint32_t first, uint32_t second);
void TES_ForEachBufferedCell(void* manager, CountRef_140d41330* out);
}

// src: PC_PDB_2019 0x140d41330
void ApplyPlayerFlyMountSpeedScaling_f(Source_140d41330* source, Holder_140d41330* holder)
{
    if (DAT_14378f038 != 1)
        return;
    if (holder->link == 0)
        return;

    float value = Actor_GetNormalizedSpeedFromMoveMode(source->provider, 0, 0);
    if (!(value > DAT_14378f068))
        return;

    uint32_t count = 0;
    CountRef_140d41330 countRef;
    countRef.count = &count;
    TES_ForEachBufferedCell(tes_f, &countRef);

    int32_t maxCount = DAT_14378f050;
    count = count < static_cast<uint32_t>(maxCount) ? count : static_cast<uint32_t>(maxCount);

    float factor = DAT_142c48d60;
    float delta = value - DAT_14378f068;
    float ratio = static_cast<float>(count) / static_cast<float>(maxCount);
    float blend = (factor - ratio) * delta + DAT_14378f068;

    Target_140d41330* target = holder->link->target;
    TargetRef_140d41330 targetRef(target);
    Vec3_140d41330 position;
    target->unk28(&position);
    float a = target->unk20();
    float b = target->unk18();
    float c = target->unk10();
    target->blend = blend;
    target->value24 = b;
    target->value20 = c;
    Vec3_140d41330* pp = target ? (Vec3_140d41330*)&target->positionX : 0;
    pp->x = position.x;
    pp->y = position.y;
    pp->z = position.z;
    float* end = &target->value28;
    *end = a;
}
}   // namespace f4m_140d41330

// @f4 0x140d41bf0
// <lambda_ac06c835a74451793c536fc5d018aa1c>::operator()   main.cpp:6236
namespace f4m_140d41c00 {
template <unsigned Bits, unsigned Age>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public U {
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESNPC {
public:
    char pad[0x108];
    unsigned long long flags;
    bool IsFlagSet() const { return ((flags >> 39) & 1) != 0; }
};

class Actor {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void Unk3d();
    virtual void Unk3e();
    virtual void Unk3f();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4a();
    virtual void Unk4b();
    virtual void Unk4c();
    virtual void Unk4d();
    virtual void Unk4e();
    virtual void Unk4f();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5a();
    virtual void Unk5b();
    virtual void Unk5c();
    virtual void Unk5d();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6a();
    virtual void Unk6b();
    virtual void Unk6c();
    virtual void Unk6d();
    virtual void Unk6e();
    virtual void Unk6f();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7a();
    virtual void Unk7b();
    virtual void Unk7c();
    virtual void Unk7d();
    virtual void Unk7e();
    virtual void Unk7f();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8a();
    virtual void Unk8b();
    virtual TESNPC* GetNPC();
    char pad8[0x18];
    BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    T* m_pObject;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct FUN_140d41c00_lambda {
    bool* pbResult;
    BSContainer::ForEachResult lambda_ac06c835_op_call(BSPointerHandle<Actor>& aActor) const;
};

BSContainer::ForEachResult FUN_140d41c00_lambda::lambda_ac06c835_op_call(BSPointerHandle<Actor>& aActor) const
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aActor, spactor);
    *pbResult = spactor.m_pObject && spactor.m_pObject->GetNPC() && !spactor.m_pObject->GetNPC()->IsFlagSet();
    return *pbResult ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140d41c00

// @f4 0x140d41f20
// RegisterBSAsFromPluginFile   main.cpp:7054
namespace f4m_140d41f30 {
// src: PC_PDB_2019 0x141b41fe0 (QString)
class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

// The out-of-line constructors and destructors of the array bases (see BSTArray.h).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::InitialReserve
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, sizeof(T));
    }

    ~BSTArray()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    class iterator {
    public:
        explicit iterator(T* item) : item(item) {}
        T& operator*() const { return *item; }
        iterator& operator++() { ++item; return *this; }
        bool operator!=(const iterator& other) const { return item != other.item; }

    private:
        T* item;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }};

// src: PC_PDB_2019 0x140046610
namespace PluginsFile {
    void CollectFiles(BSTArray<BSFixedString, BSTArrayHeapAllocator>& files, bool activeOnly);
}

// src: PC_PDB_2019 0x14011d180
class TESDataHandler {
public:
    static void RegisterBaseArchivesForFile(const char* fileName);
};

// Registers the base archives of every plugin file.
void RegisterBSAsFromPluginFile_f()
{
    BSTArray<BSFixedString, BSTArrayHeapAllocator> files(32);
    PluginsFile::CollectFiles(files, true);
    for (BSFixedString& file : files) {
        TESDataHandler::RegisterBaseArchivesForFile(file.QString());
    }
}
}   // namespace f4m_140d41f30

// @f4 0x140d431f0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_5101354cb9e0de3d76238df520e8ff89> >   bstarray.h:614
namespace f4m_140d43200 {
struct Cell {
    uint8_t pad0[0x44];
    uint8_t state;
};

struct ObjectRef {
    void** vtable;
    uint8_t pad8[0xb0];
    Cell* cell;
    uint8_t padc0[0x4a];
    uint8_t flag;
};

struct RefIterator {
    ObjectRef** ptr;

    RefIterator(ObjectRef** p) : ptr(p) {}
    ~RefIterator() {}

    bool operator!=(const RefIterator& other) const {
        return ptr != other.ptr;
    }

    RefIterator& operator++() {
        ++ptr;
        return *this;
    }

    ObjectRef*& operator*() const {
        return *ptr;
    }
};

struct RefArray {
    ObjectRef** data;
    uint8_t pad8[0x8];
    uint32_t size;

    bool empty() const { return size == 0; }
    RefIterator begin() const { return RefIterator(empty() ? 0 : data); }
    RefIterator end() const { return RefIterator(empty() ? 0 : data + size); }
};

static inline bool AlwaysTrue() {
    return true;
}

extern uint32_t Main_iSceneIsComplex;
extern void BSTArray_RemoveFast(RefArray* arr, uint32_t index, uint32_t count);
extern void BSTArray_Remove(RefArray* arr, uint32_t index, uint32_t count);

void BSTArray_ConditionalRemove(RefArray* arr, void*, bool removeFast) {
    RefIterator it = arr->begin();
    while (AlwaysTrue() && it != arr->end()) {
        if (*it && (((void* (*)(ObjectRef*))(*it)->vtable[0x460 / 8])(*it) != 0 || (*it)->flag == 1) && (*it)->cell) {
            if ((*it)->cell->state == 8) {
                ++Main_iSceneIsComplex;
            }
            ++it;
        } else {
            uint32_t index = (uint32_t)(it.ptr - arr->data);
            if (removeFast) {
                BSTArray_RemoveFast(arr, index, 1);
                if (arr->empty()) {
                    it.ptr = 0;
                } else {
                    it.ptr = arr->data + index;
                }
            } else {
                BSTArray_Remove(arr, index, 1);
                if (arr->empty()) {
                    it.ptr = 0;
                } else {
                    it.ptr = arr->data + index;
                }
            }
        }
    }
}
}   // namespace f4m_140d43200

// @f4 0x140d43930
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::FindStartingWorld>   tesdatahandler.h:384
namespace f4m_140d43940 {
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::FindStartingWorld>
// src: PC_PDB_2019 0x140d43940
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const char* apString) throw();
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
    void* pData;
};

class TESForm
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetFormEditorID() const throw(); // slot 58 (+0x1d0)
};

template <class T> class Array_140d43940 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : (T*)data; }
    T* end() { return size == 0 ? NULL : (T*)data + size; }
};

namespace {
struct FindStartingWorld
{
    TESForm* pWorld;
    BSFixedString kName;
    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        BSFixedString kEditorID;
        kEditorID = apForm->GetFormEditorID();
        if (kEditorID == kName)
        {
            pWorld = apForm;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }
};
}

class TESDataHandler
{
public:
    char pad[0x68];
    Array_140d43940<TESForm*> formArrays[0x80]; // +0x68
    template <class F> void ForEachFormOfType(int aeType, F& arFunctor);
};

template <class F> void TESDataHandler::ForEachFormOfType(int aeType, F& arFunctor)
{
    Array_140d43940<TESForm*>& arr = formArrays[aeType];
    for (TESForm** it = arr.begin(), **last = arr.end(); it != last; ++it)
    {
        if (*it)
        {
            if (arFunctor(*it) == BSContainer::kStop)
                break;
        }
    }
}

template void TESDataHandler::ForEachFormOfType<FindStartingWorld>(int, FindStartingWorld&);
}   // namespace f4m_140d43940

// @f4 0x140d43a40
// BSTSingletonSDM<PlayerRegionState,BSTSingletonSDMOpStaticBuffer>::InitSDM<NiPointer<PlayerCharacter> >   bstsingleton.h:186
namespace f4m_140d43a50 {
// src: PC_PDB_2019 0x140d43a50

class NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    virtual void Unused();
    virtual void DeleteThis();

    volatile long m_refCount;
};

class PlayerCharacter
{
public:
    unsigned char m_reserved[0x20];
    NiRefObject m_refObject;
};

template <class T>
class NiPointer
{
public:
    NiPointer(NiPointer const& aCopy)
    {
        T* pObject = aCopy.mpObject;
        if (pObject)
            pObject->m_refObject.IncRefCount();

        mpObject = pObject;
    }

    ~NiPointer()
    {
        if (mpObject)
            mpObject->m_refObject.DecRefCount();
    }

    T* mpObject;
};

class PlayerRegionState;

template <class T>
class BSTSingletonSDMOpStaticBuffer
{
public:
    template <class Arg>
    static T* Create(Arg aArg);
};

template <class T, template <class> class Op>
class BSTSingletonSDM
{
public:
    template <class Arg>
    static void InitSDM(Arg aArg);
};

extern PlayerRegionState* DAT_1458d3300;

template <class T, template <class> class Op>
template <class Arg>
void BSTSingletonSDM<T, Op>::InitSDM(Arg aArg)
{
    Arg pArg = aArg;

    if (!DAT_1458d3300)
        DAT_1458d3300 = Op<T>::Create(pArg);
}

template void BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer>::InitSDM<NiPointer<PlayerCharacter> >(
    NiPointer<PlayerCharacter>);
}   // namespace f4m_140d43a50

// @f4 0x140d51860
// PathManagerPositionPlayerAdapter::ProcessEvent   main.cpp:1878
namespace f4m_140d51870 {
struct PositionPlayerEvent
{
    enum EVENT_TYPE : int;
    EVENT_TYPE eType;
};

template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue };

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

// Only the first of its five sink bases is needed here.
class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

class BSPathManager
{
public:
    BSPathManager();
    static BSPathManager* QInstance();
    void CompleteAllBackgroundPaths();

    // Layout from the constructor (0x1424a4830): it clears 0x00, 0x08, 0x10 and the flag at 0x19.
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint8_t uiUnknown18;
    bool bUnknown19; // set on event type 1, cleared on type 2; meaning unknown
};

extern BSPathManager DAT_1458cd0a8;
extern unsigned int DAT_1458cd0c8;
void QInstance_2_destroy_instance();

inline BSPathManager* BSPathManager::QInstance()
{
    if (!(DAT_1458cd0c8 & 1))
    {
        DAT_1458cd0c8 |= 1;
        new (&DAT_1458cd0a8) BSPathManager;
        atexit(QInstance_2_destroy_instance);
    }
    return &DAT_1458cd0a8;
}

// Memory-context guard name is inferred.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x140d51870
BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(
    const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*)
{
    MemoryContextScope context(71);
    if (arEvent.eType == 1)
    {
        BSPathManager::QInstance()->bUnknown19 = true;
    }
    else if (arEvent.eType == 2)
    {
        BSPathManager::QInstance()->CompleteAllBackgroundPaths();
        BSPathManager::QInstance()->bUnknown19 = false;
    }
    return kContinue;
}
}   // namespace f4m_140d51870
