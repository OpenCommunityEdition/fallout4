#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include <new>
#include <limits.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSFaceGenAnimationData.h"

// @f4 0x1400f4420
// AddCellGrassTask::CreateGrassLoadTaskForCell   tes.cpp:10464
namespace f4m_1400f4420 {
class TESObjectLAND;
class IOTask;
class IOManager;
class TESObjectCELL;
class AddCellGrassTask;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { T* p = m_pObject; if (p && _InterlockedDecrement((long*)&p->m_uiRefCount) == 0) delete p; }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject) _InterlockedIncrement((long*)&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && pOld->DecRef() == 0) delete pOld;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class ExtraDataList
{
public:
    void GetAddGrassTask(NiPointer<AddCellGrassTask>& arspTask);
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectCELL
{
public:
    char _pad00[0x48];
    BSTSmartPointer<ExtraDataList> spExtraList; // +0x48
    char _pad50[0xf0 - 0x50];

    void GetDataXandY(int& arX, int& arY) const;
    TESObjectLAND* GetLand();
    void SetAddGrassTask(AddCellGrassTask* apTask);
};

class TESObjectLAND
{
public:
    void PreloadGrassData(class QueuedFile* apTask);
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_4 = 4 };

class IOTask
{
public:
    virtual ~IOTask();
    char _pad08[0x28];
    void IncRef() { _InterlockedIncrement((long*)&m_uiRefCount); }
    unsigned int DecRef() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); return uiCount; }
    unsigned int m_uiRefCount; // +0x30
    char _pad34[0x4];
};

class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    char _pad38[0x60 - 0x38];
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

extern IOManager* pIOManager;

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class AddCellGrassTask : public QueuedFile
{
public:
    AddCellGrassTask(TESObjectCELL& arCell) : QueuedFile(IO_TASK_PRIORITY_4, 0, true), rCell(arCell), bCancel(false)
    {
        arCell.GetDataXandY(x, y);
    }
    void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    // src: PC_PDB_2019 0x1400f4420
    static void CreateGrassLoadTaskForCell(TESObjectCELL& arCell);

    TESObjectCELL& rCell; // +0x60
    int x;                // +0x68
    int y;                // +0x6C
    bool bCancel;         // +0x70
};

// src: PC_PDB_2019 0x1400f4420
void AddCellGrassTask::CreateGrassLoadTaskForCell(TESObjectCELL& arCell)
{
    NiPointer<AddCellGrassTask> sptask;
    arCell.spExtraList->GetAddGrassTask(sptask);
    if (!sptask)
    {
        MemoryContextScope kScope(0x20);
        sptask = new AddCellGrassTask(arCell);
        arCell.SetAddGrassTask(sptask);
        arCell.GetLand()->PreloadGrassData(sptask);
        pIOManager->AddTask(sptask);
    }
}
}   // namespace f4m_1400f4420

// @f4 0x1400f4670
// LoadingStatusChanged::RegisterForEvent   tes.cpp:487
namespace f4m_1400f4670 {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace LoadingStatusChanged {
// class key unknown (no RTTI)
class Event;
}

// src: RTTI
template <>
class BSTEventSource<LoadingStatusChanged::Event> {
public:
    // BSTEventSource<LoadingStatusChanged::Event>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_RegisterSink(BSTEventSink<LoadingStatusChanged::Event>* sink);
};

// LoadingStatusChanged::QEventSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<LoadingStatusChanged::Event>* LoadingStatusChanged_QEventSource();

namespace LoadingStatusChanged {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForEvent(BSTEventSink<LoadingStatusChanged::Event>* sink)
{
    MemoryContextScope context(7);
    LoadingStatusChanged_QEventSource()->BSTEventSource_RegisterSink(sink);
}

}
}   // namespace f4m_1400f4670

// @f4 0x1400f4700
// TES::TES   tes.cpp:622
namespace f4m_1400f4700 {
#define BSTARRAY_SPECIAL_MEMBERS

class NiNode;
class TESObjectCELL;
class NiDirectionalLight : public NiRefObject { };
class NiFogProperty;
class NiTexture : public NiRefObject { };
class QueuedFile : public NiRefObject { };
class ImageSpaceModifierInstance : public NiRefObject { };
class TESActorBase;
class TESWorldSpace;
class TESRegion;
class NavMeshInfoMap;
class GridDistantArray;
class GridCellArray;
class bhkNPCollisionObject;
class bhkNPCollisionObjectBase;
namespace bhkWorldNS {
struct ObjectRecData;
}
// The callback slots hold TESObjectREFR::TransChangeCallback and TESObjectREFR::FilteredAddObject.
extern void TESObjectREFR_TransChangeCallback(bhkNPCollisionObjectBase*, unsigned);
extern void TESObjectREFR_FilteredAddObject(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);
namespace BSResource {
namespace Archive2 {
    class StreamOpenedEvent;
}
}
struct PositionPlayerEvent;
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p = 0)
    {
        if (p)
            p->IncRefCount();
        m_pObject = p;
    }
    NiPointer(const NiPointer& rhs)
        : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    NiPointer& operator=(T* p)
    {
        T* old = m_pObject;
        if (old != p) {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
class Sun {
public:
    char skyObject[0x38];
    NiDirectionalLight* spLight;
};
class Sky {
public:
    char skyState[0x80];
    Sun* pSun;
    NiFogProperty* GetFog() const;
};
class LoadedAreaBound : public NiRefObject {
public:
    char bounds[0x40];
    LoadedAreaBound();
    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }
};
class IOManager {
public:
    char ioState[0x1480];
    IOManager();
    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};
class ModelLoader {
public:
    ModelLoader();
};
class TESDataHandler {
public:
    TESDataHandler();
    bool BuildFileList(const char*);
};
class BGSSaveLoadGame {
public:
    static void Create();
};
class ExteriorCellLoader {
public:
    static void Initialize();
};
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<GameSettingCollection> fDebrisMaxVelocity;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<INISettingCollection> fMaxPickTime;
extern SettingT<INISettingCollection> fMaxPickTimeVATS;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<GameSettingCollection> fPhysicsDamage1Mass;
extern SettingT<INISettingCollection> fFadeInThreshold;
extern SettingT<INISettingCollection> fFadeOutThreshold;
extern SettingT<INISettingCollection> fFadeInTime;
extern SettingT<INISettingCollection> fFadeOutTime;
extern SettingT<INISettingCollection> fDistanceMultiplier;
extern IOManager* pIOManager;
extern ModelLoader* DAT_1458cee90;
extern TESDataHandler* DAT_1458cf080;
extern char DAT_1458d1b20[], DAT_1458d0b00[];
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
public:
    unsigned previous;
    MemoryContext(unsigned context)
        : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContext() { etMemContextS = previous; }
};
template <class A, class B> struct BSTTuple {
    A first;
    B second;
};
class ActiveModifierList : public BSSimpleList<NiPointer<ImageSpaceModifierInstance>> {
public:
    ActiveModifierList() { m_pkNext = 0; }
};
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~TES();
    struct ParticleObjectCache;
    TES(const char* apPathname, NiNode* apRoot, NiNode* apLODLandRoot, Sky* apSky,
        NiNode* apLODWaterRoot);
    static void InitFadeOutMultipliers();
    static void RangedNodeVisibilityChangedCB(NiNode*, bool);
    void InitGridCellArray(bool);
    void InitExteriorBuffer();
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    ActiveModifierList listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator> DeadCount;
    NiPointer<QueuedFile> spPreloadedAddonNodes;
    NiPointer<NiTexture> BloodDecalPreload1;
    NiPointer<QueuedFile> spPreloadedForms;
    NiPointer<QueuedFile> spPreloadedDefaultModels;
    TES::ParticleObjectCache* pParticleCacheHead;
    unsigned int iPlaceableWaterCount;
    NavMeshInfoMap* pNavMeshInfoMap;
    NiPointer<LoadedAreaBound> spLoadedAreaBound;
};
extern void BSResource_RegisterArchiveStreamOpenedEventSink(BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*);
extern unsigned NiObjectNET_ms_eCopyType;
static unsigned DAT_1458d08ec;  // preloadCells
extern void (*bhkWorld_pRecFunctionA)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);
extern void (*bhkNPCollisionObjectBase_pTransChangeFunc)(bhkNPCollisionObjectBase*, unsigned);
extern void (*BSRangeNode_pVisibilityChangedCB)(NiNode*, bool);
extern bool bhkWorld_bAddBipedWhenKeyframed;
extern float DAT_146542c3c, DAT_143851ee8, bhkWorld_fMaxPickTime, bhkWorld_fMaxPickTimeVATS;
extern float bhkCharacterController_fMoveLimitMass, bhkCharacterController_fMultipleStepSpeedSquared, bhkCharacterController_fMinHurtfulMass;
extern const float DAT_142c4b1f0;

extern float DAT_1438c4e30, DAT_1438c4e34, BSFadeNode_fFadeInAlphaThreshold, BSFadeNode_fFadeOutAlphaThreshold, BSFadeNode_fFadeInTime, BSFadeNode_fFadeOutTime,
    BSFadeNode_fDistanceMultiplier;
inline void* operator new[](size_t size) throw()
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x1400f4700
TES::TES(
    const char* apPathname, NiNode* apRoot, NiNode* apLODLandRoot, Sky* apSky, NiNode* apLODWaterRoot)
    : pGridDistantA()
    , pGridCellA()
    , pObjRoot()
    , pLODLandRoot()
    , pObjLODWaterRoot()
    , pObjLight()
    , pObjFog()
    , iCurrentGridX()
    , iCurrentGridY()
    , iCurrentQueuedX()
    , iCurrentQueuedY()
    , pInteriorCell()
    , pInteriorBuffer()
    , pExteriorBuffer()
    , iTempInteriorBufferSize()
    , iTempExteriorBufferSize()
    , iSaveGridX()
    , iSaveGridY()
    , pfnTACCallbackFunc()
    , pTACCallbackData()
    , pTACRegionFilter()
    , pSky()
    , listActiveImageSpaceModifiers()
    , iTotalToLoad()
    , iLoaded()
    , CellCaptureStartTime()
    , bDisablePercentageUpdate()
    , bShowLANDborders()
    , bFadeWhenLoading()
    , bForceUpdateMultiBoundExterior()
    , bCollisionBoxes()
    , bRunningCellTests()
    , bRunningCellTests2()
    , bRunningGraphicsTests()
    , bRunningCellListGraphicsTests()
    , bRunningSubmergedObjectTest()
    , bAllowUnusedPurge()
    , fCell_delta_x()
    , fCell_delta_y()
    , pWorldSpace()
    , DeadCount()
    , spPreloadedAddonNodes()
    , BloodDecalPreload1()
    , spPreloadedForms()
    , spPreloadedDefaultModels()
    , pParticleCacheHead()
    , iPlaceableWaterCount()
    , pNavMeshInfoMap()
    , spLoadedAreaBound()
{
    MemoryContext worldContext(0x56);
    BSResource_RegisterArchiveStreamOpenedEventSink(this);
    bhkWorld_pRecFunctionA = &TESObjectREFR_FilteredAddObject;
    NiObjectNET_ms_eCopyType = 1;
    DAT_146542c3c = fDebrisMaxVelocity.uValue.f;
    DAT_143851ee8 = fDebrisMinExtent.uValue.f;
    bhkWorld_fMaxPickTime = fMaxPickTime.uValue.f;
    bhkWorld_fMaxPickTimeVATS = fMaxPickTimeVATS.uValue.f;
    bhkWorld_bAddBipedWhenKeyframed = bAddBipedWhenKeyframed.uValue.b;
    bhkCharacterController_fMoveLimitMass = fHavokMoveLimitMass.uValue.f;
    bhkCharacterController_fMultipleStepSpeedSquared = fCharacterControllerMultipleStepSpeed.uValue.f
        * fCharacterControllerMultipleStepSpeed.uValue.f;
    bhkCharacterController_fMinHurtfulMass = fPhysicsDamage1Mass.uValue.f;
    InitFadeOutMultipliers();
    DAT_1438c4e30 = 0.f;
    DAT_1438c4e34 = DAT_142c4b1f0;
    bhkNPCollisionObjectBase_pTransChangeFunc = &TESObjectREFR_TransChangeCallback;
    BSFadeNode_fFadeOutAlphaThreshold = fFadeOutThreshold.uValue.f;
    BSFadeNode_fFadeInAlphaThreshold = fFadeInThreshold.uValue.f;
    BSFadeNode_fFadeInTime = fFadeInTime.uValue.f;
    BSFadeNode_fFadeOutTime = fFadeOutTime.uValue.f;
    BSFadeNode_fDistanceMultiplier = fDistanceMultiplier.uValue.f;
    InitGridCellArray(true);
    {
        MemoryContext loaderContext(0xe);
        ExteriorCellLoader::Initialize();
        pIOManager = new IOManager();
        if (!DAT_1458cee90)
            DAT_1458cee90 = new (DAT_1458d1b20) ModelLoader();
    }
    if (!DAT_1458cf080)
        DAT_1458cf080 = new (DAT_1458d0b00) TESDataHandler();
    DAT_1458cf080->BuildFileList(apPathname);
    BGSSaveLoadGame::Create();
    if (iInteriorBufferSize.uValue.i < 1u)
        iInteriorBufferSize.uValue.i = 1;
    if (iInteriorBufferSize.uValue.i) {
        pInteriorBuffer = new TESObjectCELL*[static_cast<unsigned>(iInteriorBufferSize.uValue.i)];
        InitExteriorBuffer();
        for (unsigned i = 0; i < (unsigned)iInteriorBufferSize.uValue.i; ++i)
            pInteriorBuffer[i] = 0;
    }
    iTempInteriorBufferSize = iTempExteriorBufferSize = 0;
    iCurrentGridX = INT_MAX;
    iCurrentGridY = INT_MAX;
    iCurrentQueuedX = INT_MAX;
    iCurrentQueuedY = INT_MAX;
    iSaveGridX = INT_MAX;
    iSaveGridY = INT_MAX;
    pObjRoot = apRoot;
    pLODLandRoot = apLODLandRoot;
    pObjLODWaterRoot = apLODWaterRoot;
    pSky = apSky;
    pObjLight = pSky && pSky->pSun ? NiPointer<NiDirectionalLight>(pSky->pSun->spLight)
                                   : NiPointer<NiDirectionalLight>();
    pObjFog = pSky ? pSky->GetFog() : 0;
    pWorldSpace = 0;
    pParticleCacheHead = 0;
    bFadeWhenLoading = true;
    const unsigned gridCount = uGridsToLoad.uValue.u * uGridsToLoad.uValue.u;
    bShowLANDborders = false;
    bRunningCellTests = bRunningCellTests2 = false;
    bAllowUnusedPurge = true;

    pNavMeshInfoMap = 0;
    DAT_1458d08ec = DAT_1458d08ec < gridCount ? gridCount : DAT_1458d08ec;
    BSRangeNode_pVisibilityChangedCB = &TES::RangedNodeVisibilityChangedCB;
    spLoadedAreaBound = new LoadedAreaBound();
    pTACRegionFilter = 0;
}
}   // namespace f4m_1400f4700

// @f4 0x1400f4cc0
// TES::~TES   tes.cpp:795
namespace f4m_1400f4cc0 {
// TES::~TES: shuts down the world state (cells, sky, water, loaded areas) and frees the members.

extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
struct PositionPlayerEvent;

template <class Event> class BSTEventSource;
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Reference count at +0x30, deleting destructor in slot 0.
struct SharedObject_FUN_1400f4cc0 {
    virtual void DeleteSelf(uint32_t flags);
    void* unk08[5];
    uint32_t refCount;
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            DeleteSelf(1);
    }
};

struct SharedPtr_FUN_1400f4cc0 {
    SharedObject_FUN_1400f4cc0* ptr;
    ~SharedPtr_FUN_1400f4cc0()
    {
        SharedObject_FUN_1400f4cc0* p = ptr;
        if (p)
            p->DecRef();
    }
    void Reset()
    {
        SharedObject_FUN_1400f4cc0* p = ptr;
        if (p) {
            ptr = 0;
            p->DecRef();
        }
    }
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement((long*)&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
    uint32_t refCount;
};

struct NiPtr_FUN_1400f4cc0 {
    NiRefObject* ptr;
    NiPtr_FUN_1400f4cc0() : ptr(0) {}
    NiPtr_FUN_1400f4cc0& operator=(const NiPtr_FUN_1400f4cc0& other)
    {
        if (ptr != other.ptr) {
            NiRefObject* old = ptr;
            ptr = other.ptr;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    ~NiPtr_FUN_1400f4cc0()
    {
        NiRefObject* p = ptr;
        if (p)
            p->DecRefCount();
    }
    void Reset()
    {
        NiRefObject* p = ptr;
        if (p) {
            ptr = 0;
            p->DecRefCount();
        }
    }
};

struct List_FUN_140106170 {
    ~List_FUN_140106170();
    NiPtr_FUN_1400f4cc0 item;
    List_FUN_140106170* next;
};

static inline void FreeNode(List_FUN_140106170*& node)
{
    if (node) {
        node->~List_FUN_140106170();
        HeapFree(node);
    }
}

struct Array_FUN_1400f4cc0 : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~Array_FUN_1400f4cc0()
    {
        Clear();
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(this));
    }
};

struct Owned_FUN_1400f4cc0 {
    virtual void DeleteSelf(uint32_t flags);
    virtual void Detach();
};

struct Renderer_FUN_145aa4388 {
    struct VTable {
        void* unk[0x88];
        void (*SetState)(Renderer_FUN_145aa4388* self, int a, bool b);
    }* vtbl;
};

struct Main_FUN_1458cf080 {
    uint8_t unk0000[0x100d];
    bool resetPending;
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~TES();
    virtual int ProcessEvent(const BSResource::Archive2::StreamOpenedEvent& event, BSTEventSource<BSResource::Archive2::StreamOpenedEvent>* source);
    virtual int ProcessEvent(const PositionPlayerEvent& event, BSTEventSource<PositionPlayerEvent>* source);

    void* pGridDistantA;                    // 010
    Owned_FUN_1400f4cc0* pGridCellA;        // 018
    void* pObjRoot;                         // 020
    void* pLODLandRoot;                     // 028
    void* pObjLODWaterRoot;                 // 030
    void* pObjLight;                        // 038
    void* pObjFog;                          // 040
    int32_t iCurrentGridX;                  // 048
    int32_t iCurrentGridY;                  // 04C
    int32_t iCurrentQueuedX;                // 050
    int32_t iCurrentQueuedY;                // 054
    void* pInteriorCell;                    // 058
    void** pInteriorBuffer;                 // 060
    void** pExteriorBuffer;                 // 068
    uint32_t iTempInteriorBufferSize;       // 070
    uint32_t iTempExteriorBufferSize;       // 074
    int32_t iSaveGridX;                     // 078
    int32_t iSaveGridY;                     // 07C
    void* pfnTACCallbackFunc;               // 080
    void* pTACCallbackData;                 // 088
    void* pTACRegionFilter;                 // 090
    void* pSky;                             // 098
    List_FUN_140106170 listActiveImageSpaceModifiers;   // 0A0
    uint32_t iTotalToLoad;                  // 0B0
    uint32_t iLoaded;                       // 0B4
    uint64_t CellCaptureStartTime;          // 0B8
    bool bDisablePercentageUpdate;          // 0C0
    bool bShowLANDborders;                  // 0C1
    bool bFadeWhenLoading;                  // 0C2
    bool bForceUpdateMultiBoundExterior;    // 0C3
    bool bCollisionBoxes;                   // 0C4
    bool bRunningCellTests;                 // 0C5
    bool bRunningCellTests2;                // 0C6
    bool bRunningGraphicsTests;             // 0C7
    bool bRunningCellListGraphicsTests;     // 0C8
    bool bRunningSubmergedObjectTest;       // 0C9
    bool bAllowUnusedPurge;                 // 0CA
    float fCell_delta_x;                    // 0CC
    float fCell_delta_y;                    // 0D0
    void* pWorldSpace;                      // 0D8
    Array_FUN_1400f4cc0 DeadCount;          // 0E0
    SharedPtr_FUN_1400f4cc0 spPreloadedAddonNodes;      // 0F8
    NiPtr_FUN_1400f4cc0 BloodDecalPreload1;             // 100
    SharedPtr_FUN_1400f4cc0 spPreloadedForms;           // 108
    SharedPtr_FUN_1400f4cc0 spPreloadedDefaultModels;   // 110
    void* pParticleCacheHead;               // 118
    uint32_t iPlaceableWaterCount;          // 120
    void* pNavMeshInfoMap;                  // 128
    NiPtr_FUN_1400f4cc0 spLoadedAreaBound;  // 130
};

extern Main_FUN_1458cf080* DAT_1458cf080;
extern void* BSRangeNode_pVisibilityChangedCB;
extern Renderer_FUN_145aa4388* pPlayer;
extern void* DAT_1458cee98;
extern uint32_t DAT_1436d4870;
extern void* DAT_1458d0880;
extern void* DAT_1458d0890;
extern void* BSShaderManager_St[5];
extern void* DAT_1458d0ab0;
extern void* DAT_1458d0ab8;
extern Owned_FUN_1400f4cc0* pIOManager;
extern void* DAT_1458cee90;
extern Array_FUN_1400f4cc0* BGSDefaultObject_pAllObjectsA;

void ResetParticleUpdates();
void ExteriorCellLoader_Release();
void ProcessLists_UnloadAllActorPermanentMagic(void* a);
void BGSWaterCollisionManager_SetAllEnabled(void* a);
void TESWorldSpace_ClearPortalGraph(void* a);
void GridCellArray_EnableQueuedCellAttachDetach(Owned_FUN_1400f4cc0* a, bool b);
void TESObjectLAND_ClearLandShaderBuffers();
void TES_FreeExteriorBuffer(TES* tes, void* a, void* b);
bool TES_IsInteriorBuffered(TES* tes, void* cell);
void TESDataHandler_UnloadCell(Main_FUN_1458cf080* m, void* cell);
bool TESObjectCELL_IsRefListLocked(void* cell);
void BSFaceGenManager_ClearModelCache(void* a);
void BSTreeManager_RemoveAllTrees(void* a);
void TES_CleanupTemporaryParticleCache(TES* tes);
void ShadowSceneNode_RemoveAllLights(void* a);
void ShadowSceneNode_ProcessQueuedLights(void* a, void* b);
void TESWaterSystem_DisableWaterSystem(void* a, bool b, bool c);
void DeferredDeleter_EnableDeferredDeleter(void* a);
void DeferredDeleter_DeleteAll();
void NiObjectGarbage_ClearAll(void* a);
void TESDataHandler_ClearData(Main_FUN_1458cf080* m);
void TESWaterSystem_dtor(void* a);
void BGSAutoWater_dtor(void* a);
void IOManager_Pause(void* a);
void ModelLoader_dtor(void* a);
void BGSSaveLoadGame_Destroy();
void BGSSaveLoadManager_Destroy();
void TESObjectCELL_KillSDM();
void TESQuest_KillSDM();
void TESDataHandler_dtor(Main_FUN_1458cf080* m);
void TESNPC_ClearThreadLocalStorage();
void BSResource_UnregisterArchiveStreamOpenedEventSink(BSTEventSink<BSResource::Archive2::StreamOpenedEvent>* sink);

// Switches the thread's memory context and remembers the previous one.
struct ContextSave_FUN_1400f4cc0 {
    uint32_t old;
    explicit ContextSave_FUN_1400f4cc0(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
};


// src: PC_PDB_2019 0x1400f4cc0
TES::~TES()
{
    uint32_t i;
    {
    ContextSave_FUN_1400f4cc0 outer(0x56);
    ResetParticleUpdates();
    BSRangeNode_pVisibilityChangedCB = 0;
    DAT_1458cf080->resetPending = true;
    {
        ContextSave_FUN_1400f4cc0 saved(0xe);
        ExteriorCellLoader_Release();
        saved.Restore();
    }
    pPlayer->vtbl->SetState(pPlayer, 0, true);
    pObjFog = 0;
    pObjLight = 0;
    pSky = 0;
    ProcessLists_UnloadAllActorPermanentMagic(DAT_1458cee98);
    BGSWaterCollisionManager_SetAllEnabled(0);
    if (pWorldSpace)
        TESWorldSpace_ClearPortalGraph(pWorldSpace);
    if (DAT_1458cf080) {
        Owned_FUN_1400f4cc0* cells = pGridCellA;
        GridCellArray_EnableQueuedCellAttachDetach(cells, false);
        pGridCellA->Detach();
        TESObjectLAND_ClearLandShaderBuffers();
        GridCellArray_EnableQueuedCellAttachDetach(cells, true);
    }
    TES_FreeExteriorBuffer(this, 0, 0);
    void* cell = pInteriorCell;
    if (cell && !TES_IsInteriorBuffered(this, cell))
        TESDataHandler_UnloadCell(DAT_1458cf080, cell);
    for (i = 0; i < DAT_1436d4870; ++i) {
        if (pInteriorBuffer[i] && !TESObjectCELL_IsRefListLocked(pInteriorBuffer[i])) {
            TESDataHandler_UnloadCell(DAT_1458cf080, pInteriorBuffer[i]);
            pInteriorBuffer[i] = 0;
        }
    }
    pInteriorCell = 0;
    bFadeWhenLoading = true;
    {
        ContextSave_FUN_1400f4cc0 saved(0x57);
        DeadCount.Clear();
        saved.Restore();
    }
    BSFaceGenManager_ClearModelCache(DAT_1458d0880);
    BSTreeManager_RemoveAllTrees(DAT_1458d0890);
    TES_CleanupTemporaryParticleCache(this);
    spPreloadedDefaultModels.Reset();
    BloodDecalPreload1.Reset();
    spPreloadedAddonNodes.Reset();
    spPreloadedForms.Reset();
    DAT_1458cf080->resetPending = true;
    void** entry = BSShaderManager_St;
    for (size_t n = 5; n; --n) {
        if (*entry) {
            ShadowSceneNode_RemoveAllLights(*entry);
            ShadowSceneNode_ProcessQueuedLights(*entry, 0);
        }
        ++entry;
    }
    TESWaterSystem_DisableWaterSystem(DAT_1458d0ab0, true, true);
    DeferredDeleter_EnableDeferredDeleter(0);
    DeferredDeleter_DeleteAll();
    NiObjectGarbage_ClearAll(0);
    TESDataHandler_ClearData(DAT_1458cf080);
    {
        ContextSave_FUN_1400f4cc0 saved(0x22);
        if (DAT_1458d0ab0) {
            TESWaterSystem_dtor(DAT_1458d0ab0);
            DAT_1458d0ab0 = 0;
        }
        if (DAT_1458d0ab8) {
            BGSAutoWater_dtor(DAT_1458d0ab8);
            DAT_1458d0ab8 = 0;
        }
        saved.Restore();
    }
    IOManager_Pause(pIOManager);
    {
        ContextSave_FUN_1400f4cc0 saved(0xe);
        if (DAT_1458cee90) {
            ModelLoader_dtor(DAT_1458cee90);
            DAT_1458cee90 = 0;
        }
        if (pIOManager)
            pIOManager->DeleteSelf(1);
        pIOManager = 0;
        saved.Restore();
    }
    if (pGridCellA)
        pGridCellA->DeleteSelf(1);
    BGSSaveLoadGame_Destroy();
    BGSSaveLoadManager_Destroy();
    spLoadedAreaBound.Reset();
    Array_FUN_1400f4cc0* worldArray = BGSDefaultObject_pAllObjectsA;
    if (worldArray) {
        worldArray->~Array_FUN_1400f4cc0();
        HeapFree(worldArray);
        BGSDefaultObject_pAllObjectsA = 0;
    }
    TESObjectCELL_KillSDM();
    TESQuest_KillSDM();
    if (DAT_1458cf080) {
        TESDataHandler_dtor(DAT_1458cf080);
        DAT_1458cf080 = 0;
    }
    HeapFree(pInteriorBuffer);
    HeapFree(pExteriorBuffer);
    List_FUN_140106170* head = &listActiveImageSpaceModifiers;
    while (head->next) {
        List_FUN_140106170* next = head->next->next;
        head->next->next = 0;
        List_FUN_140106170* node = head->next;
        FreeNode(node);
        head->next = next;
    }
    head->item.Reset();
    TESNPC_ClearThreadLocalStorage();
    BSResource_UnregisterArchiveStreamOpenedEventSink(this);
    outer.Restore();
    }
}
}   // namespace f4m_1400f4cc0

// @f4 0x1400f5370
// TES::InitializeWater   tes.cpp:913
namespace f4m_1400f5370 {
class TES;
class TES {
public:
    void InitializeWater();
};

extern int64_t DAT_1458d0ab0;
extern int64_t DAT_1458d0ab8;
extern uint8_t DAT_1458d2ef0;
extern uint8_t DAT_1458d3020;
extern __declspec(thread) uint32_t etMemContextS;
int64_t BGSAutoWater_ctor(uint8_t *);
int64_t TESWaterSystem_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1400f5370
void TES::InitializeWater()
{
    uint8_t *self = (uint8_t *)this;
    bool v3;

    v3 = DAT_1458d0ab0 == 0;
    MemoryContextScope ctx0(0x22);
    if (v3) {
        DAT_1458d0ab0 = TESWaterSystem_ctor((uint8_t *)&DAT_1458d2ef0);
    }
    if (DAT_1458d0ab8 == 0) {
        DAT_1458d0ab8 = BGSAutoWater_ctor((uint8_t *)&DAT_1458d3020);
    }
    return;
}
}   // namespace f4m_1400f5370

// @f4 0x1400f6590
// TES::UpdateLoadedAreaBound   tes.cpp:2877
namespace f4m_1400f6590 {
struct TES;

struct TES
{
    void UpdateLoadedAreaBound(bool);

    uint8_t unknown000[0x18];
    void* unknown018;
    uint8_t unknown020[0x28];
    int iCurrentGridX;
    int iCurrentGridY;
    uint8_t unknown050[0x8];
    void* unknown058;
    uint8_t unknown060[0xd0];
    void* unknown130;
};

void* TES_GetGridCellCell(TES*, int, int);  // TES::GetGridCellCell (src: PDB 1.10.155)
void LoadedAreaBound_Update(void*, void*, void*);  // LoadedAreaBound::Update (src: PDB 1.10.155)
void LoadedAreaBound_Clear(void*);  // LoadedAreaBound::Clear (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void TES::UpdateLoadedAreaBound(bool clearFirst)
{
    void* object;

    if (clearFirst)
    {
        LoadedAreaBound_Clear(this->unknown130);
    }
    object = this->unknown058;
    if (object == NULL)
    {
        if (this->iCurrentGridX == 0x7fffffff || this->iCurrentGridY == 0x7fffffff)
        {
            object = NULL;
        }
        else
        {
            object = TES_GetGridCellCell(this, this->iCurrentGridX, this->iCurrentGridY);
        }
    }
    LoadedAreaBound_Update(this->unknown130, object, this->unknown018);
}
}   // namespace f4m_1400f6590

// @f4 0x1400f6600
// TES::ResizeGrid   tes.cpp:2900
namespace f4m_1400f6600 {
// Grid cell stored in a GridCellArray; its first word is the cell reference.
struct GridCell {
    void* pCell;
};

// GridArray is the polymorphic base of GridCellArray.
struct GridArray {
    virtual ~GridArray();
    virtual bool SetCenter(int x, int y) = 0;
    int iCenterX;
    int iCenterY;
};

struct GridCellArray : public GridArray {
    GridCell* Get(unsigned int x, unsigned int y) const;
};

// Only the fields used by ResizeGrid are modelled.
struct TES {
    void* pBases[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;

    void ResizeGrid(unsigned int aiNewGridSize);
};

extern unsigned DAT_1436d9b50;
extern unsigned DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

void SettingHandlerMap_SettingUpdated(const Setting* setting);
void MemoryManager_UpdateInitState(void* state, void* counter);
void* MemoryManager_Allocate(void* manager, size_t size, unsigned int alignment, bool zero);
GridCellArray* GridCellArray_ctor(GridCellArray* self);
bool GridArray_SetCenter(GridArray* self, int x, int y);

// Marks the thread as resizing a grid and restores the previous marker on exit.
struct ScopedContext {
    ScopedContext() throw() : saved(etMemContextS) { etMemContextS = 86; }
    ~ScopedContext() throw() { etMemContextS = saved; }
    unsigned int saved;
};

// src: PC_PDB_2019 0x1400f6600
void TES::ResizeGrid(unsigned int aiNewGridSize) throw()
{
    ScopedContext context;
    unsigned int u = DAT_1436d9b50;
    TES* tes = this;

    if (u != aiNewGridSize)
    {
        DAT_1436d9b50 = aiNewGridSize;
        SettingHandlerMap_SettingUpdated(&uGridsToLoad);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x68, 0, false);
        GridCellArray* grid = memory ? GridCellArray_ctor(static_cast<GridCellArray*>(memory)) : nullptr;

        GridArray_SetCenter(grid, tes->pGridCellA->iCenterX, tes->pGridCellA->iCenterY);

        unsigned int v9;
        unsigned int v10;
        if (u < aiNewGridSize)
        {
            v9 = (aiNewGridSize - u) >> 1;
            v10 = 0;
        }
        else
        {
            v10 = (u - aiNewGridSize) >> 1;
            v9 = 0u - v10;
        }
        unsigned int v11 = u - v10;
        unsigned int v12 = v10;
        if (v10 < v11)
        {
            do
            {
                unsigned int v13 = v10;
                do
                {
                    GridCell* dst = grid->Get(v12 + v9, v13 + v9);
                    GridCell* src = tes->pGridCellA->Get(v12, v13++);
                    dst->pCell = src->pCell;
                    src->pCell = nullptr;
                } while (v13 < v11);
                ++v12;
            } while (v12 < v11);
            tes = this;
        }

        GridCellArray* oldGrid = tes->pGridCellA;
        if (oldGrid)
            delete oldGrid;
        tes->pGridCellA = grid;
    }
}
}   // namespace f4m_1400f6600

// @f4 0x1400f67a0
// TES::CleanUpUnusedTextures   tes.cpp:2399
namespace f4m_1400f67a0 {
void BSTextureDB_PurgeUnusedTextures(void* object);

// Reasoned: runs BSTextureDB_PurgeUnusedTextures (with no object) when either flag is set.
struct FUN_1400f67a0_Object
{
    void TES_CleanUpUnusedTextures(bool force);

    uint8_t unk00[0xca];
    bool    pending; // 0xca
};

void FUN_1400f67a0_Object::TES_CleanUpUnusedTextures(bool force)
{
    if (pending || force)
        BSTextureDB_PurgeUnusedTextures(NULL);
}
}   // namespace f4m_1400f67a0

// @f4 0x1400f67c0
// TES::UpdateCellAnimations   tes.cpp:3138
namespace f4m_1400f67c0 {
class MemoryManager;
class ScrapHeap;
class TaskQueue;

struct CameraSettings
{
    uint8_t unk000[0x31c];
    float yaw;    // 31C
    float pitch;  // 320
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern float fCellAppTime;
extern void* DAT_1458d0ad0;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_SetKeepPages(ScrapHeap* heap);
void ScrapHeap_ClearKeepPages(ScrapHeap* heap);
void BSWindModifier_SetWind(float yaw, float pitch);
void TESObjectCELL_UpdateManagedNodes(void* object, float delta);
void GridCellArray_UpdateManagedNodes(void* list, float delta, TaskQueue* queue);
void* TESWorldSpace_GetSkyCell(void* owner);
void BSJobs_JobList_AddJob(TaskQueue* queue, void (*callback)(), void* data, void* extra);
void UpdateManagedNodesJob();
void FOCollisionListener_DealObjectDamage(void* manager);

struct UpdateOwner
{
    uint8_t unk00[0x18];
    void* list;                // 18
    uint8_t unk20[0x58 - 0x20];
    void* override;            // 58
    uint8_t unk60[0x98 - 0x60];
    CameraSettings* camera;    // 98
    uint8_t unkA0[0xd8 - 0xa0];
    void* root;                // D8

    void TES_UpdateCellAnimations(TaskQueue* queue);
};

void UpdateOwner::TES_UpdateCellAnimations(TaskQueue* queue)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_SetKeepPages(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980));

    void* target = override;
    if (target)
    {
        BSWindModifier_SetWind(0.0f, 0.0f);
        TESObjectCELL_UpdateManagedNodes(target, fCellAppTime);
    }
    else
    {
        BSWindModifier_SetWind(camera->yaw, camera->pitch);
        GridCellArray_UpdateManagedNodes(list, fCellAppTime, queue);
        if (root)
        {
            void* object = TESWorldSpace_GetSkyCell(root);
            if (object)
            {
                if (queue)
                    BSJobs_JobList_AddJob(queue, UpdateManagedNodesJob, object, 0);
                else
                    TESObjectCELL_UpdateManagedNodes(object, fCellAppTime);
            }
        }
    }

    FOCollisionListener_DealObjectDamage(DAT_1458d0ad0);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_ClearKeepPages(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980));
}
}   // namespace f4m_1400f67c0

// @f4 0x1400f68f0
// TES::ClearAllCells   tes.cpp:3315
namespace f4m_1400f68f0 {
extern "C" void BGSWaterCollisionManager_SetAllEnabled(void* self);
extern "C" void TESWorldSpace_ClearPortalGraph(void* self);
extern "C" void GridCellArray_EnableQueuedCellAttachDetach(void* self, uint8_t flag);
extern "C" void TESObjectLAND_ClearLandShaderBuffers();
extern "C" void TES_FreeExteriorBuffer(void* self, uint8_t a, uint32_t b);
extern "C" bool TES_IsInteriorBuffered(void* self, void* cell);
extern "C" void TESDataHandler_UnloadCell(void* self, void* cell);
extern "C" void TES_FreeInteriorBuffer(void* self, uint8_t a);
extern "C" void* DAT_1458cf080;

struct Cls_1400f68f0 {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x38];
    void* unk58;
    uint8_t unk60[0x62];
    uint8_t unk_c2;
    uint8_t unk_c3[0x15];
    void* unk_d8;
};

extern "C" void TES_ClearAllCells(Cls_1400f68f0* self, uint8_t a, uint8_t b)
{
    if (a == 0) {
        BGSWaterCollisionManager_SetAllEnabled(nullptr);
    } else if (self->unk58 == nullptr) {
        goto skip;
    }
    if (self->unk_d8 != nullptr) {
        TESWorldSpace_ClearPortalGraph(self->unk_d8);
    }
skip:
    if (a == 0 || self->unk58 != nullptr) {
        if (DAT_1458cf080 != nullptr) {
            void* rbx = self->unk18;
            GridCellArray_EnableQueuedCellAttachDetach(rbx, 0);
            void** vtbl = *reinterpret_cast<void***>(self->unk18);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(self->unk18);
            TESObjectLAND_ClearLandShaderBuffers();
            GridCellArray_EnableQueuedCellAttachDetach(rbx, 1);
        }
    }
    TES_FreeExteriorBuffer(self, a, 0);
    void* rbx = self->unk58;
    if (rbx != nullptr && a == 0) {
        if (!TES_IsInteriorBuffered(self, rbx)) {
            TESDataHandler_UnloadCell(DAT_1458cf080, rbx);
        }
    }
    TES_FreeInteriorBuffer(self, a);
    self->unk_c2 = 1;
    if (a == 0 && b == 0) {
        self->unk58 = nullptr;
    }
}
}   // namespace f4m_1400f68f0

// @f4 0x1400f69f0
// TES::ClearOldestBufferedCell   tes.cpp:3368
namespace f4m_1400f69f0 {
class TESObjectCELL {
public:
    char formAndComponents[64];
    unsigned short cellFlags;
    unsigned short gameFlags;
    unsigned char cellState;
    void GetDataXandY(int&, int&) const;
    enum { kLoading = 3, kDetaching = 5, kAttachQueued = 6, kAttached = 8 };
    bool isAttached() const { int state = cellState; return state >= kAttachQueued && state <= kAttached; }
    bool isInUse() const { int state = cellState;
        if (state >= kLoading && state <= kDetaching) return false;
        return state >= kLoading && state <= kAttached; }
};
struct GridCell { TESObjectCELL* pCell; };
class GridCellArray {
public:
    virtual ~GridCellArray();
    virtual void DetachAll();
    int centerX, centerY;
    unsigned int gridSize;
    GridCell* Get(unsigned, unsigned) const;
    void EnableQueuedCellAttachDetach(bool);
};
class TESWorldSpace { public: void FreeLoadedWorldData(); };
class TESDataHandler { public: void UnloadCell(TESObjectCELL*); };
extern TESDataHandler* DAT_1458cf080;
extern TESObjectCELL** DAT_1458d0908;
extern BSTArrayBase DAT_1458d0918;
extern int DAT_1436d4870, DAT_1436d4888;
extern unsigned DAT_1436d9b50;
extern void TESObjectLAND_ClearLandShaderBuffers();
class TES {
public:
    void* eventSinks[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    void *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot, *pObjLight, *pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL *pInteriorCell, **pInteriorBuffer, **pExteriorBuffer;
    unsigned iTempInteriorBufferSize, iTempExteriorBufferSize;
    int iSaveGridX, iSaveGridY;
    char loadingState[88];
    TESWorldSpace* pWorldSpace;
    void SortExteriorBuffer();
    bool ClearOldestBufferedCell();
};
extern TES* tes_f;

// src: PC_PDB_2019 0x1400f69f0
bool TES::ClearOldestBufferedCell()
{
    TESObjectCELL* cell = 0;
    if (!pInteriorCell) {
        for (int i = DAT_1436d4870 - 1; i >= 0; --i) {
            if (pInteriorBuffer[i]) {
                cell = pInteriorBuffer[i];
                pInteriorBuffer[i] = 0;
                break;
            }
        }
        if (!cell) {
            SortExteriorBuffer();
            unsigned nmin = pGridCellA->gridSize * pGridCellA->gridSize;
            for (int i = DAT_1436d4888 - 1; unsigned(i) >= nmin; --i) {
                if (pExteriorBuffer[i]) {
                    if (!pExteriorBuffer[i] || !pExteriorBuffer[i]->isAttached()) {
                        cell = pExteriorBuffer[i];
                        pExteriorBuffer[i] = 0;
                    }
                    break;
                }
            }
        }
    } else {
        unsigned nmin = pGridCellA->gridSize * pGridCellA->gridSize;
        for (int i = DAT_1436d4888 - 1; unsigned(i) >= nmin; --i) {
            if (pExteriorBuffer[i] && !pExteriorBuffer[i]->isInUse()) {
                cell = pExteriorBuffer[i];
                pExteriorBuffer[i] = 0;
                break;
            }
        }
        if (!cell) {
            for (int i = DAT_1436d4870 - 1; i >= 0; --i) {
                if (pInteriorBuffer[i] && pInteriorBuffer[i] != pInteriorCell) {
                    cell = pInteriorBuffer[i];
                    pInteriorBuffer[i] = 0;
                    break;
                }
            }
        }
        if (!cell) {
            for (unsigned i = 0; i < nmin; ++i) {
                if (pExteriorBuffer[i] && !pExteriorBuffer[i]->isInUse()) {
                    cell = pExteriorBuffer[i];
                    pExteriorBuffer[i] = 0;
                    break;
                }
            }
        }
        if (cell && !(cell->cellFlags & 1)) {
            TES* world = tes_f;
            int x, y;
            cell->GetDataXandY(x,y);
            int gridX = (DAT_1436d9b50 >> 1) - (world->pInteriorCell ? world->iSaveGridX : world->iCurrentGridX) + x;
            int gridY = (DAT_1436d9b50 >> 1) - (world->pInteriorCell ? world->iSaveGridY : world->iCurrentGridY) + y;
            if (gridX < int(DAT_1436d9b50) && gridY < int(DAT_1436d9b50) && gridX >= 0 && gridY >= 0) {
                GridCell* grid = world->pGridCellA->Get(gridX,gridY);
                if (grid && grid->pCell == cell && DAT_1458cf080) {
                    GridCellArray* array = pGridCellA;
                    array->EnableQueuedCellAttachDetach(false);
                    pGridCellA->DetachAll();
                    TESObjectLAND_ClearLandShaderBuffers();
                    array->EnableQueuedCellAttachDetach(true);
                }
            }
        }
    }
    if (!cell) return false;
    DAT_1458cf080->UnloadCell(cell);
    unsigned found = ~0u;

    for (unsigned i = 0; i < DAT_1458d0918.size && found == ~0u; ++i)
        if (DAT_1458d0908[int(i)] == cell) found = i;
    if (found != ~0u) {
        unsigned tail = DAT_1458d0918.size - found - 1;
        unsigned move = tail < 1 ? tail : 1;
        DAT_1458d0918.MoveItems(DAT_1458d0908, found, DAT_1458d0918.size - move, move, sizeof(cell));
        --DAT_1458d0918.size;
    }
    int count = 0;
    for (ptrdiff_t i = 0; i < DAT_1436d4888; ++i)
        if (pExteriorBuffer[i]) ++count;
    if (!count && pWorldSpace) {
        pWorldSpace->FreeLoadedWorldData();
        pWorldSpace = 0;
    }
    return true;
}
}   // namespace f4m_1400f69f0

// @f4 0x1400f6d40
// TES::ClearOldestBufferedExterior   tes.cpp:3485
namespace f4m_1400f6d40 {
class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t state;
};

class TES
{
public:
    void LoadCell(TESObjectCELL* cell);
};

struct GridInfo_1400f6d40
{
    char pad00[0x10];
    uint32_t dimension;
};

struct Settings_1400f6d40
{
    char pad000[0xe00];
    uint8_t flags;
};

struct CellLoader_1400f6d40
{
    char pad00[0x18];
    GridInfo_1400f6d40* grid;
    char pad20[0x48];
    TESObjectCELL** cells;
};

extern bool DAT_1436d4df8;
extern Settings_1400f6d40* pPlayer;
extern int DAT_1436d4888;
extern TES* DAT_1458cf080;
extern TESObjectCELL** DAT_1458d0908;
extern BSTArrayBase DAT_1458d0918;

void TES_ClearOldestBufferedExterior(CellLoader_1400f6d40* self, bool includeBorder)
{
    if (!DAT_1436d4df8 || (pPlayer->flags & 0x10))
        return;
    uint32_t dimension = self->grid->dimension;
    uint32_t limit = dimension * dimension;
    if (includeBorder)
        limit += dimension * 2 + 1;
    TESObjectCELL* cell = 0;
    for (int i = DAT_1436d4888 - 1; (uint32_t)i >= limit; --i)
    {
        if (cell)
            break;
        TESObjectCELL* candidate = self->cells[i];
        if (candidate)
        {
            int state = candidate->state;
            if (state < 6 || state > 8)
            {
                cell = candidate;
                self->cells[i] = 0;
            }
        }
    }
    if (cell)
    {
        DAT_1458cf080->LoadCell(cell);
        uint32_t size = DAT_1458d0918.size;
        uint32_t found = 0xffffffff;
        for (uint32_t j = 0; j < size && found == 0xffffffff; ++j)
        {
            if (DAT_1458d0908[j] == cell)
                found = j;
        }
        if (found != 0xffffffff)
        {
            uint32_t remaining = size - found - 1;
            uint32_t count = remaining < 1 ? remaining : 1;
            DAT_1458d0918.MoveItems(DAT_1458d0908, found, size - count, count, 8);
            --DAT_1458d0918.size;
        }
    }
}
}   // namespace f4m_1400f6d40

// @f4 0x1400f6e80
// TES::HasCellToFree   tes.cpp:3521
namespace f4m_1400f6e80 {
// Types this code only refers to through pointers. // src: PDB 1.10.155
class GridCell;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESObjectCELL;

// The exterior grid of cells around the player. // src: PDB 1.10.155
struct GridArray
{
	void* vftable;
	int iCenterX;
	int iCenterY;
	unsigned int iDimension;
};

// src: PDB 1.10.155
struct GridCellArray : GridArray
{
	GridCell* pGridCellA;
};

// Buffered-cell slot counts kept by the memory level manager.
extern int DAT_1436d4870; // interior buffer slot count
extern int DAT_1436d4888; // exterior buffer slot count

// The cell/terrain manager. // src: PDB 1.10.155
class TES
{
public:
	// Vtables of the BSTEventSink<BSResource::Archive2::StreamOpenedEvent> and
	// BSTEventSink<PositionPlayerEvent> base classes.
	void* vftableStreamOpenedSink;
	void* vftablePositionPlayerSink;
	GridDistantArray* pGridDistantA;
	GridCellArray* pGridCellA;
	NiNode* pObjRoot;
	NiNode* pLODLandRoot;
	NiNode* pObjLODWaterRoot;
	NiDirectionalLight* pObjLight;
	NiFogProperty* pObjFog;
	int iCurrentGridX;
	int iCurrentGridY;
	int iCurrentQueuedX;
	int iCurrentQueuedY;
	TESObjectCELL* pInteriorCell;
	TESObjectCELL** pInteriorBuffer;
	TESObjectCELL** pExteriorBuffer;

	char HasCellToFree();
};

// Reports whether the cell buffers hold a cell that is no longer needed and
// could be freed to reclaim memory. // src: PDB 1.10.155
char TES::HasCellToFree()
{
	__int64 index = 0;
	if (pInteriorCell == nullptr)
	{
		// No interior cell is active, so any buffered interior cell is spare.
		for (; index < DAT_1436d4870; ++index)
		{
			if (pInteriorBuffer[index] != nullptr)
				return 1;
		}

		// Exterior cells outside the active grid extent are spare.
		unsigned int dim = pGridCellA->iDimension * pGridCellA->iDimension;
		__int64 start = dim;
		if (start < DAT_1436d4888)
		{
			TESObjectCELL** pCell = &pExteriorBuffer[dim];
			do
			{
				if (*pCell != nullptr)
					return 1;
				++start;
				++pCell;
			} while (start < DAT_1436d4888);
			return 0;
		}
	}
	else
	{
		// Any buffered exterior cell is spare.
		for (; index < DAT_1436d4888; ++index)
		{
			if (pExteriorBuffer[index] != nullptr)
				return 1;
		}

		// The first interior slot stays reserved; the rest are spare.
		for (__int64 queued = 1; queued < DAT_1436d4870; ++queued)
		{
			if (pInteriorBuffer[queued] != nullptr)
				return 1;
		}
	}
	return 0;
}
}   // namespace f4m_1400f6e80

// @f4 0x1400f6f50
// TES::DetachAllCells   tes.cpp:3582
namespace f4m_1400f6f50 {
// A reference-counted object with a vtable.  src: reasoned name
struct RefObject {
    virtual void Slot0();
    virtual void Slot1();
    uint8_t pad008[0x18];
    uint32_t count;   // +0x20
};

// The object torn down here.  src: reasoned name
struct Object {
    uint8_t    pad000[0x18];
    RefObject* field18;   // +0x18
    uint8_t    pad020[0x38];
    void*      field58;   // +0x58
};

// The engine shutdown gate.  src: reasoned name
extern "C" void* DAT_1458cf080;

extern "C" void GridCellArray_EnableQueuedCellAttachDetach(RefObject* object, bool release);
extern "C" void TESObjectLAND_ClearLandShaderBuffers();
extern "C" void TESObjectCELL_Detach(void* object, bool release, uint32_t flags);

// Releases the referenced object and the owned pointer, then shuts down.
// src: reasoned name
void TES_DetachAllCells(Object* self)
{
    if (DAT_1458cf080 != NULL)
    {
        RefObject* object = self->field18;
        GridCellArray_EnableQueuedCellAttachDetach(object, false);
        self->field18->Slot1();
        TESObjectLAND_ClearLandShaderBuffers();
        GridCellArray_EnableQueuedCellAttachDetach(object, true);
    }

    if (self->field58 != NULL)
        TESObjectCELL_Detach(self->field58, true, 0);
}
}   // namespace f4m_1400f6f50

// @f4 0x1400f6fc0
// TES::ClearTransitionCells   tes.cpp:3355
namespace f4m_1400f6fc0 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock)
    {
        arLock.LockForWrite();
    }

    static void Unlock(T& arLock)
    {
        arLock.UnlockWrite();
    }
};

class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aucType);

    void* pHead;
    void* pTail;
    uint8_t* pPresenceBitfield;
};

class ExtraDataList
{
public:
    uint64_t uiRefCount;
    BaseExtraList kExtraData;
    BSReadWriteLock kLock;

    void RemoveExtra(unsigned char aucType)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kAutoLock(kLock);
        kExtraData.RemoveExtra(aucType);
    }
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x48];
    ExtraDataList* spExtraList;
};

class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* apCell);
};

class TransitionCellArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        TESObjectCELL** pCurrent;

        explicit iterator(TESObjectCELL** apPtr) : pCurrent(apPtr) {}
        TESObjectCELL*& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
    };

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<TESObjectCELL**>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<TESObjectCELL**>(data) + size);
    }

    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

extern TransitionCellArray DAT_1458d08f0;
extern TESDataHandler* DAT_1458cf080;

class TES
{
public:
    void ClearTransitionCells();
};

// src: PC_PDB_2019 0x1400f6fc0
void TES::ClearTransitionCells()
{
    for (TESObjectCELL* pCell : DAT_1458d08f0)
    {
        pCell->spExtraList->RemoveExtra(0x7f);
        DAT_1458cf080->UnloadCell(pCell);
    }
    DAT_1458d08f0.Clear();
}
}   // namespace f4m_1400f6fc0

// @f4 0x1400f7d40
// TES::LoadInterior   tes.cpp:3621
namespace f4m_1400f7d50 {
// src: PC_PDB_2019 0x1400f7d50

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pVisibleSet;
    uint32_t uiFlags;
};

class BSPortalGraph;
class BSCullingProcess;
class BGSLocation;
class TESWorldSpace;

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
public:
    char pad00[0x134];
    uint16_t usChildCount;
};

class BGSEncounterZone
{
public:
    void DetermineLevel();
};

class ExtraDataList
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

class TESObjectCELL
{
public:
    BGSEncounterZone* GetEncounterZone();
    void Detach(bool abFlag1, bool abFlag2);
    BGSLocation* GetLocation();
    void AttachToWorld(NiNode* apRoot);
    bool LoadAllTempData();
    void AttachModels(bool abFlag);
    void AttachCombinedObjectArt();
    NiNode* Load3D();
    void AttachLights(bool abFlag);
    uint32_t TESObjectCELL_GetQueuedRefCount();
    uint32_t GetQueuedRefCount() { return TESObjectCELL_GetQueuedRefCount(); }

    enum CELL_STATE { CS_ATTACHED = 4, CS_DETACHING = 8 };

    char pad00[0x44];
    uint8_t cCellState;
    char pad45[0x48 - 0x45];
    ExtraDataList* spExtraList;
    char pad50[0x80 - 0x50];
    int iRefCount;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    void EnableQueuedCellAttachDetach(bool abEnable);
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;
};

class BGSTerrainManager
{
public:
    static void Show();
    static void Hide();
};

class TESWorldSpace
{
public:
    void DetachPortalGraph();
    TESObjectCELL* GetSkyCell();
};

class ShadowSceneNode
{
public:
    void SetPortalGraph(BSPortalGraph* apGraph);
    void ProcessQueuedLights(BSCullingProcess* apProcess);
};

class TESDataHandler
{
public:
    void CloseAllTES(bool abFlag);
};

class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_HIGH = 2, IO_TASK_PRIORITY_LOW = 4 };

class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class NavMeshObstacleManager
{
public:
    void ForceUpdateAllObstacles();
};

class BSShaderManager
{
public:
    static void SetInterior(bool abInterior);
    static void ClearAllShaderPassStages();
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool abFlag);
}

namespace JobListManager
{
    void Reset();
}

namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        void Update(bool abFlag);
    };
}

class LoadedAreaBound
{
public:
    void Clear();
};

struct ExteriorCellData
{
    char pad00[0x172];
    bool bExteriorLoaded;
};

class ExteriorCellSingleton
{
public:
    ExteriorCellData* pData;
};

class BGSSaveLoadGame
{
public:
    bool GetLoading() const { return (uiGlobalFlags >> 1) & 1; }

    char pad00[0x360];
    uint32_t uiGlobalFlags;
};

class BSTEventSinkStub
{
public:
    virtual void Slot00();
};

class TES : public BSTEventSinkStub
{
public:
    void LoadInterior(TESObjectCELL* apNewInterior, const NiPoint3* apPos);
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abFlag, TESObjectCELL* apCell);
    void PurgeBufferedCells();
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void SetAtmosphere(TESObjectCELL* apCell);
    void RemoveAllGrass();
    void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag1, bool abFlag2);
    void HideLoadingMenu(BGSLocation* apLocation, bool abFlag1, float afTime, bool abFlag2);
    void RemoveCellFromInteriorBuffer(TESObjectCELL* apCell);
    void ActivateAllSubmergedReferencesIslands();

    TESObjectCELL* GetCurrentCell()
    {
        if (pInteriorCell)
            return pInteriorCell;
        if (iCurrentGridX != 0x7fffffff && iCurrentGridY != 0x7fffffff)
            return GetGridCellCell(iCurrentGridX, iCurrentGridY);
        return 0;
    }


protected:
    void DetachGridCells();
    uint32_t FreeExteriorBuffer(bool abFlag, TESWorldSpace* apWorld);
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    void AddToInteriorBuffer(TESObjectCELL* apCell);

public:
    void* pSink2;
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    void* pObjLODWaterRoot;
    void* pObjLight;
    void* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    uint32_t iTempInteriorBufferSize;
    uint32_t iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    void* pTACRegionFilter;
    void* pSky;
    char listActiveImageSpaceModifiers[0x10];
    uint32_t iTotalToLoad;
    uint32_t iLoaded;
    uint64_t CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    char DeadCount[0x18];
    void* spPreloadedAddonNodes;
    void* BloodDecalPreload1;
    void* spPreloadedForms;
    void* spPreloadedDefaultModels;
    void* pParticleCacheHead;
    uint32_t iPlaceableWaterCount;
    void* pNavMeshInfoMap;
    LoadedAreaBound* spLoadedAreaBound;
};

class QueuedCellAttachDetachGuard
{
public:
    QueuedCellAttachDetachGuard(GridCellArray* apArray) : pArray(apArray) { pArray->EnableQueuedCellAttachDetach(false); }
    ~QueuedCellAttachDetachGuard() { pArray->EnableQueuedCellAttachDetach(true); }
    GridCellArray* pArray;
};

inline int FloorToInt(float afValue)
{
    float ftrunc = (float)(int)afValue;
    if (!(afValue - ftrunc >= 0.0f))
        ftrunc -= 1.0f;
    return (int)ftrunc;
}

extern ExteriorCellSingleton* DAT_1458d0a90;
extern ShadowSceneNode* BSShaderManager_St;
extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadGame* pSaveLoadGame;
extern ProcessLists* DAT_1458cee98;
extern IOManager* pIOManager;
extern TES* tes_f;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bPreemptivelyUnloadCells;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iLargeIntRefCount;

void TES::LoadInterior(TESObjectCELL* apNewInterior, const NiPoint3* apPos)
{
    QueuedCellAttachDetachGuard QueuedGuard(pGridCellA);
    DAT_1458d0a90->pData->bExteriorLoaded = false;
    TESObjectCELL* poldcell = pInteriorCell;
    if (poldcell == apNewInterior) {
        UpdateCurrentGridCell(*apPos, false, 0);
        return;
    }
    bool bLoading = pSaveLoadGame->GetLoading();
    if (bPreemptivelyUnloadCells.uValue.b) {
        uint32_t ufreed;
        if (poldcell) {
            DetachGridCells();
            ufreed = FreeExteriorBuffer(true, 0);
        } else
            ufreed = FreeExteriorBuffer(true, 0);
        if (ufreed && bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
    }
    BGSEncounterZone* pzone = apNewInterior->GetEncounterZone();
    if (pzone)
        pzone->DetermineLevel();
    RemoveAllGrass();
    BSShaderManager_St->SetPortalGraph(0);
    BSShaderManager_St->ProcessQueuedLights(0);
    bool bwasInterior = false;
    if (poldcell) {
        bwasInterior = true;
        poldcell->Detach(bwasInterior, false);
        BSShaderManager::ClearAllShaderPassStages();
    }
    if (!IsInteriorBuffered(apNewInterior)) {
        JobListManager::Reset();
        TESObjectCELL* plast = pInteriorBuffer[iInteriorBufferSize.uValue.u - 1];
        if (plast)
            RemoveCellFromInteriorBuffer(plast);
    }
    pInteriorCell = apNewInterior;
    BSShaderManager::SetInterior(true);
    if (apNewInterior) {
        if (iSaveGridX == 0x7fffffff && !bwasInterior) {
            iSaveGridX = iCurrentGridX;
            iSaveGridY = iCurrentGridY;
            if (DAT_1458cf080) {
                for (uint32_t x = 0; x < uGridsToLoad.uValue.u; ++x) {
                    for (uint32_t y = 0; y < uGridsToLoad.uValue.u; ++y) {
                        TESObjectCELL* pgridcell = pGridCellA->Get(x, y)->pCell;
                        if (pgridcell && pgridcell->cCellState == TESObjectCELL::CS_DETACHING)
                            pgridcell->Detach(false, false);
                    }
                }
                if (!GetCurrentCell()->spExtraList->GetInteriorLODWorldSpace())
                    BGSTerrainManager::Hide();
                else
                    BGSTerrainManager::Show();
                if (pWorldSpace)
                    pWorldSpace->DetachPortalGraph();
                NiUpdateData UpdateData;
                pLODLandRoot->Update(UpdateData);
            }
        }
        if (pWorldSpace) {
            TESObjectCELL* pskycell = pWorldSpace->GetSkyCell();
            if (pskycell && pskycell->cCellState == TESObjectCELL::CS_DETACHING)
                pskycell->Detach(true, false);
        }
        iCurrentGridX = FloorToInt(apPos->x) >> 12;
        iCurrentGridY = FloorToInt(apPos->y) >> 12;
        apNewInterior->LoadAllTempData();
        if (bPreemptivelyUnloadCells.uValue.b && apNewInterior->iRefCount > iLargeIntRefCount.uValue.i)
            PurgeBufferedCells();
        if (apNewInterior->iRefCount && apNewInterior->cCellState != TESObjectCELL::CS_ATTACHED)
            ShowLoadingMenu(apNewInterior->GetLocation(), true, false);
        apNewInterior->AttachToWorld(pObjRoot);
        if (spLoadedAreaBound)
            spLoadedAreaBound->Clear();
        DAT_1458cee98->ProcessInitPackageLocationsQueue();
        apNewInterior->AttachModels(true);
        SetAtmosphere(apNewInterior);
        if (!bLoading) {
            if (apNewInterior->GetQueuedRefCount())
                pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
            DAT_1458cee98->ProcessInitPackageLocationsQueue();
            DAT_1458cee98->ProcessInitAnimPositionQueue();
            DAT_1458cee98->ProcessSyncPositionQueue();
            if (apNewInterior->GetQueuedRefCount())
                pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
        }
        apNewInterior->AttachCombinedObjectArt();
        tes_f->ActivateAllSubmergedReferencesIslands();
        if (bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
        DAT_1458cf080->CloseAllTES(false);
        NiNode* p3d = apNewInterior->Load3D();
        if (!p3d->usChildCount) {
            NiUpdateData UpdateData;
            p3d->Update(UpdateData);
        }
        apNewInterior->AttachLights(true);
        AddToInteriorBuffer(apNewInterior);
    }
    if (bRunningCellTests || bRunningCellTests2)
        HideLoadingMenu(0, false, -1.0f, false);
    DAT_1458d0aa8->Update(true);
    if (bAllowUnusedPurge)
        BSTextureDB::PurgeUnusedTextures(false);
    if (!pSaveLoadGame->GetLoading())
        DAT_1458d0af8->ForceUpdateAllObstacles();
}
}   // namespace f4m_1400f7d50

// @f4 0x1400f8240
// TES::LeaveInterior   tes.cpp:3846
namespace f4m_1400f8250 {
// src: PC_PDB_2019 0x1400f8250

class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}
    float x, y;
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pVisibleSet;
    uint32_t uiFlags;
};

class NiNode;
class BSPortalGraph;
class BSGeometry;
class BGSLocation;
class TESClimate;
struct GridCell;

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

class TESObjectCELL
{
public:
    BSPortalGraph* GetPortalGraph() const;
    void Detach(bool abFlag1, bool abFlag2);
    void ChangeProcessLevel(bool abHigh, bool abFlag);
    void AttachModels(bool abFlag);
    void RegisterCombinedObjectVisibility();
    BGSLocation* GetLocation();
    void AttachToWorld(NiNode* apRoot);

    enum CELL_STATE { CS_ATTACHED = 4, CS_DETACHING = 8 };

    char pad00[0x44];
    uint8_t cCellState;
    char pad45[0x80 - 0x45];
    int iRefCount;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    void EnableQueuedCellAttachDetach(bool abEnable);
    bool HasAllCellsLoaded() const;
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;
    void AttachToWorld(NiNode* apRoot, uint32_t auiX, uint32_t auiY);
    void AttachAllLand3D();
};

class BGSTerrainManager
{
public:
    enum UPDATE_TYPE { UPDATE_FORCE = 2 };
    static void Show();
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& areType, bool abFlag);

    char pad00[0x10];
    void* pLODData;
};

class TESWorldSpace
{
public:
    void AttachPortalGraph();
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    TESObjectCELL* GetSkyCell();
    bool GetNoSky() const;

    char pad00[0x190];
    TESClimate* pClimate;
};

class Sky
{
public:
    enum SKY_MODE { SM_NONE = 0, SM_INTERIOR = 1, SM_SKYDOME_ONLY = 2, SM_FULL = 3 };
    void SetMode(SKY_MODE aeMode);
    void SetNoSky(bool abNoSky)
    {
        if (abNoSky)
            uiFlags |= 0x80;
        else
            uiFlags &= ~0x80;
    }

    char pad00[0x28];
    TESClimate* pCurrentClimate;
    char pad30[0x36c - 0x30];
    SKY_MODE eMode;
    char pad370[0x394 - 0x370];
    uint32_t uiFlags;
};

class ShadowSceneNode
{
public:
    void SetPortalGraph(BSPortalGraph* apGraph);
    void RemoveAllLights();

    char pad00[0x238];
    BSPortalGraph* pPortalGraph;
};

class PlayerCharacter
{
public:
    bool IsPipboyLightOn() const;
    void TogglePipboyLight();
    void ReAddLights();
};

class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* apCell);
};

class ModelLoader
{
public:
    bool IsFileQueuedForCell(TESObjectCELL* apCell, bool abFlag);
};

class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_LOW = 4 };

class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class NavMeshObstacleManager
{
public:
    void ForceUpdateAllObstacles();
};

class BSShaderManager
{
public:
    static void SetInterior(bool abInterior);
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool abFlag);
}

struct ExteriorCellData
{
    char pad00[0x172];
    bool bExteriorLoaded;
};

class ExteriorCellSingleton
{
public:
    ExteriorCellData* pData;
};

class TESWaterSystem
{
public:
    char pad00[0xbc];
    bool bUpdateWater;
};

class BGSSaveLoadGame
{
public:
    bool GetLoading() const { return (uiGlobalFlags >> 1) & 1; }

    char pad00[0x360];
    uint32_t uiGlobalFlags;
};

class BSTEventSinkStub
{
public:
    virtual void Slot00();
};

class TES : public BSTEventSinkStub
{
public:
    void LeaveInterior(const NiPoint3* apPos);
    BSGeometry* GetLandGeometry(const NiPoint3& arPos);
    void PurgeBufferedCells();
    void TES_SetWorldSpace(TESWorldSpace* apWorldSpace, bool abFlag);
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abFlag, TESObjectCELL* apCell);
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag1, bool abFlag2);
    void HideLoadingMenu(BGSLocation* apLocation, bool abFlag1, float afTime, bool abFlag2);
    void InitDistantTextureBlending();
    void ActivateAllSubmergedReferencesIslands();
    void UpdateGridLights();

protected:
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    void UpdateEdgeCellVisibility();
    void HideUnneededLandPasses();

public:
    void* pSink2;
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    void* pObjLODWaterRoot;
    void* pObjLight;
    void* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    uint32_t iTempInteriorBufferSize;
    uint32_t iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    void* pTACRegionFilter;
    Sky* pSky;
    char listActiveImageSpaceModifiers[0x10];
    uint32_t iTotalToLoad;
    uint32_t iLoaded;
    uint64_t CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

class QueuedCellAttachDetachGuard
{
public:
    QueuedCellAttachDetachGuard(GridCellArray* apArray) : pArray(apArray) { pArray->EnableQueuedCellAttachDetach(false); }
    ~QueuedCellAttachDetachGuard() { pArray->EnableQueuedCellAttachDetach(true); }
    GridCellArray* pArray;
};

extern ExteriorCellSingleton* DAT_1458d0a90;
extern ShadowSceneNode* BSShaderManager_St;
extern PlayerCharacter* pPlayer;
extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadGame* pSaveLoadGame;
extern ModelLoader* DAT_1458cee90;
extern ProcessLists* DAT_1458cee98;
extern IOManager* pIOManager;
extern TES* tes_f;
extern TESWaterSystem* DAT_1458d0ab0;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bPreemptivelyUnloadCells;
extern SettingT<INISettingCollection> iLargeIntRefCount;
extern bool TES_bLODFadeInProgress;
extern bool DAT_146721c18;
extern NiPoint2 DAT_146721c04;
extern NiPoint2 DAT_146721c0c;
extern float DAT_146721bac;
extern float DAT_146721c14;
extern bool BSShaderManager_bInLODWorld;

void TES::LeaveInterior(const NiPoint3* apPos)
{
    QueuedCellAttachDetachGuard QueuedGuard(pGridCellA);
    BSShaderManager::SetInterior(false);
    DAT_1458d0a90->pData->bExteriorLoaded = true;
    TESObjectCELL* pcell = pInteriorCell;
    if (pcell) {
        BSPortalGraph* pgraph = BSShaderManager_St->pPortalGraph;
        if (pgraph == pcell->GetPortalGraph())
            BSShaderManager_St->SetPortalGraph(0);
        if (pPlayer->IsPipboyLightOn())
            pPlayer->TogglePipboyLight();
        pcell->Detach(true, false);
        if (!IsInteriorBuffered(pcell))
            DAT_1458cf080->UnloadCell(pcell);
        else
            pcell->ChangeProcessLevel(true, false);
        pInteriorCell = 0;
        if (!pSaveLoadGame->GetLoading()) {
            if (iSaveGridX != 0x7fffffff) {
                if (pGridCellA->HasAllCellsLoaded()) {
                    iCurrentGridX = iSaveGridX;
                    iCurrentGridY = iSaveGridY;
                    if (DAT_1458cf080) {
                        for (uint32_t x = 0; x < uGridsToLoad.uValue.u; ++x) {
                            for (uint32_t y = 0; y < uGridsToLoad.uValue.u; ++y) {
                                TESObjectCELL* pgridcell = pGridCellA->Get(x, y)->pCell;
                                if (pgridcell && pgridcell->cCellState == TESObjectCELL::CS_ATTACHED) {
                                    pGridCellA->AttachToWorld(pObjRoot, x, y);
                                    pgridcell->AttachModels(false);
                                    pgridcell->RegisterCombinedObjectVisibility();
                                }
                            }
                        }
                        BGSTerrainManager::Show();
                        if (pWorldSpace)
                            pWorldSpace->AttachPortalGraph();
                        NiUpdateData UpdateData;
                        pLODLandRoot->Update(UpdateData);
                    }
                } else {
                    iCurrentGridX = 0x7fffffff;
                    iCurrentGridY = 0x7fffffff;
                    iCurrentQueuedX = 0x7fffffff;
                    iCurrentQueuedY = 0x7fffffff;
                }
                iSaveGridX = 0x7fffffff;
                iSaveGridY = 0x7fffffff;
            } else if (!GetLandGeometry(*apPos)) {
                iCurrentGridX = 0x7fffffff;
                iCurrentGridY = 0x7fffffff;
                iCurrentQueuedX = 0x7fffffff;
                iCurrentQueuedY = 0x7fffffff;
            }
        }
        BSShaderManager_St->RemoveAllLights();
    }

    bool bLoading = pSaveLoadGame->GetLoading();
    if (bPreemptivelyUnloadCells.uValue.b && pcell && pcell->iRefCount > iLargeIntRefCount.uValue.i) {
        TESWorldSpace* pworld = pWorldSpace;
        PurgeBufferedCells();
        TES_SetWorldSpace(pworld, true);
    }
    UpdateCurrentGridCell(*apPos, false, 0);
    if (pWorldSpace) {
        BGSTerrainManager* pmanager = pWorldSpace->GetTerrainManager(true);
        pmanager->Update(*apPos, BGSTerrainManager::UPDATE_FORCE, false);
    }
    pPlayer->ReAddLights();
    BGSTerrainManager::Show();
    TESObjectCELL* pcurrentcell = GetGridCellCell(iCurrentGridX, iCurrentGridY);
    if (DAT_1458cee90->IsFileQueuedForCell(pcurrentcell, true))
        ShowLoadingMenu(pcurrentcell->GetLocation(), false, false);
    if (pWorldSpace) {
        TESObjectCELL* pskycell = pWorldSpace->GetSkyCell();
        if (pskycell && pskycell->cCellState != TESObjectCELL::CS_DETACHING) {
            pskycell->AttachToWorld(pObjRoot);
            pskycell->AttachModels(false);
        }
    }
    if (!bLoading) {
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_LOW);
        DAT_1458cee98->ProcessInitPackageLocationsQueue();
        DAT_1458cee98->ProcessInitAnimPositionQueue();
        DAT_1458cee98->ProcessSyncPositionQueue();
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_LOW);
    }
    UpdateEdgeCellVisibility();
    pGridCellA->AttachAllLand3D();
    tes_f->InitDistantTextureBlending();
    HideUnneededLandPasses();
    ActivateAllSubmergedReferencesIslands();
    UpdateGridLights();
    if (pSky->eMode != Sky::SM_NONE) {
        bool bNoSky = false;
        Sky::SKY_MODE eMode = Sky::SM_FULL;
        TESClimate* pclimate = 0;
        if (pWorldSpace) {
            bNoSky = pWorldSpace->GetNoSky();
            pclimate = pWorldSpace->pClimate;
            if (pclimate)
                eMode = bNoSky ? Sky::SM_INTERIOR : Sky::SM_SKYDOME_ONLY;
        }
        pSky->SetNoSky(bNoSky);
        pSky->pCurrentClimate = pclimate;
        pSky->SetMode(eMode);
    }
    if (bRunningCellTests || bRunningCellTests2)
        HideLoadingMenu(0, false, -1.0f, false);
    if (bAllowUnusedPurge)
        BSTextureDB::PurgeUnusedTextures(false);
    DAT_1458d0ab0->bUpdateWater = true;
    NiPoint2 kcenter((iCurrentGridX + 0.5f) * 4096.0f, (iCurrentGridY + 0.5f) * 4096.0f);
    TES_bLODFadeInProgress = false;
    DAT_146721c18 = false;
    DAT_146721c0c = kcenter;
    DAT_146721c04 = kcenter;
    DAT_146721c14 = DAT_146721bac;
    BSShaderManager_bInLODWorld = pWorldSpace && pWorldSpace->GetTerrainManager(false)->pLODData;
    if (!pSaveLoadGame->GetLoading())
        DAT_1458d0af8->ForceUpdateAllObstacles();
}
}   // namespace f4m_1400f8250

// @f4 0x1400f9560
// TES::ClearDeadCountList   tes.cpp:8002
namespace f4m_1400f9570 {
struct DeadArr : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

struct TES {
    char pad[0xe0];
    DeadArr DeadCount;
    void ClearDeadCountList();
};
struct Ctx { uint32_t prev; Ctx(uint32_t c) { prev = etMemContextS; etMemContextS = c; } ~Ctx() { etMemContextS = prev; } };
// src: PC_PDB_2019 0x1400f9570
void TES::ClearDeadCountList()
{
    Ctx c(0x57);
    DeadCount.Clear();
}
}   // namespace f4m_1400f9570

// @f4 0x1400f9620
// TES::ClearDeadCount   tes.cpp:8027
namespace f4m_1400f9630 {
class TESActorBase;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class T>
struct DeadCountBSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        ~iterator() {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T* operator->() const { return ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    iterator Erase(iterator it)
    {
        uint32_t index = static_cast<uint32_t>(it.ptr - static_cast<T*>(data));
        uint32_t moveCount = 1;
        uint32_t remaining = size - index - 1;
        if (remaining < moveCount)
            moveCount = remaining;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        --size;
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + index);
    }
};

class TES
{
public:
    void ClearDeadCount(TESActorBase* apObject); // src: PC_PDB_2019 0x1400f9630

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    DeadCountBSTArray<BSTTuple<TESActorBase*, uint16_t> > DeadCount;
};

// src: PC_PDB_2019 0x1400f9630
void TES::ClearDeadCount(TESActorBase* apObject)
{
    DeadCountBSTArray<BSTTuple<TESActorBase*, uint16_t> >::iterator it = DeadCount.begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != DeadCount.end() && eResult == BSContainer::kContinue)
    {
        bool bMatched = (it->first == apObject);
        eResult = bMatched ? BSContainer::kAbort : BSContainer::kContinue;
        if (bMatched)
        {
            it = DeadCount.Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_1400f9630

// @f4 0x1400f9740
// TES::AddDeadCount   tes.cpp:8039
namespace f4m_1400f9750 {
// src: PC_PDB_2019 0x1400f9750

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T* begin() { if (!this->size) return 0; return QData(); }
    T* end() { if (!this->size) return 0; return QData() + this->size; }

    template <class A1, class A2>
    uint32_t Emplace(A1 a1, A2 a2)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        const uint32_t uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff) {
            new (&QData()[uiIndex]) T(a1, a2);
        }
        return uiIndex;
    }
};

class TESActorBase;

// How many of one base actor have died.
struct DeadCount {
    DeadCount(TESActorBase* apObject, unsigned short ausCount) : pObject(apObject), usCount(ausCount) {}
    TESActorBase* pObject;
    unsigned short usCount;
};

class TES {
public:
    void AddDeadCount(TESActorBase* apObject, unsigned short ausCount);

    unsigned char unknown0[0xe0];
    BSTArray<DeadCount, BSTArrayHeapAllocator> DeadCountA;   // 0xe0
};

void TES::AddDeadCount(TESActorBase* apObject, unsigned short ausCount)
{
    MemoryContextScope Context(0x57);
    for (DeadCount* pIter = DeadCountA.begin(), *pEnd = DeadCountA.end(); pIter != pEnd; ++pIter) {
        if (pIter->pObject == apObject) {
            pIter->usCount += ausCount;
            return;
        }
    }
    BSTArray<DeadCount, BSTArrayHeapAllocator>& kArray = DeadCountA;
    kArray.Emplace(apObject, ausCount);
}
}   // namespace f4m_1400f9750

// @f4 0x1400fb350
// TES::HideLoadingMenu   tes.cpp:7583
namespace f4m_1400fb360 {
// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker
{
    explicit MemoryContextTracker(uint32_t auiContext) : uiSavedContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextTracker() { etMemContextS = uiSavedContext; }

    uint32_t uiSavedContext;
};

namespace InterfaceStrings
{
const BSFixedString& QLoadingMenu();
const BSFixedString& QMainMenu();
const BSFixedString& QFaderMenu();
const BSFixedString& QPauseMenu();
} // namespace InterfaceStrings

// src: PC_PDB_2019 (UI_MESSAGE_TYPE)
enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
    UI_MESSAGE_FORCE_HIDE = 10
};

// src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton();
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
    bool HasMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType) const;
};

// src: PC_PDB_2019 (UI)
class UI
{
public:
    static UI* GetSingleton();
    bool GetMenuOpen(const BSFixedString& arMenu);
    void ProcessMessages();
};

// src: PC_PDB_2019 (MenuControls)
class MenuControls
{
public:
    void ForcePauseGame();
};

// src: PC_PDB_2019 (MessageMenuManager)
class MessageMenuManager
{
public:
    void ShowMessages();
};

// src: PC_PDB_2019 (PipboyDataManager)
class PipboyDataManager
{
public:
    void Clear();
};

extern UIMessageQueue* DAT_1458d0ac8;
extern UI* DAT_1458d0898;
extern MenuControls* DAT_1458d0ad8;
extern MessageMenuManager* DAT_1458d0ae8;
extern PipboyDataManager* DAT_1458d0af0;

inline UIMessageQueue* UIMessageQueue::GetSingleton()
{
    return DAT_1458d0ac8;
}

inline UI* UI::GetSingleton()
{
    return DAT_1458d0898;
}

class IFadeDoneCallback;

namespace SendUIMessage
{
void ShowFaderMenu(bool abFadeIn, bool abFadeOut, float afFadeDuration, bool abBlackScreen, float afMinDuration, IFadeDoneCallback* apCallback, bool abAutoClose, unsigned int auiID);
} // namespace SendUIMessage

namespace nsPipboyMenu
{
void ResetPipboyState(bool abFull);
} // namespace nsPipboyMenu

namespace JobListManager
{
void SetLoading(bool abLoading);
} // namespace JobListManager

// src: PC_PDB_2019 (BSSystemUtility)
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void BSSystemUtility_Update();
    bool GetUserSignedIn() const;

    char pad00[0xbc];
    bool bLostFocus;
    char pad0BD[0x27];
    bool UserEngaged;
};

// src: PC_PDB_2019 (BSSaveDataSystemUtility)
class BSSaveDataSystemUtility
{
public:
    static BSSaveDataSystemUtility& QInstance();
    bool ValidateUser();
};

template <class Event> class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace LoadingStatusChanged
{
struct Event
{
    bool bLoading;
};

BSTEventSource<Event>& QEventSource();
} // namespace LoadingStatusChanged

class TESWorldSpace;

// src: PC_PDB_2019 (BGSTerrainManager)
class BGSTerrainManager
{
public:
    enum UPDATE_TYPE
    {
        UPDATE_NONE,
        UPDATE_NORMAL,
        UPDATE_FORCE
    };

    bool QPendingLoads() const;
    void FinishAllLoads();
    void Update(const NiPoint3& arPosition, const UPDATE_TYPE& areType, bool abForce);
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    static void SkipVisibleDistantFadeForLoadedCells();

    char pad00[0x48];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 (NiPoint3A)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    char pad00[0xd0];
    NiPoint3A Location;
};

extern TESObjectREFR* pPlayer;

class BGSLocation;

// src: PC_PDB_2019 (TES)
class TES
{
public:
    void HideLoadingMenu(BGSLocation* apLoadLocation, bool aSkipAutoFadeUp, float afFadeDuration, bool aForceCloseFader);

    char pad00[0x58];
    TESObjectCELL* pInteriorCell;
    char pad60[0x65];
    bool bRunningCellTests;
    bool bRunningCellTests2;
    char padC7[0x11];
    TESWorldSpace* pWorldSpace;
};

extern TES* tes_f;

extern SettingT<INISettingCollection> sStartingCell;
extern SettingT<INISettingCollection> sStartingWorld;
extern SettingT<INISettingCollection> sStartingCellX;
extern SettingT<INISettingCollection> sStartingCellY;
extern SettingT<INISettingCollection> sStartingConsoleCommand;
extern SettingT<INISettingCollection> fFadeToBlackFadeSeconds;
extern SettingT<INISettingCollection> fMinSecondsForLoadFadeIn;
extern Setting bPauseOnAltTab;

// TES::bFirstLoad.
extern bool bFirstLoad_f;
extern bool BGSTerrainManager_bLoadScreen;
extern bool MainMenu_bNewGameSelected;
extern bool MainMenu_bLoadFromMainMenu;
extern bool TES_bLoadingMenuOpen;
extern bool DAT_1465422a1;

// src: PC_PDB_2019 0x1400fb360
void TES::HideLoadingMenu(BGSLocation* apLoadLocation, bool aSkipAutoFadeUp, float afFadeDuration, bool aForceCloseFader)
{
    TES* pTES = tes_f;
    if (pTES && pTES->pWorldSpace && (!pTES->pInteriorCell || pTES->pInteriorCell->spExtraList->GetInteriorLODWorldSpace()) && apLoadLocation)
    {
        BGSTerrainManager* pTerrainManager = tes_f->pWorldSpace->GetTerrainManager(false);
        if (pTerrainManager->QPendingLoads())
            pTerrainManager->FinishAllLoads();
        BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_FORCE;
        pTerrainManager->Update(pPlayer->Location, eType, false);
    }
    if (tes_f && !tes_f->bRunningCellTests && !tes_f->bRunningCellTests2)
        TESObjectCELL::SkipVisibleDistantFadeForLoadedCells();

    BGSTerrainManager_bLoadScreen = false;
    MemoryContextTracker kTracker(0x42);
    JobListManager::SetLoading(false);
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QLoadingMenu(), UI_MESSAGE_HIDE);

    if (tes_f)
    {
        if (!tes_f->bRunningCellTests && !tes_f->bRunningCellTests2)
        {
            if (!UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QMainMenu()) && !UIMessageQueue::GetSingleton()->HasMessage(InterfaceStrings::QMainMenu(), UI_MESSAGE_SHOW))
            {
                bool bFullReset = MainMenu_bNewGameSelected;
                if (!bFullReset)
                {
                    if (MainMenu_bLoadFromMainMenu)
                    {
                        MainMenu_bLoadFromMainMenu = false;
                        nsPipboyMenu::ResetPipboyState(false);
                    }
                    else if (bFirstLoad_f &&
                             ((sStartingCell.uValue.str && *sStartingCell.uValue.str) ||
                              (sStartingWorld.uValue.str && *sStartingWorld.uValue.str && sStartingCellX.uValue.str && *sStartingCellX.uValue.str &&
                               sStartingCellY.uValue.str && *sStartingCellY.uValue.str) ||
                              strlen(sStartingConsoleCommand.uValue.str) > 0))
                    {
                        nsPipboyMenu::ResetPipboyState(false);
                    }
                    if (aForceCloseFader)
                    {
                        UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFaderMenu(), UI_MESSAGE_HIDE);
                    }
                    else if (!aSkipAutoFadeUp)
                    {
                        SendUIMessage::ShowFaderMenu(false, true, afFadeDuration >= 0.0f ? afFadeDuration : fFadeToBlackFadeSeconds.uValue.f, false,
                                                     afFadeDuration >= 0.0f ? afFadeDuration : fMinSecondsForLoadFadeIn.uValue.f, 0, true, 0);
                    }
                }
                else
                {
                    MainMenu_bNewGameSelected = false;
                    nsPipboyMenu::ResetPipboyState(bFullReset);
                }
                bFirstLoad_f = false;
            }
            else
            {
                DAT_1458d0af0->Clear();
            }
            UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QMainMenu(), UI_MESSAGE_FORCE_HIDE);
        }
        else if (tes_f->bRunningCellTests || tes_f->bRunningCellTests2)
        {
            UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFaderMenu(), UI_MESSAGE_HIDE);
        }
    }

    UI::GetSingleton()->ProcessMessages();
    BSSystemUtility::QInstance().BSSystemUtility_Update();
    BSSystemUtility& rSystemUtility = BSSystemUtility::QInstance();
    bool bLostFocus = rSystemUtility.bLostFocus;
    bool bNoUser = rSystemUtility.UserEngaged && !rSystemUtility.GetUserSignedIn();
    if ((bPauseOnAltTab.uValue.b && bLostFocus) || (bNoUser && !bLostFocus))
    {
        if (!UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QPauseMenu()))
            DAT_1458d0ad8->ForcePauseGame();
        if (bNoUser && !bLostFocus)
            BSSaveDataSystemUtility::QInstance().ValidateUser();
    }
    DAT_1458d0ae8->ShowMessages();
    TES_bLoadingMenuOpen = false;
    DAT_1465422a1 = false;
    LoadingStatusChanged::Event kEvent = {false};
    LoadingStatusChanged::QEventSource().Notify(kEvent);
}
}   // namespace f4m_1400fb360

// @f4 0x1400fcca0
// TES::Revert   tes.cpp:8334
namespace f4m_1400fccb0 {
// src: PC_PDB_2019 0x1400fccb0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

class BGSLoadGameBuffer;
class TESActorBase;

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_MISC = 0x57
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: Clear and its parameter); an array of plain
// elements lets go of its block and empties itself, as the game's own copies of Clear do (0x141439fc0)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (members, Revert; the size, 0x138)
class TES
{
public:
    void Revert(BGSLoadGameBuffer*);

private:
    uint8_t unknown000[0x78];
    int iSaveGridX;
    int iSaveGridY;
    uint8_t unknown080[0x60];
    BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator> DeadCount;
    uint8_t unknown0f8[0x40];
};

// Forgets the dead actor counts (in the game's miscellaneous memory context) and the saved grid position. The load
// buffer is unnamed in the PDB and unused. The memory context's other arguments do not reach the code: written false,
// __FILE__ and __LINE__.
void TES::Revert(BGSLoadGameBuffer*)
{
    {
        AutoMemContext memContext(MC_GAME_MISC, false, __FILE__, __LINE__);
        DeadCount.Clear(true);
    }
    iSaveGridX = INT_MAX;
    iSaveGridY = INT_MAX;
}
}   // namespace f4m_1400fccb0

// @f4 0x1400fd110
// TES::PreloadAddonNodes   tes.cpp:8578
namespace f4m_1400fd120 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class IOTask {
public:
    virtual ~IOTask();

    uint32_t uiState;
    uint8_t pad0C[3];
    uint8_t ePriority;
    uint8_t pad10[0x20];
    volatile long iRefCount;
    uint8_t pad34[0xc];
};

class QueuedFile : public IOTask {
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abQueueMe);
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
    void QueueMe();
    void DeleteThis() { delete this; }

    uint8_t pad40[0x20];
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apRhs) {
        T* pOld = pObject;
        if (pOld != apRhs) {
            if (apRhs)
                apRhs->IncRefCount();
            pObject = apRhs;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T> static void Release(T* apObject) { apObject->DecRefCount(); }
};

template <class T, class RefManager = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class TESModel;

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType() : pUnk00(0) {
                bUnk0 = true;
                bUnk1 = false;
                bUnk2 = true;
                bUnk3 = true;
                bUnk4 = false;
                bUnk5 = true;
            }

            void* pUnk00;
            uint8_t bUnk0 : 1;
            uint8_t bUnk1 : 1;
            uint8_t bUnk2 : 1;
            uint8_t bUnk3 : 1;
            uint8_t bUnk4 : 1;
            uint8_t bUnk5 : 1;
        };
    };
}

namespace TESModelDB {
    class TESQueuedHandles : public QueuedFile {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spQueue)
            spQueue->QueueMe();
    }
    const BSTSmartPointer<T>& operator->();

    BSTSmartPointer<T> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

class TESModel {
public:
    void QueueChildData(QueuedFile* apParent, uint32_t auiFlags) const;
};

class BGSAddonNode {
public:
    uint8_t pad00[0x68];
    TESModel Model;
    uint8_t pad69[0xc2 - 0x69];
    uint8_t ucFlags;
};

class TESDataHandler {
public:
    BGSAddonNode* GetAddonNode(uint32_t auiIndex);

    uint8_t pad00[0xf82];
    uint16_t usAddonNodeCount;
    static TESDataHandler* GetSingleton();
    uint32_t GetAddonNodeCount() const { return usAddonNodeCount; }
};

extern TESDataHandler* DAT_1458cf080;
inline TESDataHandler* TESDataHandler::GetSingleton() { return DAT_1458cf080; }

class TES {
public:
    void PreloadAddonNodes();

    uint8_t pad00[0xf8];
    NiPointer<QueuedFile> spPreloadedAddonNodes;
};

// src: PC_PDB_2019 0x1400fd120
void TES::PreloadAddonNodes()
{
    if (!spPreloadedAddonNodes) {
        MemoryContextScope scope(0x5c);
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(QueuedFile), 0, false);
        spPreloadedAddonNodes = pMemory ? new (pMemory) QueuedFile(IO_TASK_PRIORITY_VERY_LOW, 0, true) : 0;
        uint32_t uiFlags = ModelLoader_uiTextureLoadLevel;
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(IO_TASK_PRIORITY_LOW, spPreloadedAddonNodes);
        const uint32_t uiCount = DAT_1458cf080->usAddonNodeCount;
        for (uint32_t i = 0; i < uiCount; ++i) {
            BGSAddonNode* pNode = DAT_1458cf080->GetAddonNode(i);
            if (pNode && (pNode->ucFlags & 2)) {
                pNode->Model.QueueChildData(spPreloadedAddonNodes, uiFlags);
                queued->AddRequest(&pNode->Model, BSModelDB::DBTraits::ArgsType());
            }
        }
    }
}
}   // namespace f4m_1400fd120

// @f4 0x1400fd7a0
// TES::PreloadForms   tes.cpp:8615
namespace f4m_1400fd7b0 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3, IO_TASK_PRIORITY_PRELOAD = 5 };

extern __declspec(thread) uint32_t etMemContextS;  // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }

  uint32_t saved;
};

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
}  // namespace AnimationSystemUtils

class TBO_InstanceData;

class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class PreloadSource {
public:
  char sourcePad[0x100];
  BGSPreloadable preloadable;  // 0x100
};
extern PreloadSource *pDefaultUnarmedWeapon;

class TES {
public:
  char tesPad[0x108];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spPreloadedForms;  // 0x108
  void PreloadForms();
};

// src: PC_PDB_2019 0x1400fd7b0
void TES::PreloadForms() {
  if (!spPreloadedForms.ptr) {
    ScopedMemoryContext context(0x5c);
    spPreloadedForms = new QueuedFile(IO_TASK_PRIORITY_PRELOAD, 0, true);
    PreloadSource *pSource = pDefaultUnarmedWeapon;
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(IO_TASK_PRIORITY_PRELOAD, spPreloadedForms.ptr);
    if (pSource)
      pSource->preloadable.QueueModelsImpl(queued, IO_TASK_PRIORITY_PRELOAD, spPreloadedForms.ptr, 0);
  }
}
}   // namespace f4m_1400fd7b0

// @f4 0x1400fdae0
// TES::AddTemporaryParticleObjectToCache   tes.cpp:8723
namespace f4m_1400fdaf0 {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The engine's heap operators, which the game's code inlines.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
inline void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    NiObject* Clone();
};

class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
};

class TES
{
public:
    // src: PC_PDB_2019 (TES::ParticleObjectCache, 0x18 bytes)
    struct ParticleObjectCache
    {
        ParticleObjectCache() : pspClones(0), pNext(0) {}
        ~ParticleObjectCache();

        NiPointer<NiAVObject> spModel;       // 0x00
        NiPointer<NiAVObject>* pspClones;    // 0x08
        ParticleObjectCache* pNext;          // 0x10
    };

    void AddTemporaryParticleObjectToCache(NiAVObject* apObject);

    unsigned char pad_0000[0x118];             // the event sink bases and the fields before the cache (not modelled)
    ParticleObjectCache* pParticleCacheHead;   // 0x118
};

// src: PC_PDB_2019 0x1400fdaf0
void TES::AddTemporaryParticleObjectToCache(NiAVObject* apObject)
{
    if (!apObject)
        return;

    MemoryContextScope kContext(0x5c);

    for (ParticleObjectCache* pCache = pParticleCacheHead; pCache; pCache = pCache->pNext)
    {
        if (pCache->spModel == apObject)
            return;
    }

    ParticleObjectCache* pCache = new ParticleObjectCache;
    pCache->spModel = apObject;
    pCache->pNext = pParticleCacheHead;
    pParticleCacheHead = pCache;

    pCache->pspClones = new NiPointer<NiAVObject>[3];
    pCache->pspClones[0] = apObject;
    for (int i = 1; i < 3; ++i)
        pCache->pspClones[i] = static_cast<NiAVObject*>(apObject->Clone());
}
}   // namespace f4m_1400fdaf0

// @f4 0x1400fdf20
// TES::SetNavMeshInfoMap   tes.cpp:8842
namespace f4m_1400fdf30 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned t):old(etMemContextS){etMemContextS=t;}~Tag(){etMemContextS=old;}};struct Renderer{virtual ~Renderer();};struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;Renderer* renderer;void TES_SetNavMeshInfoMap(Renderer*);};void Owner::TES_SetNavMeshInfoMap(Renderer* value){if(renderer){ {Tag tag(0x49);delete renderer;}renderer=value;}else renderer=value;}
}   // namespace f4m_1400fdf30

// @f4 0x1400fdfc0
// TES::InitSDM   tes.cpp:8859
namespace f4m_1400fdfd0 {
// The memory context of the current thread.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of a scope under a memory context.
struct Unknown1400fdfd0ContextScope {
    Unknown1400fdfd0ContextScope(uint32_t context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~Unknown1400fdfd0ContextScope() { etMemContextS = previousContext; }

    uint32_t previousContext;
};

// src: f4decomp_symbols.json (the InitSDM functions and constructors)
class BSFaceGenModelExtraData {
public:
    static void InitSDM();
};
class BSFaceGenBaseMorphExtraData {
public:
    static void InitSDM();
};
class BGSAddonNodeSoundHandleExtra {
public:
    static void InitSDM();
};
class BSSplatterExtraData {
public:
    static void InitSDM();
};
namespace BGSBtrDB {
    void InitSDM();
}
namespace BGSBtoDB {
    void InitSDM();
}
namespace BGSBttDB {
    void InitSDM();
}
class TESQuest {
public:
    static void InitSDM();
};
class TESIdleManager {
public:
    TESIdleManager();
};

class TES {
public:
    static void InitSDM();
};

// The idle manager singleton and its storage.
extern TESIdleManager* DAT_1458d0aa0;
extern TESIdleManager DAT_1458d2ea0;

// Creates the singletons of the game world under its memory context.
// src: PC_PDB_2019 0x1400fdfd0
void TES::InitSDM()
{
    Unknown1400fdfd0ContextScope context(0x56);
    BSFaceGenAnimationData::InitSDM();
    BSFaceGenModelExtraData::InitSDM();
    BSFaceGenBaseMorphExtraData::InitSDM();
    if (!DAT_1458d0aa0) {
        DAT_1458d0aa0 = new (&DAT_1458d2ea0) TESIdleManager;
    }
    BGSAddonNodeSoundHandleExtra::InitSDM();
    BSSplatterExtraData::InitSDM();
    BGSBtrDB::InitSDM();
    BGSBtoDB::InitSDM();
    BGSBttDB::InitSDM();
    TESQuest::InitSDM();
}
}   // namespace f4m_1400fdfd0

// @f4 0x1400ff040
// TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius   tes.cpp:10803
namespace f4m_1400ff050 {
// TES_CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius: 101 bytes.
// Real name (PC_PDB_2019): TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius
// Declaration: bool TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(BSScrapArray<TESBoundObject*> const& arBaseObjectsA, NiPoint3 const& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
// Decorated: ?CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius@TES@@QEBA_NAEBV?$BSScrapArray@PEAVTESBoundObject@@@@AEBVNiPoint3@@MAEAV?$BSScrapArray@V?$NiPointer@VTESObjectREFR@@@@@@@Z
// Locals: filterBaseObject, collectRefs
// Original source file: Shared/FileIO/TES.cpp
// Tag it: // src: PC_PDB_2019 0x1400ff050   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1400ff050` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1400ff050
class TESBoundObject;
class TESObjectREFR;
template <class T> class NiPointer { public: T* m_pObject; };
template <class T> class BSScrapArray {
public:
    T* pBuffer;
    unsigned int uiBufferSize;
    void* pAllocator;
    unsigned int uiSize;
};

namespace {
struct FilterBaseObject {
    const BSScrapArray<TESBoundObject*>* pBaseObjects;
    BSScrapArray<NiPointer<TESObjectREFR> >** ppOutRefs;
};
struct CollectRefs {
    const FilterBaseObject* pFilter;
    const NiPoint3* pCenter;
    float fRadius;
    float fRadiusSquared;
    bool bFirst;
    bool bSecond;
};
}

void TES_ForEachLoadedCellOverlappingAABB(const class TES* pTES, CollectRefs* const& rCollect, const NiPoint3& arCenter, float afRadius);

class TES {
public:
    bool CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const;
};

bool TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
{
    BSScrapArray<NiPointer<TESObjectREFR> >* pOutRefs = &arOutRefsA;
    FilterBaseObject filterBaseObject = { &arBaseObjectsA, &pOutRefs };
    CollectRefs collectRefs = { &filterBaseObject, &arCenter, afRadius, afRadius * afRadius, true, false };
    CollectRefs* pCollectRefs = &collectRefs;
    TES_ForEachLoadedCellOverlappingAABB(this, pCollectRefs, arCenter, afRadius);
    return arOutRefsA.uiSize > 0;
}
}   // namespace f4m_1400ff050

// @f4 0x1400ff0b0
// TES::CollectAllReferencesWithKeywordsWithinRadius   tes.cpp:10833
namespace f4m_1400ff0c0 {
// TES_CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius: 101 bytes.
// Real name (PC_PDB_2019): TES::CollectAllReferencesWithKeywordsWithinRadius
// Declaration: bool TES::CollectAllReferencesWithKeywordsWithinRadius(BSScrapArray<BGSKeyword*> const& arBaseObjectsA, NiPoint3 const& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
// Decorated: ?CollectAllReferencesWithKeywordsWithinRadius@TES@@QEBA_NAEBV?$BSScrapArray@PEAVBGSKeyword@@@@AEBVNiPoint3@@MAEAV?$BSScrapArray@V?$NiPointer@VTESObjectREFR@@@@@@@Z
// Locals: filterBaseObject, collectRefs
// Original source file: Shared/FileIO/TES.cpp
// Tag it: // src: PC_PDB_2019 0x1400ff050   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1400ff050` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1400ff050
class BGSKeyword;
class TESObjectREFR;
template <class T> class NiPointer { public: T* m_pObject; };
template <class T> class BSScrapArray {
public:
    T* pBuffer;
    unsigned int uiBufferSize;
    void* pAllocator;
    unsigned int uiSize;
};

namespace {
struct FilterBaseObject {
    const BSScrapArray<BGSKeyword*>* pBaseObjects;
    BSScrapArray<NiPointer<TESObjectREFR> >** ppOutRefs;
};
struct CollectRefs {
    const FilterBaseObject* pFilter;
    const NiPoint3* pCenter;
    float fRadius;
    float fRadiusSquared;
    bool bFirst;
    bool bSecond;
};
}

void TES_ForEachLoadedCellOverlappingAABB_2(const class TES* pTES, CollectRefs* const& rCollect, const NiPoint3& arCenter, float afRadius);

class TES {
public:
    bool CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const;
};

bool TES::CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
{
    BSScrapArray<NiPointer<TESObjectREFR> >* pOutRefs = &arOutRefsA;
    FilterBaseObject filterBaseObject = { &arBaseObjectsA, &pOutRefs };
    CollectRefs collectRefs = { &filterBaseObject, &arCenter, afRadius, afRadius * afRadius, true, false };
    CollectRefs* pCollectRefs = &collectRefs;
    TES_ForEachLoadedCellOverlappingAABB_2(this, pCollectRefs, arCenter, afRadius);
    return arOutRefsA.uiSize > 0;
}
}   // namespace f4m_1400ff0c0

// @f4 0x1400ff120
// TES::FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius   tes.cpp:10819
namespace f4m_1400ff130 {
// src: PC_PDB_2019 0x1400ff130 (TES::FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float DAT_142c48d68;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int TES_ForEachLoadedCellOverlappingAABB_3(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool TES_FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius(const void* self, const void* arBaseObjectsA, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = DAT_142c48d68;

    FilterBaseObjectStub inner;
    inner.m_pBaseObjects = arBaseObjectsA;
    inner.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &inner;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    TES_ForEachLoadedCellOverlappingAABB_3(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace f4m_1400ff130

// @f4 0x1400ff1c0
// TES::FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius   tes.cpp:10864
namespace f4m_1400ff1d0 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct SharedNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted counted;

};

struct NodeRef {
    SharedNode* node;
};

struct NodeList {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
    NodeRef* begin() { return static_cast<NodeRef*>(allocator.data); }
};

struct SearchOrigin {
    uint64_t origin;
    NodeList** list;
};

struct SearchFilter {
    SearchOrigin* origin;
    uint64_t target;
    float radius;
    float radiusSquared;
    bool exact;
    bool unused;
};

struct Visitor {
    SearchFilter* filter;
};

struct Space;

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
uint32_t BSRandom_UnsignedInt(uint32_t limit);
void TES_ForEachLoadedCellOverlappingAABB(Space* space, Visitor* visitor, uint64_t target, float radius);

// Collects candidates within a radius into a temporary list, picks one at random into the output.
bool TES_FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius(Space* space, uint64_t origin, uint64_t target, float radius, NodeRef* out)
{
    NodeList list;
    list.allocator.heap = 0;
    list.allocator.data = 0;
    list.allocator.capacity = 0;
    BSTArrayBase_ctor(&list.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&list.allocator);
    BSTArrayBase_InitialReserve(&list.base, &functor, 0x20, 8);
    NodeList* listPtr = &list;
    SearchOrigin searchOrigin = { origin, &listPtr };
    SearchFilter filter = { &searchOrigin, target, radius, radius * radius, true, false };
    Visitor visitor = { &filter };
    TES_ForEachLoadedCellOverlappingAABB(space, &visitor, target, radius);
    if (list.base.size != 0) {
        uint32_t index = BSRandom_UnsignedInt(list.base.size);
        SharedNode* previous = out->node;
        SharedNode* chosen = list.begin()[index].node;
        if (previous != chosen) {
            if (chosen)
                chosen->counted.IncRef();
            out->node = chosen;
            if (previous)
                previous->counted.DecRef();
        }
    }
    bool found = out->node != 0;
    if (list.allocator.data) {
        NodeRef* it = list.begin();
        if (list.base.size) {
            size_t n = list.base.size;
            do {
                if (it->node)
                    it->node->counted.DecRef();
                ++it;
                --n;
            } while (n);
        }
        BSScrapArrayAllocator_Deallocate(&list.allocator);
        list.base.size = 0;
    }
    BSTArrayBase_dtor(&list.base);
    return found;
}
}   // namespace f4m_1400ff1d0

// @f4 0x1400ff350
// TES::FindClosestReferenceWithKeywordsWithinRadius   tes.cpp:10849
namespace f4m_1400ff360 {
// twin propagate: copied from matched 0x1400ff130 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400ff360 (bool TES::FindClosestReferenceWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword *>& arKeywordA)), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float DAT_142c48d68;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int TES_ForEachLoadedCellOverlappingAABB_4(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool TES_FindClosestReferenceWithKeywordsWithinRadius(const void* self, const void* arBaseObjectsA, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = DAT_142c48d68;

    FilterBaseObjectStub inner;
    inner.m_pBaseObjects = arBaseObjectsA;
    inner.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &inner;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    TES_ForEachLoadedCellOverlappingAABB_4(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace f4m_1400ff360

// @f4 0x1400ff3f0
// TES::ProcessEvent   tes.cpp:4825
namespace f4m_1400ff400 {
// Returns zero.
int TES_ProcessEvent()
{
    return 0;
}
}   // namespace f4m_1400ff400

// @f4 0x1400ff400
// TES::AllCellsInGridLoaded   tes.cpp:2958
namespace f4m_1400ff410 {
class TESObjectCELL;

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

extern unsigned int DAT_1436d9b50;          // uGridsToLoad
extern unsigned int DAT_1436d4888;          // exterior cell buffer size
extern TESObjectCELL** DAT_1458d0908;       // PreloadedExtCellA data
extern unsigned int DAT_1458d0918;          // PreloadedExtCellA size

class TES
{
public:
    bool AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiGridX, int aiGridY);

    char pad00[0x18];
    GridCellArray* pGridCellA;              // 0x18
    char pad20[0x68 - 0x20];
    TESObjectCELL** pExteriorBuffer;        // 0x68
};

// src: PC_PDB_2019 0x1400ff410
bool TES::AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiGridX, int aiGridY)
{
    if (!apWorldSpace)
        return false;

    unsigned int uiHalf = DAT_1436d9b50 >> 1;
    int iStartX = aiGridX - uiHalf;
    int iStartY = aiGridY - uiHalf;
    for (unsigned int x = 0; x < DAT_1436d9b50; ++x)
    {
        for (unsigned int y = 0; y < DAT_1436d9b50; ++y)
        {
            GridCell* pGridCell = pGridCellA->Get(x, y);
            if (!pGridCell)
                continue;

            TESObjectCELL* pCell = pGridCell->pCell;
            if (!pCell)
            {
                pCell = apWorldSpace->GetCellFromKey(((short)(x + iStartX) << 16) | (unsigned short)(y + iStartY));
                if (!pCell)
                    return false;
            }

            bool bLoaded = false;
            for (unsigned int i = 0; i < DAT_1436d4888 && !bLoaded; ++i)
                bLoaded = pExteriorBuffer[i] == pCell;
            if (!bLoaded)
            {
                int iIndex = -1;
                for (unsigned int i = 0; i < DAT_1458d0918 && iIndex == -1; ++i)
                {
                    if (DAT_1458d0908[i] == pCell)
                        iIndex = i;
                }
                bLoaded = iIndex != -1;
            }
            if (!bLoaded)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1400ff410

// @f4 0x1400ff550
// TES::SetMenuLoadThreadPrefs   tes.cpp:10918
namespace f4m_1400ff560 {
extern "C" {
extern uint8_t DAT_1436d4db0;
extern void* pIOManager;
extern void* DAT_1458cee90;

void BSSystemFileStreamer_SetThreadAffinityEnabled(bool enabled);
void BSTextureStreamer_SetThreadAffinityEnabled(bool enabled);
void BGSCombinedCellGeometryDB_SetThreadAffinityEnabled(bool enabled);
void IOManager_SetThreadAffinityEnabled(void* subsystem, bool enabled);
void ModelLoader_SetThreadAffinityEnabled(void* subsystem, bool enabled);
}

// src: reasoned name from the inverted disable flag passed to five subsystem routines.
void SetSubsystemsDisabled(void*, bool disabled)
{
    if (DAT_1436d4db0) {
        const bool enabled = !disabled;
        BSSystemFileStreamer_SetThreadAffinityEnabled(enabled);
        BSTextureStreamer_SetThreadAffinityEnabled(enabled);
        BGSCombinedCellGeometryDB_SetThreadAffinityEnabled(enabled);
        IOManager_SetThreadAffinityEnabled(pIOManager, enabled);
        ModelLoader_SetThreadAffinityEnabled(DAT_1458cee90, enabled);
    }
}
}   // namespace f4m_1400ff560

// @f4 0x1400ff5c0
// TES::CullGridCells   tes.cpp:957
namespace f4m_1400ff5d0 {
class NiCamera;                 // src: PDB 1.10.155
class NiPoint3;                 // src: PDB 1.10.155
class NiNode;                   // src: PDB 1.10.155
class NiDirectionalLight;       // src: PDB 1.10.155
class NiFogProperty;            // src: PDB 1.10.155
class GridDistantArray;         // src: PDB 1.10.155
class TESDataHandler;           // src: PDB 1.10.155
class TESWorldSpace;            // src: PDB 1.10.155
class TESObjectCELL;
class GridCellArray;

// One entry of the loaded grid block.
struct GridCell                       // src: PDB 1.10.155
{
    TESObjectCELL* pCell;             // 0x00
};

class ExtraDataList                   // src: PDB 1.10.155
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

class TESObjectCELL                   // src: PDB 1.10.155
{
public:
    void Detach(bool abRemove, bool abUpdate);
    void AttachModels(bool abAttach);
    void RegisterCombinedObjectVisibility();

    char pad00[0x44];
    unsigned char cCellState;         // 0x44
    char pad45[0x03];
    ExtraDataList* spExtraList;       // 0x48
};

class GridCellArray                   // src: PDB 1.10.155
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
    void AttachToWorld(NiNode* apRoot, unsigned int auiX, unsigned int auiY);
};

class TESWorldSpace                   // src: PDB 1.10.155
{
public:
    void AttachPortalGraph();
    void DetachPortalGraph();
};

class BGSTerrainManager               // src: PDB 1.10.155
{
public:
    static void Show();
    static void Hide();
};

class NiUpdateData                    // src: PDB 1.10.155
{
public:
    float fTime;                      // 0x00
    NiCamera* pCamera;                // 0x08
    unsigned int Flags;               // 0x10
    unsigned int RenderObjects;       // 0x14
    unsigned int FadeNodeDepth;       // 0x18
};

class NiAVObject                      // src: PDB 1.10.155
{
public:
    void Update(NiUpdateData& akUpdateData);
};

class NiNode : public NiAVObject       // src: PDB 1.10.155
{
};

class TES                             // src: PDB 1.10.155
{
public:
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);

protected:
    void CullGridCells(bool abDisable, const NiPoint3* apPoint);

public:
    char pad00[0x10];                 // vtable, second event sink
    GridDistantArray* pGridDistantA;  // 0x10
    GridCellArray* pGridCellA;        // 0x18
    NiNode* pObjRoot;                 // 0x20
    NiNode* pLODLandRoot;             // 0x28
    NiNode* pObjLODWaterRoot;         // 0x30
    NiDirectionalLight* pObjLight;    // 0x38
    NiFogProperty* pObjFog;           // 0x40
    int iCurrentGridX;                // 0x48
    int iCurrentGridY;                // 0x4c
    int iCurrentQueuedX;              // 0x50
    int iCurrentQueuedY;              // 0x54
    TESObjectCELL* pInteriorCell;     // 0x58
    char pad60[0x78];
    TESWorldSpace* pWorldSpace;       // 0xd8
};

extern unsigned int DAT_1436d9b50;    // uGridsToLoad
extern TESDataHandler* DAT_1458cf080; // TESDataHandler::pinstanceS

void TES::CullGridCells(bool abDisable, const NiPoint3* apPoint) // src: PC_PDB_2019 0x1400ff5d0
{
    if (DAT_1458cf080 == nullptr)
        return;

    for (unsigned int uiX = 0; uiX < DAT_1436d9b50; ++uiX)
    {
        for (unsigned int uiY = 0; uiY < DAT_1436d9b50; ++uiY)
        {
            TESObjectCELL* pCell = pGridCellA->Get(uiX, uiY)->pCell;
            if (abDisable)
            {
                if (pCell != nullptr && pCell->cCellState == 8)
                    pCell->Detach(false, false);
            }
            else if (pCell != nullptr && pCell->cCellState == 4)
            {
                pGridCellA->AttachToWorld(pObjRoot, uiX, uiY);
                pCell->AttachModels(false);
                pCell->RegisterCombinedObjectVisibility();
            }
        }
    }

    if (abDisable)
    {
        TESObjectCELL* pInterior = pInteriorCell;
        if (pInterior == nullptr)
        {
            if (iCurrentGridX == 0x7FFFFFFF || iCurrentGridY == 0x7FFFFFFF)
                pInterior = nullptr;
            else
                pInterior = GetGridCellCell(iCurrentGridX, iCurrentGridY);
        }
        if (pInterior->spExtraList->GetInteriorLODWorldSpace() != nullptr)
            BGSTerrainManager::Show();
        else
            BGSTerrainManager::Hide();
    }
    else
    {
        BGSTerrainManager::Show();
    }

    if (pWorldSpace != nullptr)
    {
        if (abDisable)
            pWorldSpace->DetachPortalGraph();
        else
            pWorldSpace->AttachPortalGraph();
    }

    NiUpdateData kUpdateData;
    kUpdateData.pCamera = nullptr;
    kUpdateData.Flags = 0;
    kUpdateData.RenderObjects = 0;
    kUpdateData.FadeNodeDepth = 0;
    kUpdateData.fTime = 0.0f;
    pLODLandRoot->Update(kUpdateData);
}
}   // namespace f4m_1400ff5d0

// @f4 0x1400ff740
// TES::LoadGridCell   tes.cpp:2094
namespace f4m_1400ff750 {
struct UnkCellData_1400ff750;
struct UnkCellExtra_1400ff750;
struct UnkCellFactory_1400ff750;
struct UnkGridLoader_1400ff750;
struct UnkGridState_1400ff750;
struct UnkLoadQueue_1400ff750;

// A cell: only the fields this function reads or writes.
struct UnkCell_1400ff750
{
    void* vtable;                      // 00
    uint64_t unk08;                    // 08
    uint32_t unk10;                    // 10
    uint32_t formID;                   // 14
    uint64_t unk18;                    // 18
    uint64_t unk20;                    // 20
    uint64_t unk28;                    // 28
    uint64_t unk30;                    // 30
    uint64_t unk38;                    // 38
    uint16_t flags;                    // 40
    uint16_t unk42;                    // 42
    uint8_t unk44;                     // 44
    uint8_t unk45;                     // 45
};

// The world space the cell lives in: only the field this function reads.
struct UnkWorldSpace_1400ff750
{
    void* vtable;                      // 00
};

// The object that loads cells into the loaded grid.
struct UnkCellLoader_1400ff750
{
    void* vtable;                        // 00
    uint64_t unk08;                      // 08
    uint64_t unk10;                      // 10
    UnkGridLoader_1400ff750* grid;       // 18
    UnkGridState_1400ff750* gridState;   // 20
    uint64_t unk28;                      // 28
    uint64_t unk30;                      // 30
    uint64_t unk38;                      // 38
    uint64_t unk40;                      // 40
    uint64_t unk48;                      // 48
    uint64_t unk50;                      // 50
    uint64_t unk58;                      // 58
    uint64_t unk60;                      // 60
    uint64_t unk68;                      // 68
    uint64_t unk70;                      // 70
    uint64_t unk78;                      // 78
    uint64_t unk80;                      // 80
    uint64_t unk88;                      // 88
    uint64_t unk90;                      // 90
    uint64_t unk98;                      // 98
    uint64_t unkA0;                      // A0
    uint64_t unkA8;                      // A8
    uint64_t unkB0;                      // B0
    uint64_t unkB8;                      // B8
    uint8_t unkC0;                       // C0
    bool unkC1;                          // C1
    uint16_t unkC2;                      // C2
    uint32_t unkC4;                      // C4
    uint64_t unkC8;                      // C8
    uint64_t unkD0;                      // D0
    UnkWorldSpace_1400ff750* worldSpace; // D8
};

extern void* DAT_1458cf080;
extern UnkLoadQueue_1400ff750* DAT_1458d0ab8;
extern uint8_t DAT_14374a5c0;
extern const char DAT_142c4bb83[];

UnkCell_1400ff750* TESWorldSpace_LoadCell(UnkWorldSpace_1400ff750* worldSpace, int32_t cellX, int32_t cellY);
void* TESDataHandler_GetCellFromCellCoord(void* factory, int32_t cellX, int32_t cellY, void* worldSpace, bool create);
void TESWorldSpace_AssignPersistentRefsToCell(UnkWorldSpace_1400ff750* worldSpace, UnkCell_1400ff750* cell);
void TESObjectCELL_SetHasTempData(UnkCell_1400ff750* cell, bool value);
UnkCellExtra_1400ff750* TESObjectCELL_GetLocation(UnkCell_1400ff750* cell);
void BGSLocation_LoadLocation(UnkCellExtra_1400ff750* extra);
void BGSLargeRefData_PromoteLargeRefsForCell(void* cellList, UnkCell_1400ff750* cell);
bool GridCellArray_GetAttached(UnkGridLoader_1400ff750* grid, int32_t gridX, int32_t gridY);
void TES_AddToInteriorBuffer(UnkCellLoader_1400ff750* loader, UnkCell_1400ff750* cell);
void TES_AddToExteriorBuffer(UnkCellLoader_1400ff750* loader, UnkCell_1400ff750* cell);
int32_t TESObjectCELL_GetDataY(UnkCell_1400ff750* cell);
int32_t TESObjectCELL_GetDataX(UnkCell_1400ff750* cell);
int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);
void GridCellArray_Set(UnkGridLoader_1400ff750* grid, int32_t gridX, int32_t gridY, UnkCell_1400ff750* cell);
void GridCellArray_AttachToWorld(UnkGridLoader_1400ff750* grid, UnkGridState_1400ff750* state, int32_t gridX, int32_t gridY);
UnkCellData_1400ff750* TESObjectCELL_GetLand(UnkCell_1400ff750* cell);
void TESObjectLAND_LoadVertices(UnkCellData_1400ff750* data, bool first, bool second);
void TESObjectLAND_GetMinMaxLandHeight(UnkCellData_1400ff750* data, float* value);
float TESObjectCELL_GetExteriorWaterHeight(UnkCell_1400ff750* cell);
void BGSAutoWater_GeneratePlaceableWaterForCell(UnkLoadQueue_1400ff750* queue, UnkCell_1400ff750* cell);
void TESObjectLAND_DrawLandBorder(UnkCellData_1400ff750* data, bool value, bool other);

void TES_LoadGridCell(UnkCellLoader_1400ff750* loader, int32_t gridX, int32_t gridY, int32_t cellX, int32_t cellY)
{
    if (loader->worldSpace == 0)
    {
        return;
    }

    UnkCell_1400ff750* cell = TESWorldSpace_LoadCell(loader->worldSpace, cellX, cellY);
    if (cell == 0)
    {
        cell = static_cast<UnkCell_1400ff750*>(
            TESDataHandler_GetCellFromCellCoord(DAT_1458cf080, static_cast<int16_t>(cellX), static_cast<int16_t>(cellY),
                          loader->worldSpace, true));
        TESWorldSpace_AssignPersistentRefsToCell(loader->worldSpace, cell);
        TESObjectCELL_SetHasTempData(cell, true);
        UnkCellExtra_1400ff750* extra = TESObjectCELL_GetLocation(cell);
        if (extra != 0)
        {
            BGSLocation_LoadLocation(extra);
        }
        BGSLargeRefData_PromoteLargeRefsForCell(reinterpret_cast<char*>(loader->worldSpace) + 0x258, cell);
    }

    if (GridCellArray_GetAttached(loader->grid, gridX, gridY))
    {
        if (cell != 0)
        {
            if (cell->flags & 1)
            {
                TES_AddToInteriorBuffer(loader, cell);
            }
            else
            {
                TES_AddToExteriorBuffer(loader, cell);
            }
        }
        return;
    }

    uint32_t formID = cell->formID;
    int32_t cellGridY = TESObjectCELL_GetDataY(cell);
    int32_t cellGridX = TESObjectCELL_GetDataX(cell);
    char message[260];
    BSsprintf(message, sizeof(message), "Loading cell...%s (%i, %i) (%08X)", DAT_142c4bb83,
                  cellGridX, cellGridY, formID);
    GridCellArray_Set(loader->grid, gridX, gridY, cell);
    GridCellArray_AttachToWorld(loader->grid, loader->gridState, gridX, gridY);

    UnkCellData_1400ff750* data = TESObjectCELL_GetLand(cell);
    TESObjectLAND_LoadVertices(data, true, true);
    float value;
    TESObjectLAND_GetMinMaxLandHeight(TESObjectCELL_GetLand(cell), &value);

    // The loader marks the cell as pending while its data is below the limit.
    if (!(value >= TESObjectCELL_GetExteriorWaterHeight(cell)))
    {
        cell->flags |= 2;
    }
    else
    {
        cell->flags &= ~2;
    }

    if (DAT_14374a5c0 != 0)
    {
        uint8_t shifted = static_cast<uint8_t>(cell->flags >> 1);
        if ((shifted & 1) && cell->unk45 == 0)
        {
            BGSAutoWater_GeneratePlaceableWaterForCell(DAT_1458d0ab8, cell);
        }
    }
    TESObjectLAND_DrawLandBorder(data, loader->unkC1, false);
}
}   // namespace f4m_1400ff750

// @f4 0x1400ff960
// TES::ReloadGridCells   tes.cpp:1787
namespace f4m_1400ff970 {
// An array position.
template <class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pCurrent(arOther.pCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
    void clear()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class TESObjectCELL;

template <class T, class Allocator, class U> bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const U& arValue);

// src: PC_PDB_2019 (NiUpdateData)
struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}

    float fTime;
    void* pCamera;
    void* pVisibleSet;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject
{
public:
    // NiAVObject::Update.
    void NiAVObject_Update(NiUpdateData& arData);

    char pad00[0xa0];
    NiPoint3 kWorldTranslate;
};

// src: PC_PDB_2019 (GridCellArray)
class GridCellArray
{
public:
    virtual ~GridCellArray();
    virtual void DetachAll();
    virtual void KillAll();
    virtual bool SetCenter(int aiX, int aiY);

    void EnableQueuedCellAttachDetach(bool abEnable);
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool IsRefListLocked();
};

// src: PC_PDB_2019 (BGSTerrainManager)
class BGSTerrainManager
{
public:
    enum UPDATE_TYPE
    {
        UPDATE_NONE,
        UPDATE_NORMAL,
        UPDATE_FORCE
    };

    void UnloadAll(bool abImmediate, bool abKeepRoot);
    void Update(const NiPoint3& arPosition, const UPDATE_TYPE& areType, bool abForce);
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    void FreeLoadedWorldData();
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    // TESDataHandler::UnloadCell.
    void TESDataHandler_UnloadCell(TESObjectCELL* apCell);
    void CloseAllTES(bool abForce);
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 4
};

// src: PC_PDB_2019 (IOManager)
class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

namespace BSTextureDB
{
void PurgeUnusedTextures(bool abForce);
} // namespace BSTextureDB

// src: PC_PDB_2019 (MODEL_COUNT_TYPE)
enum MODEL_COUNT_TYPE
{
    MODEL_COUNT_FULL,
    MODEL_COUNT_GRID
};

// The camera whose root node marks where terrain loads.
struct PlayerCameraRoot
{
    char pad000[0x140];
    NiAVObject* pCameraRoot;
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    void ReloadGridCells(bool abFullreload);
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
    // TES::SetWorldSpace.
    void TES_SetWorldSpace(TESWorldSpace* apWorldSpace, bool abInitPositionVars);

protected:
    void GridArrayLoad();

public:
    char pad00[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x8];
    NiAVObject* pLODLandRoot;
    char pad30[0x18];
    int iCurrentGridX;
    int iCurrentGridY;
    char pad50[0x8];
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    char pad70[0x5a];
    bool bAllowUnusedPurge;
    char padCB[0xd];
    TESWorldSpace* pWorldSpace;
};

extern TESDataHandler* DAT_1458cf080;
extern ProcessLists* DAT_1458cee98;
extern IOManager* pIOManager;
extern PlayerCameraRoot* Main_spWorldRoot;
// The grid size setting.
extern Setting iExteriorBufferSize_f;
// TES::bReloading.
extern bool bReloading_f;
// The preloaded exterior cells.
extern BSTArray<TESObjectCELL*, BSTArrayHeapAllocator> DAT_1458d0908;

// Marks the grid as reloading and holds back queued cell attaches for its lifetime.
struct GridReloadGuard
{
    explicit GridReloadGuard(GridCellArray* apGrid) : pGrid(apGrid)
    {
        bReloading_f = true;
        pGrid->EnableQueuedCellAttachDetach(false);
    }
    ~GridReloadGuard()
    {
        bReloading_f = false;
        pGrid->EnableQueuedCellAttachDetach(true);
    }

    GridCellArray* pGrid;
};

// src: PC_PDB_2019 0x1400ff970
void TES::ReloadGridCells(bool abFullreload)
{
    if (DAT_1458cf080 && !pInteriorCell && !bReloading_f)
    {
        GridReloadGuard kGuard(pGridCellA);
        if (abFullreload && pWorldSpace)
        {
            pGridCellA->DetachAll();
            pWorldSpace->GetTerrainManager(false)->UnloadAll(true, false);
            BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_FORCE;
            pWorldSpace->GetTerrainManager(false)->Update(Main_spWorldRoot->pCameraRoot->kWorldTranslate, eType, false);
            pGridCellA->SetCenter(iCurrentGridX, iCurrentGridY);
            TESWorldSpace* pOldWorldSpace = pWorldSpace;
            for (unsigned int i = 0; i < iExteriorBufferSize_f.uValue.u; ++i)
            {
                if (pExteriorBuffer[i] && !pExteriorBuffer[i]->IsRefListLocked())
                {
                    DAT_1458cf080->TESDataHandler_UnloadCell(pExteriorBuffer[i]);
                    RemoveFirstEqualFast(DAT_1458d0908, pExteriorBuffer[i]);
                    pExteriorBuffer[i] = 0;
                }
            }
            for (BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>::iterator it = DAT_1458d0908.begin(), itEnd = DAT_1458d0908.end(); it != itEnd; ++it)
                DAT_1458cf080->TESDataHandler_UnloadCell(*it);
            DAT_1458d0908.clear();
            int iLoaded = 0;
            for (__int64 i = 0; i < iExteriorBufferSize_f.uValue.i; ++i)
            {
                if (pExteriorBuffer[i])
                    ++iLoaded;
            }
            if (!iLoaded && pWorldSpace)
            {
                pWorldSpace->FreeLoadedWorldData();
                pWorldSpace = 0;
            }
            TES_SetWorldSpace(pOldWorldSpace, true);
            if (bAllowUnusedPurge)
                BSTextureDB::PurgeUnusedTextures(false);
            InitModelsToLoad(MODEL_COUNT_FULL);
            GridArrayLoad();
            pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_CRITICAL);
            DAT_1458cee98->ProcessInitPackageLocationsQueue();
            DAT_1458cee98->ProcessInitAnimPositionQueue();
            DAT_1458cee98->ProcessSyncPositionQueue();
            pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_CRITICAL);
        }
        else
        {
            pGridCellA->SetCenter(iCurrentGridX, iCurrentGridY);
            InitModelsToLoad(MODEL_COUNT_GRID);
            GridArrayLoad();
        }
        NiUpdateData UpdateData;
        pLODLandRoot->NiAVObject_Update(UpdateData);
        if (bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
        DAT_1458cf080->CloseAllTES(false);
    }
}
}   // namespace f4m_1400ff970

// @f4 0x1400ffc90
// TES::GridArrayLoad   tes.cpp:2988
namespace f4m_1400ffca0 {
class TESObjectCELL {
public:
    char formAndComponents[64];
    unsigned short cellFlags, gameFlags;
    unsigned char cellState;
};
class TESWorldSpace {
public:
    char formHeader[20];
    unsigned formID;
};
class TESDataHandler;
class ProcessLists;
class BGSSaveLoadGame {
public:
    char loadState[0x360];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class NiUpdateData {
public:
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
};
class NiAVObject {};
class NiNode : public NiAVObject {
public:
    char objectAndChildren[0x134];
    unsigned short childCount;
};
class TES {
public:
    void* eventSinks[2];
    void *pGridDistantA, *pGridCellA, *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot, *pObjLight, *pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL *pInteriorCell, **pInteriorBuffer, **pExteriorBuffer;
    unsigned iTempInteriorBufferSize, iTempExteriorBufferSize;
    int iSaveGridX, iSaveGridY;
    char loadingState[88];
    TESWorldSpace* pWorldSpace;
protected:
    void GridArrayLoad();
};

extern bool TES_bLoadingMenuOpen, DAT_1436d4dc8, DAT_1465422a0, DAT_1436d4de0;
extern unsigned DAT_1436d9b50, DAT_1436d4888;
extern TESDataHandler* DAT_1458cf080;
extern TES* tes_f;
extern BGSSaveLoadGame* pSaveLoadGame;
extern ProcessLists* DAT_1458cee98;
extern TESObjectCELL** DAT_1458d0908;
extern BSTArrayBase DAT_1458d0918;
extern __declspec(thread) unsigned etMemContextS, BGSSaveLoadGame_iThreadSpecificFlags;
extern void BGSCombinedCellGeometryDB_PreloadGrid(unsigned, int, int, TESWorldSpace*, int);
extern void TES_LoadGridCell(TES*, int, int, int, int);
extern TESObjectCELL* TESDataHandler_GetCellFromCellCoord(TESDataHandler*, int, int, TESWorldSpace*, bool);
extern bool TES_IsInteriorBuffered(TES*, TESObjectCELL*);
extern void TES_AddToInteriorBuffer(TES*, TESObjectCELL*);
extern void TES_AddToExteriorBuffer(TES*, TESObjectCELL*);
extern void BGSSaveLoadGame_InitForms(BGSSaveLoadGame*, bool);
extern void ProcessLists_ProcessInitPackageLocationsQueue(ProcessLists*);
extern void TESObjectCELL_AttachModels(TESObjectCELL*, bool);
extern void TESObjectCELL_AttachCombinedObjectArt(TESObjectCELL*);
extern NiNode* TESObjectCELL_Load3D(TESObjectCELL*);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern void TESWorldSpace_AttachMultiBoundNodes(TESWorldSpace*);

static inline int FindCell(TESObjectCELL* cell)
{
    unsigned count = DAT_1458d0918.size;
    int index = -1;
    unsigned i = 0;
    for (; i < count && index == -1; ++i)
        if (DAT_1458d0908[i] == cell) index = i;
    return index;
}

static inline bool IsExteriorBuffered(TESObjectCELL* cell)
{
    bool found = false;
    for (unsigned i = 0; i < DAT_1436d4888 && !found; ++i)
        found = tes_f->pExteriorBuffer[i] == cell;
    if (!found) {
        found = FindCell(cell) != -1;
    }
    return found;
}

class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned previous;
};

// src: PC_PDB_2019 0x1400ffca0
void TES::GridArrayLoad()
{
    ScopedMemoryContext context(0x67);
    bool previousSetting = DAT_1465422a0;
    DAT_1465422a0 = TES_bLoadingMenuOpen ? DAT_1436d4dc8 : previousSetting;
    short startX = short(iCurrentGridX - (DAT_1436d9b50 >> 1));
    short startY = short(iCurrentGridY - (DAT_1436d9b50 >> 1));
    bool combined = false;
    if (TES_bLoadingMenuOpen) combined = true;
    pSaveLoadGame->flags |= 0x10;
    if (TES_bLoadingMenuOpen && DAT_1436d4de0)
        BGSCombinedCellGeometryDB_PreloadGrid(pWorldSpace->formID, startX, startY, pWorldSpace, 0);
    short gridSize = short(DAT_1436d9b50);
    for (short x = 0; x < gridSize; ++x) {
        for (short y = 0; y < gridSize; ++y) {
            TES_LoadGridCell(this, x, y, startX + x, startY + y);
            TESObjectCELL* cell = TESDataHandler_GetCellFromCellCoord(DAT_1458cf080, startX + x, startY + y, pWorldSpace, false);
            if (cell) {
                bool interior = (cell->cellFlags & 1) != 0;
                if (interior ? TES_IsInteriorBuffered(tes_f, cell) : IsExteriorBuffered(cell)) {
                    if (interior) TES_AddToInteriorBuffer(this, cell);
                    else TES_AddToExteriorBuffer(this, cell);
                }
            }
        }
    }
    pSaveLoadGame->flags &= ~0x10u;
    if (!pSaveLoadGame->HasFlag(1)) {
        bool allowChanges = !(BGSSaveLoadGame_iThreadSpecificFlags & 1);
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        bool initializing = ((BGSSaveLoadGame_iThreadSpecificFlags >> 3) & 1) != 0;
        BGSSaveLoadGame_iThreadSpecificFlags |= 8;
        BGSSaveLoadGame_InitForms(pSaveLoadGame, false);
        if (initializing) BGSSaveLoadGame_iThreadSpecificFlags |= 8;
        else BGSSaveLoadGame_iThreadSpecificFlags &= ~8u;
        if (!allowChanges) BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        else BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    }
    ProcessLists_ProcessInitPackageLocationsQueue(DAT_1458cee98);
    gridSize = short(DAT_1436d9b50);
    for (short x = 0; x < gridSize; ++x) {
        for (short y = 0; y < gridSize; ++y) {
            if (pWorldSpace) {
                TESObjectCELL* cell = TESDataHandler_GetCellFromCellCoord(DAT_1458cf080, startX + x, startY + y, pWorldSpace, false);
                if (cell) {
                    if (cell->cellState == 7) {
                        TESObjectCELL_AttachModels(cell, !combined);
                        TESObjectCELL_AttachCombinedObjectArt(cell);
                        NiNode* root = TESObjectCELL_Load3D(cell);
                        if (!root->childCount) {
                            NiUpdateData UpdateData;
                            NiAVObject_Update(root, UpdateData);
                        }
                    }
                    if (cell->cellFlags & 1) TES_AddToInteriorBuffer(this, cell);
                    else TES_AddToExteriorBuffer(this, cell);
                }
            }
        }
    }
    if (pWorldSpace) TESWorldSpace_AttachMultiBoundNodes(pWorldSpace);
    DAT_1465422a0 = TES_bLoadingMenuOpen ? previousSetting : DAT_1465422a0;

}
}   // namespace f4m_1400ffca0

// @f4 0x140100ff0
// `anonymous namespace'::SetCullCellMarkers   tes.cpp:1086
namespace f4m_140101000 {
struct TESObjectREFR;
struct NiAVObject;

// One element of a cell's reference array: an intrusive object pointer.
struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

// The data pointer and element count of the reference array, using the shared array base types.
struct CellReferenceArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Subset of TESObjectCELL used by this function.  // src: PDB 1.10.155
struct TESObjectCELL {
    char padding0[112];
    CellReferenceArray ReferencesA;
    char padding1[192 - 112 - sizeof(CellReferenceArray)];
    BSSpinLock kSpinLock;
};
static_assert(offsetof(TESObjectCELL, kSpinLock) == 192, "TESObjectCELL kSpinLock offset");

// The child list of a 3D node.  // src: PDB 1.10.155
struct NiNode {
    char padding0[0x128];
    NiAVObject** m_kChildren;
    char padding1[2];
    uint16_t m_usSize;
};

// The virtual table of an NiAVObject: SetAppCulled occupies slot 45.  // src: PDB 1.10.155
struct NiAVObjectVTable {
    void* reserved[45];
    void (*SetAppCulled)(NiAVObject*, bool);
};

struct NiAVObject {
    NiAVObjectVTable* vtable;
};

// Visitor used while walking the cell's references.  // src: PDB 1.10.155
struct SetCullMarkersFunctor {
    bool bCull;
};

NiNode* TESObjectCELL_Get3D(TESObjectCELL* cell);                            // TESObjectCELL::Get3D
void TESObjectCELL_CullNonMarkerNodeMarkers(TESObjectCELL* cell, bool cull);                    // TESObjectCELL::CullNonMarkerNodeMarkers
uint32_t SetCullMarkersFunctor_op_call(SetCullMarkersFunctor* func, NiPointerTESObjectREFR* ref); // SetCullMarkersFunctor::operator()

namespace {

void SetCullCellMarkers(TESObjectCELL* arCell, bool abCull) // src: PC_PDB_2019 0x140101000
{
    NiNode* node = TESObjectCELL_Get3D(arCell);
    int index;
    uint32_t status = 1;
    if (node != nullptr && 1 < node->m_usSize)
    {
        NiAVObject* object = node->m_kChildren[1];
        if (object != nullptr)
            object->vtable->SetAppCulled(object, abCull);
    }
    TESObjectCELL_CullNonMarkerNodeMarkers(arCell, abCull);

    SetCullMarkersFunctor func;
    func.bCull = abCull;

    BSAutoLock<BSSpinLock> lock(arCell->kSpinLock);

    index = static_cast<int>(arCell->ReferencesA.base.size) - 1;
    if (index >= 0)
    {
        do
        {
            if (status != 1)
                break;
            NiPointerTESObjectREFR* refs = reinterpret_cast<NiPointerTESObjectREFR*>(arCell->ReferencesA.allocator.data);
            status = SetCullMarkersFunctor_op_call(&func, &refs[static_cast<uint32_t>(index)]);
        } while (--index >= 0);
    }
}

} // namespace
}   // namespace f4m_140101000

// @f4 0x1401020e0
// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_d9d19665ba17dbab31edb7d264b681f2> >   bstarray.h:614
namespace f4m_1401020f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

class TESActorBase;

// src: PC_PDB_2019 (BSTTuple: a pair)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<TESActorBase*, unsigned short> ActorBaseCount;

// The lambda in TES.cpp that finds and removes the entry of one actor base.
class lambda_d9d19665ba17dbab31edb7d264b681f2
{
public:
    BSContainer::ForEachResult operator()(const ActorBaseCount& arEntry, bool& rbRemove) const
    {
        const bool bFound = arEntry.first == pActorBase;
        rbRemove = bFound;
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    TESActorBase* pActorBase;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1401020f0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ActorBaseCount>::ConditionalRemove<lambda_d9d19665ba17dbab31edb7d264b681f2>(
    const lambda_d9d19665ba17dbab31edb7d264b681f2& aFunctor, bool abRemoveFast);
}   // namespace f4m_1401020f0

// @f4 0x140103d90
// TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::CollectReferences> > >   tesobjectcell.h:780
namespace f4m_140103da0 {
// TESObjectCELL_ForEachReference: under the owner's spin lock, hands the owner's items to TES_FilterRefsByRadius_op_call with the visitor, last item
// first, stopping when it returns anything but 1 (continue); returns the last result. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock) and BSTArray header; the owner and visitor are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Visitor;

uint32_t TES_FilterRefsByRadius_op_call(Visitor& visitor, void* item);

struct LockedItemList
{
    uint32_t TESObjectCELL_ForEachReference(Visitor& visitor);

    uint8_t unknown000[0x70];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unknown084[0x3c];
    BSSpinLock lock;
};

uint32_t LockedItemList::TESObjectCELL_ForEachReference(Visitor& visitor)
{
    AutoLock guard(lock);
    uint32_t result = 1;
    for (int32_t i = base.size - 1; i >= 0 && result == 1; --i)
    {
        void* item = static_cast<void**>(allocator.data)[i];
        result = TES_FilterRefsByRadius_op_call(visitor, item);
    }
    return result;
}
}   // namespace f4m_140103da0

// @f4 0x140103e30
// TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::FindClosestReference> > >   tesobjectcell.h:780
namespace f4m_140103e40 {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int TES_FilterRefsByRadius_op_call_2(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_2(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = TES_FilterRefsByRadius_op_call_2(context, item);
    }
    return result;
}
}   // namespace f4m_140103e40

// @f4 0x140103f70
// TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > >   tesobjectcell.h:780
namespace f4m_140103f80 {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int TES_FilterRefsByRadius_op_call_3(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_3(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = TES_FilterRefsByRadius_op_call_3(context, item);
    }
    return result;
}
}   // namespace f4m_140103f80

// @f4 0x140104010
// TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::CollectReferences> > >   tesobjectcell.h:780
namespace f4m_140104020 {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int TES_FilterRefsByRadius_op_call_4(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_4(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = TES_FilterRefsByRadius_op_call_4(context, item);
    }
    return result;
}
}   // namespace f4m_140104020

// @f4 0x140104150
// TESObjectCELL::ForEachReference<`anonymous namespace'::GatherQueuedRefFunctor>   tesobjectcell.h:780
namespace f4m_140104160 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140104160Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (usRefScale at 0x108, eModelState at 0x10a)
class TESObjectREFR {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* pObjectReference;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A BSTArray<TESObjectREFR*> on the heap allocator.
class Unknown140104160Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESObjectREFR* apRef)
    {
        Unknown140104160Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESObjectREFR*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            TESObjectREFR** slot = static_cast<TESObjectREFR**>(data) + index;
            if (slot) {
                *slot = apRef;
            }
        }
    }
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140104160Result {
    kStop = 0,
    kContinue = 1,
};

// Collects the references whose model is queued.  src: PC_PDB_2019 (anonymous namespace)::GatherQueuedRefFunctor
struct Unknown140104160Gather {
    Unknown140104160Result operator()(TESObjectREFR* apRef)
    {
        if (apRef->eModelState == 1) {
            kRefs.Add(apRef);
        }
        return kContinue;
    }

    Unknown140104160Array kRefs;
};

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0)
class TESObjectCELL {
public:
    // Visits every reference of the cell, last first.  src: PC_PDB_2019 0x140104160 (TESObjectCELL::ForEachReference)
    Unknown140104160Result TESObjectCELL_ForEachReference_5(Unknown140104160Gather& aFunc);

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    BSSpinLock kSpinLock;
};

Unknown140104160Result TESObjectCELL::TESObjectCELL_ForEachReference_5(Unknown140104160Gather& aFunc)
{
    BSAutoLock<BSSpinLock> kLock(kSpinLock);
    Unknown140104160Result eResult = kContinue;
    for (int32_t i = ReferencesA.size - 1; i >= 0 && eResult == kContinue; --i) {
        eResult = aFunc(static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i]);
    }
    return eResult;
}
}   // namespace f4m_140104160

// @f4 0x140104300
// TESObjectCELL::ForEachReference<`anonymous namespace'::SetCullMarkersMultiBoundFunctor>   tesobjectcell.h:798
namespace f4m_140104310 {
class Actor_140104310 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void SetFlag(bool a_flag);   // +0x168
};

class TESObjectREFR {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual Actor_140104310* AsActor();   // +0x460

    uint8_t unk08[0xe0 - 8];
    void* baseObject;                       // +0xe0
};

template <class T>
class NiPointer {
public:
    T* object;
};

struct SetCullMarkersMultiBoundFunctor_140104310 {
    void* form;
    bool flag;
};

struct TESObjectCELL {
    uint32_t TESObjectCELL_ForEachReference_6(const SetCullMarkersMultiBoundFunctor_140104310& a_functor);

    uint8_t unk00[0x70];
    NiPointer<TESObjectREFR>* refs;   // +0x70
    uint64_t capacity;                // +0x78
    uint32_t count;                   // +0x80
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;                  // +0xc0
};

// TESObjectCELL::ForEachReference<(anonymous namespace)::SetCullMarkersMultiBoundFunctor> in the 2019 build's
// symbols (the functor's type has internal linkage, so this keeps its placeholder name). For every reference whose
// base is the functor's multibound (last first, under the cell lock): sets its cull-marker flag.
uint32_t TESObjectCELL::TESObjectCELL_ForEachReference_6(const SetCullMarkersMultiBoundFunctor_140104310& a_functor)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (int64_t i = static_cast<int32_t>(count - 1); i >= 0; --i) {
        NiPointer<TESObjectREFR>& ref = refs[i];
        if (ref.object && ref.object->AsActor() && ref.object->baseObject == a_functor.form) {
            ref.object->AsActor()->SetFlag(a_functor.flag);
        }
    }
    return 1;
}
}   // namespace f4m_140104310

// @f4 0x1401043e0
// TESObjectCELL::ForEachReference<<lambda_563a471e895fbcb98a0f4da776dae2f3> >   tesobjectcell.h:780
namespace f4m_1401043f0 {
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* object;
};

namespace TESObjectREFR_Events {
    void SendInitScript(const NiPointer<TESObjectREFR>& a_ref);
}

struct TESObjectCELL_1401043f0 {
    uint8_t unk00[0x70];
    NiPointer<TESObjectREFR>* refs;   // +0x70
    uint64_t capacity;                // +0x78
    uint32_t count;                   // +0x80
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;                  // +0xc0
};

// TESObjectCELL::ForEachReference<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give it
// here). Sends the init-script event to every reference in the cell, last first, under the cell's lock.
uint32_t TESObjectCELL_ForEachReference_7(TESObjectCELL_1401043f0* a_cell)
{
    BSAutoLock<BSSpinLock> guard(a_cell->lock);
    for (int64_t i = static_cast<int32_t>(a_cell->count - 1); i >= 0; --i) {
        if (a_cell->refs[i].object) {
            TESObjectREFR_Events::SendInitScript(a_cell->refs[i]);
        }
    }
    return 1;
}
}   // namespace f4m_1401043f0

// @f4 0x140106ff0
// TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::CollectReferences> > > >::operator()   tes.h:645
namespace f4m_140107000 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(B140107120*, float*, float*);
extern int TESObjectCELL_ForEachReference(B140107120*, void*);

int TES_FilterCellByAABB_op_call(A140107120* a, B140107120* b)
{
    float x, y;
    TESObjectCELL_GetWorldXandY(b, &x, &y);
    float c = CELL_WIDTH_FLOAT;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return TESObjectCELL_ForEachReference(b, *a->out);
}
}   // namespace f4m_140107000

// @f4 0x140107080
// TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::FindClosestReference> > > >::operator()   tes.h:645
namespace f4m_140107090 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(B140107120*, float*, float*);
extern int TESObjectCELL_ForEachReference_2(B140107120*, void*);

int TES_FilterCellByAABB_op_call_2(A140107120* a, B140107120* b)
{
    float x, y;
    TESObjectCELL_GetWorldXandY(b, &x, &y);
    float c = CELL_WIDTH_FLOAT;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return TESObjectCELL_ForEachReference_2(b, *a->out);
}
}   // namespace f4m_140107090

// @f4 0x140107110
// TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::CollectReferences> > > >::operator()   tes.h:645
namespace f4m_140107120 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(B140107120*, float*, float*);
extern int TESObjectCELL_ForEachReference_8(B140107120*, void*);

int TES_FilterCellByAABB_op_call_3(A140107120* a, B140107120* b)
{
    float x, y;
    TESObjectCELL_GetWorldXandY(b, &x, &y);
    float c = CELL_WIDTH_FLOAT;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return TESObjectCELL_ForEachReference_8(b, *a->out);
}
}   // namespace f4m_140107120

// @f4 0x1401071a0
// TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > > >::operator()   tes.h:645
namespace f4m_1401071b0 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(B140107120*, float*, float*);
extern int TESObjectCELL_ForEachReference_3(B140107120*, void*);

int TES_FilterCellByAABB_op_call_4(A140107120* a, B140107120* b)
{
    float x, y;
    TESObjectCELL_GetWorldXandY(b, &x, &y);
    float c = CELL_WIDTH_FLOAT;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return TESObjectCELL_ForEachReference_3(b, *a->out);
}
}   // namespace f4m_1401071b0

// @f4 0x140107230
// TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::CollectReferences> > > >::operator()   tes.h:645
namespace f4m_140107240 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(B140107120*, float*, float*);
extern int TESObjectCELL_ForEachReference_4(B140107120*, void*);

int TES_FilterCellByAABB_op_call_5(A140107120* a, B140107120* b)
{
    float x, y;
    TESObjectCELL_GetWorldXandY(b, &x, &y);
    float c = CELL_WIDTH_FLOAT;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return TESObjectCELL_ForEachReference_4(b, *a->out);
}
}   // namespace f4m_140107240

// @f4 0x1401072c0
// TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::FindClosestReference> > > >::operator()   tes.h:645
namespace f4m_1401072d0 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(B140107120*, float*, float*);
extern int TESObjectCELL_ForEachReference_9(B140107120*, void*);

int TES_FilterCellByAABB_op_call_6(A140107120* a, B140107120* b)
{
    float x, y;
    TESObjectCELL_GetWorldXandY(b, &x, &y);
    float c = CELL_WIDTH_FLOAT;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return TESObjectCELL_ForEachReference_9(b, *a->out);
}
}   // namespace f4m_1401072d0

// @f4 0x140107560
// `anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::CollectReferences>::operator()   tes.cpp:10618
namespace f4m_140107570 {
extern "C" int BSTArray_Add(__int64, __int64);

static __forceinline void Help_1(unsigned int& v1008, __int64& v1005, __int64& v1009, __int64& v1003)
{
    v1008 = (unsigned int)(*(int*)((char*)(v1005) + 24));
    v1009 = (__int64)(*(__int64*)((char*)(v1003) + 224));
}

static __forceinline void Help_2(__int64& v1011, __int64 v1005, unsigned int& v1006, __int64 v1010, __int64 v1009, unsigned int v1007)
{
    v1011 = (__int64)(*(__int64*)((char*)(v1005) + 8));
    v1006 = (unsigned int)(((__int64)*(__int64*)((char*)(v1010) + v1011) == v1009) ? v1007 : v1006);
}
static inline void Help_3(__int64& v1004, __int64 a0, __int64& v1003, __int64 a1)
{
    v1004 = (__int64)((__int64)(a0));
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
}

int FilterReferencesOfAnyBaseObjectOfSet_op_call(__int64 a0, __int64 a1, int a2)
{
    
    __int64 v1004;
    __int64 v1005;
    
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    
    
    __int64 v1012;
    __int64 v1013;
    unsigned int v1027;
    unsigned int v1030;
    __int64 v1003;
    v1004 = (__int64)((__int64)(a0));
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    __int64 v1011;
    if (v1003 != (__int64)0) {
        __int64 v1010;
        unsigned int v1006;
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
        v1006 = (unsigned int)((int)(-1));
        v1007 = (unsigned int)((unsigned int)0);
        {
            unsigned int& v1008_in1 = v1008;
            __int64& v1005_in1 = v1005;
            __int64& v1009_in1 = v1009;
            __int64& v1003_in1 = v1003;
            v1008_in1 = (unsigned int)(*(int*)((char*)(v1005_in1) + 24));
            v1009_in1 = (__int64)(*(__int64*)((char*)(v1003_in1) + 224));
        }
        if (v1008 != (unsigned int)0) {
            v1010 = (unsigned int)(v1007);
            L1401075a3:;
            if (v1006 == (unsigned int)(-1)) {
                Help_2(v1011, v1005, v1006, v1010, v1009, v1007);
                v1007 = (unsigned int)(v1007 + (unsigned int)1);
                v1010 = (__int64)(v1010 + (__int64)8);
                if (v1007 < v1008) goto L1401075a3;
                if (v1006 == (unsigned int)(-1)) {
                  ;
          {
            v1027 = (unsigned int)((int)1);
          return (int)((int)(v1027));
          }
                }
            }
            v1012 = (__int64)(*(__int64*)((char*)(v1004) + 8));
            v1013 = (__int64)(*(__int64*)((char*)(v1012)));
            BSTArray_Add((__int64)(v1013), (__int64)((__int64)(a1)));
        }
        ;
        v1027 = (unsigned int)((int)1);
        return (int)((int)(v1027));
    }
    else {
    v1030 = (unsigned int)((int)1);
    return (int)((int)(v1030));
}
}
}   // namespace f4m_140107570

// @f4 0x1401075e0
// `anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference>::operator()   tes.cpp:10618
namespace f4m_1401075f0 {
class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) const { return static_cast<T*>(this->data)[i]; }
    uint32_t GetItemIndex(const T& aItem) const {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i) {
            if ((*this)[i] == aItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

template <class T>
class NiPointer_1401075f0 {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
enum ForEachResult_1401075f0 {
    Stop = 0,
    Continue = 1,
};
}

// Only the base object pointer at +0xE0 (OBJ_REFR::objectReference) is read here.
class TESObjectREFR_1401075f0 {
public:
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    TESBoundObject* pObjectReference;
};

// The set of base objects the filter accepts; its object array starts at +0x8.
struct BaseObjectSet_1401075f0 {
    void* pUnknown00;
    BSTArray<TESBoundObject*, BSTArrayHeapAllocator> Objects;
};

// `anonymous namespace'::FindClosestReference (placeholder name).
struct FindClosestReference_1401075f0;

// `anonymous namespace'::FindClosestReference::operator()
BSContainer::ForEachResult_1401075f0 FindClosestReference_op_call(FindClosestReference_1401075f0* apThis, NiPointer_1401075f0<TESObjectREFR_1401075f0>& aspRef);

// `anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference>
struct FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_1401075f0 {
    BSContainer::ForEachResult_1401075f0 FilterReferencesOfAnyBaseObjectOfSet_op_call_2(NiPointer_1401075f0<TESObjectREFR_1401075f0>& aspRef) const;

    const BaseObjectSet_1401075f0* pSet;
    FindClosestReference_1401075f0* pFunctor;
};

// addr: 0x1401075f0
// src: public PC_PDB_2019 0x1401075f0
// `anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>::operator()
BSContainer::ForEachResult_1401075f0 FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_1401075f0::FilterReferencesOfAnyBaseObjectOfSet_op_call_2(
    NiPointer_1401075f0<TESObjectREFR_1401075f0>& aspRef) const {
    BSContainer::ForEachResult_1401075f0 eResult = BSContainer::Continue;
    if (aspRef) {
        if (pSet->Objects.GetItemIndex(aspRef->GetObjectReference()) != (uint32_t)-1) {
            eResult = FindClosestReference_op_call(pFunctor, aspRef);
        }
    }
    return eResult;
}
}   // namespace f4m_1401075f0

// @f4 0x140107690
// `anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::CollectReferences>::operator()   tes.cpp:10561
namespace f4m_1401076a0 {

class ScrapHeap;
class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1401076a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0)
class TESObjectREFR {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown1401076a0RefPtr {
public:
    Unknown1401076a0RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    Unknown1401076a0RefPtr(const Unknown1401076a0RefPtr& arPointer) : m_pObject(arPointer.m_pObject)
    {
        TESObjectREFR* pObject = arPointer.m_pObject;
        if (pObject) {
            pObject->kRefObject.IncRefCount();
        }
        m_pObject = pObject;
    }
    ~Unknown1401076a0RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    TESObjectREFR* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

    TESObjectREFR* m_pObject;
};

// A BSScrapArray<NiPointer<TESObjectREFR> >.
class Unknown1401076a0RefArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1401076a0RefPtr& arItem)
    {
        Unknown1401076a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown1401076a0RefPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1401076a0RefPtr*>(pBuffer) + index) Unknown1401076a0RefPtr(arItem);
        }
    }
};

// Collects every reference it is given.  src: PC_PDB_2019 (anonymous namespace)::CollectReferences
struct Unknown1401076a0Collect {
    BSContainer::ForEachResult operator()(const Unknown1401076a0RefPtr& aspRef) const
    {
        rReferences.Add(aspRef);
        return BSContainer::kContinue;
    }

    Unknown1401076a0RefArray& rReferences;
};

// Passes on the references whose base object is the one it looks for.
// src: PC_PDB_2019 (anonymous namespace)::FilterReferencesOfBaseObject<CollectReferences>
struct Unknown1401076a0Filter {
    // operator()  src: PC_PDB_2019 0x1401076a0
    BSContainer::ForEachResult FilterReferencesOfBaseObject_op_call(TESObjectREFR* apRef) const;

    const TESForm* pBaseObject;
    const Unknown1401076a0Collect& rFunctor;
};

BSContainer::ForEachResult Unknown1401076a0Filter::FilterReferencesOfBaseObject_op_call(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Unknown1401076a0RefPtr spRef(apRef);
    if (spRef && spRef->pObjectReference == pBaseObject) {
        result = rFunctor(spRef);
    }
    return result;
}
}   // namespace f4m_1401076a0

// @f4 0x140107740
// `anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::FindClosestReference>::operator()   tes.cpp:10561
namespace f4m_140107750 {
extern "C" uint32_t FindClosestReference_op_call(void* visitor, void** reference);

// src: reasoned name from the owner check and reference-counted visit.
uint32_t VisitReferenceIfOwnerMatches(const uintptr_t* context, void* reference)
{
    uint32_t result = 1;
    void* heldReference = reference;

    if (reference) {
        unsigned char* object = static_cast<unsigned char*>(reference);
        _InterlockedIncrement(reinterpret_cast<long*>(object + 0x28));

        if (*reinterpret_cast<const uintptr_t*>(object + 0xE0) == context[0]) {
            result = FindClosestReference_op_call(reinterpret_cast<void*>(context[1]), &heldReference);
        }

        unsigned char* handle = object + 0x20;
        uint32_t remaining = static_cast<uint32_t>(
            _InterlockedExchangeAdd(reinterpret_cast<long*>(handle + 8), -1)) - 1;
        if ((remaining & 0x3FF) == 0) {
            typedef void (*HandleMethod)(void*);
            (*reinterpret_cast<HandleMethod**>(handle))[1](handle);
        }
    }

    return result;
}
}   // namespace f4m_140107750

// @f4 0x140109730
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:380
namespace f4m_140109740 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140109740 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140109740 {
    uint8_t pad00[0x18];
    StreamRequest_140109740* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_140109740** ppSlot;
    Entry_140109740* pEntry;
};

struct LightLock_140109740 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140109740 {
    LightLock_140109740* pLock;
    explicit AutoLightLock_140109740(LightLock_140109740& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140109740() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_140109740* BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
extern void BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_140109740* req);

namespace BSResource {

struct Streamer_140109740 {
    StreamRequest_140109740* aTable[0x4000];
    uint8_t padTable[0x80000];
    uint8_t kQueue[0x60400];
    LightLock_140109740 kLock;
    uint8_t padLock[0x94];
    StreamRequest_140109740* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_140109740** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140109740
bool Streamer_140109740::ConsumeToSchedule(StreamRequest_140109740** appDeadHead) {
    AutoLightLock_140109740 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_140109740* pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
        _mm_mfence();
        Entry_140109740* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3fff);
                uint32_t slot = 0x4000;
                uint32_t probes = 0x4000;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_140109740* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3fff;
                    --probes;
                } while (slot == 0x4000);
                bScheduled = true;
                StreamRequest_140109740** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_140109740

// @f4 0x14010a090
// SettingT<INIPrefSettingCollection>::InitCollection   setting.h:1137
namespace f4m_14010a0a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class Setting;

// Collection of settings read from a file.
template <class T>
class SettingCollection
{
public:
    SettingCollection() :
        handle(0)
    {
        fileName[0] = 0;
    }
    virtual ~SettingCollection();

    char fileName[0x104];  // 008
    void* handle;          // 110
};

// Singly linked list node holding a setting.
template <class T>
struct SettingListNode
{
    T* item;                    // 00
    SettingListNode<T>* next;   // 08
};

// Setting collection that keeps its settings in a linked list.
template <class T>
class SettingCollectionList : public SettingCollection<T>
{
public:
    SettingCollectionList()
    {
        settings.item = 0;
        settings.next = 0;
    }
    virtual ~SettingCollectionList();

    SettingListNode<T> settings;  // 118
};

// Collection of INI preference settings.
class INIPrefSettingCollection : public SettingCollectionList<Setting>
{
public:
    INIPrefSettingCollection() {}
    virtual ~INIPrefSettingCollection();

    static void* operator new(size_t size)
    {
        return GetMemoryManager().Allocate(size, 0, false);
    }
    static void operator delete(void* memory);
};

extern INIPrefSettingCollection* SettingT_pCollection;

// Creates the INI preference setting collection singleton if it does not exist yet.
void SettingT_InitCollection()
{
    if (!SettingT_pCollection) {
        SettingT_pCollection = new INIPrefSettingCollection();
    }
}
}   // namespace f4m_14010a0a0

// @f4 0x14010a8c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::LoadEntryFromQueue   bsresourceentrydb.h:653
namespace f4m_14010a8d0 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

class BSShaderData;

namespace BSMaterialDB {
struct DBTraits {
    typedef BSShaderData* DataType;
    struct ArgsType {
        bool IsEffectMaterial;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BSMaterialDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[131232];
    EntryBucketQueue<EntryType, 32> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x14010a8d0
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSMaterialDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_14010a8d0

// @f4 0x14010c200
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_14010c210 {
extern "C" {
extern char FUN_1436d4fc8;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall BGSBtoDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BGSBtoDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_14010c210 {
    volatile long v;
    explicit VolInt_14010c210(long x) : v(x) {}
};

struct Entry_14010c210 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_14010c210 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_14010c210 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_14010c210 {
    uint8_t pad00[0x80];
    VolInt_14010c210 kLock;
    uint32_t pad84;
    Entry_14010c210** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x14564];
    Queue_14010c210 aQueues[0x80];

    void ReleaseEntry(Entry_14010c210* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x14010c210
void EntryDBBase_14010c210::ReleaseEntry(Entry_14010c210* apEntry, uint32_t auiSlot) {
    VolInt_14010c210 desired((long)0x80000000);
    VolInt_14010c210 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BGSBtoDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt_14010c210 des2((long)0x70000000);
            VolInt_14010c210 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_14010c210** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_14010c210* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_14010c210*>(&FUN_1436d4fc8);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_14010c210 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BGSBtoDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (FUN_1438cce00 != 2) {
                MemoryManager_UpdateInitState(FUN_1438cc980, &FUN_1438cce00);
            }
            MemoryManager_Deallocate(FUN_1438cc980, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push(&aQueues[(auiSlot - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_14010c210

// @f4 0x14010c380
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_14010c390 {
// src: reasoned
struct MemoryManager;
// src: reasoned
struct DeferredQueue;
// src: reasoned
struct EntrySubObject {};

// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);

// src: RTTI
struct MemoryManager {
    // src: reasoned
    static MemoryManager* GetSingleton();
};

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: reasoned
MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// src: RTTI
struct BSTAtomicValue {
    volatile long raw;
};

// src: reasoned
struct CacheEntry {
    uint32_t hash;
    uint32_t entryHeader04;
    uint32_t entryHeader08;
    BSTAtomicValue state;
    uint64_t entryData10;
    uint64_t entryData18;
    EntrySubObject subObj;
};

// src: reasoned
extern "C" bool BGSBtrDB_DBTraits_IsReleasable(CacheEntry* entry, EntrySubObject* subObj);
// src: reasoned
extern "C" void BGSBtrDB_DBTraits_Destroy(EntrySubObject* subObj);
// src: reasoned
extern "C" void BSResource_EntryBase_dtor(CacheEntry* entry);
// src: reasoned
extern "C" void BSResource_EntryQueue_Push_2(DeferredQueue* queue, CacheEntry* entry);
// src: reasoned
extern "C" CacheEntry DAT_1436d4fc4;

// src: reasoned
struct DeferredQueue {
    uint64_t queueWords[3];
};

// src: reasoned
static long AtomicCompareExchange(BSTAtomicValue* target,
                                  long desiredVal,
                                  long expectedVal) {
    BSTAtomicValue desired = { desiredVal };
    BSTAtomicValue expected = { expectedVal };
    return _InterlockedCompareExchange(&target->raw, desired.raw, expected.raw);
}

// src: reasoned
static long AtomicExchange(BSTAtomicValue* target, long desiredVal) {
    BSTAtomicValue desired = { desiredVal };
    return _InterlockedExchange(&target->raw, desired.raw);
}

// BSResource::EntryDBBase::ReleaseEntry  // src: reasoned
struct HashCache {
    uint8_t headerData[0x80];
    BSTAtomicValue writeLock;
    uint32_t lockAlign;
    CacheEntry** table;
    uint32_t capacity;
    uint32_t tombstoneCount;
    uint32_t entryCount;
    uint8_t middleData[0x13600 - 0x9C];
    DeferredQueue deferredQueues[128];

    // src: reasoned
    void BSResource_EntryDBBase_ReleaseEntry(CacheEntry* entry, uint32_t shardHint);
};

// src: reasoned
void HashCache::BSResource_EntryDBBase_ReleaseEntry(CacheEntry* entry, uint32_t shardHint) {
    if (AtomicCompareExchange(&writeLock, static_cast<long>(0x80000000u), 0) == 0) {
        _mm_mfence();
        int status = 2;
        if (BGSBtrDB_DBTraits_IsReleasable(entry, &entry->subObj)) {
            if (AtomicCompareExchange(&entry->state, 0x70000000, 0x40000000) == 0x40000000) {
                uint32_t mask = capacity - 1;
                uint32_t cap = capacity;
                uint32_t slot = entry->hash & mask;
                status = 3;
                CacheEntry** slots = table;
                do {
                    CacheEntry* cur = slots[slot];
                    if (cur == entry) {
                        slots[slot] = &DAT_1436d4fc4;
                        ++tombstoneCount;
                        --entryCount;
                        status = 0;
                        break;
                    }
                    if (!cur) {
                        cap = 1;
                    } else {
                        slot = (slot * 5 + 1) & mask;
                    }
                } while (--cap != 0);
            }
        }
        _mm_mfence();
        AtomicExchange(&writeLock, 0);

        if (status == 0 || status == 3) {
            BGSBtrDB_DBTraits_Destroy(&entry->subObj);
            if (entry) {
                BSResource_EntryBase_dtor(entry);
                MemoryManager_Deallocate(MemoryManager::GetSingleton(), entry, false);
            }
            return;
        }
    }

    BSResource_EntryQueue_Push_2(&deferredQueues[(shardHint - 1) & 0x7Fu], entry);
}
}   // namespace f4m_14010c390

// @f4 0x14010c500
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_14010c510 {
// Value handed to an interlocked operation; the member is volatile like the game's atomic values.
struct AtomicValue {
    volatile uint32_t value;
    AtomicValue(uint32_t v) : value(v) {}
};

struct AtomicFlags {
    uint32_t value;

    uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
    {
        AtomicValue exchange(newValue);
        AtomicValue comparand(expected);
        return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
    }

    uint32_t Exchange(uint32_t newValue)
    {
        AtomicValue exchange(newValue);
        return _InterlockedExchange(reinterpret_cast<long*>(&value), exchange.value);
    }
};

struct ItemHandle {
    void* object;
};

struct Item {
    uint32_t hash;
    uint32_t unk04;
    uint32_t unk08;
    AtomicFlags state;
    uint64_t unk10;
    uint64_t unk18;
    ItemHandle handle;
};

struct ItemQueue {
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern Item DAT_1436d4fcc;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool aligned);
bool BGSBttDB_DBTraits_IsReleasable(Item* item, ItemHandle* handle);
void BGSBttDB_DBTraits_Destroy(ItemHandle* handle);
void BSResource_EntryBase_dtor(Item* item);
void BSResource_EntryQueue_Push_3(ItemQueue* queue, Item* item);

struct ItemManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    AtomicFlags lock;
    uint32_t unk84;
    Item** entries;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t count;

    // One pending-release queue per frame slot (128 of them, far into the object).
    ItemQueue* GetQueue(uint32_t index)
    {
        return reinterpret_cast<ItemQueue*>(reinterpret_cast<uint8_t*>(this) + 0x22600) + index;
    }

    void BSResource_EntryDBBase_ReleaseEntry_2(Item* item, uint32_t frame);
};

// Releases an item right away when the table lock is free and its state switches from 0x40000000 to 0x70000000:
// the item is removed from the open-addressed table (its slot becomes the tombstone) and freed.
// Otherwise the item goes to the pending queue of the frame slot.
void ItemManager::BSResource_EntryDBBase_ReleaseEntry_2(Item* item, uint32_t frame)
{
    if (lock.CompareExchange(0x80000000, 0) == 0) {
        _mm_mfence();
        int result = 2;
        if (BGSBttDB_DBTraits_IsReleasable(item, &item->handle) && item->state.CompareExchange(0x70000000, 0x40000000) == 0x40000000) {
            uint32_t mask = capacity - 1;
            uint32_t index = item->hash & mask;
            uint32_t remaining = capacity;
            result = 3;
            do {
                Item* entry = entries[index];
                if (entry == item) {
                    entries[index] = &DAT_1436d4fcc;
                    ++freeCount;
                    --count;
                    result = 0;
                    break;
                }
                if (entry == 0)
                    remaining = 1;
                else
                    index = (index * 5 + 1) & mask;
            } while (--remaining);
        }
        _mm_mfence();
        lock.Exchange(0);
        if (result == 0 || result == 3) {
            BGSBttDB_DBTraits_Destroy(&item->handle);
            if (item) {
                BSResource_EntryBase_dtor(item);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, item, false);
            }
            return;
        }
    }
    BSResource_EntryQueue_Push_3(GetQueue((frame - 1) & 0x7f), item);
}
}   // namespace f4m_14010c510

// @f4 0x14010c680
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:289
namespace f4m_14010c690 {
// addr: 0x14010c690
// src: PC_PDB_2019 0x14010c690
// src: public symbol name, PC_PDB_2019 0x14010c690

// BSFixedString
struct BSFixedString_14010c690
{
    const char* pData;

    ~BSFixedString_14010c690() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct EntryBase_14010c690;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_14010c690* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_14010c690
{
    EntryBase_14010c690* pHead;
    EntryBase_14010c690* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_4(EntryBase_14010c690* apEntry) throw();
};

// BSResource::EntryDB for materials
struct EntryDB_14010c690
{
    uint8_t pad00000[0x100700];
    EntryQueue_14010c690 queues[32];
    uint32_t uiQueueIndex;
};

extern EntryDB_14010c690* DAT_1458cf070;

// BSResource::RHandleType
struct RHandle_14010c690
{
    EntryBase_14010c690* pEntry;

    RHandle_14010c690(EntryBase_14010c690* apEntry) : pEntry(apEntry) {}

    ~RHandle_14010c690()
    {
        EntryBase_14010c690* pOld = pEntry;
        if (pOld)
        {
            EntryDB_14010c690* pDB = DAT_1458cf070;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 31;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
                ((EntryQueue_14010c690*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_4(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_14010c690
{
    uint64_t uiData;
    BSFixedString_14010c690 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_14010c690
{
    uint8_t pad00[0x38];
    EntryBase_14010c690* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_14010c690
{
    StreamRequest_14010c690* cells[0x4000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add(StreamRequest_14010c690* apObject) throw();
};

// resource streamer with 8192 request slots
struct Streamer_14010c690
{
    StreamRequest_14010c690* pTable[0x4000];
    StreamRequest_14010c690 objects[0x2000];
    PtrMultiProdCons_14010c690 freeList;
    PtrMultiProdCons_14010c690 queue;
    CArgs_14010c690 cargs[0x2000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest(StreamRequest_14010c690* apReq);
};

void Streamer_14010c690::BSResource_Streamer_ReleaseRequest(StreamRequest_14010c690* apReq)
{
    RHandle_14010c690 kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_14010c690();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add(apReq);
}
}   // namespace f4m_14010c690

// @f4 0x14010c730
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:298
namespace f4m_14010c740 {
class BSShaderData;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x20200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458cf070;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x20000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x20200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x14010c740
template <>
void BSResource::Streamer<BSResource::TargetHandle, 8192>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 8192>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 8192>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_14010c740

// @f4 0x14010c880
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14010c890 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14010c890

// @f4 0x14010c8e0
// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14010c8f0 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14010c8f0

// @f4 0x14010c940
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:204
namespace f4m_14010c950 {
struct TaggedRBNode_14010c950 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_14010c950* left;
    TaggedRBNode_14010c950* right;
    TaggedRBNode_14010c950** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_14010c950* GetParent() const {
        return reinterpret_cast<TaggedRBNode_14010c950*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_14010c950* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_14010c950** rootPtr, TaggedRBNode_14010c950*& x, TaggedRBNode_14010c950*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_14010c950** rootPtr, TaggedRBNode_14010c950*& x, TaggedRBNode_14010c950*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_14010c950(TaggedRBNode_14010c950* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_14010c950** rootPtr = node->rootPtr;
    TaggedRBNode_14010c950* x;
    TaggedRBNode_14010c950* xParent;
    TaggedRBNode_14010c950* y = node;
    TaggedRBNode_14010c950* cx;
    TaggedRBNode_14010c950* cp;

    TaggedRBNode_14010c950* left = node->left;
    TaggedRBNode_14010c950* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_14010c950* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_14010c950

// @f4 0x14010cae0
// BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::RemoveAll   bssimplelist.inl:19
namespace f4m_14010caf0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

inline void Free_14010caf0(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
}

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance> > ModList;

void BSSimpleList_dtor(ModList* apNode);   // ~BSSimpleList

// src: PC_PDB_2019 0x14010caf0 (BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::RemoveAll)
void BSSimpleList_RemoveAll(ModList* apList, void (*apDeallocateFn)(ModList*, void*), void* apArg)
{
    while (apList->m_pkNext) {
        ModList* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        if (apDeallocateFn) {
            apDeallocateFn(apList->m_pkNext, apArg);
        } else {
            ModList* pNode = apList->m_pkNext;
            if (pNode) {
                BSSimpleList_dtor(pNode);
                Free_14010caf0(pNode);
            }
        }
        apList->m_pkNext = pNext;
    }
    ImageSpaceModifierInstance* p = apList->m_item.m_pObject;
    if (p) {
        apList->m_item.m_pObject = 0;
        if (AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
}
}   // namespace f4m_14010caf0

// @f4 0x14010cbb0
// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14010cbc0 {
class TESActorBase;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14010cbc0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<TESActorBase*, uint16_t> > BSTArray<BSTTuple<TESActorBase*, uint16_t>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESActorBase*, uint16_t> >);
}   // namespace f4m_14010cbc0

// @f4 0x14010cc50
// BSTArray<BSTEventSink<CellAttachDetachEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14010cc60 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkCellAttachDetachEventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkCellAttachDetachEvent*));
    size -= count;
}
}   // namespace f4m_14010cc60

// @f4 0x14010ccb0
// BSTArray<BSTEventSink<LoadingStatusChanged::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14010ccc0 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
    size -= count;
}
}   // namespace f4m_14010ccc0

// @f4 0x14010cd10
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14010cd20 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_3(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESObjectCELLPtrArray::BSTArray_RemoveFast_3(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(TESObjectCELL*));
    size -= count;
}
}   // namespace f4m_14010cd20

// @f4 0x14010cd70
// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14010cd80 {
class TESActorBase;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESActorBase*, unsigned short> ActorEntry;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ActorEntry, BSTArrayHeapAllocator> ActorEntryArray;
typedef BSTArrayIterator<ActorEntry> ActorEntryIterator;

template<>
// src: PC_PDB_2019 0x14010cd80
ActorEntryIterator ActorEntryArray::RemoveFast(ActorEntryIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ActorEntry));
    --size;
    return ActorEntryIterator(*this, index);
}
}   // namespace f4m_14010cd80

// @f4 0x14010ce00
// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14010ce10 {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_4(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleTESActorBaseUshortArray::BSTArray_RemoveFast_4(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
    size -= count;
}
}   // namespace f4m_14010ce10

// @f4 0x14010cec0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:540
namespace f4m_14010ced0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14010ced0 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_14010ced0(const Entry_14010ced0* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_14010ced0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14010ced0* pNextDead;
    uint8_t pad20[0x18];
    Entry_14010ced0* pEntry;
};

struct LightLock_14010ced0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_14010ced0 {
    LightLock_14010ced0* pLock;
    explicit AutoLightLock_14010ced0(LightLock_14010ced0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14010ced0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_14010ced0* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_14010ced0* entry);
BSResource::StreamRequest_14010ced0* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_14010ced0* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_14010ced0* node);
void __fastcall BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_14010ced0* req);
BSResource::StreamRequest_14010ced0* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
void __fastcall BSResource_Streamer_TableInsert(void* streamer, BSResource::StreamRequest_14010ced0* req);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_14010ced0*& deadHead);
}

namespace BSResource {

struct Streamer_14010ced0 {
    uint8_t pad0[0xa0000];
    uint8_t kQueue[0x60400];
    LightLock_14010ced0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14010ced0* pCurrent;

    void RescheduleEntry(Entry_14010ced0* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14010ced0
void Streamer_14010ced0::RescheduleEntry(Entry_14010ced0* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_14010ced0* pDeadHead = 0;
    {
        AutoLightLock_14010ced0 guard(kLock);
        StreamRequest_14010ced0* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate(pReq);
                }
                BSTIntrusiveRBTree_Remove(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest(this, pReq);
            }
        } else {
            for (StreamRequest_14010ced0* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
                _mm_mfence();
                if (IsPending_14010ced0(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest(this, pQReq);
                    BSResource_Streamer_TableInsert(this, pQReq);
                    continue;
                }
                StreamRequest_14010ced0* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_14010ced0

// @f4 0x14010d0a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:540
namespace f4m_14010d0b0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14010d0b0 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_14010d0b0(const Entry_14010d0b0* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_14010d0b0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14010d0b0* pNextDead;
    uint8_t pad20[0x18];
    Entry_14010d0b0* pEntry;
};

struct LightLock_14010d0b0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_14010d0b0 {
    LightLock_14010d0b0* pLock;
    explicit AutoLightLock_14010d0b0(LightLock_14010d0b0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14010d0b0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_14010d0b0* __fastcall BSResource_Streamer_TableFind_2(void* streamer, const BSResource::Entry_14010d0b0* entry);
BSResource::StreamRequest_14010d0b0* __fastcall BSTIntrusiveRBTree_Iterate_2(BSResource::StreamRequest_14010d0b0* node);
void __fastcall BSTIntrusiveRBTree_Remove_2(BSResource::StreamRequest_14010d0b0* node);
void __fastcall BSResource_Streamer_ScheduleRequest_2(void* streamer, BSResource::StreamRequest_14010d0b0* req);
BSResource::StreamRequest_14010d0b0* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_2(void* queue);
void __fastcall BSResource_Streamer_TableInsert_2(void* streamer, BSResource::StreamRequest_14010d0b0* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_2(void* streamer, BSResource::StreamRequest_14010d0b0*& deadHead);
}

namespace BSResource {

struct Streamer_14010d0b0 {
    uint8_t pad0[0x14000];
    uint8_t kQueue[0xe400];
    LightLock_14010d0b0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14010d0b0* pCurrent;

    void RescheduleEntry(Entry_14010d0b0* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14010d0b0
void Streamer_14010d0b0::RescheduleEntry(Entry_14010d0b0* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_14010d0b0* pDeadHead = 0;
    {
        AutoLightLock_14010d0b0 guard(kLock);
        StreamRequest_14010d0b0* pReq = BSResource_Streamer_TableFind_2(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_2(pReq);
                }
                BSTIntrusiveRBTree_Remove_2(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_2(this, pReq);
            }
        } else {
            for (StreamRequest_14010d0b0* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_2(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_2(kQueue)) {
                _mm_mfence();
                if (IsPending_14010d0b0(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_2(this, pQReq);
                    BSResource_Streamer_TableInsert_2(this, pQReq);
                    continue;
                }
                StreamRequest_14010d0b0* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_2(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_14010d0b0

// @f4 0x14010d2c0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:325
namespace f4m_14010d2d0 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 BSResource_StreamerTraits_MaxKeyValue;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x100488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&BSResource_StreamerTraits_MaxKeyValue);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert(pRoot, apReq, pcurr);
}
}   // namespace f4m_14010d2d0

// @f4 0x14010d520
// BGSSaveLoadGame::SetLoadingSaveData   bgssaveloadgame.h:188
namespace f4m_14010d530 {
// The per-thread flags at .tls offset 0x8bc.  src: reasoned name
extern "C" __declspec(thread) unsigned int BGSSaveLoadGame_iThreadSpecificFlags;

// Sets or clears bit 3 and reports the previous state.
// src: reasoned name
bool BGSSaveLoadGame_SetLoadingSaveData(void* self, unsigned char a1)
{
    unsigned int flags = BGSSaveLoadGame_iThreadSpecificFlags;
    bool wasSet = ((flags >> 3) & 1) != 0;

    if (a1)
        BGSSaveLoadGame_iThreadSpecificFlags = flags | 8;
    else
        BGSSaveLoadGame_iThreadSpecificFlags = flags & 0xfffffff7;

    return wasSet;
}
}   // namespace f4m_14010d530

// @f4 0x14010d560
// bhkWorld::SetMaxPickTimeNormal   bhkworld.h:478
namespace f4m_14010d570 {
extern float bhkWorld_fMaxPickTime;

void bhkWorld_SetMaxPickTimeNormal(float value)
{
    bhkWorld_fMaxPickTime = value;
}
}   // namespace f4m_14010d570

// @f4 0x14010d570
// bhkWorld::SetMaxPickTimeVATS   bhkworld.h:483
namespace f4m_14010d580 {
extern float bhkWorld_fMaxPickTimeVATS;

void bhkWorld_SetMaxPickTimeVATS(float value)
{
    bhkWorld_fMaxPickTimeVATS = value;
}
}   // namespace f4m_14010d580

// @f4 0x14010d580
// bhkCharacterController::SetMinHurtfulMass   bhkcharactercontroller.h:893
namespace f4m_14010d590 {
extern float bhkCharacterController_fMinHurtfulMass;

void bhkCharacterController_SetMinHurtfulMass(float value)
{
    bhkCharacterController_fMinHurtfulMass = value;
}
}   // namespace f4m_14010d590

// @f4 0x14010d590
// bhkCharacterController::SetMoveLimitMass   bhkcharactercontroller.h:878
namespace f4m_14010d5a0 {
extern float bhkCharacterController_fMoveLimitMass;

void bhkCharacterController_SetMoveLimitMass(float value)
{
    bhkCharacterController_fMoveLimitMass = value;
}
}   // namespace f4m_14010d5a0

// @f4 0x14010d5a0
// bhkCharacterController::SetMultipleStepSpeed   bhkcharactercontroller.inl:46
namespace f4m_14010d5b0 {
extern float bhkCharacterController_fMultipleStepSpeedSquared;

void bhkCharacterController_SetMultipleStepSpeed(float value)
{
    bhkCharacterController_fMultipleStepSpeedSquared = value;
}
}   // namespace f4m_14010d5b0

// @f4 0x14010d5b0
// MainMenu::SetNewGameSelected   mainmenu.h:73
namespace f4m_14010d5c0 {
extern "C" char MainMenu_bNewGameSelected;

// src: reasoned - stores a byte into a global
void MainMenu_SetNewGameSelected(char value)
{
    MainMenu_bNewGameSelected = value;
}
}   // namespace f4m_14010d5c0

// @f4 0x14010d5c0
// TES::ParticleObjectCache::SetNext   tes.h:1131
namespace f4m_14010d5d0 {
struct SetterTarget {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* value;   // 0x10
};

void TES_ParticleObjectCache_SetNext(SetterTarget* self, void* value)
{
    self->value = value;
}
}   // namespace f4m_14010d5d0

// @f4 0x14010d5d0
// TESObjectCELL::SetNodeCulled   tesobjectcell.h:1328
namespace f4m_14010d5e0 {
// TESObjectCELL_SetNodeCulled: 27 bytes. Sets or clears one bit of a global bit field.

extern "C" unsigned int TESObjectCELL_iNodeCullFlags;

void TESObjectCELL_SetNodeCulled(unsigned int bit, bool value)
{
    unsigned int mask = 1u << bit;
    if (value)
        TESObjectCELL_iNodeCullFlags |= mask;
    else
        TESObjectCELL_iNodeCullFlags &= ~mask;
}
}   // namespace f4m_14010d5e0

// @f4 0x14010d5f0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:30
namespace f4m_14010d600 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSTIntrusiveRBTree_LeftRight_SetOtherSide(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_14010d600

// @f4 0x14010d600
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:38
namespace f4m_14010d610 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void BSTIntrusiveRBTree_RightLeft_SetOtherSide(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_14010d610

// @f4 0x14010d610
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::E   bsresourcestreamer.h:137
namespace f4m_14010d620 {
// An object with a 64-bit word at +0x28 whose lowest bit is kept apart from the rest.
struct TaggedWord_14010d620
{
	void* unk00;              // 00
	void* unk08;              // 08
	void* unk10;              // 10
	void* unk18;              // 18
	void* unk20;              // 20
	unsigned __int64 m_word;  // 28

	void StreamerTraits_RBTNodeAccess_SetParent(unsigned __int64 a_value);
};

// Keeps bit 0 of the word and merges a_value into it.
void TaggedWord_14010d620::StreamerTraits_RBTNodeAccess_SetParent(unsigned __int64 a_value)
{
	m_word &= 1;
	m_word |= a_value;
}
}   // namespace f4m_14010d620

// @f4 0x14010d620
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::E   bsresourcestreamer.h:55
namespace f4m_14010d630 {
extern "C" void StreamerTraits_StreamRequest_SetPriority(uint64_t* rcx, uint32_t edx)
{
    uint64_t* target = rcx;
    uint32_t low = edx;
    uint64_t high = static_cast<uint64_t>(low) << 32;

    *target = (*target & 0xFFFFFFFF) | high;
}
}   // namespace f4m_14010d630

// @f4 0x14010d640
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResourc   bsresourcestreamer.h:55
namespace f4m_14010d650 {
extern "C" void StreamerTraits_StreamRequest_SetPriority_2(uint64_t* rcx, uint32_t edx)
{
    uint64_t* target = rcx;
    uint32_t low = edx;
    uint64_t high = static_cast<uint64_t>(low) << 32;

    *target = (*target & 0xFFFFFFFF) | high;
}
}   // namespace f4m_14010d650

// @f4 0x14010d660
// bhkWorld::SetRecFunction   bhkworld.h:432
namespace f4m_14010d670 {
extern void* bhkWorld_pRecFunctionA[]; // a global table of pointers

// Reasoned: sets entry i of the global table.
void bhkWorld_SetRecFunction(int32_t index, void* value)
{
    bhkWorld_pRecFunctionA[index] = value;
}
}   // namespace f4m_14010d670

// @f4 0x14010d670
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::E   bsresourcestreamer.h:133
namespace f4m_14010d680 {
extern "C" void StreamerTraits_RBTNodeAccess_SetRed(void* rcx, uint8_t r8)
{
    uint64_t* target = (uint64_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target &= 0xfffffffffffffffe;
    }
    else
    {
        *target |= 1;
    }
}
}   // namespace f4m_14010d680

// @f4 0x14010d680
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::E   bsresourcestreamer.h:149
namespace f4m_14010d690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void StreamerTraits_RBTNodeAccess_SetRightChild(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_14010d690

// @f4 0x14010d690
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::E   bsresourcestreamer.h:153
namespace f4m_14010d6a0 {
struct SlotTarget {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* value;   // 0x20
};

void StreamerTraits_RBTNodeAccess_SetRootPtr(SlotTarget* self, void* value)
{
    self->value = value;
}
}   // namespace f4m_14010d6a0

// @f4 0x14010d6a0
// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14010d6b0 {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESActorBaseUshortArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14010d6b0

// @f4 0x14010d760
// BGSSaveLoadGame::SetThreadAllowChanges   bgssaveloadgame.h:179
namespace f4m_14010d770 {
extern "C" __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

bool BGSSaveLoadGame_SetThreadAllowChanges(void* unused, bool enable)
{
    uint8_t v = (uint8_t)BGSSaveLoadGame_iThreadSpecificFlags;
    bool wasClear = (v & 1) == 0;
    if (!enable)
        BGSSaveLoadGame_iThreadSpecificFlags |= 1u;
    else
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    return wasClear;
}
}   // namespace f4m_14010d770

// @f4 0x14010d7a0
// bhkNPCollisionObjectBase::SetTransChangeCallback   bhknpcollisionobject.h:78
namespace f4m_14010d7b0 {
extern void* bhkNPCollisionObjectBase_pTransChangeFunc;

void bhkNPCollisionObjectBase_SetTransChangeCallback(void* rcx)
{
    bhkNPCollisionObjectBase_pTransChangeFunc = rcx;
}
}   // namespace f4m_14010d7b0

// @f4 0x14010d7b0
// BSTaskThread::SetUpdateSleepEnabled   iomanager.h:108
namespace f4m_14010d7c0 {
// mov byte ptr [rip -> BSTaskThread_sDoUpdateSleep], cl. // src: reasoned name

extern "C" { extern unsigned char BSTaskThread_sDoUpdateSleep; }

void BSTaskThread_SetUpdateSleepEnabled(char v)
{
    BSTaskThread_sDoUpdateSleep = v;
}
}   // namespace f4m_14010d7c0

// @f4 0x14010d7c0
// BSRangeNode::SetVisibilityChangedCB   bsrangenode.h:67
namespace f4m_14010d7d0 {
extern void* BSRangeNode_pVisibilityChangedCB;

void BSRangeNode_SetVisibilityChangedCB(void* rcx)
{
    BSRangeNode_pVisibilityChangedCB = rcx;
}
}   // namespace f4m_14010d7d0

// @f4 0x14010d7d0
// NiAVObject::SetWorldBoundChange   niavobject.h:228
namespace f4m_14010d7e0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt108Mask40000000(uint64_t* fields, bool enabled) {
    if (enabled) {
        fields[33] |= 0x40000000;
    } else {
        fields[33] &= ~0x40000000;
    }
}
}   // namespace f4m_14010d7e0

// @f4 0x14010d7f0
// BSPortalGraphEntry::SetWorldID   bsportalgraph.h:157
namespace f4m_14010d800 {
struct Obj {
    char m_pad[0x140];
    int m_value;
};

void BSPortalGraphEntry_SetWorldID(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_14010d800

// @f4 0x14010d800
// BSPerformanceTimer::Start   bsperformancetimer.h:131
namespace f4m_14010d810 {
// Does nothing (an empty override or callback).
void BSPerformanceTimer_Start()
{
}
}   // namespace f4m_14010d810

// @f4 0x14010d810
// BSPerformanceTimer::Stop   bsperformancetimer.h:132
namespace f4m_14010d820 {
// Does nothing (an empty override or callback).
void BSPerformanceTimer_Stop()
{
}
}   // namespace f4m_14010d820

// @f4 0x14010d820
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB   bstlocklessqueue.h:215
namespace f4m_14010d830 {
// Does nothing (an empty override or callback).
void BSTLocklessQueue_PtrMultiProdCons_Sync()
{
}
}   // namespace f4m_14010d830

// @f4 0x14010d830
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:222
namespace f4m_14010d840 {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x4000];

    HashEntry* BSResource_Streamer_TableFind(uint64_t key);
};

HashEntry* HashTable2048::BSResource_Streamer_TableFind(uint64_t key) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x1004a0);
    uint32_t idx = static_cast<uint32_t>((key >> 4) & 0x3fff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x4000; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x100498)) {
            if (entry->key == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3fff;
    }
    return result;
}
}   // namespace f4m_14010d840

// @f4 0x14010d8b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:191
namespace f4m_14010d8c0 {
struct Entry14010d8c0 {
    char pad00[0x30];
    Entry14010d8c0** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x4000 entries (probe: index * 5 + 1).
struct EntryTable14010d8c0 {
    Entry14010d8c0* slots[0x4000];   // 00000
    char pad20000[0xe0498];
    Entry14010d8c0* removed;        // 100498 (tombstone)
    uint32_t count;                 // 1004A0

    void BSResource_Streamer_TableInsert(Entry14010d8c0* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable14010d8c0::BSResource_Streamer_TableInsert(Entry14010d8c0* entry)
{
    uint32_t index = static_cast<uint32_t>((entry->key >> 4) & 0x3fff);
    uint32_t found = 0x4000;
    uint32_t tries = 0x4000;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry14010d8c0* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x3fff;
        --tries;
    } while (found == 0x4000);
    Entry14010d8c0** slot = &slots[found];
    entry->slot = slot;
    *slot = entry;
    ++count;
}
}   // namespace f4m_14010d8c0

// @f4 0x14010d920
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:211
namespace f4m_14010d930 {
// BSResource_Streamer_TableRemove: detaches a_item from its pool slot: points the slot at the pool's current free
// list, clears the item's slot link and lowers the pool's in-use count.

struct PoolSlot
{
    void* next;
};

struct PooledItem
{
    unsigned char pad00[0x30];
    PoolSlot* slot;
};

struct ItemPool
{
    void BSResource_Streamer_TableRemove(PooledItem* a_item);

    unsigned char pad000000[0x100498];
    void* freeList;
    int inUse;
};

void ItemPool::BSResource_Streamer_TableRemove(PooledItem* a_item)
{
    PoolSlot* slot = a_item->slot;
    slot->next = freeList;
    a_item->slot = 0;
    --inUse;
}
}   // namespace f4m_14010d930

// @f4 0x14010d940
// Setting::UIntR   setting.h:179
namespace f4m_14010d950 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* Setting_UIntR(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14010d950

// @f4 0x14010d9c0
// BSTEventSource<CellAttachDetachEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14010d9d0 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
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

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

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
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_14010d9d0

// @f4 0x14010db60
// BSTEventSource<LoadingStatusChanged::Event>::UnregisterSink   bstevent.h:166
namespace f4m_14010db70 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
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

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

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
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_14010db70

// @f4 0x14010dd00
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:352
namespace f4m_14010dd10 {
struct Object;

struct Object
{
	char pad00[0x100490];
	unsigned __int64 u100490;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate(unsigned __int64);
void BSTIntrusiveRBTree_Remove(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u100490)
	{
	unsigned __int64 r0 = BSTIntrusiveRBTree_Iterate(auiArg1);
	apThis->u100490 = r0;
	}
	BSTIntrusiveRBTree_Remove(auiArg1);
}
}   // namespace f4m_14010dd10

// @f4 0x1429a7bd0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a7be0 {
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
}   // namespace f4m_1429a7be0

// @f4 0x1429a7c00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a7c10 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a7c10

// @f4 0x1429a7c10
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429a7c20 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429a7c20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429a7c20

// @f4 0x1429a7c60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a7c70 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429a7c70

// @f4 0x1429a7c70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a7c80 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a7c80

// @f4 0x1429a7c80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_1429a7c90 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a7c90

// @f4 0x1429a7c90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_1429a7ca0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429a7ca0

// @f4 0x1429a7ca0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429a7cb0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429a7cb0

// @f4 0x1429a7cb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a7cc0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429a7cc0

// @f4 0x1429a7cc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_1429a7cd0 {
extern uint8_t destroy_MaxKeyValue_7;
void* atexit_f(void*);

void* init_MaxKeyValue_7(void) {
    return atexit_f(&destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429a7cd0

// @f4 0x1429a7cd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_1429a7ce0 {
extern uint8_t destroy_MaxKeyValue_8;
void* atexit_f(void*);

void* init_MaxKeyValue_8(void) {
    return atexit_f(&destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429a7ce0

// @f4 0x1429a7ce0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a7cf0 {
extern uint8_t destroy_MaxKeyValue_9;
void* atexit_f(void*);

void* init_MaxKeyValue_9(void) {
    return atexit_f(&destroy_MaxKeyValue_9);
}
}   // namespace f4m_1429a7cf0

// @f4 0x1429a7cf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_1429a7d00 {
extern uint8_t destroy_MaxKeyValue_10;
void* atexit_f(void*);

void* init_MaxKeyValue_10(void) {
    return atexit_f(&destroy_MaxKeyValue_10);
}
}   // namespace f4m_1429a7d00

// @f4 0x1429a7d00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429a7d10 {
extern uint8_t destroy_MaxKeyValue_11;
void* atexit_f(void*);

void* init_MaxKeyValue_11(void) {
    return atexit_f(&destroy_MaxKeyValue_11);
}
}   // namespace f4m_1429a7d10

// @f4 0x1429a7d10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_1429a7d20 {
extern uint8_t destroy_MaxKeyValue_12;
void* atexit_f(void*);

void* init_MaxKeyValue_12(void) {
    return atexit_f(&destroy_MaxKeyValue_12);
}
}   // namespace f4m_1429a7d20

// @f4 0x1429a7d20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_1429a7d30 {
extern uint8_t destroy_MaxKeyValue_13;
void* atexit_f(void*);

void* init_MaxKeyValue_13(void) {
    return atexit_f(&destroy_MaxKeyValue_13);
}
}   // namespace f4m_1429a7d30

// @f4 0x1429a7d30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a7d40 {
extern uint8_t destroy_MaxKeyValue_14;
void* atexit_f(void*);

void* init_MaxKeyValue_14(void) {
    return atexit_f(&destroy_MaxKeyValue_14);
}
}   // namespace f4m_1429a7d40

// @f4 0x1429a7d40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a7d50 {
extern uint8_t destroy_MaxKeyValue_15;
void* atexit_f(void*);

void* init_MaxKeyValue_15(void) {
    return atexit_f(&destroy_MaxKeyValue_15);
}
}   // namespace f4m_1429a7d50

// @f4 0x1429a7d50
// `dynamic initializer for 'TES::bSelectivePurgeUnusedOnFastTravel''   tes.cpp:299
namespace f4m_1429a7d60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting TES_bSelectivePurgeUnusedOnFastTravel;   // INISetting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bSelectivePurgeUnusedOnFastTravel();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad" (the key of the setting at TES_bSelectivePurgeUnusedOnFastTravel)
void InitINISetting_bSelectivePurgeUnusedOnFastTravel_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&TES_bSelectivePurgeUnusedOnFastTravel);
    etMemContextS = uiSaved;
    atexit_f(destroy_bSelectivePurgeUnusedOnFastTravel);
}
}   // namespace f4m_1429a7d60

// @f4 0x1429a7db0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a7dc0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a7dc0

// @f4 0x1429a7dd0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a7de0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a7de0

// @f4 0x1429a7df0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a7e00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a7e00

// @f4 0x1429a7e00
// `anonymous namespace'::`dynamic initializer for 'LoadedQueuedRefArray''   tes.cpp:8170
namespace f4m_1429a7e10 {
extern unsigned char DAT_1458d0930[];
extern unsigned char DAT_1458d0940[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_LoadedQueuedRefArray();

void init_LoadedQueuedRefArray()
{
    BSTArrayHeapAllocator_ctor(DAT_1458d0930);
    BSTArrayBase_ctor(DAT_1458d0940);
    atexit_f(destroy_LoadedQueuedRefArray);
}
}   // namespace f4m_1429a7e10

// @f4 0x1429a7e30
// `anonymous namespace'::`dynamic initializer for 'PreloadedExtCellA''   tes.cpp:552
namespace f4m_1429a7e40 {
extern unsigned char DAT_1458d0908[];
extern unsigned char DAT_1458d0918[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_PreloadedExtCellA();

void init_PreloadedExtCellA()
{
    BSTArrayHeapAllocator_ctor(DAT_1458d0908);
    BSTArrayBase_ctor(DAT_1458d0918);
    atexit_f(destroy_PreloadedExtCellA);
}
}   // namespace f4m_1429a7e40

// @f4 0x1429a7e60
// `anonymous namespace'::`dynamic initializer for 'TransitionCellA''   tes.cpp:551
namespace f4m_1429a7e70 {
extern unsigned char DAT_1458d08f0[];
extern unsigned char DAT_1458d0900[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_TransitionCellA();

void init_TransitionCellA()
{
    BSTArrayHeapAllocator_ctor(DAT_1458d08f0);
    BSTArrayBase_ctor(DAT_1458d0900);
    atexit_f(destroy_TransitionCellA);
}
}   // namespace f4m_1429a7e70

// @f4 0x1429a7e90
// `dynamic initializer for 'bAddBipedWhenKeyframed''   tes.cpp:277
namespace f4m_1429a7ea0 {
// src: PC_PDB_2019 0x1429a7ea0: bAddBipedWhenKeyframed. One definition, two functions: its dynamic initializer 0x1429a7ea0 and its atexit
// destructor 0x142b55770.
SettingT<INISettingCollection> bAddBipedWhenKeyframed("bAddBipedWhenKeyframed:HAVOK", false);
}   // namespace f4m_1429a7ea0

// @f4 0x1429a7ef0
// `dynamic initializer for 'bAllowClearOldestBufferedExterior''   tes.cpp:358
namespace f4m_1429a7f00 {
// src: PC_PDB_2019 0x1429a7f00: bAllowClearOldestBufferedExterior. One definition, two functions: its dynamic initializer 0x1429a7f00 and its atexit
// destructor 0x142b557b0.
SettingT<INISettingCollection> bAllowClearOldestBufferedExterior("bAllowClearOldestBufferedExterior:General", true);
}   // namespace f4m_1429a7f00

// @f4 0x1429a7f50
// `dynamic initializer for 'bCheckPurgedTextureList''   tes.cpp:295
namespace f4m_1429a7f60 {
// src: PC_PDB_2019 0x1429a7f60: bCheckPurgedTextureList. One definition, two functions: its dynamic initializer 0x1429a7f60 and its atexit
// destructor 0x142b557f0.
SettingT<INISettingCollection> bCheckPurgedTextureList("bCheckPurgedTextureList:General", false);
}   // namespace f4m_1429a7f60

// @f4 0x1429a7fb0
// `dynamic initializer for 'bCommitTexturesOnMenuLoad''   tes.cpp:354
namespace f4m_1429a7fc0 {
// src: PC_PDB_2019 0x1429a7fc0: bCommitTexturesOnMenuLoad. One definition, two functions: its dynamic initializer 0x1429a7fc0 and its atexit
// destructor 0x142b55830.
SettingT<INISettingCollection> bCommitTexturesOnMenuLoad("bCommitTexturesOnMenuLoad:General", false);
}   // namespace f4m_1429a7fc0

// @f4 0x1429a8010
// `dynamic initializer for 'bMinimizeCachedExteriors''   tes.cpp:270
namespace f4m_1429a8020 {
// src: PC_PDB_2019 0x1429a8020: bMinimizeCachedExteriors. One definition, two functions: its dynamic initializer 0x1429a8020 and its atexit
// destructor 0x142b55870.
SettingT<INISettingCollection> bMinimizeCachedExteriors("bMinimizeCachedExteriors:General", false);
}   // namespace f4m_1429a8020

// @f4 0x1429a8070
// `dynamic initializer for 'bOnlyQueueCellsWhenRefsLoaded''   tes.cpp:359
namespace f4m_1429a8080 {
// src: PC_PDB_2019 0x1429a8080: bOnlyQueueCellsWhenRefsLoaded. One definition, two functions: its dynamic initializer 0x1429a8080 and its atexit
// destructor 0x142b558b0.
SettingT<INISettingCollection> bOnlyQueueCellsWhenRefsLoaded("bOnlyQueueCellsWhenRefsLoaded:General", false);
}   // namespace f4m_1429a8080

// @f4 0x1429a80d0
// `dynamic initializer for 'bPreemptivelyUnloadCells''   tes.cpp:248
namespace f4m_1429a80e0 {
// src: PC_PDB_2019 0x1429a80e0: bPreemptivelyUnloadCells. One definition, two functions: its dynamic initializer 0x1429a80e0 and its atexit
// destructor 0x142b558f0.
SettingT<INISettingCollection> bPreemptivelyUnloadCells("bPreemptivelyUnloadCells:General", false);
}   // namespace f4m_1429a80e0

// @f4 0x1429a8130
// `dynamic initializer for 'bQueueWarnings''   tes.cpp:296
namespace f4m_1429a8140 {
// src: PC_PDB_2019 0x1429a8140: bQueueWarnings. One definition, two functions: its dynamic initializer 0x1429a8140 and its atexit
// destructor 0x142b55930.
SettingT<INISettingCollection> bQueueWarnings("bQueueWarnings:General", false);
}   // namespace f4m_1429a8140

// @f4 0x1429a8190
// `dynamic initializer for 'bShowLoadingAreaMessage''   tes.cpp:271
namespace f4m_1429a81a0 {
// src: PC_PDB_2019 0x1429a81a0: bShowLoadingAreaMessage. One definition, two functions: its dynamic initializer 0x1429a81a0 and its atexit
// destructor 0x142b55970.
SettingT<INISettingCollection> bShowLoadingAreaMessage("bShowLoadingAreaMessage:General", false);
}   // namespace f4m_1429a81a0

// @f4 0x1429a81f0
// `dynamic initializer for 'bTrackFileLoading''   tes.cpp:328
namespace f4m_1429a8200 {
// src: PC_PDB_2019 0x1429a8200: bTrackFileLoading. One definition, two functions: its dynamic initializer 0x1429a8200 and its atexit
// destructor 0x142b559b0.
SettingT<INISettingCollection> bTrackFileLoading("bTrackFileLoading:Archive", false);
}   // namespace f4m_1429a8200

// @f4 0x1429a8250
// `dynamic initializer for 'bUseMenuLoadCellPreload''   tes.cpp:355
namespace f4m_1429a8260 {
// src: PC_PDB_2019 0x1429a8260: bUseMenuLoadCellPreload. One definition, two functions: its dynamic initializer 0x1429a8260 and its atexit
// destructor 0x142b559f0.
SettingT<INISettingCollection> bUseMenuLoadCellPreload("bUseMenuLoadCellPreload:General", true);
}   // namespace f4m_1429a8260

// @f4 0x1429a82b0
// `dynamic initializer for 'bUseMenuLoadThreadPrefs''   tes.cpp:353
namespace f4m_1429a82c0 {
// src: PC_PDB_2019 0x1429a82c0: bUseMenuLoadThreadPrefs. One definition, two functions: its dynamic initializer 0x1429a82c0 and its atexit
// destructor 0x142b55a30.
SettingT<INISettingCollection> bUseMenuLoadThreadPrefs("bUseMenuLoadThreadPrefs:General", true);
}   // namespace f4m_1429a82c0

// @f4 0x1429a8310
// `dynamic initializer for 'bUseMultiThreadedTrees''   tes.cpp:298
namespace f4m_1429a8320 {
// src: PC_PDB_2019 0x1429a8320: bUseMultiThreadedTrees. One definition, two functions: its dynamic initializer 0x1429a8320 and its atexit
// destructor 0x142b55a70.
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
}   // namespace f4m_1429a8320

// @f4 0x1429a8370
// `dynamic initializer for 'bWriteTACOutputToFile''   tes.cpp:330
namespace f4m_1429a8380 {
// src: PC_PDB_2019 0x1429a8380: bWriteTACOutputToFile. One definition, two functions: its dynamic initializer 0x1429a8380 and its atexit
// destructor 0x142b55ab0.
SettingT<INISettingCollection> bWriteTACOutputToFile("bWriteTACOutputToFile:Debug", false);
}   // namespace f4m_1429a8380

// @f4 0x1429a83d0
// `dynamic initializer for 'fAlphReduce''   tes.cpp:275
namespace f4m_1429a83e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fAlphReduce_f;
void DestroyINISetting_fAlphaReduce_Weather();
int atexit_f(void (*apFunc)());

// src: STRING "fAlphaReduce:Weather"
void InitINISetting_fAlphaReduce_Weather()
{
    INISettingCollection::Register(&fAlphReduce_f, 1.0f);
    atexit_f(DestroyINISetting_fAlphaReduce_Weather);
}
}   // namespace f4m_1429a83e0

// @f4 0x1429a8440
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a8450 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a8450

// @f4 0x1429a8460
// `dynamic initializer for 'fCharacterControllerMultipleStepSpeed''   tes.cpp:301
namespace f4m_1429a8470 {
// src: PC_PDB_2019 0x1429a8470: fCharacterControllerMultipleStepSpeed. One definition, two functions: its dynamic initializer 0x1429a8470 and its atexit
// destructor 0x142b55b30.
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);
}   // namespace f4m_1429a8470

// @f4 0x1429a84d0
// `dynamic initializer for 'fDebrisMaxVelocity''   tes.cpp:284
namespace f4m_1429a84e0 {
// src: PC_PDB_2019 0x1429a84e0: fDebrisMaxVelocity. One definition, two functions: its dynamic initializer 0x1429a84e0 and its atexit
// destructor 0x142b55b70.
SettingT<GameSettingCollection> fDebrisMaxVelocity("fDebrisMaxVelocity", 25.0f);
}   // namespace f4m_1429a84e0

// @f4 0x1429a8540
// `dynamic initializer for 'fDebrisMinExtent''   tes.cpp:283
namespace f4m_1429a8550 {
// src: PC_PDB_2019 0x1429a8550: fDebrisMinExtent. One definition, two functions: its dynamic initializer 0x1429a8550 and its atexit
// destructor 0x142b55bb0.
SettingT<GameSettingCollection> fDebrisMinExtent("fDebrisMinExtent", 2.0f);
}   // namespace f4m_1429a8550

// @f4 0x1429a85b0
// `dynamic initializer for 'fDistanceMultiplier''   tes.cpp:285
namespace f4m_1429a85c0 {
// src: PC_PDB_2019 0x1429a85c0: fDistanceMultiplier. One definition, two functions: its dynamic initializer 0x1429a85c0 and its atexit
// destructor 0x142b55bf0.
SettingT<INISettingCollection> fDistanceMultiplier("fDistanceMultiplier:LOD", 1.0f);
}   // namespace f4m_1429a85c0

// @f4 0x1429a8620
// `dynamic initializer for 'fFadeInThreshold''   tes.cpp:288
namespace f4m_1429a8630 {
// src: PC_PDB_2019 0x1429a8630: fFadeInThreshold. One definition, two functions: its dynamic initializer 0x1429a8630 and its atexit
// destructor 0x142b55c30.
SettingT<INISettingCollection> fFadeInThreshold("fFadeInThreshold:LOD", 0.7f);
}   // namespace f4m_1429a8630

// @f4 0x1429a8690
// `dynamic initializer for 'fFadeInTime''   tes.cpp:289
namespace f4m_1429a86a0 {
// src: PC_PDB_2019 0x1429a86a0: fFadeInTime. One definition, two functions: its dynamic initializer 0x1429a86a0 and its atexit
// destructor 0x142b55c70.
SettingT<INISettingCollection> fFadeInTime("fFadeInTime:LOD", 1.2f);
}   // namespace f4m_1429a86a0

// @f4 0x1429a8700
// `dynamic initializer for 'fFadeOutThreshold''   tes.cpp:287
namespace f4m_1429a8710 {
// src: PC_PDB_2019 0x1429a8710: fFadeOutThreshold. One definition, two functions: its dynamic initializer 0x1429a8710 and its atexit
// destructor 0x142b55cb0.
SettingT<INISettingCollection> fFadeOutThreshold("fFadeOutThreshold:LOD", 0.3f);
}   // namespace f4m_1429a8710

// @f4 0x1429a8770
// `dynamic initializer for 'fFadeOutTime''   tes.cpp:290
namespace f4m_1429a8780 {
// src: PC_PDB_2019 0x1429a8780: fFadeOutTime. One definition, two functions: its dynamic initializer 0x1429a8780 and its atexit
// destructor 0x142b55cf0.
SettingT<INISettingCollection> fFadeOutTime("fFadeOutTime:LOD", 2.0f);
}   // namespace f4m_1429a8780

// @f4 0x1429a87e0
// `dynamic initializer for 'fFadeToBlackFadeSeconds''   tes.cpp:292
namespace f4m_1429a87f0 {
// src: PC_PDB_2019 0x1429a87f0: fFadeToBlackFadeSeconds. One definition, two functions: its dynamic initializer 0x1429a87f0 and its atexit
// destructor 0x142b55d30.
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
}   // namespace f4m_1429a87f0

// @f4 0x1429a8850
// `dynamic initializer for 'fGetMaterialPickHeightOffset''   tes.cpp:303
namespace f4m_1429a8860 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_3();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection_3;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_3();
    SettingT_pCollection_3->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fGetMaterialPickHeightOffset_f;
void SettingDestructor_fGetMaterialPickHeightOffset();
int atexit_f(void (*apFunc)());

// src: STRING "fGetMaterialPickHeightOffset"
void InitGameSetting_fGetMaterialPickHeightOffset()
{
    GameSettingCollection::Register(&fGetMaterialPickHeightOffset_f, 64.0f);
    atexit_f(SettingDestructor_fGetMaterialPickHeightOffset);
}
}   // namespace f4m_1429a8860

// @f4 0x1429a88c0
// `dynamic initializer for 'fHavokMoveLimitMass''   tes.cpp:276
namespace f4m_1429a88d0 {
// src: PC_PDB_2019 0x1429a88d0: fHavokMoveLimitMass. One definition, two functions: its dynamic initializer 0x1429a88d0 and its atexit
// destructor 0x142b55db0.
SettingT<INISettingCollection> fHavokMoveLimitMass("fMoveLimitMass:HAVOK", 95.0f);
}   // namespace f4m_1429a88d0

// @f4 0x1429a8930
// `dynamic initializer for 'fLODFadeOutMultActors''   tes.cpp:340
namespace f4m_1429a8940 {
// src: PC_PDB_2019 0x1429a8940: fLODFadeOutMultActors. One definition, two functions: its dynamic initializer 0x1429a8940 and its atexit
// destructor 0x142b55df0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 6.0f);
}   // namespace f4m_1429a8940

// @f4 0x1429a89a0
// `dynamic initializer for 'fLODFadeOutMultItems''   tes.cpp:341
namespace f4m_1429a89b0 {
// src: PC_PDB_2019 0x1429a89b0: fLODFadeOutMultItems. One definition, two functions: its dynamic initializer 0x1429a89b0 and its atexit
// destructor 0x142b55e30.
SettingT<INIPrefSettingCollection> fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.5f);
}   // namespace f4m_1429a89b0

// @f4 0x1429a8a10
// `dynamic initializer for 'fLODFadeOutMultObjects''   tes.cpp:342
namespace f4m_1429a8a20 {
// src: PC_PDB_2019 0x1429a8a20: fLODFadeOutMultObjects. One definition, two functions: its dynamic initializer 0x1429a8a20 and its atexit
// destructor 0x142b55e70.
SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 4.5f);
}   // namespace f4m_1429a8a20

// @f4 0x1429a8a80
// `dynamic initializer for 'fLODFadeOutMultSkyCell''   tes.cpp:343
namespace f4m_1429a8a90 {
// src: PC_PDB_2019 0x1429a8a90: fLODFadeOutMultSkyCell. One definition, two functions: its dynamic initializer 0x1429a8a90 and its atexit
// destructor 0x142b55eb0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell("fLODFadeOutMultSkyCell:LOD", 1.0f);
}   // namespace f4m_1429a8a90

// @f4 0x1429a8af0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a8b00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a8b00

// @f4 0x1429a8b10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429a8b20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429a8b20

// @f4 0x1429a8b30
// `dynamic initializer for 'fMaxPickTime''   tes.cpp:278
namespace f4m_1429a8b40 {
// src: PC_PDB_2019 0x1429a8b40: fMaxPickTime. One definition, two functions: its dynamic initializer 0x1429a8b40 and its atexit
// destructor 0x142b55ef0.
SettingT<INISettingCollection> fMaxPickTime("fMaxPickTime:HAVOK", 0.003f);
}   // namespace f4m_1429a8b40

// @f4 0x1429a8ba0
// `dynamic initializer for 'fMaxPickTimeDebug''   tes.cpp:280
namespace f4m_1429a8bb0 {
// src: PC_PDB_2019 0x1429a8bb0: fMaxPickTimeDebug. One definition, two functions: its dynamic initializer 0x1429a8bb0 and its atexit
// destructor 0x142b55f30.
SettingT<INISettingCollection> fMaxPickTimeDebug("fMaxPickTimeDebug:HAVOK", 0.06f);
}   // namespace f4m_1429a8bb0

// @f4 0x1429a8c10
// `dynamic initializer for 'fMaxPickTimeDebugVATS''   tes.cpp:281
namespace f4m_1429a8c20 {
// src: PC_PDB_2019 0x1429a8c20: fMaxPickTimeDebugVATS. One definition, two functions: its dynamic initializer 0x1429a8c20 and its atexit
// destructor 0x142b55f70.
SettingT<INISettingCollection> fMaxPickTimeDebugVATS("fMaxPickTimeDebugVATS:HAVOK", 0.6f);
}   // namespace f4m_1429a8c20

// @f4 0x1429a8c80
// `dynamic initializer for 'fMaxPickTimeVATS''   tes.cpp:279
namespace f4m_1429a8c90 {
// src: PC_PDB_2019 0x1429a8c90: fMaxPickTimeVATS. One definition, two functions: its dynamic initializer 0x1429a8c90 and its atexit
// destructor 0x142b55fb0.
SettingT<INISettingCollection> fMaxPickTimeVATS("fMaxPickTimeVATS:HAVOK", 0.03f);
}   // namespace f4m_1429a8c90

// @f4 0x1429a8cf0
// `dynamic initializer for 'fMinSecondsForLoadFadeIn''   tes.cpp:293
namespace f4m_1429a8d00 {
// src: PC_PDB_2019 0x1429a8d00: fMinSecondsForLoadFadeIn. One definition, two functions: its dynamic initializer 0x1429a8d00 and its atexit
// destructor 0x142b55ff0.
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
}   // namespace f4m_1429a8d00

// @f4 0x1429a8d60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a8d70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a8d70

// @f4 0x1429a8d80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a8d90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a8d90

// @f4 0x1429a8da0
// `dynamic initializer for 'iEntityBatchRemoveRate''   tes.cpp:282
namespace f4m_1429a8db0 {
// src: PC_PDB_2019 0x1429a8db0: iEntityBatchRemoveRate. One definition, two functions: its dynamic initializer 0x1429a8db0 and its atexit
// destructor 0x142b56030.
SettingT<INISettingCollection> iEntityBatchRemoveRate("iEntityBatchRemoveRate:HAVOK", 100);
}   // namespace f4m_1429a8db0

// @f4 0x1429a8e00
// `dynamic initializer for 'iExteriorBufferSize''   tes.cpp:250
namespace f4m_1429a8e10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_pCollection_2;
extern __declspec(thread) int etMemContextS;
extern int DAT_1436d4888;
extern int DAT_1436d9b50;
extern unsigned char iExteriorBufferSize_f[];
void SettingT_InitCollection_2();
void atexit_f(void (*)());
void destroy_iExteriorBufferSize();

void init_iExteriorBufferSize()
{
    DAT_1436d4888 = ((DAT_1436d9b50 + 4) * DAT_1436d9b50) + 2;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->vf1(iExteriorBufferSize_f);
    etMemContextS = value;
    atexit_f(destroy_iExteriorBufferSize);
}
}   // namespace f4m_1429a8e10

// @f4 0x1429a8e80
// `dynamic initializer for 'iInteriorBufferSize''   tes.cpp:249
namespace f4m_1429a8e90 {
// src: PC_PDB_2019 0x1429a8e90: iInteriorBufferSize. One definition, two functions: its dynamic initializer 0x1429a8e90 and its atexit
// destructor 0x142b560b0.
SettingT<INISettingCollection> iInteriorBufferSize("uInterior Cell Buffer:General", 3u);
}   // namespace f4m_1429a8e90

// @f4 0x1429a8ee0
// `dynamic initializer for 'iLargeIntRefCount''   tes.cpp:415
namespace f4m_1429a8ef0 {
// src: PC_PDB_2019 0x1429a8ef0: iLargeIntRefCount. One definition, two functions: its dynamic initializer 0x1429a8ef0 and its atexit
// destructor 0x142b560f0.
SettingT<INISettingCollection> iLargeIntRefCount("iLargeIntRefCount:General", 1000);
}   // namespace f4m_1429a8ef0

// @f4 0x1429a8f40
// `dynamic initializer for 'iNumHWThreads''   tes.cpp:260
namespace f4m_1429a8f50 {
// src: PC_PDB_2019 0x1429a8f50: iNumHWThreads. One definition, two functions: its dynamic initializer 0x1429a8f50 and its atexit
// destructor 0x142b56130.
SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
}   // namespace f4m_1429a8f50

// @f4 0x1429a8fa0
// `dynamic initializer for 'sBumpFadeColor''   tes.cpp:274
namespace f4m_1429a8fb0 {
// src: PC_PDB_2019 0x1429a8fb0: sBumpFadeColor. One definition, two functions: its dynamic initializer 0x1429a8fb0 and its atexit
// destructor 0x142b56180.
SettingT<INISettingCollection> sBumpFadeColor("sBumpFadeColor:Weather", "255,255,255,255");
}   // namespace f4m_1429a8fb0

// @f4 0x1429a9000
// `dynamic initializer for 'sEnvReduceColor''   tes.cpp:272
namespace f4m_1429a9010 {
// src: PC_PDB_2019 0x1429a9010: sEnvReduceColor. One definition, two functions: its dynamic initializer 0x1429a9010 and its atexit
// destructor 0x142b561c0.
SettingT<INISettingCollection> sEnvReduceColor("sEnvReduceColor:Weather", "255,255,255,255");
}   // namespace f4m_1429a9010

// @f4 0x1429a9060
// `dynamic initializer for 'sFailureMessage''   tes.cpp:308
namespace f4m_1429a9070 {
// src: PC_PDB_2019 0x1429a9070: sFailureMessage. One definition, two functions: its dynamic initializer 0x1429a9070 and its atexit
// destructor 0x142b56200.
SettingT<INISettingCollection> sFailureMessage("sFailureMessage:LANGUAGE", "Something is broken");
}   // namespace f4m_1429a9070

// @f4 0x1429a90c0
// `dynamic initializer for 'sLanguage''   tes.cpp:306
namespace f4m_1429a90d0 {
// src: PC_PDB_2019 0x1429a90d0: sLanguage. One definition, two functions: its dynamic initializer 0x1429a90d0 and its atexit
// destructor 0x142b56240.
SettingT<INISettingCollection> sLanguage("sLanguage:General", "en");
}   // namespace f4m_1429a90d0

// @f4 0x1429a9120
// `dynamic initializer for 'sLerpCloseColor''   tes.cpp:273
namespace f4m_1429a9130 {
// src: PC_PDB_2019 0x1429a9130: sLerpCloseColor. One definition, two functions: its dynamic initializer 0x1429a9130 and its atexit
// destructor 0x142b56280.
SettingT<INISettingCollection> sLerpCloseColor("sLerpCloseColor:Weather", "255,255,255,255");
}   // namespace f4m_1429a9130

// @f4 0x1429a9180
// `dynamic initializer for 'sSysUtil_AutoSaveWarning''   tes.cpp:312
namespace f4m_1429a9190 {
// src: PC_PDB_2019 0x1429a9190: sSysUtil_AutoSaveWarning. One definition, two functions: its dynamic initializer 0x1429a9190 and its atexit
// destructor 0x142b562c0.
SettingT<INISettingCollection> sSysUtil_AutoSaveWarning("sSysUtil_AutoSaveWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9190

// @f4 0x1429a91e0
// `dynamic initializer for 'sSysUtil_AwardsConfiguring''   tes.cpp:323
namespace f4m_1429a91f0 {
// src: PC_PDB_2019 0x1429a91f0: sSysUtil_AwardsConfiguring. One definition, two functions: its dynamic initializer 0x1429a91f0 and its atexit
// destructor 0x142b56300.
SettingT<INISettingCollection> sSysUtil_AwardsConfiguring("sSysUtil_AwardsConfiguring:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a91f0

// @f4 0x1429a9240
// `dynamic initializer for 'sSysUtil_AwardsInstalling''   tes.cpp:321
namespace f4m_1429a9250 {
// src: PC_PDB_2019 0x1429a9250: sSysUtil_AwardsInstalling. One definition, two functions: its dynamic initializer 0x1429a9250 and its atexit
// destructor 0x142b56340.
SettingT<INISettingCollection> sSysUtil_AwardsInstalling("sSysUtil_AwardsInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9250

// @f4 0x1429a92a0
// `dynamic initializer for 'sSysUtil_AwardsLoading''   tes.cpp:320
namespace f4m_1429a92b0 {
// src: PC_PDB_2019 0x1429a92b0: sSysUtil_AwardsLoading. One definition, two functions: its dynamic initializer 0x1429a92b0 and its atexit
// destructor 0x142b56380.
SettingT<INISettingCollection> sSysUtil_AwardsLoading("sSysUtil_AwardsLoading:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a92b0

// @f4 0x1429a9300
// `dynamic initializer for 'sSysUtil_AwardsReinstalling''   tes.cpp:322
namespace f4m_1429a9310 {
// src: PC_PDB_2019 0x1429a9310: sSysUtil_AwardsReinstalling. One definition, two functions: its dynamic initializer 0x1429a9310 and its atexit
// destructor 0x142b563c0.
SettingT<INISettingCollection> sSysUtil_AwardsReinstalling("sSysUtil_AwardsReinstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9310

// @f4 0x1429a9360
// `dynamic initializer for 'sSysUtil_AwardsUpdating''   tes.cpp:324
namespace f4m_1429a9370 {
// src: PC_PDB_2019 0x1429a9370: sSysUtil_AwardsUpdating. One definition, two functions: its dynamic initializer 0x1429a9370 and its atexit
// destructor 0x142b56400.
SettingT<INISettingCollection> sSysUtil_AwardsUpdating("sSysUtil_AwardsUpdating:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9370

// @f4 0x1429a93c0
// `dynamic initializer for 'sSysUtil_DirtyDisc''   tes.cpp:319
namespace f4m_1429a93d0 {
// src: PC_PDB_2019 0x1429a93d0: sSysUtil_DirtyDisc. One definition, two functions: its dynamic initializer 0x1429a93d0 and its atexit
// destructor 0x142b56440.
SettingT<INISettingCollection> sSysUtil_DirtyDisc("sSysUtil_DirtyDisc:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a93d0

// @f4 0x1429a9420
// `dynamic initializer for 'sSysUtil_DiscEject''   tes.cpp:318
namespace f4m_1429a9430 {
// src: PC_PDB_2019 0x1429a9430: sSysUtil_DiscEject. One definition, two functions: its dynamic initializer 0x1429a9430 and its atexit
// destructor 0x142b56480.
SettingT<INISettingCollection> sSysUtil_DiscEject("sSysUtil_DiscEject:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9430

// @f4 0x1429a9480
// `dynamic initializer for 'sSysUtil_GameContentInstalling''   tes.cpp:326
namespace f4m_1429a9490 {
// src: PC_PDB_2019 0x1429a9490: sSysUtil_GameContentInstalling. One definition, two functions: its dynamic initializer 0x1429a9490 and its atexit
// destructor 0x142b564c0.
SettingT<INISettingCollection> sSysUtil_GameContentInstalling("sSysUtil_GameContentInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9490

// @f4 0x1429a94e0
// `dynamic initializer for 'sSysUtil_GameDataCorrupt''   tes.cpp:314
namespace f4m_1429a94f0 {
// src: PC_PDB_2019 0x1429a94f0: sSysUtil_GameDataCorrupt. One definition, two functions: its dynamic initializer 0x1429a94f0 and its atexit
// destructor 0x142b56500.
SettingT<INISettingCollection> sSysUtil_GameDataCorrupt("sSysUtil_GameDataCorrupt:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a94f0

// @f4 0x1429a9540
// `dynamic initializer for 'sSysUtil_GameDataInsufficientSpace''   tes.cpp:313
namespace f4m_1429a9550 {
// src: PC_PDB_2019 0x1429a9550: sSysUtil_GameDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a9550 and its atexit
// destructor 0x142b56540.
SettingT<INISettingCollection> sSysUtil_GameDataInsufficientSpace("sSysUtil_GameDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9550

// @f4 0x1429a95a0
// `dynamic initializer for 'sSysUtil_NPDRMInstalling''   tes.cpp:325
namespace f4m_1429a95b0 {
// src: PC_PDB_2019 0x1429a95b0: sSysUtil_NPDRMInstalling. One definition, two functions: its dynamic initializer 0x1429a95b0 and its atexit
// destructor 0x142b56580.
SettingT<INISettingCollection> sSysUtil_NPDRMInstalling("sSysUtil_NPDRMInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a95b0

// @f4 0x1429a9600
// `dynamic initializer for 'sSysUtil_Retry''   tes.cpp:311
namespace f4m_1429a9610 {
// src: PC_PDB_2019 0x1429a9610: sSysUtil_Retry. One definition, two functions: its dynamic initializer 0x1429a9610 and its atexit
// destructor 0x142b565c0.
SettingT<INISettingCollection> sSysUtil_Retry("sSysUtil_Retry:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9610

// @f4 0x1429a9660
// `dynamic initializer for 'sSysUtil_SaveDataCreateNew''   tes.cpp:315
namespace f4m_1429a9670 {
// src: PC_PDB_2019 0x1429a9670: sSysUtil_SaveDataCreateNew. One definition, two functions: its dynamic initializer 0x1429a9670 and its atexit
// destructor 0x142b56600.
SettingT<INISettingCollection> sSysUtil_SaveDataCreateNew("sSysUtil_SaveDataCreateNew:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9670

// @f4 0x1429a96c0
// `dynamic initializer for 'sSysUtil_SaveDataInsufficientSpace''   tes.cpp:316
namespace f4m_1429a96d0 {
// src: PC_PDB_2019 0x1429a96d0: sSysUtil_SaveDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a96d0 and its atexit
// destructor 0x142b56640.
SettingT<INISettingCollection> sSysUtil_SaveDataInsufficientSpace("sSysUtil_SaveDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a96d0

// @f4 0x1429a9720
// `dynamic initializer for 'sSysUtil_SaveDataOwnershipWarning''   tes.cpp:317
namespace f4m_1429a9730 {
// src: PC_PDB_2019 0x1429a9730: sSysUtil_SaveDataOwnershipWarning. One definition, two functions: its dynamic initializer 0x1429a9730 and its atexit
// destructor 0x142b56680.
SettingT<INISettingCollection> sSysUtil_SaveDataOwnershipWarning("sSysUtil_SaveDataOwnershipWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9730

// @f4 0x1429a9780
// `dynamic initializer for 'uiCellFrameCaptureMinTime''   tes.cpp:333
namespace f4m_1429a9790 {
// src: PC_PDB_2019 0x1429a9790: uiCellFrameCaptureMinTime. One definition, two functions: its dynamic initializer 0x1429a9790 and its atexit
// destructor 0x142b567b0.
SettingT<INISettingCollection> uiCellFrameCaptureMinTime("uiCellFrameCaptureMinTime:General", 25000u);
}   // namespace f4m_1429a9790

// @f4 0x1429a97e0
// `dynamic initializer for 'uiWaitCellReadyTime''   tes.cpp:334
namespace f4m_1429a97f0 {
// src: PC_PDB_2019 0x1429a97f0: uiWaitCellReadyTime. One definition, two functions: its dynamic initializer 0x1429a97f0 and its atexit
// destructor 0x142b567f0.
SettingT<INISettingCollection> uiWaitCellReadyTime("uiWaitCellReadyTime:General", 5000u);
}   // namespace f4m_1429a97f0

// @f4 0x142b55760
// `dynamic atexit destructor for 'bAddBipedWhenKeyframed''
namespace f4m_142b55770 {
// src: PC_PDB_2019 0x1429a7ea0: bAddBipedWhenKeyframed. One definition, two functions: its dynamic initializer 0x1429a7ea0 and its atexit
// destructor 0x142b55770.
SettingT<INISettingCollection> bAddBipedWhenKeyframed("bAddBipedWhenKeyframed:HAVOK", false);
}   // namespace f4m_142b55770

// @f4 0x142b557a0
// `dynamic atexit destructor for 'bAllowClearOldestBufferedExterior''
namespace f4m_142b557b0 {
// src: PC_PDB_2019 0x1429a7f00: bAllowClearOldestBufferedExterior. One definition, two functions: its dynamic initializer 0x1429a7f00 and its atexit
// destructor 0x142b557b0.
SettingT<INISettingCollection> bAllowClearOldestBufferedExterior("bAllowClearOldestBufferedExterior:General", true);
}   // namespace f4m_142b557b0

// @f4 0x142b557e0
// `dynamic atexit destructor for 'bCheckPurgedTextureList''
namespace f4m_142b557f0 {
// src: PC_PDB_2019 0x1429a7f60: bCheckPurgedTextureList. One definition, two functions: its dynamic initializer 0x1429a7f60 and its atexit
// destructor 0x142b557f0.
SettingT<INISettingCollection> bCheckPurgedTextureList("bCheckPurgedTextureList:General", false);
}   // namespace f4m_142b557f0

// @f4 0x142b55820
// `dynamic atexit destructor for 'bCommitTexturesOnMenuLoad''
namespace f4m_142b55830 {
// src: PC_PDB_2019 0x1429a7fc0: bCommitTexturesOnMenuLoad. One definition, two functions: its dynamic initializer 0x1429a7fc0 and its atexit
// destructor 0x142b55830.
SettingT<INISettingCollection> bCommitTexturesOnMenuLoad("bCommitTexturesOnMenuLoad:General", false);
}   // namespace f4m_142b55830

// @f4 0x142b55860
// `dynamic atexit destructor for 'bMinimizeCachedExteriors''
namespace f4m_142b55870 {
// src: PC_PDB_2019 0x1429a8020: bMinimizeCachedExteriors. One definition, two functions: its dynamic initializer 0x1429a8020 and its atexit
// destructor 0x142b55870.
SettingT<INISettingCollection> bMinimizeCachedExteriors("bMinimizeCachedExteriors:General", false);
}   // namespace f4m_142b55870

// @f4 0x142b558a0
// `dynamic atexit destructor for 'bOnlyQueueCellsWhenRefsLoaded''
namespace f4m_142b558b0 {
// src: PC_PDB_2019 0x1429a8080: bOnlyQueueCellsWhenRefsLoaded. One definition, two functions: its dynamic initializer 0x1429a8080 and its atexit
// destructor 0x142b558b0.
SettingT<INISettingCollection> bOnlyQueueCellsWhenRefsLoaded("bOnlyQueueCellsWhenRefsLoaded:General", false);
}   // namespace f4m_142b558b0

// @f4 0x142b558e0
// `dynamic atexit destructor for 'bPreemptivelyUnloadCells''
namespace f4m_142b558f0 {
// src: PC_PDB_2019 0x1429a80e0: bPreemptivelyUnloadCells. One definition, two functions: its dynamic initializer 0x1429a80e0 and its atexit
// destructor 0x142b558f0.
SettingT<INISettingCollection> bPreemptivelyUnloadCells("bPreemptivelyUnloadCells:General", false);
}   // namespace f4m_142b558f0

// @f4 0x142b55920
// `dynamic atexit destructor for 'bQueueWarnings''
namespace f4m_142b55930 {
// src: PC_PDB_2019 0x1429a8140: bQueueWarnings. One definition, two functions: its dynamic initializer 0x1429a8140 and its atexit
// destructor 0x142b55930.
SettingT<INISettingCollection> bQueueWarnings("bQueueWarnings:General", false);
}   // namespace f4m_142b55930

// @f4 0x142b55960
// `dynamic atexit destructor for 'bShowLoadingAreaMessage''
namespace f4m_142b55970 {
// src: PC_PDB_2019 0x1429a81a0: bShowLoadingAreaMessage. One definition, two functions: its dynamic initializer 0x1429a81a0 and its atexit
// destructor 0x142b55970.
SettingT<INISettingCollection> bShowLoadingAreaMessage("bShowLoadingAreaMessage:General", false);
}   // namespace f4m_142b55970

// @f4 0x142b559a0
// `dynamic atexit destructor for 'bTrackFileLoading''
namespace f4m_142b559b0 {
// src: PC_PDB_2019 0x1429a8200: bTrackFileLoading. One definition, two functions: its dynamic initializer 0x1429a8200 and its atexit
// destructor 0x142b559b0.
SettingT<INISettingCollection> bTrackFileLoading("bTrackFileLoading:Archive", false);
}   // namespace f4m_142b559b0

// @f4 0x142b559e0
// `dynamic atexit destructor for 'bUseMenuLoadCellPreload''
namespace f4m_142b559f0 {
// src: PC_PDB_2019 0x1429a8260: bUseMenuLoadCellPreload. One definition, two functions: its dynamic initializer 0x1429a8260 and its atexit
// destructor 0x142b559f0.
SettingT<INISettingCollection> bUseMenuLoadCellPreload("bUseMenuLoadCellPreload:General", true);
}   // namespace f4m_142b559f0

// @f4 0x142b55a20
// `dynamic atexit destructor for 'bUseMenuLoadThreadPrefs''
namespace f4m_142b55a30 {
// src: PC_PDB_2019 0x1429a82c0: bUseMenuLoadThreadPrefs. One definition, two functions: its dynamic initializer 0x1429a82c0 and its atexit
// destructor 0x142b55a30.
SettingT<INISettingCollection> bUseMenuLoadThreadPrefs("bUseMenuLoadThreadPrefs:General", true);
}   // namespace f4m_142b55a30

// @f4 0x142b55a60
// `dynamic atexit destructor for 'bUseMultiThreadedTrees''
namespace f4m_142b55a70 {
// src: PC_PDB_2019 0x1429a8320: bUseMultiThreadedTrees. One definition, two functions: its dynamic initializer 0x1429a8320 and its atexit
// destructor 0x142b55a70.
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
}   // namespace f4m_142b55a70

// @f4 0x142b55aa0
// `dynamic atexit destructor for 'bWriteTACOutputToFile''
namespace f4m_142b55ab0 {
// src: PC_PDB_2019 0x1429a8380: bWriteTACOutputToFile. One definition, two functions: its dynamic initializer 0x1429a8380 and its atexit
// destructor 0x142b55ab0.
SettingT<INISettingCollection> bWriteTACOutputToFile("bWriteTACOutputToFile:Debug", false);
}   // namespace f4m_142b55ab0

// @f4 0x142b55b20
// `dynamic atexit destructor for 'fCharacterControllerMultipleStepSpeed''
namespace f4m_142b55b30 {
// src: PC_PDB_2019 0x1429a8470: fCharacterControllerMultipleStepSpeed. One definition, two functions: its dynamic initializer 0x1429a8470 and its atexit
// destructor 0x142b55b30.
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);
}   // namespace f4m_142b55b30

// @f4 0x142b55b60
// `dynamic atexit destructor for 'fDebrisMaxVelocity''
namespace f4m_142b55b70 {
// src: PC_PDB_2019 0x1429a84e0: fDebrisMaxVelocity. One definition, two functions: its dynamic initializer 0x1429a84e0 and its atexit
// destructor 0x142b55b70.
SettingT<GameSettingCollection> fDebrisMaxVelocity("fDebrisMaxVelocity", 25.0f);
}   // namespace f4m_142b55b70

// @f4 0x142b55ba0
// `dynamic atexit destructor for 'fDebrisMinExtent''
namespace f4m_142b55bb0 {
// src: PC_PDB_2019 0x1429a8550: fDebrisMinExtent. One definition, two functions: its dynamic initializer 0x1429a8550 and its atexit
// destructor 0x142b55bb0.
SettingT<GameSettingCollection> fDebrisMinExtent("fDebrisMinExtent", 2.0f);
}   // namespace f4m_142b55bb0

// @f4 0x142b55be0
// `dynamic atexit destructor for 'fDistanceMultiplier''
namespace f4m_142b55bf0 {
// src: PC_PDB_2019 0x1429a85c0: fDistanceMultiplier. One definition, two functions: its dynamic initializer 0x1429a85c0 and its atexit
// destructor 0x142b55bf0.
SettingT<INISettingCollection> fDistanceMultiplier("fDistanceMultiplier:LOD", 1.0f);
}   // namespace f4m_142b55bf0

// @f4 0x142b55c20
// `dynamic atexit destructor for 'fFadeInThreshold''
namespace f4m_142b55c30 {
// src: PC_PDB_2019 0x1429a8630: fFadeInThreshold. One definition, two functions: its dynamic initializer 0x1429a8630 and its atexit
// destructor 0x142b55c30.
SettingT<INISettingCollection> fFadeInThreshold("fFadeInThreshold:LOD", 0.7f);
}   // namespace f4m_142b55c30

// @f4 0x142b55c60
// `dynamic atexit destructor for 'fFadeInTime''
namespace f4m_142b55c70 {
// src: PC_PDB_2019 0x1429a86a0: fFadeInTime. One definition, two functions: its dynamic initializer 0x1429a86a0 and its atexit
// destructor 0x142b55c70.
SettingT<INISettingCollection> fFadeInTime("fFadeInTime:LOD", 1.2f);
}   // namespace f4m_142b55c70

// @f4 0x142b55ca0
// `dynamic atexit destructor for 'fFadeOutThreshold''
namespace f4m_142b55cb0 {
// src: PC_PDB_2019 0x1429a8710: fFadeOutThreshold. One definition, two functions: its dynamic initializer 0x1429a8710 and its atexit
// destructor 0x142b55cb0.
SettingT<INISettingCollection> fFadeOutThreshold("fFadeOutThreshold:LOD", 0.3f);
}   // namespace f4m_142b55cb0

// @f4 0x142b55ce0
// `dynamic atexit destructor for 'fFadeOutTime''
namespace f4m_142b55cf0 {
// src: PC_PDB_2019 0x1429a8780: fFadeOutTime. One definition, two functions: its dynamic initializer 0x1429a8780 and its atexit
// destructor 0x142b55cf0.
SettingT<INISettingCollection> fFadeOutTime("fFadeOutTime:LOD", 2.0f);
}   // namespace f4m_142b55cf0

// @f4 0x142b55d20
// `dynamic atexit destructor for 'fFadeToBlackFadeSeconds''
namespace f4m_142b55d30 {
// src: PC_PDB_2019 0x1429a87f0: fFadeToBlackFadeSeconds. One definition, two functions: its dynamic initializer 0x1429a87f0 and its atexit
// destructor 0x142b55d30.
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
}   // namespace f4m_142b55d30

// @f4 0x142b55da0
// `dynamic atexit destructor for 'fHavokMoveLimitMass''
namespace f4m_142b55db0 {
// src: PC_PDB_2019 0x1429a88d0: fHavokMoveLimitMass. One definition, two functions: its dynamic initializer 0x1429a88d0 and its atexit
// destructor 0x142b55db0.
SettingT<INISettingCollection> fHavokMoveLimitMass("fMoveLimitMass:HAVOK", 95.0f);
}   // namespace f4m_142b55db0

// @f4 0x142b55de0
// `dynamic atexit destructor for 'fLODFadeOutMultActors''
namespace f4m_142b55df0 {
// src: PC_PDB_2019 0x1429a8940: fLODFadeOutMultActors. One definition, two functions: its dynamic initializer 0x1429a8940 and its atexit
// destructor 0x142b55df0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 6.0f);
}   // namespace f4m_142b55df0

// @f4 0x142b55e20
// `dynamic atexit destructor for 'fLODFadeOutMultItems''
namespace f4m_142b55e30 {
// src: PC_PDB_2019 0x1429a89b0: fLODFadeOutMultItems. One definition, two functions: its dynamic initializer 0x1429a89b0 and its atexit
// destructor 0x142b55e30.
SettingT<INIPrefSettingCollection> fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.5f);
}   // namespace f4m_142b55e30

// @f4 0x142b55e60
// `dynamic atexit destructor for 'fLODFadeOutMultObjects''
namespace f4m_142b55e70 {
// src: PC_PDB_2019 0x1429a8a20: fLODFadeOutMultObjects. One definition, two functions: its dynamic initializer 0x1429a8a20 and its atexit
// destructor 0x142b55e70.
SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 4.5f);
}   // namespace f4m_142b55e70

// @f4 0x142b55ea0
// `dynamic atexit destructor for 'fLODFadeOutMultSkyCell''
namespace f4m_142b55eb0 {
// src: PC_PDB_2019 0x1429a8a90: fLODFadeOutMultSkyCell. One definition, two functions: its dynamic initializer 0x1429a8a90 and its atexit
// destructor 0x142b55eb0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell("fLODFadeOutMultSkyCell:LOD", 1.0f);
}   // namespace f4m_142b55eb0

// @f4 0x142b55ee0
// `dynamic atexit destructor for 'fMaxPickTime''
namespace f4m_142b55ef0 {
// src: PC_PDB_2019 0x1429a8b40: fMaxPickTime. One definition, two functions: its dynamic initializer 0x1429a8b40 and its atexit
// destructor 0x142b55ef0.
SettingT<INISettingCollection> fMaxPickTime("fMaxPickTime:HAVOK", 0.003f);
}   // namespace f4m_142b55ef0

// @f4 0x142b55f20
// `dynamic atexit destructor for 'fMaxPickTimeDebug''
namespace f4m_142b55f30 {
// src: PC_PDB_2019 0x1429a8bb0: fMaxPickTimeDebug. One definition, two functions: its dynamic initializer 0x1429a8bb0 and its atexit
// destructor 0x142b55f30.
SettingT<INISettingCollection> fMaxPickTimeDebug("fMaxPickTimeDebug:HAVOK", 0.06f);
}   // namespace f4m_142b55f30

// @f4 0x142b55f60
// `dynamic atexit destructor for 'fMaxPickTimeDebugVATS''
namespace f4m_142b55f70 {
// src: PC_PDB_2019 0x1429a8c20: fMaxPickTimeDebugVATS. One definition, two functions: its dynamic initializer 0x1429a8c20 and its atexit
// destructor 0x142b55f70.
SettingT<INISettingCollection> fMaxPickTimeDebugVATS("fMaxPickTimeDebugVATS:HAVOK", 0.6f);
}   // namespace f4m_142b55f70

// @f4 0x142b55fa0
// `dynamic atexit destructor for 'fMaxPickTimeVATS''
namespace f4m_142b55fb0 {
// src: PC_PDB_2019 0x1429a8c90: fMaxPickTimeVATS. One definition, two functions: its dynamic initializer 0x1429a8c90 and its atexit
// destructor 0x142b55fb0.
SettingT<INISettingCollection> fMaxPickTimeVATS("fMaxPickTimeVATS:HAVOK", 0.03f);
}   // namespace f4m_142b55fb0

// @f4 0x142b55fe0
// `dynamic atexit destructor for 'fMinSecondsForLoadFadeIn''
namespace f4m_142b55ff0 {
// src: PC_PDB_2019 0x1429a8d00: fMinSecondsForLoadFadeIn. One definition, two functions: its dynamic initializer 0x1429a8d00 and its atexit
// destructor 0x142b55ff0.
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
}   // namespace f4m_142b55ff0

// @f4 0x142b56020
// `dynamic atexit destructor for 'iEntityBatchRemoveRate''
namespace f4m_142b56030 {
// src: PC_PDB_2019 0x1429a8db0: iEntityBatchRemoveRate. One definition, two functions: its dynamic initializer 0x1429a8db0 and its atexit
// destructor 0x142b56030.
SettingT<INISettingCollection> iEntityBatchRemoveRate("iEntityBatchRemoveRate:HAVOK", 100);
}   // namespace f4m_142b56030

// @f4 0x142b560a0
// `dynamic atexit destructor for 'iInteriorBufferSize''
namespace f4m_142b560b0 {
// src: PC_PDB_2019 0x1429a8e90: iInteriorBufferSize. One definition, two functions: its dynamic initializer 0x1429a8e90 and its atexit
// destructor 0x142b560b0.
SettingT<INISettingCollection> iInteriorBufferSize("uInterior Cell Buffer:General", 3u);
}   // namespace f4m_142b560b0

// @f4 0x142b560e0
// `dynamic atexit destructor for 'iLargeIntRefCount''
namespace f4m_142b560f0 {
// src: PC_PDB_2019 0x1429a8ef0: iLargeIntRefCount. One definition, two functions: its dynamic initializer 0x1429a8ef0 and its atexit
// destructor 0x142b560f0.
SettingT<INISettingCollection> iLargeIntRefCount("iLargeIntRefCount:General", 1000);
}   // namespace f4m_142b560f0

// @f4 0x142b56120
// `dynamic atexit destructor for 'iNumHWThreads''
namespace f4m_142b56130 {
// src: PC_PDB_2019 0x1429a8f50: iNumHWThreads. One definition, two functions: its dynamic initializer 0x1429a8f50 and its atexit
// destructor 0x142b56130.
SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
}   // namespace f4m_142b56130

// @f4 0x142b56170
// `dynamic atexit destructor for 'sBumpFadeColor''
namespace f4m_142b56180 {
// src: PC_PDB_2019 0x1429a8fb0: sBumpFadeColor. One definition, two functions: its dynamic initializer 0x1429a8fb0 and its atexit
// destructor 0x142b56180.
SettingT<INISettingCollection> sBumpFadeColor("sBumpFadeColor:Weather", "255,255,255,255");
}   // namespace f4m_142b56180

// @f4 0x142b561b0
// `dynamic atexit destructor for 'sEnvReduceColor''
namespace f4m_142b561c0 {
// src: PC_PDB_2019 0x1429a9010: sEnvReduceColor. One definition, two functions: its dynamic initializer 0x1429a9010 and its atexit
// destructor 0x142b561c0.
SettingT<INISettingCollection> sEnvReduceColor("sEnvReduceColor:Weather", "255,255,255,255");
}   // namespace f4m_142b561c0

// @f4 0x142b561f0
// `dynamic atexit destructor for 'sFailureMessage''
namespace f4m_142b56200 {
// src: PC_PDB_2019 0x1429a9070: sFailureMessage. One definition, two functions: its dynamic initializer 0x1429a9070 and its atexit
// destructor 0x142b56200.
SettingT<INISettingCollection> sFailureMessage("sFailureMessage:LANGUAGE", "Something is broken");
}   // namespace f4m_142b56200

// @f4 0x142b56230
// `dynamic atexit destructor for 'sLanguage''
namespace f4m_142b56240 {
// src: PC_PDB_2019 0x1429a90d0: sLanguage. One definition, two functions: its dynamic initializer 0x1429a90d0 and its atexit
// destructor 0x142b56240.
SettingT<INISettingCollection> sLanguage("sLanguage:General", "en");
}   // namespace f4m_142b56240

// @f4 0x142b56270
// `dynamic atexit destructor for 'sLerpCloseColor''
namespace f4m_142b56280 {
// src: PC_PDB_2019 0x1429a9130: sLerpCloseColor. One definition, two functions: its dynamic initializer 0x1429a9130 and its atexit
// destructor 0x142b56280.
SettingT<INISettingCollection> sLerpCloseColor("sLerpCloseColor:Weather", "255,255,255,255");
}   // namespace f4m_142b56280

// @f4 0x142b562b0
// `dynamic atexit destructor for 'sSysUtil_AutoSaveWarning''
namespace f4m_142b562c0 {
// src: PC_PDB_2019 0x1429a9190: sSysUtil_AutoSaveWarning. One definition, two functions: its dynamic initializer 0x1429a9190 and its atexit
// destructor 0x142b562c0.
SettingT<INISettingCollection> sSysUtil_AutoSaveWarning("sSysUtil_AutoSaveWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b562c0

// @f4 0x142b562f0
// `dynamic atexit destructor for 'sSysUtil_AwardsConfiguring''
namespace f4m_142b56300 {
// src: PC_PDB_2019 0x1429a91f0: sSysUtil_AwardsConfiguring. One definition, two functions: its dynamic initializer 0x1429a91f0 and its atexit
// destructor 0x142b56300.
SettingT<INISettingCollection> sSysUtil_AwardsConfiguring("sSysUtil_AwardsConfiguring:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56300

// @f4 0x142b56330
// `dynamic atexit destructor for 'sSysUtil_AwardsInstalling''
namespace f4m_142b56340 {
// src: PC_PDB_2019 0x1429a9250: sSysUtil_AwardsInstalling. One definition, two functions: its dynamic initializer 0x1429a9250 and its atexit
// destructor 0x142b56340.
SettingT<INISettingCollection> sSysUtil_AwardsInstalling("sSysUtil_AwardsInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56340

// @f4 0x142b56370
// `dynamic atexit destructor for 'sSysUtil_AwardsLoading''
namespace f4m_142b56380 {
// src: PC_PDB_2019 0x1429a92b0: sSysUtil_AwardsLoading. One definition, two functions: its dynamic initializer 0x1429a92b0 and its atexit
// destructor 0x142b56380.
SettingT<INISettingCollection> sSysUtil_AwardsLoading("sSysUtil_AwardsLoading:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56380

// @f4 0x142b563b0
// `dynamic atexit destructor for 'sSysUtil_AwardsReinstalling''
namespace f4m_142b563c0 {
// src: PC_PDB_2019 0x1429a9310: sSysUtil_AwardsReinstalling. One definition, two functions: its dynamic initializer 0x1429a9310 and its atexit
// destructor 0x142b563c0.
SettingT<INISettingCollection> sSysUtil_AwardsReinstalling("sSysUtil_AwardsReinstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b563c0

// @f4 0x142b563f0
// `dynamic atexit destructor for 'sSysUtil_AwardsUpdating''
namespace f4m_142b56400 {
// src: PC_PDB_2019 0x1429a9370: sSysUtil_AwardsUpdating. One definition, two functions: its dynamic initializer 0x1429a9370 and its atexit
// destructor 0x142b56400.
SettingT<INISettingCollection> sSysUtil_AwardsUpdating("sSysUtil_AwardsUpdating:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56400

// @f4 0x142b56430
// `dynamic atexit destructor for 'sSysUtil_DirtyDisc''
namespace f4m_142b56440 {
// src: PC_PDB_2019 0x1429a93d0: sSysUtil_DirtyDisc. One definition, two functions: its dynamic initializer 0x1429a93d0 and its atexit
// destructor 0x142b56440.
SettingT<INISettingCollection> sSysUtil_DirtyDisc("sSysUtil_DirtyDisc:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56440

// @f4 0x142b56470
// `dynamic atexit destructor for 'sSysUtil_DiscEject''
namespace f4m_142b56480 {
// src: PC_PDB_2019 0x1429a9430: sSysUtil_DiscEject. One definition, two functions: its dynamic initializer 0x1429a9430 and its atexit
// destructor 0x142b56480.
SettingT<INISettingCollection> sSysUtil_DiscEject("sSysUtil_DiscEject:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56480

// @f4 0x142b564b0
// `dynamic atexit destructor for 'sSysUtil_GameContentInstalling''
namespace f4m_142b564c0 {
// src: PC_PDB_2019 0x1429a9490: sSysUtil_GameContentInstalling. One definition, two functions: its dynamic initializer 0x1429a9490 and its atexit
// destructor 0x142b564c0.
SettingT<INISettingCollection> sSysUtil_GameContentInstalling("sSysUtil_GameContentInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b564c0

// @f4 0x142b564f0
// `dynamic atexit destructor for 'sSysUtil_GameDataCorrupt''
namespace f4m_142b56500 {
// src: PC_PDB_2019 0x1429a94f0: sSysUtil_GameDataCorrupt. One definition, two functions: its dynamic initializer 0x1429a94f0 and its atexit
// destructor 0x142b56500.
SettingT<INISettingCollection> sSysUtil_GameDataCorrupt("sSysUtil_GameDataCorrupt:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56500

// @f4 0x142b56530
// `dynamic atexit destructor for 'sSysUtil_GameDataInsufficientSpace''
namespace f4m_142b56540 {
// src: PC_PDB_2019 0x1429a9550: sSysUtil_GameDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a9550 and its atexit
// destructor 0x142b56540.
SettingT<INISettingCollection> sSysUtil_GameDataInsufficientSpace("sSysUtil_GameDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56540

// @f4 0x142b56570
// `dynamic atexit destructor for 'sSysUtil_NPDRMInstalling''
namespace f4m_142b56580 {
// src: PC_PDB_2019 0x1429a95b0: sSysUtil_NPDRMInstalling. One definition, two functions: its dynamic initializer 0x1429a95b0 and its atexit
// destructor 0x142b56580.
SettingT<INISettingCollection> sSysUtil_NPDRMInstalling("sSysUtil_NPDRMInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56580

// @f4 0x142b565b0
// `dynamic atexit destructor for 'sSysUtil_Retry''
namespace f4m_142b565c0 {
// src: PC_PDB_2019 0x1429a9610: sSysUtil_Retry. One definition, two functions: its dynamic initializer 0x1429a9610 and its atexit
// destructor 0x142b565c0.
SettingT<INISettingCollection> sSysUtil_Retry("sSysUtil_Retry:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b565c0

// @f4 0x142b565f0
// `dynamic atexit destructor for 'sSysUtil_SaveDataCreateNew''
namespace f4m_142b56600 {
// src: PC_PDB_2019 0x1429a9670: sSysUtil_SaveDataCreateNew. One definition, two functions: its dynamic initializer 0x1429a9670 and its atexit
// destructor 0x142b56600.
SettingT<INISettingCollection> sSysUtil_SaveDataCreateNew("sSysUtil_SaveDataCreateNew:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56600

// @f4 0x142b56630
// `dynamic atexit destructor for 'sSysUtil_SaveDataInsufficientSpace''
namespace f4m_142b56640 {
// src: PC_PDB_2019 0x1429a96d0: sSysUtil_SaveDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a96d0 and its atexit
// destructor 0x142b56640.
SettingT<INISettingCollection> sSysUtil_SaveDataInsufficientSpace("sSysUtil_SaveDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56640

// @f4 0x142b56670
// `dynamic atexit destructor for 'sSysUtil_SaveDataOwnershipWarning''
namespace f4m_142b56680 {
// src: PC_PDB_2019 0x1429a9730: sSysUtil_SaveDataOwnershipWarning. One definition, two functions: its dynamic initializer 0x1429a9730 and its atexit
// destructor 0x142b56680.
SettingT<INISettingCollection> sSysUtil_SaveDataOwnershipWarning("sSysUtil_SaveDataOwnershipWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56680

// @f4 0x142b567a0
// `dynamic atexit destructor for 'uiCellFrameCaptureMinTime''
namespace f4m_142b567b0 {
// src: PC_PDB_2019 0x1429a9790: uiCellFrameCaptureMinTime. One definition, two functions: its dynamic initializer 0x1429a9790 and its atexit
// destructor 0x142b567b0.
SettingT<INISettingCollection> uiCellFrameCaptureMinTime("uiCellFrameCaptureMinTime:General", 25000u);
}   // namespace f4m_142b567b0

// @f4 0x142b567e0
// `dynamic atexit destructor for 'uiWaitCellReadyTime''
namespace f4m_142b567f0 {
// src: PC_PDB_2019 0x1429a97f0: uiWaitCellReadyTime. One definition, two functions: its dynamic initializer 0x1429a97f0 and its atexit
// destructor 0x142b567f0.
SettingT<INISettingCollection> uiWaitCellReadyTime("uiWaitCellReadyTime:General", 5000u);
}   // namespace f4m_142b567f0
