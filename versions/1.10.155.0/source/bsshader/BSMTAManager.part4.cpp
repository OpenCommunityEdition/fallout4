#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>
#include <stdlib.h>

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
