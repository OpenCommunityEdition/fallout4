#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140c58960
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c58970 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58970

// @f4 0x140c589b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c589c0 {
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
}   // namespace f4m_140c589c0

// @f4 0x140c58a00
// CommandSummonedEffect::CommandSummonedEffect   commandsummonedeffect.cpp:69
namespace f4m_140c58a10 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ActiveEffect_ctor(ConstructedObject* object);

extern const char DAT_142d2df58;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CommandSummonedEffect_ctor(ConstructedObject* object)
{
    ActiveEffect_ctor(object);
    object->vtable = &DAT_142d2df58;
    return object;
}
}   // namespace f4m_140c58a10

// @f4 0x140c58a30
// CommandSummonedEffect::Instantiate   commandsummonedeffect.cpp:86
namespace f4m_140c58a40 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2df58[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c58a40_Tls {
    uint32_t prev;
    _140c58a40_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c58a40_Tls() { etMemContextS = prev; }
};

struct _140c58a40_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c58a40(void* a, void* b, void* c) {
    _140c58a40_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c58a40_Obj* obj = (_140c58a40_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2df58;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c58a40

// @f4 0x140c58af0
// CommandSummonedEffect::Start   commandsummonedeffect.cpp:75
namespace f4m_140c58b00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x1c];
    void* m58; // +0x58
    void CommandSummonedEffect_Start();
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* MagicTarget_GetTargetAsActor(void*);
void* Actor_TransferCommandedActor(void*, void*);

void Object::CommandSummonedEffect_Start()
{
    Object2* __restrict value4;
    {
        void* tmp;
        int tmp2;
        tmp = 0;
        tmp2 = (this->m38);
        BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
        void* result2 = MagicTarget_GetTargetAsActor(this->m58);
        value4 = (Object2*)tmp;
        Actor_TransferCommandedActor(result2, tmp);
    }
    if (value4)
    {
        Object3* sub = (Object3*)&value4->m20;
        if ((((_InterlockedExchangeAdd((long*)&sub->m8, -1)) - 1) & 0x3ff) == 0)
        {
            sub->vf1();
            return;
        }
    }
}
}   // namespace f4m_140c58b00

// @f4 0x140c58c40
// <lambda_6503be58ea11b13086a8df3a45a0b2d3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c58c50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6503be58_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58c50

// @f4 0x140c58cc0
// <lambda_f794ebaefeee920833b372f3709a17e6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c58cd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f794ebae_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58cd0

// @f4 0x140c58d50
// <lambda_762cba1db4a296abe18c1629fa68b360>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c58d60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_762cba1d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c58d60

// @f4 0x140c58d70
// <lambda_762cba1db4a296abe18c1629fa68b360>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c58d80 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_762cba1d(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c58d80

// @f4 0x140c58dc0
// <lambda_8ebe113b46648f9fc8d8ac523c1a69d3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c58dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8ebe113b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c58dd0

// @f4 0x140c58e10
// <lambda_8ebe113b46648f9fc8d8ac523c1a69d3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c58e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8ebe113b(ManagedObject* const& object)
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
}   // namespace f4m_140c58e20

// @f4 0x140c58e80
// CommandSummonedEffect::`scalar deleting destructor'
namespace f4m_140c58e90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CommandSummonedEffect;

void ActiveEffect_dtor(CommandSummonedEffect* object);  // CommandSummonedEffect's destructor

// src: RTTI (slot 0 of CommandSummonedEffect's vtable, .?AVCommandSummonedEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CommandSummonedEffect* object, unsigned int flags)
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
}   // namespace f4m_140c58e90

// @f4 0x142a94cb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a94cc0 {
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
}   // namespace f4m_142a94cc0

// @f4 0x142a94ce0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a94cf0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a94cf0

// @f4 0x142a94cf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a94d00 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a94d00

// @f4 0x142a94d00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a94d10 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a94d10

// @f4 0x142a94d10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a94d20 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a94d20

// @f4 0x142a94d20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a94d30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a94d30

// @f4 0x142a94d40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a94d50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a94d50

// @f4 0x142a94d60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a94d70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a94d70

// @f4 0x142a94d70
// `anonymous namespace'::`dynamic initializer for 'commandSummonedRegistrar''   commandsummonedeffect.cpp:61
namespace f4m_142a94d80 {
extern unsigned char DAT_145a6a050[];

void CommandSummonedEffect_Instantiate();
void CheckCommandSummonedTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_commandSummonedRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a050, 10, CommandSummonedEffect_Instantiate, 0, CheckCommandSummonedTarget);
}
}   // namespace f4m_142a94d80

// @f4 0x142a94da0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a94db0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a94db0

// @f4 0x142a94dc0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a94dd0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a94dd0

// @f4 0x142a94de0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a94df0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a94df0

// @f4 0x142a94e00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a94e10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a94e10

// @f4 0x142a94e20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a94e30 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a074;
extern float DAT_145a6a078;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a074 = fBS2HkScaleSC_f;
	DAT_145a6a078 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a94e30

// @f4 0x142a94e50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a94e60 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a064;
extern float DAT_145a6a068;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a064 = fHk2BSScaleSC;
	DAT_145a6a068 = fHk2BSScaleSC;
}
}   // namespace f4m_142a94e60

// @f4 0x142bd4b60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4b70 {
// Handle-counted object: reference count in the low ten bits of a flags word.
class HandleRefObject
{
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One table slot: a counted pointer and its handle data.
struct HandleSlot
{
    HandleRefObject* object;
    uint64_t handleData;  // 0x08

    ~HandleSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern HandleSlot DAT_1438cd038[0x200000];

// At-exit destructor of the handle table: releases every slot, last to first.
void destroy_HandleEntries()
{
    int i = 0x1fffff;
    HandleSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~HandleSlot();
    }
}
}   // namespace f4m_142bd4b70

// @f4 0x142bd4bc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4bd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4bd0

// @f4 0x142bd4bd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4be0

// @f4 0x142bd4be0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4bf0
