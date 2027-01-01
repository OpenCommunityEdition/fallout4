#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x140d54050
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d54060 {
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
}   // namespace f4m_140d54060

// @f4 0x140d540c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d540d0 {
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
}   // namespace f4m_140d540d0

// @f4 0x140d54130
// MemoryLevelManager::MemoryLevelManager   memorylevelmanager.cpp:71
namespace f4m_140d54140 {
// The four default values.  src: reasoned name
extern "C" unsigned int DAT_143790220;
extern "C" unsigned int DAT_143790238;
extern "C" unsigned int DAT_143790250;
extern "C" unsigned int DAT_143790268;

// The record being initialised.  src: reasoned name
struct Self
{
    unsigned int m_u0;    // 0x00
    unsigned int m_u4;    // 0x04
    unsigned int m_u8;    // 0x08
    unsigned int m_uc;    // 0x0c
    unsigned char m_b10;  // 0x10
    unsigned char m_b11;  // 0x11
    unsigned char m_b12;  // 0x12
};

// Initialises the record with the defaults.
// src: reasoned name
Self* MemoryLevelManager_ctor(Self* self)
{
    self->m_u0 = DAT_143790220;
    self->m_u4 = DAT_143790238;
    self->m_u8 = DAT_143790250;
    self->m_uc = DAT_143790268;
    self->m_b10 = 0;
    self->m_b11 = 0;
    self->m_b12 = 0;
    return self;
}
}   // namespace f4m_140d54140

// @f4 0x140d54170
// MemoryLevelManager::CheckMemoryLevel   memorylevelmanager.cpp:77
namespace f4m_140d54180 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern uint32_t DAT_1438ccdd8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MemoryLevelManager_CheckMemoryLevel(char* arg0)
{
    int value1 = DAT_1438cce00;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    uint32_t value3 = DAT_1438ccdd8;
    bool value4 = value3 > 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x12)) = value4;
    int value5 = DAT_1438cce00;
    if (value5 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438ccdd8 = 0;
}
}   // namespace f4m_140d54180

// @f4 0x140d541e0
// MemoryLevelManager::FreeReleasedObjects   memorylevelmanager.cpp:306
namespace f4m_140d541f0 {
struct WaterArray
{
    void** data;
    uint32_t capacity;
    uint32_t padc;
    uint32_t count;

    bool empty() const { return count == 0; }
    void** begin() { return empty() ? 0 : data; }
    void** end() { return empty() ? 0 : data + count; }
};

struct Object
{
    uint8_t pad0[0x890];
    WaterArray waters;
};

extern void* DAT_1458cf080;
extern void* DAT_1458cee90;
extern void* DAT_145a40070;
extern void* DAT_145a077c8;
extern void* DAT_145a1cc18;
extern void* DAT_1458d0880;
extern void* DAT_1458d0790;
extern void* DAT_145a545b8;
extern void* DAT_145975e20;
extern void* DAT_1458cf070;
extern void* DAT_1458d0800;
extern void* BSShaderManager_St;

void DeferredDeleter_DeleteAll();
void BShkbHkxDB_PurgeCache(bool);
void BGSMaterialObject_ReleaseAllProperties();
void ShadowSceneNode_ProcessQueuedRemovals(void*);
void TESWaterForm_TryReleaseWaterMaterial(void*);
void NiObjectGarbage_ClearAll(uint8_t);
void ModelLoader_ClearUnusedModels(void*, uint8_t) throw();
void BSResource_EntryBucketQueue_Process(void*, void**);
void BSResource_EntryBucketQueue_Process_2(void*, void**);
void BSResource_EntryBucketQueue_Process_3(void*, void**);
void BSFaceGenManager_ClearModelCache(void*);
void BSResource_EntryBucketQueue_Process_4(void*, void**);
void BSResource_EntryBucketQueue_Process_5(void*, void**);
void BSResource_EntryBucketQueue_Process_6(void*, void**);
void BSResource_EntryBucketQueue_Process_7(void*, void**) throw();
void BSResource_EntryBucketQueue_Process_8(void*, void**);

void MemoryLevelManager_FreeReleasedObjects(int unusedArg1)
{
    void* __restrict base;
    void* current;
    uint64_t count;
    Object* waterForms;

    DeferredDeleter_DeleteAll();
    BShkbHkxDB_PurgeCache(true);
    BGSMaterialObject_ReleaseAllProperties();
    ShadowSceneNode_ProcessQueuedRemovals(BSShaderManager_St);

    waterForms = (Object*)DAT_1458cf080;
    for (void** waterPtr = waterForms->waters.begin(), **waterEnd = waterForms->waters.end(); waterPtr != waterEnd; ++waterPtr)
    {
        if (*waterPtr != 0)
        {
            TESWaterForm_TryReleaseWaterMaterial(*waterPtr);
        }
    }

    NiObjectGarbage_ClearAll(0);
    ModelLoader_ClearUnusedModels(DAT_1458cee90, 1);

    count = 0x80;
    auto t3 = (uint8_t*)DAT_145a40070;
    base = t3 + 0x100;
    current = (uint8_t*)base + 0x13600;
    do
    {
        BSResource_EntryBucketQueue_Process(current, &base);
        --count;
    } while (count != 0);

    count = 0x80;
    auto t4 = (uint8_t*)DAT_145a077c8;
    base = t4 + 0x100;
    current = (uint8_t*)base + 0x14600;
    do
    {
        BSResource_EntryBucketQueue_Process_2(current, &base);
        --count;
    } while (count != 0);

    count = 0x80;
    base = (uint8_t*)DAT_145a1cc18 + 0x100;
    current = (uint8_t*)base + 0x22600;
    do
    {
        BSResource_EntryBucketQueue_Process_3(current, &base);
        --count;
    } while (count);

    BSFaceGenManager_ClearModelCache(DAT_1458d0880);

    count = 2;
    auto t1 = (int8_t*)DAT_1458d0790;
    base = t1 + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        BSResource_EntryBucketQueue_Process_4(current, &base);
        --count;
    } while (count != 0);

    count = 0x80;
    base = (uint8_t*)DAT_145a545b8 + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        BSResource_EntryBucketQueue_Process_5(current, &base);
        --count;
    } while (count != 0);

    count = 0x20;
    base = (uint8_t*)DAT_145975e20 + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        BSResource_EntryBucketQueue_Process_6(current, &base);
        --count;
    } while (count != 0);

    count = 0x20;
    auto t2 = (uint8_t*)DAT_1458cf070;
    base = t2 + 0x100;
    current = (bool*)base + 0x100600;
    do
    {
        --count;
        BSResource_EntryBucketQueue_Process_7(current, &base);
    } while (count != 0);

    count = 0x40;
    base = 0x100 + (uint8_t*)DAT_1458d0800;
    current = (uint8_t*)base + 0x22600;
    do
    {
        --count;
        BSResource_EntryBucketQueue_Process_8(current, &base);
    } while (0 != count);
}
}   // namespace f4m_140d541f0

// @f4 0x140d54410
// MemoryLevelManager::HasMemoryToFree   memorylevelmanager.cpp:350
namespace f4m_140d54420 {
class MemoryLevelManager {
public:
    bool HasMemoryToFree(bool abInIdle) const;
};

extern "C" void* tes_f;
extern "C" void* DAT_1458cee90;

extern "C" uint32_t NiObjectGarbage_GetCount();
extern "C" bool NiObjectGarbage_IsEmpty();
extern "C" bool DeferredDeleter_HasItemsToDelete();
extern "C" bool TES_HasCellToFree(void* obj);

struct MemoryGlobalState140d54420 {
    char pad[0x1308];
    bool flag;
};

// src: PC_PDB_2019 0x140d54420
bool MemoryLevelManager::HasMemoryToFree(bool abInIdle) const
{
    bool result = false;
    if (abInIdle) {
        if (NiObjectGarbage_GetCount() > 0xA)
            return true;
    }
    else if (!NiObjectGarbage_IsEmpty()) {
        return true;
    }

    if (DeferredDeleter_HasItemsToDelete())
        return true;
    if (TES_HasCellToFree(tes_f))
        return true;

    MemoryGlobalState140d54420* state = (MemoryGlobalState140d54420*)DAT_1458cee90;
    if (state->flag)
        result = true;
    return result;
}
}   // namespace f4m_140d54420

// @f4 0x140d54480
// MemoryLevelManager::BeginMemoryFree   memorylevelmanager.cpp:266
namespace f4m_140d54490 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438ccdd8;
extern uint32_t DAT_1438cce00;
extern uint64_t pIOManager;
extern uint8_t BSGraphics_gRenderer[];
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void IOManager_Pause(uint64_t);
void BSGraphics_Renderer_Lock(uint64_t);

void MemoryLevelManager_BeginMemoryFree(int64_t argument1,char *argument2,char argument3,char argument4)

{
  if ((argument4 != '\0') && (*(char *)(argument1 + 0x12) == '\0')) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    if (DAT_1438ccdd8 == 0) {
      IOManager_Pause((uint64_t)(pIOManager));
      argument2[1] = '\x01';
      goto finish;
    }
  }
  argument2[1] = '\0';
finish:
  if (argument3 != '\0') {
    BSGraphics_Renderer_Lock((uint64_t)(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer)));
  }
  *argument2 = argument3;
  return;
}
}   // namespace f4m_140d54490

// @f4 0x140d54500
// MemoryLevelManager::EndMemoryFree   memorylevelmanager.cpp:291
namespace f4m_140d54510 {
// Two flag bytes that select which globals get refreshed.  src: reasoned name
struct RefreshFlags {
    uint8_t refreshFirst;   // +0x00
    uint8_t refreshSecond;  // +0x01
};

// The first registration table.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];

// The second registration table pointer.  src: reasoned name
extern "C" void* pIOManager;

extern "C" void BSGraphics_Renderer_Unlock(void* table);
extern "C" void IOManager_Resume(void* table);

// Applies the requested registration refreshes.  src: reasoned name
void RefreshRegistrations(void* unused, RefreshFlags* flags)
{
    if (flags->refreshFirst != 0)
        BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);

    if (flags->refreshSecond != 0)
        IOManager_Resume(pIOManager);
}
}   // namespace f4m_140d54510

// @f4 0x140d54540
// <lambda_4f90e8c4255e9f274f25e3cef4f53f66>::operator()   memorylevelmanager.cpp:323
namespace f4m_140d54550 {
void TESWaterForm_TryReleaseWaterMaterial(void*, void*);

int lambda_4f90e8c4_op_call(void* apArg1, void* apArg2)
{
    TESWaterForm_TryReleaseWaterMaterial(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140d54550

// @f4 0x140d54560
// <lambda_4f90e8c4255e9f274f25e3cef4f53f66>::<helper_func_cdecl>   memorylevelmanager.cpp:326
namespace f4m_140d54570 {
void TESWaterForm_TryReleaseWaterMaterial();

int lambda_4f90e8c4()
{
    TESWaterForm_TryReleaseWaterMaterial();
    return 1;
}
}   // namespace f4m_140d54570

// @f4 0x140d545a0
// <lambda_d3eb841c3e175a4f328c90153b897dfc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d545b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d3eb841c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d545b0

// @f4 0x140d54620
// <lambda_9095820e3372887d9858ca7a94af5d6e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d54630 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9095820e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140d54630

// @f4 0x140d546a0
// <lambda_2c04ef273c5530a9d9215e736e2492c0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d546b0 {
extern unsigned char* DAT_1458d08a8;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2c04ef27_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d08a8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d546b0

// @f4 0x140d54730
// <lambda_a9205569a0276a7a0989771669a7747a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d54740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a9205569_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d54740

// @f4 0x140d54780
// <lambda_a9205569a0276a7a0989771669a7747a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d54790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a9205569(ManagedObject* const& object)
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
}   // namespace f4m_140d54790

// @f4 0x140d54820
// <lambda_f7c8d76cc94f2bf70a7db3aa7722c0d1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d54830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f7c8d76c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d54830

// @f4 0x140d54840
// <lambda_f7c8d76cc94f2bf70a7db3aa7722c0d1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d54850 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_f7c8d76c(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d54850

// @f4 0x140d54910
// <lambda_f92b361d1e893fbd24d358ef0fb5bdd8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d54920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f92b361d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d54920

// @f4 0x140d54960
// <lambda_f92b361d1e893fbd24d358ef0fb5bdd8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d54970 {
// lambda_f92b361d: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void BSResource_EntryDBBase_ForceLoadEntry_3(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* DAT_1458d08a8;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.BSResource_EntryDBBase_ForceLoadEntry_3(a_object);
        state = a_object->stateFlags;
    }
}

bool lambda_f92b361d(StatefulObject** a_object)
{
    QueueIfPending(*a_object, DAT_1458d08a8);
    return true;
}
}   // namespace f4m_140d54970

// @f4 0x140d54a00
// TESDataHandler::ForEachFormOfType<<lambda_4f90e8c4255e9f274f25e3cef4f53f66> >   tesdatahandler.h:413
namespace f4m_140d54a10 {
class TESForm;

void TESWaterForm_TryReleaseWaterMaterial(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::TESDataHandler_ForEachFormOfType(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            TESWaterForm_TryReleaseWaterMaterial(form);
        }
    }
}
}   // namespace f4m_140d54a10

// @f4 0x140d54a60
// BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,128>::Process<<lambda_0ad29ab3cd00   bsresourceentryqueue.h:275
namespace f4m_140d54a70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_2(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry(owner->context, node, index);
    }
}
}   // namespace f4m_140d54a70

// @f4 0x140d54b50
// BSResource::EntryBucketQueue<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,2>::Process<<lambda_14b3056fee3   bsresourceentryqueue.h:275
namespace f4m_140d54b60 {
// addr: 0x140d54b60
// src: PC_PDB_2019 0x140d54b60
// src: public symbol name, PC_PDB_2019 0x140d54b60

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock_140d54b60
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// BSResource::Entry
struct Entry_140d54b60
{
    uint8_t pad00[0x18];
    Entry_140d54b60* pNext;
};

// BSResource::EntryDBBase
class EntryDBBase_140d54b60
{
public:
    // ReleaseEntry
    void BSResource_EntryDBBase_ReleaseEntry_2(Entry_140d54b60* apEntry, uint32_t auiBucket);
};

// lambda capturing the database
struct Functor_140d54b60
{
    EntryDBBase_140d54b60* pDB;

    void operator()(Entry_140d54b60* apEntry, uint32_t auiBucket) const
    {
        pDB->BSResource_EntryDBBase_ReleaseEntry_2(apEntry, auiBucket);
    }
};

// BSResource::EntryQueue
struct EntryQueue_140d54b60
{
    BSNonReentrantSpinLock_140d54b60 kLock;
    Entry_140d54b60* pHead;
    Entry_140d54b60** ppTail;

    bool Pop(Entry_140d54b60*& arpEntry)
    {
        kLock.Lock();
        bool bResult;
        Entry_140d54b60* pEntry = pHead;
        if (pEntry)
        {
            arpEntry = pEntry;
            pHead = pEntry->pNext;
            pEntry->pNext = 0;
            bResult = true;
            if (!pHead)
                ppTail = &pHead;
        }
        else
            bResult = false;
        kLock.Unlock();
        return bResult;
    }
};

// BSResource::EntryBucketQueue
class EntryBucketQueue_140d54b60
{
public:
    void BSResource_EntryBucketQueue_Process_4(const Functor_140d54b60& aFunctor);

    EntryQueue_140d54b60 kQueues[2];
    volatile long uiCurrent;
};

void EntryBucketQueue_140d54b60::BSResource_EntryBucketQueue_Process_4(const Functor_140d54b60& aFunctor)
{
    uint32_t uiBucket;
    do
    {
        uiBucket = uiCurrent;
    } while ((uint32_t)_InterlockedCompareExchange(&uiCurrent, (uiBucket - 1) & 1, uiBucket) != uiBucket);

    EntryQueue_140d54b60& kQueue = kQueues[uiBucket];
    Entry_140d54b60* pEntry = 0;
    while (kQueue.Pop(pEntry))
        aFunctor(pEntry, uiBucket);
}
}   // namespace f4m_140d54b60

// @f4 0x140d54c40
// BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,128>::Process<<lambda_8ae753ca54d2bf   bsresourceentryqueue.h:275
namespace f4m_140d54c50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_3(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_3(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_3(owner->context, node, index);
    }
}
}   // namespace f4m_140d54c50

// @f4 0x140d54d30
// BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CA   bsresourceentryqueue.h:275
namespace f4m_140d54d40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_4(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_5(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_4(owner->context, node, index);
    }
}
}   // namespace f4m_140d54d40

// @f4 0x140d54e20
// BSResource::EntryBucketQueue<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB:   bsresourceentryqueue.h:275
namespace f4m_140d54e30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_5(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_6(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_5(sink->target, node, index);
    }
}
}   // namespace f4m_140d54e30

// @f4 0x140d54f10
// BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,128>::Process<<lambda_f9a5821f606be437bb   bsresourceentryqueue.h:275
namespace f4m_140d54f20 {
// A resource name is three dwords.  src: PDB 1.10.155
struct ResourceID {
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// Common part of every resource entry.  src: PDB 1.10.155
struct EntryBase {
    ResourceID nameId;
    unsigned int ctrl;
    void* stream;
};

// An entry waiting to be released.  src: PDB 1.10.155
struct ReleaseEntry {
    EntryBase base;
    ReleaseEntry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    unsigned int reserved;
    ReleaseEntry* pHead;
    ReleaseEntry** ppTail;
};

// 128 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue buckets[128];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall BSResource_EntryDBBase_ReleaseEntry_6(void* database, ReleaseEntry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall BSResource_EntryBucketQueue_Process(EntryBucketQueue* queue, void** database)
{
    unsigned int step;
    for (;;)
    {
        step = queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x7F), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->buckets[step];
    ReleaseEntry* entry = nullptr;
    ReleaseEntry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        ReleaseEntry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0L);

        if (tookEntry == 0)
            break;

        BSResource_EntryDBBase_ReleaseEntry_6(*database, entry, step);
    }
}
}   // namespace f4m_140d54f20

// @f4 0x140d55020
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_140d55030 {
void BSResource_EntryBucketQueue_Process_6(void* owner, void* value);

void BSResource_EntryDBBase_FlushReleaseQueue(void* owner)
{
    void* saved = owner;
    BSResource_EntryBucketQueue_Process_6((char*)owner + 0x2600, &saved);
}
}   // namespace f4m_140d55030

// @f4 0x140d55040
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_140d55050 {
extern "C" void BSResource_EntryBucketQueue_Process_6(void* target, void** pptr);

struct _140d55050_Inner {
    uint8_t arr[0x2600];
    uint64_t target;
};

struct _140d55050_Obj {
    uint8_t pad00[0x100];
    _140d55050_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_140d55050(_140d55050_Obj* self, bool all) {
    if (all) {
        _140d55050_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            BSResource_EntryBucketQueue_Process_6(&p->target, &ptr);
        }
    } else {
        _140d55050_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_6(&p->target, &ptr);
    }
}
}   // namespace f4m_140d55050

// @f4 0x140d550c0
// BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTra   bsresourceentryqueue.h:71
namespace f4m_140d550d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Node_140d550d0
{
    char pad00[0x18];
    Node_140d550d0* next;       // 0x18
};

struct Queue_140d550d0
{
    bool BSResource_EntryQueue_Pop(Node_140d550d0** out);

    volatile long lock;         // 0x00
    char pad04[4];
    Node_140d550d0* head;       // 0x08
    Node_140d550d0** tail;      // 0x10
};

bool Queue_140d550d0::BSResource_EntryQueue_Pop(Node_140d550d0** out)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool result;
    Node_140d550d0* node = head;
    if (node)
    {
        *out = node;
        head = node->next;
        node->next = 0;
        result = true;
        if (!head)
            tail = &head;
    }
    else
    {
        result = false;
    }
    _mm_mfence();
    _InterlockedExchange(&lock, 0);
    return result;
}
}   // namespace f4m_140d550d0

// @f4 0x142aa3380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa3390 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa3390

// @f4 0x142aa3390
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa33a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa33a0

// @f4 0x142aa33a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_142aa33b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa33b0

// @f4 0x142aa33b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_142aa33c0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa33c0

// @f4 0x142aa33c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa33d0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa33d0

// @f4 0x142aa33d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa33e0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa33e0

// @f4 0x142aa33e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_142aa33f0 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142aa33f0

// @f4 0x142aa33f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa3400 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142aa3400

// @f4 0x142aa3400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_142aa3410 {
void destroy_MaxKeyValue_9();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_9()
{
    atexit_f(destroy_MaxKeyValue_9);
}
}   // namespace f4m_142aa3410

// @f4 0x142aa3410
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa3420 {
void destroy_MaxKeyValue_10();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_10()
{
    atexit_f(destroy_MaxKeyValue_10);
}
}   // namespace f4m_142aa3420

// @f4 0x142aa3420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa3430 {
void destroy_MaxKeyValue_11();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_11()
{
    atexit_f(destroy_MaxKeyValue_11);
}
}   // namespace f4m_142aa3430

// @f4 0x142aa3430
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa3440 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa3440

// @f4 0x142aa34a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa34b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa34b0

// @f4 0x142aa36a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa36b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac6414;
extern float DAT_145ac6418;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac6414 = fBS2HkScaleSC_f;
	DAT_145ac6418 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa36b0

// @f4 0x142aa36d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa36e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac6404;
extern float DAT_145ac6408;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac6404 = fHk2BSScaleSC;
	DAT_145ac6408 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa36e0

// @f4 0x142bdc170
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdc180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdc180

// @f4 0x142bdc180
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142bdc190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdc190

// @f4 0x142bdc190
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bdc1a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdc1a0

// @f4 0x142bdc1a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142bdc1b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdc1b0

// @f4 0x142bdc1b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bdc1c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdc1c0

// @f4 0x142bdc1c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdc1d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdc1d0

// @f4 0x142bdc1d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142bdc1e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bdc1e0

// @f4 0x142bdc1e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bdc1f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bdc1f0

// @f4 0x142bdc1f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142bdc200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bdc200

// @f4 0x142bdc200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdc210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bdc210

// @f4 0x142bdc210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdc220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bdc220
