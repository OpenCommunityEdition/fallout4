#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c78840
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c78850 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78850

// @f4 0x140c78890
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c788a0 {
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
}   // namespace f4m_140c788a0

// @f4 0x140c788e0
// OpenEffect::OpenEffect   openeffect.cpp:52
namespace f4m_140c788f0 {
struct DispatchObject140c788f0 { const void* dispatch; };
extern const char DAT_142d30ea8[];
void ActiveEffect_ctor(DispatchObject140c788f0* self);

DispatchObject140c788f0* OpenEffect_ctor(DispatchObject140c788f0* self)
{
    ActiveEffect_ctor(self);
    self->dispatch = DAT_142d30ea8;
    return self;
}
}   // namespace f4m_140c788f0

// @f4 0x140c78910
// OpenEffect::Instantiate   openeffect.cpp:80
namespace f4m_140c78920 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d30ea8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c78920_Tls {
    uint32_t prev;
    _140c78920_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c78920_Tls() { etMemContextS = prev; }
};

struct _140c78920_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c78920(void* a, void* b, void* c) {
    _140c78920_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c78920_Obj* obj = (_140c78920_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d30ea8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c78920

// @f4 0x140c789d0
// OpenEffect::Start   openeffect.cpp:58
namespace f4m_140c789e0 {
class OpenEffectReference;

// src: reasoned layout from this function: the effect's magic target (slot 2 its reference, slot 3 a state test)
class OpenEffectTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual OpenEffectReference* v02();
    virtual bool v03();
};

// src: RTTI (.?AVOpenEffect@@, an ActiveEffect); fields from this function
struct OpenEffectView {
    uint8_t unk00[0x58];
    OpenEffectTarget* target;   // 58
};

void* TESObjectREFR_GetLock(OpenEffectReference* reference);       // the reference's lock data
float ActiveEffect_GetMagnitude(OpenEffectView* effect);               // the effect's magnitude
int32_t REFR_LOCK_NumericValueToEnum(int32_t level);                      // the lock level's rank
int32_t TESObjectREFR_GetLockLevel(OpenEffectReference* reference);     // the reference's lock level
void TESObjectREFR_UnLock(OpenEffectReference* reference);        // unlocks the reference

// src: RTTI (slot 22 of OpenEffect's vtable); the function's name is not known. Unlocks the target reference when it
// is locked and the effect's magnitude ranks at least as high as the lock.
void OpenEffect_Start(OpenEffectView* effect)
{
    OpenEffectReference* reference = effect->target->v02();
    if (reference && !effect->target->v03()) {
        void* lock = TESObjectREFR_GetLock(reference);
        int32_t strength = REFR_LOCK_NumericValueToEnum(static_cast<int32_t>(ActiveEffect_GetMagnitude(effect)));
        int32_t level = REFR_LOCK_NumericValueToEnum(TESObjectREFR_GetLockLevel(reference));
        if (lock && strength >= level) {
            TESObjectREFR_UnLock(reference);
        }
    }
}
}   // namespace f4m_140c789e0

// @f4 0x140c78a60
// `anonymous namespace'::CheckOpenEffectTarget   openeffect.cpp:38
namespace f4m_140c78a70 {
// The service object the owner holds; only the two virtual slots this check
// uses are named.  src: reasoned name (virtual interface)
struct Service
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual Service* GetActive();   // vtable +0x10
    virtual bool IsBlocked();       // vtable +0x18
};

struct Owner
{
    Service* service;   // 0x00
};

// The input query behind the two button codes.  src: reasoned name
extern "C" bool TESObjectREFR_IsReferenceFormType(int code);

// Whether the owner's service is present and active, is not blocked, and one
// of the two input buttons is held.  src: reasoned name
extern "C" bool CheckOpenEffectTarget_f(Owner* self)
{
    return self->service
        && self->service->GetActive()
        && !self->service->IsBlocked()
        && (TESObjectREFR_IsReferenceFormType(0x20) || TESObjectREFR_IsReferenceFormType(0x1f));
}
}   // namespace f4m_140c78a70

// @f4 0x140c78ad0
// <lambda_e33b64fc905dd73291895fdbbdcc3491>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c78ae0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e33b64fc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78ae0

// @f4 0x140c78b50
// <lambda_101730228e7a580ebe767ee4000819f1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c78b60 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_10173022_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78b60

// @f4 0x140c78bd0
// <lambda_4f2f54977202e1cc7843a585824ee7a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c78be0 {
struct TargetObject;
// Registry of objects by id (contents opaque here).
struct ObjectRegistry
{
    uint8_t data[8];
};

void BSResource_Streamer_RescheduleEntry(ObjectRegistry* registry, TargetObject* object, uint32_t id);

// Global manager that owns the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* DAT_1458cd0a0;

// Visitor that passes each visited object to the manager's registry with a fixed id.
struct RegisterVisitor
{
    uint32_t id;

    bool lambda_4f2f5497_op_call(TargetObject** object);
};

// Hands the object (if any) to the registry and keeps visiting.
bool RegisterVisitor::lambda_4f2f5497_op_call(TargetObject** object)
{
    if (*object)
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->registry, *object, id);
    return false;
}
}   // namespace f4m_140c78be0

// @f4 0x140c78c60
// <lambda_9ba729e1c55f9992cffb07d295406406>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c78c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9ba729e1_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c78c70

// @f4 0x140c78cb0
// <lambda_9ba729e1c55f9992cffb07d295406406>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c78cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9ba729e1(ManagedObject* const& object)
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
}   // namespace f4m_140c78cc0

// @f4 0x140c78d30
// <lambda_502f8341500ea2cfb562a7f908742a27>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c78d40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_502f8341_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c78d40

// @f4 0x140c78d50
// <lambda_502f8341500ea2cfb562a7f908742a27>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c78d60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_502f8341(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c78d60

// @f4 0x140c78d80
// <lambda_7e0e31dc11dd4122682f5ff5ea03d4a1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c78d90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c78d90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c78d90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c78d90* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c78d90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_7e0e31dc_op_call(void* context, Entry140c78d90** item)
{
    EntryManager140c78d90* manager = DAT_1458cd0a0;
    Entry140c78d90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c78d90

// @f4 0x140c78dd0
// <lambda_7e0e31dc11dd4122682f5ff5ea03d4a1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c78de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7e0e31dc(ManagedObject* const& object)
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
}   // namespace f4m_140c78de0

// @f4 0x140c78e60
// OpenEffect::`scalar deleting destructor'
namespace f4m_140c78e70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class OpenEffect;

void ActiveEffect_dtor(OpenEffect* object);  // OpenEffect's destructor

// src: RTTI (slot 0 of OpenEffect's vtable, .?AVOpenEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(OpenEffect* object, unsigned int flags)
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
}   // namespace f4m_140c78e70

// @f4 0x142a975f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a97600 {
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
}   // namespace f4m_142a97600

// @f4 0x142a97620
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a97630 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a97630

// @f4 0x142a97630
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a97640 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a97640

// @f4 0x142a97640
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a97650 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a97650

// @f4 0x142a97650
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a97660 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a97660

// @f4 0x142a97660
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a97670 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a97670

// @f4 0x142a97670
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a97680 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a97680

// @f4 0x142a97690
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a976a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a976a0

// @f4 0x142a976b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a976c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a976c0

// @f4 0x142a976c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a976d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a976d0

// @f4 0x142a976e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a976f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a976f0

// @f4 0x142a97700
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a97710 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a97710

// @f4 0x142a97720
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a97730 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a97730

// @f4 0x142a97740
// `anonymous namespace'::`dynamic initializer for 'openRegistrar''   openeffect.cpp:44
namespace f4m_142a97750 {
extern unsigned char DAT_145a6ab90[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void OpenEffect_Instantiate();
void CheckOpenEffectTarget_f();

void init_openRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ab90, 16, OpenEffect_Instantiate, 0, CheckOpenEffectTarget_f);
}
}   // namespace f4m_142a97750

// @f4 0x142a97770
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a97780 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6abb4;
extern float DAT_145a6abb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6abb4 = fBS2HkScaleSC_f;
	DAT_145a6abb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a97780

// @f4 0x142a977a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a977b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6aba4;
extern float DAT_145a6aba8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6aba4 = fHk2BSScaleSC;
	DAT_145a6aba8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a977b0

// @f4 0x142bd5a60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5a70 {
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
void DestroyNiPtrArray_142bd5a70() {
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
}   // namespace f4m_142bd5a70

// @f4 0x142bd5ac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5ad0

// @f4 0x142bd5ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5ae0

// @f4 0x142bd5ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd5af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5af0

// @f4 0x142bd5af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd5b00
