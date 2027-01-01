#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141336570
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141336580 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141336580

// @f4 0x1413365c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413365d0 {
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
}   // namespace f4m_1413365d0

// @f4 0x141336610
// GameScript::MenuEventHandler::MenuEventHandler   bgsgamescriptmenueventhandler.cpp:265
namespace f4m_141336620 {
extern "C" void* DAT_145adcf00;
extern "C" void* DAT_1458d3308;
extern "C" char DAT_14380faf8[];
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);

class MenuOpenCloseEvent {};
class LooksMenuEvent {};
class TutorialEvent {};

template <class T>
struct __declspec(novtable) BSTEventSink {
    virtual void ReceiveEvent(T const*) = 0;
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class U>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() { DAT_145adcf00 = static_cast<T*>(this); }
};

struct EventLock : BSSpinLock {
    EventLock() { owningThread = 0; lockCount = 0; }
};

struct EventMap {
    char pad0[0xc];
    unsigned int first;
    unsigned int firstPad;
    unsigned int second;
    void* sentinel;
    char pad1[8];
    void* tail;

    EventMap() : first(0), firstPad(0), second(0), sentinel(DAT_14380faf8), tail(0) {}
};

struct ListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListenerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct RefBase {
    void** vtable;
    volatile long refCount;
};

struct VMPtr {
    RefBase* value;
    VMPtr() : value(0) {}
};

struct VMHolder {
    char pad[0xb0];
    RefBase* pVM;
};

namespace GameScript {
class MenuEventHandler
    : public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<LooksMenuEvent>
    , public BSTEventSink<TutorialEvent>
    , public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    VMPtr pVM;
    EventLock MenuOpenCloseLock;
    EventMap MenuOpenCloseEvents;
    EventLock LooksMenuEventLock;
    ListenerArray LooksMenuEventListeners;
    EventLock TutorialEventLock;
    EventMap TutorialEventListeners;

    MenuEventHandler();
};

MenuEventHandler::MenuEventHandler() {
    RefBase* next = reinterpret_cast<VMHolder*>(DAT_1458d3308)->pVM;
    RefBase* current = pVM.value;
    if (next != current) {
        if (next) {
            _InterlockedIncrement(&next->refCount);
        }
        pVM.value = next;
        if (current) {
            if (_InterlockedDecrement(&current->refCount) == 0)
                reinterpret_cast<void (*)(RefBase*, unsigned int)>(current->vtable[0])(current, 1);
        }
    }
}
}

// src: PC_PDB_2019 0x141336620
}   // namespace f4m_141336620

// @f4 0x141336730
// GameScript::MenuEventHandler::~MenuEventHandler   bgsgamescriptmenueventhandler.cpp:271
namespace f4m_141336740 {
// Forward declarations for callees
void BSTScatterTableBase_KillTable(void* a1, void* a2, char a3);
void BSTArray_Clear(void* a1, char a2);
void BSTArrayBase_dtor(void* a1);
void BSTArrayHeapAllocator_dtor(void* a1);

// Data symbols (vtables) - arrays so the name decays to the address
extern const void* DAT_142cb9d28[];
extern const void* DAT_142d90998[];
extern const void* DAT_142d909b0[];
extern const void* DAT_142d909c8[];
extern const void* DAT_142d909e0[];
extern const void* DAT_142d909f8[];
extern unsigned __int64 DAT_145adcf00;

// The NoOpFunctor static struct
extern void* BSTScatterTableKernel_NoOpFunctor[];

struct BSIntrusiveRefCounted {
    void** vtable;
    volatile long refCount;
};

// MenuEventHandler destructor // src: PDB 1.10.155
void __fastcall GameScript_MenuEventHandler_dtor(void* thisptr)
{
    // Set vtable for MenuOpenCloseEvent subobject
    *(const void**)thisptr = DAT_142d909c8;

    // Set vtables for LooksMenuEvent and TutorialEvent subobjects
    *(const void**)((char*)thisptr + 8) = DAT_142d909e0;
    *(const void**)((char*)thisptr + 0x10) = DAT_142d909f8;

    // Kill TutorialEventListeners scatter table at offset 0x90
    BSTScatterTableBase_KillTable((char*)thisptr + 0x90, BSTScatterTableKernel_NoOpFunctor, 1);

    // Clear LooksMenuEventListeners BSTArray at offset 0x68
    BSTArray_Clear((char*)thisptr + 0x68, 1);

    // Destroy BSTArrayBase at offset 0x78
    BSTArrayBase_dtor((char*)thisptr + 0x78);

    // Destroy BSTArrayHeapAllocator at offset 0x68
    BSTArrayHeapAllocator_dtor((char*)thisptr + 0x68);

    // Kill MenuOpenCloseEvents scatter table at offset 0x38
    BSTScatterTableBase_KillTable((char*)thisptr + 0x38, BSTScatterTableKernel_NoOpFunctor, 1);

    // Release pVM reference at offset 0x20
    BSIntrusiveRefCounted* pVM = *(BSIntrusiveRefCounted**)((char*)thisptr + 0x20);
    if (pVM != nullptr) {
        if (_InterlockedDecrement(&pVM->refCount) == 0) {
            ((void(__fastcall*)(BSIntrusiveRefCounted*, int))pVM->vtable[0])(pVM, 1);
        }
    }

    // Restore remaining vtables
    *(const void**)((char*)thisptr + 0x10) = DAT_142d909b0;
    *(const void**)((char*)thisptr + 8) = DAT_142d90998;
    *(const void**)thisptr = DAT_142cb9d28;

    // Clear singleton pointer
    DAT_145adcf00 = 0;
}
}   // namespace f4m_141336740

// @f4 0x141336800
// GameScript::MenuEventHandler::RegisterForAllGameEvents   bgsgamescriptmenueventhandler.cpp:277
namespace f4m_141336810 {
struct FUN_141336810_Base {
    char unknown0[8];
};

struct FUN_141336810_Object {
    char unknown0[8];
    FUN_141336810_Base sinkA;
    FUN_141336810_Base sinkB;

    void GameScript_MenuEventHandler_RegisterForAllGameEvents();
};

struct FUN_141336810_Manager {
    char unknown0[0x18];
    char registry[0x108];
    char listeners[8];
};

struct FUN_141336810_Other {
    char unknown0[8];
    char listeners[8];
};

void BSTEventSource_RegisterSink(void* registry, FUN_141336810_Object* object);
void BSTEventSource_RegisterSink_2(void* listeners, FUN_141336810_Base* sink);
void BSTEventSource_RegisterSink_3(void* listeners, FUN_141336810_Base* sink);

extern FUN_141336810_Manager* DAT_1458d0898;
extern FUN_141336810_Other* DAT_145a675a0;

// Removes the object from the manager's registry and from both listener lists.
void FUN_141336810_Object::GameScript_MenuEventHandler_RegisterForAllGameEvents()
{
    FUN_141336810_Base* sink = 0;
    if (DAT_1458d0898) {
        BSTEventSource_RegisterSink(DAT_1458d0898->registry, this);
        BSTEventSource_RegisterSink_2(DAT_1458d0898->listeners, this ? &sinkB : 0);
    }
    if (DAT_145a675a0) {
        if (this) {
            sink = &sinkA;
        }
        BSTEventSource_RegisterSink_3(DAT_145a675a0->listeners, sink);
    }
}
}   // namespace f4m_141336810

// @f4 0x141336880
// GameScript::MenuEventHandler::UnregisterForAllGameEvents   bgsgamescriptmenueventhandler.cpp:289
namespace f4m_141336890 {
extern void* DAT_1458d0898;
extern void* DAT_145a675a0;
extern "C" void BSTEventSource_UnregisterSink(void*, void*);
extern "C" void BSTEventSource_UnregisterSink_2(void*, void*);
extern "C" void BSTEventSource_UnregisterSink_3(void*, void*);
void GameScript_MenuEventHandler_UnregisterForAllGameEvents(const void* self) {

    if (DAT_1458d0898) {
        BSTEventSource_UnregisterSink((char*)DAT_1458d0898 + 0x18, (void*)self);
        void* sink = self ? (void*)((const char*)self + 0x10) : 0;
        BSTEventSource_UnregisterSink_2((char*)DAT_1458d0898 + 0x120, sink);
    }
    if (DAT_145a675a0) {
        void* sink = self ? (void*)((const char*)self + 8) : 0;
        BSTEventSource_UnregisterSink_3((char*)DAT_145a675a0 + 8, sink);
    }
}
}   // namespace f4m_141336890

// @f4 0x141336f40
// GameScript::MenuEventHandler::RegisterForMenuOpenCloseEvent   bgsgamescriptmenueventhandler.cpp:445
namespace f4m_141336f50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141336f50
{
    explicit ScopedMemoryContext_141336f50(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141336f50() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAutoLock_141336f50
{
    explicit BSAutoLock_141336f50(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_141336f50() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Context_141336f50
{
    void* source;
};

struct Table_141336f50
{
    void GameScript_AddToMapAndCall(void* arg, Context_141336f50* context) throw();
};

struct Dispatcher_141336f50
{
    char pad00[0x28];
    BSSpinLock lock;                  // 0x28
    Table_141336f50 table;            // 0x30

    void GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(void** source, void* arg);
};

void Dispatcher_141336f50::GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(void** source, void* arg)
{
    if (*source)
    {
        ScopedMemoryContext_141336f50 memoryContext(0x12);
        BSAutoLock_141336f50 guard(&lock);
        Context_141336f50 context = { source };
        table.GameScript_AddToMapAndCall(arg, &context);
    }
}
}   // namespace f4m_141336f50

// @f4 0x1413370c0
// GameScript::MenuEventHandler::UnregisterForAllMenuOpenCloseEvents   bgsgamescriptmenueventhandler.cpp:476
namespace f4m_1413370d0 {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // thread-local load marker

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

extern void GameScript_UnregisterForAllEvents(void* apObject, const void* pEmptyString, void* pMenuOpenCloseEvents);
extern void BSFixedString_ctor(void* dst, const void* src);
extern __int64 atexit_f(void (*destructor)(void*));
extern void QEmptyString_2_destroy_empty(void* p);

extern unsigned DAT_1458d4178;
extern unsigned char DAT_1458d4170[];
extern const unsigned char DAT_142c4bb83[];

// src: PDB 1.10.155
struct MenuEventHandler
{
    char pad0[0x28];
    BSSpinLock MenuOpenCloseLock;    // 0x28
    void* MenuOpenCloseEvents;       // 0x30
};

// src: PDB 1.10.155
struct BSTSmartPointer
{
    void* pPtr;
};

// Saves the thread-local load marker on entry.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(etMemContextS) { etMemContextS = 18; }
};

// Holds the spin lock pointer.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(MenuEventHandler* apHandler) : lock(&apHandler->MenuOpenCloseLock) {}
};

// GameScript::MenuEventHandler::UnregisterForAllMenuOpenCloseEvents  // src: PDB 1.10.155
void GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(MenuEventHandler* apHandler, BSTSmartPointer* apObject)
{
    if (apObject->pPtr != nullptr)
    {
        GuardHolder guard;
        LockHolder holder(apHandler);

        BSSpinLock_Lock(holder.lock, nullptr);

        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1u;
            BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }

        GameScript_UnregisterForAllEvents(apObject, DAT_1458d4170, &apHandler->MenuOpenCloseEvents);

        if (holder.lock != nullptr)
        {
            holder.lock->Unlock();
        }

        etMemContextS = guard.saved;
    }
}
}   // namespace f4m_1413370d0

// @f4 0x141337260
// GameScript::MenuEventHandler::UnregisterForLooksMenuEvent   bgsgamescriptmenueventhandler.cpp:581
namespace f4m_141337270 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    int Find(const T& item) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (static_cast<T*>(data)[i] == item)
                index = i;
        }
        return index;
    }
};

void BSTArray_Remove(BSTArray<void*>* array, uint32_t index, uint32_t count) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct ListenerRegistry {
    char pad[0x60];
    BSSpinLock lock;
    BSTArray<void*> listeners;
};

// src: reasoned name (removes an entry from a lock-guarded pointer array)
void RemoveRegisteredListener(ListenerRegistry* registry, void** item)
{
    if (*item) {
        ScopedThreadContext context(0x12);
        BSAutoLock guard(&registry->lock);
        int index = registry->listeners.Find(*item);
        if (index != -1)
            BSTArray_Remove(&registry->listeners, index, 1);
    }
}
}   // namespace f4m_141337270

// @f4 0x141337350
// GameScript::MenuEventHandler::RegisterForTutorialEvent   bgsgamescriptmenueventhandler.cpp:598
namespace f4m_141337360 {
extern __declspec(thread) int etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, int unk) throw();
void GameScript_AddToMapAndCall_2(void* a, void* c, void* const& b) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t expected = lock->lockCount;
            uint32_t desired = expected - 1;
            if (desired == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, desired, expected);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct A {
    uint8_t pad0[0x80];
    BSSpinLock lock;
};

struct B {
    void* ptr;
};

void GameScript_MenuEventHandler_RegisterForTutorialEvent(A* a, B* b, void* c)
{
    if (b->ptr != 0)
    {
        ContextGuard guard(0x12);
        AutoLock lock(&a->lock);
        GameScript_AddToMapAndCall_2((uint8_t*)a + 0x88, c, b);
    }
}
}   // namespace f4m_141337360

// @f4 0x1413374d0
// GameScript::MenuEventHandler::UnregisterForAllTutorialEvents   bgsgamescriptmenueventhandler.cpp:631
namespace f4m_1413374e0 {
// src: PC_PDB_2019 0x1413374e0
// GameScript::MenuEventHandler::UnregisterForAllTutorialEvents (Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp):
// drops every tutorial-event registration of a script object, under the tutorial lock and the script memory context.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString();

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

class MenuOpenCloseEvent;
class LooksMenuEvent;
class TutorialEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSingletonSDM : public BSTSDMTraits<T>, public Buffer<T>
{
};

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList;
    }

    // BSTHashMap<BSFixedString, BSTSmartPointer<Internal::EventRegistrationObjectList>> (scatter table).
    struct EventRegistrationMap
    {
        uint64_t uiHashPad;
        uint32_t uiPad08;
        uint32_t uiCapacity;
        uint32_t uiFree;
        uint32_t uiGood;
        void* pSentinel;
        uint64_t uiAllocatorPad;
        void* pEntries;
    };

    class MenuEventHandler : public BSTEventSink<MenuOpenCloseEvent>,
                             public BSTEventSink<LooksMenuEvent>,
                             public BSTEventSink<TutorialEvent>,
                             public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object>& apObject) throw();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        BSSpinLock MenuOpenCloseLock;
        EventRegistrationMap MenuOpenCloseEvents;
        BSSpinLock LooksMenuEventLock;
        BSTArray<BSTSmartPointer<BSScript::Object> > LooksMenuEventListeners;
        BSSpinLock TutorialEventLock;
        EventRegistrationMap TutorialEvents;
    };
}

// The function-local `static BSFixedString empty("")` of UnregisterForAllTutorialEvents, its init guard and its
// atexit destructor thunk (spelled out so they bind to the game's data).
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void QEmptyString_2_destroy_empty();

// GameScript::`anonymous namespace'::UnregisterForAllEvents<GameScript::Internal::EventRegistrationObjectList>
void GameScript_UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object>& apObject, const BSFixedString& aEventName,
                   GameScript::EventRegistrationMap& arEvents) throw();

void GameScript::MenuEventHandler::UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object>& apObject) throw()
{
    if (apObject)
    {
        MemoryContextScope context(0x12);
        BSAutoLock<BSSpinLock> locker(TutorialEventLock);
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        GameScript_UnregisterForAllEvents(apObject, DAT_1458d4170, TutorialEvents);
    }
}
}   // namespace f4m_1413374e0

// @f4 0x1413375c0
// GameScript::MenuEventHandler::ValidMenuName   bgsgamescriptmenueventhandler.cpp:489
namespace f4m_1413375d0 {
extern void* DAT_1458d0898;

uint8_t UI_IsMenuRegistered(void*);

bool GameScript_MenuEventHandler_ValidMenuName()
{
    if (DAT_1458d0898 != 0) {
        if (UI_IsMenuRegistered(DAT_1458d0898) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413375d0

// @f4 0x141337790
// GameScript::MenuEventHandler::ProcessEvent   bgsgamescriptmenueventhandler.cpp:544
namespace f4m_1413377a0 {
extern __declspec(thread) int etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, int unk) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t expected = lock->lockCount;
            uint32_t desired = expected - 1;
            if (desired == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, desired, expected);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct TutorialEvent {
    uint64_t unk0;
    void* msg;
};

struct DispatchFunctor {
    void* handler;
    const TutorialEvent* arEvent;
    void** passocMessage;
};

void GameScript_GetFromMapCallAndClear(void* listeners, const TutorialEvent& arEvent, DispatchFunctor& dispatchFunctor) throw();

uint32_t GameScript_MenuEventHandler_ProcessEvent(uint8_t* self, const TutorialEvent& arEvent, void* __formal)
{
    ContextGuard guard(0x12);
    void* passocMessage = arEvent.msg;
    DispatchFunctor dispatchFunctor;
    dispatchFunctor.handler = self - 0x10;
    dispatchFunctor.arEvent = &arEvent;
    dispatchFunctor.passocMessage = &passocMessage;
    AutoLock lock((BSSpinLock*)(self + 0x70));
    GameScript_GetFromMapCallAndClear(self + 0x78, arEvent, dispatchFunctor);
    return 0;
}
}   // namespace f4m_1413377a0

// @f4 0x141337ad0
// GameScript::Internal::EventRegistrationObjectList::RemoveRegistration   bgsgamescriptmenueventhandler.cpp:114
namespace f4m_141337ae0 {
struct TableEntry_141337ae0;

// A hash table keyed by 64-bit values.
struct Table_141337ae0
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_141337ae0* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_141337ae0
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_141337ae0 table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt(Table_141337ae0* table, TableEntry_141337ae0* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool Internal_EventRegistrationObjectList_RemoveRegistration(TableOwner_141337ae0* owner, const uint64_t* key)
{
    Table_141337ae0* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_141337ae0

// @f4 0x141337b20
// GameScript::Internal::EventRegistrationObjectList::HandleEvent   bgsgamescriptmenueventhandler.cpp:123
namespace f4m_141337b30 {
class BSFixedString;
namespace BSScript {
class IVirtualMachine;
class Object;
}

class BSIntrusiveRefCounted {
    uint32_t refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultHashPolicy;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
    T* ptr;
};

// src: reasoned names for the hash table's slot metadata and storage.
template <class T, class HashPolicy>
struct BSTSet {
    struct Entry {
        T value;
        Entry* next;
    };

    class const_iterator {
    public:
        const_iterator(const BSTSet& table, bool atEnd)
            : current(nullptr), limit(nullptr)
        {
            const Entry* entries = table.allocator.entries;
            if (entries) {
                limit = entries + table.capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = entries;
                    while (CanSkipEntry())
                        ++current;
                }
            }
        }

        const T& operator*() const { return current->value; }
        bool operator!=(const const_iterator& rhs) const { return current != rhs.current; }

        const_iterator& operator++()
        {
            do {
                ++current;
            } while (CanSkipEntry());
            return *this;
        }

    private:
        bool CanSkipEntry() const { return current < limit ? current->next == nullptr : false; }

        const Entry* current;
        const Entry* limit;
    };

    const_iterator begin() const { return const_iterator(*this, false); }
    const_iterator end() const { return const_iterator(*this, true); }

    uint64_t hashState;
    uint32_t tableSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;

    struct {
        uint64_t allocatorState;
        Entry* entries;
    } allocator;
};

namespace GameScript {
namespace Internal {

class EventRegistrationObjectList : public BSIntrusiveRefCounted {
public:
    void HandleEvent(BSScript::IVirtualMachine& aVM, const BSFixedString& arMenuName, bool abOpening);

private:
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
           BSTScatterTableDefaultHashPolicy> RegistrationSet;
};

}
}

namespace {

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> RegisteredObject;
typedef BSTSet<RegisteredObject, BSTScatterTableDefaultHashPolicy> RegistrationTable;

// src: reasoned names for the event dispatch captures and visitation results.
struct MenuEventDispatch {
    BSScript::IVirtualMachine& vm;
    const BSFixedString& menuName;
    bool& opening;
};

enum VisitResult { Stop, Continue };
const uint32_t MenuEventMemoryContext = 18;

// src: reasoned name for the scoped thread allocation context override.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

}

extern "C" VisitResult lambda_5fa9d02a_op_call(const MenuEventDispatch* dispatch, const RegisteredObject& object);

// src: PC_PDB_2019 0x141337b30
void GameScript::Internal::EventRegistrationObjectList::HandleEvent(
    BSScript::IVirtualMachine& aVM, const BSFixedString& arMenuName, bool abOpening)
{
    ScopedMemoryContext memoryContext(MenuEventMemoryContext);
    const MenuEventDispatch dispatch = {aVM, arMenuName, abOpening};

    RegistrationTable::const_iterator current = RegistrationSet.begin();
    const RegistrationTable::const_iterator end = RegistrationSet.end();
    VisitResult result = Continue;
    for (; current != end && result == Continue; ++current)
        result = lambda_5fa9d02a_op_call(&dispatch, *current);
}
}   // namespace f4m_141337b30

// @f4 0x141337d90
// GameScript::Internal::EventRegistrationObjectList::Save   bgsgamescriptmenueventhandler.cpp:182
namespace f4m_141337da0 {
// src: reasoned (buffered write cursor used by BSStorage)
struct BSStorageBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor; // 0x10
};

// src: reasoned (BSStorage stream with optional write buffer and virtual Write at slot 5)
class BSStorageStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int32_t Write(uint32_t numBytes, const void* data); // slot 5

    uint64_t unk08;
    BSStorageBuffer* buffer; // 0x10
    bool useBuffer;          // 0x18
};

int32_t BSStorage_PrepareStreamBuffer(BSStorageStream* stream, uint32_t numBytes);

// Writes a 32-bit value to the stream, using the direct buffer when enabled.
inline int32_t WriteUInt32(BSStorageStream* stream, const uint32_t& value)
{
    int32_t error;
    if (stream->useBuffer && stream->buffer)
    {
        error = BSStorage_PrepareStreamBuffer(stream, 4);
        if (error == 0)
        {
            BSStorageBuffer* buf = stream->buffer;
            memcpy(buf->cursor, &value, 4);
            buf->cursor += 4;
        }
    }
    else
    {
        error = stream->Write(4, &value);
    }
    return error;
}

// src: reasoned (serialization context passed to the entry writer)
struct ScriptEventSaveContext
{
    BSStorageStream* stream;
    void* owner;
};

// src: reasoned (counted entry range stored at +0x10)
struct ScriptEventEntryList
{
    uint32_t unk00;
    uint32_t end;   // 0x04
    uint32_t begin; // 0x08
};

void BSTScatterTableBase_ForEachImpl(ScriptEventEntryList* list, ScriptEventSaveContext** context);

// src: reasoned (GameScript event list owner that serializes its entry count and items)
struct ScriptEventListOwner
{
    bool SaveEventList(void* owner, void*, BSStorageStream* stream); // src: reasoned

    uint64_t unk00;
    uint64_t unk08;
    ScriptEventEntryList list; // 0x10
};

// src: reasoned (writes the entry count to the stream and serializes each entry on success)
bool ScriptEventListOwner::SaveEventList(void* owner, void*, BSStorageStream* stream)
{
    ScriptEventSaveContext context;
    context.stream = stream;
    context.owner = owner;
    ScriptEventEntryList* entries = &list;
    uint32_t count = entries->end - entries->begin;
    bool ok = WriteUInt32(stream, count) == 0;
    if (ok)
    {
        ScriptEventSaveContext* contextPtr = &context;
        BSTScatterTableBase_ForEachImpl(entries, &contextPtr);
    }
    return ok;
}
}   // namespace f4m_141337da0

// @f4 0x141337e40
// GameScript::Internal::EventRegistrationObjectList::Load   bgsgamescriptmenueventhandler.cpp:205
namespace f4m_141337e50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141337e50
{
    explicit ScopedMemoryContext_141337e50(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141337e50() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Args_141337e50
{
    void* second;
    void* first;
};

struct Owner_141337e50
{
    uint8_t pad00[8];
    uint8_t sub[1];             // 0x08

    void Internal_EventRegistrationObjectList_Load(void* a, void* unused, void* b, void* c);
};

void GameScript_LoadSet(void* sub, Args_141337e50* args, void* b, void* c) throw();

void Owner_141337e50::Internal_EventRegistrationObjectList_Load(void* a, void* unused, void* b, void* c)
{
    ScopedMemoryContext_141337e50 context(0x12);
    Args_141337e50 args;
    args.second = b;
    args.first = a;
    GameScript_LoadSet(sub, &args, b, c);
}
}   // namespace f4m_141337e50

// @f4 0x141337eb0
// GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog   bgsgamescriptmenueventhandler.cpp:239
namespace f4m_141337ec0 {
struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


template <class Key, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<Key, HashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
    class Object;
    class ErrorLogger;
}

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList : public BSIntrusiveRefCounted
        {
        public:
            // The DumpEventInformationToLog lambda's captures; its call operator is out of line (a lambda type cannot be named here).
            struct DumpObjectFunctor
            {
                BSContainer::ForEachResult lambda_f9f22f9d_op_call(const BSTSmartPointer<BSScript::Object>& arspObject) const;
                BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& arspObject) const { return lambda_f9f22f9d_op_call(arspObject); }
                const char* pLinePrefix;
                const char* pEventMessage;
                const char* pEventData;
                unsigned __int64 uiObject;
                const BSFixedString& rScriptName;
                BSScript::ErrorLogger& rLogger;
            };

            void DumpEventInformationToLog(const char* apLinePrefix, const char* apEventMessage, const char* apEventData, unsigned __int64 aObject,
                                           const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;

            BSTSet<BSTSmartPointer<BSScript::Object>, BSTScatterTableDefaultHashPolicy> RegistrationSet;
        };

        // src: PC_PDB_2019 0x141337ec0
        void EventRegistrationObjectList::DumpEventInformationToLog(const char* apLinePrefix, const char* apEventMessage, const char* apEventData,
                                                                    unsigned __int64 aObject, const BSFixedString& aScriptName,
                                                                    BSScript::ErrorLogger& arLogger) const
        {
            DumpObjectFunctor kFunctor = {apLinePrefix, apEventMessage, apEventData, aObject, aScriptName, arLogger};
            RegistrationSet.ForEach(kFunctor);
        }
    }
}
}   // namespace f4m_141337ec0

// @f4 0x1413380e0
// <lambda_3f5623e42efbb25feab69a80646642a1>::operator()   bgsgamescriptmenueventhandler.cpp:131
namespace f4m_1413380f0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Variable_FromString(void* var, const void* s);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx_1413380f0 {
    uint32_t saved;
    MemCtx_1413380f0(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_1413380f0() { etMemContextS = saved; }
};

struct TypeInfo_1413380f0 {
    uint64_t raw;
    TypeInfo_1413380f0() {}
    TypeInfo_1413380f0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1413380f0 {
    TypeInfo_1413380f0 type;
    uint64_t value;
    Variable_1413380f0() {}
    Variable_1413380f0(TypeInfo_1413380f0 ty) : type(ty), value(0) {}
    ~Variable_1413380f0() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_1413380f0& other) {
        TypeInfo_1413380f0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1413380f0 {
    uint64_t pad;
    Variable_1413380f0* data;
};

struct Src_1413380f0 {
    const void* f00;
    uint64_t f08;
    const bool* f10;
};

// src: PC_PDB_2019 0x1413380f0
bool PackStruct_1413380f0(const Src_1413380f0& src, VarArray_1413380f0& outArr) {
    MemCtx_1413380f0 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        Variable_1413380f0 tmp(TypeInfo_1413380f0(2));
        BSScript_Variable_FromString(&tmp, src.f00);
        tmp.Swap(outArr.data[0]);
    }
    {
        bool b1 = *src.f10;
        Variable_1413380f0 tmp(TypeInfo_1413380f0(5));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_1413380f0

// @f4 0x141338380
// <lambda_756bd23804314ebe6f44aa82db90dd5f>::operator()   bgsgamescriptmenueventhandler.cpp:158
namespace f4m_141338390 {
// src: PC_PDB_2019 0x141338390

extern "C" unsigned int _tls_index;
extern "C" __declspec(thread) unsigned int etMemContextS;

namespace BSScript {
class TypeInfo {
public:
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    TypeInfo() {}
    TypeInfo(unsigned int t) { raw = 0; type = t; }
};
class Variable {
public:
    TypeInfo m_type;
    unsigned __int64 m_data;
    void FromString(BSFixedString const&);
private:
    void Cleanup();
    friend struct VarAccess;
};
struct VarAccess { static void cleanup(Variable& v) { v.Cleanup(); } };
}
class BSScrapArrayAllocator {};
template<class T, class A>
class BSTArray {
public:
    bool SetSize(unsigned int);
    char pad00[8];
    T* data;
};
extern "C" void BSScript_Internal_CreateVarFromValue(BSScript::Variable&, void*, void*);
struct Captures { void* string; void* second; void* message; };
struct Saved { unsigned int v; };
struct ArgsRef { BSTArray<BSScript::Variable,BSScrapArrayAllocator>* p; };
struct U64W { unsigned __int64 v; };

static inline void swap64(unsigned __int64& a, unsigned __int64& b)
{
    unsigned __int64 tmp = a;
    a = b;
    b = tmp;
}

extern "C" bool lambda_756bd238_op_call(Captures* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs)
{
    ArgsRef ar = { arArgs };
    Saved sv = { etMemContextS };
    etMemContextS = 0x12;

    ar.p->SetSize(2);

    BSScript::Variable temp;
    temp.m_type = BSScript::TypeInfo(2);
    temp.m_data = 0;
    temp.FromString(*(BSFixedString*)self->string);

    BSScript::Variable* vars = ar.p->data;
    U64W keep = { temp.m_type.raw };
    temp.m_type.raw = vars[0].m_type.raw;
    vars[0].m_type.raw = keep.v;
    swap64(temp.m_data, vars[0].m_data);
    BSScript::VarAccess::cleanup(temp);

    BSScript_Internal_CreateVarFromValue(temp, *(void**)self->message, self->second);
    BSScript::Variable* vars2 = ar.p->data;
    U64W keep2 = { temp.m_type.raw };
    temp.m_type.raw = vars2[1].m_type.raw;
    vars2[1].m_type.raw = keep2.v;
    swap64(temp.m_data, vars2[1].m_data);
    BSScript::VarAccess::cleanup(temp);

    etMemContextS = sv.v;
    return true;
}
}   // namespace f4m_141338390

// @f4 0x1413384c0
// <lambda_641fe83ae00fadf93497ef97a39c3a2f>::operator()   bgsgamescriptmenueventhandler.cpp:184
namespace f4m_1413384d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
};

struct Object2
{
    Object4* m0;
    Object3* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int vf5(int, void*);
    uint8_t pad8[0x8];
    Object5* m10;
    unsigned char m18;
};

struct Object5
{
    uint8_t pad0[0x10];
    Object6* m10;
};

struct Object6
{
    void* m0;
};

extern "C" int BSStorage_PrepareStreamBuffer(void*, unsigned __int64);

unsigned int lambda_641fe83a_op_call(Object2* apArg1, Object* apArg2)
{
    void* tmp = apArg1->m8->vf8(apArg2->m0);
    Object4* storage = apArg1->m0;
    int result;
    if (storage->m18 != 0 && storage->m10 != 0)
    {
        result = BSStorage_PrepareStreamBuffer(storage, 8);
        if (result == 0)
        {
            Object5* buffer = storage->m10;
            Object6* ptr = buffer->m10;
            ptr->m0 = tmp;
            ++buffer->m10;
        }
    }
    else
    {
        result = storage->vf5(8, &tmp);
    }
    return result == 0;
}
}   // namespace f4m_1413384d0

// @f4 0x141338570
// <lambda_fe3797e5ae13b10483a2ff9fa92753a5>::operator()   bgsgamescriptmenueventhandler.cpp:208
namespace f4m_141338580 {
struct Provider141338580 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator141338580 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context141338580 {
    Provider141338580* provider;
    Validator141338580* validator;
};

struct ErrorCapture141338580 {
    void* vtable;
    void** capturedPtr;
};

struct Message141338580 {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString141338580 {
    void* data;
};

struct ErrorHandler141338580 {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture141338580* capture, uint32_t flags);
    long refCount;
};

struct Global141338580 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler141338580* handler;
};

extern Global141338580* DAT_1458d3308;
extern "C" char DAT_142d90b40[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture141338580* capture);
void BSFixedString_ctor_2(ErrorString141338580* message);
void BSFixedString_dtor(ErrorString141338580* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture141338580* capture);

bool lambda_fe3797e5_op_call(Context141338580* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler141338580* handler = 0;
        ErrorHandler141338580* candidate = DAT_1458d3308->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message141338580 msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture141338580*)&msg.m_vtable);
        msg.m_vtable = DAT_142d90b40;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor_2((ErrorString141338580*)&msg.m_msg);

        handler->report((ErrorCapture141338580*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString141338580*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture141338580*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace f4m_141338580

// @f4 0x1413386a0
// <lambda_4cddb4c3d1e852dee754f0f6a6c0e6fc>::operator()   bgsgamescriptmenueventhandler.cpp:219
namespace f4m_1413386b0 {
extern "C" {
    extern const char DAT_142d90a50[];
    extern const char DAT_142c4bb83[];
    void BSStringT_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_op_shift_left(void* dst, const char* s);
}

struct _FmtBuf_1413386b0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_1413386b0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_1413386b0(void*** a, void* dst) {
    _FmtBuf_1413386b0 b;
    BSStringT_SPrintF(&b, DAT_142d90a50, **a);
    BSFixedString_op_shift_left(dst, b.CStr());
}
}   // namespace f4m_1413386b0

// @f4 0x141338740
// <lambda_f9f22f9d5a3435c9c51ef0b85dcf6779>::operator()   bgsgamescriptmenueventhandler.cpp:241
namespace f4m_141338750 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    int lambda_f9f22f9d_op_call(Object* apArg2);
};

struct StackObj30
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142d90b58[];
void BSFixedString_ctor_2(void*);
void BSFixedString_dtor(void*);
int BSFixedString_QLength(void*);
void* BSScript_Object_GetHandle(void*);
void BSScript_ICachedErrorMessage_ctor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);
void BSScript_ErrorLogger_PostCachedError(void*, void*, unsigned int);
bool BSScript_IsTypeOrParentType(void*, void*);

int Object2::lambda_f9f22f9d_op_call(Object* apArg2)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    if (apArg2->m0 != 0 && BSScript_Object_GetHandle(apArg2->m0) == this->m18)
    {
        if (BSFixedString_QLength(this->m20) == 0 || BSScript_IsTypeOrParentType(this->m20, apArg2->m0) != 0)
        {
            (&tmp2.m20)[0] = apArg2;
            (&tmp2.m8)[0] = this->m0;
            (&tmp2.m10)[0] = this->m8;
            (&tmp2.m18)[0] = this->m10;
            void* value2 = this->m28;
            BSScript_ICachedErrorMessage_ctor(&tmp);
            tmp.m0 = DAT_142d90b58;
            tmp.m8 = &tmp2.m8;
            BSFixedString_ctor_2(&tmp2.m0);
            BSScript_ErrorLogger_PostCachedError(value2, &tmp, 0);
            BSFixedString_dtor(&tmp2.m0);
            BSScript_ICachedErrorMessage_dtor(&tmp);
        }
    }
    return 1;
}
}   // namespace f4m_141338750

// @f4 0x141338840
// <lambda_87334e7a78cdc01ad5d8bb47ea8caf90>::operator()   bgsgamescriptmenueventhandler.cpp:247
namespace f4m_141338850 {
class BSFixedString
{
public:
    BSFixedString &operator=(const char *text);
};

struct Source
{
    void *object;
};

struct Registration
{
    const char *prefix;
    const char *name;
    const char *event;
    Source *source;
};

struct TextBuffer
{
    char data[1024];
    const char *text;
    uint32_t length;
};

void BSScript_Object_CastToString(void *object, char *buffer, uint32_t size, int flags);
void BSStringT_SPrintF(TextBuffer *buffer, const char *format, ...);
extern char DAT_142c4bb83;

void lambda_87334e7a_op_call(Registration *registration, BSFixedString *result)
{
    char name[1024];
    BSScript_Object_CastToString(registration->source->object, name, 1024, 0);
    TextBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF(&buffer, "%s%s is registered for %s \"%s\"", registration->prefix,
                  name, registration->name, registration->event);
    *result = buffer.text ? buffer.text : &DAT_142c4bb83;
}
}   // namespace f4m_141338850

// @f4 0x1413388f0
// <lambda_8714908a1a07c5ad3e526ffb1f83741f>::operator()   bgsgamescriptmenueventhandler.cpp:324
namespace f4m_141338900 {
uint64_t BSFixedString_QString(uint64_t);

int64_t lambda_8714908a_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult161 = BSFixedString_QString(arg3);
    const uint64_t callResult271 = BSFixedString_QString(arg2);
    const uint32_t callResult381 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(callResult271), reinterpret_cast<const char*>(callResult161)));
    return static_cast<int64_t>(static_cast<int32_t>(callResult381));
}
}   // namespace f4m_141338900

// @f4 0x141338930
// <lambda_8714908a1a07c5ad3e526ffb1f83741f>::<helper_func_cdecl>   bgsgamescriptmenueventhandler.cpp:326
namespace f4m_141338940 {
extern "C" const char* BSFixedString_QString(void* object);

// src: reasoned name — compares two objects' names case-insensitively.
int64_t lambda_8714908a(void* self, void* other)
{
    const char* otherName = BSFixedString_QString(other);
    const char* ownName = BSFixedString_QString(self);
    return _stricmp(ownName, otherName);
}
}   // namespace f4m_141338940

// @f4 0x141338990
// <lambda_68cc1dcd31ddafd12cd6f76264a525b4>::operator()   bgsgamescriptmenueventhandler.cpp:328
namespace f4m_1413389a0 {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSStorage_WriteString(uint64_t, uint64_t, uint8_t);

bool lambda_68cc1dcd_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSFixedString_QString(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = BSStorage_WriteString(value2, callResult1, 1);
    return static_cast<uint32_t>(callResult2) == 0;
}
}   // namespace f4m_1413389a0

// @f4 0x141338ca0
// <lambda_7acb2a147d32b680edb952cc4104571e>::operator()   bgsgamescriptmenueventhandler.cpp:406
namespace f4m_141338cb0 {
uint64_t BSStorage_ReadString(uint64_t, uint64_t, uint8_t);

bool lambda_7acb2a14_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BSStorage_ReadString(value1, arg2, 1);
    return static_cast<uint32_t>(callResult1) == 0;
}
}   // namespace f4m_141338cb0

// @f4 0x141338d00
// <lambda_d1eaaa89d0c9d8fdc4a5d0b639f306a9>::operator()   bgsgamescriptmenueventhandler.cpp:467
namespace f4m_141338d10 {
struct ScatterTableEntry1412f4d80;

struct ScatterTable1412f4d80 {
    uint8_t reserved[0x10];
    uint8_t buckets[0x20];
    ScatterTableEntry1412f4d80* entry;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& out, uint64_t data, uint32_t len);
}

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable1412f4d80* table,
                   ScatterTableEntry1412f4d80* entry,
                   uint32_t crc,
                   const uint64_t* key,
                   uint64_t* scratch);

struct Closure {
    const uint64_t* key;
};

struct Argument {
    ScatterTable1412f4d80* table;
};

bool lambda_d1eaaa89_op_call(Closure* self, Argument* arg) {
    const uint64_t* key = self->key;
    ScatterTable1412f4d80* table = arg->table;
    uint32_t crc;
    uint8_t scratch;
    BSCRC32::GenerateCRC(crc, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(
        reinterpret_cast<ScatterTable1412f4d80*>(table->buckets),
        table->entry, crc, key, reinterpret_cast<uint64_t*>(&scratch));
}
}   // namespace f4m_141338d10

// @f4 0x141338f30
// <lambda_55872eda7971030057a292dfb64e1621>::operator()   bgsgamescriptmenueventhandler.cpp:526
namespace f4m_141338f40 {
namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() : uiRawType(0) {}
    explicit TypeInfo(RawType aeType) : uiRawType(0) { eRawType = aeType; }

    RawType GetRawType() const;

    union
    {
        RawType eRawType;
        unsigned __int64 uiRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    Variable() : uiValue(0) {}
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetUInt(unsigned int auiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = auiValue;
    }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup();
};

}   // namespace BSScript

// src: PC_PDB_2019 (BSScrapArrayAllocator: scrap heap, block, capacity)
class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;       // 00
    void* pData;            // 08
    uint32_t uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, BSScrapArrayAllocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
};

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// The lambda from BGSGameScriptMenuEventHandler.cpp that packs the captured int as the event's only script argument.
struct PackMenuEventIntArgFunctor
{
    const unsigned int& ruiValue;

    bool operator()(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const throw();
};

// src: PC_PDB_2019 0x141338f40
bool PackMenuEventIntArgFunctor::operator()(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const throw()
{
    MemoryContextScope kScope(0x12);
    arArgs.SetSize(1);
    unsigned int uiValue = ruiValue;
    BSScript::TypeInfo kType(BSScript::TypeInfo::kInt);
    BSScript::Variable kArg(kType);
    kArg.SetUInt(uiValue);
    arArgs[0] = static_cast<BSScript::Variable&&>(kArg);
    return true;
}
}   // namespace f4m_141338f40

// @f4 0x1413390a0
// <lambda_12aeae8bfb4f43eb2b92f4c8b8b80b1b>::operator()   bgsgamescriptmenueventhandler.cpp:622
namespace f4m_1413390b0 {
// The hash of a key.  src: reasoned name
struct Hash
{
    unsigned int value;    // 0x00
    unsigned int m_pad04;  // 0x04
};

// The iterator the removal fills in.  src: reasoned name
struct Iter
{
    unsigned int m_index;   // 0x00
};

// The key holder.  src: reasoned name
struct Obj
{
    void* m_p0;   // 0x00
};

// The map.  src: reasoned name
struct Map
{
    char pad000[0x10];
    char m_x10[0x20];
    void* m_p30;   // 0x30
};

// The owner.  src: reasoned name
struct Self
{
    Obj* m_p0;   // 0x00
};

// The argument.  src: reasoned name
struct Some
{
    Map* m_p0;   // 0x00
};

// Computes the hash of the key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(Hash* aOut, void* aKey, unsigned int aSeed);

// Removes the entry for the key.  src: reasoned name
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt(void* aMap, void* aEntry, unsigned int aHash, void* aKey, Iter* aIter);

// Removes the entry for the key.
// src: reasoned name
void lambda_12aeae8b_op_call(Self* self, Some* a2)
{
    Obj* p = self->m_p0;
    Map* m = a2->m_p0;

    Hash h;
    BSCRC32_GenerateCRC(&h, p->m_p0, 0);

    Iter it;
    BSTScatterTableKernel_ConditionalRemoveAt((char*)m + 0x10, m->m_p30, h.value, p, &it);
}
}   // namespace f4m_1413390b0

// @f4 0x141339100
// <lambda_cf9010abb7164ecb03472e086f8f8daa>::operator()   bgsgamescriptmenueventhandler.cpp:652
namespace f4m_141339110 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_cf9010ab_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF(&buffer, "%sMenu Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_141339110

// @f4 0x141339190
// <lambda_f544f7e4c96c849154f85d4f0c255258>::operator()   bgsgamescriptmenueventhandler.cpp:661
namespace f4m_1413391a0 {
const char* BSFixedString_QString(const void* name) throw();
void Internal_EventRegistrationObjectList_DumpEventInformationToLog(void* target, const char* a, const char* b, const char* c, void* d, void* e, void* f);

struct Named_1413391a0
{
    char pad[0x40];
    const char* name;
};

struct Owner_1413391a0
{
    void* f0;
    void* f8;
    void* f10;
    Named_1413391a0* source;
};

int lambda_f544f7e4_op_call(Owner_1413391a0* self, void* name, void** target)
{
    if (*target)
    {
        const char* c = BSFixedString_QString(name);
        const char* n = self->source->name;
        Internal_EventRegistrationObjectList_DumpEventInformationToLog(*target, n ? n : "", "menu open/close events for", c, self->f0, self->f8, self->f10);
    }
    return 1;
}
}   // namespace f4m_1413391a0

// @f4 0x141339240
// <lambda_ff8660c1b816eace6a4f14fa376cb25e>::operator()   bgsgamescriptmenueventhandler.cpp:673
namespace f4m_141339250 {
struct RefHolder
{
    void* handle;
    void* name;
    void* logger;
    void* source;
};

struct RefOwner
{
    void* object;
};

struct ErrorContext
{
    void* source;
    void* owner;
};

struct CachedError
{
    void* vt;
    void* context;
};

struct ErrorFrame
{
    ErrorContext context;
    CachedError error;
    BSFixedString text;
};

extern unsigned char DAT_142d90b88[];

void* BSScript_Object_GetHandle(void*);
int BSFixedString_QLength(void*);
bool BSScript_IsTypeOrParentType(void*, void*);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSFixedString_ctor_2(void*);
void BSScript_ErrorLogger_PostCachedError(void*, void*, unsigned int);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

int lambda_ff8660c1_op_call(RefHolder* apArg1, RefOwner* apArg2)
{
    if (apArg2->object != 0 && BSScript_Object_GetHandle(apArg2->object) == apArg1->handle)
    {
        if (BSFixedString_QLength(apArg1->name) == 0 || BSScript_IsTypeOrParentType(apArg1->name, apArg2->object))
        {
            ErrorFrame frame;
            frame.context.source = apArg1->source;
            void* logger = apArg1->logger;
            frame.context.owner = apArg2;
            BSScript_ICachedErrorMessage_ctor(&frame.error);
            frame.error.vt = DAT_142d90b88;
            frame.error.context = &frame.context;
            BSFixedString_ctor_2(&frame.text);
            BSScript_ErrorLogger_PostCachedError(logger, &frame.error, 0);
            BSFixedString_dtor(&frame.text);
            BSScript_ICachedErrorMessage_dtor(&frame.error);
        }
    }
    return 1;
}
}   // namespace f4m_141339250

// @f4 0x141339330
// <lambda_3a36554dde02e3c535a6aa43f123ee97>::operator()   bgsgamescriptmenueventhandler.cpp:697
namespace f4m_141339340 {
char* BSFixedString_QString(char*);
void Internal_EventRegistrationObjectList_DumpEventInformationToLog(char*, char*, const char*, char*, char*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_3a36554d_op_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* result2 = BSFixedString_QString(arg1);
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value5 = *reinterpret_cast<char**>((value4 + 0x40));
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value7 = *reinterpret_cast<char**>(arg0);
        char* value8 = *reinterpret_cast<char**>(arg2);
        char* value9 = value5 != 0 ? value5 : DAT_142c4bb83;
        Internal_EventRegistrationObjectList_DumpEventInformationToLog(value8, value9, "tutorial event", result2, value7, value6, value3);
    }
    return 1;
}
}   // namespace f4m_141339340

// @f4 0x1413393d0
// <lambda_911f8ecd3382cb7f1385e89dbf10f842>::operator()   bgsgamescriptmenueventhandler.cpp:679
namespace f4m_1413393e0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* value);
    const char* c_str() const { return data ? data : ""; }

    const char* data;
};

class FixedLengthMemoryManagementPol
{
};

template <class CharT, uint32_t Size, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);
    const char* Get() const { return pData ? pData : ""; }

    CharT staticBuffer[Size];
    CharT* pData;
    uint32_t lengthInfo;
};

namespace BSScript
{
    class Object
    {
    public:
        void CastToString(char* buffer, uint32_t length, bool flag) const;
    };
}

struct ScriptObjectRef
{
    BSScript::Object* object;
};

struct MenuEventHandler
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSFixedString prefix;
};

struct MenuEventLogFunctor
{
    MenuEventHandler* handler;
    ScriptObjectRef* objectRef;

    void lambda_911f8ecd_op_call(BSFixedString& arMessage) const;
};

void MenuEventLogFunctor::lambda_911f8ecd_op_call(BSFixedString& arMessage) const
{
    char objectName[1024];
    objectRef->object->CastToString(objectName, sizeof(objectName), false);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.pData = 0;
    buffer.lengthInfo = 0;
    buffer.SPrintF("%s%s is registered for looks menu events", handler->prefix.c_str(), objectName);

    arMessage = buffer.Get();
}
}   // namespace f4m_1413393e0

// @f4 0x141339490
// <lambda_3a3c1c96d80fe48053891fb344c81f56>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413394a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a3c1c96_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413394a0

// @f4 0x141339510
// <lambda_ea62e13a1277128c915322c7f69c31c3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141339520 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ea62e13a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141339520

// @f4 0x141339580
// BSScript::Internal::CreateVarFromValue<BGSMessage>   bsscripttypetraitsobject.inl:44
namespace f4m_141339590 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x6c: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x6c, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x6c, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141339590

// @f4 0x1413397d0
// <lambda_3b9bc0708c3be3f640d39d719098df23>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413397e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b9bc070_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413397e0

// @f4 0x141339820
// <lambda_3b9bc0708c3be3f640d39d719098df23>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141339830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b9bc070(ManagedObject* const& object)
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
}   // namespace f4m_141339830

// @f4 0x1413398a0
// <lambda_98746db90af4cc76c2bd2e90529c4f67>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413398b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_98746db9_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1413398b0

// @f4 0x1413398c0
// <lambda_98746db90af4cc76c2bd2e90529c4f67>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413398d0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_98746db9(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1413398d0

// @f4 0x141339920
// <lambda_fb16b42b9f66e88dc3caf2fc1338de59>::operator()   bgsgamescriptutils.h:178
namespace f4m_141339930 {
namespace BSStorageDefs {
enum ErrorCode { E_NO_ERROR = 0 };
}

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSStorage {
public:
    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abTerminate);
};

struct SaveStorageWrapper {
    BSStorage* mpStorage;
    BSStorageDefs::ErrorCode WriteString(const BSFixedString& aKey, bool abTerminate) const {
        return mpStorage->WriteString(aKey.QString(), abTerminate);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

namespace GameScript {
bool SaveEmptySet(BSStorage& arStorage);

namespace Internal {
class EventRegistrationObjectList {
public:
    bool Save(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface,
              const BSScript::IHandleReaderWriter& arHandleReaderWriter,
              BSStorage& arStorage) const;
};
}
}

struct Lambda_fb16b42b9f66e88dc3caf2fc1338de59 {
    bool* pbSuccess;
    SaveStorageWrapper* pWrapper;
    const BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    const BSScript::IHandleReaderWriter* pHandleReaderWriter;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(const BSFixedString& aKey, GameScript::Internal::EventRegistrationObjectList* const& apValue) const;
};

// src: PC_PDB_2019 0x141339930
BSContainer::ForEachResult Lambda_fb16b42b9f66e88dc3caf2fc1338de59::operator()(
    const BSFixedString& aKey,
    GameScript::Internal::EventRegistrationObjectList* const& apValue) const
{
    *pbSuccess = *pbSuccess && (pWrapper->WriteString(aKey, true) == BSStorageDefs::E_NO_ERROR);
    if (apValue) {
        *pbSuccess = *pbSuccess && apValue->Save(*pSaveLoadInterface, *pHandleReaderWriter, *pStorage);
    } else {
        *pbSuccess = *pbSuccess && GameScript::SaveEmptySet(*pStorage);
    }
    return *pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141339930

// @f4 0x141339a00
// <lambda_d8beac9d3c655f78b182d2a53c786ef5>::operator()   bgsgamescriptmenueventhandler.cpp:53
namespace f4m_141339a10 {
// src: PC_PDB_2019 0x141339a10

struct ScatterTable {
    uint32_t pad00;
    uint32_t freeCount;
    uint32_t capacity;
    bool empty() const { return (freeCount - capacity) == 0; }
};

struct List {
    char pad_00[0x10];
    ScatterTable table;
    char pad_1C[0x14];
    void* entries;
};

struct MatchFunctor {};
void BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 key, unsigned int seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(void* table, void* entries, unsigned int crc, void* key, void* functor);

uint32_t lambda_d8beac9d_op_call(void* a_this, void* a_formal, List*& apList, bool& arbRemove)
{
    arbRemove = true;
    List* list = apList;
    if (list)
    {
        uint32_t crc;
        void* key = *(void**)a_this;
        BSCRC32_GenerateCRC(&crc, *(unsigned __int64*)key, 0);

        MatchFunctor functor;
        BSTScatterTableKernel_ConditionalRemoveAt(&list->table, list->entries, crc, key, &functor);

        arbRemove = apList->table.empty();
    }
    return 1;
}
}   // namespace f4m_141339a10

// @f4 0x141339a80
// BSScript::Internal::BindCObject<BGSMessage>   bsscripttypetraitsobject.inl:21
namespace f4m_141339a90 {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct _141339a90_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141339a90_Holder {
    void* f00;
    _141339a90_Ref* ref;
};

struct _141339a90_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141339a90_Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_141339a90_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141339a90_Self {
    _141339a90_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141339a90_Ctx* ctx, _141339a90_Target* tgt);
};

void __fastcall _141339a90_Self::ApplyValue(void* key, _141339a90_Ctx* ctx, _141339a90_Target* tgt) {
    _141339a90_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x6c, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141339a90

// @f4 0x14133a1a0
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount><BSScript::Object>   bstsmartpointer.h:152
namespace f4m_14133a1b0 {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* BSTSmartPointer_ctor(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace f4m_14133a1b0

// @f4 0x14133a5f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:606
namespace f4m_14133a600 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey14133a600 {
    bool operator==(const ScatterTableKey14133a600& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor(ScatterTableKey14133a600* key);

struct ScatterTableEntry14133a600
{
    ScatterTableKey14133a600 key;
    uint64_t value;
    ScatterTableEntry14133a600* next;
};

struct ScatterTable14133a600
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14133a600* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14133a600(ScatterTable14133a600* table, ScatterTableEntry14133a600* entries, uint32_t hash, const ScatterTableKey14133a600* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14133a600* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14133a600* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14133a600* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14133a600

// @f4 0x14133aaa0
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_5fa9d02a8c0d29e7c8536cc754a   bstset.h:102
namespace f4m_14133aab0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_5fa9d02a_op_call(void* context, Slot* slot);
int BSTSetBase_ForEach(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_5fa9d02a_op_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_14133aab0

// @f4 0x14133ab40
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_641fe83ae00fadf93497ef97a39   bstset.h:102
namespace f4m_14133ab50 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach_2(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_14133ab50

// @f4 0x14133ab60
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_74e9058b4ae61e64cdcb72d1bf4   bstset.h:102
namespace f4m_14133ab70 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_74e9058b_op_call(void* context, Slot* slot);
int BSTSetBase_ForEach_3(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_74e9058b_op_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_14133ab70

// @f4 0x14133ac00
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_dab78333c45009cba3647cd8539e2b53> >   bstarray.h:688
namespace f4m_14133ac10 {
struct Object;
void BSScript_Object_IncRef(Object* object);

struct ObjectPointer {
    __forceinline ObjectPointer(Object* object) : object(object) {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ObjectPointer(const ObjectPointer& other);
    Object* object;
};

struct Visitor;
uint32_t lambda_dab78333_op_call(Visitor* visitor, ObjectPointer object);

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    uint32_t BSTArray_ForEach(Visitor* visitor) const;

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

// Visits every object until the visitor stops.
template <>
uint32_t Array<Object*>::BSTArray_ForEach(Visitor* visitor) const {
    uint32_t result = 1;
    for (It it = begin(), last = end(); it != last; ++it) {
        result = lambda_dab78333_op_call(visitor, ObjectPointer(*it));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14133ac10

// @f4 0x14133aca0
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_f9f22f9d5a3435c9c51ef0b85dc   bstset.h:102
namespace f4m_14133acb0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_f9f22f9d_op_call(void* context, Slot* slot);
int BSTSetBase_ForEach_4(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_f9f22f9d_op_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_14133acb0

// @f4 0x14133ad40
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_fa07bce2feebbaac905ba33ce6f32d99> >   bstarray.h:700
namespace f4m_14133ad50 {
struct ScriptObject;

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ObjectArray
{
    void* pBuffer;          // +0x00
    unsigned __int64 cap;   // +0x08
    unsigned int iSize;     // +0x10
};

extern "C" void BSScript_Object_IncRef(ScriptObject* object);
extern "C" int lambda_fa07bce2_op_call(void* functor, ScriptObject** item);

extern "C" int BSTArray_ForEach_2(ObjectArray* array, void* functor)
{
    ScriptObject** pBuffer;
    if (array->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = (ScriptObject**)array->pBuffer;

    ScriptObject** end;
    if (array->iSize == 0)
        end = nullptr;
    else
        end = (ScriptObject**)array->pBuffer + array->iSize;

    if (pBuffer != end)
    {
        int result;
        do
        {
            ScriptObject* object = *pBuffer;
            ScriptObject** item = &object;
            if (object != nullptr)
                BSScript_Object_IncRef(object);
            result = lambda_fa07bce2_op_call(functor, item);
            if (result != 1)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return 1;
}
}   // namespace f4m_14133ad50

// @f4 0x14133ade0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_ff8660c1b816eace6a4f14fa376cb25e> >   bstarray.h:712
namespace f4m_14133adf0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_ff8660c1_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_ff8660c1_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14133adf0

// @f4 0x14133ae50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1505
namespace f4m_14133ae60 {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char DAT_142d90af8[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}

// src: PDB 1.10.155 - the interned string handle held in every scatter-table slot.
class BSFixedString
{
public:
	const char* pString;   // 00
};

// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	unsigned char gap00[0x40];   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	BSScript::Object* aObject;                       // 00
	BSFixedString aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned char gap00[4];            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	unsigned char gap08[0x18];         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void BSTScatterTableBase_ForEachImpl_2(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* BSFixedString_QString(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void Internal_EventRegistrationObjectList_DumpEventInformationToLog(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	BSScript::Object* aObject,
	BSFixedString aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133ae60 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::BSTScatterTableBase_ForEachImpl_2(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = BSFixedString_QString(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			Internal_EventRegistrationObjectList_DumpEventInformationToLog(current.entry->Value.pPtr, pString, DAT_142d90af8, pEventName,
				aFunctor.aObject, aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_14133ae60

// @f4 0x14133af30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1505
namespace f4m_14133af40 {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char DAT_142d90af8[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}

// src: PDB 1.10.155 - the interned string handle held in every scatter-table slot.
class BSFixedString
{
public:
	const char* pString;   // 00
};

// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	uint64_t field00,field08,field10,field18,field20,field28,field30,field38;   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	uint64_t aObject;                       // 00
	const BSFixedString* aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned int field00;            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	uint64_t field08,field10,field18;         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void BSTScatterTableBase_ForEachImpl_3(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* BSFixedString_QString(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void Internal_EventRegistrationObjectList_DumpEventInformationToLog(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	uint64_t aObject,
	const BSFixedString& aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133af40 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::BSTScatterTableBase_ForEachImpl_3(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = BSFixedString_QString(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			Internal_EventRegistrationObjectList_DumpEventInformationToLog(current.entry->Value.pPtr, pString, "menu open/close events for", pEventName,
				aFunctor.aObject, *aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_14133af40

// @f4 0x14133b010
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1520
namespace f4m_14133b020 {
int lambda_fb16b42b_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_4(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_fb16b42b_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_14133b020

// @f4 0x14133b0b0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_14133b0c0 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_5fa9d02a_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_5(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_5fa9d02a_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_14133b0c0

// @f4 0x14133b150
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_14133b160 {
namespace BSScript {
class Object;
class IVMSaveLoadInterface {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual uint64_t GetObjectID(const Object*);
};
}

namespace BSStorageDefs {
enum ErrorCode { Success, InsufficientSpace };
}

struct WriteBuffer {
    size_t capacity;
    unsigned char* start;
    unsigned char* cursor;

    size_t Used() const { return cursor - start; }
    size_t Available() const { return capacity - Used(); }
};

class BSStorage {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);
    uintptr_t unknown08;
    WriteBuffer* buffer;
    bool buffered;

    BSStorageDefs::ErrorCode Flush() {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Used()) {
            buffered = false;
            error = Write(buffer->Used(), buffer->start);
            buffered = true;
            buffer->cursor = buffer->start;
        }
        return error;
    }

    BSStorageDefs::ErrorCode Reserve(size_t size) {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Available() < size) {
            error = Flush();
            if (error == BSStorageDefs::Success && buffer->Available() < size)
                error = BSStorageDefs::InsufficientSpace;
        }
        return error;
    }

    BSStorageDefs::ErrorCode WriteID(const uint64_t& id) {
        BSStorageDefs::ErrorCode error;
        if (buffered && buffer) {
            error = Reserve(sizeof(id));
            if (error == BSStorageDefs::Success) {
                WriteBuffer& destination = *buffer;
                memcpy(destination.cursor, &id, sizeof(id));
                destination.cursor += sizeof(id);
            }
        } else {
            error = Write(sizeof(id), reinterpret_cast<const unsigned char*>(&id));
        }
        return error;
    }
};

struct lambda_641fe83ae00fadf93497ef97a39c3a2f {
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& ids;
};

template<class T> class BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> struct BSTSmartPointer { T* ptr; };
template<class T> class BSTScatterTableDefaultHashPolicy;
template<class T> class BSTScatterTableHeapAllocator;
template<class K, class V> class BSTSetKeyValuePolicy;
template<class K, class V, template<class,class> class Policy>
struct BSTScatterTableEntry {
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, template<class,class> class Policy, class Hash, class Alloc, unsigned MinSize>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,Policy> Entry; };

template<class K, template<class> class Hash, template<class> class Alloc> class BSTSetTraits;
template<class Traits> struct BSTSetBase {
    template<class F> struct SetForEachConstShimFunctor { const F& callback; };
};

template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;
    uintptr_t unknown18;
    Entry* pTable;
public:
    template<class F> void ForEachImpl(const F& aFunctor) const;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> ObjectEntry;
typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>, BSTScatterTableHeapAllocator<ObjectEntry>, 8> TableTraits;
typedef BSTSetTraits<ObjectPtr, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> SetTraits;
typedef BSTSetBase<SetTraits>::SetForEachConstShimFunctor<lambda_641fe83ae00fadf93497ef97a39c3a2f> SaveFunctor;

// src: PC_PDB_2019 0x14133b160
template<> template<>
void BSTScatterTableBase<TableTraits>::ForEachImpl(const SaveFunctor& aFunctor) const
{
    Entry* current = 0;
    Entry* limit = 0;
    if (pTable) {
        current = pTable;
        limit = pTable + capacity;
        while (current < limit ? !current->next : false)
            ++current;
    }
    Entry* end = pTable ? pTable + capacity : 0;
    enum Visit { Stop, Continue };
    Visit visit = Continue;
    while (current != end && visit == Continue) {
        const lambda_641fe83ae00fadf93497ef97a39c3a2f& save = aFunctor.callback;
        BSStorageDefs::ErrorCode error = save.storage.WriteID(save.ids.GetObjectID(current->value.ptr));
        visit = error == BSStorageDefs::Success ? Continue : Stop;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace f4m_14133b160

// @f4 0x14133b2d0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_14133b2e0 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_74e9058b_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_6(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_74e9058b_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_14133b2e0

// @f4 0x14133b370
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_14133b380 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_f9f22f9d_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_7(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_f9f22f9d_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_14133b380

// @f4 0x14133b410
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:342
namespace f4m_14133b420 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_14133b420

// @f4 0x14133ba00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:962
namespace f4m_14133ba10 {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct RefTarget {
    uint32_t refCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    RefTarget* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, RefTarget** value);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* guard);
extern void BSTScatterTableBase_KillTable_2(void* object, void (*handler)(), bool flag);
extern void BSTScatterTableKernel_NoOpFunctor_2();

inline void ReleaseStorage(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

void BSTScatterTableBase_KillTable(EntryTable* table, EntryCallback callback, bool freeStorage)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    callback(entries, &entries->value);
                    RefTarget* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->refCount)) == 0) {
                            BSTScatterTableBase_KillTable_2(&value->field_10, BSTScatterTableKernel_NoOpFunctor_2, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14133ba10

// @f4 0x14133be90
// GameScript::LoadSet<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,<lambda_fe3797e5ae13b10483a2ff9fa92753a5> >   bgsgamescriptutils.h:295
namespace f4m_14133bea0 {
namespace BSScript {
class Object {
public:
    void IncRef();
    unsigned int DecRef();
    ~Object();
};
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, intrusive pointer type used for script objects
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}

    void AcquireFrom(const BSTSmartPointer& other)
    {
        object = other.object;
        if (other.object)
            other.object->IncRef();
    }

    void Release()
    {
        T* released = object;
        if (released && released->DecRef() == 0) {
            released->~T();
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(released, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019, set key type
typedef BSTSmartPointer<BSScript::Object> ScriptObjectPtr;

// src: reasoned name, entry links implement coalesced hashing
struct ScriptObjectEntry {
    ScriptObjectPtr key;
    ScriptObjectEntry* next;

    void Construct(const ScriptObjectPtr& object, ScriptObjectEntry* successor)
    {
        key.AcquireFrom(object);
        next = successor;
    }
};

// src: reasoned layout, counts and entry links used by insertion
struct ScriptObjectTable {
    unsigned int sizeLimit;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScriptObjectEntry* chainEnd;
    void* allocator;
    ScriptObjectEntry* entries;

    void Insert(const ScriptObjectPtr& key);
};

void BSTScatterTableBase_Rehash(ScriptObjectTable* table);

// Q14: The table insertion is inlined at the load site.
__forceinline void ScriptObjectTable::Insert(const ScriptObjectPtr& key)
{
    unsigned int keyHash;
    BSCRC32::GenerateCRC(keyHash, reinterpret_cast<uint64_t>(key.get()), 0);
    const unsigned int hash = keyHash;
    for (;;) {
        ScriptObjectEntry* tableEntries = entries;
        if (tableEntries) {
            const unsigned int mask = capacity - 1;
            ScriptObjectEntry* bucket = tableEntries + (static_cast<uint64_t>(hash) & mask);
            if (!bucket->next) {
                bucket->Construct(key, chainEnd);
                --freeCount;
                return;
            }

            ScriptObjectEntry* current = bucket;
            do {
                if (current->key.get() == key.get())
                    return;
                current = current->next;
            } while (current != chainEnd);

            const unsigned int available = freeCount;
            ScriptObjectEntry* freeEntry = nullptr;
            if (available != 0) {
                do {
                    freeIndex = (freeIndex - 1) & mask;
                    ScriptObjectEntry* candidate = tableEntries + freeIndex;
                    if (!candidate->next)
                        freeEntry = candidate;
                } while (!freeEntry);
                freeCount = available - 1;

                unsigned int occupantHash;
                BSCRC32::GenerateCRC(occupantHash, reinterpret_cast<uint64_t>(bucket->key.get()), 0);
                ScriptObjectEntry* home = tableEntries + ((capacity - 1) & static_cast<uint64_t>(occupantHash));
                if (bucket == home) {
                    freeEntry->Construct(key, bucket->next);
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket)
                        home = home->next;
                    memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                    home->next = freeEntry;
                    bucket->Construct(key, chainEnd);
                }
                return;
            }
        }
        BSTScatterTableBase_Rehash(this);
    }
}

// src: PC_PDB_2019, BSTSet layout with an embedded table
class ScriptObjectSet {
    virtual ~ScriptObjectSet();

public:
    ScriptObjectTable table;
};

// src: PC_PDB_2019, BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual unsigned int Seek(int64_t offset, unsigned int mode) const;
    virtual unsigned int Read(uint64_t size, unsigned char* buffer) const;

    template <class T>
    T ReadValue(unsigned int& status) const
    {
        T value;
        status = Read(sizeof(value), reinterpret_cast<unsigned char*>(&value));
        return status == 0 ? value : T();
    }
};

// src: reasoned name, captured function object for loading one object key
class ScriptObjectKeyLoader {
public:
    bool lambda_fe3797e5_op_call(ScriptObjectPtr& key, bool& keyValid) const;

    bool ReadKey(ScriptObjectPtr& key, bool& loaded) const
    {
        bool keyValid = true;
        loaded = lambda_fe3797e5_op_call(key, keyValid);
        return keyValid;
    }
};

// src: PC_PDB_2019 0x14133bea0, GameScript::LoadSet for script object keys
bool GameScript_LoadSet(ScriptObjectSet& aSetToLoad, const ScriptObjectKeyLoader& aLoadKeyFunctor,
                   const BSStorage& aStorage, bool& arDataValid)
{
    unsigned int status;
    const unsigned int count = aStorage.ReadValue<unsigned int>(status);
    ScriptObjectPtr key;
    bool success = status == 0;
    unsigned long index = 0;
    while (success) {
        if (index >= count)
            break;
        const bool keyValid = aLoadKeyFunctor.ReadKey(key, success);
        if (success && keyValid)
            aSetToLoad.table.Insert(key);
        arDataValid = arDataValid && keyValid;
        index++;
    }
    key.Release();
    return success;
}
}   // namespace f4m_14133bea0

// @f4 0x14133c160
// BSScript::ErrorLogger::PostError<<lambda_87334e7a78cdc01ad5d8bb47ea8caf90> >   bsscripterrorlogger.h:236
namespace f4m_14133c170 {
extern char DAT_142d90b58;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d90b58;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14133c170

// @f4 0x14133c1e0
// BSScript::ErrorLogger::PostError<<lambda_911f8ecd3382cb7f1385e89dbf10f842> >   bsscripterrorlogger.h:236
namespace f4m_14133c1f0 {
extern char DAT_142d90b88;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d90b88;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14133c1f0

// @f4 0x14133c260
// BSScript::ErrorLogger::PostError<<lambda_cf9010abb7164ecb03472e086f8f8daa> >   bsscripterrorlogger.h:236
namespace f4m_14133c270 {
extern char DAT_142d90b70;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d90b70;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14133c270

// @f4 0x14133c2e0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_4cddb4c3d1e852dee754f0f6a6c0e6fc> >   bsscriptivirtualmachine.h:537
namespace f4m_14133c2f0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d90b40;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d90b40;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14133c2f0

// @f4 0x14133c360
// GameScript::SaveMap<BSFixedString,GameScript::Internal::EventRegistrationObjectList,<lambda_8714908a1a07c5ad3e526ffb1f83741f>,<lambda_68cc1dcd31ddafd12cd6f76264a525b4> >   bgsgamescriptutils.h:172
namespace f4m_14133c370 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    struct StreamBuffer
    {
        char* pBuffer;
        unsigned __int64 uiSize;
        char* pCurrent;
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const char* apData) throw();

    BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(unsigned __int64 auiBytes) throw();
    BSStorageDefs::ErrorCode BSStorage_WriteString(const char* apString, bool abWriteLength) throw();

    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteData(const T& aData) throw()
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eError = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eError;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript
{
    class IVMSaveLoadInterface;
    class IHandleReaderWriter;
}

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList
        {
        public:
            bool Internal_EventRegistrationObjectList_Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                               const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) throw();
        };
    }

    bool SaveEmptySet(BSStorage& arStorage) throw();
}

struct RegistrationMapEntry
{
    BSFixedString kKey;
    GameScript::Internal::EventRegistrationObjectList* pValue;
    RegistrationMapEntry* pNext;
};

class RegistrationMap
{
public:
    typedef RegistrationMapEntry entry_type;

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEntry = apData;
                pEnd = apData + auiCapacity;
                while (!Done())
                    ++pEntry;
            }
        }
        const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }

        entry_type* pEntry;
        entry_type* pEnd;
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it.pEntry->kKey, it.pEntry->pValue);
    }

    unsigned int uiPad00;
    unsigned int uiPad04;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct CompareFunctor
{
};

struct SaveKeyFunctor
{
    bool operator()(const BSFixedString& aKey) const throw()
    {
        return pStorage->BSStorage_WriteString(aKey.QString(), true) == BSStorageDefs::kSuccess;
    }

    BSStorage* pStorage;
};

bool GameScript_SaveMap(const RegistrationMap& aMapToSave, const CompareFunctor& aCompareFunctor,
                   const SaveKeyFunctor& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) throw()
{
    unsigned int uiCount = aMapToSave.size();
    bool bSuccess = arStorage.WriteData(uiCount) == BSStorageDefs::kSuccess;
    if (bSuccess)
    {
        auto saveEntry = [&](const BSFixedString& aKey, GameScript::Internal::EventRegistrationObjectList* const& apValue)
            -> BSContainer::ForEachResult
        {
            bSuccess = bSuccess && aSaveKeyFunctor(aKey);
            if (apValue)
                bSuccess = bSuccess && apValue->Internal_EventRegistrationObjectList_Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
            else
                bSuccess = bSuccess && GameScript::SaveEmptySet(arStorage);
            return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
        };
        aMapToSave.ForEach(saveEntry);
    }
    return bSuccess;
}
}   // namespace f4m_14133c370

// @f4 0x14133c500
// GameScript::SaveSet<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::SortBySaveIDFunctor,<lambda_641fe83ae00fadf93497ef97a39c3a2f> >   bgsgamescriptutils.h:258
namespace f4m_14133c510 {
// The buffer a save stream writes into directly; its cursor is at +0x10.
struct SaveBuffer
{
	void* unk00;
	void* unk08;
	char* cursor;
};

// A save stream: writes go straight into the buffer when it is open, through virtual slot 5 otherwise.
struct SaveStream
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual int WriteRaw(uint32_t a_size, const void* a_data);

	void* unk08;
	SaveBuffer* buffer;
	bool direct;

	template <class T>
	int Write(const T& a_value);
};

int BSStorage_PrepareStreamBuffer(SaveStream* a_stream, uint32_t a_size);

template <class T>
int SaveStream::Write(const T& a_value)
{
	int result;
	if (direct && buffer)
	{
		result = BSStorage_PrepareStreamBuffer(this, sizeof(T));
		if (result == 0)
		{
			SaveBuffer* out = buffer;
			*reinterpret_cast<T*>(out->cursor) = a_value;
			out->cursor += sizeof(T);
		}
	}
	else
	{
		result = WriteRaw(sizeof(T), &a_value);
	}
	return result;
}

// The pool at +8: how many entries it can hold and how many are in use.
struct EntryPool
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t used;

	uint32_t FreeCount() const
	{
		return capacity - used;
	}
};

struct PoolOwner_14133c510
{
	void* unk00;
	EntryPool pool;

	bool GameScript_SaveSet(void* a_unused, void* a_entry, SaveStream* a_stream);
};

struct Entry;

void BSTScatterTableBase_ForEachImpl(EntryPool* a_pool, Entry* const& a_entry);

// Saves the number of free entries of the pool and, when that went through, hands the entry on to BSTScatterTableBase_ForEachImpl.
bool PoolOwner_14133c510::GameScript_SaveSet(void* a_unused, void* a_entry, SaveStream* a_stream)
{
	bool ok = a_stream->Write(pool.FreeCount()) == 0;
	if (ok)
		BSTScatterTableBase_ForEachImpl(&pool, static_cast<Entry*>(a_entry));
	return ok;
}
}   // namespace f4m_14133c510

// @f4 0x14133c5a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:438
namespace f4m_14133c5b0 {
struct FixedStr_14133c5b0 {
    void* pData;
};

struct RefObj_14133c5b0 {
    volatile long refCount;
};

struct SmartPtr_14133c5b0 {
    RefObj_14133c5b0* ptr;
    __forceinline SmartPtr_14133c5b0(const SmartPtr_14133c5b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_3(FixedStr_14133c5b0* dst, const FixedStr_14133c5b0* src);
void BSTSmartPointer_op_assign(SmartPtr_14133c5b0* dst, const SmartPtr_14133c5b0* src);
}

struct ScatterEntry_14133c5b0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14133c5b0* dst, ScatterEntry_14133c5b0* next, const FixedStr_14133c5b0* key, const SmartPtr_14133c5b0* value);

struct ScatterEntry_14133c5b0 {
    FixedStr_14133c5b0 key;
    SmartPtr_14133c5b0 value;
    ScatterEntry_14133c5b0* next;

    __forceinline ScatterEntry_14133c5b0(ScatterEntry_14133c5b0* nextEntry, const FixedStr_14133c5b0& newKey, const SmartPtr_14133c5b0& newValue)
        : value(newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_14133c5b0 {
    void* pData;
    __forceinline FixedStrWrap_14133c5b0(const FixedStrWrap_14133c5b0& o) {
        BSFixedString_ctor_3((FixedStr_14133c5b0*)this, (const FixedStr_14133c5b0*)&o);
    }
};

struct ScatterEntryB_14133c5b0 {
    FixedStrWrap_14133c5b0 key;
    SmartPtr_14133c5b0 value;
    ScatterEntryB_14133c5b0* next;

    __forceinline ScatterEntryB_14133c5b0(ScatterEntryB_14133c5b0* nextEntry, const FixedStrWrap_14133c5b0& newKey, const SmartPtr_14133c5b0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14133c5b0;
extern ScatterEntryB_14133c5b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_14133c5b0* table, ScatterEntryB_14133c5b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14133c5b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_14133c5b0* sentinel;
    bool SetAt(ScatterEntryB_14133c5b0* entries, uint32_t hash, const FixedStrWrap_14133c5b0* key, const SmartPtr_14133c5b0* value);
};

// src: PC_PDB_2019 0x14133c5b0
bool ScatterTable_14133c5b0::SetAt(ScatterEntryB_14133c5b0* entries, uint32_t hash, const FixedStrWrap_14133c5b0* key, const SmartPtr_14133c5b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_14133c5b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_14133c5b0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_14133c5b0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_14133c5b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_14133c5b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry((ScatterEntry_14133c5b0*)freeEntry, (ScatterEntry_14133c5b0*)entry->next, (const FixedStr_14133c5b0*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_14133c5b0), entry, sizeof(ScatterEntryB_14133c5b0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry((ScatterEntry_14133c5b0*)entry, (ScatterEntry_14133c5b0*)sentinel, (const FixedStr_14133c5b0*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14133c5b0

// @f4 0x14133c720
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1058
namespace f4m_14133c730 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_14133c730

// @f4 0x14133c950
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a806466   functional:515
namespace f4m_14133c960 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90ba8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3f5623e4 {
    explicit ScriptArrayCallbackImpl_3f5623e4(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90ba8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3f5623e4_ResetAlloc_14133c960(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3f5623e4));
    function->impl = new (block) ScriptArrayCallbackImpl_3f5623e4(*lambda);
}
}   // namespace f4m_14133c960

// @f4 0x14133ca90
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90   functional:515
namespace f4m_14133caa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90be8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_756bd238 {
    explicit ScriptArrayCallbackImpl_756bd238(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90be8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_756bd238_ResetAlloc_14133caa0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_756bd238));
    function->impl = new (block) ScriptArrayCallbackImpl_756bd238(*lambda);
}
}   // namespace f4m_14133caa0

// @f4 0x14133cb30
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_3f5623e42efbb25feab69a80646642a1> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14133cb40 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90ba8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3f5623e4 {
    explicit ScriptArrayCallbackImpl_3f5623e4(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90ba8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3f5623e4_ResetAlloc_14133cb40(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3f5623e4));
    function->impl = new (block) ScriptArrayCallbackImpl_3f5623e4(*lambda);
}
}   // namespace f4m_14133cb40

// @f4 0x14133cc70
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_756bd23804314ebe6f44aa82db90dd5f> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_14133cc80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90be8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_756bd238 {
    explicit ScriptArrayCallbackImpl_756bd238(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90be8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_756bd238_ResetAlloc_14133cc80(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_756bd238));
    function->impl = new (block) ScriptArrayCallbackImpl_756bd238(*lambda);
}
}   // namespace f4m_14133cc80

// @f4 0x14133ced0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSm   bstscattertable.h:1611
namespace f4m_14133cee0 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_14133cee0

// @f4 0x14133cf10
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedStr   bstscattertable.h:70
namespace f4m_14133cf20 {
void BSFixedString_ctor_3(BSFixedString* string, const BSFixedString* source);

// An object whose reference count is its first field.
struct RefCounted {
    volatile long refCount;
};

// A counted reference to such an object.
struct RefCountedPointer {
    RefCounted* object;
};

struct NamedReference {
    NamedReference* BSTScatterTableEntry_ctor(void* owner, const BSFixedString& name, const RefCountedPointer& reference);

    BSFixedString name;
    RefCountedPointer reference;
    void* owner;
};

// Sets the entry up with a copy of the name, a new reference to the object, and the owner; returns the entry.
NamedReference* NamedReference::BSTScatterTableEntry_ctor(void* owner, const BSFixedString& name,
                                              const RefCountedPointer& reference)
{
    BSFixedString_ctor_3(&this->name, &name);
    this->reference.object = reference.object;
    if (reference.object) {
        _InterlockedIncrement(&reference.object->refCount);
    }
    this->owner = owner;
    return this;
}
}   // namespace f4m_14133cf20

// @f4 0x14133d0a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4cddb4c3d1e852dee754f0f6a6c0e6fc> >::CachedErrorMessageImpl<<lambda_4cddb4c3d1e852dee754f0f6a6c0e6fc> >   bsscripterrorlogger.h:159
namespace f4m_14133d0b0 {
extern char DAT_142d90b40;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90b40;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14133d0b0

// @f4 0x14133d0e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_87334e7a78cdc01ad5d8bb47ea8caf90> >::CachedErrorMessageImpl<<lambda_87334e7a78cdc01ad5d8bb47ea8caf90> >   bsscripterrorlogger.h:159
namespace f4m_14133d0f0 {
extern char DAT_142d90b58;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90b58;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14133d0f0

// @f4 0x14133d120
// BSScript::Internal::CachedErrorMessageImpl<<lambda_911f8ecd3382cb7f1385e89dbf10f842> >::CachedErrorMessageImpl<<lambda_911f8ecd3382cb7f1385e89dbf10f842> >   bsscripterrorlogger.h:159
namespace f4m_14133d130 {
extern char DAT_142d90b88;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90b88;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14133d130

// @f4 0x14133d160
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cf9010abb7164ecb03472e086f8f8daa> >::CachedErrorMessageImpl<<lambda_cf9010abb7164ecb03472e086f8f8daa> >   bsscripterrorlogger.h:159
namespace f4m_14133d170 {
extern char DAT_142d90b70;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_4(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d90b70;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14133d170

// @f4 0x14133d3a0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTS
namespace f4m_14133d3b0 {
// Detached reference-counted payload released by its owning handle.
struct RefPayload
{
    volatile long refCount; // +0x00
    int unk04;
    int unk08;
    int unk0C;
    int unk10; // +0x10: argument passed to the destroy helper
};

struct OwnerHandle
{
    void* unk00;
    RefPayload* payload; // +0x08
};

extern "C"
{
    void BSTScatterTableBase_KillTable_2(void* object, void (*destroy)(), bool flag);
    void MemoryManager_Deallocate(void* pool, void* object, bool flag);
    void MemoryManager_UpdateInitState(void* pool, void* target);
    void BSFixedString_dtor(void* owner);
    void BSTScatterTableKernel_NoOpFunctor_2();
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
}

// BSTScatterTableDefaultKVStorage_dtor: 110 bytes.
void BSTScatterTableDefaultKVStorage_dtor(OwnerHandle* owner)
{
    RefPayload* payload = owner->payload;
    if (payload)
    {
        if (_InterlockedDecrement(&payload->refCount) == 0)
        {
            BSTScatterTableBase_KillTable_2(&payload->unk10, &BSTScatterTableKernel_NoOpFunctor_2, true);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, payload, false);
        }
    }
    BSFixedString_dtor(owner);
}
}   // namespace f4m_14133d3b0

// @f4 0x14133d470
// BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount   bstsmartpointer.h:165
namespace f4m_14133d480 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_3[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_2(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_2(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_14133d480

// @f4 0x14133d500
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4cddb4c3d1e852dee754f0f6a6c0e6fc> >::~CachedErrorMessageImpl<<lambda_4cddb4c3d1e852dee754f0f6a6c0e6fc> >
namespace f4m_14133d510 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14133d510

// @f4 0x14133d520
// BSScript::Internal::CachedErrorMessageImpl<<lambda_87334e7a78cdc01ad5d8bb47ea8caf90> >::~CachedErrorMessageImpl<<lambda_87334e7a78cdc01ad5d8bb47ea8caf90> >
namespace f4m_14133d530 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_2(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14133d530

// @f4 0x14133d540
// BSScript::Internal::CachedErrorMessageImpl<<lambda_911f8ecd3382cb7f1385e89dbf10f842> >::~CachedErrorMessageImpl<<lambda_911f8ecd3382cb7f1385e89dbf10f842> >
namespace f4m_14133d550 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_3(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14133d550

// @f4 0x14133d560
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cf9010abb7164ecb03472e086f8f8daa> >::~CachedErrorMessageImpl<<lambda_cf9010abb7164ecb03472e086f8f8daa> >
namespace f4m_14133d570 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_4(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14133d570

// @f4 0x14133d5f0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_14133d600 {
void BSTSmartPointer_op_assign(char*, char*);
void BSFixedString_op_assign(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_op_assign(char* p0, char* p1)
{
    BSFixedString_op_assign(p0);
    BSTSmartPointer_op_assign((p0 + 0x8), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x10)) = v3;
    return p0;
}
}   // namespace f4m_14133d600

// @f4 0x14133d630
// BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14133d640 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_2;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_2(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_2(previous->payload, &BSTScatterTableKernel_NoOpFunctor_2, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_14133d640

// @f4 0x14133d6b0
// BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14133d6c0 {
struct MemoryManager;
struct ScriptValue;
struct ScriptValueArray
{
    ScriptValue* values;
    uint32_t capacity;
    uint32_t size;
};

struct SharedScriptValues
{
    long references;
    uint32_t flags;
    void* owner;
    ScriptValueArray elements;
};

struct ScriptValueHandle
{
    SharedScriptValues* values;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_2(ScriptValue*);
void BSTScatterTableBase_KillTable_2(ScriptValueArray* array, void (*destroy)(ScriptValue*), bool releaseStorage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ScriptValueHandle& BSTSmartPointer_op_assign_2(ScriptValueHandle& handle, SharedScriptValues* replacement)
{
    SharedScriptValues* old = handle.values;
    if (replacement != old)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);

        handle.values = replacement;
        if (old && !_InterlockedDecrement(&old->references))
        {
            BSTScatterTableBase_KillTable_2(&old->elements, BSTScatterTableKernel_NoOpFunctor_2, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, old, false);
        }
    }
    return handle;
}
}   // namespace f4m_14133d6c0

// @f4 0x14133d860
// BSTEventSink<LooksMenuEvent>::`scalar deleting destructor'
namespace f4m_14133d870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class LooksMenuEvent;

// src: RTTI (BSTEventSink<LooksMenuEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<LooksMenuEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14133d870

// @f4 0x14133d8b0
// BSTEventSink<TutorialEvent>::`scalar deleting destructor'
namespace f4m_14133d8c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class TutorialEvent;

// src: RTTI (BSTEventSink<TutorialEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<TutorialEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14133d8c0

// @f4 0x14133d900
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14133d910 {
struct ScriptRegistryEntry {
    void** dispatch;
    void* owner;
    void* registration;
    ScriptRegistryEntry* BSTScatterTableEntry_scalar_deleting_destructor(unsigned int deleteFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

extern void BSTScatterTableDefaultKVStorage_dtor(ScriptRegistryEntry* entry);
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ScriptRegistryEntry* ScriptRegistryEntry::BSTScatterTableEntry_scalar_deleting_destructor(unsigned int deleteFlags)
{
    registration = nullptr;
    BSTScatterTableDefaultKVStorage_dtor(this);
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133d910

// @f4 0x14133d960
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4cddb4c3d1e852dee754f0f6a6c0e6fc> >::`scalar deleting destructor'
namespace f4m_14133d970 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4cddb4c3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4cddb4c3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4cddb4c3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4cddb4c3* CachedErrorMessageImpl_4cddb4c3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133d970

// @f4 0x14133d9d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_87334e7a78cdc01ad5d8bb47ea8caf90> >::`scalar deleting destructor'
namespace f4m_14133d9e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_87334e7a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_87334e7a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_87334e7a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_87334e7a* CachedErrorMessageImpl_87334e7a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133d9e0

// @f4 0x14133da40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_911f8ecd3382cb7f1385e89dbf10f842> >::`scalar deleting destructor'
namespace f4m_14133da50 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_911f8ecd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_911f8ecd* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_911f8ecd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_911f8ecd* CachedErrorMessageImpl_911f8ecd::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133da50

// @f4 0x14133dab0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cf9010abb7164ecb03472e086f8f8daa> >::`scalar deleting destructor'
namespace f4m_14133dac0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_cf9010ab {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_cf9010ab* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_cf9010ab* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_cf9010ab* CachedErrorMessageImpl_cf9010ab::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14133dac0

// @f4 0x14133db20
// std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14133db30 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14133db30 {
    const void* const* vftable;

    EventSink14133db30* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14133db30* EventSink14133db30::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142ca2068;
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
}   // namespace f4m_14133db30

// @f4 0x14133db70
// std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14133db80 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14133db80 {
    const void* const* vftable;

    EventSink14133db80* std_Func_impl_scalar_deleting_destructor_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14133db80* EventSink14133db80::std_Func_impl_scalar_deleting_destructor_2(uint32_t flags)
{
    vftable = DAT_142ca2068;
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
}   // namespace f4m_14133db80

// @f4 0x14133dbc0
// std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_14133dbd0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14133dbd0 {
    const void* const* vftable;

    EventSink14133dbd0* std_Func_impl_scalar_deleting_destructor_3(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14133dbd0* EventSink14133dbd0::std_Func_impl_scalar_deleting_destructor_3(uint32_t flags)
{
    vftable = DAT_142ca2068;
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
}   // namespace f4m_14133dbd0

// @f4 0x14133dc10
// GameScript::Internal::EventRegistrationObjectList::`scalar deleting destructor'
namespace f4m_14133dc20 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_2(void* member);
void BSTScatterTableBase_KillTable_2(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* Internal_EventRegistrationObjectList_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_2(object->members, BSTScatterTableKernel_NoOpFunctor_2, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14133dc20

// @f4 0x14133dc80
// GameScript::MenuEventHandler::`scalar deleting destructor'
namespace f4m_14133dc90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_MenuEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_MenuEventHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_MenuEventHandler_dtor(apArg1, apArg2);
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
}   // namespace f4m_14133dc90

// @f4 0x14133dcf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::   bstscattertable.h:1665
namespace f4m_14133dd00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14133dd00

// @f4 0x14133ddf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:209
namespace f4m_14133de00 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_14133de00

// @f4 0x14133de40
// BSScript::TypeTraits<BGSMessage const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_14133de50 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_14133de50

// @f4 0x14133de60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::   bstscattertable.h:1666
namespace f4m_14133de70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14133de70

// @f4 0x14133df20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:301
namespace f4m_14133df30 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14133df30

// @f4 0x14133df80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1133
namespace f4m_14133df90 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_14133df90

// @f4 0x14133e020
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4cddb4c3d1e852dee754f0f6a6c0e6fc> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14133e030 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142d90a50[];

void BSFixedString_ctor(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
void* BSStringT_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF(&buffer, DAT_142d90a50, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_14133e030

// @f4 0x14133e0f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_87334e7a78cdc01ad5d8bb47ea8caf90> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14133e100 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_87334e7a_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_87334e7a_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14133e100

// @f4 0x14133e170
// BSScript::Internal::CachedErrorMessageImpl<<lambda_911f8ecd3382cb7f1385e89dbf10f842> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14133e180 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_911f8ecd_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_911f8ecd_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14133e180

// @f4 0x14133e1f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cf9010abb7164ecb03472e086f8f8daa> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14133e200 {
extern "C" int atexit(void (*)());

class BSFixedString {
public:
    const char* pData;   // +0x00
    BSFixedString() throw();
    BSFixedString(char const* aText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    BSFixedString& operator=(char const* aText) throw();
};

class FixedLengthMemoryManagementPol {
public:
};

template <class T, int N, class Policy>
class BSStringT {
public:
    T m_buffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() {}
    int SPrintF(const char*, ...);
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> Buffer;

extern "C" BSFixedString DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" char DAT_142c4bb83[];
extern "C" char DAT_142d90ac8[];
extern "C" void QEmptyString_2_destroy_empty_2();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

struct Self {
    void* vtable;                // +0x00
    void* pLambda;               // +0x08
    BSFixedString sMessage;      // +0x10
};

// src: PC_PDB_2019 0x14133e200
void Internal_CachedErrorMessageImpl_GetErrorMsg_4(Self* self, BSFixedString& arMessage)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(&QEmptyString_2_destroy_empty_2);
    }
    if (self->sMessage.pData == DAT_1458d4170.pData)
    {
        const char* pName = *(const char**)self->pLambda;
        {
            Buffer buffer;
            buffer.SPrintF(DAT_142d90ac8, pName);
            self->sMessage = (buffer.pString ? buffer.pString : DAT_142c4bb83);
        }
    }
    arMessage = self->sMessage;
}
}   // namespace f4m_14133e200

// @f4 0x14133e2c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:236
namespace f4m_14133e2d0 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14133e2d0

// @f4 0x14133e3b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:148
namespace f4m_14133e3c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_14133e3c0

// @f4 0x14133e460
// BSScript::TypeTraits<BGSMessage const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_14133e470 {
class Counted_14133e470
{
public:
    virtual ~Counted_14133e470() {}
    volatile long refCount;     // 0x08
};

struct Result_14133e470
{
    Result_14133e470() {}
    Result_14133e470(const Result_14133e470& o) : raw(o.raw) {}

    union
    {
        struct
        {
            int code;
            int pad;
        };
        uint64_t raw;
    };
};

class Source_14133e470
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool Fetch(int id, Counted_14133e470** out);     // slot 9 (+0x48)
};

Result_14133e470* BSScript_TypeInfo_ctor(Result_14133e470* result, Counted_14133e470** input, int flags);

Result_14133e470* BSScript_TypeTraits_QTypeInfo(Result_14133e470* out, Source_14133e470* source)
{
    Counted_14133e470* held = 0;
    Result_14133e470 failed;
    Result_14133e470 fetched;
    Result_14133e470* result;
    if (source->Fetch(0x6c, &held))
        result = BSScript_TypeInfo_ctor(&fetched, &held, 0);
    else
    {
        failed.raw = 0;
        failed.code = 1;
        result = &failed;
    }
    *out = *result;
    Counted_14133e470* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete p;
    return out;
}
}   // namespace f4m_14133e470

// @f4 0x14133e500
// BSTEventSource<LooksMenuEvent>::RegisterSink   bstevent.h:131
namespace f4m_14133e510 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_3(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14133e510

// @f4 0x14133e6b0
// BSTEventSource<TutorialEvent>::RegisterSink   bstevent.h:131
namespace f4m_14133e6c0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14133e6c0

// @f4 0x14133e860
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:916
namespace f4m_14133e870 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14133e870

// @f4 0x14133e970
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::EventRegistrationObjectList>::Release   bstsmartpointer.h:428
namespace f4m_14133e980 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_2(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_3(void* item);

// A BSIntrusiveRefCounted container.
struct Shared14133e980 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release(Shared14133e980* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_2(shared->contents, BSTScatterTableKernel_NoOpFunctor_3, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14133e980

// @f4 0x14133e9d0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14133e9e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTArray_DestructItems();

class Shared_FUN_1426ebfa0
{
public:
    ~Shared_FUN_1426ebfa0() throw();
    int BSScript_Object_DecRef() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

class SharedArray_14133e9e0
{
public:
    Shared_FUN_1426ebfa0** data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_Remove(uint32_t index, uint32_t count);
};

void SharedArray_14133e9e0::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            Shared_FUN_1426ebfa0** it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    Shared_FUN_1426ebfa0* shared = *it;
                    if (shared && shared->BSScript_Object_DecRef() == 0)
                        delete shared;
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    BSTArray_DestructItems();
    base.MoveItems(data, index, index + count, base.size - index - count, 8);
    base.size -= count;
}
}   // namespace f4m_14133e9e0

// @f4 0x14133eab0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<G   bsthashmap.h:238
namespace f4m_14133eac0 {
struct UnkTable_14133eac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14133eac0
{
    uint64_t unk00;
    UnkTable_14133eac0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_14133eac0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14133eac0* owner, uint64_t* key)
{
    UnkTable_14133eac0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14133eac0

// @f4 0x14133eb00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:691
namespace f4m_14133eb10 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_2(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, hash, key, removed);
}
}   // namespace f4m_14133eb10

// @f4 0x14133eb20
// GameScript::Internal::EventRegistrationObjectList::RemoveAllRegistrations   bgsgamescriptmenueventhandler.cpp:79
namespace f4m_14133eb30 {
struct TableEntry_141337ae0;
struct Table_141337ae0;

struct TableEntry_14133eb30;

// A hash table keyed by 64-bit values.
struct Table_14133eb30
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_14133eb30* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_14133eb30
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_14133eb30 table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt(Table_141337ae0*,TableEntry_141337ae0*,uint32_t,const uint64_t*,uint8_t*);

// Removes key from the owner's table.
bool Internal_EventRegistrationObjectList_RemoveAllRegistrations(TableOwner_14133eb30* owner, const uint64_t* key)
{
    Table_14133eb30* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt((Table_141337ae0*)table, (TableEntry_141337ae0*)table->entries, hash, key, &removed);
}
}   // namespace f4m_14133eb30

// @f4 0x14133eb70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1442
namespace f4m_14133eb80 {
// One 24-byte slot of the scatter table: key, value, chain link (null when the slot is free).
struct Entry14133eb80 {
    uint64_t key;
    uint64_t value;
    Entry14133eb80* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_op_assign(Entry14133eb80* dest, Entry14133eb80* src);
void BSTSmartPointer_op_assign(uint64_t* dest, uint64_t* src);
void BSTScatterTableDefaultKVStorage_dtor(Entry14133eb80* entry);

struct Iterator14133eb80 {
    Entry14133eb80* entry;
    Entry14133eb80* end;
};

// A BSTScatterTable: hashed slots with chained collisions.
class ScatterTable14133eb80 {
public:
    Iterator14133eb80 BSTScatterTableBase_RemoveAtImpl(Iterator14133eb80 where);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    Entry14133eb80* sentinel;
    uint64_t unk18;
    Entry14133eb80* entries;
};

// Erases the entry the iterator points at and returns an iterator to the next used slot.
Iterator14133eb80 ScatterTable14133eb80::BSTScatterTableBase_RemoveAtImpl(Iterator14133eb80 where)
{
    Entry14133eb80* entry = where.entry;
    if (entry) {
        Entry14133eb80* removed = entry->next;
        if (removed) {
            if (removed == sentinel) {
                // Last link of its chain: unlink it from its predecessor and free the slot itself.
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                Entry14133eb80* prev = &entries[hash & (capacity - 1)];
                if (prev != entry) {
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = sentinel;
                }
                removed = entry;
                ++entry;
            } else {
                // Pull the next link of the chain into this slot and free that one instead.
                BSFixedString_op_assign(entry, removed);
                BSTSmartPointer_op_assign(&entry->value, &removed->value);
                entry->next = removed->next;
                if (removed < entry)
                    ++entry;
            }
            removed->next = 0;
            BSTScatterTableDefaultKVStorage_dtor(removed);
            ++freeCount;
        }
        // Skip forward to the next used slot.
        bool found = false;
        while (!found && entry < where.end) {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    Iterator14133eb80 result;
    result.entry = entry;
    result.end = where.end;
    return result;
}
}   // namespace f4m_14133eb80

// @f4 0x14133ec70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1159
namespace f4m_14133ec80 {
struct HashMap_14133ec80
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_14133ec80* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_14133ec80* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14133ec80

// @f4 0x14133ecd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1030
namespace f4m_14133ece0 {
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void BSTScatterTableBase_ReserveImpl(ScatterTable* table, uint32_t requestedCapacity)
{
    if (!requestedCapacity)
        return;
    if (table->entries || table->capacity)
        return;

    uint32_t capacity = 1;
    uint32_t shiftsRemaining = 31;
    while (capacity < requestedCapacity && shiftsRemaining--)
        capacity *= 2;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScatterEntry* entry = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ScatterEntry) * static_cast<size_t>(capacity), 0, false));
    table->entries = entry;
    if (entry) {
        table->capacity = capacity;
        table->freeCount = capacity;
        table->freeHint = capacity;
        if (capacity) {
            do {
                entry->next = 0;
                ++entry;
            } while (--capacity);
        }
    }
}
}   // namespace f4m_14133ece0

// @f4 0x14133edc0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_14133edd0 {
void BSFixedString_op_assign(void* apThis, void* apOther);
void BSTSmartPointer_op_assign(void* apThis, void* apOther);

void BSTScatterTableDefaultKVStorage_Set(char* apThis, char* apOther)
{
	BSFixedString_op_assign(apThis, apOther);
	BSTSmartPointer_op_assign(apThis + 8, apOther + 8);
}
}   // namespace f4m_14133edd0

// @f4 0x14133edf0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_14133ee00 {
void BSFixedString_op_assign(void* apThis, void* apOther);
void BSTSmartPointer_op_assign(void* apThis, void* apOther);

void BSTScatterTableDefaultKVStorage_Set_2(char* apThis, void* apA, void* apB)
{
	BSFixedString_op_assign(apThis, apA);
	BSTSmartPointer_op_assign(apThis + 8, apB);
}
}   // namespace f4m_14133ee00

// @f4 0x14133ee30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:370
namespace f4m_14133ee40 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14133ee40

// @f4 0x14133ef80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1077
namespace f4m_14133ef90 {
struct HashMap_14133ef90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14133ef90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_14133ef90* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14133ef90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_14133ef90

// @f4 0x14133f040
// BSTEventSource<LooksMenuEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14133f050 {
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

void BSTArray_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14133f050

// @f4 0x14133f1e0
// BSTEventSource<TutorialEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14133f1f0 {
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

void BSTArray_RemoveFast_2(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_2(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14133f1f0

// @f4 0x14133f380
// std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f390 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90ba8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3f5623e4_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90ba8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14133f390

// @f4 0x14133f410
// std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f420 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90c28;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_55872eda7971030057a292dfb64e1621>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_55872eda_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90c28;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14133f420

// @f4 0x14133f490
// std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f4a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90be8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_756bd238_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90be8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14133f4a0

// @f4 0x14133f520
// std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f530 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_3f5623e4...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda3f5623e4FuncImpl
{
    virtual Lambda3f5623e4FuncImpl* _Copy(void* where) = 0;
    virtual Lambda3f5623e4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda3f5623e4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda3f5623e4FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14133f530

// @f4 0x14133f580
// std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f590 {
struct ManagedObject;
struct ObjectDispatch
{
    void* baseMethods[5];
    void (*destroy)(ManagedObject* object, uint32_t flags);
};
struct ManagedObject
{
    ObjectDispatch* dispatch;
};

struct MemoryManager;
struct ObjectHeap;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ObjectHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ObjectHeap* heap, ManagedObject* object);

void std_Func_impl_Delete_this(ManagedObject* object, bool releaseStorage)
{
    object->dispatch->destroy(object, 0);
    if (releaseStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), object);
    }
}
}   // namespace f4m_14133f590

// @f4 0x14133f5e0
// std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f5f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_756bd238...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda756bd238FuncImpl
{
    virtual Lambda756bd238FuncImpl* _Copy(void* where) = 0;
    virtual Lambda756bd238FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda756bd238FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda756bd238FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14133f5f0

// @f4 0x14133f640
// std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f650 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_3f5623e4_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_3f5623e4_op_call(&apArg1->m8);
}
}   // namespace f4m_14133f650

// @f4 0x14133f650
// std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f660 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_55872eda_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_55872eda_op_call(&apArg1->m8);
}
}   // namespace f4m_14133f660

// @f4 0x14133f660
// std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f670 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_756bd238_op_call(void*);

void std_Func_impl_Do_call_3(Object* apArg1)
{
    lambda_756bd238_op_call(&apArg1->m8);
}
}   // namespace f4m_14133f670

// @f4 0x14133f670
// std::_Callable_base<<lambda_3f5623e42efbb25feab69a80646642a1>,0>::_Get   xrefwrap:326
namespace f4m_14133f680 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_14133f680

// @f4 0x14133f680
// std::_Callable_base<<lambda_3f5623e42efbb25feab69a80646642a1>,0>::_Get   xrefwrap:321
namespace f4m_14133f690 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_14133f690

// @f4 0x14133f690
// std::_Callable_base<<lambda_55872eda7971030057a292dfb64e1621>,0>::_Get   xrefwrap:326
namespace f4m_14133f6a0 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_14133f6a0

// @f4 0x14133f6a0
// std::_Callable_base<<lambda_55872eda7971030057a292dfb64e1621>,0>::_Get   xrefwrap:321
namespace f4m_14133f6b0 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_14133f6b0

// @f4 0x14133f6b0
// std::_Callable_base<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>::_Get   xrefwrap:326
namespace f4m_14133f6c0 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_14133f6c0

// @f4 0x14133f6c0
// std::_Callable_base<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>::_Get   xrefwrap:321
namespace f4m_14133f6d0 {
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_14133f6d0

// @f4 0x14133f6d0
// std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f6e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14133f6e0

// @f4 0x14133f6e0
// std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f6f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14133f6f0

// @f4 0x14133f6f0
// std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f700 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14133f700

// @f4 0x14133f700
// std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f710 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90ba8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3f5623e4_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90ba8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14133f710

// @f4 0x14133f790
// std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f7a0 {
// src: RTTI -- std::_Func_impl<lambda_55872eda7971030057a292dfb64e1621,
// BSTThreadScrapSTLAllocator, ...>::_Copy, virtual function slot 1.
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142d90c28[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* allocator, uint32_t bytes, uint32_t alignment);
}

struct FuncImpl {
    void* vtable;
    uint64_t callable0;
    uint64_t callable1;
    uint64_t allocator;
};

typedef volatile uint32_t shared_word;

FuncImpl* FuncImpl_Copy(FuncImpl* self, FuncImpl* where)
{
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (where == nullptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        where = static_cast<FuncImpl*>(ScrapHeap_Allocate(heap, sizeof(FuncImpl), 8));
    }
    if (where) {
        where->vtable = DAT_142d90c28;
        where->callable0 = self->callable0;
        where->callable1 = self->callable1;
    }
    (void)scratch;
    return where;
}
}   // namespace f4m_14133f7a0

// @f4 0x14133f810
// std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f820 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90be8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_756bd238_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90be8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14133f820

// @f4 0x14133f8a0
// std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f8b0 {
// src: reasoned name

extern unsigned char DAT_14380fb00[];

void* std_Func_impl_Target_type()
{
    return DAT_14380fb00;
}
}   // namespace f4m_14133f8b0

// @f4 0x14133f8b0
// std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f8c0 {
// src: reasoned name

extern unsigned char DAT_14380fb80[];

void* std_Func_impl_Target_type_2()
{
    return DAT_14380fb80;
}
}   // namespace f4m_14133f8c0

// @f4 0x14133f8c0
// std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f8d0 {
// src: reasoned name

extern unsigned char DAT_14380fb40[];

void* std_Func_impl_Target_type_3()
{
    return DAT_14380fb40;
}
}   // namespace f4m_14133f8d0

// @f4 0x14133f8d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14133f8e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14133f8e0

// @f4 0x14133f920
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14133f930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14133f930

// @f4 0x14133f970
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14133f980 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14133f980

// @f4 0x14133f9e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_3f5623e42efbb25feab69a80646642a1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14133f9f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14133f9f0

// @f4 0x14133fa30
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_55872eda7971030057a292dfb64e1621>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14133fa40 {
struct MemoryManager;
struct ThreadScratchHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadScratchHeap* heap, void* allocation);

struct ScratchAllocator
{
    void BSTThreadScrapSTLAllocator_deallocate_2(void* allocation);
};

void ScratchAllocator::BSTThreadScrapSTLAllocator_deallocate_2(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ThreadScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace f4m_14133fa40

// @f4 0x14133fa80
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14133fa90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_3(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14133fa90

// @f4 0x142ad3c60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ad3c70 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad3c70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ad3c70

// @f4 0x142ad3cb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad3cc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad3cc0

// @f4 0x142ad3cc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad3cd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad3cd0

// @f4 0x142ad3cd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad3ce0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ad3ce0

// @f4 0x142ad3ce0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad3cf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad3cf0

// @f4 0x142ad3cf0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad3d00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad3d00

// @f4 0x142ad3d10
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad3d20 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad3d20

// @f4 0x142ad3d40
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad3d50 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad3d50

// @f4 0x142ad3d70
// GameScript::`anonymous namespace'::`dynamic initializer for 'sOnLooksMenuEventC''   bgsgamescriptmenueventhandler.cpp:24
namespace f4m_142ad3d80 {
class BSFixedString;
extern BSFixedString sOnLooksMenuEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void GameScript_destroy_sOnLooksMenuEventC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnLooksMenuEventC()
{
    BSFixedString_ctor(&sOnLooksMenuEventC_f, "OnLooksMenuEvent");
    atexit_f(GameScript_destroy_sOnLooksMenuEventC);
}
}   // namespace f4m_142ad3d80

// @f4 0x142ad3da0
// GameScript::`anonymous namespace'::`dynamic initializer for 'sOnMenuOpenCloseEventC''   bgsgamescriptmenueventhandler.cpp:23
namespace f4m_142ad3db0 {
class BSFixedString;
extern BSFixedString sOnMenuOpenCloseEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void GameScript_destroy_sOnMenuOpenCloseEventC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnMenuOpenCloseEventC()
{
    BSFixedString_ctor(&sOnMenuOpenCloseEventC_f, "OnMenuOpenCloseEvent");
    atexit_f(GameScript_destroy_sOnMenuOpenCloseEventC);
}
}   // namespace f4m_142ad3db0

// @f4 0x142ad3dd0
// GameScript::`anonymous namespace'::`dynamic initializer for 'sOnTutorialEventC''   bgsgamescriptmenueventhandler.cpp:25
namespace f4m_142ad3de0 {
class BSFixedString;
extern BSFixedString sOnTutorialEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void GameScript_destroy_sOnTutorialEventC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnTutorialEventC()
{
    BSFixedString_ctor(&sOnTutorialEventC_f, "OnTutorialEvent");
    atexit_f(GameScript_destroy_sOnTutorialEventC);
}
}   // namespace f4m_142ad3de0

// @f4 0x142ad3e00
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad3e10 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad3e10

// @f4 0x142ad3e30
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad3e40 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad3e40

// @f4 0x142ad3e60
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad3e70 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad3e70

// @f4 0x142ad3e90
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad3ea0 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad3ea0

// @f4 0x142ad3ec0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad3ed0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adcef4;
extern float DAT_145adcef8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adcef4 = fBS2HkScaleSC_f;
	DAT_145adcef8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad3ed0

// @f4 0x142ad3ef0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad3f00 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adcee4;
extern float DAT_145adcee8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adcee4 = fHk2BSScaleSC;
	DAT_145adcee8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad3f00

// @f4 0x142bf7760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf7770 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf7770

// @f4 0x142bf7770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf7780 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf7780

// @f4 0x142bf7780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf7790 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf7790

// @f4 0x142bf7790
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf77a0 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by BSScript_Constants_destroy_sBaseObjectNameC.
void BSScript_Constants_destroy_sBaseObjectNameC()
{
    BSFixedString_dtor(&sBaseObjectNameC_f);
}
}   // namespace f4m_142bf77a0

// @f4 0x142bf77a0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf77b0 {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_f;

void BSScript_Constants_destroy_sEmptyStateNameC()
{
    BSFixedString_dtor(&sEmptyStateNameC_f);
}
}   // namespace f4m_142bf77b0

// @f4 0x142bf77b0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sOnLooksMenuEventC''
namespace f4m_142bf77c0 {
class BSFixedString;
extern BSFixedString sOnLooksMenuEventC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING GameScript_destroy_sOnLooksMenuEventC destroys the static string. The paired initializer constructs the "OnLooksMenuEvent" fixed string.
void DestroyOnLooksMenuEventString()
{
    BSFixedString_dtor(&sOnLooksMenuEventC_f);
}
}   // namespace f4m_142bf77c0

// @f4 0x142bf77c0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sOnMenuOpenCloseEventC''
namespace f4m_142bf77d0 {
class BSFixedString;
extern BSFixedString sOnMenuOpenCloseEventC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING GameScript_destroy_sOnMenuOpenCloseEventC destroys the static string. The paired initializer constructs the "OnMenuOpenCloseEvent" fixed string.
void DestroyOnMenuOpenCloseEventString()
{
    BSFixedString_dtor(&sOnMenuOpenCloseEventC_f);
}
}   // namespace f4m_142bf77d0

// @f4 0x142bf77d0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sOnTutorialEventC''
namespace f4m_142bf77e0 {
class BSFixedString;
extern BSFixedString sOnTutorialEventC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING GameScript_destroy_sOnTutorialEventC destroys the static string. The paired initializer constructs the "OnTutorialEvent" fixed string.
void DestroyOnTutorialEventString()
{
    BSFixedString_dtor(&sOnTutorialEventC_f);
}
}   // namespace f4m_142bf77e0

// @f4 0x142bf77e0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf77f0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by BSScript_Constants_destroy_sSelfVarNameC.
void BSScript_Constants_destroy_sSelfVarNameC()
{
    BSFixedString_dtor(&sSelfVarNameC_f);
}
}   // namespace f4m_142bf77f0

// @f4 0x142bf77f0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7800 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by BSScript_Constants_destroy_sStateVarNameC.
void BSScript_Constants_destroy_sStateVarNameC()
{
    BSFixedString_dtor(&sStateVarNameC_f);
}
}   // namespace f4m_142bf7800

// @f4 0x142bf7800
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7810 {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_f;

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f);
}
}   // namespace f4m_142bf7810

// @f4 0x142bf7810
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf7820 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by ScriptShared_destroy_sUserFlagConditional.
void ScriptShared_destroy_sUserFlagConditional()
{
    BSFixedString_dtor(&sUserFlagConditional_f);
}
}   // namespace f4m_142bf7820
