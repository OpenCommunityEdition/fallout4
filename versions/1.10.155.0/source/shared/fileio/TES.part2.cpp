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
