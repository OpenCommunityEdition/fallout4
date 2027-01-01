#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140e8fe70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e8fe80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e8fe80

// @f4 0x140e8fec0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e8fed0 {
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
}   // namespace f4m_140e8fed0

// @f4 0x140e90020
// BGSPlayerMusicChanger::ProcessEvent   bgsplayermusicchanger.cpp:78
namespace f4m_140e90030 {
struct HandleObject_140e90030
{
    virtual ~HandleObject_140e90030();
    virtual void DeleteThis();
    long references;
    void release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Ref_140e90030
{
    char pad00[0x20];
    HandleObject_140e90030 handle;
};


struct Info_140e90030
{
    char pad00[0x20];
    char data20[8];
    uint8_t flags28;            // 0x28
};

struct Request_140e90030
{
    void* target;               // 0x00
    uint32_t kind;              // 0x08
    char pad0c[4];
    const char* name;           // 0x10
};

extern const char DAT_142c4bb83[];

void BSPointerHandleManagerInterface_GetSmartPointer(void* handle, Ref_140e90030** out);
Info_140e90030* BGSAudio_QDeathMusic();
void BSMusicEvent_ProcessEvent(Request_140e90030* req);

struct Sink_140e90030
{
    virtual void Slot0();
    virtual int BGSPlayerMusicChanger_ProcessEvent(void* event);
    Ref_140e90030* actor;       // 0x08
};

int Sink_140e90030::BGSPlayerMusicChanger_ProcessEvent(void* event)
{
    Ref_140e90030* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(event, &ref);
    Ref_140e90030* a = actor;
    Ref_140e90030* r = ref;
    if (a && a == r)
    {
        Info_140e90030* info = BGSAudio_QDeathMusic();
        if (info && (info->flags28 & 1))
        {
            Request_140e90030 req;
            req.kind = 0;
            req.target = info->data20;
            req.name = DAT_142c4bb83;
            BSMusicEvent_ProcessEvent(&req);
        }
    }
    if (r)
        r->handle.release();
    return 0;
}
}   // namespace f4m_140e90030

// @f4 0x140e900c0
// BGSPlayerMusicChanger::SetPlayer   bgsplayermusicchanger.cpp:35
namespace f4m_140e900d0 {
extern "C" void BSTEventSource_RegisterSink(void* self, void* arg);
extern "C" void BSTEventSource_RegisterSink_2(void* self, void* arg);

extern "C" void BGSPlayerMusicChanger_SetPlayer(void* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(arg);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = arg;
    BSTEventSource_RegisterSink(p + 0x4C8, self);
    BSTEventSource_RegisterSink_2(p + 0x520, reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_140e900d0

// @f4 0x140e90110
// BGSPlayerMusicChanger::Revert   bgsplayermusicchanger.cpp:105
namespace f4m_140e90120 {
// Description passed with the release request.
extern char DAT_142c4bb83[];

// Arguments of the release callback.
struct ReleaseArgs
{
    void* object;   // +0x00
    int reason;     // +0x08
    void* info;     // +0x10
};

void BSMusicEvent_ProcessEvent(ReleaseArgs* args);

// Object whose owned pointer is cleared by this function.
struct Owner
{
    char reserved[0x18];
    void* owned;    // +0x18
};

void BGSPlayerMusicChanger_Revert(Owner* owner)
{
    void* target = owner->owned;
    if (target) {
        ReleaseArgs args;
        args.object = (char*)target + 0x20;
        args.reason = 2;
        args.info = DAT_142c4bb83;
        BSMusicEvent_ProcessEvent(&args);
        owner->owned = 0;
    }
}
}   // namespace f4m_140e90120

// @f4 0x140e90160
// BGSPlayerMusicChanger::SaveGame   bgsplayermusicchanger.cpp:116
namespace f4m_140e90170 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned __int64, unsigned int);

void BGSPlayerMusicChanger_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSSaveGameBuffer_SaveFormID(auiArg1, apThis->u18, 0);
}
}   // namespace f4m_140e90170

// @f4 0x140e90180
// BGSPlayerMusicChanger::LoadGame   bgsplayermusicchanger.cpp:123
namespace f4m_140e90190 {
extern "C" void BGSLoadGameBuffer_LoadFormID(void* self, void* out);
extern "C" void* TESForm_GetFormByNumericID(uint32_t handle);
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void BSMusicEvent_ProcessEvent(void* self);
extern "C" uint8_t DAT_142c4bb83;
extern "C" uint8_t DAT_1436d1390;
extern "C" uint8_t DAT_1436cb140;

struct Cls_140e90190 {
    uint8_t unk00[0x18];
    void* unk18;
};

struct Ref_140e90190 {
    uint8_t unk00[0x20];
};

extern "C" void BGSPlayerMusicChanger_LoadGame(Cls_140e90190* self, void* arg)
{
    uint32_t handle = 0;
    BGSLoadGameBuffer_LoadFormID(arg, &handle);
    void* obj = TESForm_GetFormByNumericID(handle);
    void* cast = RTDynamicCast(obj, nullptr, &DAT_1436cb140, &DAT_1436d1390, 0);
    void* rbx = cast;
    void* old = self->unk18;
    if (old != rbx) {
        void* a;
        if (old != nullptr) {
            a = reinterpret_cast<uint8_t*>(old) + 0x20;
        } else {
            a = nullptr;
        }
        uint8_t* rbp = &DAT_142c4bb83;
        uint8_t buf[0x20];
        *reinterpret_cast<void**>(buf) = a;
        *reinterpret_cast<uint32_t*>(buf + 8) = 2;
        *reinterpret_cast<void**>(buf + 0x10) = rbp;
        BSMusicEvent_ProcessEvent(buf);
        void* b;
        if (rbx != nullptr) {
            b = reinterpret_cast<uint8_t*>(rbx) + 0x20;
        } else {
            b = nullptr;
        }
        *reinterpret_cast<void**>(buf) = b;
        *reinterpret_cast<uint32_t*>(buf + 8) = 0;
        *reinterpret_cast<void**>(buf + 0x10) = rbp;
        BSMusicEvent_ProcessEvent(buf);
        self->unk18 = rbx;
    }
}
}   // namespace f4m_140e90190

// @f4 0x140e90260
// <lambda_60cd2542fd6fe1b93426c5d7394b95f8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e90270 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_60cd2542_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e90270

// @f4 0x140e902e0
// <lambda_7278915a221f575d87cae4c783cc4e1f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e902f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7278915a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e902f0

// @f4 0x140e90370
// <lambda_03c74f574661ea553f749c5a6464f294>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e90380 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_03c74f57_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e90380

// @f4 0x140e90390
// <lambda_03c74f574661ea553f749c5a6464f294>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e903a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_03c74f57(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e903a0

// @f4 0x140e903e0
// <lambda_ae169a77c6b1ebf7df6461a73efb9afe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e903f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ae169a77_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e903f0

// @f4 0x140e90430
// <lambda_ae169a77c6b1ebf7df6461a73efb9afe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e90440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ae169a77(ManagedObject* const& object)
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
}   // namespace f4m_140e90440

// @f4 0x140e90500
// Find<BSTEventSink<BGSActorDeathEvent> *,ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent> *,BSTEventSink<BGSActorDeathEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BGSActorDeathEvent> *>   bstarrayalg.h:197
namespace f4m_140e90510 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_f(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140e90510

// @f4 0x140e90550
// Find<BSTEventSink<BGSActorDeathEvent> *,BSTArrayHeapAllocator,BSTEventSink<BGSActorDeathEvent> *>   bstarrayalg.h:220
namespace f4m_140e90560 {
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
}   // namespace f4m_140e90560

// @f4 0x140e905a0
// IsInArray<BSTEventSink<BGSActorDeathEvent> *,ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent> *,BSTEventSink<BGSActorDeathEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BGSActorDeathEvent> *>   bstarrayalg.h:305
namespace f4m_140e905b0 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent>*, BSTEventSink<BGSActorDeathEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSActorDeathEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSActorDeathEvent* a, const BSTEventSinkBGSActorDeathEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBGSActorDeathEventPtrArray& array, BSTEventSinkBGSActorDeathEvent*& key, BSTEventSinkBGSActorDeathEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSActorDeathEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e905b0

// @f4 0x140e90600
// IsInArray<BSTEventSink<BGSActorDeathEvent> *,BSTArrayHeapAllocator,BSTEventSink<BGSActorDeathEvent> *>   bstarrayalg.h:310
namespace f4m_140e90610 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSActorDeathEventPtrArray& array, BSTEventSinkBGSActorDeathEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSActorDeathEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e90610

// @f4 0x140e90680
// BSTArray<BSTEventSink<BGSActorDeathEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140e90690 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140e90690

// @f4 0x140e906e0
// BSTArray<BSTEventSink<BGSActorDeathEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140e906f0 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSActorDeathEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSActorDeathEvent*));
}
}   // namespace f4m_140e906f0

// @f4 0x140e90730
// BSTArray<BSTEventSink<BGSActorDeathEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140e90740 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSActorDeathEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSActorDeathEvent*));
}
}   // namespace f4m_140e90740

// @f4 0x140e90760
// BSTEventSource<BGSActorDeathEvent>::RegisterSink   bstevent.h:131
namespace f4m_140e90770 {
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
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140e90770

// @f4 0x140e90910
// BSTArray<BSTEventSink<BGSActorDeathEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140e90920 {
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
}   // namespace f4m_140e90920

// @f4 0x142aa9230
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa9240 {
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
}   // namespace f4m_142aa9240

// @f4 0x142aa9260
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa9270 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa9270

// @f4 0x142aa9270
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa9280 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa9280

// @f4 0x142aa9280
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa9290 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa9290

// @f4 0x142aa9290
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa92a0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa92a0

// @f4 0x142aa92a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa92b0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa92b0

// @f4 0x142aa92b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa92c0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa92c0

// @f4 0x142aa92c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa92d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa92d0

// @f4 0x142aa92e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa92f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa92f0

// @f4 0x142aa9300
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa9310 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa9310

// @f4 0x142aa9310
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa9320 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa9320

// @f4 0x142aa9330
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa9340 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa9340

// @f4 0x142aa9350
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa9360 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa9360

// @f4 0x142aa9370
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa9380 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa9380

// @f4 0x142aa9390
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa93a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac7a54;
extern float DAT_145ac7a58;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac7a54 = fBS2HkScaleSC_f;
	DAT_145ac7a58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa93a0

// @f4 0x142aa93c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa93d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac7a44;
extern float DAT_145ac7a48;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac7a44 = fHk2BSScaleSC;
	DAT_145ac7a48 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa93d0

// @f4 0x142bdfed0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdfee0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct HandleEntry_142bdfee0
{
    uint32_t           handle;    // 0x00
    BSHandleRefObject* reference; // 0x08
};

extern HandleEntry_142bdfee0 BSPointerHandleManager_HandleEntries[0x200000];

// Runs at exit: releases the reference held by every entry of the handle table, last entry first.
void destroy_HandleEntries()
{
    HandleEntry_142bdfee0* entry = &BSPointerHandleManager_HandleEntries[0x200000];
    for (int32_t i = 0x1FFFFF; i >= 0; --i)
    {
        --entry;
        BSHandleRefObject* reference = entry->reference;
        if (reference)
        {
            if (((_InterlockedExchangeAdd(&reference->refCount, -1) - 1) & 0x3FF) == 0)
            {
                reference->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_142bdfee0

// @f4 0x142bdff30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdff40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdff40

// @f4 0x142bdff40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bdff50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdff50

// @f4 0x142bdff50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdff60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdff60

// @f4 0x142bdff60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdff70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdff70

// @f4 0x142bdff70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdff80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdff80
