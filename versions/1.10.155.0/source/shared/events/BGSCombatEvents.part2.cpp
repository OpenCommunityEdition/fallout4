#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x1407e62d0
// BGSKillActorEvent::BGSKillActorEvent   bgscombatevents.cpp:27
namespace f4m_1407e62e0 {
struct Reference_1407e6380;

struct Reference_1407e62e0;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e62e0
{
    uint8_t unk00[0x28];             
    uint32_t handleBits;             
};

struct HandlePair_1407e62e0
{
    uint32_t first;                  
    uint32_t second;                 
    void* context;                   
    uint32_t unk10;                  
    uint32_t unk14;                  
};

HandlePair_1407e62e0* BGSKillActorEvent_ctor(HandlePair_1407e62e0* out, Reference_1407e62e0* first,
                                    Reference_1407e62e0* second, void* context,
                                    uint32_t value1, uint32_t value2)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->unk10 = value1;
    out->unk14 = value2;
    return out;
}
}   // namespace f4m_1407e62e0

// @f4 0x1407e6370
// BGSAssualtActorEvent::BGSAssualtActorEvent   bgscombatevents.cpp:46
namespace f4m_1407e6380 {
struct Reference_1407e6380;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, Reference_1407e6380* reference);

// A reference object; only its handle bits are read here.
struct Reference_1407e6380
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  // 0x28
};

// A pair of handles with the pointer and flag that travel with them.
struct HandlePair_1407e6380
{
    uint32_t first;       // 0x00
    uint32_t second;      // 0x04
    void* context;        // 0x08
    uint8_t flag;         // 0x10
};

HandlePair_1407e6380* BGSAssualtActorEvent_ctor(HandlePair_1407e6380* out, Reference_1407e6380* first,
                                    Reference_1407e6380* second, void* context, uint8_t flag)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace f4m_1407e6380

// @f4 0x1407e6410
// BGSTriggerMineExplosionEvent::BGSTriggerMineExplosionEvent   bgscombatevents.cpp:61
namespace f4m_1407e6420 {
struct Reference_1407e6380;

struct Reference_1407e6420;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e6420
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct HandlePair_1407e6420
{
    uint32_t first;   
    uint32_t second;  
};

HandlePair_1407e6420* BGSTriggerMineExplosionEvent_ctor(HandlePair_1407e6420* out, Reference_1407e6420* first,
                                    Reference_1407e6420* second)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        out->second = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)second);
        out->second = resolved;
    }
    return out;
}
}   // namespace f4m_1407e6420

// @f4 0x1407e64b0
// <lambda_5ee54a067030b84c811e1cfb1aab29ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407e64c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_5ee54a06_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e64c0

// @f4 0x1407e6530
// <lambda_7af5899fcf5f460f9a3d17fdd8f413f3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407e6540 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7af5899f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e6540

// @f4 0x1407e65c0
// <lambda_8c45fc2adf031da6d2c728c3739d029c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407e65d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c45fc2a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407e65d0

// @f4 0x1407e6610
// <lambda_8c45fc2adf031da6d2c728c3739d029c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407e6620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c45fc2a(ManagedObject* const& object)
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
}   // namespace f4m_1407e6620

// @f4 0x1407e6690
// <lambda_8e8cd4c285952b3a28b8b12f5a8b33f0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407e66a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8e8cd4c2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407e66a0

// @f4 0x1407e66b0
// <lambda_8e8cd4c285952b3a28b8b12f5a8b33f0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407e66c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8e8cd4c2(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407e66c0

// @f4 0x142a69610
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a69620 {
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
}   // namespace f4m_142a69620

// @f4 0x142a69640
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a69650 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a69650

// @f4 0x142a69650
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a69660 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a69660

// @f4 0x142a69660
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a69670 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a69670

// @f4 0x142a69670
// `dynamic initializer for 'BGSAssualtActorEvent::MemberArray''   bgscombatevents.cpp:38
namespace f4m_142a69680 {
extern unsigned char BGSAssualtActorEvent_MemberArray[];
extern unsigned char DAT_145a57b80[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray();

void init_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSAssualtActorEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57b80);
    atexit_f(destroy_MemberArray);
}
}   // namespace f4m_142a69680

// @f4 0x142a696a0
// `dynamic initializer for 'BGSKillActorEvent::MemberArray''   bgscombatevents.cpp:17
namespace f4m_142a696b0 {
extern unsigned char BGSKillActorEvent_MemberArray[];
extern unsigned char DAT_145a57b60[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_2();

void init_MemberArray_2()
{
    BSTArrayHeapAllocator_ctor(BGSKillActorEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57b60);
    atexit_f(destroy_MemberArray_2);
}
}   // namespace f4m_142a696b0

// @f4 0x142a696d0
// `dynamic initializer for 'BGSTriggerMineExplosionEvent::MemberArray''   bgscombatevents.cpp:55
namespace f4m_142a696e0 {
extern unsigned char BGSTriggerMineExplosionEvent_MemberArray[];
extern unsigned char DAT_145a57b98[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_3();

void init_MemberArray_3()
{
    BSTArrayHeapAllocator_ctor(BGSTriggerMineExplosionEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57b98);
    atexit_f(destroy_MemberArray_3);
}
}   // namespace f4m_142a696e0

// @f4 0x142a69700
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a69710 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a69710

// @f4 0x142a69710
// `dynamic initializer for 'RegisterBGSAssualtActorEvent''   bgscombatevents.cpp:38
namespace f4m_142a69720 {
extern const char DAT_142d03064[];  // "ASSU"
extern const char DAT_142d03070[];  // "Assualt Actor Event"
extern unsigned int BGSAssualtActorEvent_uiIndex;
extern unsigned char BGSAssualtActorEvent_MemberArray[];
extern "C" __declspec(thread) int etMemContextS;

void BGSAssualtActorEvent_CreateMembers(); // BGSAssualtActorEvent::CreateMembers  // src: PDB 1.10.155
void* BSTSingletonImplicit_QInstance(); // BSTSingletonImplicit<BGSStoryEventManager>::QInstance  // src: PDB 1.10.155
unsigned int BGSStoryEventManager_RegisterEvent(void* manager, const char* eventName, const char* eventCode, void* memberArray, bool flag); // BGSStoryEventManager::RegisterEvent  // src: PDB 1.10.155

// dynamic initializer for 'RegisterBGSAssualtActorEvent'  // src: PDB 1.10.155
unsigned int init_RegisterBGSAssualtActorEvent()
{
    int savedGuard = etMemContextS;
    etMemContextS = 108;

    BGSAssualtActorEvent_CreateMembers();
    void* manager = BSTSingletonImplicit_QInstance();
    unsigned int result = BGSStoryEventManager_RegisterEvent(manager, DAT_142d03070, DAT_142d03064, BGSAssualtActorEvent_MemberArray, false);

    etMemContextS = savedGuard;
    BGSAssualtActorEvent_uiIndex = result;
    return result;
}
}   // namespace f4m_142a69720

// @f4 0x142a69780
// `dynamic initializer for 'RegisterBGSKillActorEvent''   bgscombatevents.cpp:17
namespace f4m_142a69790 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSKillActorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSKillActorEvent_uiIndex;

void BGSKillActorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Kill Actor Event", id "KILL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterKillActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSKillActorEvent_CreateMembers();
    BGSKillActorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Kill Actor Event", "KILL", BGSKillActorEvent_MemberArray, false);
}
}   // namespace f4m_142a69790

// @f4 0x142a697f0
// `dynamic initializer for 'RegisterBGSTriggerMineExplosionEvent''   bgscombatevents.cpp:55
namespace f4m_142a69800 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSTriggerMineExplosionEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSTriggerMineExplosionEvent_uiIndex;

void BGSTriggerMineExplosionEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trigger Mine Explosion Event", id "TMEE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTriggerMineExplosionEvent()
{
    MemoryContextScope scope(0x6c);
    BGSTriggerMineExplosionEvent_CreateMembers();
    BGSTriggerMineExplosionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Trigger Mine Explosion Event", "TMEE", BGSTriggerMineExplosionEvent_MemberArray, false);
}
}   // namespace f4m_142a69800

// @f4 0x142bc00b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc00c0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc00c0

// @f4 0x142bc0110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc0120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc0120

// @f4 0x142bc0120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc0130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc0130

// @f4 0x142bc0130
// `dynamic atexit destructor for 'BGSAssualtActorEvent::MemberArray''
namespace f4m_142bc0140 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAssualtActorEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray() {
    if (BGSAssualtActorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSAssualtActorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAssualtActorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAssualtActorEvent_MemberArray.allocator.Deallocate();
        BGSAssualtActorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAssualtActorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAssualtActorEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0140

// @f4 0x142bc01f0
// `dynamic atexit destructor for 'BGSKillActorEvent::MemberArray''
namespace f4m_142bc0200 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSKillActorEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_2() {
    if (BGSKillActorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSKillActorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSKillActorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSKillActorEvent_MemberArray.allocator.Deallocate();
        BGSKillActorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSKillActorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSKillActorEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0200

// @f4 0x142bc02b0
// `dynamic atexit destructor for 'BGSTriggerMineExplosionEvent::MemberArray''
namespace f4m_142bc02c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSTriggerMineExplosionEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_3() {
    if (BGSTriggerMineExplosionEvent_MemberArray.allocator.data) {
        uint32_t size = BGSTriggerMineExplosionEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSTriggerMineExplosionEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSTriggerMineExplosionEvent_MemberArray.allocator.Deallocate();
        BGSTriggerMineExplosionEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSTriggerMineExplosionEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSTriggerMineExplosionEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc02c0
