#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x140c5aa70
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140c5aa80 {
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
}   // namespace f4m_140c5aa80

// @f4 0x140c5aa90
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140c5aaa0 {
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
}   // namespace f4m_140c5aaa0

// @f4 0x140c5aad0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140c5aae0 {
// Copies the 32-bit value at src into dst and returns dst.
void * lambda_3917b636_ctor(void * dst, const void * src)
{
    *(int *)dst = *(int *)src;
    return dst;
}
}   // namespace f4m_140c5aae0

// @f4 0x140c5aae0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5aaf0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5aaf0

// @f4 0x140c5ab30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5ab40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5ab40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5ab40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5ab40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c5ab40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c5ab40** item)
{
    EntryManager140c5ab40* manager = DAT_1458cd0a0;
    Entry140c5ab40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5ab40

// @f4 0x140c5ab90
// <lambda_e23d05544d5e87763669ffc2118ce78d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5aba0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e23d0554_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5aba0

// @f4 0x140c5ac10
// <lambda_4ac49538ead6d340b3e56b78797dc0fa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5ac20 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4ac49538_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5ac20

// @f4 0x140c5ac90
// <lambda_c3c34c19fb13d0907f2a7537f800b016>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5aca0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c3c34c19_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5aca0

// @f4 0x140c5ad20
// <lambda_7621a491521dc6350a107f2fd16a9800>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5ad30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7621a491_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5ad30

// @f4 0x140c5ad40
// <lambda_7621a491521dc6350a107f2fd16a9800>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5ad50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_7621a491(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5ad50

// @f4 0x140c5ad90
// <lambda_06899bdaa2074f1900446257dfcb022a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5ada0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5ada0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5ada0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5ada0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c5ada0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_06899bda_op_call(void* context, Entry140c5ada0** item)
{
    EntryManager140c5ada0* manager = DAT_1438ccfd0;
    Entry140c5ada0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5ada0

// @f4 0x140c5ade0
// <lambda_06899bdaa2074f1900446257dfcb022a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5adf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_06899bda(ManagedObject* const& object)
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
}   // namespace f4m_140c5adf0

// @f4 0x140c5ae40
// <lambda_c01de567aaf330bb68e5e6c6a35fc7ff>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5ae50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c01de567_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5ae50

// @f4 0x140c5ae90
// <lambda_c01de567aaf330bb68e5e6c6a35fc7ff>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5aea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c01de567(ManagedObject* const& object)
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
}   // namespace f4m_140c5aea0

// @f4 0x140c5aef0
// DisarmEffect::DisarmEffect   disarmeffect.cpp:39
namespace f4m_140c5af00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2e9d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* DisarmEffect_ctor();
};
// Base class constructor.
void StaggerEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::DisarmEffect_ctor()
{
    StaggerEffect_ctor(this);
    vftable = DAT_142d2e9d8;
    return this;
}
}   // namespace f4m_140c5af00

// @f4 0x140c5af40
// DisarmEffect::`scalar deleting destructor'
namespace f4m_140c5af50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DisarmEffect;

void ActiveEffect_dtor(DisarmEffect* object);  // DisarmEffect's destructor

// src: RTTI (slot 0 of DisarmEffect's vtable, .?AVDisarmEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisarmEffect* object, unsigned int flags)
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
}   // namespace f4m_140c5af50

// @f4 0x140c5afa0
// DisarmEffect::CheckTarget   disarmeffect.cpp:45
namespace f4m_140c5afb0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);
unsigned char Actor_CanBeDisarmed(unsigned __int64);
unsigned short Actor_GetLevel(unsigned __int64);
unsigned char ActiveEffectFactory_CheckTargetLevelMagnitude(unsigned int, Object*);

unsigned char DisarmEffect_CheckTarget(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(v0);
	if (r0)
	{
	unsigned char r1 = Actor_CanBeDisarmed(r0);
	if ((unsigned char)r1)
	{
	unsigned short r2 = Actor_GetLevel(r0);
	unsigned char r3 = ActiveEffectFactory_CheckTargetLevelMagnitude((unsigned short)r2, apThis);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c5afb0

// @f4 0x140c5b000
// DisarmEffect::Instantiate   disarmeffect.cpp:60
namespace f4m_140c5b010 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2e9d8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* StaggerEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c5b010_Tls {
    uint32_t prev;
    _140c5b010_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c5b010_Tls() { etMemContextS = prev; }
};

struct _140c5b010_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5b010(void* a, void* b, void* c) {
    _140c5b010_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5b010_Obj* obj = (_140c5b010_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        StaggerEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2e9d8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5b010

// @f4 0x140c5b0c0
// DisarmEffect::Start   disarmeffect.cpp:70
namespace f4m_140c5b0d0 {
// Starts the effect: sets flag 0x40, and when the target is an actor that can be disarmed, sets the value at
// +0x80 to 1, runs the base class's start and sets the value at +0x7C to 10.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (Actor)
class Actor
{
public:
    bool Actor_CanBeDisarmed();   // whether the actor can be disarmed
};

// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    Actor* MagicTarget_GetTargetAsActor();   // the target as an actor, or null
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;      // 058
    unsigned char unknown060[0x1C];
    float unknown07C;         // 07C
    float unknown080;         // 080
    uint32_t flags;           // 084
};

// src: RTTI (StaggerEffect)
class StaggerEffect : public ActiveEffect
{
public:
    void StaggerEffect_Start();   // the base class's start
};

// src: RTTI (DisarmEffect)
class DisarmEffect : public StaggerEffect
{
public:
    void DisarmEffect_Start();
};

void DisarmEffect::DisarmEffect_Start()
{
    flags |= 0x40;
    Actor* actor = target->MagicTarget_GetTargetAsActor();
    if (actor && actor->Actor_CanBeDisarmed())
    {
        unknown080 = 1.0f;
        StaggerEffect::StaggerEffect_Start();
        unknown07C = 10.0f;
    }
}
}   // namespace f4m_140c5b0d0

// @f4 0x140c5b110
// DisarmEffect::Update   disarmeffect.cpp:90
namespace f4m_140c5b120 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    uint32_t m38;
    uint8_t pad3c[0x1c];
    void* m58;
};

struct Object2
{
    uint8_t pad0[0x134];
    uint32_t m134;
};

extern void* TaskQueueInterface_pInstance;
void ActiveEffect_Dispel(void*, int);
Object2* MagicTarget_GetTargetAsActor(void*);
void TaskQueueInterface_QueueActorDisarm(void*, void*, void*) throw();
void* Actor_GetActorHandle(Object2*, void*);

void DisarmEffect_Update(Object* apArg1, float apArg2)
{
    auto t1 = apArg1->m58;
    Object2* target = (Object2*)MagicTarget_GetTargetAsActor(t1);
    uint32_t local;
    if (target)
    {
        uint64_t flags;
        flags = target->m134;
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            uint64_t actorHandle;
            local = apArg1->m38;
            void* taskQueue = TaskQueueInterface_pInstance;
            void* handle;
            handle = Actor_GetActorHandle(target, &actorHandle);
            TaskQueueInterface_QueueActorDisarm(taskQueue, handle, &local);
            ActiveEffect_Dispel(apArg1, 0);
        }
    }
}
}   // namespace f4m_140c5b120

// @f4 0x142a95650
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a95660 {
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
}   // namespace f4m_142a95660

// @f4 0x142a95680
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a95690 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a95690

// @f4 0x142a95690
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a956a0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a956a0

// @f4 0x142a956a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a956b0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a956b0

// @f4 0x142a956b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a956c0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a956c0

// @f4 0x142a956c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a956d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a956d0

// @f4 0x142a956e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a956f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a956f0

// @f4 0x142a95700
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a95710 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a95710

// @f4 0x142a95710
// `anonymous namespace'::`dynamic initializer for 'disarmRegistrar''   disarmeffect.cpp:104
namespace f4m_142a95720 {
extern unsigned char DAT_145a6a1e0[];

void DisarmEffect_CheckTarget();
void DisarmEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_disarmRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a1e0, 9, DisarmEffect_Instantiate, 0, DisarmEffect_CheckTarget);
}
}   // namespace f4m_142a95720

// @f4 0x142a95740
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a95750 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a95750

// @f4 0x142a95760
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a95770 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a95770

// @f4 0x142a95780
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a95790 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a95790

// @f4 0x142a957a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a957b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a957b0

// @f4 0x142a957c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a957d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a204;
extern float DAT_145a6a208;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a204 = fBS2HkScaleSC_f;
	DAT_145a6a208 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a957d0

// @f4 0x142a957f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a95800 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a1f4;
extern float DAT_145a6a1f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a1f4 = fHk2BSScaleSC;
	DAT_145a6a1f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a95800

// @f4 0x142bd4e30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4e40 {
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
void DestroyNiPtrArray_142bd4e40() {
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
}   // namespace f4m_142bd4e40

// @f4 0x142bd4e90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4ea0

// @f4 0x142bd4ea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4eb0

// @f4 0x142bd4eb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4ec0
