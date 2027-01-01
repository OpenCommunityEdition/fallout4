#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141710370
// BSStateMachineCallbackSingleton::BSStateMachineCallbackSingleton   bsstatemachinecallbacksingleton.cpp:16
namespace f4m_141710380 {
extern void* DAT_142dc1db8[]; // ??_7IStateMachineCallbackSingleton@@6B@
extern void* DAT_142dc1dd8[]; // ??_7BSStateMachineCallbackSingleton@@6B@

struct Callback_141710380;
extern Callback_141710380* DAT_145a58610; // the singleton

// The interface part (vtable).
struct Interface_141710380
{
    void** vtable;
};

// The singleton registration part, at 8.
struct SingletonBase_141710380
{
    uint8_t unk00[8];
};

// src: RTTI (BSStateMachineCallbackSingleton : IStateMachineCallbackSingleton, BSTSingletonExplicit)
struct Callback_141710380 : Interface_141710380, SingletonBase_141710380
{
    Callback_141710380* BSStateMachineCallbackSingleton_ctor(); // constructor
};

Callback_141710380* Callback_141710380::BSStateMachineCallbackSingleton_ctor()
{
    vtable = DAT_142dc1db8;
    SingletonBase_141710380* base = this;
    DAT_145a58610 = static_cast<Callback_141710380*>(base);
    vtable = DAT_142dc1dd8;
    return this;
}
}   // namespace f4m_141710380

// @f4 0x1417103c0
// BSStateMachineCallbackSingleton::~BSStateMachineCallbackSingleton   bsstatemachinecallbacksingleton.cpp:20
namespace f4m_1417103d0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58610;
extern void* DAT_142dc1db8[];

void BSStateMachineCallbackSingleton_dtor(Object* apThis)
{
	DAT_145a58610 = 0;
	apThis->pVtable = DAT_142dc1db8;
}
}   // namespace f4m_1417103d0

// @f4 0x1417103e0
// BSStateMachineCallbackSingleton::KillSDM   bsstatemachinecallbacksingleton.cpp:24
namespace f4m_1417103f0 {
extern "C" void* DAT_145a58610;
extern "C" uint64_t IStateMachineCallbackSingleton_pInstance;

extern "C" void BSStateMachineCallbackSingleton_KillSDM()
{
    void* obj = DAT_145a58610;
    IStateMachineCallbackSingleton_pInstance = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145a58610 = nullptr;
    }
}
}   // namespace f4m_1417103f0

// @f4 0x141710420
// BSStateMachineCallbackSingleton::OnActivateImpl   bsstatemachinecallbacksingleton.cpp:32
namespace f4m_141710430 {
void* BShkbAnimationGraphHelpers_GetGraphFromContext(void* object);
void BShkbAnimationGraph_PushSpeedContour(void* destination, void* source, void* object);

struct FlagsHolder
{
    uint8_t unknown000[0x30];
    uint8_t unknown030;
};

void BSStateMachineCallbackSingleton_OnActivateImpl(void* destination, void* source, FlagsHolder* object)
{
    if ((object->unknown030 & 4) > 0)
    {
        void* found = BShkbAnimationGraphHelpers_GetGraphFromContext(source);
        if (found)
            BShkbAnimationGraph_PushSpeedContour(found, source, object);
    }
}
}   // namespace f4m_141710430

// @f4 0x141710470
// BSStateMachineCallbackSingleton::OnDeactivateImpl   bsstatemachinecallbacksingleton.cpp:42
namespace f4m_141710480 {
struct StateMachine;
struct StateHandler;

// State-machine event; the flags byte sits at 0x30.
struct StateEvent
{
    uint8_t headerData[0x30];
    uint8_t flags;  // 0x30
};

// Singleton forwarding state-machine callbacks.
struct StateMachineCallback
{
    void* vtable;

    void BSStateMachineCallbackSingleton_OnDeactivateImpl(StateMachine* machine, StateEvent* event);
};

StateHandler* BShkbAnimationGraphHelpers_GetGraphFromContext(StateMachine* machine);
void BShkbAnimationGraph_PopSpeedContour(StateHandler* handler, StateMachine* machine, StateEvent* event);

// Forwards events flagged with bit 2 to the machine's handler, if it has one.
void StateMachineCallback::BSStateMachineCallbackSingleton_OnDeactivateImpl(StateMachine* machine, StateEvent* event)
{
    if ((event->flags & 4) > 0)
    {
        StateHandler* handler = BShkbAnimationGraphHelpers_GetGraphFromContext(machine);
        if (handler)
            BShkbAnimationGraph_PopSpeedContour(handler, machine, event);
    }
}
}   // namespace f4m_141710480

// @f4 0x1417104d0
// <lambda_872be271a105a17afd3dbf25a7be2d03>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1417104e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_872be271_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1417104e0

// @f4 0x141710560
// <lambda_13ef19dcad05b1e57c00db787884b7e9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141710570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_13ef19dc_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141710570

// @f4 0x1417105b0
// <lambda_13ef19dcad05b1e57c00db787884b7e9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1417105c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_13ef19dc(ManagedObject* const& object)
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
}   // namespace f4m_1417105c0

// @f4 0x1417106d0
// BSStateMachineCallbackSingleton::`scalar deleting destructor'
namespace f4m_1417106e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dc1db8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a58610;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSStateMachineCallbackSingleton_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    DAT_145a58610 = 0;
    apArg1->m0 = DAT_142dc1db8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1417106e0

// @f4 0x141710730
// IStateMachineCallbackSingleton::`scalar deleting destructor'
namespace f4m_141710740 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIStateMachineCallbackSingleton@@)
class IStateMachineCallbackSingleton {
public:
    virtual ~IStateMachineCallbackSingleton() {}
};

// src: RTTI (slot 0 of IStateMachineCallbackSingleton's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IStateMachineCallbackSingleton* object, unsigned int flags)
{
    object->IStateMachineCallbackSingleton::~IStateMachineCallbackSingleton();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141710740

// @f4 0x141710790
// BSTSingletonSDM<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1417107a0 {
// BSStateMachineCallbackSingleton: the singleton object (destroyed through its virtual destructor).
class BSStateMachineCallbackSingleton {
public:
    virtual ~BSStateMachineCallbackSingleton();
};

extern BSStateMachineCallbackSingleton* g_145a58610;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSStateMachineCallbackSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSStateMachineCallbackSingletonSDM::KillSDM()
{
    if (g_145a58610) {
        g_145a58610->~BSStateMachineCallbackSingleton();
        g_145a58610 = nullptr;
    }
}
}   // namespace f4m_1417107a0

// @f4 0x1417107c0
// BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_1417107d0 {
// BSStateMachineCallbackSingleton: the singleton object (destroyed through its virtual destructor).
class BSStateMachineCallbackSingleton {
public:
    virtual ~BSStateMachineCallbackSingleton();
};

extern BSStateMachineCallbackSingleton* g_145a58610;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>
struct BSStateMachineCallbackSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSStateMachineCallbackSingletonSDMBase::KillSDM()
{
    if (g_145a58610) {
        g_145a58610->~BSStateMachineCallbackSingleton();
        g_145a58610 = nullptr;
    }
}
}   // namespace f4m_1417107d0

// @f4 0x142ae11d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae11e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae11e0
