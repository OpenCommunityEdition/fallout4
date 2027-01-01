#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140a2e2d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2e2e0 {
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

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e2e0

// @f4 0x140a2e320
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2e330 {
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
}   // namespace f4m_140a2e330

// @f4 0x140a2e500
// HUDExperienceMeter::~HUDExperienceMeter   hudexperiencemeter.cpp:41
namespace f4m_140a2e510 {
extern "C" void* DAT_142d156f8;
extern "C" void* DAT_142d15748;
extern "C" void* DAT_142d156e0;
extern "C" void* DAT_142d156c8;
extern "C" void* DAT_145a61110;
extern "C" void BSTEventSource_UnregisterSink(void* self, void* sink);
extern "C" void BSGFxShaderFXTarget_dtor(void* self);
extern "C" void HUDComponentBase_dtor(void* self);

struct Cls_140a2e510 {
    uint8_t unk00[0x50];
    uint8_t unk50[0x1a8];
    uint8_t unk1f8[0x60];
    uint8_t unk258[0x60];
    uint8_t unk2b8[0x50];
    uint8_t unk308[0xb0];
    uint8_t unk3b8[0x14];
    uint8_t unk3cc;
};

extern "C" void HUDExperienceMeter_dtor(Cls_140a2e510* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142d156f8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x50) = &DAT_142d15748;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3b8) = &DAT_142d156e0;
    void* rcx = DAT_145a61110;
    if (rcx != nullptr) {
        BSTEventSource_UnregisterSink(reinterpret_cast<uint8_t*>(rcx) + 0x10, reinterpret_cast<uint8_t*>(self) + 0x3b8);
    }
    if (self->unk3cc != 0) {
        self->unk3cc = 0;
    }
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3b8) = &DAT_142d156c8;
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x308);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x258);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x1a8);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0xf8);
    HUDComponentBase_dtor(self);
}
}   // namespace f4m_140a2e510

// @f4 0x140a2e8a0
// <lambda_013b96c52065e8d62955b8765781d534>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2e8b0 {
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
bool lambda_013b96c5_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e8b0

// @f4 0x140a2e920
// <lambda_69f812a30fb672c5436626776960ebe7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2e930 {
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

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_69f812a3_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e930

// @f4 0x140a2e9b0
// <lambda_b1e2890bd6e0fdeefcc320d468bff287>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2e9c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b1e2890b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a2e9c0

// @f4 0x140a2e9d0
// <lambda_b1e2890bd6e0fdeefcc320d468bff287>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2e9e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_b1e2890b(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a2e9e0

// @f4 0x140a2ea20
// <lambda_f0d0df917dc272e19fd978412f619579>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2ea30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a2ea30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a2ea30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a2ea30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a2ea30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_f0d0df91_op_call(void* context, Entry140a2ea30** item)
{
    EntryManager140a2ea30* manager = DAT_1438ccfd0;
    Entry140a2ea30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a2ea30

// @f4 0x140a2ea70
// <lambda_f0d0df917dc272e19fd978412f619579>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2ea80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f0d0df91(ManagedObject* const& object)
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
}   // namespace f4m_140a2ea80

// @f4 0x140a2eb50
// Find<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<Experienc   bstarrayalg.h:197
namespace f4m_140a2eb60 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a2eb60

// @f4 0x140a2eba0
// Find<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *>   bstarrayalg.h:220
namespace f4m_140a2ebb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a2ebb0

// @f4 0x140a2ebf0
// Find<BSTEventSink<ExperienceMeterDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTEventSink<ExperienceMeterDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Experienc   bstarrayalg.h:197
namespace f4m_140a2ec00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_3(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a2ec00

// @f4 0x140a2ec40
// Find<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<ExperienceMeterDisplayEvent> *>   bstarrayalg.h:220
namespace f4m_140a2ec50 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_4(void* const& key) const;
};

uint32_t PointerArray::Find_4(void* const& key) const
{
    uint32_t position = UINT32_MAX;
    const uint32_t length = count;
    for (uint32_t index = 0; index < length; ++index)
    {
        if (position != UINT32_MAX)
            break;
        if (entries[index] == key)
            position = index;
    }
    return position;
}
}   // namespace f4m_140a2ec50

// @f4 0x140a2ec90
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a2eca0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61190;   // the static object
extern LazyResult* DAT_145a61118;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a61118) {
        DAT_145a61118 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61190, argument);
    }
}
}   // namespace f4m_140a2eca0

// @f4 0x140a2ecc0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a2ecd0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61120;   // the static object
extern LazyResult* DAT_145a61110;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a61110) {
        DAT_145a61110 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61120, argument);
    }
}
}   // namespace f4m_140a2ecd0

// @f4 0x140a2ecf0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<Experien   bstsingleton.h:111
namespace f4m_140a2ed00 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61190;   // the static object
extern LazyResult* DAT_145a61118;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a61118) {
        DAT_145a61118 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61190, argument);
    }
}
}   // namespace f4m_140a2ed00

// @f4 0x140a2ed20
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> > > >::InitSDM<BSTGloba   bstsingleton.h:111
namespace f4m_140a2ed30 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61120;   // the static object
extern LazyResult* DAT_145a61110;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a61110) {
        DAT_145a61110 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61120, argument);
    }
}
}   // namespace f4m_140a2ed30

// @f4 0x140a2ed50
// IsInArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<Expe   bstarrayalg.h:305
namespace f4m_140a2ed60 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2ed60

// @f4 0x140a2edb0
// IsInArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *>   bstarrayalg.h:310
namespace f4m_140a2edc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2edc0

// @f4 0x140a2ee10
// IsInArray<BSTEventSink<ExperienceMeterDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTEventSink<ExperienceMeterDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Expe   bstarrayalg.h:305
namespace f4m_140a2ee20 {
// Private type for IsInArray_3 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_3(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140a2ee20

// @f4 0x140a2ee70
// IsInArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<ExperienceMeterDisplayEvent> *>   bstarrayalg.h:310
namespace f4m_140a2ee80 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_4(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2ee80

// @f4 0x140a2eed0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >   bstglobalevent.h:86
namespace f4m_140a2eee0 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a61118;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a61190[];

Singleton* BSTGlobalEvent_EventSource_ctor(void* source, void* descriptor);
void* BSTEventSource_Notify(void* object, void* context);

void* BSTGlobalEvent_Notify(void* context)
{
    Singleton* singleton = DAT_145a61118;
    if (singleton == NULL)
    {
        singleton = BSTGlobalEvent_EventSource_ctor(DAT_145a61190, &DAT_1458cec18->unknown010);
        DAT_145a61118 = singleton;
    }
    return BSTEventSource_Notify(&singleton->unknown010, context);
}
}   // namespace f4m_140a2eee0

// @f4 0x140a2ef90
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a2efa0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a2efa0

// @f4 0x140a2efb0
// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a2efc0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a2efc0

// @f4 0x140a2f000
// BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >   bstevent.h:126
namespace f4m_140a2f010 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a2f010 {
public:
    BSTEventSource_140a2f010();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a2f010::BSTEventSource_140a2f010() : notifying(false)
{
}
}   // namespace f4m_140a2f010

// @f4 0x140a2f070
// BSTEventSource<ExperienceMeterDisplayEvent>::BSTEventSource<ExperienceMeterDisplayEvent>   bstevent.h:126
namespace f4m_140a2f080 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a2f080 {
public:
    BSTEventSource_140a2f080();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a2f080::BSTEventSource_140a2f080() : notifying(false)
{
}
}   // namespace f4m_140a2f080

// @f4 0x140a2f200
// BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTValueEventSink<ExperienceMeterDisplayEvent>   bstvalueevent.h:192
namespace f4m_140a2f210 {
// vtable of BSTValueEventSink<ExperienceMeterDisplayEvent> (src: RTTI)
extern const void* const DAT_142d156e0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a2f210 {
    const void* const* vtable;
    SinkVtableSlot140a2f210() : vtable(DAT_142d156e0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a2f210 {
    bool value;
    SinkFlag140a2f210() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a2f210 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a2f210() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<ExperienceMeterDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ExperienceMeterDisplayEvent {
public: // members
    BSTValueEventSink_ExperienceMeterDisplayEvent();

    SinkVtableSlot140a2f210 vtable;
    uint8_t value[12];
    SinkFlag140a2f210 hasValue;
    uint8_t pad15[3];
    SinkFlag140a2f210 pending;
    uint8_t pad19[3];
    SinkLock140a2f210 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a61110;
extern char* DAT_145a61118;
extern uint8_t DAT_145a61120[];
extern uint8_t DAT_145a61190[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink(void* source, BSTValueEventSink_ExperienceMeterDisplayEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_ExperienceMeterDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ExperienceMeterDisplayEvent> (registers with the value event source)
BSTValueEventSink_ExperienceMeterDisplayEvent::BSTValueEventSink_ExperienceMeterDisplayEvent()
{
    char* source = DAT_145a61110;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_2(DAT_145a61120, DAT_1458cec18 + 0x10);
        DAT_145a61110 = source;
    }
    BSTEventSource_RegisterSink(source + 0x10, this);
    BSTValueEventSink_ExperienceMeterDisplayEvent* self = this;
    char* requests = DAT_145a61118;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor(DAT_145a61190, DAT_1458cec18 + 0x10);
        DAT_145a61118 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140a2f210

// @f4 0x140a2f480
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a2f490 {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a2f490

// @f4 0x140a2f4c0
// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a2f4d0 {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a2f4d0

// @f4 0x140a2f530
// BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::~BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >
namespace f4m_140a2f540 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a2f540

// @f4 0x140a2f5d0
// BSTEventSource<ExperienceMeterDisplayEvent>::~BSTEventSource<ExperienceMeterDisplayEvent>
namespace f4m_140a2f5e0 {
extern void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct HeapArray140a2f5e0 {
    ~HeapArray140a2f5e0()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ArrayOwner140a2f5e0 {
public:
    ~ArrayOwner140a2f5e0() throw();

    void* unk00;
    HeapArray140a2f5e0 first;
    HeapArray140a2f5e0 second;
    HeapArray140a2f5e0 third;
};

// src: reasoned name (destroys the three member arrays)
ArrayOwner140a2f5e0::~ArrayOwner140a2f5e0() throw()
{
}
}   // namespace f4m_140a2f5e0

// @f4 0x140a2f6e0
// BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink<ExperienceMeterDisplayEvent>   bstvalueevent.h:201
namespace f4m_140a2f6f0 {
template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ExperienceMeterDisplayEvent): the event, seen only as its 0xc bytes.
class ExperienceMeterDisplayEvent {
public:
    char unk[0xc];
};

struct LazyResult;
extern LazyResult* DAT_145a61110;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// src: reasoned name. Forgets a sink's kept value as it goes out of scope.
struct KeptValueForget {
    ~KeptValueForget()
    {
        if (*present) {
            *present = false;
        }
    }

    bool* present;
};

// Takes the sink off the value source; the kept value is forgotten last.
template <>
inline BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink()
{
    KeptValueForget forget = { &hasValue };
    if (DAT_145a61110) {
        BSTEventSource_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<ExperienceMeterDisplayEvent>*>(DAT_145a61110)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<ExperienceMeterDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSink_dtor(BSTValueEventSink<ExperienceMeterDisplayEvent>* sink)
{
    sink->BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a2f6f0

// @f4 0x140a2f730
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::~EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >
namespace f4m_140a2f740 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61118;

struct EventSource140a2f740 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a2f740::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a61118 = NULL;
}
}   // namespace f4m_140a2f740

// @f4 0x140a2f760
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>::~EventSource<ExperienceMeterDisplayEvent>
namespace f4m_140a2f770 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61110;

struct EventSource140a2f770 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a2f770::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a61110 = NULL;
}
}   // namespace f4m_140a2f770

// @f4 0x140a2f860
// BSTEventSink<ExperienceMeterDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a2f870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ExperienceMeterDisplayEvent;

// src: RTTI (BSTEventSink<ExperienceMeterDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<ExperienceMeterDisplayEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a2f870

// @f4 0x140a2f8b0
// BSTValueEventSink<ExperienceMeterDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a2f8c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ExperienceMeterDisplayEvent): the event, seen only as its 0xc bytes.
class ExperienceMeterDisplayEvent {
public:
    char unk[0xc];
};

struct LazyResult;
extern LazyResult* DAT_145a61110;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink()
{
    if (DAT_145a61110) {
        BSTEventSource_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<ExperienceMeterDisplayEvent>*>(DAT_145a61110)->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ExperienceMeterDisplayEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ExperienceMeterDisplayEvent>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<ExperienceMeterDisplayEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a2f8c0

// @f4 0x140a2f940
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a2f950 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a61118;

struct EventSource140a2f950 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a2f950* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a2f950* EventSource140a2f950::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a61118 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a2f950

// @f4 0x140a2f9b0
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a2f9c0 {
extern void* DAT_145a61110;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void BSTEventSource_dtor_2(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_dtor_2(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a61110 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a2f9c0

// @f4 0x140a2fa20
// HUDExperienceMeter::`scalar deleting destructor'
namespace f4m_140a2fa30 {
void HUDExperienceMeter_dtor(void* object);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor: runs the destructor, then returns the block to the pool)
void* PooledObject140a2fa30_DeletingDestructor(void* object, unsigned int flags)
{
    HUDExperienceMeter_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a2fa30

// @f4 0x140a2fa80
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a2fa90 {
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
}   // namespace f4m_140a2fa90

// @f4 0x140a2fae0
// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a2faf0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a2faf0

// @f4 0x140a2fb40
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a2fb50 {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent*));
}
}   // namespace f4m_140a2fb50

// @f4 0x140a2fb80
// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a2fb90 {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExperienceMeterDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExperienceMeterDisplayEvent*));
}
}   // namespace f4m_140a2fb90

// @f4 0x140a2fbc0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2fbd0 {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2fbd0

// @f4 0x140a2fbf0
// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2fc00 {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2fc00

// @f4 0x140a2fc30
// BSTValueEventSink<ExperienceMeterDisplayEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a2fc40 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct ExperienceMeterDisplayData {
    uint32_t XPAmount;
    float ProgressPercent;
    bool ShowLevelUp;
    bool SyncedXP;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x0c
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class ExperienceMeterDisplayEvent : public BSTValueEvent<ExperienceMeterDisplayData> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<ExperienceMeterDisplayData> OptionalValue;     // +0x00
        bool EventReceived;     // +0x10
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x1c
};

// src: PC_PDB_2019 0x140a2fc40
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData
BSTValueEventSink<ExperienceMeterDisplayEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a2fc40

// @f4 0x140a2fd50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a2fd60 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent* g_145a61118;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSingleton::KillSDM()
{
    if (g_145a61118) {
        g_145a61118->~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
        g_145a61118 = nullptr;
    }
}
}   // namespace f4m_140a2fd60

// @f4 0x140a2fd80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a2fd90 {
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent* g_145a61110;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSingleton::KillSDM()
{
    if (g_145a61110) {
        g_145a61110->~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
        g_145a61110 = nullptr;
    }
}
}   // namespace f4m_140a2fd90

// @f4 0x140a2fdb0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<Experien   bstsingleton.h:128
namespace f4m_140a2fdc0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent* g_145a61118;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSDMBase::KillSDM()
{
    if (g_145a61118) {
        g_145a61118->~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
        g_145a61118 = nullptr;
    }
}
}   // namespace f4m_140a2fdc0

// @f4 0x140a2fde0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a2fdf0 {
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent* g_145a61110;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSDMBase::KillSDM()
{
    if (g_145a61110) {
        g_145a61110->~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
        g_145a61110 = nullptr;
    }
}
}   // namespace f4m_140a2fdf0

// @f4 0x140a2fe10
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a2fe20 {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent*));
}
}   // namespace f4m_140a2fe20

// @f4 0x140a2fe40
// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a2fe50 {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkExperienceMeterDisplayEvent*));
}
}   // namespace f4m_140a2fe50

// @f4 0x140a2fe70
// BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::Notify   bstevent.h:207
namespace f4m_140a2fe80 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a2fe80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a2fe80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a2fe80;
class Unknown140a2fe80;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a2fe80 {
public:
    virtual ~UnknownSink140a2fe80();
    virtual int ProcessEvent(const UnknownEvent140a2fe80* event, Unknown140a2fe80* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a2fe80 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a2fe80*> sinks;
    BSTArray<UnknownSink140a2fe80*> pendingRegisters;
    BSTArray<UnknownSink140a2fe80*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a2fe80* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a2fe80::BSTEventSource_Notify(const UnknownEvent140a2fe80* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a2fe80

// @f4 0x140a30190
// BSTValueEventSink<ExperienceMeterDisplayEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a301a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_140a301a0
{
    explicit BSAutoLock_140a301a0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140a301a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct OptionalVec_140a301a0
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
    bool hasValue;

    void Assign(const OptionalVec_140a301a0& other) throw()
    {
        if (&other != this)
        {
            if (other.hasValue)
            {
                bool had = hasValue;
                x = other.x;
                y = other.y;
                z = other.z;
                if (!had)
                    hasValue = true;
            }
            else if (hasValue)
            {
                hasValue = false;
            }
        }
    }
};

struct Holder_140a301a0
{
    char pad00[8];
    OptionalVec_140a301a0 value;    // 0x08
    bool ready;                     // 0x18
    char pad19[3];
    BSSpinLock lock;                // 0x1c

    void BSTValueEventSink_OnEventReceived(const OptionalVec_140a301a0* src);
};

void Holder_140a301a0::BSTValueEventSink_OnEventReceived(const OptionalVec_140a301a0* src)
{
    BSAutoLock_140a301a0 guard(&lock);
    value.Assign(*src);
    ready = true;
}
}   // namespace f4m_140a301a0

// @f4 0x140a30230
// BSTValueEventSink<ExperienceMeterDisplayEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a30240 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a30240

// @f4 0x140a30240
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a30250 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a61118;
void BSTEventSource_UnregisterSink_2(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_2(target, source);
    if (DAT_145a61118) {
        DAT_145a61118->Destroy(false);
        DAT_145a61118 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a30250

// @f4 0x140a30280
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a30290 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ExperienceMeterDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent >* g_145a61110;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a61110) {
        g_145a61110->~EventSource();
        g_145a61110 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a30290

// @f4 0x140a303f0
// BSTEventSource<ExperienceMeterDisplayEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a30400 {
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
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a30400

// @f4 0x140a305a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a305b0 {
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
}   // namespace f4m_140a305b0

// @f4 0x140a30600
// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a30610 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a30610

// @f4 0x140a30690
// BSTEventSource<ExperienceMeterDisplayEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a306a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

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

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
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
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a306a0

// @f4 0x142a79dd0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a79de0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a79de0

// @f4 0x142a79df0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a79e00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a79e00

// @f4 0x142a79e10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a79e20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a79e20

// @f4 0x142a79e80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a79e90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a79e90

// @f4 0x142a79ea0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a79eb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a79eb0

// @f4 0x142a79ec0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a79ed0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a79ed0

// @f4 0x142a79ee0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a79ef0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a79ef0

// @f4 0x142a79f00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a79f10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a61104;
extern float DAT_145a61108;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a61104 = fBS2HkScaleSC_f;
	DAT_145a61108 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a79f10

// @f4 0x142a79f30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a79f40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a610f4;
extern float DAT_145a610f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a610f4 = fHk2BSScaleSC;
	DAT_145a610f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a79f40

// @f4 0x142bc89e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc89f0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();
    volatile long references;
};

struct HandleSlot
{
    HandleReference* object;
    uint32_t generation;
    uint32_t state;
};

extern HandleSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t index = 0x1fffff;
    HandleSlot* slot = DAT_1438cd038 + 0x200000;
    do {
        HandleReference* object = (--slot)->object;
        if (object && !(_InterlockedDecrement(&object->references) & 0x3ff))
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bc89f0
