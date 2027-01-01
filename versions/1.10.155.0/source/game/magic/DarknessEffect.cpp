#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x140c59fb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c59fc0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c59fc0

// @f4 0x140c5a000
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5a010 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5a010 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5a010 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5a010* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c5a010* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c5a010** item)
{
    EntryManager140c5a010* manager = DAT_1458cd0a0;
    Entry140c5a010* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5a010

// @f4 0x140c5a050
// DarknessEffect::DarknessEffect   darknesseffect.cpp:37
namespace f4m_140c5a060 {
// vftable of DarknessEffect.  src: RTTI
extern const void* const DAT_142d2e598[];

struct Effect140c5a060 {
    const void* const* vftable;

    Effect140c5a060* DarknessEffect_ctor();
};
// Base class constructor.
void ValueModifierEffect_ctor(Effect140c5a060* effect);

// src: RTTI - DarknessEffect constructor.
Effect140c5a060* Effect140c5a060::DarknessEffect_ctor()
{
    ValueModifierEffect_ctor(this);
    vftable = DAT_142d2e598;
    return this;
}
}   // namespace f4m_140c5a060

// @f4 0x140c5a080
// DarknessEffect::Instantiate   darknesseffect.cpp:86
namespace f4m_140c5a090 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2e598[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c5a090_Tls {
    uint32_t prev;
    _140c5a090_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c5a090_Tls() { etMemContextS = prev; }
};

struct _140c5a090_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5a090(void* a, void* b, void* c) {
    _140c5a090_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5a090_Obj* obj = (_140c5a090_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2e598;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5a090

// @f4 0x140c5a1f0
// DarknessEffect::Finish   darknesseffect.cpp:64
namespace f4m_140c5a200 {
struct Menu;
struct MenuSource;
struct Movie;
struct MovieTarget;
struct MovieProperty;

struct MovieDispatch {
    void* movieMethods[140];
    MovieTarget* (*getTarget)(Movie*);
};

struct PropertyProvider;

struct PropertyDispatch {
    void* destroy;
    float (*readNumber)(PropertyProvider*, const MovieProperty*);
};

struct PropertyProvider {
    const PropertyDispatch* dispatch;
};

struct Movie {
    const MovieDispatch* dispatch;
    std::aligned_storage<0x50, 8>::type movieState;
    PropertyProvider properties;
};

struct Menu {
    std::aligned_storage<0x58, 8>::type menuState;
    MenuSource* source;
    std::aligned_storage<0x38, 8>::type propertyState;
    const MovieProperty* property;
};

void ValueModifierEffect_Finish(Menu*);
Movie* MagicTarget_GetTargetAsActor(MenuSource*);
void BSShaderManager_RecursiveSetForcedDarkness(MovieTarget*, float);

void DarknessEffect_Finish(Menu* menu)
{
    ValueModifierEffect_Finish(menu);
    if (menu->source) {
        Movie* movie = MagicTarget_GetTargetAsActor(menu->source);
        if (movie && movie->dispatch->getTarget(movie)) {
            const float percent = movie->properties.dispatch->readNumber(&movie->properties, menu->property);
            float opacity = 1.0f - percent * 0.01f;
            if (!(opacity >= 0.0f))
                opacity = 0.0f;
            else if (opacity > 1.0f)
                opacity = 1.0f;
            BSShaderManager_RecursiveSetForcedDarkness(movie->dispatch->getTarget(movie), opacity);
        }
    }
}
}   // namespace f4m_140c5a200

// @f4 0x140c5a2b0
// <lambda_de44e4423faaafaad8e69dad5145b259>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5a2c0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_de44e442_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5a2c0

// @f4 0x140c5a330
// <lambda_6f99454cfd7f3a9226c961e8da138349>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5a340 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6f99454c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5a340

// @f4 0x140c5a3c0
// <lambda_59fbdf6aa151020b0c98ec4ae20aa3e1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5a3d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_59fbdf6a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5a3d0

// @f4 0x140c5a3e0
// <lambda_59fbdf6aa151020b0c98ec4ae20aa3e1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5a3f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_59fbdf6a(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5a3f0

// @f4 0x140c5a430
// <lambda_5cbae24d3561501eb1d35ccba3eb4fed>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5a440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5cbae24d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5a440

// @f4 0x140c5a480
// <lambda_5cbae24d3561501eb1d35ccba3eb4fed>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5a490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5cbae24d(ManagedObject* const& object)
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
}   // namespace f4m_140c5a490

// @f4 0x140c5a4f0
// DarknessEffect::`scalar deleting destructor'
namespace f4m_140c5a500 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DarknessEffect;

void ActiveEffect_dtor(DarknessEffect* object);  // DarknessEffect's destructor

// src: RTTI (slot 0 of DarknessEffect's vtable, .?AVDarknessEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DarknessEffect* object, unsigned int flags)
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
}   // namespace f4m_140c5a500

// @f4 0x142a952b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a952c0 {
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
}   // namespace f4m_142a952c0

// @f4 0x142a952e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a952f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a952f0

// @f4 0x142a952f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a95300 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a95300

// @f4 0x142a95300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a95310 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a95310

// @f4 0x142a95310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a95320 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a95320

// @f4 0x142a95320
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a95330 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a95330

// @f4 0x142a95340
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a95350 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a95350

// @f4 0x142a95360
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a95370 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a95370

// @f4 0x142a95370
// `anonymous namespace'::`dynamic initializer for 'darknessRegistrar''   darknesseffect.cpp:29
namespace f4m_142a95380 {
extern unsigned char DAT_145a6a140[];

void ActiveEffect_CheckTargetActorsOnly();
void DarknessEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_darknessRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a140, 13, DarknessEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a95380

// @f4 0x142a953a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a953b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a953b0

// @f4 0x142a953c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a953d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a953d0

// @f4 0x142a953e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a953f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a953f0

// @f4 0x142a95400
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a95410 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a95410

// @f4 0x142a95420
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a95430 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a164;
extern float DAT_145a6a168;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a164 = fBS2HkScaleSC_f;
	DAT_145a6a168 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a95430

// @f4 0x142a95450
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a95460 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a154;
extern float DAT_145a6a158;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a154 = fHk2BSScaleSC;
	DAT_145a6a158 = fHk2BSScaleSC;
}
}   // namespace f4m_142a95460

// @f4 0x142bd4d10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4d20 {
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
void DestroyNiPtrArray_142bd4d20() {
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
}   // namespace f4m_142bd4d20

// @f4 0x142bd4d70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4d80

// @f4 0x142bd4d80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4d90

// @f4 0x142bd4d90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4da0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4da0
