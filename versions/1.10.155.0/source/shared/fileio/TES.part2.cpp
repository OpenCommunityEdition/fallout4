#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1401010c0
// `anonymous namespace'::SetCullCellMultibounds   tes.cpp:1101
namespace f4m_1401010d0 {
extern void* pBoundMarker;
struct Request1401010d0 {
    void* target;   // 00
    bool flag;      // 08
};
void TESObjectCELL_ForEachReference(void* a, const Request1401010d0* request);

void SetCullCellMultibounds_f(void* a, bool flag)
{
    Request1401010d0 request;
    request.target = pBoundMarker;
    request.flag = flag;
    TESObjectCELL_ForEachReference(a, &request);
}
}   // namespace f4m_1401010d0

// @f4 0x140101100
// <lambda_089a2d41720dd5713f93e4b39fcd751b>::operator()   tes.cpp:3264
namespace f4m_140101110 {
struct Cell_140100670;

struct SubObject_140101110 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
};

struct Object_140101110 {
    uint8_t unk00[0x18];                        
    SubObject_140101110* sub;                   
    uint8_t unk20[0x38];                        
    void* unk58;                                
    void** unk60;                               
    uint8_t unk68[0x5a];                        
    uint8_t flagC2;                             
    uint8_t unkC3[0x15];                        
    void* unkD8;                                
};

struct Context_140101110 {
    Object_140101110* object;                   
};

extern "C" {
extern void* BGSTerrainManager_pActiveManager;

void TESWorldSpace_ClearPortalGraph(void* arg);
void GridCellArray_EnableQueuedCellAttachDetach(SubObject_140101110* sub, bool flag);
void TESObjectLAND_ClearLandShaderBuffers();
void TES_FreeExteriorBuffer(Object_140101110* object, bool flag, int arg);
void BGSTerrainManager_UnloadAll(void* manager, bool flag, int arg);
}
extern uint32_t DAT_1436d4870;
extern void* DAT_1458cf080;
void TESDataHandler_UnloadCell(void*,Cell_140100670*);
bool TESObjectCELL_IsRefListLocked(Cell_140100670*);

void lambda_089a2d41_op_call(Context_140101110* context)
{
    Object_140101110* object = context->object;
    if (object->unk58 != 0)
    {
        if (object->unkD8 != 0)
            TESWorldSpace_ClearPortalGraph((&object->unkD8)[0]);
        if (object->unk58 != 0 && DAT_1458cf080 != 0)
        {
            SubObject_140101110* sub = object->sub;
            GridCellArray_EnableQueuedCellAttachDetach(sub, false);
            object->sub->unk08();
            TESObjectLAND_ClearLandShaderBuffers();
            GridCellArray_EnableQueuedCellAttachDetach(sub, true);
        }
    }
    TES_FreeExteriorBuffer(object, true, 0);
    uint32_t i = 0;
    for (; i < DAT_1436d4870; ++i)
    {
        if (object->unk60[i] == 0)
            continue;
        if (object->unk58 != 0 && object->unk60[i] == object->unk58)
            continue;
        if (TESObjectCELL_IsRefListLocked((Cell_140100670*)(object->unk60[i])))
            continue;
        TESDataHandler_UnloadCell(DAT_1458cf080, (Cell_140100670*)(object->unk60[i]));
        object->unk60[i] = 0;
    }
    object->flagC2 = 1;
    Object_140101110* current = context->object;
    void* manager = BGSTerrainManager_pActiveManager;
    if (current->unk58 != 0 && manager != 0)
        return BGSTerrainManager_UnloadAll(manager, false, 0);
}
}   // namespace f4m_140101110

// @f4 0x1401012a0
// <lambda_91663e76d646086c547dee74e961dd75>::operator()   tes.cpp:8266
namespace f4m_1401012b0 {
struct ObjectReference;
struct ExtraDataList;
struct CellData;
struct Landscape;
struct NavMeshArray;
struct AutoWater;

struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct CellReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

struct WaterUpdateSet
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* endOfChain;
    void* allocator;
    void* entries;
    void* allocatorState;
};

struct Cell
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    void* nameVtable;
    const char* name;
    SpinLock grassCreateLock;
    SpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool detached;
    ExtraDataList* extraData;
    CellData* cellData;
    Landscape* landscape;
    float waterHeight;
    NavMeshArray* navMeshes;
    CellReferenceArray references;
    AutoWater* autoWater;
    WaterUpdateSet waterUpdates;
    SpinLock referenceLock;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);
void TESObjectREFR_Events_SendInitScript(ObjectReference** reference);

struct CellReferenceLock
{
    SpinLock* lock;

    void Enter(SpinLock* referenceLock)
    {
        lock = referenceLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

uint32_t lambda_91663e76_op_call(void* callbackContext, Cell* cell)
{
    if (cell)
    {
        CellReferenceLock scope;
        scope.Enter(&cell->referenceLock);

        for (ptrdiff_t index = static_cast<int32_t>(cell->references.size) - 1; index >= 0; --index)
        {
            ObjectReference** reference = &cell->references.entries[index];
            if (*reference)
            {
                TESObjectREFR_Events_SendInitScript(reference);
            }
        }

        scope.Leave();
    }
    return 1;
}
}   // namespace f4m_1401012b0

// @f4 0x140101360
// <lambda_1476e22cf91a71e3a9fa5d3e4bd39d8f>::operator()   tes.cpp:8318
namespace f4m_140101370 {
void TESObjectCELL_SetAllRefsLoaded(void*, void*);

int lambda_1476e22c_op_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_SetAllRefsLoaded(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140101370

// @f4 0x140101380
// <lambda_1476e22cf91a71e3a9fa5d3e4bd39d8f>::<helper_func_cdecl>   tes.cpp:8321
namespace f4m_140101390 {
void TESObjectCELL_SetAllRefsLoaded();

int lambda_1476e22c()
{
    TESObjectCELL_SetAllRefsLoaded();
    return 1;
}
}   // namespace f4m_140101390

// @f4 0x1401013b0
// <lambda_563a471e895fbcb98a0f4da776dae2f3>::operator()   tes.cpp:8270
namespace f4m_1401013c0 {
struct Context;
struct Item;
void TESObjectREFR_Events_SendInitScript(Item** slot);

// Handles each filled slot; always continues.
int lambda_563a471e_op_call(Context* context, Item** slot)
{
    if (*slot)
        TESObjectREFR_Events_SendInitScript(slot);
    return 1;
}
}   // namespace f4m_1401013c0

// @f4 0x1401013e0
// <lambda_563a471e895fbcb98a0f4da776dae2f3>::<helper_func_cdecl>   tes.cpp:8270
namespace f4m_1401013f0 {
// Reasoned: runs TESObjectREFR_Events_SendInitScript when the reference holds an object; returns 1.
struct FUN_1401013f0_Ref
{
    void* object;
    void TESObjectREFR_Events_SendInitScript();
    uint32_t lambda_563a471e();
};

uint32_t FUN_1401013f0_Ref::lambda_563a471e()
{
    if (object)
        TESObjectREFR_Events_SendInitScript();
    return 1;
}
}   // namespace f4m_1401013f0

// @f4 0x140101410
// <lambda_9f930c2ec4450ec47e6cefc7b35cf98f>::operator()   tes.cpp:8412
namespace f4m_140101420 {
void TESObjectCELL_QueueReferences(void*, int);

int lambda_9f930c2e_op_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_QueueReferences(apArg2, 0);
    return 1;
}
}   // namespace f4m_140101420

// @f4 0x140101430
// <lambda_9f930c2ec4450ec47e6cefc7b35cf98f>::<helper_func_cdecl>   tes.cpp:8415
namespace f4m_140101440 {
void TESObjectCELL_QueueReferences(void*, int);

int lambda_9f930c2e(void* apArg1)
{
    TESObjectCELL_QueueReferences(apArg1, 0);
    return 1;
}
}   // namespace f4m_140101440

// @f4 0x140101480
// <lambda_48b4e6ef70b3e0f119d90c05d69bbed2>::operator()   tes.cpp:9139
namespace f4m_140101490 {
uint64_t ShadowSceneNode_UpdateMultiboundVisibility(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t lambda_48b4e6ef_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x68);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    *reinterpret_cast<uint32_t*>(value2 + 0x10) = 0;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x68);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value4);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value6 + 0x18);
    ShadowSceneNode_UpdateMultiboundVisibility(value8, value10, value7, value9);
    return 1;
}
}   // namespace f4m_140101490

// @f4 0x1401014e0
// <lambda_458b8b8864d80d5c0034a97a711c11ac>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401014f0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_458b8b88_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401014f0

// @f4 0x140101560
// <lambda_d121dabf1ba339e62843d1b0ce3395af>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140101570 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d121dabf_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140101570

// @f4 0x1401015e0
// <lambda_8256e9609b4e1df821ce8279309f3e7b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401015f0 {
extern void* DAT_1458d08a0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8256e960_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1458d08a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401015f0

// @f4 0x140101660
// <lambda_282b41a9226fa01bc0bf7788e6346f42>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140101670 {
extern void* DAT_1458d08a8;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_282b41a9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140101670

// @f4 0x1401016e0
// <lambda_bf9ab3190b86669e0bba77166d6b1adf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401016f0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_5(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bf9ab319_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_5(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401016f0

// @f4 0x140101760
// <lambda_cdfad3f4fa360f07f9d1e577c41db2bd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140101770 {
extern void* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry_6(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_cdfad3f4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_6(static_cast<char*>(DAT_1458d0800) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140101770

// @f4 0x1401017e0
// <lambda_b6ad9bf797d6a5af9b6e15a9f8d0089b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401017f0 {
extern void* DAT_1458cf070;

void BSResource_Streamer_RescheduleEntry_7(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b6ad9bf7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_7(static_cast<char*>(DAT_1458cf070) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401017f0

// @f4 0x140101870
// <lambda_9d02b10f8551f81a974a707601efb7b7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140101880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9d02b10f_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101880

// @f4 0x1401018c0
// <lambda_9d02b10f8551f81a974a707601efb7b7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401018d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9d02b10f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401018d0

// @f4 0x140101940
// <lambda_57c5580798be5755a84a8fe0b0669a11>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140101950 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_57c55807_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140101950

// @f4 0x140101960
// <lambda_57c5580798be5755a84a8fe0b0669a11>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140101970 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_57c55807(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140101970

// @f4 0x1401019d0
// <lambda_430f395ac8e35cb272468776bc5b8d9d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401019e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_430f395a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401019e0

// @f4 0x140101a20
// <lambda_430f395ac8e35cb272468776bc5b8d9d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140101a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_430f395a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101a30

// @f4 0x140101ac0
// <lambda_382d49e5ae28ef861cd2bfc2af0dfa86>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140101ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_382d49e5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101ad0

// @f4 0x140101b10
// <lambda_382d49e5ae28ef861cd2bfc2af0dfa86>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140101b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_382d49e5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101b20

// @f4 0x140101bd0
// <lambda_7f75bf8a7c3b8f35807d0b179f75abd0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140101be0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry_4(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7f75bf8a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_4(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101be0

// @f4 0x140101c20
// <lambda_7f75bf8a7c3b8f35807d0b179f75abd0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140101c30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry_4(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7f75bf8a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_4(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140101c30

// @f4 0x140101c80
// <lambda_a566b5dc66bfb81d5af9c75cbc5bea5c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140101c90 {
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force_2(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_a566b5dc_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_140101c90

// @f4 0x140101ca0
// <lambda_a566b5dc66bfb81d5af9c75cbc5bea5c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140101cb0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_a566b5dc(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140101cb0

// @f4 0x140101cd0
// <lambda_1c0cdc630c692eaf20b261a0d030aa0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140101ce0 {
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_3(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_1c0cdc63_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_140101ce0

// @f4 0x140101cf0
// <lambda_1c0cdc630c692eaf20b261a0d030aa0c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140101d00 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_1c0cdc63(void* object) {
    BSResource_EntryDB_Force_3(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140101d00

// @f4 0x140101da0
// <lambda_d53b31336f2564f8b60ec3eb02c411d2>::operator()   aiprocess.h:1441
namespace f4m_140101db0 {
class TESForm;
class FormEntryArray;

struct FormEntry140101db0 {
    TESForm* form;
};

struct FormTypeCollector140101db0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140101db0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140101db0(FormTypeCollector140101db0* collector, const FormEntry140101db0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140101db0

// @f4 0x140101de0
// <lambda_0e8bf2203dbcb1a159e81609a7624a63>::operator()   aiprocess.h:1453
namespace f4m_140101df0 {
void BSTArray_Add_2(void* apArg1);

int lambda_0e8bf220_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140101df0

// @f4 0x140101e20
// <lambda_df65ca8402bdbe11030b13d350a4fcff>::operator()   aiprocess.h:1441
namespace f4m_140101e30 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_df65ca84_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140101e30

// @f4 0x140101f80
// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::Add<TESActorBase *,unsigned short>   bstarray.inl:641
namespace f4m_140101f90 {
struct TESActorBase;

// BSTTuple<TESActorBase *,unsigned short>  // src: PDB 1.10.155
struct ActorBaseTuple
{
    TESActorBase* actorBase;    // +0x00
    unsigned short slot;        // +0x08
};

// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ActorBaseTupleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    unsigned int BSTArray_Add_3(TESActorBase* actorBase, unsigned short slot);
};

// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::Add<TESActorBase *,unsigned short>  // src: PDB 1.10.155
unsigned int ActorBaseTupleArray::BSTArray_Add_3(TESActorBase* actorBase, unsigned short slot)
{
    uint32_t allocSize = this->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, allocSize, sizeof(ActorBaseTuple));
    if (index != 0xFFFFFFFFu)
    {
        ActorBaseTuple* element =
            (ActorBaseTuple*)((char*)this->data + (uint64_t)index * sizeof(ActorBaseTuple));
        if (element != nullptr)
        {
            element->actorBase = actorBase;
            element->slot = slot;
        }
    }
    return index;
}
}   // namespace f4m_140101f90

// @f4 0x142b554b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b554c0 {
// Reference-counted object: the low ten bits of refCount hold the count.
class HandleRefObject
{
public:
    virtual ~HandleRefObject() {}
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// One slot of the handle table: the referenced object and its handle bits.
struct HandleSlot
{
    HandleRefObject* object;
    uint64_t handleBits;  // 0x08
};

// One past the last slot of the 0x200000-entry handle table.
extern HandleSlot DAT_1458cd038[];

// Exit-time teardown of the handle table: releases every slot from the last to the first.
void destroy_HandleEntries()
{
    int remaining = 0x1fffff;
    HandleSlot* slot = DAT_1458cd038;
    for (; remaining >= 0; --remaining)
    {
        --slot;
        HandleRefObject* object = slot->object;
        if (object && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142b554c0

// @f4 0x142b55510
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b55520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b55520

// @f4 0x142b55520
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142b55530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b55530

// @f4 0x142b55530
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142b55540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b55540

// @f4 0x142b55540
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142b55550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b55550

// @f4 0x142b55550
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b55560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b55560

// @f4 0x142b55560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b55570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b55570

// @f4 0x142b55570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142b55580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b55580

// @f4 0x142b55580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142b55590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b55590

// @f4 0x142b55590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b555a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b555a0

// @f4 0x142b555a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142b555b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b555b0

// @f4 0x142b555b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b555c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b555c0

// @f4 0x142b555c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142b555d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b555d0

// @f4 0x142b555d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142b555e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_13()
{
}
}   // namespace f4m_142b555e0

// @f4 0x142b555e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b555f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_14()
{
}
}   // namespace f4m_142b555f0

// @f4 0x142b555f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b55600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_15()
{
}
}   // namespace f4m_142b55600

// @f4 0x142b55600
// `dynamic atexit destructor for 'TES::bSelectivePurgeUnusedOnFastTravel''
namespace f4m_142b55610 {
class Setting;

void SettingT_InitCollection();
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
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad".
extern SettingT<INISettingCollection> TES_bSelectivePurgeUnusedOnFastTravel;

// Exit-time destructor of the INI setting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad".  src: STRING "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad" (the setting's key)
void DestroyINISetting_bSelectivePurgeUnusedOnFastTravel_BackgroundLoad()
{
    TES_bSelectivePurgeUnusedOnFastTravel.~SettingT();
}
}   // namespace f4m_142b55610

// @f4 0x142b55640
// `anonymous namespace'::`dynamic atexit destructor for 'LoadedQueuedRefArray''
namespace f4m_142b55650 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b55650 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b55650 DAT_1458d0930;
void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d0930 at exit: its elements, its block, then the base and the allocator.
void destroy_LoadedQueuedRefArray()
{
    if (DAT_1458d0930.allocator.data) {
        BSTArray_DestructItems(&DAT_1458d0930.allocator, 0, DAT_1458d0930.base.size);
        DAT_1458d0930.allocator.Deallocate();
        DAT_1458d0930.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_1458d0930.base);
    BSTArrayHeapAllocator_dtor(&DAT_1458d0930.allocator);
}
}   // namespace f4m_142b55650

// @f4 0x142b556a0
// `anonymous namespace'::`dynamic atexit destructor for 'PreloadedExtCellA''
namespace f4m_142b556b0 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b556b0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b556b0 DAT_1458d0908;
void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d0908 at exit: its elements, its block, then the base and the allocator.
void destroy_PreloadedExtCellA()
{
    if (DAT_1458d0908.allocator.data) {
        BSTArray_DestructItems_2(&DAT_1458d0908.allocator, 0, DAT_1458d0908.base.size);
        DAT_1458d0908.allocator.Deallocate();
        DAT_1458d0908.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_1458d0908.base);
    BSTArrayHeapAllocator_dtor(&DAT_1458d0908.allocator);
}
}   // namespace f4m_142b556b0

// @f4 0x142b55700
// `anonymous namespace'::`dynamic atexit destructor for 'TransitionCellA''
namespace f4m_142b55710 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b55710 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b55710 DAT_1458d08f0;
void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d08f0 at exit: its elements, its block, then the base and the allocator.
void destroy_TransitionCellA()
{
    if (DAT_1458d08f0.allocator.data) {
        BSTArray_DestructItems_2(&DAT_1458d08f0.allocator, 0, DAT_1458d08f0.base.size);
        DAT_1458d08f0.allocator.Deallocate();
        DAT_1458d08f0.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_1458d08f0.base);
    BSTArrayHeapAllocator_dtor(&DAT_1458d08f0.allocator);
}
}   // namespace f4m_142b55710

// @f4 0x142b55ae0
// `dynamic atexit destructor for 'fAlphReduce''
namespace f4m_142b55af0 {
class Setting;

void SettingT_InitCollection();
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
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fAlphaReduce:Weather".
extern SettingT<INISettingCollection> fAlphReduce_f;

// Exit-time destructor of the INI setting "fAlphaReduce:Weather".  src: STRING "fAlphaReduce:Weather" (the setting's key)
void DestroyINISetting_fAlphaReduce_Weather()
{
    fAlphReduce_f.~SettingT();
}
}   // namespace f4m_142b55af0

// @f4 0x142b55d60
// `dynamic atexit destructor for 'fGetMaterialPickHeightOffset''
namespace f4m_142b55d70 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct LoggerStub
{
    virtual void v0();
    virtual void v1();
    virtual void AddSetting(void *setting);
};
extern "C" LoggerStub *SettingT_pCollection_2;

// src: STRING "fGetMaterialPickHeightOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fGetMaterialPickHeightOffset_f;

void SettingDestructor_fGetMaterialPickHeightOffset()
{
    fGetMaterialPickHeightOffset_f = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->AddSetting(&fGetMaterialPickHeightOffset_f);

    Setting_dtor(&fGetMaterialPickHeightOffset_f);
}
}   // namespace f4m_142b55d70
