#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>
#include <stdlib.h>

// @f4 0x142860560
// BSMTAManager::SetEnabled   bsmtamanager.cpp:313
namespace f4m_142860570 {
// mov byte ptr [rip -> BSMTAManager_Enabled], cl. // src: reasoned name

extern "C" { extern unsigned char BSMTAManager_Enabled; }

void BSMTAManager_SetEnabled(char v)
{
    BSMTAManager_Enabled = v;
}
}   // namespace f4m_142860570

// @f4 0x142860570
// BSMTAManager::QEnabled   bsmtamanager.cpp:322
namespace f4m_142860580 {
extern uint8_t BSMTAManager_Enabled;

uint32_t BSMTAManager_QEnabled()
{
    return BSMTAManager_Enabled;
}
}   // namespace f4m_142860580

// @f4 0x142860580
// BSMTAManager::QIsCollecting   bsmtamanager.cpp:340
namespace f4m_142860590 {
extern uint32_t BSMTAManager_Mode;

bool BSMTAManager_QIsCollecting()
{
    return BSMTAManager_Mode == 1;
}
}   // namespace f4m_142860590

// @f4 0x1428605a0
// BSMTAManager::QIsExecuting   bsmtamanager.cpp:349
namespace f4m_1428605b0 {
extern uint32_t BSMTAManager_Mode;

bool BSMTAManager_QIsExecuting()
{
    return BSMTAManager_Mode == 2;
}
}   // namespace f4m_1428605b0

// @f4 0x1428605c0
// BSMTAManager::QIsIdle   bsmtamanager.cpp:358
namespace f4m_1428605d0 {
extern int32_t BSMTAManager_Mode;

// True when the global at 0x146723a44 is zero.
bool BSMTAManager_QIsIdle()
{
    return BSMTAManager_Mode == 0;
}
}   // namespace f4m_1428605d0

// @f4 0x1428605e0
// BSMTAManager::GetHasAlphaGroup   bsmtamanager.cpp:368
namespace f4m_1428605f0 {
// src: PC_PDB_2019 0x1428605f0
// BSMTAManager::GetHasAlphaGroup (BSShader/BSMTAManager.cpp): without deferred registration a geometry group has
// alpha geometry when it holds anything; otherwise look for a queued object registration into that group.

class BSBatchRenderer
{
public:
    // src: PC_PDB_2019 (BSBatchRenderer::GeometryGroup, reduced)
    class GeometryGroup
    {
    public:
        BSBatchRenderer* pBatchRenderer;    // 00
        void* PassList[2];                  // 08
        float fDepth;                       // 18
        unsigned int uiCount;               // 1C
        unsigned char ucFlags;              // 20
        unsigned char ucGroup;              // 21
    };
};

class BSGeometry;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

namespace BSMTAManager
{
    // src: PC_PDB_2019 (BSMTAManager::RegisterObjectTask: BSTArray<...>::Add<BSGeometry*, int, GeometryGroup*, bool>)
    class RegisterObjectTask
    {
    public:
        BSGeometry* pGeometry;                              // 00
        int iGroup;                                         // 08
        BSBatchRenderer::GeometryGroup* pGeometryGroup;     // 10
        bool bAlpha;                                        // 18
        void* pResults[3];                                  // 20
    };

    bool GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* apAlphaGroup);
}

extern int BSMTAManager_Mode;
extern BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator> BSMTAManager_RegisterObjectTasksA;

bool BSMTAManager::GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* apAlphaGroup)
{
    bool bFound = false;
    if (!BSMTAManager_Mode)
    {
        bFound = apAlphaGroup->uiCount > 0;
    }
    else
    {
        for (uint32_t i = 0; i < BSMTAManager_RegisterObjectTasksA.GetSize() && !bFound; ++i)
            bFound = BSMTAManager_RegisterObjectTasksA[i].pGeometryGroup == apAlphaGroup;
    }
    return bFound;
}
}   // namespace f4m_1428605f0

// @f4 0x1428608e0
// BSMTAManager::BeginAccumulation   bsmtamanager.cpp:656
namespace f4m_1428608f0 {
extern uint64_t BSMTAManager_pAccumulator;
extern unsigned char BSMTAManager_Data[];
extern __declspec(thread) uint64_t BSMTAManager_pJobDataTLS;
extern uint32_t BSMTAManager_Mode;

void BSMTAManager_BeginAccumulation(uint64_t arg1)
{
    BSMTAManager_pAccumulator = arg1;
    BSMTAManager_pJobDataTLS = reinterpret_cast<uintptr_t>(BSMTAManager_Data);
    BSMTAManager_Mode = 1;
}
}   // namespace f4m_1428608f0

// @f4 0x142860920
// BSMTAManager::EndAccumulation   bsmtamanager.cpp:668
namespace f4m_142860930 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct HandleSlot {
    void* handle;
    uint8_t pad08[0x30];
};

struct Worker {
    uint8_t pad00[0x30];
    void* handle;
};

extern uint32_t BSMTAManager_Mode;
extern void* BSMTAManager_pJobList;
extern void** BSMTAManager_CalculateBoneMatricesTasksA;
extern uint32_t DAT_146723a90;
extern Worker BSMTAManager_JobDataA[3];
extern HandleSlot DAT_146723ad0[3];
extern uint8_t BSMTAManager_Data[];
extern uint8_t BSGraphics_gRenderer[];

void BSGraphics_Utility_CalculateBoneMatrices(void* item);
void BSJobs_JobList_AddJob(void* pool, void (*job)(), Worker* worker, int flag);
void BSJobs_JobList_Submit(void* pool, int a, int b);
void BSJobs_JobList_Wait(void* pool);
void BSMTAManager_JobFunc();
void BSMTAManager_RegisterObjects(void* data);
bool BSGraphics_Renderer_TryUnlockForDebugGeometry(void* data);
void BSGraphics_Renderer_LockForDebugGeometry(void* data);
void BSMTAManager_ExecuteDeferredTasks();
void BSMTAManager_Reset();

void BSMTAManager_EndAccumulation()
{
    BSMTAManager_Mode = 2;
    for (uint32_t i = 0; i < DAT_146723a90; ++i)
        BSGraphics_Utility_CalculateBoneMatrices(BSMTAManager_CalculateBoneMatricesTasksA[i]);
    Worker* worker = BSMTAManager_JobDataA;
    for (size_t n = 3; n; --n) {
        BSJobs_JobList_AddJob(BSMTAManager_pJobList, BSMTAManager_JobFunc, worker, 0);
        ++worker;
    }
    BSJobs_JobList_Submit(BSMTAManager_pJobList, 0, 0);
    BSMTAManager_RegisterObjects(BSMTAManager_Data);
    bool locked = BSGraphics_Renderer_TryUnlockForDebugGeometry(BSGraphics_gRenderer);
    HandleSlot* slot = DAT_146723ad0;
    for (size_t n = 3; n; --n) {
        WaitForSingleObjectEx(slot->handle, 0xffffffff, 0);
        ++slot;
    }
    BSJobs_JobList_Wait(BSMTAManager_pJobList);
    if (locked)
        BSGraphics_Renderer_LockForDebugGeometry(BSGraphics_gRenderer);
    BSMTAManager_Mode = 3;
    BSMTAManager_ExecuteDeferredTasks();
    BSMTAManager_Reset();
    BSMTAManager_Mode = 0;
}
}   // namespace f4m_142860930

// @f4 0x142860a50
// BSMTAManager::RegisterObject   bsmtamanager.cpp:508
namespace f4m_142860a60 {
class BSGeometry {
public:
    struct RendererData {
        unsigned char rendererState[8];
        unsigned int refCount;
    };

    unsigned char geometryState[0x140];
    RendererData* rendererData;
    unsigned char registrationState[0x11];
    bool registered;
};

class BSBatchRenderer {
public:
    class GeometryGroup;
};

namespace BSMTAManager {
class RegisterObjectTask;
void RegisterObject(BSGeometry* geometry);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(data); }

    void Add(const T& value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1)) {
            T* element = static_cast<T*>(data) + index;
            if (element)
                new (element) T(value);
        }
    }

    template <class A, class B, class C, class D>
    unsigned int Add(A first, B second, C third, D fourth);
};

extern BSTArray<BSGeometry*> BSMTAManager_CalculateBoneMatricesTasksA;
extern BSTArray<BSMTAManager::RegisterObjectTask> BSMTAManager_RegisterObjectTasksA;
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;
extern __declspec(thread) int BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) BSBatchRenderer::GeometryGroup* BSBatchRenderer_pCurrentAlphaGroup;

// src: PC_PDB_2019 0x142860a60
void BSMTAManager::RegisterObject(BSGeometry* geometry) {
    if (!geometry->registered) {
        BSGeometry::RendererData* rendererData = geometry->rendererData;
        if (rendererData && rendererData->refCount > 1) {
            const unsigned int count = BSMTAManager_CalculateBoneMatricesTasksA.GetSize();
            unsigned int index = static_cast<unsigned int>(-1);
            for (unsigned int i = 0; i < count && index == static_cast<unsigned int>(-1); ++i) {
                if (BSMTAManager_CalculateBoneMatricesTasksA.GetData()[i]->rendererData == rendererData)
                    index = i;
            }
            if (index == static_cast<unsigned int>(-1))
                BSMTAManager_CalculateBoneMatricesTasksA.Add(geometry);
        }
        BSMTAManager_RegisterObjectTasksA.Add(geometry, BSBatchRenderer_iGroupingAlphas, BSBatchRenderer_pCurrentAlphaGroup, BSBatchRenderer_bAlphaGroupZPrePass);
        geometry->registered = true;
    }
}
}   // namespace f4m_142860a60

// @f4 0x142860b70
// BSMTAManager::DeferRegisterBatchRendererPass   bsmtamanager.cpp:536
namespace f4m_142860b80 {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern __declspec(thread) uint64_t BSMTAManager_pJobDataTLS;
extern unsigned char DAT_142c4a948[];

uint64_t BSMTAManager_DeferRegisterBatchRendererPass(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value461 = BSMTAManager_pJobDataTLS;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(value461 + 0x8);
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    localState1.value2 = value461;
    const uint64_t callResult861 = BSTArrayBase_AddUninitialized(value461 + 0x10, reinterpret_cast<uintptr_t>(&localState1), value621, 16);
    if (static_cast<uint32_t>(callResult861) == 0xffffffffu) {
        return callResult861;
    } else {
        const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(value461);
        if (!(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021) == 0)) {
            *reinterpret_cast<uint64_t*>(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021)) = arg1;
            *reinterpret_cast<uint64_t*>(((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021) + 0x8) = arg2;
        }
        return ((static_cast<uint64_t>(static_cast<uint32_t>(callResult861)) << 4) + value1021);
    }
}
}   // namespace f4m_142860b80

// @f4 0x142860c00
// BSMTAManager::DeferRegisterGeometryGroupPass   bsmtamanager.cpp:549
namespace f4m_142860c10 {
// Forward declarations of game types (private types not in shared headers; Q5 flagged but accepted)
struct BSBatchRenderer;
struct BSRenderPass;
struct BSBatchRenderer_GeometryGroup;
enum BSBatchRenderer_GEOMETRY_GROUP_ENUM : unsigned int;

// TLS index for BSMTAManager thread-local block
extern unsigned tls_index;

// Thread-local BSMTAManager data at .tls offset 0x1550
// (pointer to the BSTArray; the original adds 0x18 to get the array base)
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;

// BSTArray::Add template specialization (callee)
extern "C" void __fastcall BSTArray_Add(
    void* arrThis,
    BSBatchRenderer* apBatchRenderer,
    BSRenderPass* apRenderPass,
    BSBatchRenderer_GEOMETRY_GROUP_ENUM aGroup,
    BSBatchRenderer_GeometryGroup* apGeometryGroup,
    bool aAddToFront);

// BSMTAManager_DeferRegisterGeometryGroupPass: 73 bytes
// BSMTAManager::DeferRegisterGeometryGroupPass  // src: PDB 1.10.155
void __fastcall BSMTAManager_DeferRegisterGeometryGroupPass(
    BSBatchRenderer *apBatchRenderer,
    BSRenderPass *apRenderPass,
    BSBatchRenderer_GEOMETRY_GROUP_ENUM aGroup,
    BSBatchRenderer_GeometryGroup *apGeometryGroup,
    bool aAddToFront)
{
    // Access TLS variable; compiler emits: load _tls_index, load gs:[0x58], index TlsSlots, load variable
    void* p = BSMTAManager_pJobDataTLS;
    void* arr = (char*)p + 0x18;

    BSTArray_Add(arr, apBatchRenderer, apRenderPass, aGroup, apGeometryGroup, aAddToFront);
}
}   // namespace f4m_142860c10

// @f4 0x142860d60
// BSMTAManager::CalculateBoneMatrices   bsmtamanager.cpp:417
namespace f4m_142860d70 {
extern void** BSMTAManager_CalculateBoneMatricesTasksA;
extern uint32_t DAT_146723a90;
void BSGraphics_Utility_CalculateBoneMatrices(void* entry);

// Runs BSGraphics_Utility_CalculateBoneMatrices on every entry of the array at 0x146723a80.
void BSMTAManager_CalculateBoneMatrices()
{
    for (uint32_t i = 0; i < DAT_146723a90; ++i) {
        BSGraphics_Utility_CalculateBoneMatrices(BSMTAManager_CalculateBoneMatricesTasksA[i]);
    }
}
}   // namespace f4m_142860d70

// @f4 0x142860da0
// BSMTAManager::ExecuteDeferredTasks   bsmtamanager.cpp:429
namespace f4m_142860db0 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    int32_t saved;
};


class BSRenderPass;
class BSBatchRenderer {
public:
    class GeometryGroup;
    enum GEOMETRY_GROUP_ENUM { GG_DUMMY };
    void RegisterPass(BSRenderPass* pass);
    void RegisterGeometryGroupPass(BSRenderPass* pass, GEOMETRY_GROUP_ENUM group, GeometryGroup* geom, bool flag);
    char pad[0x159];
    bool deferredFlag;
};
struct PassEntry_x { BSBatchRenderer* renderer; BSRenderPass* pass; };
struct GroupEntry_x { BSBatchRenderer* renderer; BSRenderPass* pass; BSBatchRenderer::GeometryGroup* geom; BSBatchRenderer::GEOMETRY_GROUP_ENUM group; bool flag; };
struct PassArray_x { PassEntry_x* data; };
struct GroupArray_x { char pad[0x18]; GroupEntry_x* data; };
struct Lists_x { PassEntry_x* passes; char pad[0x10]; GroupEntry_x* groups; };
struct Slot_x {
    BSBatchRenderer* batch;
    char pad[0x20 - 8];
    Lists_x* lists;
    unsigned int passStart;
    unsigned int passCount;
    unsigned int groupStart;
    unsigned int groupCount;
};

extern Slot_x* BSMTAManager_RegisterObjectTasksA;
extern unsigned int DAT_146723a78;

void BSMTAManager_ExecuteDeferredTasks()
{
    MemoryContextScope scope(0x1e);
    for (unsigned int i = 0; i < DAT_146723a78; ++i) {
        Slot_x* s = &BSMTAManager_RegisterObjectTasksA[i];
        for (unsigned int j = 0; j < s->passCount; ++j) {
            PassEntry_x* e = &s->lists->passes[s->passStart + j];
            e->renderer->RegisterPass(e->pass);
        }
        for (unsigned int j = 0; j < s->groupCount; ++j) {
            GroupEntry_x* e = &s->lists->groups[s->groupStart + j];
            e->renderer->RegisterGeometryGroupPass(e->pass, e->group, e->geom, e->flag);
        }
        s->batch->deferredFlag = false;
    }
    scope.Restore();
}
}   // namespace f4m_142860db0

// @f4 0x142860eb0
// BSMTAManager::Reset   bsmtamanager.cpp:478
namespace f4m_142860ec0 {
struct ResetArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear() {
        if (data) {
            size = 0;
        }
    }
};

struct PassArrays {
    ResetArray first;
    ResetArray second;
    uint64_t unk30;
};

extern ResetArray BSMTAManager_pAccumulator;
extern ResetArray BSMTAManager_RegisterObjectTasksA;
extern ResetArray BSMTAManager_CalculateBoneMatricesTasksA;
extern PassArrays BSMTAManager_JobDataA[3];
extern ResetArray BSMTAManager_Data;
extern ResetArray DAT_146723b60;
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;

namespace BSMTAManager {
// src: PC_PDB_2019 0x142860ec0
void Reset() {
    for (uint32_t i = 0; i < 3; ++i) {
        PassArrays& pass = BSMTAManager_JobDataA[i];
        pass.first.Clear();
        pass.second.Clear();
    }
    BSMTAManager_Data.Clear();
    DAT_146723b60.Clear();
    BSMTAManager_pAccumulator.size = 0;
    BSMTAManager_pAccumulator.data = 0;
    BSMTAManager_RegisterObjectTasksA.Clear();
    BSMTAManager_CalculateBoneMatricesTasksA.Clear();
    BSMTAManager_pJobDataTLS = 0;
}
}
}   // namespace f4m_142860ec0

// @f4 0x142860f70
// BSMTAManager::HasSharedSkinInstance   bsmtamanager.cpp:498
namespace f4m_142860f80 {
struct Inner_142860f80 {
    char pad00[8];
    uint32_t count;  // 08
};
struct Object_142860f80 {
    char pad00[0x140];
    Inner_142860f80* inner;  // 140
};

// True when the inner object (+0x140) has more than one entry.
bool BSMTAManager_HasSharedSkinInstance(Object_142860f80* object)
{
    Inner_142860f80* inner = object->inner;
    if (inner && inner->count > 1) {
        return true;
    }
    return false;
}
}   // namespace f4m_142860f80

// @f4 0x142860f90
// BSMTAManager::JobFunc   bsmtamanager.cpp:558
namespace f4m_142860fa0 {
extern __declspec(thread) void* BSMTAManager_pJobDataTLS;
struct Object_142860fa0 {
    char pad00[0x30];
    HANDLE done;  // 30
};
void BSMTAManager_RegisterObjects(Object_142860fa0* object);

// Runs BSMTAManager_RegisterObjects with the object published as this thread's current one, then signals its event.
void BSMTAManager_JobFunc(Object_142860fa0* object)
{
    BSMTAManager_pJobDataTLS = object;
    BSMTAManager_RegisterObjects(object);
    BSMTAManager_pJobDataTLS = 0;
    SetEvent(object->done);
}
}   // namespace f4m_142860fa0

// @f4 0x142860ff0
// BSMTAManager::SubmitJobs   bsmtamanager.cpp:622
namespace f4m_142861000 {
struct Job_142861000 {
    char data[0x38];
};
extern void* BSMTAManager_pJobList;
extern Job_142861000 BSMTAManager_JobDataA[3];
void BSMTAManager_JobFunc(void* job);
void BSJobs_JobList_AddJob(void* pool, void (*run)(void* job), Job_142861000* job, void* extra);
void BSJobs_JobList_Submit(void* pool, void* a, void* b);

// Queues the three jobs at 0x146723aa0 on the pool at 0x146723a48, then runs it (BSJobs_JobList_Submit).
void BSMTAManager_SubmitJobs()
{
    Job_142861000* job = BSMTAManager_JobDataA;
    for (size_t n = 3; n; --n) {
        BSJobs_JobList_AddJob(BSMTAManager_pJobList, BSMTAManager_JobFunc, job, 0);
        ++job;
    }
    BSJobs_JobList_Submit(BSMTAManager_pJobList, 0, 0);
}
}   // namespace f4m_142861000

// @f4 0x142861060
// BSMTAManager::WaitForJobs   bsmtamanager.cpp:635
namespace f4m_142861070 {
extern "C" bool BSGraphics_Renderer_TryUnlockForDebugGeometry(char* self);
extern "C" void BSGraphics_Renderer_LockForDebugGeometry(char* self);
extern "C" void BSJobs_JobList_Wait(void* handle);
extern "C" void* imp_WaitForSingleObjectEx;
extern "C" void* DAT_146723ad0;
extern "C" void* BSMTAManager_pJobList;

extern "C" char BSGraphics_gRenderer;

extern "C" void BSMTAManager_WaitForJobs()
{
    bool flag = BSGraphics_Renderer_TryUnlockForDebugGeometry(&BSGraphics_gRenderer);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(&DAT_146723ad0);
    uint64_t count = 3;
    do {
        void* handle = *reinterpret_cast<void**>(rbx);
        reinterpret_cast<uint32_t(__stdcall*)(void*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(handle, 0xFFFFFFFFU, 0);
        rbx += 0x38;
        --count;
    } while (count != 0);
    BSJobs_JobList_Wait(BSMTAManager_pJobList);
    if (flag) {
        BSGraphics_Renderer_LockForDebugGeometry(&BSGraphics_gRenderer);
    }
}
}   // namespace f4m_142861070

// @f4 0x1428610e0
// BSTArray<BSMTAManager::RegisterBatchRendererPassTask,BSTArrayHeapAllocator>::Add<BSBatchRenderer *,BSRenderPass *>   bstarray.inl:641
namespace f4m_1428610f0 {
// A pair of pointers, the item type of the array below.
struct PointerPair_1428610f0 {
    void* first;
    void* second;
};

// A BSTArray of pointer pairs on the heap allocator.
struct PointerPairArray_1428610f0 : BSTArrayHeapAllocator {
    BSTArrayBase base;

    uint32_t Add(const PointerPair_1428610f0& a_item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(PointerPair_1428610f0));
        if (index != 0xFFFFFFFF)
            new (&static_cast<PointerPair_1428610f0*>(data)[index]) PointerPair_1428610f0(a_item);
        return index;
    }

    uint32_t BSTArray_Add_2(void* a_first, void* a_second);
};

// Appends the pair (a_first, a_second); returns its index, or -1 when the array could not grow.
uint32_t PointerPairArray_1428610f0::BSTArray_Add_2(void* a_first, void* a_second)
{
    PointerPair_1428610f0 item;
    item.second = a_second;
    item.first = a_first;
    return Add(item);
}
}   // namespace f4m_1428610f0

// @f4 0x142861150
// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask,BSTArrayHeapAllocator>::Add<BSBatchRenderer *,BSRenderPass *,enum BSBatchRenderer::GEOMETRY_GROUP_ENUM,BSBatchRenderer::GeometryGroup *,bool>   bstarray.inl:677
namespace f4m_142861160 {
struct Entry {
    void* a;
    void* b;
    void* c;
    uint32_t d;
    uint8_t e;

    Entry(void* a_, void* b_, void* c_, uint32_t d_, uint8_t e_)
        : a(a_), b(b_), c(c_), d(d_), e(e_) {}
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(void* a, void* b, uint32_t d, void* c, uint8_t e);
};

uint32_t EntryArray::Add(void* a, void* b, uint32_t d, void* c, uint8_t e)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x20);
    if (index != 0xFFFFFFFF) {
        void* slot = (uint8_t*)data + (uint64_t)index * 0x20;
        new (slot) Entry(a, b, c, d, e);
    }
    return index;
}
}   // namespace f4m_142861160

// @f4 0x1428611e0
// BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>::Add<BSGeometry *,int,BSBatchRenderer::GeometryGroup *,bool>   bstarray.inl:665
namespace f4m_1428611f0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
	char pad19[0x7];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};



unsigned int BSTArray_Add_3(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x38);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = (unsigned int)auiArg2;
	v1->u18 = (unsigned char)((unsigned char)auiArg4);
	v1->u10 = auiArg3;
	v1->u20 = 0;
	v1->u28 = 0;
	v1->u30 = 0;
	}
	}
	return r0;
}
}   // namespace f4m_1428611f0

// @f4 0x142861270
// AddUnique<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_142861280 {
// Record identified by the 64-bit key at +0x140.
struct Record
{
    uint64_t GetKey() const { return *reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(this) + 0x140); }
};

struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(Record* const& record) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<Record**>(data)[i]->GetKey() == record->GetKey())
                index = i;
        }
        return index;
    }

    uint32_t Append(Record* const& record)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Record*));
        if (index != 0xFFFFFFFF)
            new (static_cast<Record**>(data) + index) Record*(record);
        return index;
    }

    uint32_t AddUnique_f(Record* const& record);
};

// Returns the index of the record with the same key, appending the record when there is none.
uint32_t RecordArray::AddUnique_f(Record* const& record)
{
    uint32_t index = Find(record);
    if (index == 0xFFFFFFFF)
        index = Append(record);
    return index;
}
}   // namespace f4m_142861280

// @f4 0x142861430
// Find<BSMTAManager::CalculateBoneMatricesTask,ArrayEqualFunctor<BSMTAManager::CalculateBoneMatricesTask,BSMTAManager::CalculateBoneMatricesTask>,BSTArrayHeapAllocator,BSMTAManager::CalculateBoneMatrice   bstarrayalg.h:197
namespace f4m_142861440 {
struct Object_142861440
{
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    Object_142861440* unk140;
};

struct Array_142861440
{
    Object_142861440** items;
    uint64_t unk08;
    uint32_t size;
};

uint32_t Find_f(Array_142861440* array, Object_142861440** key, uint32_t start)
{
    uint32_t found = UINT32_MAX;
    uint32_t index = start;
    while (index < array->size && found == UINT32_MAX)
    {
        Object_142861440* item = array->items[index];
        if (item->unk140 == (*key)->unk140)
            found = index;
        ++index;
    }
    return found;
}
}   // namespace f4m_142861440

// @f4 0x142861490
// Find<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator,BSMTAManager::CalculateBoneMatricesTask>   bstarrayalg.h:220
namespace f4m_1428614a0 {
struct Object_1428614a0
{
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    void* unk140;   
};

struct Array_1428614a0
{
    Object_1428614a0** items;   
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;              
};

uint32_t Find_2(Array_1428614a0* array, Object_1428614a0** target)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < array->size && found == UINT32_MAX; ++i)
    {
        Object_1428614a0* item = array->items[i];
        if (item->unk140 == (*target)->unk140)
            found = i;
    }
    return found;
}
}   // namespace f4m_1428614a0

// @f4 0x1428614f0
// BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>::BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142861500 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142861500

// @f4 0x142861510
// BSTArray<BSMTAManager::RegisterBatchRendererPassTask,BSTArrayHeapAllocator>::BSTArray<BSMTAManager::RegisterBatchRendererPassTask,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142861520 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142861520

// @f4 0x142861530
// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask,BSTArrayHeapAllocator>::BSTArray<BSMTAManager::RegisterGeometryGroupPassTask,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142861540 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142861540

// @f4 0x142861550
// BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>::BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142861560 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142861560

// @f4 0x142861580
// BSMTAManager::JobData::JobData   bsmtamanager.cpp:242
namespace f4m_142861590 {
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

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

namespace BSMTAManager {
// The jobs of one render thread.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class JobData {
public:
    JobData();

    BSTArray jobs;
    BSTArray done;
    void* event;
};

// src: modding community (Buffout 4 PDB)
JobData::JobData() : event(CreateEventA(0, 0, 0, 0))
{
}
}
}   // namespace f4m_142861590

// @f4 0x142861630
// BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>::~BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142861640 {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_CalculateBoneMatricesTaskArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142861640

// @f4 0x142861670
// BSTArray<BSMTAManager::RegisterBatchRendererPassTask,BSTArrayHeapAllocator>::~BSTArray<BSMTAManager::RegisterBatchRendererPassTask,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142861680 {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterBatchRendererPassTaskArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142861680

// @f4 0x1428616b0
// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask,BSTArrayHeapAllocator>::~BSTArray<BSMTAManager::RegisterGeometryGroupPassTask,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1428616c0 {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterGeometryGroupPassTaskArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1428616c0

// @f4 0x1428616f0
// BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>::~BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142861700 {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterObjectTaskArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142861700

// @f4 0x142861730
// BSMTAManager::JobData::~JobData
namespace f4m_142861740 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void BSMTAManager_JobData_dtor(int64_t *argument1)
{
  CloseHandle((void *)(argument1[6]));
  if (argument1[3] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 3));
    *(uint32_t *)(argument1 + 5) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 5));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 3));
  if (*argument1 != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142861740

// @f4 0x142861830
// BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_142861840 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_4(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_142861840

// @f4 0x142861890
// BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1428618a0 {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_CalculateBoneMatricesTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSMTAManager::CalculateBoneMatricesTask) */);
}
}   // namespace f4m_1428618a0

// @f4 0x1428618d0
// BSTArray<BSMTAManager::RegisterBatchRendererPassTask,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1428618e0 {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterBatchRendererPassTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSMTAManager::RegisterBatchRendererPassTask) */);
}
}   // namespace f4m_1428618e0

// @f4 0x142861910
// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142861920 {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterGeometryGroupPassTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSMTAManager::RegisterGeometryGroupPassTask) */);
}
}   // namespace f4m_142861920

// @f4 0x142861950
// BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142861960 {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterObjectTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSMTAManager::RegisterObjectTask) */);
}
}   // namespace f4m_142861960

// @f4 0x142861990
// BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1428619a0 {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_CalculateBoneMatricesTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1428619a0

// @f4 0x1428619c0
// BSTArray<BSMTAManager::RegisterBatchRendererPassTask,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1428619d0 {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterBatchRendererPassTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1428619d0

// @f4 0x1428619f0
// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142861a00 {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterGeometryGroupPassTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142861a00

// @f4 0x142861a20
// BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142861a30 {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterObjectTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142861a30

// @f4 0x142861a50
// BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142861a60 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_142861a60

// @f4 0x142861a60
// BSTArray<BSMTAManager::RegisterBatchRendererPassTask,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142861a70 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_142861a70

// @f4 0x142861a70
// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142861a80 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_142861a80

// @f4 0x142861a80
// BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142861a90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_142861a90

// @f4 0x142861a90
// BSMTAManager::CalculateBoneMatricesTask::Execute   bsmtamanager.cpp:143
namespace f4m_142861aa0 {
void BSGraphics_Utility_CalculateBoneMatrices(void*);

void BSMTAManager_CalculateBoneMatricesTask_Execute(void* apArg1)
{
    BSGraphics_Utility_CalculateBoneMatrices(*(void**)apArg1);
}
}   // namespace f4m_142861aa0

// @f4 0x142861aa0
// BSMTAManager::RegisterBatchRendererPassTask::Execute   bsmtamanager.cpp:173
namespace f4m_142861ab0 {
void BSBatchRenderer_RegisterPass(void* first, void* second);

struct Pair {
    void BSMTAManager_RegisterBatchRendererPassTask_Execute();

    void* first;
    void* second;
};

// Forwards the pair's two values to the shared routine.
void Pair::BSMTAManager_RegisterBatchRendererPassTask_Execute()
{
    BSBatchRenderer_RegisterPass(first, second);
}
}   // namespace f4m_142861ab0

// @f4 0x142861ab0
// BSMTAManager::RegisterGeometryGroupPassTask::Execute   bsmtamanager.cpp:221
namespace f4m_142861ac0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned char u1c;
};

void BSBatchRenderer_RegisterGeometryGroupPass(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned char);

void BSMTAManager_RegisterGeometryGroupPassTask_Execute(Object* apThis)
{
	unsigned char v0 = apThis->u1c;
	BSBatchRenderer_RegisterGeometryGroupPass(apThis->u0, apThis->u8, apThis->u18, apThis->u10, (unsigned char)v0);
}
}   // namespace f4m_142861ac0

// @f4 0x142861ae0
// BSMTAManager::RegisterObjectTask::Execute   bsmtamanager.cpp:80
namespace f4m_142861af0 {
extern __declspec(thread) uint8_t BSBatchRenderer_bAlphaGroupZPrePass;
extern __declspec(thread) uint32_t BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) void* BSBatchRenderer_pCurrentAlphaGroup;

struct TaskRunner
{
    virtual ~TaskRunner();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Run(void* task);
};

extern TaskRunner* BSMTAManager_pAccumulator;

struct TaskContext
{
    void* task;
    uint32_t id;
    void* context;
    uint8_t flag;

    void BSMTAManager_RegisterObjectTask_Execute();
};

// Runs the task with this thread's context values swapped in, then restores them.
void TaskContext::BSMTAManager_RegisterObjectTask_Execute()
{
    uint32_t* idSlot = &BSBatchRenderer_iGroupingAlphas;
    uint32_t savedId = *idSlot;
    *idSlot = id;
    void** contextSlot = &BSBatchRenderer_pCurrentAlphaGroup;
    void* savedContext = *contextSlot;
    *contextSlot = context;
    uint8_t* flagSlot = &BSBatchRenderer_bAlphaGroupZPrePass;
    uint8_t savedFlag = *flagSlot;
    *flagSlot = flag;
    BSMTAManager_pAccumulator->Run(task);
    *idSlot = savedId;
    *contextSlot = savedContext;
    *flagSlot = savedFlag;
}
}   // namespace f4m_142861af0

// @f4 0x142861b90
// BSMTAManager::JobData::Kill   bsmtamanager.cpp:255
namespace f4m_142861ba0 {
struct HeapArray_142861ba0 : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair_142861ba0 { HeapArray_142861ba0 first; HeapArray_142861ba0 second; void Clear(); };
void ArrayPair_142861ba0::Clear() { first.Clear(); second.Clear(); }
}   // namespace f4m_142861ba0

// @f4 0x142861c60
// BSTArray<BSMTAManager::CalculateBoneMatricesTask,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142861c70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_142861c70

// @f4 0x142861ca0
// BSTArray<BSMTAManager::RegisterObjectTask,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142861cb0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 56);
}
}   // namespace f4m_142861cb0

// @f4 0x142b4cb00
// BSMTAManager::`dynamic initializer for 'CalculateBoneMatricesTasksA''   bsmtamanager.cpp:301
namespace f4m_142b4cb10 {
extern unsigned char BSMTAManager_CalculateBoneMatricesTasksA[];
extern unsigned char DAT_146723a90[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BSMTAManager_destroy_CalculateBoneMatricesTasksA();

void BSMTAManager_init_CalculateBoneMatricesTasksA()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_CalculateBoneMatricesTasksA);
    BSTArrayBase_ctor(DAT_146723a90);
    atexit_f(BSMTAManager_destroy_CalculateBoneMatricesTasksA);
}
}   // namespace f4m_142b4cb10

// @f4 0x142b4cb30
// BSMTAManager::`dynamic initializer for 'Data''   bsmtamanager.cpp:305
namespace f4m_142b4cb40 {
extern unsigned char BSMTAManager_Data[];
extern unsigned char DAT_146723b58[];
extern unsigned char DAT_146723b60[];
extern unsigned char DAT_146723b70[];
extern void* DAT_146723b78;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BSMTAManager_destroy_Data();

void BSMTAManager_init_Data()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_Data);
    BSTArrayBase_ctor(DAT_146723b58);
    BSTArrayHeapAllocator_ctor(DAT_146723b60);
    BSTArrayBase_ctor(DAT_146723b70);
    DAT_146723b78 = CreateEventA(0, 0, 0, 0);
    atexit_f(BSMTAManager_destroy_Data);
}
}   // namespace f4m_142b4cb40

// @f4 0x142b4cb90
// BSMTAManager::`dynamic initializer for 'JobDataA''   bsmtamanager.cpp:304
namespace f4m_142b4cba0 {
extern char DAT_146723ab0[];
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSMTAManager_destroy_JobDataA(void);

// src: PC_PDB_2019 0x142b4cba0
namespace BSMTAManager {

// One JobData record's tail: the event handle that follows the two arrays.
typedef struct {
    char prefix[0x58];
    HANDLE event;       // +0x58 within the record
} JobEventSlot;

void dynamic_initializer_for_JobDataA() {
    int i = 2;
    char* job = DAT_146723ab0 - 0x38;
    do {
        BSTArrayHeapAllocator_ctor(job + 0x28);
        BSTArrayBase_ctor(job + 0x38);
        BSTArrayHeapAllocator_ctor(job + 0x40);
        BSTArrayBase_ctor(job + 0x50);
        ((JobEventSlot*)job)->event = CreateEventA(NULL, 0, 0, NULL);
        job += 0x38;
    } while (--i >= 0);
    atexit(BSMTAManager_destroy_JobDataA);
}
}
}   // namespace f4m_142b4cba0

// @f4 0x142b4cc00
// BSMTAManager::`dynamic initializer for 'JobListNameC''   bsmtamanager.cpp:20
namespace f4m_142b4cc10 {
class BSFixedString;

extern BSFixedString JobListNameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSMTAManager_destroy_JobListNameC();

// src: The initializer's string literal supplies the name.
void InitializeMTAFixedString()
{
    BSFixedString_ctor(&JobListNameC_f, "MTA");
    atexit_f(BSMTAManager_destroy_JobListNameC);
}
}   // namespace f4m_142b4cc10

// @f4 0x142b4cc30
// BSMTAManager::`dynamic initializer for 'RegisterObjectTasksA''   bsmtamanager.cpp:300
namespace f4m_142b4cc40 {
extern unsigned char BSMTAManager_RegisterObjectTasksA[];
extern unsigned char DAT_146723a78[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BSMTAManager_destroy_RegisterObjectTasksA();

void BSMTAManager_init_RegisterObjectTasksA()
{
    BSTArrayHeapAllocator_ctor(BSMTAManager_RegisterObjectTasksA);
    BSTArrayBase_ctor(DAT_146723a78);
    atexit_f(BSMTAManager_destroy_RegisterObjectTasksA);
}
}   // namespace f4m_142b4cc40

// @f4 0x142c09e00
// BSMTAManager::`dynamic atexit destructor for 'CalculateBoneMatricesTasksA''
namespace f4m_142c09e10 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSMTAManager_CalculateBoneMatricesTasksA;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BSMTAManager_destroy_CalculateBoneMatricesTasksA()
{
    if (BSMTAManager_CalculateBoneMatricesTasksA.heap.data) {
        BSTArray_DestructItems(&BSMTAManager_CalculateBoneMatricesTasksA, 0, BSMTAManager_CalculateBoneMatricesTasksA.base.size);
        BSMTAManager_CalculateBoneMatricesTasksA.heap.Deallocate();
        BSMTAManager_CalculateBoneMatricesTasksA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSMTAManager_CalculateBoneMatricesTasksA.base);
    BSTArrayHeapAllocator_dtor(&BSMTAManager_CalculateBoneMatricesTasksA.heap);
}
}   // namespace f4m_142c09e10

// @f4 0x142c09e60
// BSMTAManager::`dynamic atexit destructor for 'Data''
namespace f4m_142c09e70 {
extern int DAT_146723b58;
extern int DAT_146723b70;
extern void* BSMTAManager_Data;
extern void* DAT_146723b60;
extern void* DAT_146723b78;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSTArray_DestructItems_2(void*, int, int);
void* BSTArray_DestructItems_3(void*, int, int);

void BSMTAManager_destroy_Data()
{
    CloseHandle(DAT_146723b78);
    if (DAT_146723b60 != 0)
    {
        BSTArray_DestructItems_3(&DAT_146723b60, 0, DAT_146723b70);
        BSTArrayHeapAllocator_Deallocate(&DAT_146723b60);
        DAT_146723b70 = 0;
    }
    BSTArrayBase_dtor(&DAT_146723b70);
    BSTArrayHeapAllocator_dtor(&DAT_146723b60);
    if (BSMTAManager_Data != 0)
    {
        BSTArray_DestructItems_2(&BSMTAManager_Data, 0, DAT_146723b58);
        BSTArrayHeapAllocator_Deallocate(&BSMTAManager_Data);
        DAT_146723b58 = 0;
    }
    BSTArrayBase_dtor(&DAT_146723b58);
    BSTArrayHeapAllocator_dtor(&BSMTAManager_Data);
}
}   // namespace f4m_142c09e70

// @f4 0x142c09fc0
// BSMTAManager::`dynamic atexit destructor for 'JobListNameC''
namespace f4m_142c09fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JobListNameC_f;
void BSFixedString_dtor(void *object);

void BSMTAManager_destroy_JobListNameC() { BSFixedString_dtor(&JobListNameC_f); }
}   // namespace f4m_142c09fd0

// @f4 0x142c09fd0
// BSMTAManager::`dynamic atexit destructor for 'RegisterObjectTasksA''
namespace f4m_142c09fe0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSMTAManager_RegisterObjectTasksA;
void BSTArray_DestructItems_4(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BSMTAManager_destroy_RegisterObjectTasksA()
{
    if (BSMTAManager_RegisterObjectTasksA.heap.data) {
        BSTArray_DestructItems_4(&BSMTAManager_RegisterObjectTasksA, 0, BSMTAManager_RegisterObjectTasksA.base.size);
        BSMTAManager_RegisterObjectTasksA.heap.Deallocate();
        BSMTAManager_RegisterObjectTasksA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSMTAManager_RegisterObjectTasksA.base);
    BSTArrayHeapAllocator_dtor(&BSMTAManager_RegisterObjectTasksA.heap);
}
}   // namespace f4m_142c09fe0
