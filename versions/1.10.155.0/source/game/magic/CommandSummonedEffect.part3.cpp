#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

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
