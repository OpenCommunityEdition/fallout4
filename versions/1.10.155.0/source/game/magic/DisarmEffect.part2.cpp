#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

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
