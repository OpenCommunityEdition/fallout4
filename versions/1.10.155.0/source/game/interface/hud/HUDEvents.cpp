#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140a2def0
// ShowHUDMessageEvent::ShowHUDMessageEvent   hudevents.cpp:30
namespace f4m_140a2df00 {
extern "C" void BSFixedString_ctor(void* self, const char* str);

struct Cls_140a2df00 {
    void* field00;
    void* field08;
    uint8_t field10;
    uint8_t field11;
    uint8_t field12;
};

extern "C" Cls_140a2df00* ShowHUDMessageEvent_ctor(Cls_140a2df00* self, const char* a, const char* b, uint8_t c, uint8_t d, uint8_t e)
{
    BSFixedString_ctor(self, a);
    BSFixedString_ctor(&self->field08, b);
    self->field11 = d;
    self->field10 = c;
    self->field12 = e;
    return self;
}
}   // namespace f4m_140a2df00

// @f4 0x140a2df50
// ThrottleMessageData::ThrottleMessageData   hudevents.cpp:37
namespace f4m_140a2df60 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_ctor_2(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
extern uint32_t DAT_143761c10;  // the current tick count, in milliseconds

// src: reasoned name. A named timer: its name, two times in seconds and a started flag.
struct NamedTimer {
    PooledStringHandle name;  // 00
    float start;              // 08
    float last;               // 0C
    bool started;             // 10
};

// src: reasoned name. Names the timer and starts it at the current time.
NamedTimer* ThrottleMessageData_ctor(NamedTimer* timer, const char* name)
{
    BSFixedString_ctor_2(&timer->name, name);
    float now = (float)(uint64_t)DAT_143761c10 * 0.001f;
    timer->started = true;
    timer->start = now;
    timer->last = now;
    return timer;
}
}   // namespace f4m_140a2df60

// @f4 0x140a2dfa0
// ThrottleMessageData::ThrottleMessageData   hudevents.cpp:44
namespace f4m_140a2dfb0 {
// src: reasoned name. A name with a pair of equal floats and a flag.
struct NamedScale {
    void* name;     // 00
    float first;    // 08
    float second;   // 0C
    bool present;   // 10
};

extern float DAT_142c4b194;  // the scale per unit

void BSFixedString_ctor_2(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name, scales the count into both floats and marks
// the value present; returns the object.
NamedScale* ThrottleMessageData_ctor_2(NamedScale* object, const void* source, uint32_t count)
{
    BSFixedString_ctor_2(&object->name, source);
    object->present = true;
    float scaled = static_cast<float>(count) * DAT_142c4b194;
    object->first = scaled;
    object->second = scaled;
    return object;
}
}   // namespace f4m_140a2dfb0

// @f4 0x140a2e000
// <lambda_a23e9f018ae3a3a57dfcb1deaeb18dfc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2e010 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_a23e9f01_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e010

// @f4 0x140a2e080
// <lambda_1ac5cfe51b1974f62c85cb214eeb51ee>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2e090 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_1ac5cfe5_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e090

// @f4 0x140a2e110
// <lambda_0bec3b8c6a6d6b33f42b855d694b3d33>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2e120 {
struct ResourceEntry
{
    void* unk00;
    uint32_t unk08;
    volatile uint32_t flags;

    uint32_t GetState() const { return flags & 0x70000000; }
};

struct ResourceLoader
{
    void BSResource_EntryDBBase_ForceLoadEntry(ResourceEntry* entry);
};

struct ResourceManager
{
    // The loader is embedded at +0x100; the fields before it are not used here.
    ResourceLoader* GetLoader() { return reinterpret_cast<ResourceLoader*>(reinterpret_cast<uint8_t*>(this) + 0x100); }

    // Hands the entry to the loader and returns the entry's resulting state.
    uint32_t Process(ResourceEntry* entry)
    {
        GetLoader()->BSResource_EntryDBBase_ForceLoadEntry(entry);
        return entry->GetState();
    }
};

extern ResourceManager* DAT_1438ccfd0;

struct PendingVisitor
{
    bool lambda_0bec3b8c_op_call(ResourceEntry*& entry);
};

// Visitor step: entries in state 1 or 2 are handed to the manager's loader; always continues.
bool PendingVisitor::lambda_0bec3b8c_op_call(ResourceEntry*& entry)
{
    ResourceEntry* current = entry;
    ResourceManager* manager = DAT_1438ccfd0;
    uint32_t state = current->GetState();
    if (state == 0x10000000 || state == 0x20000000)
        manager->Process(current);
    return true;
}
}   // namespace f4m_140a2e120

// @f4 0x140a2e160
// <lambda_0bec3b8c6a6d6b33f42b855d694b3d33>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2e170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0bec3b8c(ManagedObject* const& object)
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
}   // namespace f4m_140a2e170

// @f4 0x140a2e1e0
// <lambda_897fbd0c089601341016266cbb8d4fa2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2e1f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_897fbd0c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a2e1f0

// @f4 0x140a2e200
// <lambda_897fbd0c089601341016266cbb8d4fa2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2e210 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_897fbd0c(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a2e210

// @f4 0x142a79ca0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a79cb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a79cb0

// @f4 0x142bc8920
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8930 {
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
}   // namespace f4m_142bc8930
