#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x140c58f50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c58f60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58f60

// @f4 0x140c58fa0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c58fb0 {
struct FormTrackingRecord {
    void* dispatch;
    uint32_t unknown08;
    volatile uint32_t flags;
};

class FormTrackingRegistry;
class TrackedFormSet;

extern FormTrackingRegistry* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(TrackedFormSet* set, FormTrackingRecord* record);

// src: reasoned name from filtering two form flag categories before adding the record.
bool TrackSelectedFormCategories(void*, FormTrackingRecord* const& source)
{
    FormTrackingRecord* record = source;
    FormTrackingRegistry* registry = DAT_1458cd0a0;
    const uint32_t category = record->flags & 0x70000000u;
    if (((category - 0x10000000u) & 0xefffffffu) == 0) {
        TrackedFormSet* tracked = reinterpret_cast<TrackedFormSet*>(
            reinterpret_cast<unsigned char*>(registry) + 0x100);
        BSResource_EntryDBBase_ForceLoadEntry(tracked, record);
        (void)record->flags;
    }
    return true;
}
}   // namespace f4m_140c58fb0

// @f4 0x140c58ff0
// CureEffect::CureEffect   cureeffect.cpp:40
namespace f4m_140c59000 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned int u98;
	unsigned int u9c;
};

extern void* DAT_142d2e158[];
void ActiveEffect_ctor();

Object* CureEffect_ctor(Object* apThis, void*, void*, void*, unsigned int auiArg4)
{
	ActiveEffect_ctor();
	apThis->pVtable = DAT_142d2e158;
	apThis->u9c = 0xffffffff;
	apThis->u98 = (unsigned int)auiArg4;
	return apThis;
}
}   // namespace f4m_140c59000

// @f4 0x140c59030
// CureEffect::CureEffect   cureeffect.cpp:51
namespace f4m_140c59040 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned int u98;
	unsigned int u9c;
};

extern void* DAT_142d2e158[];
void ActiveEffect_ctor();

Object* CureEffect_ctor_2(Object* apThis, void*, void*, void*, unsigned int auiArg4)
{
	ActiveEffect_ctor();
	apThis->pVtable = DAT_142d2e158;
	apThis->u98 = 0;
	apThis->u9c = (unsigned int)auiArg4;
	return apThis;
}
}   // namespace f4m_140c59040

// @f4 0x140c59230
// CureEffect::InstantiateCureAddiction   cureeffect.cpp:100
namespace f4m_140c59240 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class MagicItem;
class ActiveEffectBase_FUN_140c4e360 {
public:
    ActiveEffectBase_FUN_140c4e360(void* caster, void* target, void* effect) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

class CureEffect : public ActiveEffectBase_FUN_140c4e360 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    CureEffect(void* caster, void* target, void* effect)
        : ActiveEffectBase_FUN_140c4e360(caster, target, effect), flags98(10), flags9c(0xffffffff) {}
    virtual ~CureEffect() {}
    uint32_t flags98;
    uint32_t flags9c;
};

CureEffect* CureEffect_InstantiateCureAddiction(void* caster, void* target, void* effect)
{
    ContextSave context(0x5c);
    CureEffect* result = new CureEffect(caster, target, effect);
    context.Restore();
    return result;
}
}   // namespace f4m_140c59240

// @f4 0x140c593f0
// CureEffect::Start   cureeffect.cpp:60
namespace f4m_140c59400 {
// Starts a cure: dispels from the target by the value at +0x98 when the value at +0x9C is -1, otherwise by the value at +0x9C.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    void MagicTarget_Dispel(int32_t value);              // dispels by one kind of value
    void MagicTarget_Dispel_2(int32_t value, bool option);   // dispels by another
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;   // 058
};

// src: RTTI (CureEffect)
class CureEffect : public ActiveEffect
{
public:
    void CureEffect_Start();

    unsigned char unknown060[0x38];
    int32_t unknown098;   // 098
    int32_t unknown09C;   // 09C
};

void CureEffect::CureEffect_Start()
{
    if (unknown09C == -1)
        target->MagicTarget_Dispel(unknown098);
    else
        target->MagicTarget_Dispel_2(unknown09C, false);
}
}   // namespace f4m_140c59400

// @f4 0x140c59420
// <lambda_062d597c443d9c4fff491b1b955655cc>::<lambda_062d597c443d9c4fff491b1b955655cc>   bsqueuedresourcecollection.h:216
namespace f4m_140c59430 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_062d597c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c59430

// @f4 0x140c59430
// <lambda_062d597c443d9c4fff491b1b955655cc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c59440 {
struct Manager;
struct Object;
struct ObjectQueue;

extern Manager* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(ObjectQueue* queue, Object* object, uint32_t flags);

// Hands a non-null object to the manager's queue at +0x200 together with
// the entry's flags; always returns false.
bool lambda_062d597c_op_call(const uint32_t* flags, Object* const* object)
{
    Object* current = *object;
    if (current)
        BSResource_Streamer_RescheduleEntry_2(reinterpret_cast<ObjectQueue*>(reinterpret_cast<uint8_t*>(DAT_1438ccfd8) + 0x200), current, *flags);
    return false;
}
}   // namespace f4m_140c59440

// @f4 0x140c594b0
// <lambda_cf7d85b74e8dd80dc50371589ec8f392>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c594c0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cf7d85b7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c594c0

// @f4 0x140c59540
// <lambda_ef5a3b1cb220e0be519f4fd3dd30752d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c59550 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ef5a3b1c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c59550

// @f4 0x140c59560
// <lambda_ef5a3b1cb220e0be519f4fd3dd30752d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c59570 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_ef5a3b1c(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c59570

// @f4 0x140c595b0
// <lambda_bcc02ac3d881369b861610ad53f47d5c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c595c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bcc02ac3_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c595c0

// @f4 0x140c59600
// <lambda_bcc02ac3d881369b861610ad53f47d5c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c59610 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bcc02ac3(ManagedObject* const& object)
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
}   // namespace f4m_140c59610

// @f4 0x140c59670
// CureEffect::`scalar deleting destructor'
namespace f4m_140c59680 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CureEffect;

void ActiveEffect_dtor(CureEffect* object);  // CureEffect's destructor

// src: RTTI (slot 0 of CureEffect's vtable, .?AVCureEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CureEffect* object, unsigned int flags)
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
}   // namespace f4m_140c59680

// @f4 0x142a94e80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a94e90 {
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
}   // namespace f4m_142a94e90

// @f4 0x142a94eb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a94ec0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a94ec0

// @f4 0x142a94ec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a94ed0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a94ed0

// @f4 0x142a94ed0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a94ee0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a94ee0

// @f4 0x142a94ee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a94ef0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a94ef0

// @f4 0x142a94ef0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a94f00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a94f00

// @f4 0x142a94f10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a94f20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a94f20

// @f4 0x142a94f30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a94f40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a94f40

// @f4 0x142a94f40
// `anonymous namespace'::`dynamic initializer for 'cureAddictionRegistrar''   cureeffect.cpp:30
namespace f4m_142a94f50 {
extern unsigned char DAT_145a6a0a2[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureAddiction();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureAddictionRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0a2, 28, CureEffect_InstantiateCureAddiction, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a94f50

// @f4 0x142a94f70
// `anonymous namespace'::`dynamic initializer for 'cureDiseaseRegistrar''   cureeffect.cpp:28
namespace f4m_142a94f80 {
extern unsigned char DAT_145a6a0a0[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureDisease();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureDiseaseRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0a0, 3, CureEffect_InstantiateCureDisease, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a94f80

// @f4 0x142a94fa0
// `anonymous namespace'::`dynamic initializer for 'cureParalysisRegistrar''   cureeffect.cpp:29
namespace f4m_142a94fb0 {
extern unsigned char DAT_145a6a0a1[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureParalysis();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureParalysisRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0a1, 27, CureEffect_InstantiateCureParalysis, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a94fb0

// @f4 0x142a94fd0
// `anonymous namespace'::`dynamic initializer for 'curePoisonRegistrar''   cureeffect.cpp:31
namespace f4m_142a94fe0 {
extern unsigned char DAT_145a6a0a3[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCurePoison();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_curePoisonRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0a3, 29, CureEffect_InstantiateCurePoison, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a94fe0

// @f4 0x142a95000
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a95010 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a95010

// @f4 0x142a95020
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a95030 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a95030

// @f4 0x142a95040
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a95050 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a95050

// @f4 0x142a95060
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a95070 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a95070

// @f4 0x142a95080
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a95090 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a0c4;
extern float DAT_145a6a0c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a0c4 = fBS2HkScaleSC_f;
	DAT_145a6a0c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a95090

// @f4 0x142a950b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a950c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a0b4;
extern float DAT_145a6a0b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a0b4 = fHk2BSScaleSC;
	DAT_145a6a0b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a950c0

// @f4 0x142bd4bf0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4c00 {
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
void DestroyNiPtrArray_142bd4c00() {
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
}   // namespace f4m_142bd4c00

// @f4 0x142bd4c50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4c60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4c60

// @f4 0x142bd4c60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4c70

// @f4 0x142bd4c70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4c80
