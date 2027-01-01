#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <cstring>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141474900
// GameScript::TrackedStatsEventHandler::TrackedStatsEventHandler   bgsgamescripttrackedstatseventhandler.cpp:228
namespace f4m_141474910 {
// src: PC_PDB_2019 0x141474910
extern void* DAT_143826568; // scatter table sentinel (0xdeadbeef)

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
extern GameVM* DAT_1458d3308; // GameVM::pinstanceS

struct TESTrackedStatsEvent;
namespace BSEventNotifyControl { enum Type { kContinue }; }
template <class Event> class BSTEventSource;

template <class Event> class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl::Type ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

struct BSTSingletonSDMOpStaticBuffer {};
namespace GameScript { class TrackedStatsEventHandler; }
extern GameScript::TrackedStatsEventHandler* DAT_145add3c8; // pinstanceS

template <class T, class Buffer> class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_145add3c8 = static_cast<T*>(this); }
    char cPad;
};

struct BSSpinLock_141474910
{
    volatile unsigned int uiOwningThread;
    volatile unsigned int uiLockCount;
    BSSpinLock_141474910() : uiOwningThread(0), uiLockCount(0) {}
};

struct ScatterTable_141474910
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable_141474910() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_143826568), pEntries(0) {}
};

namespace GameScript {

class TrackedStatsEventHandler : public BSTEventSink<TESTrackedStatsEvent>, public BSTSingletonSDM<TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TrackedStatsEventHandler();
    virtual BSEventNotifyControl::Type ProcessEvent(const TESTrackedStatsEvent& arEvent, BSTEventSource<TESTrackedStatsEvent>* apSource);

    BSTSmartPointer<BSScript::IVirtualMachine> spVM; // +0x10
    BSSpinLock_141474910 kLock;                      // +0x18
    ScatterTable_141474910 kTable;                   // +0x20
};

TrackedStatsEventHandler::TrackedStatsEventHandler()
{
    spVM = DAT_1458d3308->spVM;
}

}
}   // namespace f4m_141474910

// @f4 0x1414749a0
// GameScript::TrackedStatsEventHandler::~TrackedStatsEventHandler   bgsgamescripttrackedstatseventhandler.cpp:234
namespace f4m_1414749b0 {
struct ScriptVM;
struct StatBindings;
struct StatBinding;
typedef void (*ReleaseStatBinding)(StatBinding*, void**);

struct RefCounted
{
    virtual ~RefCounted();
    long referenceCount;
};

struct TrackedStatsEventHandler
{
    const void* const* dispatch;
    ScriptVM* vm;
    RefCounted* listener;
    void* eventSource;
    void* subscription;

    StatBindings* Bindings()
    {
        const size_t bindingsOffset = 0x28;
        return reinterpret_cast<StatBindings*>(reinterpret_cast<unsigned char*>(this) + bindingsOffset);
    }
};

extern ScriptVM* DAT_145add3c8;
extern const void* const DAT_142db5ba8[];
extern const void* const DAT_142d2a260[];

void BSTScatterTableKernel_NoOpFunctor(StatBinding* binding, void** payload);
void BSTScatterTableBase_KillTable(StatBindings* bindings, ReleaseStatBinding release, bool freeStorage);

void GameScript_TrackedStatsEventHandler_dtor(TrackedStatsEventHandler* handler)
{
    handler->dispatch = DAT_142db5ba8;
    BSTScatterTableBase_KillTable(handler->Bindings(), BSTScatterTableKernel_NoOpFunctor, true);

    RefCounted* listener = handler->listener;
    if (listener && _InterlockedDecrement(&listener->referenceCount) == 0)
        delete listener;

    handler->dispatch = DAT_142d2a260;
    DAT_145add3c8 = 0;
}
}   // namespace f4m_1414749b0

// @f4 0x141474a00
// GameScript::TrackedStatsEventHandler::RegisterForAllGameEvents   bgsgamescripttrackedstatseventhandler.cpp:240
namespace f4m_141474a10 {
void TESObjectREFR_Events_RegisterForTrackedStatsEvent();

void GameScript_TrackedStatsEventHandler_RegisterForAllGameEvents(void)
{
    TESObjectREFR_Events_RegisterForTrackedStatsEvent();
    return;
}
}   // namespace f4m_141474a10

// @f4 0x141474a10
// GameScript::TrackedStatsEventHandler::UnregisterForAllGameEvents   bgsgamescripttrackedstatseventhandler.cpp:246
namespace f4m_141474a20 {
void TESObjectREFR_Events_UnregisterForTrackedStatsEvent();

void GameScript_TrackedStatsEventHandler_UnregisterForAllGameEvents(void)
{
    TESObjectREFR_Events_UnregisterForTrackedStatsEvent();
    return;
}
}   // namespace f4m_141474a20

// @f4 0x141474a20
// GameScript::TrackedStatsEventHandler::DropAllRunningData   bgsgamescripttrackedstatseventhandler.cpp:252
namespace f4m_141474a30 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141474a30
{
    explicit ScopedMemoryContext_141474a30(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141474a30() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141474a30
{
    explicit BSAutoLock_141474a30(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141474a30() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSTScatterTableKernel_NoOpFunctor_2();   // callback passed to the table

struct Owner_141474a30
{
    struct Table
    {
        void BSTScatterTableBase_KillTable(void (*callback)(), void* argument) throw();
    };

    void GameScript_TrackedStatsEventHandler_DropAllRunningData();

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    char pad20[0x28 - 0x20];
    Table table;                    // 0x28
};

// Under the lock and memory context 0x12, runs the table's BSTScatterTableBase_KillTable with the BSTScatterTableKernel_NoOpFunctor_2 callback.
void Owner_141474a30::GameScript_TrackedStatsEventHandler_DropAllRunningData()
{
    ScopedMemoryContext_141474a30 memoryContext(0x12);
    BSAutoLock_141474a30 guard(&lock);
    table.BSTScatterTableBase_KillTable(BSTScatterTableKernel_NoOpFunctor_2, 0);
}
}   // namespace f4m_141474a30

// @f4 0x141474ac0
// GameScript::TrackedStatsEventHandler::SaveGame   bgsgamescripttrackedstatseventhandler.cpp:264
namespace f4m_141474ad0 {
extern "C" {
bool __fastcall GameScript_SaveMap(const void* map, const void* cmp, const void* keyFn, const void* saveLoad, const void* rw, void* storage);
}

class TrackedStatsEventHandler_141474ad0 {
public:
    void* sink;
    uint64_t singleton;
    void* spVM;
    BSSpinLock TrackedStatsLock;
    uint64_t RegisteredObjects[6];

    bool __fastcall SaveGame(const void* aSaveLoadInterface, const void* aHandleReaderWriter, void* arStorage) const;
};

struct CompareFunctor_141474ad0 {};

// src: PC_PDB_2019 0x141474ad0
bool __fastcall TrackedStatsEventHandler_141474ad0::SaveGame(const void* aSaveLoadInterface, const void* aHandleReaderWriter, void* arStorage) const {
    BSAutoLock<BSSpinLock> guard((BSSpinLock&)TrackedStatsLock);
    CompareFunctor_141474ad0 compareFunctor;
    void* saveKeyFunctor = arStorage;
    return GameScript_SaveMap(RegisteredObjects, &compareFunctor, &saveKeyFunctor, aSaveLoadInterface, aHandleReaderWriter, arStorage);
}
}   // namespace f4m_141474ad0

// @f4 0x141474c50
// GameScript::TrackedStatsEventHandler::RegisterObjForEvent   bgsgamescripttrackedstatseventhandler.cpp:322
namespace f4m_141474c60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141474c60
{
    explicit ScopedMemoryContext_141474c60(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141474c60() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAutoLock_141474c60
{
    explicit BSAutoLock_141474c60(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock_141474c60() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class BSFixedString;
class BSTSmartPointerObject;

bool MiscStatManager_GetValue(const BSFixedString& name, int& value) throw();            // MiscStatManager::GetValue
void DispatchTrackedStatsEvent(const BSTSmartPointerObject* object, const BSFixedString& stat, int value, void* vm) throw();

struct AddLambda_141474c60
{
    const BSTSmartPointerObject* object;
    int threshold;
};

struct StatsTable_141474c60
{
    void GameScript_AddToMapAndCall(const BSFixedString& stat, AddLambda_141474c60* fn) throw();
};

namespace GameScript {

class TrackedStatsEventHandler
{
public:
    bool RegisterObjForEvent(const BSTSmartPointerObject& aspObject, const BSFixedString& aStat, int aThreshold);

    void* vtable;                   // 0x00
    char pad08[8];
    void* spVM;                     // 0x10
    BSSpinLock TrackedStatsLock;    // 0x18
    StatsTable_141474c60 RegisteredObjects;   // 0x20
};

// src: PC_PDB_2019 0x141474c60
bool TrackedStatsEventHandler::RegisterObjForEvent(const BSTSmartPointerObject& aspObject, const BSFixedString& aStat, int aThreshold)
{
    ScopedMemoryContext_141474c60 memoryContext(0x12);
    BSAutoLock_141474c60 guard(&TrackedStatsLock);
    int currentValue = 0;
    bool found = MiscStatManager_GetValue(aStat, currentValue);
    if (found) {
        if (currentValue >= aThreshold) {
            DispatchTrackedStatsEvent(&aspObject, aStat, currentValue, spVM);
        } else {
            AddLambda_141474c60 fn = { &aspObject, aThreshold };
            RegisteredObjects.GameScript_AddToMapAndCall(aStat, &fn);
        }
    }
    return found;
}

}
}   // namespace f4m_141474c60

// @f4 0x141474d40
// GameScript::TrackedStatsEventHandler::UnregisterObjForEvent   bgsgamescripttrackedstatseventhandler.cpp:353
namespace f4m_141474d50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141474d50
{
    explicit ScopedMemoryContext_141474d50(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141474d50() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141474d50
{
    explicit BSAutoLock_141474d50(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141474d50() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Table_141474d50
{
    void GameScript_GetFromMapCallAndClear(void* arg, void* context) throw();
};

class Handler_141474d50
{
public:
    void GameScript_TrackedStatsEventHandler_UnregisterObjForEvent(void* event, void* arg);

    void* vtable;
    char pad08[0x18 - 0x8];
    BSSpinLock lock;
    Table_141474d50 table;
};

void Handler_141474d50::GameScript_TrackedStatsEventHandler_UnregisterObjForEvent(void* event, void* arg)
{
    ScopedMemoryContext_141474d50 memoryContext(0x12);
    BSAutoLock_141474d50 guard(&lock);
    void* context = event;
    table.GameScript_GetFromMapCallAndClear(arg, &context);
}
}   // namespace f4m_141474d50

// @f4 0x141474df0
// GameScript::TrackedStatsEventHandler::UnregisterForAllStatEvents   bgsgamescripttrackedstatseventhandler.cpp:365
namespace f4m_141474e00 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141474e00
{
    explicit ScopedMemoryContext_141474e00(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141474e00() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141474e00
{
    explicit BSAutoLock_141474e00(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141474e00() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Table_141474e00
{
    void BSTScatterTableBase_ConditionalRemoveImpl(void** arg) throw();
};

struct Handler_141474e00
{
    void GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(void* source);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    char pad20[0x28 - 0x20];
    Table_141474e00 table;          // 0x28
};

void Handler_141474e00::GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(void* source)
{
    ScopedMemoryContext_141474e00 memoryContext(0x12);
    BSAutoLock_141474e00 guard(&lock);
    void* arg = source;
    table.BSTScatterTableBase_ConditionalRemoveImpl(&arg);
}
}   // namespace f4m_141474e00

// @f4 0x141474e90
// GameScript::TrackedStatsEventHandler::ProcessEvent   bgsgamescripttrackedstatseventhandler.cpp:385
namespace f4m_141474ea0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141474ea0
{
    explicit ScopedMemoryContext_141474ea0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141474ea0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141474ea0
{
    explicit BSAutoLock_141474ea0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141474ea0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

namespace GameScript
{

struct TrackedStatsEvent;

// src: RTTI (class name)
class TrackedStatsEventHandler
{
public:
    struct Context
    {
        const TrackedStatsEvent* event;
        TrackedStatsEventHandler* handler;
    };

    struct Table
    {
        void GameScript_GetFromMapCallAndClear_2(const TrackedStatsEvent* event, Context* context) throw();
    };

    uint32_t GameScript_TrackedStatsEventHandler_ProcessEvent(const TrackedStatsEvent* event, void* source);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table table;                    // 0x20
};

// Virtual slot 1 (ProcessEvent): under the lock and memory context 0x12, hands the event to the tracked-stat table.
uint32_t TrackedStatsEventHandler::GameScript_TrackedStatsEventHandler_ProcessEvent(const TrackedStatsEvent* event, void* source)
{
    ScopedMemoryContext_141474ea0 memoryContext(0x12);
    BSAutoLock_141474ea0 guard(&lock);
    Context context = { event, this };
    table.GameScript_GetFromMapCallAndClear_2(event, &context);
    return 0;
}

}
}   // namespace f4m_141474ea0

// @f4 0x141474f50
// GameScript::TrackedStatsEventHandler::DumpEventInformationToLog   bgsgamescripttrackedstatseventhandler.cpp:403
namespace f4m_141474f60 {
struct BSString_141474f60 {
    char buf[0x40];
    char* data;
    uint32_t size;
    uint32_t cap;
};

struct Functor_141474f60 {
    void* vft;
    void** pArg;
    uint64_t f10;
};

struct Args_141474f60 {
    uint64_t a3;
    uint64_t a4;
    void* a5;
    BSString_141474f60* str;
};

extern "C" {
extern void* DAT_142d8e0e0;
extern void* DAT_142db5ca8;
void __fastcall BSStringT_SPrintF(BSString_141474f60* s, void* fmt, void* a2);
void __fastcall BSScript_ICachedErrorMessage_ctor(Functor_141474f60* fn);
void __fastcall BSFixedString_ctor(uint64_t* s);
void __fastcall BSScript_ErrorLogger_PostCachedError(void* a5, Functor_141474f60* fn, uint32_t z);
void __fastcall BSFixedString_dtor(uint64_t* s);
void __fastcall BSScript_ICachedErrorMessage_dtor(Functor_141474f60* fn);
void __fastcall BSTScatterTableBase_ForEachImpl(void* map, Args_141474f60* args);
}

class TrackedStatsEventHandler_141474f60 {
public:
    uint64_t f00[3];
    BSSpinLock lock;
    uint64_t f20;
    uint64_t map[4];

    void __fastcall DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5);
};

// src: PC_PDB_2019 0x141474f60
void __fastcall TrackedStatsEventHandler_141474f60::DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5) {
    BSString_141474f60 str;
    str.data = 0;
    str.size = 0;
    BSStringT_SPrintF(&str, &DAT_142d8e0e0, a2);
    {
        void* argCopy = a2;
        Functor_141474f60 fn;
        BSScript_ICachedErrorMessage_ctor(&fn);
        fn.vft = &DAT_142db5ca8;
        fn.pArg = &argCopy;
        BSFixedString_ctor(&fn.f10);
        BSScript_ErrorLogger_PostCachedError(a5, &fn, 0);
        BSFixedString_dtor(&fn.f10);
        BSScript_ICachedErrorMessage_dtor(&fn);
    }
    BSAutoLock<BSSpinLock> guard(lock);
    Args_141474f60 args;
    args.a3 = a3;
    args.a4 = a4;
    args.a5 = a5;
    args.str = &str;
    BSTScatterTableBase_ForEachImpl(map, &args);
}
}   // namespace f4m_141474f60

// @f4 0x1414751a0
// <lambda_55dfc733424c3e25018523a493f39eec>::operator()   bgsgamescripttrackedstatseventhandler.cpp:29
namespace f4m_1414751b0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Variable_FromString(void* var, const void* str);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx_1414751b0 {
    uint32_t saved;
    MemCtx_1414751b0(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_1414751b0() { etMemContextS = saved; }
};

struct TypeInfo_1414751b0 {
    uint64_t raw;
    TypeInfo_1414751b0() {}
    TypeInfo_1414751b0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1414751b0 {
    TypeInfo_1414751b0 type;
    uint64_t value;
    Variable_1414751b0() {}
    Variable_1414751b0(TypeInfo_1414751b0 ty) : type(ty), value(0) {}
    ~Variable_1414751b0() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_1414751b0& other) {
        TypeInfo_1414751b0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1414751b0 {
    uint64_t pad;
    Variable_1414751b0* data;
};

struct Src_1414751b0 {
    const void* f0;
    uint32_t f1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1414751b0
bool PackStruct_1414751b0(const Src_1414751b0& src, VarArray_1414751b0& outArr) {
    MemCtx_1414751b0 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        Variable_1414751b0 tmp(TypeInfo_1414751b0(2));
        BSScript_Variable_FromString(&tmp, src.f0);
        tmp.Swap(outArr.data[0]);
    }
    {
        uint32_t v1 = src.f1;
        Variable_1414751b0 tmp(TypeInfo_1414751b0(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v1;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_1414751b0

// @f4 0x1414753f0
// GameScript::Internal::StatsEventList::Unregister   bgsgamescripttrackedstatseventhandler.cpp:99
namespace f4m_141475400 {
// src: reasoned layout: the container passed on sits at +8
struct Owner_141475400 {
    void* unk00;   // 00
    char list[8];  // 08
};

void* BSTArray_ConditionalRemove(void* list, void** item, bool flag);

// src: reasoned; passes the address of its second argument to BSTArray_ConditionalRemove for the list at +8. Name unknown.
void* Internal_StatsEventList_Unregister(Owner_141475400* owner, void* item)
{
    void* local = item;
    return BSTArray_ConditionalRemove(owner->list, &local, true);
}
}   // namespace f4m_141475400

// @f4 0x141475420
// GameScript::Internal::StatsEventList::DispatchEvents   bgsgamescripttrackedstatseventhandler.cpp:112
namespace f4m_141475430 {
// src: reasoned; a three-field item passed by reference
struct Item_141475430 {
    void* first;   // 00
    int second;    // 08
    void* third;   // 10
    Item_141475430(void* first, int second, void* third) : first(first), second(second), third(third) {}
};

void* BSTArray_ConditionalRemove_2(void* list, const Item_141475430& item, bool flag);

struct Owner_141475430 {
    void* unk00;   // 00
    char list[8];  // 08
};

// src: reasoned; adds an item built from the three values to the +8 list. Name unknown.
void* Internal_StatsEventList_DispatchEvents(Owner_141475430* owner, void* first, int second, void* third)
{
    return BSTArray_ConditionalRemove_2(owner->list, Item_141475430(first, second, third), true);
}
}   // namespace f4m_141475430

// @f4 0x141475450
// GameScript::Internal::StatsEventList::Save   bgsgamescripttrackedstatseventhandler.cpp:130
namespace f4m_141475460 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    struct StreamBuffer
    {
        char pad00[0x10];
        char* pCurrent;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apBuffer);

    template <class T>
    BSStorageDefs::ErrorCode WriteData(T aData)
    {
        BSStorageDefs::ErrorCode e;
        if (UseStreamBuffer && upStreamBuffer)
        {
            e = PrepareStreamBuffer(sizeof(T));
            if (e == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            e = Write(sizeof(T), &aData);
        }
        return e;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

namespace BSScript
{
    class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };
    struct IHandleReaderWriter { virtual ~IHandleReaderWriter(); };
}

struct Entry_141475460
{
    void* pObject;
    int iValue;
};

namespace GameScript
{
namespace Internal
{
    struct SaveLambda_141475460
    {
        const BSScript::IVMSaveLoadInterface& aSaveLoadInterface;
        BSStorage& arStorage;
        bool& retVal;
        int lambda_3bccc65c_op_call(const Entry_141475460& e) const;
    };

    class StatsEventList
    {
    public:
        bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, BSStorage& arStorage) const;

        unsigned int uiRefCount;
        struct Array
        {
            Entry_141475460* data;
            unsigned int capacity;
            unsigned int pad;
            unsigned int size;
            const Entry_141475460* begin() const { return !size ? 0 : data; }
            const Entry_141475460* end() const { return !size ? 0 : data + size; }
        } Objects;
    };

    // src: PC_PDB_2019 0x141475460
    bool StatsEventList::Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, BSStorage& arStorage) const
    {
        bool retVal = arStorage.WriteData(Objects.size) == BSStorageDefs::kSuccess;
        SaveLambda_141475460 f = { aSaveLoadInterface, arStorage, retVal };
        for (const Entry_141475460* it = Objects.begin(), *e = Objects.end(); it != e; ++it)
        {
            if (f.lambda_3bccc65c_op_call(*it) != 1)
                break;
        }
        return retVal;
    }
}
}
}   // namespace f4m_141475460

// @f4 0x141475540
// GameScript::Internal::StatsEventList::SaveEmpty   bgsgamescripttrackedstatseventhandler.cpp:149
namespace f4m_141475550 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool Internal_StatsEventList_SaveEmpty(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_141475550

// @f4 0x141475880
// GameScript::Internal::StatsEventList::DumpEventInformationToLog   bgsgamescripttrackedstatseventhandler.cpp:201
namespace f4m_141475890 {
struct StatsEventList
{
    void* refCount;
    void* Objects;
    uint8_t pad10[0x8];
    int count;
};

struct Entry
{
    void* object;
    int value;
};

struct CachedErrorMessage
{
    void* vtable;
    void* capture;
    void* fixedString;
    void* linePrefix;
    void* event;
    Entry* entry;
    int value;
};

extern unsigned char DAT_142db5c90[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
int BSFixedString_QLength(void*);
void* BSScript_Object_GetHandle(void*);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*);
void BSScript_ErrorLogger_PostCachedError(void*, void*, unsigned int);
bool BSScript_IsTypeOrParentType(void*, void*);

void Internal_StatsEventList_DumpEventInformationToLog(StatsEventList* apThis, void* apLinePrefix, void* apEvent, void* aObject, void* aScriptName, void* arLogger)
{
    CachedErrorMessage msg;
    void* value = 0;
    void* value2 = 0;
    int count = apThis->count;
    int index = 0;
    if (count != 0)
    {
        value2 = apThis->Objects;
        index = count;
        value = (uint8_t*)value2 + (((unsigned __int64)(uint32_t)index) << 4);
    }
    Entry* cur = (Entry*)value2;
    if ((void*)cur != (void*)value)
    {
        do
        {
            if ((&cur->object)[0] != 0 && (void*)BSScript_Object_GetHandle(cur->object) == (void*)aObject)
            {
                if (BSFixedString_QLength(aScriptName) == 0 || (BSScript_IsTypeOrParentType(aScriptName, cur->object)) != false)
                {
                    int value5 = cur->value;
                    msg.linePrefix = apLinePrefix;
                    msg.event = apEvent;
                    msg.entry = cur;
                    msg.value = value5;
                    BSScript_ICachedErrorMessage_ctor(&msg);
                    msg.capture = &msg.linePrefix;
                    msg.vtable = DAT_142db5c90;
                    BSFixedString_ctor(&msg.fixedString);
                    BSScript_ErrorLogger_PostCachedError(arLogger, &msg, 0);
                    BSFixedString_dtor(&msg.fixedString);
                    BSScript_ICachedErrorMessage_dtor(&msg);
                }
            }
            cur = (Entry*)((uint8_t*)cur + 16);
        } while (((void*)(cur)) != (void*)value);
    }
}
}   // namespace f4m_141475890

// @f4 0x141475a40
// <lambda_1c5c8b85905ee524e7d7e4692efa3706>::operator()   bgsgamescripttrackedstatseventhandler.cpp:114
namespace f4m_141475a50 {
extern "C" void DispatchTrackedStatsEvent(void* self, void* data, uint32_t count, void* items);

struct FUN_141475a50_Arg1 {
    void* data;
    uint32_t size;
    uint32_t pad0c;
    void* items;
};

struct FUN_141475a50_Arg2 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t size;
};

extern "C" int lambda_1c5c8b85_op_call(FUN_141475a50_Arg1* self, FUN_141475a50_Arg2* other, uint8_t* out)
{
    int32_t a = static_cast<int32_t>(self->size);
    int32_t b = static_cast<int32_t>(other->size);
    uint8_t result = static_cast<uint8_t>(a >= b);
    *out = result;
    if (result != 0) {
        DispatchTrackedStatsEvent(other, self->data, self->size, self->items);
    }
    return 1;
}
}   // namespace f4m_141475a50

// @f4 0x141475aa0
// <lambda_3bccc65c6bb74a1db58594bfcf454c1a>::operator()   bgsgamescripttrackedstatseventhandler.cpp:136
namespace f4m_141475ab0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNoError = 0
    };
}

struct BSStorageStream
{
    void* unk00;
    void* unk08;
    char* pWritePos;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode WriteValue(T aValue)
    {
        BSStorageDefs::ErrorCode err;
        if (bUseStream && pStream)
        {
            err = PrepareStreamBuffer(sizeof(T));
            if (err == BSStorageDefs::kNoError)
            {
                BSStorageStream* pS = pStream;
                *(T*)pS->pWritePos = aValue;
                pS->pWritePos += sizeof(T);
            }
        }
        else
        {
            err = Write(sizeof(T), (const char*)&aValue);
        }
        return err;
    }

    void* unk08;
    BSStorageStream* pStream;
    bool bUseStream;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t aNumBytes);
};

class TESForm;

namespace BSScript
{
    // Turns game objects into the handles the script save stores.
    class IHandleReaderWriter
    {
    public:
        virtual void v00();
        virtual void v08();
        virtual void v10();
        virtual void v18();
        virtual void v20();
        virtual void v28();
        virtual void v30();
        virtual void v38();
        virtual uint64_t GetHandle(const TESForm* apForm) const;
    };
}

// One tracked stat: the form and its value.
struct TrackedStatEntry
{
    const TESForm* pForm;
    uint32_t uiValue;
};

// The per-entry save lambda: writes the form's handle, then the value.
struct SaveTrackedStatFunctor
{
    const BSScript::IHandleReaderWriter& aHandleReaderWriter;
    BSStorage& arStorage;
    bool& bResult;

    BSContainer::ForEachResult lambda_3bccc65c_op_call(const TrackedStatEntry& aObj) const;
};

BSContainer::ForEachResult SaveTrackedStatFunctor::lambda_3bccc65c_op_call(const TrackedStatEntry& aObj) const
{
    bResult = arStorage.WriteValue(aHandleReaderWriter.GetHandle(aObj.pForm)) == BSStorageDefs::kNoError;
    bResult = bResult && arStorage.WriteValue(aObj.uiValue) == BSStorageDefs::kNoError;
    return bResult ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141475ab0

// @f4 0x141475bd0
// <lambda_256019cf0fbe9a3e77970966aad7a9c6>::operator()   bgsgamescripttrackedstatseventhandler.cpp:183
namespace f4m_141475be0 {
extern "C" {
    extern const char DAT_142db5bd0[];
    extern const char DAT_142c4bb83[];
    void BSStringT_SPrintF_2(void* buf, const char* fmt, void* arg);
    void BSFixedString_op_shift_left(void* dst, const char* s);
}

struct _FmtBuf_141475be0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141475be0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141475be0(void*** a, void* dst) {
    _FmtBuf_141475be0 b;
    BSStringT_SPrintF_2(&b, DAT_142db5bd0, **a);
    BSFixedString_op_shift_left(dst, b.CStr());
}
}   // namespace f4m_141475be0

// @f4 0x141475c60
// <lambda_cfe919020b023f99e9e99fd68034caf3>::operator()   bgsgamescripttrackedstatseventhandler.cpp:211
namespace f4m_141475c70 {
namespace BSScript {
class Object;
}
void lambda_cfe91902_op_call(uint64_t *a1,uint8_t *a2);
namespace BSScript {
class Object {
public:
    void CastToString(char *, unsigned int, bool) const;
};
}

int BSStringT_SPrintF_2(uint8_t *, char *, uint64_t, char *, uint64_t, uint32_t, ...);
uint8_t * BSFixedString_op_shift_left(uint8_t *, char *);

void lambda_cfe91902_op_call(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s818;
    char s408 [1024];

    ((BSScript::Object *)(*(uint8_t **)a1[2]))->CastToString(s408, 0x400, false);
    m_s818.f1 = (char *)0x0;
    m_s818.f2 = 0;
    BSStringT_SPrintF_2(m_s818.f0,"%s%s registered for tracked stat \"%s\" at threshold %d",*a1,s408, a1[1],*(uint32_t *)(a1 + 3));
    v1 = "";
    if (m_s818.f1 != (char *)0x0) {
        v1 = m_s818.f1;
    }
    BSFixedString_op_shift_left(a2,v1);
    return;
}
}   // namespace f4m_141475c70

// @f4 0x141475d10
// <lambda_968bfb3881ec165b1e05f5396e7d4708>::operator()   bgsgamescripttrackedstatseventhandler.cpp:268
namespace f4m_141475d20 {
const char* BSFixedString_QString(void*);

int lambda_968bfb38_op_call(void*, void* object, void* object2)
{
    return _stricmp(BSFixedString_QString(object), BSFixedString_QString(object2));
}
}   // namespace f4m_141475d20

// @f4 0x141475d50
// <lambda_968bfb3881ec165b1e05f5396e7d4708>::<helper_func_cdecl>   bgsgamescripttrackedstatseventhandler.cpp:270
namespace f4m_141475d60 {
const char* BSFixedString_QString(void*);

int lambda_968bfb38(void* object, void* object2)
{
    return _stricmp(BSFixedString_QString(object), BSFixedString_QString(object2));
}
}   // namespace f4m_141475d60

// @f4 0x141475db0
// <lambda_da361e621a82db005c2f7b1107a6cafd>::operator()   bgsgamescripttrackedstatseventhandler.cpp:272
namespace f4m_141475dc0 {
namespace BSStorageDefs {
    enum ErrorCode {
        kError_None = 0
    };
}

struct BSStorageStreamBuffer {
    char* m_start;
    size_t m_size;
    char* m_current;

    template <class T>
    void WriteValue(T aValue) {
        *reinterpret_cast<T*>(m_current) = aValue;
        m_current += sizeof(T);
    }
};

class BSStorage {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual BSStorageDefs::ErrorCode WriteRaw(size_t aLength, const void* apData);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aSize);

    friend struct TrackedStatWriter;

public:
    uint64_t m_field08;
    BSStorageStreamBuffer* m_buffer;
    bool m_useBuffer;
};

struct TrackedStatWriter {
    BSStorage* m_storage;

    bool lambda_da361e62_op_call(const BSFixedString& aString) const;
};

bool TrackedStatWriter::lambda_da361e62_op_call(const BSFixedString& aString) const {
    const char* str = aString.QString();
    BSStorage* storage = m_storage;
    uint32_t length = str ? static_cast<uint32_t>(strlen(str)) : 0;
    BSStorageDefs::ErrorCode err;
    if (storage->m_useBuffer && storage->m_buffer) {
        err = storage->PrepareStreamBuffer(static_cast<size_t>(length) + sizeof(uint32_t));
        if (err == BSStorageDefs::kError_None) {
            BSStorageStreamBuffer* buf = storage->m_buffer;
            uint32_t strLen = str ? static_cast<uint32_t>(strlen(str)) : 0;
            buf->WriteValue<uint32_t>(strLen);
            if (strLen != 0) {
                memcpy_s(buf->m_current, buf->m_size - (buf->m_current - buf->m_start), str, strLen);
                buf->m_current += strLen;
            }
        }
    } else {
        err = storage->Write<uint32_t>(length);
        if (err == BSStorageDefs::kError_None && length != 0) {
            err = storage->WriteRaw(length, str);
        }
    }
    return err == BSStorageDefs::kError_None;
}
}   // namespace f4m_141475dc0

// @f4 0x141475ee0
// <lambda_fc3b54f9f025bfdd9a83d7d14a247165>::operator()   bgsgamescripttrackedstatseventhandler.cpp:306
namespace f4m_141475ef0 {
// src: reasoned layout: a pointer held at +0
struct Holder_141475ef0 {
    void* object;  // 00
};

int BSStorage_ReadString(void* object, void* value, void* extra);

// src: reasoned; sets *done, then true when BSStorage_ReadString returns 0. Name unknown.
bool lambda_fc3b54f9_op_call(Holder_141475ef0* holder, void* value, bool* done)
{
    *done = true;
    return BSStorage_ReadString(holder->object, value, 0) == 0;
}
}   // namespace f4m_141475ef0

// @f4 0x141475f60
// <lambda_f42dd06617fc23b9f4f6b11ee1a5c7d4>::operator()   bgsgamescripttrackedstatseventhandler.cpp:357
namespace f4m_141475f70 {
void* BSTArray_ConditionalRemove(void* list, void** item, bool flag);

struct Target_141475f70 {
    void* unk00;   // 00
    char list[8];  // 08
};

// src: reasoned; passes a copy of the first argument value to BSTArray_ConditionalRemove for the target +8 list. Name unknown.
void* lambda_f42dd066_op_call(void* const* item, Target_141475f70* const* target)
{
    void* local = *item;
    return BSTArray_ConditionalRemove((*target)->list, &local, true);
}
}   // namespace f4m_141475f70

// @f4 0x141475fa0
// <lambda_81cde7292d2d8100e498341b9088e8d6>::operator()   bgsgamescripttrackedstatseventhandler.cpp:369
namespace f4m_141475fb0 {
extern "C" void BSTArray_ConditionalRemove(void* self, void* out, uint8_t flag);

extern "C" int lambda_81cde729_op_call(void* a1, void* a2, void** a3, uint8_t* a4)
{
    uint8_t flag = (*a3 == nullptr);
    *a4 = flag;
    if (!flag) {
        void* v = *reinterpret_cast<void**>(a1);
        uint8_t* p = static_cast<uint8_t*>(*a3) + 8;
        void* local = v;
        BSTArray_ConditionalRemove(p, &local, 1);
        *a4 = (*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(*a3) + 0x18) == 0);
    }
    return 1;
}
}   // namespace f4m_141475fb0

// @f4 0x141476020
// <lambda_a46d6316c232e61a5baa923f7276f6a7>::operator()   bgsgamescripttrackedstatseventhandler.cpp:390
namespace f4m_141476030 {
extern "C" void BSTArray_ConditionalRemove_2(void* self, void* desc, uint8_t flag);

struct Desc_141476030 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void lambda_a46d6316_op_call(void* self, void* arg)
{
    Desc_141476030 desc;
    void* a = *reinterpret_cast<void**>(self);
    desc.unk00 = a;
    desc.unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a) + 8);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    desc.unk10 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x10);
    void* target = *reinterpret_cast<void**>(arg);
    BSTArray_ConditionalRemove_2(reinterpret_cast<uint8_t*>(target) + 8, &desc, 1);
}
}   // namespace f4m_141476030

// @f4 0x141476070
// <lambda_1a42f860b383b72827675c5211efbf43>::operator()   bgsgamescripttrackedstatseventhandler.cpp:409
namespace f4m_141476080 {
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

void BSStringT_SPrintF_2(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_1a42f860_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF_2(&buffer, "%sTracked stat events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_141476080

// @f4 0x141476100
// <lambda_0fa7dd753f229b0e18f1ea16305e2c7a>::operator()   bgsgamescripttrackedstatseventhandler.cpp:417
namespace f4m_141476110 {
uint64_t BSFixedString_QString(uint64_t);
uint64_t Internal_StatsEventList_DumpEventInformationToLog(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142c4bb83[];

uint32_t lambda_0fa7dd75_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSFixedString_QString(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x40);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
        Internal_StatsEventList_DumpEventInformationToLog(value7, (value5 != 0) ? value5 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), callResult1, value8, value6, value4);
        return 1;
    }
    return 1;
}
}   // namespace f4m_141476110

// @f4 0x141476180
// <lambda_f7b3ad9019b6c470d439eef0f5faec37>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141476190 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f7b3ad90_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141476190

// @f4 0x141476200
// <lambda_feeb2cc8a560281e495127d34c2e057d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141476210 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_feeb2cc8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141476210

// @f4 0x141476290
// <lambda_456fb9f1b63225e353c9b763b1bf6008>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1414762a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_456fb9f1_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1414762a0

// @f4 0x1414762e0
// <lambda_456fb9f1b63225e353c9b763b1bf6008>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1414762f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_456fb9f1(ManagedObject* const& object)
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
}   // namespace f4m_1414762f0

// @f4 0x141476360
// <lambda_52f8a00da6a59a8d6849167c81c77861>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141476370 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_52f8a00d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141476370

// @f4 0x141476380
// <lambda_52f8a00da6a59a8d6849167c81c77861>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141476390 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_52f8a00d(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141476390

// @f4 0x1414763e0
// <lambda_6b907b9b9872c5a2dd20159d0963031c>::operator()   bgsgamescriptutils.h:178
namespace f4m_1414763f0 {
bool lambda_da361e62_op_call(void* a);
bool Internal_StatsEventList_Save(void* a, void* b, void* c, void* d);
bool Internal_StatsEventList_SaveEmpty(void* a);

struct ValidationVisitor_1414763f0
{
    uint8_t* result;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

uint32_t lambda_6b907b9b_op_call(ValidationVisitor_1414763f0* visitor, void* unused, void** item)
{
    *visitor->result = (*visitor->result != 0 && lambda_da361e62_op_call(visitor->unk08)) ? 1 : 0;
    if (*item) {
        *visitor->result = (*visitor->result != 0 && Internal_StatsEventList_Save(*item, visitor->unk10, visitor->unk18, visitor->unk20)) ? 1 : 0;
    } else {
        *visitor->result = (*visitor->result != 0 && Internal_StatsEventList_SaveEmpty(visitor->unk20)) ? 1 : 0;
    }
    return *visitor->result != 0;
}
}   // namespace f4m_1414763f0

// @f4 0x141476a30
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_ef2178286cf8ea5b696cc80449437bd4> >   bstarray.h:614
namespace f4m_141476a40 {
// Removes the first entry of a keyed list whose object matches, keeping the order or swapping the last entry in.

// A reference-counted object; the class is not identified yet.
class Unknown141476a40Object;

int BSScript_Object_DecRef(Unknown141476a40Object* object);
void BSScript_Object_dtor(Unknown141476a40Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown141476a40Object.
class Unknown141476a40Ref {
public:
    ~Unknown141476a40Ref()
    {
        Unknown141476a40Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown141476a40Object* object;
};

struct Unknown141476a40Entry
{
    Unknown141476a40Ref key;
    uint64_t value;
};

struct Unknown141476a40Iterator
{
    Unknown141476a40Iterator(Unknown141476a40Entry* data, uint32_t size, uint32_t index) : ptr(size == 0 ? 0 : data + index) {}
    ~Unknown141476a40Iterator() {}

    bool operator!=(const Unknown141476a40Iterator& other) const { return ptr != other.ptr; }
    Unknown141476a40Iterator& operator++()
    {
        ++ptr;
        return *this;
    }

    Unknown141476a40Entry* ptr;
};

class Unknown141476a40List
{
public:
    void BSTArray_ConditionalRemove(const Unknown141476a40Ref* const& key, bool unordered);

    Unknown141476a40Entry* Data() { return static_cast<Unknown141476a40Entry*>(allocator.data); }

    void BSTArray_Remove(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void Unknown141476a40List::BSTArray_ConditionalRemove(const Unknown141476a40Ref* const& key, bool unordered)
{
    Unknown141476a40Iterator it(Data(), base.size, 0);
    int searching = 1;
    for (; it != Unknown141476a40Iterator(Data(), base.size, base.size) && searching == 1;) {
        bool found = it.ptr->key.object == key->object;
        searching = !found;
        if (found) {
            if (unordered) {
                uint32_t index = (uint32_t)(it.ptr - Data());
                uint32_t count = base.size - index - 1;
                uint32_t moved = count < 1 ? count : 1;
                Data()[index].~Unknown141476a40Entry();
                base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(Unknown141476a40Entry));
                --base.size;
                it = Unknown141476a40Iterator(Data(), base.size, index);
            } else {
                uint32_t index = (uint32_t)(it.ptr - Data());
                BSTArray_Remove(index, 1);
                it = Unknown141476a40Iterator(Data(), base.size, index);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_141476a40

// @f4 0x141476d20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1181
namespace f4m_141476d30 {
namespace GameScript {
namespace Internal {
struct StatsEventList {
  long references;
  unsigned pad04;
  char registrations[0x10];
  unsigned size;
};
} // namespace Internal
} // namespace GameScript
using GameScript::Internal::StatsEventList;
struct Entry {
  BSFixedString key;
  StatsEventList *value;
  Entry *next;
};
extern void BSTArray_ConditionalRemove(void *, const unsigned __int64 &, bool);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern void BSFixedString_op_assign(BSFixedString *, const BSFixedString &);
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTSmartPointerIntrusiveRefCount_Release(StatsEventList *);
struct UnregisterFilter {
  unsigned __int64 handle;
  bool Unregister(StatsEventList *const &aspList) const {
    unsigned __int64 uiHandle = handle;
    BSTArray_ConditionalRemove(aspList->registrations, uiHandle, true);
    return aspList->size == 0;
  }
  bool operator()(const BSFixedString &, StatsEventList *const &aspList) const {
    bool bremove = !aspList;
    if (!bremove)
      bremove = Unregister(aspList);
    return bremove;
  }
};
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class StatsEventTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x141476d30
void BSTScatterTableBase_ConditionalRemoveImpl(StatsEventTable *table, const UnregisterFilter &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(curr->key.pData), 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            BSFixedString_op_assign(&curr->key, next->key);
            StatsEventList *replacement = next->value;
            StatsEventList *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              BSTSmartPointerIntrusiveRefCount_Release(old);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTSmartPointerIntrusiveRefCount_Release(removed->value);
          BSFixedString_dtor(&removed->key);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_141476d30

// @f4 0x141476fc0
// Find<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,<lambda_0f8299e04402b757b0ee672945e787f3>,BSTArrayHeapAllocator,BSTSmartPointer<BSScript::Object,BSTSmartPointerIn   bstarrayalg.h:197
namespace f4m_141476fd0 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_141476fd0

// @f4 0x141477020
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::ForEach<<lambda_3bccc65c6bb74a1db58594bfcf454c1a> >   bstarray.h:712
namespace f4m_141477030 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_3bccc65c_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_3bccc65c_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141477030

// @f4 0x1414770a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1505
namespace f4m_1414770b0 {
// src: PC_PDB_2019 0x1414770b0

struct BSFixedString_1414770b0 {
    uint64_t data;
    const char* QString() const;
};

struct Entry_1414770b0 {
    BSFixedString_1414770b0 key;
    void* val;
    Entry_1414770b0* next;
};

struct Iter_1414770b0 {
    Entry_1414770b0* cur;
    Entry_1414770b0* end;

    Iter_1414770b0(Entry_1414770b0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1414770b0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1414770b0* entries;

    Iter_1414770b0 Begin() const {
        return Iter_1414770b0(entries, cap);
    }

    Entry_1414770b0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Holder_1414770b0 {
    uint8_t pad00[0x40];
    const char* name;
};

struct Visitor_1414770b0 {
    uint64_t f00;
    void* f08;
    void* f10;
    Holder_1414770b0* f18;
};

extern "C" {
const char* __fastcall BSFixedString_QString(const BSFixedString_1414770b0* s);
void __fastcall Internal_StatsEventList_DumpEventInformationToLog(void* obj, const char* name, const char* keyStr, uint64_t f00, void* f08, void* f10);
}

void BSTScatterTableBase_ForEachImpl(Table_1414770b0* table, Visitor_1414770b0* vis) {
    Iter_1414770b0 it = table->Begin();
    Entry_1414770b0* end = table->End();
    while (it.cur != end) {
        if (it.cur->val) {
            const char* keyStr = BSFixedString_QString(&it.cur->key);
            const char* name = vis->f18->name ? vis->f18->name : "";
            Internal_StatsEventList_DumpEventInformationToLog(it.cur->val, name, keyStr, vis->f00, vis->f08, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace f4m_1414770b0

// @f4 0x141477180
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1520
namespace f4m_141477190 {
int lambda_6b907b9b_op_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_2(Table* table, void* context)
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
        result = lambda_6b907b9b_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141477190

// @f4 0x141477220
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:342
namespace f4m_141477230 {
struct Obj_141477230 { volatile long refCount; };

struct Entry_141477230
{
    uint64_t key;                     // 0x00
    Obj_141477230* value;             // 0x08
    Entry_141477230* next;            // 0x10: null when the slot is empty
};

struct Table_141477230
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_141477230* sentinel;        // 0x10
};

void BSTSmartPointerIntrusiveRefCount_Release(Obj_141477230* old);

bool BSTScatterTableKernel_GetAt(Table_141477230* table, Entry_141477230* entries, uint32_t hash, const uint64_t* key, Obj_141477230** out)
{
    Entry_141477230* result = 0;
    if (entries)
    {
        Entry_141477230* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
    {
        Obj_141477230* value = result->value;
        Obj_141477230* old = *out;
        if (value != old)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            BSTSmartPointerIntrusiveRefCount_Release(old);
        }
    }
    return found;
}
}   // namespace f4m_141477230

// @f4 0x1414774f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:962
namespace f4m_141477500 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     BSTSmartPointer<GameScript::Internal::StatsEventList,...>, ...>>::KillTable
// src: PC_PDB_2019 0x141477500

extern unsigned char DAT_1438cc980[]; // MemoryManager instance buffer // src: PDB 1.10.155
extern unsigned DAT_1438cce00;        // MemoryManager instance init fence // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned); // MemoryManager::Deallocate // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* base);                           // BSTArrayBase::~BSTArrayBase // src: PDB 1.10.155
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);             // BSTArrayHeapAllocator::~BSTArrayHeapAllocator // src: PDB 1.10.155
void BSTArray_Clear(void* array, bool abFreeMemory);               // BSTArray<...>::Clear // src: PDB 1.10.155
void BSFixedString_dtor(void* str);                                    // BSFixedString::~BSFixedString // src: PDB 1.10.155

// BSFixedString holds a reference-counted string pool entry. // src: PDB 1.10.155
struct FixedString
{
    const char* data;
};

// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,...>,int>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct StatsObjectArray
{
    BSTArrayHeapAllocator allocator; // +0
    BSTArrayBase count;              // +0x10
};

// GameScript::Internal::StatsEventList: an intrusive refcount followed by its objects. // src: PDB 1.10.155
struct StatsEventList
{
    volatile long m_uiRefCount; // +0
    StatsObjectArray Objects;   // +8
};

// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<StatsEventList,...>,...> // src: PDB 1.10.155
struct TableEntry
{
    FixedString Key;          // +0
    StatsEventList* pValue;   // +8
    TableEntry* pNext;        // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct ScatterTable
{
    char pad0;               // +0
    unsigned int uiSize;     // +4
    unsigned int uiFree;     // +8
    unsigned int uiLastFree; // +0xC
    char pad10[0x10];
    TableEntry* pTable;      // +0x20
};

typedef void (*KillTableFunctor)(const FixedString* key, StatsEventList* const* value);

void BSTScatterTableBase_KillTable(ScatterTable* table, KillTableFunctor aFunctor, bool abFreeMemory)
{
    TableEntry* pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                aFunctor(&pTable->Key, &pTable->pValue);
                StatsEventList* pValue = pTable->pValue;
                pTable->pNext = nullptr;
                if (pValue != nullptr && _InterlockedDecrement(&pValue->m_uiRefCount) == 0)
                {
                    BSTArray_Clear(&pValue->Objects, true);
                    BSTArrayBase_dtor(&pValue->Objects.count);
                    BSTArrayHeapAllocator_dtor(&pValue->Objects.allocator);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, pValue, false);
                }
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            TableEntry* pEntries = table->pTable;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pEntries, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_141477500

// @f4 0x141477920
// BSScript::ErrorLogger::PostError<<lambda_1a42f860b383b72827675c5211efbf43> >   bsscripterrorlogger.h:236
namespace f4m_141477930 {
// The message object the engine keeps for a cached script error: a vtable
// pointer and the text the error was built from.  src: RTTI (the vtable this
// function installs is a CachedErrorMessageImpl instantiation).
struct CachedErrorMessage
{
    void* vtable;
    const char* text;
};

extern uint8_t DAT_142db5ca8[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSScript_ErrorLogger_PostCachedError(void* runtime, CachedErrorMessage* message, int kind);
void BSFixedString_ctor(uint64_t* reference);
void BSFixedString_dtor(uint64_t* reference);

// src: reasoned name - builds a cached script error message for a piece of
// text and kind, then reports it to the script runtime on the current thread.
void ReportCachedScriptError(void* runtime, const char* text, int kind)
{
    CachedErrorMessage message;
    uint64_t reference[2];

    BSScript_ICachedErrorMessage_ctor(&message);
    message.text = text;
    message.vtable = DAT_142db5ca8;
    BSFixedString_ctor(reference);
    BSScript_ErrorLogger_PostCachedError(runtime, &message, kind);
    BSFixedString_dtor(reference);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141477930

// @f4 0x1414779a0
// BSScript::ErrorLogger::PostError<<lambda_cfe919020b023f99e9e99fd68034caf3> >   bsscripterrorlogger.h:236
namespace f4m_1414779b0 {
extern char DAT_142db5c90;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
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
    message.vtable = &DAT_142db5c90;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1414779b0

// @f4 0x141477a20
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_256019cf0fbe9a3e77970966aad7a9c6> >   bsscriptivirtualmachine.h:537
namespace f4m_141477a30 {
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

extern char DAT_142db5c78;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5c78;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141477a30

// @f4 0x141477aa0
// GameScript::SaveMap<BSFixedString,GameScript::Internal::StatsEventList,<lambda_968bfb3881ec165b1e05f5396e7d4708>,<lambda_da361e621a82db005c2f7b1107a6cafd> >   bgsgamescriptutils.h:172
namespace f4m_141477ab0 {
// src: PC_PDB_2019 0x141477ab0

namespace BSContainer {
enum ForEachResult {
	kStop = 0,
	kContinue = 1
};
}

namespace BSStorageDefs {
enum ErrorCode {
	kNoError = 0
};
}

struct BSStorageStream {
	void* unk00;
	void* unk08;
	char* pWritePos;
};

class BSStorage {
public:
	virtual ~BSStorage();
	virtual void v08();
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const char* apBytes);


	template <class T>
	BSStorageDefs::ErrorCode WriteValue(const T& aValue)
	{
		BSStorageDefs::ErrorCode err;
		if (bUseStream && pStream) {
			err = PrepareStreamBuffer(sizeof(T));
			if (err == BSStorageDefs::kNoError) {
				BSStorageStream* pS = pStream;
				*(T*)pS->pWritePos = aValue;
				pS->pWritePos += sizeof(T);
			}
		} else {
			err = Write(sizeof(T), (const char*)&aValue);
		}
		return err;
	}

	void* unk08;
	BSStorageStream* pStream;
	bool bUseStream;

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t aNumBytes);
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

namespace GameScript {
namespace Internal {
class StatsEventList {
public:
	bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
};
}
}

template <class T>
class BSTSmartPointer {
public:
	T* pObject;
	T* get() const { return pObject; }
};

struct StatsEntry {
	BSFixedString key;
	BSTSmartPointer<GameScript::Internal::StatsEventList> value;
	StatsEntry* pNext;
};

class StatsMap {
public:
	uint32_t unk00;
	uint32_t unk04;
	uint32_t unk08;
	uint32_t uiCapacity;
	uint32_t uiFree;
	uint32_t unk14;
	void* unk18;
	void* unk20;
	StatsEntry* pEntries;

	uint32_t size() const { return uiCapacity - uiFree; }

	class const_iterator {
	public:
		const StatsEntry* pCur;
		const StatsEntry* pEnd;
		const_iterator(const StatsEntry* apEntries, uint32_t auiCapacity) : pCur(0), pEnd(0)
		{
			if (apEntries) {
				pCur = apEntries;
				pEnd = apEntries + auiCapacity;
				while (AtEmpty())
					++pCur;
			}
		}
		bool AtEmpty() const { return pCur < pEnd && !pCur->pNext; }
		const StatsEntry& operator*() const { return *pCur; }
		const_iterator& operator++()
		{
			do {
				++pCur;
			} while (pCur < pEnd && !pCur->pNext);
			return *this;
		}
	};

	const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
	const StatsEntry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

	template <class F>
	__forceinline BSContainer::ForEachResult ForEach(F& arFunctor) const
	{
		const_iterator it = begin();
		const StatsEntry* pEnd = end();
		BSContainer::ForEachResult result = BSContainer::kContinue;
		for (; it.pCur != pEnd && result == BSContainer::kContinue; ++it)
			result = arFunctor(*it);
		return result;
	}
};

struct CompareFunctor {
	char unk00;
};

struct SaveKeyFunctor {
	bool lambda_da361e62_op_call(const StatsEntry& arEntry) const;
};

struct SaveEntryFunctor {
	bool& bResult;
	const SaveKeyFunctor& aSaveKeyFunctor;
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface;
	const BSScript::IHandleReaderWriter& aHandleReaderWriter;
	BSStorage& arStorage;

	__forceinline BSContainer::ForEachResult operator()(const StatsEntry& arEntry)
	{
		bResult = bResult && aSaveKeyFunctor.lambda_da361e62_op_call(arEntry);
		if (arEntry.value.get()) {
			bResult = bResult && arEntry.value.get()->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
		} else {
			bResult = bResult && arStorage.WriteValue<uint32_t>(0) == BSStorageDefs::kNoError;
		}
		return bResult ? BSContainer::kContinue : BSContainer::kStop;
	}
};

bool GameScript_SaveMap(const StatsMap& aMapToSave, const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
	uint32_t uiCount = aMapToSave.size();
	bool bResult = arStorage.WriteValue(uiCount) == BSStorageDefs::kNoError;
	if (bResult) {
		SaveEntryFunctor functor = { bResult, aSaveKeyFunctor, aSaveLoadInterface, aHandleReaderWriter, arStorage };
		aMapToSave.ForEach(functor);
	}
	return bResult;
}
}   // namespace f4m_141477ab0

// @f4 0x141477c90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:438
namespace f4m_141477ca0 {
struct FixedStr_141477ca0;
extern "C" void BSFixedString_ctor_2(FixedStr_141477ca0* dst, const FixedStr_141477ca0* src);

struct FixedStr_141477ca0 {
    void* pData;
    __forceinline FixedStr_141477ca0(const FixedStr_141477ca0& o) { BSFixedString_ctor_2(this, &o); }
};

struct RefObj_141477ca0 {
    volatile long refCount;
};

extern "C" {
void BSTSmartPointerIntrusiveRefCount_Release(RefObj_141477ca0* obj);
}

struct SmartPtr_141477ca0 {
    RefObj_141477ca0* ptr;

    __forceinline SmartPtr_141477ca0& operator=(const SmartPtr_141477ca0& other) {
        RefObj_141477ca0* p = other.ptr;
        RefObj_141477ca0* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            BSTSmartPointerIntrusiveRefCount_Release(old);
        }
        return *this;
    }

    __forceinline SmartPtr_141477ca0(const SmartPtr_141477ca0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141477ca0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141477ca0* dst, ScatterEntry_141477ca0* next, const FixedStr_141477ca0* key, const SmartPtr_141477ca0* value);

struct ScatterEntry_141477ca0 {
    FixedStr_141477ca0 key;
    SmartPtr_141477ca0 value;
    ScatterEntry_141477ca0* next;

    __forceinline ScatterEntry_141477ca0(ScatterEntry_141477ca0* nextEntry, const FixedStr_141477ca0& newKey, const SmartPtr_141477ca0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141477ca0;
extern ScatterEntry_141477ca0* BSTScatterTableKernel_GetNewEntry(ScatterTable_141477ca0* table, ScatterEntry_141477ca0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141477ca0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141477ca0* sentinel;
    bool SetAt(ScatterEntry_141477ca0* entries, uint32_t hash, const FixedStr_141477ca0* key, const SmartPtr_141477ca0* value);
};

// src: PC_PDB_2019 0x141477ca0
bool ScatterTable_141477ca0::SetAt(ScatterEntry_141477ca0* entries, uint32_t hash, const FixedStr_141477ca0* key, const SmartPtr_141477ca0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141477ca0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141477ca0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141477ca0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141477ca0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141477ca0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141477ca0), entry, sizeof(ScatterEntry_141477ca0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141477ca0

// @f4 0x141477e30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1058
namespace f4m_141477e40 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141477e40

// @f4 0x141477f70
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_55dfc733424c3e25018523a493f39eec> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_141477f80 {
struct ScrapHeap;
struct MemoryManager;

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
// The vtable of the std::function implementation that holds this callback (RTTI: _Func_impl over a lambda, with a
// BSTThreadScrapSTLAllocator, taking a BSScrapArray<BSScript::Variable>&).
extern const void* const DAT_142db5cc8;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, unsigned int size, unsigned int alignment);

// The state captured by the callable the function object wraps.
struct ScriptArrayCallback
{
    void* first;
    void* second;
    void* third;
};

// The thread scrap allocator the implementation is created with.
struct ScrapAllocator
{
    ScrapAllocator()
    {
    }

    ~ScrapAllocator()
    {
    }
};

// The heap-allocated implementation a function object points to when its callable does not fit inline.
struct ScriptArrayCallbackImpl
{
    const void* vtable;
    ScriptArrayCallback callable;
    ScrapAllocator allocator;

    ScriptArrayCallbackImpl(const ScriptArrayCallback& source, const ScrapAllocator& sourceAllocator)
        : vtable(&DAT_142db5cc8), callable(source), allocator(sourceAllocator)
    {
    }
};

// A function object taking a script variable array: inline callable storage, then the implementation pointer.
struct ScriptArrayFunction
{
    void* space0;
    void* space1;
    void* space2;
    ScriptArrayCallbackImpl* impl;
};

// Stores a copy of the callback in a new implementation allocated from the thread's scrap heap.
void std_Func_class_Reset_alloc(ScriptArrayFunction* function, const ScriptArrayCallback& callback)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* memory = ScrapHeap_Allocate(heap, sizeof(ScriptArrayCallbackImpl), 8);
    function->impl = new (memory) ScriptArrayCallbackImpl(callback, ScrapAllocator());
}
}   // namespace f4m_141477f80

// @f4 0x141478080
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,i   bstarray.inl:43
namespace f4m_141478090 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141478090

// @f4 0x141478180
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<Ga   bstscattertable.h:1611
namespace f4m_141478190 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_2(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_141478190

// @f4 0x1414781c0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmartP   bstscattertable.h:70
namespace f4m_1414781d0 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_14016f0e0 {
    void* data;
};

struct RefCounted_14016f0e0 {
    volatile long refCount;
};

struct Result_14016f0e0 {
    BSFixedString_14016f0e0 str;
    RefCounted_14016f0e0* ref;
    void* unk10;
};

extern "C" Result_14016f0e0* BSTScatterTableEntry_ctor(Result_14016f0e0* self, void* param_rdx, const void* param_r8, RefCounted_14016f0e0** param_r9)
{
    BSFixedString_ctor_2(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted_14016f0e0* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_1414781d0

// @f4 0x141478330
// BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>::BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>   bsttuple.h:30
namespace f4m_141478340 {
void BSScript_Object_IncRef(void* object);

struct Record_141478340 {
    void* object;        // 00
    unsigned int value;  // 08
};

// src: reasoned; copies the object (with a reference, BSScript_Object_IncRef) and the value into the record. Name unknown.
Record_141478340* BSTTuple_ctor(Record_141478340* record, void* const* object, const unsigned int* value)
{
    record->object = *object;
    if (*object) {
        BSScript_Object_IncRef(*object);
    }
    record->value = *value;
    return record;
}
}   // namespace f4m_141478340

// @f4 0x141478370
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1a42f860b383b72827675c5211efbf43> >::CachedErrorMessageImpl<<lambda_1a42f860b383b72827675c5211efbf43> >   bsscripterrorlogger.h:159
namespace f4m_141478380 {
extern char DAT_142db5ca8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5ca8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141478380

// @f4 0x1414783b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_256019cf0fbe9a3e77970966aad7a9c6> >::CachedErrorMessageImpl<<lambda_256019cf0fbe9a3e77970966aad7a9c6> >   bsscripterrorlogger.h:159
namespace f4m_1414783c0 {
extern char DAT_142db5c78;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5c78;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1414783c0

// @f4 0x1414783f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cfe919020b023f99e9e99fd68034caf3> >::CachedErrorMessageImpl<<lambda_cfe919020b023f99e9e99fd68034caf3> >   bsscripterrorlogger.h:159
namespace f4m_141478400 {
extern char DAT_142db5c90;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5c90;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141478400

// @f4 0x1414784b0
// GameScript::Internal::StatsEventList::StatsEventList   bgsgamescripttrackedstatseventhandler.cpp:49
namespace f4m_1414784c0 {
// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);

// A BSTArray: its heap block and its count, each built by its own constructor.
struct Array_1414784c0
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array_1414784c0* Init()
	{
		BSTArrayHeapAllocator_ctor(&m_allocator);
		BSTArrayBase_ctor(&m_base);
		return this;
	}
};

// A 32-bit value followed by a BSTArray.
struct CountedArray_1414784c0
{
	int32_t         m_value;  // 00
	Array_1414784c0 m_array;  // 08

	CountedArray_1414784c0* Internal_StatsEventList_ctor();
};

// Constructor: the value cleared, then the empty array.
CountedArray_1414784c0* CountedArray_1414784c0::Internal_StatsEventList_ctor()
{
	m_value = 0;
	m_array.Init();
	return this;
}
}   // namespace f4m_1414784c0

// @f4 0x1414784f0
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,   bstarray.inl:155
namespace f4m_141478500 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_141478500

// @f4 0x1414785b0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<G
namespace f4m_1414785c0 {
// src: reasoned layout: a pointer member at +8 released first
struct Owner_1414785c0 {
    void* unk00;   // 00
    void* member;  // 08
};

void BSTSmartPointerIntrusiveRefCount_Release(void* member);
void BSFixedString_dtor(Owner_1414785c0* owner);

// src: reasoned; BSTSmartPointerIntrusiveRefCount_Release on the +8 member, then BSFixedString_dtor on the object. Name unknown.
void BSTScatterTableDefaultKVStorage_dtor(Owner_1414785c0* owner)
{
    BSTSmartPointerIntrusiveRefCount_Release(owner->member);
    BSFixedString_dtor(owner);
}
}   // namespace f4m_1414785c0

// @f4 0x1414785d0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSTSmart   bstscattertable.h:73
namespace f4m_1414785e0 {
extern "C" {
    void BSTSmartPointerIntrusiveRefCount_Release(void* param);
    void BSFixedString_dtor(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    void* unk_field_8;
    uint64_t unk_field_10;
};

void BSTScatterTableEntry_dtor(BSFixedStringTarget* self) {
    self->unk_field_10 = 0;
    
    void* arg_rcx = self->unk_field_8;
    BSTSmartPointerIntrusiveRefCount_Release(arg_rcx);

    BSFixedString_dtor(self);
}
}   // namespace f4m_1414785e0

// @f4 0x141478670
// BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>::~BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>
namespace f4m_141478680 {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412d0420_Struct
{
    void* unk00;
};

extern "C" void BSTTuple_dtor(FUN_1412d0420_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(ptr) != 0) {
        return;
    }
    BSScript_Object_dtor(ptr);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_141478680

// @f4 0x1414786d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1a42f860b383b72827675c5211efbf43> >::~CachedErrorMessageImpl<<lambda_1a42f860b383b72827675c5211efbf43> >
namespace f4m_1414786e0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1414786e0

// @f4 0x1414786f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_256019cf0fbe9a3e77970966aad7a9c6> >::~CachedErrorMessageImpl<<lambda_256019cf0fbe9a3e77970966aad7a9c6> >
namespace f4m_141478700 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141478700

// @f4 0x141478710
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cfe919020b023f99e9e99fd68034caf3> >::~CachedErrorMessageImpl<<lambda_cfe919020b023f99e9e99fd68034caf3> >
namespace f4m_141478720 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141478720

// @f4 0x141478760
// GameScript::Internal::StatsEventList::~StatsEventList
namespace f4m_141478770 {
void BSTArray_Clear(void* array, bool flag);
void BSTArrayBase_dtor(void* base);       // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(void* allocator);  // BSTArrayHeapAllocator's destructor

struct Array_141478770 {
    char allocator[0x10];  // 00
    char base[8];          // 10
};

struct Object_141478770 {
    void* unk00;            // 00
    Array_141478770 array;  // 08
};

// src: reasoned; clears the +8 array (BSTArray_Clear), then destroys its parts. Name unknown.
void Internal_StatsEventList_dtor(Object_141478770* object)
{
    Array_141478770* array = &object->array;
    BSTArray_Clear(array, true);
    BSTArrayBase_dtor(array->base);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_141478770

// @f4 0x1414787a0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1414787b0 {
uint64_t BSFixedString_op_assign();
uint64_t BSTSmartPointerIntrusiveRefCount_Release(uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

uint64_t BSTScatterTableEntry_op_assign(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_op_assign();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value211 == value251)) {
        if (!(value211 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value211)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value211;
        BSTSmartPointerIntrusiveRefCount_Release(value251);
    }
    const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value511;
    return arg1;
}
}   // namespace f4m_1414787b0

// @f4 0x1414787f0
// BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141478800 {
struct Counted_141478800 {
    volatile long refCount;  // 00
};

void BSTSmartPointerIntrusiveRefCount_Release(void* member);

struct Pointer_141478800 {
    Counted_141478800* object;  // 00
};

// src: reasoned; assigns the other pointer (taking a reference, releasing the old one through BSTSmartPointerIntrusiveRefCount_Release). Name unknown.
Pointer_141478800* BSTSmartPointer_op_assign(Pointer_141478800* pointer, const Pointer_141478800* other)
{
    Counted_141478800* incoming = other->object;
    Counted_141478800* old = pointer->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        pointer->object = incoming;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }
    return pointer;
}
}   // namespace f4m_141478800

// @f4 0x141478820
// BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141478830 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefObject* object);

RefPtr* BSTSmartPointer_op_assign_2(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        BSTSmartPointerIntrusiveRefCount_Release(previous);
    }
    return self;
}
}   // namespace f4m_141478830

// @f4 0x141478980
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141478990 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTSmartPointerIntrusiveRefCount_Release(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    BSTSmartPointerIntrusiveRefCount_Release(apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_141478990

// @f4 0x1414789f0
// BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>::`scalar deleting destructor'
namespace f4m_141478a00 {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1412e9d00 {
    void* ptr;
};

extern "C" Cls_1412e9d00* BSTTuple_scalar_deleting_destructor(Cls_1412e9d00* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141478a00

// @f4 0x141478aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1a42f860b383b72827675c5211efbf43> >::`scalar deleting destructor'
namespace f4m_141478ab0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1a42f860 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1a42f860* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_1a42f860* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1a42f860* CachedErrorMessageImpl_1a42f860::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141478ab0

// @f4 0x141478b10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_256019cf0fbe9a3e77970966aad7a9c6> >::`scalar deleting destructor'
namespace f4m_141478b20 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_256019cf {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_256019cf* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_256019cf* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_256019cf* CachedErrorMessageImpl_256019cf::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141478b20

// @f4 0x141478b80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cfe919020b023f99e9e99fd68034caf3> >::`scalar deleting destructor'
namespace f4m_141478b90 {
// Scalar deleting destructor of CachedErrorMessageImpl<lambda>.  // src: PDB 1.10.155
// Layout of the cached error message object.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;      // +0x00
    const char* Message;      // +0x08
    void* sCachedValue;       // +0x10 - BSFixedString is one pointer wide
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void BSFixedString_dtor(void* self);                        // BSFixedString destructor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);          // ICachedErrorMessage destructor  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);     // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* buffer, void* p, bool free);  // MemoryManager::Deallocate  // src: PDB 1.10.155
}

CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(CachedErrorMessage* self, int flags)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141478b90

// @f4 0x141478bf0
// std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141478c00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141478c00

// @f4 0x141478c40
// GameScript::Internal::StatsEventList::`scalar deleting destructor'
namespace f4m_141478c50 {
extern "C" void BSTArray_Clear(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* Internal_StatsEventList_scalar_deleting_destructor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTArray_Clear(p + 8, 1);
    BSTArrayBase_dtor(p + 0x18);
    BSTArrayHeapAllocator_dtor(p + 8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141478c50

// @f4 0x141478cc0
// GameScript::TrackedStatsEventHandler::`scalar deleting destructor'
namespace f4m_141478cd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d2a260[];
extern unsigned char DAT_142db5ba8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145add3c8;
void* BSTScatterTableBase_KillTable(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_2();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_TrackedStatsEventHandler_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142db5ba8;
    BSTScatterTableBase_KillTable(&apArg1->m28, BSTScatterTableKernel_NoOpFunctor_2, 1);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = DAT_142d2a260;
    DAT_145add3c8 = 0;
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
}   // namespace f4m_141478cd0

// @f4 0x141478d70
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141478d80 {
// src: reasoned name (BSTArray<T, BSTArrayHeapAllocator>::push_back(T&&) shape): appends a 16-byte entry by moving
// it out of the source (its owning pointer is cleared; the 32-bit value is copied).

struct OwnedObject141478d80;

// An owning pointer that moves (the source is cleared).
struct OwnedPtr141478d80
{
    OwnedPtr141478d80(OwnedPtr141478d80&& rhs) : ptr(rhs.ptr) { rhs.ptr = 0; }

    OwnedObject141478d80* ptr;
};

struct Entry141478d80
{
    Entry141478d80(Entry141478d80&& rhs)
        : object(static_cast<OwnedPtr141478d80&&>(rhs.object)), value(rhs.value) {}

    OwnedPtr141478d80 object;   // 00
    uint32_t value;             // 08
};

class EntryArray141478d80 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t push_back(Entry141478d80&& entry);
};

uint32_t EntryArray141478d80::push_back(Entry141478d80&& entry)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry141478d80));
    ::new ((void*)&((Entry141478d80*)data)[index]) Entry141478d80(static_cast<Entry141478d80&&>(entry));
    return index;
}
}   // namespace f4m_141478d80

// @f4 0x141478de0
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141478df0 {
struct BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountInt;  // BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>

// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>, BSTArrayHeapAllocator>
struct BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountIntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>) */);
}
}   // namespace f4m_141478df0

// @f4 0x141478e20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141478e30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct EntryAllocator
{
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

void* EntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    const size_t entrySize = 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, count * entrySize, 0, false);
}
}   // namespace f4m_141478e30

// @f4 0x141478ef0
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141478f00 {
struct Entry {
    void* ptr;
    uint64_t unk08;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_Clear(bool freeMem);
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);

static inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(ptr, false);
}

void EntryArray::BSTArray_Clear(bool freeMem)
{
    Entry* e = (Entry*)data;
    if (e) {
        uint32_t count = size;
        if (count) {
            uint64_t n = count;
            do {
                void* p = e->ptr;
                if (p) {
                    if (BSScript_Object_DecRef(p) == 0) {
                        BSScript_Object_dtor(p);
                        FreeMemory(p);
                    }
                }
                ++e;
                --n;
            } while (n != 0);
        }
        if (freeMem) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141478f00

// @f4 0x141478fe0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:209
namespace f4m_141478ff0 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_2(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_141478ff0

// @f4 0x141479030
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141479040 {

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
}   // namespace f4m_141479040

// @f4 0x141479070
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:211
namespace f4m_141479080 {
extern "C" {
    void BSTSmartPointerIntrusiveRefCount_Release(void* param);
    void BSFixedString_dtor(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    void* unk_field_8;
    uint64_t unk_field_10;
};

void BSTScatterTableKernel_DestructEntry(BSFixedStringTarget* self) {
    self->unk_field_10 = 0;
    
    void* arg_rcx = self->unk_field_8;
    BSTSmartPointerIntrusiveRefCount_Release(arg_rcx);

    BSFixedString_dtor(self);
}
}   // namespace f4m_141479080

// @f4 0x1414790a0
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1414790b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
int BSScript_Object_DecRef(void* block);
void BSScript_Object_dtor(void* block);

struct Entry_1414790b0 {
    void* block;
    void* extra;
};

struct Table_1414790b0 {
    Entry_1414790b0* entries;
};

void BSTArray_DestructItems(Table_1414790b0* table, uint32_t start, uint32_t count)
{
    Entry_1414790b0* e = table->entries + start;
    for (uint32_t i = 0; i < count; ++i, ++e) {
            void* block = e->block;
            if (block && !BSScript_Object_DecRef(block)) {
                BSScript_Object_dtor(block);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
            }
    }
}
}   // namespace f4m_1414790b0

// @f4 0x141479190
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<GameScript::In   bsthashmap.h:211
namespace f4m_1414791a0 {
struct FixedString
{
    const char* entry;
};

struct RegistryEntry;
struct RegisteredValue;

struct ValueHandle
{
    RegisteredValue* value;
};

struct RegistryMap
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    RegistryEntry* endOfChain;
    void* allocator;
    RegistryEntry* entries;
};

struct Registry
{
    const void* dispatch;
    RegistryMap map;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt(RegistryMap* map, RegistryEntry* entries, uint32_t hash,
                   const FixedString& key, ValueHandle& result);

bool BSTHashMapBase_GetAt(Registry* registry, const FixedString& key, ValueHandle& result)
{
    RegistryMap& map = registry->map;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.entry, 0);
    return BSTScatterTableKernel_GetAt(&map, map.entries, hash, key, result);
}
}   // namespace f4m_1414791a0

// @f4 0x1414791f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:301
namespace f4m_141479200 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141479200

// @f4 0x141479250
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1133
namespace f4m_141479260 {
// BSTScatterTableBase_GetAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141479260
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value);
};

void Table_141479260::BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value)
{
	Table_141479260* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141479260

// @f4 0x1414792b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1a42f860b383b72827675c5211efbf43> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1414792c0 {
struct BSFixedString_1414792c0 {
    const char* data;
    bool operator==(const BSFixedString_1414792c0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1414792c0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142db5c58[];
    void QEmptyString_2_destroy_empty();
    int atexit(void (*fn)());
    BSFixedString_1414792c0* BSFixedString_ctor_3(BSFixedString_1414792c0* self, const char* s);
    void BSStringT_SPrintF_2(void* buf, const char* fmt, const char* arg);
    BSFixedString_1414792c0* BSFixedString_op_shift_left(BSFixedString_1414792c0* self, const char* s);
    BSFixedString_1414792c0* BSFixedString_op_assign(BSFixedString_1414792c0* self, const BSFixedString_1414792c0& rhs);
}

struct BSStringT_1414792c0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_1414792c0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_1414792c0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_1414792c0 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x1414792c0
    void GetErrorMsg(BSFixedString_1414792c0* arMessage) const;
};

void CachedErrorMessageImpl_1414792c0::GetErrorMsg(BSFixedString_1414792c0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_1414792c0 b;
            BSStringT_SPrintF_2(&b, DAT_142db5c58, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_1414792c0*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_1414792c0

// @f4 0x141479380
// BSScript::Internal::CachedErrorMessageImpl<<lambda_256019cf0fbe9a3e77970966aad7a9c6> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141479390 {
// src: RTTI CachedErrorMessageImpl@Internal@BSScript, virtual function slot 1.

extern "C" int DAT_1458d4178;
extern "C" BSFixedString DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" char QEmptyString_2_destroy_empty_2[];
extern "C" const char DAT_142db5bd0[];

extern "C" void BSFixedString_ctor_3(BSFixedString* self, const char* text);
extern "C" void BSFixedString_op_shift_left(BSFixedString* self, const char* text);
extern "C" void BSStringT_SPrintF_2(void* message, const char* format, void* value);
extern "C" void atexit_f(void* cleanup);
extern "C" void BSFixedString_op_assign(void* out, BSFixedString* message);

struct FormattedMessage {
    char buffer[0x400];
    const char* text;
    unsigned short length;
    unsigned short capacity;
};

class CachedErrorMessage {
    void* unk00;
    void*** unk08;
    BSFixedString cachedMessage;

public:
    void GetCachedMessage(void* out);  // src: RTTI CachedErrorMessageImpl@Internal@BSScript, virtual slot 1
};

void CachedErrorMessage::GetCachedMessage(void* out) {
    int guard = DAT_1458d4178;
    const char* defaultText = DAT_142c4bb83;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        BSFixedString_ctor_3(&DAT_1458d4170, defaultText);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (this->cachedMessage.pData == DAT_1458d4170.pData) {
        FormattedMessage message;
        message.text = nullptr;
        message.length = 0;
        message.capacity = 0;
        BSStringT_SPrintF_2(&message, DAT_142db5bd0, **this->unk08);
        const char* formatted = message.text;
        BSFixedString_op_shift_left(&this->cachedMessage, formatted ? formatted : defaultText);
    }
    BSFixedString_op_assign(out, &this->cachedMessage);
}
}   // namespace f4m_141479390

// @f4 0x141479450
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cfe919020b023f99e9e99fd68034caf3> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141479460 {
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

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_cfe91902_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_cfe91902_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141479460

// @f4 0x1414794e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:236
namespace f4m_1414794f0 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1414794f0

// @f4 0x1414795d0
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1414795e0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10_1414795e0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_1414795e0

// @f4 0x141479600
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:148
namespace f4m_141479610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141479610

// @f4 0x141479690
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:916
namespace f4m_1414796a0 {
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
void BSTScatterTableBase_Rehash(ScatterTable* table)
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
}   // namespace f4m_1414796a0

// @f4 0x1414797a0
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::StatsEventList>::Release   bstsmartpointer.h:428
namespace f4m_1414797b0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct SharedList;
void BSTArray_Clear(BSTArrayHeapAllocator* array, bool freeMemory);

struct SharedList {
    volatile long refCount;
    uint32_t unk04;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Drops a reference to the shared list, destroying and freeing it on the last one.
void BSTSmartPointerIntrusiveRefCount_Release(SharedList* list) {
    if (list && _InterlockedDecrement(&list->refCount) == 0) {
        BSTArray_Clear(&list->allocator, true);
        BSTArrayBase_dtor(&list->base);
        BSTArrayHeapAllocator_dtor(&list->allocator);
        GetMemoryManager().Deallocate(list, false);
    }
}
}   // namespace f4m_1414797b0

// @f4 0x141479810
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141479820 {
struct Entry { void* ptr; void* value; };
struct Array { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void*, void*);
int BSScript_Object_DecRef(void*);
void BSScript_Object_dtor(void*);
void BSTArray_DestructItems(Array*, uint32_t, uint32_t);
void BSTArray_Remove(Array* array, uint32_t start, uint32_t count)
{
    if (count == array->base.size) {
        Entry* items = static_cast<Entry*>(array->allocator.data);
        if (items) {
            if (array->base.size) {
                uint64_t remaining = array->base.size;
                do {
                void* item = items->ptr;
                if (item && BSScript_Object_DecRef(item) == 0) {
                    BSScript_Object_dtor(item);
                    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(item, false);
                }
                ++items;
                } while (--remaining);
            }
            array->base.size = 0;
        }
    } else {
        BSTArray_DestructItems(array, start, count);
        array->base.MoveItems(array->allocator.data, start, start + count, array->base.size - start - count, sizeof(Entry));
        array->base.size -= count;
    }
}
}   // namespace f4m_141479820

// @f4 0x1414798f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<GameScript::In   bsthashmap.h:238
namespace f4m_141479900 {
struct UnkTable_141479900
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141479900
{
    uint64_t unk00;
    UnkTable_141479900 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_141479900* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_141479900* owner, uint64_t* key)
{
    UnkTable_141479900* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141479900

// @f4 0x141479940
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:691
namespace f4m_141479950 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_141479950

// @f4 0x141479960
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_141479970 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_Remove(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141479970

// @f4 0x1414799d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1442
namespace f4m_1414799e0 {
// src: PC_PDB_2019 0x1414799e0
// BSTScatterTableBase<...>::RemoveAtImpl - erase the entry an iterator points at,
// then move the iterator forward over following empty slots.

struct Entry
{
    void* key;      // 0x00  BSFixedString data pointer
    void* value;    // 0x08  intrusive smart pointer target
    Entry* next;    // 0x10  next entry in the hash chain, null when the slot is empty
};

struct Iterator
{
    Entry* first;   // 0x00  entry the iterator points at
    Entry* second;  // 0x08  one past the end of the table
};

// A cursor over the slot array that knows whether the slot it sits on is empty.
struct Cursor
{
    Entry* cur;
    Entry* end;

    bool AtEmpty() const { return cur < end && cur->next == 0; }
};

struct Table
{
    unsigned int unk00;     // 0x00
    unsigned int capacity;  // 0x04  slot count, a power of two
    unsigned int freeCount; // 0x08
    unsigned int unk0c;     // 0x0c
    Entry* chainEnd;        // 0x10  value a hash chain's last entry points at
    unsigned __int64 unk18; // 0x18
    Entry* table;           // 0x20  slot array

    Iterator BSTScatterTableBase_RemoveAtImpl(const Iterator& where);
};

void BSTScatterTableEntry_op_assign(Entry* dst, const Entry* src);
void BSTSmartPointerIntrusiveRefCount_Release(void* value);
void BSCRC32_GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int length);
void BSFixedString_dtor(void* key);

Iterator Table::BSTScatterTableBase_RemoveAtImpl(const Iterator& where)
{
    Entry* entry = where.first;
    if (entry)
    {
        Entry* next = entry->next;
        if (next)
        {
            Entry* removed;
            if (next == chainEnd)
            {
                unsigned int crc;
                BSCRC32_GenerateCRC(crc, (unsigned __int64)entry->key, 0);
                Entry* slot = table + ((unsigned __int64)crc & (unsigned __int64)(capacity - 1));
                if (slot != entry)
                {
                    Entry* prev = slot;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = chainEnd;
                }
                removed = entry;
                entry += 1;
            }
            else
            {
                BSTScatterTableEntry_op_assign(entry, next);
                if (next < entry)
                    entry += 1;
                removed = next;
            }

            void* value = removed->value;
            removed->next = 0;
            BSTSmartPointerIntrusiveRefCount_Release(value);
            BSFixedString_dtor(removed);
            freeCount += 1;
        }

        Cursor cursor;
        cursor.cur = entry;
        cursor.end = where.second;
        while (cursor.AtEmpty())
            cursor.cur += 1;
        entry = cursor.cur;
    }

    Iterator result;
    result.first = entry;
    result.second = where.second;
    return result;
}
}   // namespace f4m_1414799e0

// @f4 0x141479ad0
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141479ae0 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_RemoveFast_2(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141479ae0

// @f4 0x141479b40
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141479b50 {
// Stand-in for the array owner (Q5 flagged until include/ has the class).
class Array141479b50 {
public:
    void* items;         // +0x00
    uint64_t unk08;      // +0x08
    BSTArrayBase base;   // +0x10

    void BSTArray_RemoveFast_2(int a2, int a3);
};

extern void BSTArray_DestructItems(Array141479b50*, int, int);

void Array141479b50::BSTArray_RemoveFast_2(int a2, int a3)
{
    uint32_t t = base.size;
    uint32_t n = (uint32_t)a3;
    t = t - (uint32_t)a2 - (uint32_t)a3;
    if (t < (uint32_t)a3) {
        n = t;
    }
    BSTArray_DestructItems(this, a2, a3);
    base.MoveItems(items, a2, base.size - n, n, 0x10);
    base.size -= a3;
}
}   // namespace f4m_141479b50

// @f4 0x141479bc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1159
namespace f4m_141479bd0 {
struct HashMap_141479bd0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_141479bd0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_141479bd0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141479bd0

// @f4 0x141479c20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1030
namespace f4m_141479c30 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

__forceinline void* AllocateBuckets(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct Bucket
{
    uint64_t key;
    uint64_t value;
    Bucket* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    Bucket* sentinel;
    void* allocator;
    Bucket* buckets;
};

void BSTScatterTableBase_ReserveImpl(HashTable* table, uint32_t requested)
{
    if (requested && !table->buckets && !table->capacity)
    {
        uint32_t capacity = 1;
        uint32_t doublings = 31;
        while (capacity < requested && doublings--)
            capacity *= 2;

        Bucket* buckets = static_cast<Bucket*>(AllocateBuckets(capacity * sizeof(Bucket)));
        table->buckets = buckets;
        if (buckets)
        {
            table->capacity = capacity;
            table->available = capacity;
            table->freeHint = capacity;
            for (Bucket* bucket = buckets; capacity; ++bucket, --capacity)
                bucket->next = 0;
        }
    }
}
}   // namespace f4m_141479c30

// @f4 0x141479d10
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_141479d20 {
struct Counted_141479d20 {
    volatile long refCount;  // 00
};

void BSFixedString_op_assign(void* target, void* source);
void BSTSmartPointerIntrusiveRefCount_Release(void* member);

struct Object_141479d20 {
    void* unk00;                  // 00
    Counted_141479d20* object;    // 08
};

// src: reasoned; copies the base part (BSFixedString_op_assign), then the +8 reference. Name unknown.
void BSTScatterTableDefaultKVStorage_Set(Object_141479d20* target, Object_141479d20* source)
{
    BSFixedString_op_assign(target, source);
    Counted_141479d20* incoming = source->object;
    Counted_141479d20* old = target->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        target->object = incoming;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }
}
}   // namespace f4m_141479d20

// @f4 0x141479d50
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_141479d60 {
struct Counted_141479d60 {
    volatile long refCount;  // 00
};

void BSFixedString_op_assign(void* target, void* source);
void BSTSmartPointerIntrusiveRefCount_Release(void* member);

struct Object_141479d60 {
    void* unk00;                  // 00
    Counted_141479d60* object;    // 08
};

// src: reasoned; copies the base part (BSFixedString_op_assign), then takes the third argument reference into +8. Name unknown.
void BSTScatterTableDefaultKVStorage_Set_2(Object_141479d60* target, void* source, Counted_141479d60* const* reference)
{
    BSFixedString_op_assign(target, source);
    Counted_141479d60* incoming = *reference;
    Counted_141479d60* old = target->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        target->object = incoming;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }
}
}   // namespace f4m_141479d60

// @f4 0x141479da0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:370
namespace f4m_141479db0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141479db0

// @f4 0x141479ef0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1077
namespace f4m_141479f00 {
struct HashMap_141479f00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141479f00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141479f00* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141479f00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141479f00

// @f4 0x141479ff0
// std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147a000 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5cc8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1591a3a9b6a71b0468163ee32c1d0231>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_1591a3a9_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5cc8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14147a000

// @f4 0x14147a080
// std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147a090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_1591a3a9...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda1591a3a9FuncImpl
{
    virtual Lambda1591a3a9FuncImpl* _Copy(void* where) = 0;
    virtual Lambda1591a3a9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda1591a3a9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda1591a3a9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14147a090

// @f4 0x14147a0e0
// std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147a0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_55dfc733_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_55dfc733_op_call(&apArg1->m8);
}
}   // namespace f4m_14147a0f0

// @f4 0x14147a0f0
// std::_Callable_base<<lambda_55dfc733424c3e25018523a493f39eec>,0>::_Get   xrefwrap:326
namespace f4m_14147a100 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_14147a100

// @f4 0x14147a100
// std::_Callable_base<<lambda_55dfc733424c3e25018523a493f39eec>,0>::_Get   xrefwrap:321
namespace f4m_14147a110 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_14147a110

// @f4 0x14147a110
// std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147a120 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14147a120

// @f4 0x14147a120
// std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147a130 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5cc8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1591a3a9b6a71b0468163ee32c1d0231>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_1591a3a9_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5cc8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14147a130

// @f4 0x14147a1b0
// std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14147a1c0 {
// src: reasoned name

extern unsigned char DAT_143826570[];

void* std_Func_impl_Target_type()
{
    return DAT_143826570;
}
}   // namespace f4m_14147a1c0

// @f4 0x14147a1c0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14147a1d0 {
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
}   // namespace f4m_14147a1d0

// @f4 0x14147a250
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_55dfc733424c3e25018523a493f39eec>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14147a260 {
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
}   // namespace f4m_14147a260

// @f4 0x142aded60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aded70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aded70

// @f4 0x142aded70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aded80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aded80

// @f4 0x142aded80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aded90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aded90

// @f4 0x142aded90
// `anonymous namespace'::`dynamic initializer for 'OnTrackedStatsEventC''   bgsgamescripttrackedstatseventhandler.cpp:19
namespace f4m_142adeda0 {
class BSFixedString;
extern BSFixedString OnTrackedStatsEventC_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void destroy_OnTrackedStatsEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTrackedStatsEvent" event literal.
void InitializeOnTrackedStatsEventFixedString()
{
    BSFixedString_ctor_3(&OnTrackedStatsEventC_f, "OnTrackedStatsEvent");
    atexit_f(destroy_OnTrackedStatsEventC);
}
}   // namespace f4m_142adeda0

// @f4 0x142adedc0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142adedd0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142adedd0

// @f4 0x142adede0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142adedf0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_3(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142adedf0

// @f4 0x142adee10
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142adee20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_3(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142adee20

// @f4 0x142adee40
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142adee50 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_3(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142adee50

// @f4 0x142adee70
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142adee80 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_3(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142adee80

// @f4 0x142adeea0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142adeeb0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_3(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142adeeb0

// @f4 0x142adeed0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142adeee0 {
class BSFixedString;

extern BSFixedString sUserFlagConditional_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void ScriptShared_destroy_sUserFlagConditional();
extern int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_3(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142adeee0

// @f4 0x142adef00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142adef10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adf6b4;
extern float DAT_145adf6b8;

// src: reasoned name (static initializer: fills a three-component global from a scalar constant)
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145adf6b4 = fBS2HkScaleSC_f;
    DAT_145adf6b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142adef10

// @f4 0x142adef30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142adef40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adf6a4;
extern float DAT_145adf6a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adf6a4 = fHk2BSScaleSC;
	DAT_145adf6a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142adef40

// @f4 0x142bfbb50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bfbb60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfbb60

// @f4 0x142bfbb60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfbb70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bfbb70

// @f4 0x142bfbb70
// `anonymous namespace'::`dynamic atexit destructor for 'OnTrackedStatsEventC''
namespace f4m_142bfbb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnTrackedStatsEventC_f;
void BSFixedString_dtor(void *object);

void destroy_OnTrackedStatsEventC() { BSFixedString_dtor(&OnTrackedStatsEventC_f); }
}   // namespace f4m_142bfbb80

// @f4 0x142bfbb80
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfbb90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfbb90

// @f4 0x142bfbb90
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfbba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfbba0

// @f4 0x142bfbba0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfbbb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfbbb0

// @f4 0x142bfbbb0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfbbc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfbbc0

// @f4 0x142bfbbc0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfbbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfbbd0

// @f4 0x142bfbbd0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bfbbe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bfbbe0
