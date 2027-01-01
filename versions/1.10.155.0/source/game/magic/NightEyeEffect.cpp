#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x140c76d80
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140c76d90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c76d90

// @f4 0x140c76da0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140c76db0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c76db0

// @f4 0x140c76de0
// NightEyeEffect::NightEyeEffect   nighteyeeffect.cpp:40
namespace f4m_140c76df0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ValueModifierEffect_ctor(ConstructedObject* object);

extern const char DAT_142d30a78;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NightEyeEffect_ctor(ConstructedObject* object)
{
    ValueModifierEffect_ctor(object);
    object->vtable = &DAT_142d30a78;
    return object;
}
}   // namespace f4m_140c76df0

// @f4 0x140c76e10
// NightEyeEffect::Instantiate   nighteyeeffect.cpp:84
namespace f4m_140c76e20 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d30a78[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c76e20_Tls {
    uint32_t prev;
    _140c76e20_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c76e20_Tls() { etMemContextS = prev; }
};

struct _140c76e20_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c76e20(void* a, void* b, void* c) {
    _140c76e20_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c76e20_Obj* obj = (_140c76e20_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d30a78;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c76e20

// @f4 0x140c76ee0
// NightEyeEffect::Update   nighteyeeffect.cpp:62
namespace f4m_140c76ef0 {
void ValueModifierEffect_Update();

void NightEyeEffect_Update(void)
{
    ValueModifierEffect_Update();
    return;
}
}   // namespace f4m_140c76ef0

// @f4 0x140c76ef0
// NightEyeEffect::Start   nighteyeeffect.cpp:46
namespace f4m_140c76f00 {
struct Target_140c76f00;

struct Provider_140c76f00
{
    virtual void unk00();
    virtual void unk01();
    virtual Target_140c76f00* GetTarget(); // slot 2
};

struct Object_140c76f00
{
    Target_140c76f00* NightEyeEffect_Start();
    void              ValueModifierEffect_Start(); // refreshes the state

    uint8_t             unk00[0x58];
    Provider_140c76f00* provider; // 0x58
    uint8_t             unk60[0x20];
    float               scale;    // 0x80
};

// Resets the scale, refreshes, and returns the provider's target.
Target_140c76f00* Object_140c76f00::NightEyeEffect_Start()
{
    scale = 1.0f;
    ValueModifierEffect_Start();
    if (provider->GetTarget())
    {
        return provider->GetTarget();
    }
    return NULL;
}
}   // namespace f4m_140c76f00

// @f4 0x140c76f40
// NightEyeEffect::Finish   nighteyeeffect.cpp:69
namespace f4m_140c76f50 {
void ValueModifierEffect_Finish();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NightEyeEffect_Finish(char* arg0)
{
    ValueModifierEffect_Finish();
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x58));
    char* value3 = *reinterpret_cast<char**>(value2);
    char* result4 = (*reinterpret_cast<char* (***)(char*)>(value2))[2](value2);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x58));
        char* value6 = *reinterpret_cast<char**>(value5);
        (*reinterpret_cast<void (***)(char*)>(value5))[2](value5);
    }
}
}   // namespace f4m_140c76f50

// @f4 0x140c76f90
// <lambda_5717fb0ff746a5509de5209d233b22b0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c76fa0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5717fb0f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c76fa0

// @f4 0x140c77010
// <lambda_2ecf57ab7a7428471dead5958b554609>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c77020 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2ecf57ab_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77020

// @f4 0x140c770a0
// <lambda_2f33a1c0c446224eccb6ff66f4f0329c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c770b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c770b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c770b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c770b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c770b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_2f33a1c0_op_call(void* context, Entry140c770b0** item)
{
    EntryManager140c770b0* manager = DAT_1438ccfd0;
    Entry140c770b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c770b0

// @f4 0x140c770f0
// <lambda_2f33a1c0c446224eccb6ff66f4f0329c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c77100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2f33a1c0(ManagedObject* const& object)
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
}   // namespace f4m_140c77100

// @f4 0x140c77170
// <lambda_2b6b1e876929a8d3ba38055436b7faae>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c77180 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2b6b1e87_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c77180

// @f4 0x140c77190
// <lambda_2b6b1e876929a8d3ba38055436b7faae>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c771a0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_2b6b1e87(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c771a0

// @f4 0x140c771d0
// NightEyeEffect::`scalar deleting destructor'
namespace f4m_140c771e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NightEyeEffect;

void ActiveEffect_dtor(NightEyeEffect* object);  // NightEyeEffect's destructor

// src: RTTI (slot 0 of NightEyeEffect's vtable, .?AVNightEyeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NightEyeEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c771e0

// @f4 0x142a97320
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a97330 {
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
}   // namespace f4m_142a97330

// @f4 0x142a97350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a97360 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a97360

// @f4 0x142a97360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a97370 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a97370

// @f4 0x142a97370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a97380 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a97380

// @f4 0x142a97380
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a97390 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a97390

// @f4 0x142a97390
// `anonymous namespace'::`dynamic initializer for 'nighteyeRegistrar''   nighteyeeffect.cpp:30
namespace f4m_142a973a0 {
void ActiveEffectFactory_AutoAERegistrar_ctor(void* table, uint32_t id, void* first, void* unused, void* second);
void NightEyeEffect_Instantiate();
void ActiveEffect_CheckTargetActorsOnly();
extern char DAT_145a6ab08[];

// Registers entry 14 of the table at 0x145a6ab08 with its two handlers; runs once at startup.
void init_nighteyeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ab08, 14, NightEyeEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a973a0

// @f4 0x142bd58c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd58d0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd58d0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd58d0

// @f4 0x142bd5920
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5930 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5930

// @f4 0x142bd5930
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5940 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5940
