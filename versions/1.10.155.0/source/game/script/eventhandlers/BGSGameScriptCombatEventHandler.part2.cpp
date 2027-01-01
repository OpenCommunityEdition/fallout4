#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <functional>

// @f4 0x1412ea6d0
// GameScript::CombatEventHandler::DropAllRunningData   bgsgamescriptcombateventhandler.cpp:1500
namespace f4m_1412ea6e0 {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

extern "C" {
    void __fastcall BSTScatterTableBase_KillTable(void* tbl, void* fn, bool bFree);
    void __fastcall BSTScatterTableBase_KillTable_2(void* tbl, void* fn, bool bFree);
    void __fastcall BSTScatterTableBase_KillTable_3(void* tbl, void* fn, bool bFree);
    void __fastcall BSTScatterTableKernel_NoOpFunctor(uint64_t* k, void* v);
    void __fastcall BSTScatterTableKernel_NoOpFunctor_2(uint64_t* k, void* v);
    void __fastcall BSTScatterTableKernel_NoOpFunctor_3(uint64_t* k, void* v);
}

struct CombatEventHandler_1412ea6e0 {
    uint8_t unk0[0x28];
    BSSpinLock m_28;
    uint8_t unk1[8];
    uint8_t m_38[0x28];
    BSSpinLock m_60;
    uint8_t unk2[8];
    uint8_t m_70[0x28];
    BSSpinLock m_98;
    uint8_t unk3[8];
    uint8_t m_a8[0x28];

    void DropAllRunningData();
};

// src: PC_PDB_2019 0x1412ea6e0
void CombatEventHandler_1412ea6e0::DropAllRunningData() {
    TLSAutoTag tag(0x12);
    {
        BSAutoLock<BSSpinLock> guard(m_28);
        BSTScatterTableBase_KillTable(m_38, BSTScatterTableKernel_NoOpFunctor, false);
    }
    {
        BSAutoLock<BSSpinLock> guard(m_60);
        BSTScatterTableBase_KillTable_2(m_70, BSTScatterTableKernel_NoOpFunctor_2, false);
    }
    {
        BSAutoLock<BSSpinLock> guard(m_98);
        BSTScatterTableBase_KillTable_3(m_a8, BSTScatterTableKernel_NoOpFunctor_3, false);
    }
}
}   // namespace f4m_1412ea6e0

// @f4 0x1412ea810
// GameScript::CombatEventHandler::SaveGame   bgsgamescriptcombateventhandler.cpp:1522
namespace f4m_1412ea820 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

class Unknown1412ea820Arg;

// The pair of arguments handed on to each handler.
struct Unknown1412ea820Pair {
    void* first;
    void* second;
};

// A handler list guarded by the spin lock in front of it.
class Unknown1412fba20 {
public:
    bool GameScript_SaveMap(uint64_t* scratch, Unknown1412ea820Pair* pair, Unknown1412ea820Arg* arg, void* first, void* second);
    bool GameScript_SaveMap_2(uint64_t* scratch, Unknown1412ea820Pair* pair, Unknown1412ea820Arg* arg, void* first, void* second);
    bool GameScript_SaveMap_3(uint64_t* scratch, Unknown1412ea820Pair* pair, Unknown1412ea820Arg* arg, void* first, void* second);

    uint64_t unk00;
};

struct ContextScope_1412ea820 {
    ContextScope_1412ea820(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope_1412ea820() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker_1412ea820 {
    Locker_1412ea820(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker_1412ea820()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

class Unknown1412ea820 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSSpinLock lock28;
    Unknown1412fba20 list30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    BSSpinLock lock60;
    Unknown1412fba20 list68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    BSSpinLock lock98;
    Unknown1412fba20 listA0;

    bool GameScript_CombatEventHandler_SaveGame(Unknown1412ea820Arg* arg, void* first, void* second);
};

// Runs the three handler lists in turn, each under its own lock, and stops at the first one that declines.
bool Unknown1412ea820::GameScript_CombatEventHandler_SaveGame(Unknown1412ea820Arg* arg, void* first, void* second)
{
    ContextScope_1412ea820 context(0x12);
    Unknown1412ea820Pair pair;
    pair.first = first;
    pair.second = second;
    uint64_t scratch;
    bool result;
    {
        Locker_1412ea820 locker(&lock28);
        result = list30.GameScript_SaveMap(&scratch, &pair, arg, first, second);
    }
    if (result) {
        {
            Locker_1412ea820 locker(&lock60);
            result = list68.GameScript_SaveMap_2(&scratch, &pair, arg, first, second);
        }
        if (result) {
            Locker_1412ea820 locker(&lock98);
            result = listA0.GameScript_SaveMap_3(&scratch, &pair, arg, first, second);
        }
    }
    return result;
}
}   // namespace f4m_1412ea820

// @f4 0x1412ea9a0
// GameScript::CombatEventHandler::LoadGame   bgsgamescriptcombateventhandler.cpp:1560
namespace f4m_1412ea9b0 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS) { etMemContextS = tag; }
    ~MemTagGuard() { etMemContextS = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Pair_1412ea9b0 {
    void* a3;
    void* a4;
};

struct Obj_1412ea9b0 {
    uint8_t unk00[0x28];
    BSSpinLock lock_28;
    uint8_t sub_30[0x30];
    BSSpinLock lock_60;
    uint8_t sub_68[0x30];
    BSSpinLock lock_98;
    uint8_t sub_a0[0x30];

    bool TargetFunc(void* a2, void* a3, void* a4, uint16_t a5, void* a6);
};

extern "C" bool GameScript_LoadMap(void* sub, Pair_1412ea9b0* p, void* a2, void* a3, void* a4, void* a6);
extern "C" bool GameScript_LoadMap_2(void* sub, Pair_1412ea9b0* p, void* a2, void* a3, void* a4, void* a6);
extern "C" bool GameScript_LoadMap_3(void* sub, Pair_1412ea9b0* p, void* a2, void* a3, void* a4, void* a6);

bool Obj_1412ea9b0::TargetFunc(void* a2, void* a3, void* a4, uint16_t a5, void* a6) {
    MemTagGuard tag(0x12);
    Pair_1412ea9b0 p;
    p.a3 = a3;
    p.a4 = a4;
    bool ok;
    {
        LockGuard g1(&lock_28);
        ok = GameScript_LoadMap(sub_30, &p, a2, a3, a4, a6);
    }
    if (ok) {
        LockGuard g2(&lock_60);
        ok = GameScript_LoadMap_2(sub_68, &p, a2, a3, a4, a6);
    }
    if (ok && a5 >= 4) {
        LockGuard g3(&lock_98);
        ok = GameScript_LoadMap_3(sub_a0, &p, a2, a3, a4, a6);
    }
    return ok;
}
}   // namespace f4m_1412ea9b0

// @f4 0x1412eab40
// GameScript::CombatEventHandler::RegisterForHitEvent   bgsgamescriptcombateventhandler.cpp:1599
namespace f4m_1412eab50 {
// Thread-local state value; saved, set for the duration of the call, then restored.
extern __declspec(thread) int etMemContextS;

// Scoped lock over a BSSpinLock pointer.  src: modding community (BSAutoLock)
struct BSAutoLock_1412eab50
{
    BSSpinLock* lock;

    explicit BSAutoLock_1412eab50(BSSpinLock* target) : lock(target) { lock->Lock(); }
    ~BSAutoLock_1412eab50()
    {
        if (lock)
            lock->Unlock();
    }
};

// The key and the addresses of the remaining arguments, forwarded together.
// Saves the thread-local state, sets it, and restores it on scope exit.
struct StateScope_1412eab50
{
    int saved;
    explicit StateScope_1412eab50(int state) : saved(etMemContextS) { etMemContextS = state; }
    ~StateScope_1412eab50() { etMemContextS = saved; }
};

struct Arguments_1412eab50
{
    void** key;
    void** arg4;
    void** arg5;
    void** arg6;
    void** arg7;
    void** arg8;
    void** arg9;
    void** arg10;
    void** arg11;
};

struct Map_1412eab50;
void GameScript_AddToMapAndCall(Map_1412eab50* map, void** arg3, Arguments_1412eab50* arguments);

struct Owner_1412eab50
{
    char pad00[0x28];
    BSSpinLock lock;             // 0x28
    char map[8];                 // 0x30

    void GameScript_CombatEventHandler_RegisterForHitEvent(void** key, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7, void* arg8, void* arg9, void* arg10, void* arg11);
};

// Under the lock (and with the thread-local state set to 0x12), forwards a non-null key and the arguments to the map.
void Owner_1412eab50::GameScript_CombatEventHandler_RegisterForHitEvent(void** key, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7, void* arg8, void* arg9, void* arg10, void* arg11)
{
    if (*key)
    {
        StateScope_1412eab50 state(0x12);
        BSAutoLock_1412eab50 guard(&lock);
        Arguments_1412eab50 arguments = { key, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11 };
        GameScript_AddToMapAndCall((Map_1412eab50*)map, &arg3, &arguments);
    }
}
}   // namespace f4m_1412eab50

// @f4 0x1412eac70
// GameScript::CombatEventHandler::UnregisterForHitEvent   bgsgamescriptcombateventhandler.cpp:1625
namespace f4m_1412eac80 {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

struct HitFilter {
    uint64_t* ptrs[9];
};

extern "C" {
    void __fastcall GameScript_GetFromMapCallAndClear(void* map, uint64_t* out, HitFilter* filter);
}

struct CombatEventHandler_1412eac80 {
    uint8_t unk0[0x28];
    BSSpinLock m_28;
    uint8_t m_30[0x30];

    void UnregisterForHitEvent(
        uint64_t* pHandle, uint64_t a3, uint64_t a4,
        uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
        uint64_t a9, uint64_t a10, uint64_t a11);
};

// src: PC_PDB_2019 0x1412eac80
void CombatEventHandler_1412eac80::UnregisterForHitEvent(
    uint64_t* pHandle, uint64_t a3, uint64_t a4,
    uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
    uint64_t a9, uint64_t a10, uint64_t a11) {
    if (*pHandle == 0) {
        return;
    }
    TLSAutoTag tag(0x12);
    BSAutoLock<BSSpinLock> guard(m_28);
    HitFilter filter;
    filter.ptrs[0] = pHandle;
    filter.ptrs[1] = &a4;
    filter.ptrs[2] = &a5;
    filter.ptrs[3] = &a6;
    filter.ptrs[4] = &a7;
    filter.ptrs[5] = &a8;
    filter.ptrs[6] = &a9;
    filter.ptrs[7] = &a10;
    filter.ptrs[8] = &a11;
    GameScript_GetFromMapCallAndClear(m_30, &a3, &filter);
}
}   // namespace f4m_1412eac80

// @f4 0x1412eada0
// GameScript::CombatEventHandler::UnregisterForAllHitEvents   bgsgamescriptcombateventhandler.cpp:1641
namespace f4m_1412eadb0 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412eadb0 {
    explicit MemoryContextScope_1412eadb0(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412eadb0() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_1412eadb0;

class Source_1412eadb0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void* GetHandleSource();   // +0x198
};

// GameScript::(anonymous namespace)::UnregisterForAllEvents<GameScript::Internal::HitRegistrationList>
void GameScript_UnregisterForAllEvents(const ObjectPtr_1412eadb0& a_object, uint64_t a_target, void* a_source, void* a_list);

namespace GameScript {
class CombatEventHandler {
public:
    void UnregisterForAllHitEvents(const ObjectPtr_1412eadb0& apObject, uint64_t ahTarget);


    uint8_t unk00[0x20];
    Source_1412eadb0* source;   // +0x20
    BSSpinLock lock;            // +0x28
    uint8_t hitRegistrations[8];   // +0x30
};
}

// src: PC_PDB_2019 0x1412eadb0
// When the object is set: removes all its hit registrations for the target, under the lock, with memory context 0x12.
void GameScript::CombatEventHandler::UnregisterForAllHitEvents(const ObjectPtr_1412eadb0& apObject, uint64_t ahTarget)
{
    if (apObject.ptr) {
        MemoryContextScope_1412eadb0 context(0x12);
        BSAutoLock<BSSpinLock> guard(lock);
        GameScript_UnregisterForAllEvents(apObject, ahTarget, source->GetHandleSource(), hitRegistrations);
    }
}
}   // namespace f4m_1412eadb0

// @f4 0x1412eb060
// GameScript::CombatEventHandler::RegisterForMagicEffectApplyEvent   bgsgamescriptcombateventhandler.cpp:1735
namespace f4m_1412eb070 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> struct BSTSmartPointer
{
    T* pPtr;
    operator bool() const { return pPtr != 0; }
};
class TESForm;

namespace GameScript
{
    // The arguments of one magic-effect-apply registration, handed by reference to the map update.
    struct MagicEffectApplyRegistration
    {
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
        unsigned __int64& ahCasterFilter;
        const TESForm*& apEffectFilter;
        bool& abMatchFilter;
    };

    // Adds the registration to the list kept for the target (creating it when needed).
    void GameScript_AddToMapAndCall_2(void* events, const unsigned __int64& ahTarget, const MagicEffectApplyRegistration& registration) throw();

    class CombatEventHandler
    {
    public:
        void RegisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject,
            unsigned __int64 ahTarget, unsigned __int64 ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter);

        char pad00[0x60];
        BSSpinLock MagicEffectApplyLock;             // 0x60
        char MagicEffectApplyEvents[0x30];           // 0x68 BSTHashMap
    };

    // src: PC_PDB_2019 0x1412eb070
    void CombatEventHandler::RegisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject,
        unsigned __int64 ahTarget, unsigned __int64 ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter)
    {
        if (apObject)
        {
            MemoryContextScope scope(0x12);
            BSAutoLock<BSSpinLock> locker(MagicEffectApplyLock);
            MagicEffectApplyRegistration registration = { apObject, ahCasterFilter, apEffectFilter, abMatchFilter };
            GameScript_AddToMapAndCall_2(MagicEffectApplyEvents, ahTarget, registration);
        }
    }
}
}   // namespace f4m_1412eb070

// @f4 0x1412eb220
// GameScript::CombatEventHandler::UnregisterForAllMagicEffectApplyEvents   bgsgamescriptcombateventhandler.cpp:1771
namespace f4m_1412eb230 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1412eb230
{
    explicit ScopedMemoryContext_1412eb230(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1412eb230() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_1412eb230
{
    explicit BSAutoLock_1412eb230(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_1412eb230() throw()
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


class Source_1412eb230
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void* Get();              // 0x198
};

struct Table_1412eb230;
void GameScript_UnregisterForAllEvents_2(void** a, void* b, void* c, Table_1412eb230* table) throw();

class Owner_1412eb230
{
public:
    void GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(void** a, void* b);

    char pad00[0x20];
    Source_1412eb230* source;       // 0x20
    char pad28[0x60 - 0x28];
    BSSpinLock lock;                // 0x60
    char table[1];                  // 0x68
};

void Owner_1412eb230::GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(void** a, void* b)
{
    if (*a)
    {
        ScopedMemoryContext_1412eb230 memoryContext(0x12);
        BSAutoLock_1412eb230 guard(&lock);
        GameScript_UnregisterForAllEvents_2(a, b, source->Get(), (Table_1412eb230*)table);
    }
}
}   // namespace f4m_1412eb230

// @f4 0x1412eb620
// GameScript::CombatEventHandler::UnregisterForAllRadiationDamageEvents   bgsgamescriptcombateventhandler.cpp:1874
namespace f4m_1412eb630 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// Holds a spin lock until the scope ends.
struct Locker_1412eb630
{
    Locker_1412eb630(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, NULL); }
    ~Locker_1412eb630()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class FUN_1412eb630_Data
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02();
    virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void* GetValue() throw(); // 0x30
};

class FUN_1412eb630_Source
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual FUN_1412eb630_Data* GetData() throw(); // 0x198
};

struct FUN_1412eb630_Target
{
    void* object;
};

void GameScript_UnregisterForAllEvents_3(FUN_1412eb630_Target* target, void* value, FUN_1412eb630_Data* data, void* extra) throw();

// Reasoned: under the owner's lock and memory context 0x12, hands the source's data to the target.
struct FUN_1412eb630_Owner
{
    void GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(FUN_1412eb630_Target* target);

    uint8_t               unk00[0x20];
    FUN_1412eb630_Source* source; // 0x20
    uint8_t               unk28[0x70];
    BSSpinLock            lock;   // 0x98
    uint8_t               extra[8]; // 0xa0
};

void FUN_1412eb630_Owner::GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(FUN_1412eb630_Target* target)
{
    if (target->object)
    {
        MemoryContextScope context(0x12);
        Locker_1412eb630   locker(&lock);
        FUN_1412eb630_Data* data = source->GetData();
        GameScript_UnregisterForAllEvents_3(target, data->GetValue(), data, extra);
    }
}
}   // namespace f4m_1412eb630

// @f4 0x1412ebe90
// GameScript::CombatEventHandler::ForceReleaseObject   bgsgamescriptcombateventhandler.cpp:2040
namespace f4m_1412ebea0 {
struct Obj_1412ebea0 {
    uint64_t unk00[5];
    BSSpinLock lock_28;
    uint64_t unk30;
    uint64_t sub_38[5];
    BSSpinLock lock_60;
    uint64_t unk68;
    uint64_t sub_70[5];
    BSSpinLock lock_98;
    uint64_t unka0;
    uint64_t sub_a8;
};

extern void BSTScatterTableBase_ConditionalRemoveImpl(void* sub, void** pArg);
extern void BSTScatterTableBase_ConditionalRemoveImpl_2(void* sub, void** pArg);
extern void BSTScatterTableBase_ConditionalRemoveImpl_3(void* sub, void** pArg);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

void __fastcall GameScript_CombatEventHandler_ForceReleaseObject(Obj_1412ebea0* self, void* arg) {
    {
        LockGuard guard(&self->lock_28);
        void* a = arg;
        BSTScatterTableBase_ConditionalRemoveImpl(self->sub_38, &a);
    }
    {
        LockGuard guard(&self->lock_60);
        void* a = arg;
        BSTScatterTableBase_ConditionalRemoveImpl_2(self->sub_70, &a);
    }
    {
        LockGuard guard(&self->lock_98);
        void* a = arg;
        BSTScatterTableBase_ConditionalRemoveImpl_3(&self->sub_a8, &a);
    }
}
}   // namespace f4m_1412ebea0

// @f4 0x1412ebf90
// GameScript::CombatEventHandler::HandleChanged   bgsgamescriptcombateventhandler.cpp:2066
namespace f4m_1412ebfa0 {

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* ptr)
    {
        if (ptr) ptr->IncRef();
        return ptr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer, 8 bytes: the object)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther);

    operator bool() const { return pObject != 0; }

    T* pObject;
};

template <class T, template <class> class RefManager>
BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    T* pOld = pObject;
    if (pOld != arOther.pObject)
    {
        pObject = RefManager<T>::Acquire(arOther.pObject);
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage
{
};

struct BSTSetKeyValuePolicy
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    void Clear();

    Key key;                       // 0x00
    Value value;                   // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

template <class Key, class Storage>
struct BSTScatterTableEntry<Key, Key, Storage>
{
    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class EntryAllocator, unsigned int BucketCount>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
        bool operator()(const value_type&) const { return true; }
    };

    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, Functor& arFunctor);
    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, Functor& arFunctor);

    static unsigned int Hash(const key_type& akKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey, 0);
        return uiCRC;
    }

    entry_type* GetNewEntry();

    unsigned int uiUnk00;      // 0x00
    unsigned int uiSize;       // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiLastFree;   // 0x0C
    entry_type* pTerminator;   // 0x10
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, Functor& arFunctor)
{
    bool bRemoved = false;
    if (apEntries)
    {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (pEntry->pNext)
        {
            entry_type* pPrev = 0;
            while (pEntry->key != akKey)
            {
                pPrev = pEntry;
                pEntry = pEntry->pNext;
                if (pEntry == pTerminator)
                    return bRemoved;
            }
            if (arFunctor(pEntry->value))
            {
                bRemoved = true;
                entry_type* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrev)
                        pPrev->pNext = pTerminator;
                    pEntry->Clear();
                }
                else
                {
                    pEntry->Clear();
                    memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                    pNext->pNext = 0;
                }
                ++uiFree;
            }
        }
    }
    return bRemoved;
}

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;

    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        pEntry->key = akKey;
        new (&pEntry->value) value_type(akValue);
        pEntry->pNext = pTerminator;
        --uiFree;
        return true;
    }

    entry_type* pSearch = pEntry;
    do
    {
        if (pSearch->key == akKey)
        {
            pSearch->value = akValue;
            return true;
        }
        pSearch = pSearch->pNext;
    } while (pSearch != pTerminator);

    entry_type* pNew = GetNewEntry();
    if (!pNew)
        return false;

    entry_type* pHome = &apEntries[Hash(pEntry->key) & (uiSize - 1)];
    if (pHome == pEntry)
    {
        pNew->key = akKey;
        new (&pNew->value) value_type(akValue);
        pNew->pNext = pEntry->pNext;
        pEntry->pNext = pNew;
    }
    else
    {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
        pHome->pNext = pNew;
        pEntry->key = akKey;
        new (&pEntry->value) value_type(akValue);
        pEntry->pNext = pTerminator;
    }
    return true;
}

// Out-of-line specializations without unique shared-map bindings.
void BSTScatterTableBase_Rehash(void* apTable);

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    ~BSTScatterTableBase();

    entry_type* FindEntry(unsigned int auiHash, const key_type& akKey) const
    {
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const key_type& akKey, value_type& arValue) const
    {
        entry_type* pFound = FindEntry(this->Hash(akKey), akKey);
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    bool Remove(const key_type& akKey)
    {
        typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor kMatch;
        return this->ConditionalRemoveAt(pTable, this->Hash(akKey), akKey, kMatch);
    }

    __forceinline void Insert(const key_type& akKey, const value_type& akValue)
    {
        unsigned int raw;
        BSCRC32::GenerateCRC(raw, akKey, 0);
        const unsigned int uiHash = raw;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, akKey, akValue, kNoOp))
            Rehash();
    }

    void Rehash() { BSTScatterTableBase_Rehash(this); }
    template <class Functor>
    void KillTable(Functor& arFunctor, bool abFreeMemory);

    uint64_t uiUnk18;     // 0x18
    entry_type* pTable;   // 0x20
};

// src: PC_PDB_2019 (class name: the table's policy)
struct BSTDefaultScatterTable
{
};

// The word in front of a hash map's scatter table (8 bytes)
struct BSTHashMapHead
{
    uint64_t uiUnk00;
};

// src: PC_PDB_2019 (BSTHashMap, 48 bytes: 8-byte head, then the scatter table)
template <class Key, class Value, class Table>
class BSTHashMap : public BSTHashMapHead, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                       BSTScatterTableDefaultHashPolicy<Key>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace BSScript
{
class Object;
class IVirtualMachine;
}

typedef BSTSmartPointer<BSScript::Object> ObjectPointer;
typedef BSTScatterTableTraits<ObjectPointer, ObjectPointer, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPointer>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPointer, ObjectPointer, BSTSetKeyValuePolicy> >, 8>
    ObjectSetTraits;

// the entry callback the object sets' tables are killed with
void BSTScatterTableKernel_NoOpFunctor_4(const ObjectPointer& arKey, const ObjectPointer& arValue);

void BSTScatterTableBase_KillTable_4(void* apTable, void (&arCallback)(const ObjectPointer&, const ObjectPointer&), bool abFreeMemory);

template <>
inline BSTScatterTableBase<ObjectSetTraits>::~BSTScatterTableBase()
{
    BSTScatterTableBase_KillTable_4(this, BSTScatterTableKernel_NoOpFunctor_4, true);
}

// src: PC_PDB_2019 (class name)
class BSTObjectSet : public BSTScatterTableBase<ObjectSetTraits>
{
};

class TESHitEvent;
class TESMagicEffectApplyEvent;
class BGSRadiationDamageEvent;

namespace GameScript
{
namespace Internal
{
class HitRegistrationList;
class MagicEffectApplyRegistrationList;

// src: PC_PDB_2019 (class name); the reference count, then the registered scripts
class RadiationDamageRegistrationList
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;   // 0x00
    uint64_t uiUnk08;          // 0x08
    BSTObjectSet ObjectsS;     // 0x10
};
}

template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& arMap);

class CombatEventHandler : public BSTEventSink<TESHitEvent>,
                           public BSTEventSink<TESMagicEffectApplyEvent>,
                           public BSTEventSink<BGSRadiationDamageEvent>,
                           public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);

    BSTSmartPointer<BSScript::IVirtualMachine> pVM;                                                               // 0x20
    BSSpinLock HitLock;                                                                                           // 0x28
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::HitRegistrationList>, BSTDefaultScatterTable> HitEvents;  // 0x30
    BSSpinLock MagicEffectApplyLock;                                                                              // 0x60
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::MagicEffectApplyRegistrationList>, BSTDefaultScatterTable> MagicEffectApplyEvents;  // 0x68
    BSSpinLock RadiationDamageLock;                                                                               // 0x98
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadiationDamageEvents;  // 0xA0
};

// src: PC_PDB_2019 0x1412ebfa0
void CombatEventHandler::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle)
{
    {
        BSAutoLock<BSSpinLock> lock(HitLock);
        HandleChangedMap(aOldHandle, aNewHandle, HitEvents);
    }
    {
        BSAutoLock<BSSpinLock> lock(MagicEffectApplyLock);
        HandleChangedMap(aOldHandle, aNewHandle, MagicEffectApplyEvents);
    }
    {
        BSAutoLock<BSSpinLock> lock(RadiationDamageLock);
        BSTSmartPointer<Internal::RadiationDamageRegistrationList> splist;
        if (RadiationDamageEvents.GetAt(aOldHandle, splist))
        {
            RadiationDamageEvents.Remove(aOldHandle);
            if (splist)
                RadiationDamageEvents.Insert(aNewHandle, splist);
        }
    }
}
}
}   // namespace f4m_1412ebfa0

// @f4 0x1412ec5a0
// GameScript::`anonymous namespace'::FormPassesFilter   bgsgamescriptcombateventhandler.cpp:147
namespace f4m_1412ec5b0 {
class HandleManager;
class TESObjectREFR;

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes; AsReference in virtual slots 0x32 and 0x33)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31();
    virtual TESObjectREFR* AsReference();               // the overloads sit in reverse order: const at 0x32
    virtual const TESObjectREFR* AsReference() const;   // 0x32

    static TESForm* GetFormByNumericID(uint32_t auiFormID);  // src: PC_PDB_2019 0x140152c90

    void* pSourceFiles;         // 08
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t ucFormType;         // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >: the object
// a handle names, looked up when it is built)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<typename Interface::ObjectType>& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

class TESQuest;

// src: PC_PDB_2019 (BGSBaseAlias: the owning quest at 10 and the alias ID at 18)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    // src: reasoned name (the quest that owns the alias)
    TESQuest* GetOwningQuest() const { return pOwningQuest; }

    uint64_t uiUnknown08;
    TESQuest* pOwningQuest;     // 10
    uint32_t uiAliasID;         // 18
};

class BGSRefAlias : public BGSBaseAlias
{
};

class BGSRefCollectionAlias : public BGSBaseAlias
{
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t auiAliasID) const;                                // 0x1405dcf60
    uint32_t FindRefInCollectionAlias(const BGSRefCollectionAlias& arAlias, TESObjectREFR& arRef);      // 0x1405db690
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t auiType, uint64_t ahHandle) const;
        virtual bool GetHandleType(uint64_t ahHandle, uint32_t& aeType) const;           // 02
        virtual bool IsHandleObjectAvailable(uint64_t ahHandle) const;
        virtual bool ShouldAttemptToCleanHandle(uint64_t ahHandle) const;
        virtual void Virtual05() const;
        virtual uint64_t EmptyHandle() const;                                           // 06
        virtual void Virtual07() const; virtual void Virtual08() const; virtual void Virtual09() const;
        virtual void Virtual0A() const; virtual void Virtual0B() const;
        virtual void* GetObjectForHandle(uint32_t auiType, uint64_t ahHandle) const;    // 0c
    };
}

// GameScript::`anonymous namespace'::FormPassesFilter(const TESForm*, const TESForm*) (its anonymous-namespace name
// cannot be written in another unit)
bool GameScript_FormPassesFilter(const TESForm* apFormToCheck, const TESForm* apFormToCheckAgainst);

namespace GameScript
{
    // src: PC_PDB_2019 0x1412ec5b0 (in an anonymous namespace in the game)
    bool FormPassesFilter(const TESForm* apFormToCheck, uint64_t ahFormToCheckAgainst, const BSScript::IObjectHandlePolicy& aHandlePolicy)
    {
        bool bPasses = ahFormToCheckAgainst == aHandlePolicy.EmptyHandle();
        if (!bPasses && apFormToCheck)
        {
            const TESForm* pFilterForm = static_cast<const TESForm*>(aHandlePolicy.GetObjectForHandle(0, ahFormToCheckAgainst));
            if (pFilterForm)
            {
                bPasses = GameScript_FormPassesFilter(apFormToCheck, pFilterForm);
            }
            else
            {
                const TESObjectREFR* pRef = apFormToCheck->AsReference();
                if (pRef)
                {
                    uint32_t ehandleType = 0;
                    if (aHandlePolicy.GetHandleType(ahFormToCheckAgainst, ehandleType))
                    {
                        if (ehandleType == 0xa1)
                        {
                            const BGSRefAlias* pAlias = static_cast<const BGSRefAlias*>(aHandlePolicy.GetObjectForHandle(0xa1, ahFormToCheckAgainst));
                            TESQuest* pQuest = pAlias ? pAlias->GetOwningQuest() : 0;
                            if (pQuest)
                            {
                                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > paliasedObj(pQuest->GetAliasedRef(pAlias->uiAliasID));
                                if (paliasedObj)
                                    bPasses = paliasedObj->uiFormID == pRef->uiFormID;
                            }
                        }
                        else if (ehandleType == 0xa5)
                        {
                            const BGSRefCollectionAlias* pCollection = static_cast<const BGSRefCollectionAlias*>(aHandlePolicy.GetObjectForHandle(0xa5, ahFormToCheckAgainst));
                            TESQuest* pQuest = pCollection ? pCollection->GetOwningQuest() : 0;
                            if (pQuest)
                                bPasses = pQuest->FindRefInCollectionAlias(*pCollection, *TESForm::GetFormByNumericID(pRef->uiFormID)->AsReference()) != 0xffffffff;
                        }
                    }
                }
            }
        }
        return bPasses;
    }
}
}   // namespace f4m_1412ec5b0

// @f4 0x1412ed400
// GameScript::`anonymous namespace'::HitFilterSet::ForceReleaseObject   bgsgamescriptcombateventhandler.cpp:573
namespace f4m_1412ed410 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            unsigned __int64 uiObject;
            char cFilter08[0x20];
        };

        // src: PC_PDB_2019 (HitFilterSet: its filters at 0x08)
        class HitFilterSet
        {
        public:
            void ForceReleaseObject(unsigned __int64 aObject);

            char cData00[0x8];
            BSTArray<HitFilter> Filters;   // 0x08
        };

        // Drops every hit filter registered for the object.
        // src: PC_PDB_2019 0x1412ed410
        void HitFilterSet::ForceReleaseObject(unsigned __int64 aObject)
        {
            Filters.ConditionalRemove([aObject](const HitFilter& arFilter, bool& rbRemove) -> BSContainer::ForEachResult
            {
                rbRemove = arFilter.uiObject == aObject;
                return BSContainer::Continue;
            }, false);
        }
    }
}
}   // namespace f4m_1412ed410

// @f4 0x1412edb40
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::RemoveFilter   bgsgamescriptcombateventhandler.cpp:752
namespace f4m_1412edb50 {
// src: PC_PDB_2019 0x1412edb50

class TESForm {
public:
    virtual ~TESForm();

    uint64_t pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad1B;
    uint32_t pad1C;
};

struct MagicEffectApplyFilter {
    uint64_t hCasterFilter;
    uint32_t uiEffectFormID;
    bool bMatchFilter;
    uint8_t pad0D;
    uint16_t pad0E;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apPtr) : pCurrent(apPtr) {}
        ~iterator() {}

        bool operator!=(const iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        T* operator->() const {
            return pCurrent;
        }

        iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        T* pCurrent;
    };

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }

    iterator erase(iterator aIter) {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - static_cast<T*>(data));
        uint32_t uiTail = size - uiIndex - 1;
        uint32_t uiMoveCount = uiTail < 1 ? uiTail : 1;
        MoveItems(data, uiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        --size;
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + uiIndex);
    }
};

enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

class MagicEffectApplyFilterSet {
public:
    void GameScript_MagicEffectApplyFilterSet_RemoveFilter(uint64_t ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter);

    uint64_t unk00;
    BSTArray<MagicEffectApplyFilter> kFilters;
};

void MagicEffectApplyFilterSet::GameScript_MagicEffectApplyFilterSet_RemoveFilter(uint64_t ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter) {
    MagicEffectApplyFilter kTarget;
    kTarget.hCasterFilter = ahCasterFilter;
    kTarget.uiEffectFormID = apEffectFilter ? apEffectFilter->iFormID : 0;
    kTarget.bMatchFilter = abMatchFilter;

    BSTArray<MagicEffectApplyFilter>::iterator kIter = kFilters.begin();
    ForEachResult eResult = kContinue;

    while (kIter != kFilters.end() && eResult == kContinue) {
        bool bMatch = kIter->hCasterFilter == kTarget.hCasterFilter &&
                      kIter->uiEffectFormID == kTarget.uiEffectFormID &&
                      kIter->bMatchFilter == kTarget.bMatchFilter;
        eResult = bMatch ? kAbort : kContinue;
        if (bMatch) {
            kIter = kFilters.erase(kIter);
        } else {
            ++kIter;
        }
    }
}
}   // namespace f4m_1412edb50

// @f4 0x1412edef0
// GameScript::`anonymous namespace'::MagicEffectApplyFilterSet::Load   bgsgamescriptcombateventhandler.cpp:816
namespace f4m_1412edf00 {
// A saved-game stream.  src: PC_PDB_2019 0x1412edf00 (parameter type BSStorage)
class BSStorage {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    // Reads auiSize bytes into apBuffer; 0 on success.
    virtual int32_t Read(uint32_t auiSize, void* apBuffer) const;
};

namespace GameScript {
// src: f4decomp_symbols.json
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& auiFormID);
}

namespace BSScript {

class IVMSaveLoadInterface;

// Reads and writes object handles.  src: PC_PDB_2019 0x1412edf00 (parameter type)
struct IHandleReaderWriter {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual bool ReadHandle(const BSStorage& aStorage, uint64_t& aHandle) const;
};

// Makes object handles.
class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
};

// The script virtual machine.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();

    uint32_t refCount;
};

} // namespace BSScript

// A counted reference to the virtual machine.
class Unknown1412edf00VMPtr {
public:
    Unknown1412edf00VMPtr(const Unknown1412edf00VMPtr& other) : pObject(nullptr)
    {
        if (other.pObject) {
            pObject = other.pObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&other.pObject->refCount));
        }
    }
    ~Unknown1412edf00VMPtr()
    {
        BSScript::IVirtualMachine* object = pObject;
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            delete object;
        }
    }

    BSScript::IVirtualMachine* operator->() const { return pObject; }

    BSScript::IVirtualMachine* pObject;
};

// The game's script machine holder; only its machine at 0xb0 is used here.
struct Unknown1412edf00GameVM {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    Unknown1412edf00VMPtr vm;
};

// The game's script machine holder.
extern Unknown1412edf00GameVM* DAT_1458d3308;

// One magic effect filter: the object it watches, the effect form and whether the effect must match.
struct Unknown1412edf00Filter {
    uint64_t handle;
    uint32_t formID;
    bool match;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412edf00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<Unknown1412edf00Filter> on the heap allocator.
struct Unknown1412edf00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const Unknown1412edf00Filter& item)
    {
        Unknown1412edf00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1412edf00Filter));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1412edf00Filter*>(data) + index) Unknown1412edf00Filter(item);
        }
    }
};

// The magic effect filters of a script event registration.  src: PC_PDB_2019 0x1412edf00 (MagicEffectApplyFilterSet)
class Unknown1412edf00FilterSet {
public:
    bool GameScript_MagicEffectApplyFilterSet_Load(const BSScript::IVMSaveLoadInterface& __formal, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& newFilter);

    uint64_t unk00;
    Unknown1412edf00Array filters;
};

// Reads the filters from a saved game: the count, then for each its handle, effect form and match flag.
// src: PC_PDB_2019 0x1412edf00 (MagicEffectApplyFilterSet::Load)
bool Unknown1412edf00FilterSet::GameScript_MagicEffectApplyFilterSet_Load(const BSScript::IVMSaveLoadInterface&, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool&)
{
    uint32_t count;
    uint32_t total = 0;
    int32_t error = aStorage.Read(4, &count);
    if (error == 0) {
        total = count;
    }
    bool result = error == 0;
    filters.Clear();
    for (uint32_t i = 0; result && i < total; ++i) {
        Unknown1412edf00Filter filter;
        filter.formID = 0;
        filter.match = true;
        filter.handle = Unknown1412edf00VMPtr(DAT_1458d3308->vm)->GetObjectHandlePolicy()->EmptyHandle();
        bool read = aHandleReaderWriter.ReadHandle(aStorage, filter.handle) && GameScript::ReadFormIDFromSave(aStorage, filter.formID);
        uint8_t match = 0;
        uint8_t matchByte;
        if (read && aStorage.Read(1, &matchByte) == 0) {
            match = matchByte;
            result = true;
        } else {
            result = false;
        }
        filter.match = match != 0;
        if (result) {
            filters.Add(filter);
        }
    }
    return result;
}
}   // namespace f4m_1412edf00

// @f4 0x1412ee430
// <lambda_27609e082d300435ef7b7dfc7fa46b5e>::operator()   bgsgamescriptcombateventhandler.cpp:869
namespace f4m_1412ee440 {
extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol<T, N>: the characters live inside the string)
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[N];  // 000
};

// src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }

    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;        // 400
    uint16_t sLen;     // 408
    uint16_t sMaxLen;  // 40A
};

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    void* pData;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object)
    class Object
    {
    public:
        void CastToString(char* apBuffer, uint32_t auiBufferSize, bool abQuoteStrings) const;
    };

    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy, vtable slot 15)
    class IObjectHandlePolicy
    {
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
        virtual void Slot10();
        virtual void Slot11();
        virtual void Slot12();
        virtual void Slot13();
        virtual void Slot14();
        virtual void ConvertHandleToString(uint64_t aHandle, BSFixedString& arString) = 0;
    };
}

// The VM, only the handle policy accessor (vtable slot 52) is used here.
class ScriptVM
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual BSScript::IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};

// The lambda of the combat event handler that describes one registration (its captures).
// src: PC_PDB_2019 (<lambda_27609e082d300435ef7b7dfc7fa46b5e>, BGSGameScriptCombatEventHandler.cpp)
struct CombatEventRegistrationDescriber
{
    void lambda_27609e08_op_call(BSFixedString& arMessage) const;

    const char* pPrefix;                 // 00
    const char* pEventName;              // 08
    uint64_t eventSourceHandle;          // 10
    BSScript::Object* const* ppObject;   // 18 (captured by reference)
    ScriptVM* pVM;                       // 20
};

// src: PC_PDB_2019 0x1412ee440
void CombatEventRegistrationDescriber::lambda_27609e08_op_call(BSFixedString& arMessage) const
{
    char buffer[1024];
    (*ppObject)->CastToString(buffer, 1024, false);
    BSFixedString eventSourceName;
    pVM->GetObjectHandlePolicy()->ConvertHandleToString(eventSourceHandle, eventSourceName);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> sMessage;
    sMessage.SPrintF("%s%s is registered for %s events from %s", pPrefix, buffer, pEventName, eventSourceName.QString());
    arMessage = sMessage.c_str();
}
}   // namespace f4m_1412ee440

// @f4 0x1412f1320
// BSScript::Internal::CreateVarFromValue<TESForm>   bsscripttypetraitsobject.inl:44
namespace f4m_1412f1330 {
struct _1412f1330_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412f1330_TypePtr {
    _1412f1330_TypeInfo* ptr;
    _1412f1330_TypePtr() : ptr(0) {}
    ~_1412f1330_TypePtr() {
        _1412f1330_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412f1330_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1412f1330_Variable {
    _1412f1330_VarType type;
    uint64_t value;
};

struct _1412f1330_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1412f1330_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412f1330_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1412f1330_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1412f1330_VarType* BSScript_TypeInfo_ctor(_1412f1330_VarType* out, _1412f1330_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1412f1330_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject(void** objPtr, void* obj, _1412f1330_Policy* pol, _1412f1330_VM* vm);
_1412f1330_VarType* BSScript_TypeInfo_ctor_2(_1412f1330_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1412f1330_Variable* v);
void BSScript_Variable_FromObject(_1412f1330_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1412f1330() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412f1330_ObjPtr {
    void* ptr;
    _1412f1330_ObjPtr() : ptr(0) {}
    ~_1412f1330_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_1412f1330(), p, false);
        }
    }
};

static inline void InitType_1412f1330(_1412f1330_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1412f1330(_1412f1330_Variable* v, const _1412f1330_VarType& t) {
    _1412f1330_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_1412f1330_Variable* BindScriptObject_1412f1330(_1412f1330_Variable* out, void* obj, _1412f1330_VM* vm) {
    InitType_1412f1330(&out->type);
    out->value = 0;
    if (obj) {
        _1412f1330_VarType vt;
        {
            _1412f1330_TypePtr tp;
            _1412f1330_VarType tmp;
            _1412f1330_VarType def;
            _1412f1330_VarType* p;
            if (vm->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1412f1330_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1412f1330_VarType tmp2;
            ResetVar_1412f1330(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1412f1330

// @f4 0x1412f1550
// BSScript::Internal::CreateVarFromValue<BGSProjectile>   bsscripttypetraitsobject.inl:44
namespace f4m_1412f1560 {
struct _1412f1560_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412f1560_TypePtr {
    _1412f1560_TypeInfo* ptr;
    _1412f1560_TypePtr() : ptr(0) {}
    ~_1412f1560_TypePtr() {
        _1412f1560_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412f1560_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1412f1560_Variable {
    _1412f1560_VarType type;
    uint64_t value;
};

struct _1412f1560_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1412f1560_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412f1560_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1412f1560_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1412f1560_VarType* BSScript_TypeInfo_ctor(_1412f1560_VarType* out, _1412f1560_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1412f1560_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_2(void** objPtr, void* obj, _1412f1560_Policy* pol, _1412f1560_VM* vm);
_1412f1560_VarType* BSScript_TypeInfo_ctor_2(_1412f1560_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1412f1560_Variable* v);
void BSScript_Variable_FromObject(_1412f1560_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1412f1560() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412f1560_ObjPtr {
    void* ptr;
    _1412f1560_ObjPtr() : ptr(0) {}
    ~_1412f1560_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_1412f1560(), p, false);
        }
    }
};

static inline void InitType_1412f1560(_1412f1560_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1412f1560(_1412f1560_Variable* v, const _1412f1560_VarType& t) {
    _1412f1560_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x33 and stores it in the output variable.
// src: reasoned name
_1412f1560_Variable* BindScriptObject_1412f1560(_1412f1560_Variable* out, void* obj, _1412f1560_VM* vm) {
    InitType_1412f1560(&out->type);
    out->value = 0;
    if (obj) {
        _1412f1560_VarType vt;
        {
            _1412f1560_TypePtr tp;
            _1412f1560_VarType tmp;
            _1412f1560_VarType def;
            _1412f1560_VarType* p;
            if (vm->ResolveType(0x33, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1412f1560_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x33, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_2(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1412f1560_VarType tmp2;
            ResetVar_1412f1560(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1412f1560

// @f4 0x1412f1780
// BSScript::Internal::CreateVarFromValue<EffectSetting>   bsscripttypetraitsobject.inl:44
namespace f4m_1412f1790 {
struct _1412f1790_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412f1790_TypePtr {
    _1412f1790_TypeInfo* ptr;
    _1412f1790_TypePtr() : ptr(0) {}
    ~_1412f1790_TypePtr() {
        _1412f1790_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412f1790_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1412f1790_Variable {
    _1412f1790_VarType type;
    uint64_t value;
};

struct _1412f1790_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1412f1790_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412f1790_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1412f1790_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1412f1790_VarType* BSScript_TypeInfo_ctor(_1412f1790_VarType* out, _1412f1790_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1412f1790_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_3(void** objPtr, void* obj, _1412f1790_Policy* pol, _1412f1790_VM* vm);
_1412f1790_VarType* BSScript_TypeInfo_ctor_2(_1412f1790_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1412f1790_Variable* v);
void BSScript_Variable_FromObject(_1412f1790_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1412f1790() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412f1790_ObjPtr {
    void* ptr;
    _1412f1790_ObjPtr() : ptr(0) {}
    ~_1412f1790_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_1412f1790(), p, false);
        }
    }
};

static inline void InitType_1412f1790(_1412f1790_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1412f1790(_1412f1790_Variable* v, const _1412f1790_VarType& t) {
    _1412f1790_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x15 and stores it in the output variable.
// src: reasoned name
_1412f1790_Variable* BindScriptObject_1412f1790(_1412f1790_Variable* out, void* obj, _1412f1790_VM* vm) {
    InitType_1412f1790(&out->type);
    out->value = 0;
    if (obj) {
        _1412f1790_VarType vt;
        {
            _1412f1790_TypePtr tp;
            _1412f1790_VarType tmp;
            _1412f1790_VarType def;
            _1412f1790_VarType* p;
            if (vm->ResolveType(0x15, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1412f1790_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x15, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_3(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1412f1790_VarType tmp2;
            ResetVar_1412f1790(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1412f1790

// @f4 0x1412f3bd0
// GameScript::AddToMapAndCall<unsigned __int64,GameScript::Internal::HitRegistrationList,<lambda_83aafc939ae9e893c9e93de736a9c81d> >   bgsgamescriptutils.h:319
namespace f4m_1412f3be0 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char DAT_14380b51c;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&DAT_14380b51c) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

// BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>: only KillTable is called here
struct HitFilterTable_1412f3be0
{
	HitFilterTable_1412f3be0() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b51c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

namespace GameScript
{
	namespace
	{
		class HitFilterSet;
	}
}

// BSTScatterTableBase<Object -> HitFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_5(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<GameScript::HitFilterSet>& akValue);
void BSTScatterTableBase_KillTable_5(HitFilterTable_1412f3be0* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<GameScript::HitFilterSet>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class HitRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			HitRegistrationList() {}
			~HitRegistrationList() { BSTScatterTableBase_KillTable_5(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_5, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			struct
			{
				unsigned __int64 uiPad;
				HitFilterTable_1412f3be0 kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList>, BSTDefaultScatterTable> HitMap_t;

class TESObjectREFR;
class TESForm;
class BGSProjectile;

// The inner functor for the per-object HitFilterSet table (0x1412f3800 is
// AddToMapAndCall<BSTSmartPointer<BSScript::Object>, HitFilterSet, <inner lambda>>).
struct InnerLambda_1412f06f0
{
	TESObjectREFR* const& rAggressor;
	TESForm* const& rSource;
	BGSProjectile* const& rProjectile;
	const unsigned int& ruiA;
	const unsigned int& ruiB;
	const unsigned int& ruiC;
	const unsigned int& ruiD;
	const bool& rbFlag;
};
struct InnerMap_1412f06f0;
void GameScript_AddToMapAndCall_3(InnerMap_1412f06f0& arMap, const BSTSmartPointer<BSScript::Object>& arKeyToAdd, const InnerLambda_1412f06f0& aFunctor);

// <lambda_83aafc939ae9e893c9e93de736a9c81d> (by-reference captures). The game compiles its operator()
// out of line at 0x1412f06f0 in this same file; its body is bound here as the member lambda_83aafc93_op_call (the shared
// map has no name for it) and operator() forwards to it.
struct lambda_83aafc939ae9e893c9e93de736a9c81d
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	TESObjectREFR* const& rAggressor;
	TESForm* const& rSource;
	BGSProjectile* const& rProjectile;
	const unsigned int& ruiA;
	const unsigned int& ruiB;
	const unsigned int& ruiC;
	const unsigned int& ruiD;
	const bool& rbFlag;

	void lambda_83aafc93_op_call(const BSTSmartPointer<GameScript::Internal::HitRegistrationList>& apList) const
	{
		TESObjectREFR* pAggressor = rAggressor;
		TESForm* pSource = rSource;
		BGSProjectile* pProjectile = rProjectile;
		unsigned int uiA = ruiA;
		unsigned int uiB = ruiB;
		unsigned int uiC = ruiC;
		unsigned int uiD = ruiD;
		bool bFlag = rbFlag;
		InnerLambda_1412f06f0 kInner = { pAggressor, pSource, pProjectile, uiA, uiB, uiC, uiD, bFlag };
		GameScript_AddToMapAndCall_3(*(InnerMap_1412f06f0*)&apList->Registrations, rObject, kInner);
	}
	void operator()(const BSTSmartPointer<GameScript::Internal::HitRegistrationList>& apList) const
	{
		lambda_83aafc93_op_call(apList);
	}
};

namespace GameScript
{
// Finds the key's value in the map (adding a new one when there is none) and calls the functor on it.
template <class Key, class Value, class Functor>
void AddToMapAndCall(BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                     const Key& arKeyToAdd, const Functor& aFunctor)
{
	BSTSmartPointer<Value> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new Value;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}

// src: PC_PDB_2019 0x1412f3be0
template void AddToMapAndCall<unsigned __int64, Internal::HitRegistrationList, lambda_83aafc939ae9e893c9e93de736a9c81d>(
	HitMap_t& arMap, const unsigned __int64& arKeyToAdd, const lambda_83aafc939ae9e893c9e93de736a9c81d& aFunctor);
}
}   // namespace f4m_1412f3be0

// @f4 0x1412f3dc0
// GameScript::AddToMapAndCall<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_ea9a780731ebd0924d7e9548f5f4b250> >   bgsgamescriptutils.h:319
namespace f4m_1412f3dd0 {
class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// @f4-second-body 0x141300020
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    if (arOther.pPtr != pPtr) {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
        pPtr = pNew;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b520;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b520)) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

// @f4-second-body 0x1412fc550
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, pEntry->kKey, 0);
        entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
            pHome->pNext = pNew;
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the two calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

namespace BSScript {
class Object;
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

struct Unknown1412f9d00Entry;
class Unknown1412f9d00SharedPtr;
void BSTScatterTableKernel_NoOpFunctor_6(Unknown1412f9d00Entry* apEntry, Unknown1412f9d00SharedPtr* apValue);

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class Unknown1412f9d00Table {
public:
    Unknown1412f9d00Table() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b520), pEntries(0) {}
    void Clear(void (*apFunction)(Unknown1412f9d00Entry*, Unknown1412f9d00SharedPtr*), bool abFree);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* unk18;
    Unknown1412f9d00Entry* pEntries;
};

// Q14: stand-in for that hash map
class FilterSetMap {
public:
    ~FilterSetMap() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_6, true); }

    void* unk00;
    Unknown1412f9d00Table kTable;
};

// Q14: stand-in for the closure Register passes on
struct AddFilterFunctor {
    AddFilterFunctor(const unsigned __int64& arCaster, const TESForm* const& arEffect, const bool& arMatch) :
        rCaster(arCaster), rEffect(arEffect), rMatch(arMatch)
    {
    }

    const unsigned __int64& rCaster;
    const TESForm* const& rEffect;
    const bool& rMatch;
};

void GameScript_AddToMapAndCall_4(FilterSetMap& arMap, const ObjectPtr& arKeyToAdd, const AddFilterFunctor& aFunctor);

namespace GameScript {
namespace Internal {
class MagicEffectApplyRegistrationList {
public:
    MagicEffectApplyRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void Register(const ObjectPtr& arObject, unsigned __int64 auiCaster, const TESForm* apEffect, bool abMatch)
    {
        GameScript_AddToMapAndCall_4(kMap, arObject, AddFilterFunctor(auiCaster, apEffect, abMatch));
    }

    uint32_t uiRefCount;
    FilterSetMap kMap;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

// Q14: stand-in for the closure of RegisterForMagicEffectApplyEvent
struct RegisterFunctor {
    void operator()(GameScript::Internal::MagicEffectApplyRegistrationList& arList) const
    {
        arList.Register(rObject, rCaster, rEffect, rMatch);
    }

    const ObjectPtr& rObject;
    const unsigned __int64& rCaster;
    const TESForm* const& rEffect;
    const bool& rMatch;
};

// src: PC_PDB_2019 0x1412f3dd0
void GameScript_AddToMapAndCall_2(BSTHashMap<unsigned __int64, ListPtr>& arMap, const unsigned __int64& arKeyToAdd, const RegisterFunctor& aFunctor)
{
    ListPtr pvalue;
    if (!arMap.GetAt(arKeyToAdd, pvalue) || !pvalue) {
        pvalue = new GameScript::Internal::MagicEffectApplyRegistrationList;
        arMap.SetAt(arKeyToAdd, pvalue);
    }
    aFunctor(*pvalue);
}
}   // namespace f4m_1412f3dd0

// @f4 0x1412f4010
// GameScript::AddToMapAndCall<unsigned __int64,GameScript::Internal::RadiationDamageRegistrationList,<lambda_1ad56a46c4ce773ff54a4e26b1a14eea> >   bgsgamescriptutils.h:319
namespace f4m_1412f4020 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char DAT_14380b50c;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&DAT_14380b50c) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	__forceinline bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

// BSTSet<BSTSmartPointer<BSScript::Object>> (BSTSetKeyValuePolicy): only SetAtImpl and KillTable are called
struct ObjectSetTable_1412f4020
{
	ObjectSetTable_1412f4020() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b50c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

// BSTScatterTableBase<Object set>::SetAtImpl(const K&, const V&)
bool BSTScatterTableBase_SetAtImpl(ObjectSetTable_1412f4020* apTable, const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
// BSTScatterTableBase<Object set>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_4(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
void BSTScatterTableBase_KillTable_4(ObjectSetTable_1412f4020* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<BSScript::Object>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class RadiationDamageRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			RadiationDamageRegistrationList() {}
			~RadiationDamageRegistrationList() { BSTScatterTableBase_KillTable_4(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_4, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddRegistration(const BSTSmartPointer<BSScript::Object>& apObject) { BSTScatterTableBase_SetAtImpl(&Registrations.kTable, apObject, apObject); }

			struct
			{
				unsigned __int64 uiPad;
				ObjectSetTable_1412f4020 kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadMap_t;

// <lambda_1ad56a46c4ce773ff54a4e26b1a14eea>: captures the script object by reference
struct Lambda_1412f4020
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	void operator()(const BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>& apList) const
	{
		apList->AddRegistration(rObject);
	}
};

// src: PC_PDB_2019 0x1412f4020
void GameScript_AddToMapAndCall_5(RadMap_t& arMap, const unsigned __int64& arKeyToAdd, const Lambda_1412f4020& aFunctor)
{
	BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new GameScript::Internal::RadiationDamageRegistrationList;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}
}   // namespace f4m_1412f4020

// @f4 0x1412f5f40
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::`anonymous namespace'::HitFilterSet,BSTSmartPointerIntrusiveRef   bstscattertable.h:1181
namespace f4m_1412f5f50 {
class lambda_9be39663e6dd887b80267ba0fe2d5499;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        RefManager<T>::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};


template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: reasoned name (the iterators' common base with a user destructor)
// Q14: the destructor keeps the iterator in its home slot through the optimizer, as the game's code does (the remove
// path keeps its null test of the current entry)
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    *pEntry = *pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

    void BSTScatterTableBase_ConditionalRemoveImpl_4(const lambda_9be39663e6dd887b80267ba0fe2d5499& aFunctor);
    template <class Functor>
    void ConditionalRemoveImpl(const Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    ~Object();
    void IncRef();
    unsigned int DecRef();
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the allocator's block first, then the count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace GameScript
{
namespace
{
class HitFilter;

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HitFilterSet, 32 bytes: reference count, then the filters)
class HitFilterSet
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ForceReleaseObject(unsigned __int64 auiHandle);
    // src: reasoned name (no filters left)
    bool IsEmpty() const { return FiltersA.size == 0; }

    long uiRefCount;                                        // 0x00
    BSTArray<HitFilter*, BSTArrayHeapAllocator> FiltersA;   // 0x08
};
}
}

typedef BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr;

// The closure of the lambda that releases one object from every hit filter set (captures the object's handle).
class lambda_9be39663e6dd887b80267ba0fe2d5499
{
public:
    BSContainer::ForEachResult operator()(const ObjectPtr&, HitFilterSetPtr& aspFilters, bool& abshouldDelete) const
    {
        if (aspFilters.pPtr)
        {
            aspFilters->ForceReleaseObject(uiHandle);
            abshouldDelete = aspFilters->IsEmpty();
        }
        return BSContainer::kContinue;
    }

    unsigned __int64 uiHandle;
};

typedef BSTScatterTableTraits<ObjectPtr, HitFilterSetPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, HitFilterSetPtr, BSTScatterTableDefaultKVStorage> >, 8>
    HitFilterTableTraits;

// src: PC_PDB_2019 0x1412f5f50 (ConditionalRemoveImpl<lambda_9be39663e6dd887b80267ba0fe2d5499>; the lambda's per-compile
// name cannot be spelled, so the target keeps its FUN_ name)
// Runs the functor on every entry and removes the entries it marks, until it asks to stop.
template <>
void BSTScatterTableBase<HitFilterTableTraits>::BSTScatterTableBase_ConditionalRemoveImpl_4(const lambda_9be39663e6dd887b80267ba0fe2d5499& aFunctor)
{
    Iterator curr = begin();
    const Iterator last = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (curr != last && eResult == BSContainer::kContinue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(curr->key, curr->value, bshouldDelete);
        if (bshouldDelete)
            curr = RemoveAtImpl(curr);
        else
            ++curr;
    }
}
}   // namespace f4m_1412f5f50

// @f4 0x1412f8670
// GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::`anonymous namespace'::HitFilterSet,<lambda_cdd873e430e4582d344b27e94d45440f> >   bgsgamescriptutils.h:335
namespace f4m_1412f8680 {
// the array's constructors and destructors are the game's here: the filter set's own destructor calls them
#define BSTARRAY_SPECIAL_MEMBERS


// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// objects that count the references held to them
struct BSIntrusiveRefCounted
{
    volatile long lRefCount;
};

// the game's delete (kept copy 0x140003110): the block goes back to the memory manager
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// the reference count policy of BSTSmartPointer: the object carries the count itself
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void IncRefCount(T* apObject)
    {
        _InterlockedIncrement(&apObject->lRefCount);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->lRefCount) == 0)
            delete apObject;
    }
};

// a smart pointer to an object that carries its own reference count
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        RefCountPolicy<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }

    bool empty() const { return pPtr == 0; }

    bool operator==(const BSTSmartPointer& apRHS) const { return pPtr == apRHS.pPtr; }

    BSTSmartPointer& operator=(const BSTSmartPointer& apRHS)
    {
        if (apRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = apRHS.pPtr;
            if (pNew)
                RefCountPolicy<T>::IncRefCount(pNew);
            pPtr = pNew;
            if (pOld)
                RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;   // 0x00
};

namespace BSScript
{
    class Object;
}

namespace GameScript
{
    namespace
    {
        class HitFilter;

        // the filters of one script; the shared array has no destructor modelled yet, so this one frees its block as
        // the game's does before the base parts go
        class HitFilterArray : public BSTArray<HitFilter, BSTArrayHeapAllocator>
        {
        public:
            ~HitFilterArray()
            {
                if (data)
                    Deallocate();
                size = 0;
            }
        };

        // the hits one script filters, each matched by a set of values
        class HitFilterSet : public BSIntrusiveRefCounted
        {
        public:
            bool empty() const { return Filters.size == 0; }

            HitFilterArray Filters;   // 0x08
        };

        // the values one hit is matched by; one entry of a filter set
        class HitFilter
        {
        public:
            unsigned __int64 uiScriptObject;   // 0x00
            unsigned int uiTargetID;           // 0x08
            unsigned int uiCasterID;           // 0x0c
            unsigned int uiFunction;           // 0x10
            unsigned int uiExplosion;          // 0x14
            unsigned int uiProjectile;         // 0x18
            unsigned int uiCollision;          // 0x1c
            bool bBlockAttack;                 // 0x20
        };

        // takes the matching filters out of a script's filter set (kept copy 0x1412f46a0)
        void BSTArray_ConditionalRemove(BSTArray<HitFilter, BSTArrayHeapAllocator>* apFilters, HitFilter aFilter, bool abAll);

        // takes one filter out of a script's filter set; the values it is matched by stay with the caller
        struct HitFilterFunctor;

        // the functor's own work (kept copy 0x1412ee960)
        inline void lambda_cdd873e4_op_call(const HitFilterFunctor& arFunctor, const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet);

        struct HitFilterFunctor
        {
            void operator()(const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet) const
            {
                lambda_cdd873e4_op_call(*this, arFilterSet);
            }

            const unsigned __int64* m_pScriptObject;   // 0x00
            const TESForm* const* m_ppTarget;          // 0x08
            const TESForm* const* m_ppCaster;          // 0x10
            const unsigned int* m_pFunction;           // 0x18
            const unsigned int* m_pExplosion;          // 0x20
            const unsigned int* m_pProjectile;         // 0x28
            const unsigned int* m_pCollision;          // 0x30
            const bool* m_pbBlockAttack;               // 0x38
        };

        // one filter is built from the captured values and taken out
        inline void lambda_cdd873e4_op_call(const HitFilterFunctor& arFunctor, const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet)
        {
            HitFilter filter;
            filter.uiScriptObject = *arFunctor.m_pScriptObject;
            filter.uiTargetID = arFunctor.m_ppTarget ? (*arFunctor.m_ppTarget)->iFormID : 0;
            filter.uiCasterID = arFunctor.m_ppCaster ? (*arFunctor.m_ppCaster)->iFormID : 0;
            filter.uiFunction = *arFunctor.m_pFunction;
            filter.uiExplosion = *arFunctor.m_pExplosion;
            filter.uiProjectile = *arFunctor.m_pProjectile;
            filter.uiCollision = *arFunctor.m_pCollision;
            filter.bBlockAttack = *arFunctor.m_pbBlockAttack;
            BSTArray_ConditionalRemove(&arFilterSet->Filters, filter, true);
        }
    }
}

// the hash is the CRC of the key's raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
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

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

protected:
    template <class V>
    bool GetAtImpl(const key_type& arKey, V& arValue) const;

    bool RemoveImpl(const key_type& arKey);
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    // matches every entry
    struct AlwaysMatchFunctor
    {
    };

    // the entry that holds the key, or null
    const typename Traits::entry_type* GetAt(const typename Traits::entry_type* apEntries, unsigned int auiHash,
                                             const typename Traits::key_type& arKey) const
    {
        const typename Traits::entry_type* pFound = 0;
        if (apEntries)
        {
            const typename Traits::entry_type* pEntry = &apEntries[auiHash & (this->uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != this->pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey, V& arValue) const
    {
        const typename Traits::entry_type* pEntry = GetAt(apEntries, auiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    template <class MatchFunctor>
    bool ConditionalRemoveAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
                             MatchFunctor& arMatch);
};

// the lookups belong to the kernel, so they are written out here, after it
template <class Traits>
template <class V>
bool BSTScatterTableBase<Traits>::GetAtImpl(const key_type& arKey, V& arValue) const
{
    return static_cast<const BSTScatterTableKernel<Traits>*>(this)->GetAt(pEntries, typename Traits::hash_policy()(arKey), arKey, arValue);
}

// the match functors belong to the kernel, so the removal is written out here, after it
template <class Traits>
bool BSTScatterTableBase<Traits>::RemoveImpl(const key_type& arKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)arKey, 0);
    BSTScatterTableKernel<Traits>::AlwaysMatchFunctor match;
    return static_cast<BSTScatterTableKernel<Traits>*>(this)->ConditionalRemoveAt(pEntries, uiHash, arKey, match);
}

// the game's usual table for a key and value pair
template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value,
                                                                                                                     BSTScatterTableDefaultKVStorage> >,
                                                                                     8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

// the table object sits at +8, after the two empty bases
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>,
                       public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

public:
    bool GetAt(const key_type& arKey, value_type& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool Remove(const key_type& arKey) { return this->RemoveImpl(arKey); }
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
    // looks one value up, lets the functor work on it, and erases the entry when that leaves it empty
    // src: PC_PDB_2019 0x1412f8680
    template <class Key, class Value, class Functor>
    void GetFromMapCallAndClear(BSTHashMap<Key, Value, BSTDefaultScatterTable>& arMap, const Key& arKeyToFind, const Functor& aFunctor)
    {
        Value pvalue;
        if (arMap.GetAt(arKeyToFind, pvalue))
        {
            bool bEmpty = pvalue.empty();
            if (!bEmpty)
            {
                aFunctor(pvalue);
                bEmpty = pvalue->empty();
            }
            if (bEmpty)
                arMap.Remove(arKeyToFind);
        }
    }
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;
typedef BSTHashMap<ScriptObjectPtr, FilterSetPtr, BSTDefaultScatterTable> FilterSetMap;

template void GameScript::GetFromMapCallAndClear<ScriptObjectPtr, FilterSetPtr, GameScript::HitFilterFunctor>(FilterSetMap&,
                                                                                                               const ScriptObjectPtr&,
                                                                                                               const GameScript::HitFilterFunctor&);
}   // namespace f4m_1412f8680

// @f4 0x1412f8780
// GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,GameScript::`anonymous namespace'::MagicEffectApplyFilterSet,<lambda_f35a2c1823659d70a5bfee075af85   bgsgamescriptutils.h:335
namespace f4m_1412f8790 {
// the array's constructors and destructors are the game's here: the filter set's own destructor calls them
#define BSTARRAY_SPECIAL_MEMBERS


// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp

class TESForm;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// objects that count the references held to them
struct BSIntrusiveRefCounted
{
    volatile long lRefCount;
};

// the game's delete (kept copy 0x140003110): the block goes back to the memory manager
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// the reference count policy of BSTSmartPointer: the object carries the count itself
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void IncRefCount(T* apObject)
    {
        _InterlockedIncrement(&apObject->lRefCount);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->lRefCount) == 0)
            delete apObject;
    }
};

// a smart pointer to an object that carries its own reference count
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        RefCountPolicy<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }

    bool empty() const { return pPtr == 0; }

    bool operator==(const BSTSmartPointer& apRHS) const { return pPtr == apRHS.pPtr; }

    BSTSmartPointer& operator=(const BSTSmartPointer& apRHS)
    {
        if (apRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = apRHS.pPtr;
            if (pPtr)
                RefCountPolicy<T>::IncRefCount(pPtr);
            if (pOld)
                RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;   // 0x00
};

namespace BSScript
{
    class Object;
}

namespace GameScript
{
    namespace
    {
        class MagicEffectApplyFilter;

        // the filters of one script; the shared array has no destructor modelled yet, so this one frees its block as
        // the game's does before the base parts go
        class MagicEffectApplyFilterArray : public BSTArray<MagicEffectApplyFilter, BSTArrayHeapAllocator>
        {
        public:
            ~MagicEffectApplyFilterArray()
            {
                if (data)
                    Deallocate();
                size = 0;
            }
        };

        // the magic effects one script filters, each matched by three values
        class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted
        {
        public:
            void RemoveFilter(unsigned __int64 auiScriptObject, const TESForm* apForm, bool abFlag);

            bool empty() const { return Filters.size == 0; }

            MagicEffectApplyFilterArray Filters;   // 0x08
        };

        // removes one filter from a script's filter set; the three values it is matched by stay with the caller
        struct RemoveFilterFunctor
        {
            void operator()(const BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet) const
            {
                arFilterSet->RemoveFilter((unsigned __int64)m_pScript->pPtr, *m_ppForm, *m_pbFlag);
            }

            const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* m_pScript;   // 0x00
            TESForm* const* m_ppForm;                                                              // 0x08
            const bool* m_pbFlag;                                                                  // 0x10
        };
    }
}

// the hash is the CRC of the key's raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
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

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

protected:
    template <class V>
    bool GetAtImpl(const key_type& arKey, V& arValue) const;

    bool RemoveImpl(const key_type& arKey);
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    // matches every entry
    struct AlwaysMatchFunctor
    {
    };

    // the entry that holds the key, or null
    const typename Traits::entry_type* GetAt(const typename Traits::entry_type* apEntries, unsigned int auiHash,
                                             const typename Traits::key_type& arKey) const
    {
        const typename Traits::entry_type* pFound = 0;
        if (apEntries)
        {
            const typename Traits::entry_type* pEntry = &apEntries[auiHash & (this->uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != this->pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey, V& arValue) const
    {
        const typename Traits::entry_type* pEntry = GetAt(apEntries, auiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    template <class MatchFunctor>
    bool ConditionalRemoveAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
                             MatchFunctor& arMatch);
};

// the lookups belong to the kernel, so they are written out here, after it
template <class Traits>
template <class V>
bool BSTScatterTableBase<Traits>::GetAtImpl(const key_type& arKey, V& arValue) const
{
    return static_cast<const BSTScatterTableKernel<Traits>*>(this)->GetAt(pEntries, typename Traits::hash_policy()(arKey), arKey, arValue);
}

// the match functors belong to the kernel, so the removal is written out here, after it
template <class Traits>
bool BSTScatterTableBase<Traits>::RemoveImpl(const key_type& arKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)arKey, 0);
    BSTScatterTableKernel<Traits>::AlwaysMatchFunctor match;
    return static_cast<BSTScatterTableKernel<Traits>*>(this)->ConditionalRemoveAt(pEntries, uiHash, arKey, match);
}

// the game's usual table for a key and value pair
template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value,
                                                                                                                     BSTScatterTableDefaultKVStorage> >,
                                                                                     8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

// the table object sits at +8, after the two empty bases
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>,
                       public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

public:
    bool GetAt(const key_type& arKey, value_type& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool Remove(const key_type& arKey) { return this->RemoveImpl(arKey); }
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
    // looks one value up, lets the functor work on it, and erases the entry when that leaves it empty
    // src: PC_PDB_2019 0x1412f8790
    template <class Key, class Value, class Functor>
    void GetFromMapCallAndClear(BSTHashMap<Key, Value, BSTDefaultScatterTable>& arMap, const Key& arKeyToFind, const Functor& aFunctor)
    {
        Value spValue;
        if (arMap.GetAt(arKeyToFind, spValue))
        {
            bool bEmpty = spValue.empty();
            if (!bEmpty)
            {
                aFunctor(spValue);
                bEmpty = spValue->empty();
            }
            if (bEmpty)
                arMap.Remove(arKeyToFind);
        }
    }
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;
typedef BSTHashMap<ScriptObjectPtr, FilterSetPtr, BSTDefaultScatterTable> FilterSetMap;

template void GameScript::GetFromMapCallAndClear<ScriptObjectPtr, FilterSetPtr, GameScript::RemoveFilterFunctor>(FilterSetMap&,
                                                                                                                 const ScriptObjectPtr&,
                                                                                                                 const GameScript::RemoveFilterFunctor&);
}   // namespace f4m_1412f8790

// @f4 0x1412f88a0
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::HitRegistrationList,<lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >   bgsgamescriptutils.h:335
namespace f4m_1412f88b0 {
// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::HitRegistrationList, <lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >, parameters and local pvalue)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and layout of the stand-in types)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for HitFilterSet map; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_5(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return &apTable[HashToIndex(auiHashValue)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x1412f5070
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return this->QSize(); }

private:
    // src: PC_PDB_2019 0x1412f9b80
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class Object;
}

class TESForm;

namespace GameScript
{
    namespace
    {
        class HitFilterSet;
    }

    // src: PDB 1.10.155 (class CombatEventHandler and enumeration BoolFilter)
    class CombatEventHandler
    {
    public:
        enum BoolFilter
        {
            FILTER_DO_NOT_CARE = 0,
            FILTER_TRUE_ONLY = 1,
            FILTER_FALSE_ONLY = 2,
            FILTER_COUNT = 3
        };
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (base, RegistrationMap, RemoveRegistration, QEmpty; size 0x38)
        class HitRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                    unsigned __int64 ahCauseFilter,
                                    const TESForm* apSourceFilter,
                                    const TESForm* apProjectileFilter,
                                    CombatEventHandler::BoolFilter aePowerHitFilter,
                                    CombatEventHandler::BoolFilter aeSneakHitFilter,
                                    CombatEventHandler::BoolFilter aeBashHitFilter,
                                    CombatEventHandler::BoolFilter aeBlockHitFilter,
                                    bool abMatchFilter);
            bool QEmpty() const { return RegistrationMap.QSize() == 0; }

            BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;  // 08
        };
    }
}

// The hit filter map's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_5 (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_5,
              abFreeMemory);
}

// The lambda of GameScript::Internal::HitRegistrationList::RemoveRegistration, written out as the closure the compiler generates,
// because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_cdd873e430e4582d344b27e94d45440f>)
struct HitRegistrationListRemoveVisit
{
    unsigned __int64& ahCauseFilter;
    const TESForm*& apSourceFilter;
    const TESForm*& apProjectileFilter;
    GameScript::CombatEventHandler::BoolFilter& aePowerHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeSneakHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBashHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBlockHitFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, GameScript::HitFilterSet, <lambda_cdd873e430e4582d344b27e94d45440f> >)
void GameScript_GetFromMapCallAndClear_2(BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arKeyToFind,
                   const HitRegistrationListRemoveVisit& aFunctor);

// src: PDB 1.10.155 (GameScript::Internal::HitRegistrationList::RemoveRegistration; no shared-map name)
inline void GameScript::Internal::HitRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                                                          unsigned __int64 ahCauseFilter,
                                                                          const TESForm* apSourceFilter,
                                                                          const TESForm* apProjectileFilter,
                                                                          CombatEventHandler::BoolFilter aePowerHitFilter,
                                                                          CombatEventHandler::BoolFilter aeSneakHitFilter,
                                                                          CombatEventHandler::BoolFilter aeBashHitFilter,
                                                                          CombatEventHandler::BoolFilter aeBlockHitFilter,
                                                                          bool abMatchFilter)
{
    const HitRegistrationListRemoveVisit visit = {
        ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter, aeBlockHitFilter, abMatchFilter
    };
    GameScript_GetFromMapCallAndClear_2(RegistrationMap, apObjToUnregister, visit);
}

// The lambda of GameScript::CombatEventHandler::UnregisterForHitEvent, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_4bdb1f7dcab3694cd5af1006044ddcb0>)
struct UnregisterForHitEventVisit
{
    // src: PDB 1.10.155 (<lambda_4bdb1f7dcab3694cd5af1006044ddcb0>::operator(); no shared-map name)
    void lambda_4bdb1f7d_op_call(const BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>& apHitList) const
    {
        apHitList->RemoveRegistration(apObject, ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
    unsigned __int64& ahCauseFilter;
    const TESForm*& apSourceFilter;
    const TESForm*& apProjectileFilter;
    GameScript::CombatEventHandler::BoolFilter& aePowerHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeSneakHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBashHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBlockHitFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::HitRegistrationList, <lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >)
void GameScript_GetFromMapCallAndClear(BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const unsigned __int64& arKeyToFind,
                   const UnregisterForHitEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor.lambda_4bdb1f7d_op_call(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_1412f88b0

// @f4 0x1412f89f0
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::HitRegistrationList,<lambda_7afa60fa4da988fe1a0e7577cf1a647a> >   bgsgamescriptutils.h:335
namespace f4m_1412f8a00 {
// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::HitRegistrationList, <lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >, parameters and local pvalue)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and layout of the stand-in types)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for HitFilterSet map; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_5(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return &apTable[HashToIndex(auiHashValue)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x1412f5070
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return this->QSize(); }

private:
    // src: PC_PDB_2019 0x1412f9b80
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class Object;
}

class TESForm;

namespace GameScript
{
    namespace
    {
        class HitFilterSet;
    }

    // src: PDB 1.10.155 (class CombatEventHandler and enumeration BoolFilter)
    class CombatEventHandler
    {
    public:
        enum BoolFilter
        {
            FILTER_DO_NOT_CARE = 0,
            FILTER_TRUE_ONLY = 1,
            FILTER_FALSE_ONLY = 2,
            FILTER_COUNT = 3
        };
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (base, RegistrationMap, RemoveRegistration, QEmpty; size 0x38)
        class HitRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                    unsigned __int64 ahCauseFilter,
                                    const TESForm* apSourceFilter,
                                    const TESForm* apProjectileFilter,
                                    CombatEventHandler::BoolFilter aePowerHitFilter,
                                    CombatEventHandler::BoolFilter aeSneakHitFilter,
                                    CombatEventHandler::BoolFilter aeBashHitFilter,
                                    CombatEventHandler::BoolFilter aeBlockHitFilter,
                                    bool abMatchFilter);
            bool QEmpty() const { return RegistrationMap.QSize() == 0; }

            BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;  // 08
        };
    }
}

// The hit filter map's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_5 (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_5,
              abFreeMemory);
}

// The lambda of GameScript::Internal::HitRegistrationList::RemoveRegistration, written out as the closure the compiler generates,
// because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_cdd873e430e4582d344b27e94d45440f>)
struct HitRegistrationListRemoveVisit
{
    unsigned __int64& ahCauseFilter;
    const TESForm*& apSourceFilter;
    const TESForm*& apProjectileFilter;
    GameScript::CombatEventHandler::BoolFilter& aePowerHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeSneakHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBashHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBlockHitFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, GameScript::HitFilterSet, <lambda_cdd873e430e4582d344b27e94d45440f> >)
void GameScript_GetFromMapCallAndClear_2(BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arKeyToFind,
                   const HitRegistrationListRemoveVisit& aFunctor);

// src: PDB 1.10.155 (GameScript::Internal::HitRegistrationList::RemoveRegistration; no shared-map name)
inline void GameScript::Internal::HitRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                                                          unsigned __int64 ahCauseFilter,
                                                                          const TESForm* apSourceFilter,
                                                                          const TESForm* apProjectileFilter,
                                                                          CombatEventHandler::BoolFilter aePowerHitFilter,
                                                                          CombatEventHandler::BoolFilter aeSneakHitFilter,
                                                                          CombatEventHandler::BoolFilter aeBashHitFilter,
                                                                          CombatEventHandler::BoolFilter aeBlockHitFilter,
                                                                          bool abMatchFilter)
{
    const HitRegistrationListRemoveVisit visit = {
        ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter, aeBlockHitFilter, abMatchFilter
    };
    GameScript_GetFromMapCallAndClear_2(RegistrationMap, apObjToUnregister, visit);
}

// The lambda of GameScript::CombatEventHandler::UnregisterForHitEvent, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_4bdb1f7dcab3694cd5af1006044ddcb0>)
struct UnregisterForHitEventVisit
{
    // src: PDB 1.10.155 (<lambda_4bdb1f7dcab3694cd5af1006044ddcb0>::operator(); no shared-map name)
    void lambda_7afa60fa_op_call(const BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>& apHitList) const
    {
        apHitList->RemoveRegistration(apObject, ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
    unsigned __int64& ahCauseFilter;
    const TESForm*& apSourceFilter;
    const TESForm*& apProjectileFilter;
    GameScript::CombatEventHandler::BoolFilter& aePowerHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeSneakHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBashHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBlockHitFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::HitRegistrationList, <lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >)
void GameScript_GetFromMapCallAndClear_3(BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const unsigned __int64& arKeyToFind,
                   const UnregisterForHitEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor.lambda_7afa60fa_op_call(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_1412f8a00

// @f4 0x1412f8b40
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::HitRegistrationList,std::function<void __cdecl(BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrus   bgsgamescriptutils.h:335
namespace f4m_1412f8b50 {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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


template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int uiHash, const key_type& kKey, F& rFunctor);

    // KillTable<> placeholder (only the HitFilterSet instantiation is called here).
    void BSTScatterTableBase_KillTable_5(void (*apfnDestroy)(), bool abFree);

    bool RemoveAt(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        AlwaysMatchFunctor kMatch;
        return ConditionalRemoveAt(this->pEntries, uiHash, kKey, kMatch);
    }
};

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      Release(pObject);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.pObject != pObject) {
      T *pOld = pObject;
      T *pNew = rhs.pObject;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pObject = pNew;
      if (pOld)
        Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }
  T *pObject;

private:
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(reinterpret_cast<long *>(&apObject->uiRefCount));
    return apObject;
  }
  static __forceinline void Release(T *apObject) {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&apObject->uiRefCount)) == 0) {
      apObject->~T();
      MemoryManager::GetSingleton().Deallocate(apObject, false);
    }
  }
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace {
class HitFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the HitFilterSet table (anonymous-namespace value type) and its entry functor.
extern void BSTScatterTableKernel_NoOpFunctor_5();

namespace GameScript {
namespace Internal {
class HitRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~HitRegistrationList() {
    kFilters.BSTScatterTableBase_KillTable_5(BSTScatterTableKernel_NoOpFunctor_5, true);
  }
  bool QEmpty() const { return kFilters.QSize() == 0; }
  unsigned int uiRefCount;
  FilterMap kFilters;
};
} // namespace Internal

template <class K, class T, class F>
void GetFromMapCallAndClear(
    BSTHashMap<K, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const K &arKeyToFind, const F &aFunctor);

// src: PC_PDB_2019 0x1412f8b50
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::HitRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::HitRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>
      pvalue;
  if (arMap.GetValue(arKeyToFind, pvalue)) {
    bool bRemove = !pvalue;
    if (!bRemove) {
      aFunctor(pvalue);
      bRemove = pvalue->QEmpty();
    }
    if (bRemove)
      arMap.RemoveAt(arKeyToFind);
  }
}
} // namespace GameScript
}   // namespace f4m_1412f8b50

// @f4 0x1412f8d00
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_6ceeec5bb504410218d413efc75d68ec> >   bgsgamescriptutils.h:335
namespace f4m_1412f8d10 {
// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_6ceeec5bb504410218d413efc75d68ec> >, parameters)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (enum MEM_CONTEXT: MC_VM_SYSTEM)
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12
};

// Thread-local memory context has no shared-map name (etMemContextS, src: PDB 1.10.155).
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (class AutoMemContext: member, constructor, destructor, Enter, Leave)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }

    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (struct BSTScatterTableKernel::AlwaysMatchFunctor)
    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the MagicEffectApplyFilterSet map; the shared map names a COMDAT sibling at 0x1413033c0)
    static void BSTScatterTableKernel_NoOpFunctor_6(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey) const
    {
        const EntryType* pEntry = 0;
        if (apTable)
        {
            const EntryType* pCurr = HashToEntry(apTable, auiHashValue);
            if (pCurr && pCurr->pNext)
            {
                do
                {
                    if (pCurr->QKey() == arKey)
                    {
                        pEntry = pCurr;
                        break;
                    }
                    pCurr = pCurr->pNext;
                } while (pCurr && pCurr != pTerminator);
            }
        }
        return pEntry;
    }

    template <class TCondFunc>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TCondFunc& arFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

namespace GameScript
{
    struct MagicEffectApplyHandleEventVisit;
}

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;
    typedef typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor AlwaysMatchFunctor;

    ~BSTScatterTableBase() { ClearImpl(true); }

    bool GetAtImpl(const KeyType& arKey, ValueType& arValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(arKey), arKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            arValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& arKey)
    {
        AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(arKey), arKey, functor);
    }

    unsigned int QSizeImpl() const { return BSTScatterTableKernel<TTraits>::QSize(); }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

protected:
    // src: PDB 1.10.155 (BSTScatterTableBase<...>::ConditionalRemoveImpl<<lambda_33523c03edf561d6d4bf9c0200219a32> >; no map name)
    void BSTScatterTableBase_ConditionalRemoveImpl_5(const GameScript::MagicEffectApplyHandleEventVisit& aFunctor);

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt, Remove, ConditionalRemove, QSize)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& arKey, typename TTraits::ValueType& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool Remove(const typename TTraits::KeyType& arKey) { return this->RemoveImpl(arKey); }
    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor) { this->BSTScatterTableBase_ConditionalRemoveImpl_5(aFunctor); }
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

class TESObjectREFR;
class EffectSetting;

namespace BSScript
{
    class IVirtualMachine;
    class Object;
}

namespace GameScript
{
    namespace
    {
        class MagicEffectApplyFilterSet;
    }

    // The lambda of GameScript::Internal::MagicEffectApplyRegistrationList::HandleEvent, written out as the closure the compiler generates (its captures),
    // because the checker binds only placeholders.
    // src: PDB 1.10.155 (captures and constructor of <lambda_33523c03edf561d6d4bf9c0200219a32>)
    struct MagicEffectApplyHandleEventVisit
    {
        MagicEffectApplyHandleEventVisit(const TESObjectREFR& _ACaster, const EffectSetting*& _ApEffect, BSScript::IVirtualMachine& _AVM, const TESObjectREFR& _ATarget)
            : aCaster(_ACaster), apEffect(_ApEffect), aVM(_AVM), aTarget(_ATarget)
        {
        }

        const TESObjectREFR& aCaster;
        const EffectSetting*& apEffect;
        BSScript::IVirtualMachine& aVM;
        const TESObjectREFR& aTarget;
    };

    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
            BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
            BSTScatterTableHeapAllocator<
                BSTScatterTableEntry<
                    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                    BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>,
                    BSTScatterTableDefaultKVStorage> >,
            8> > MagicEffectApplyFilterMapBase;

    // src: PDB 1.10.155 (GameScript::CombatEventHandler: pVM at +0x20; the untouched range before it is a gap named by its offset)
    class CombatEventHandler
    {
    public:
        uint8_t unknown000[0x20];
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 20
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (base, RegistrationMap, HandleEvent, QEmpty; size 0x38)
        class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return RegistrationMap.QSize() == 0; }

            void HandleEvent(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget, const TESObjectREFR& aCaster, const EffectSetting* apEffect)
            {
                AutoMemContext memContext(MC_VM_SYSTEM, false, __FILE__, __LINE__);
                RegistrationMap.ConditionalRemove(MagicEffectApplyHandleEventVisit(aCaster, apEffect, aVM, aTarget));
            }

            BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;
        };
    }

    // The lambda of GameScript::CombatEventHandler::ProcessEvent, written out as the closure the compiler generates (its captures and
    // its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (captures of <lambda_6ceeec5bb504410218d413efc75d68ec>)
    struct MagicEffectApplyProcessEventVisit
    {
        void operator()(const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>& apEffectList) const
        {
            apEffectList->HandleEvent(*__this->pVM, rtarget, rcaster, peffect);
        }

        CombatEventHandler* __this;
        const TESObjectREFR& rtarget;
        const TESObjectREFR& rcaster;
        const EffectSetting*& peffect;
    };
}

// The magic-effect-apply filter map's NoOpFunctor shares 0x1413033c0 with a COMDAT sibling, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_6 (src: PDB 1.10.155).
template <>
inline void GameScript::MagicEffectApplyFilterMapBase::ClearImpl(bool abFreeMemory)
{
    KillTable(GameScript::MagicEffectApplyFilterMapBase::BSTScatterTableKernel_NoOpFunctor_6, abFreeMemory);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MagicEffectApplyMap;

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_6ceeec5bb504410218d413efc75d68ec> >, parameters)
void GameScript_GetFromMapCallAndClear_4(MagicEffectApplyMap& arMap, const unsigned __int64& arKeyToFind, const GameScript::MagicEffectApplyProcessEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_1412f8d10

// @f4 0x1412f8ec0
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_72d6bda3dacde3747d0abf0b647580ac> >   bgsgamescriptutils.h:335
namespace f4m_1412f8ed0 {
// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::MagicEffectApplyRegistrationList, <lambda_72d6bda3dacde3747d0abf0b647580ac> >, parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apRhs);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for MagicEffectApplyFilterSet map; the shared map names a COMDAT sibling at 0x1413033c0)
    static void BSTScatterTableKernel_NoOpFunctor_6(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return &apTable[HashToIndex(auiHashValue)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x1412f5160
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return this->QSize(); }

private:
    // src: PC_PDB_2019 0x1412f9d00
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class Object;
}

class TESForm;

namespace GameScript
{
    namespace
    {
        class MagicEffectApplyFilterSet;
    }

    namespace Internal
    {
        // src: PDB 1.10.155 (base, RegistrationMap, RemoveRegistration, QEmpty; size 0x38)
        class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                    unsigned __int64 ahCasterFilter,
                                    const TESForm* apEffectFilter,
                                    bool abMatchFilter);
            bool QEmpty() const { return RegistrationMap.QSize() == 0; }

            BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;  // 08
        };
    }
}

// The magic-effect-apply filter map's NoOpFunctor shares 0x1413033c0 with a COMDAT sibling, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_6 (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_6,
              abFreeMemory);
}

// The lambda of GameScript::Internal::MagicEffectApplyRegistrationList::RemoveRegistration, written out as the closure the compiler generates,
// because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_f35a2c1823659d70a5bfee075af85a75>)
struct MagicEffectApplyListRemoveVisit
{
    unsigned __int64& ahCasterFilter;
    const TESForm*& apEffectFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, GameScript::MagicEffectApplyFilterSet, <lambda_f35a2c1823659d70a5bfee075af85a75> >)
void GameScript_GetFromMapCallAndClear_5(BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arKeyToFind,
                   const MagicEffectApplyListRemoveVisit& aFunctor);

// src: PDB 1.10.155 (GameScript::Internal::MagicEffectApplyRegistrationList::RemoveRegistration; no shared-map name)
inline void GameScript::Internal::MagicEffectApplyRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                                                                       unsigned __int64 ahCasterFilter,
                                                                                       const TESForm* apEffectFilter,
                                                                                       bool abMatchFilter)
{
    const MagicEffectApplyListRemoveVisit visit = { ahCasterFilter, apEffectFilter, abMatchFilter };
    GameScript_GetFromMapCallAndClear_5(RegistrationMap, apObjToUnregister, visit);
}

// The lambda of GameScript::CombatEventHandler::UnregisterForMagicEffectApplyEvent, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_72d6bda3dacde3747d0abf0b647580ac>)
struct UnregisterForMagicEffectApplyVisit
{
    // src: PDB 1.10.155 (<lambda_72d6bda3dacde3747d0abf0b647580ac>::operator(); no shared-map name)
    void lambda_72d6bda3_op_call(const BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>& apEffectList) const
    {
        apEffectList->RemoveRegistration(apObject, ahCasterFilter, apEffectFilter, abMatchFilter);
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
    unsigned __int64& ahCasterFilter;
    const TESForm*& apEffectFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::MagicEffectApplyRegistrationList, <lambda_72d6bda3dacde3747d0abf0b647580ac> >)
void GameScript_GetFromMapCallAndClear_6(BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const unsigned __int64& arKeyToFind,
                   const UnregisterForMagicEffectApplyVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor.lambda_72d6bda3_op_call(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
}   // namespace f4m_1412f8ed0

// @f4 0x1412f9050
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,std::function<void __cdecl(BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistration   bgsgamescriptutils.h:335
namespace f4m_1412f9060 {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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


template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int uiHash, const key_type& kKey, F& rFunctor);

    // KillTable<> placeholder (only the MagicEffectApplyFilterSet instantiation is called here).
    void BSTScatterTableBase_KillTable_6(void (*apfnDestroy)(), bool abFree);

    bool RemoveAt(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        AlwaysMatchFunctor kMatch;
        return ConditionalRemoveAt(this->pEntries, uiHash, kKey, kMatch);
    }
};

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      Release(pObject);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.pObject != pObject) {
      T *pOld = pObject;
      T *pNew = rhs.pObject;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pObject = pNew;
      if (pOld)
        Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }
  T *pObject;

private:
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(reinterpret_cast<long *>(&apObject->uiRefCount));
    return apObject;
  }
  static __forceinline void Release(T *apObject) {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&apObject->uiRefCount)) == 0) {
      apObject->~T();
      MemoryManager::GetSingleton().Deallocate(apObject, false);
    }
  }
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace {
class MagicEffectApplyFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the MagicEffectApplyFilterSet table (anonymous-namespace value type) and its entry functor.
extern void BSTScatterTableKernel_NoOpFunctor_6();

namespace GameScript {
namespace Internal {
class MagicEffectApplyRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~MagicEffectApplyRegistrationList() {
    kFilters.BSTScatterTableBase_KillTable_6(BSTScatterTableKernel_NoOpFunctor_6, true);
  }
  bool QEmpty() const { return kFilters.QSize() == 0; }
  unsigned int uiRefCount;
  FilterMap kFilters;
};
} // namespace Internal

template <class K, class T, class F>
void GetFromMapCallAndClear(
    BSTHashMap<K, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const K &arKeyToFind, const F &aFunctor);

// src: PC_PDB_2019 0x1412f9060
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::MagicEffectApplyRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>
      pvalue;
  if (arMap.GetValue(arKeyToFind, pvalue)) {
    bool bRemove = !pvalue;
    if (!bRemove) {
      aFunctor(pvalue);
      bRemove = pvalue->QEmpty();
    }
    if (bRemove)
      arMap.RemoveAt(arKeyToFind);
  }
}
} // namespace GameScript
}   // namespace f4m_1412f9060

// @f4 0x1412f9210
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::RadiationDamageRegistrationList,<lambda_898abd2961a84fe7b4220d0b27c32717> >   bgsgamescriptutils.h:335
namespace f4m_1412f9220 {
// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp

class TESObjectREFR;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the game's delete (kept copy 0x140003110): the block goes back to the memory manager
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // the CRC of one value
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// objects that count the references held to them
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// the reference count policy of BSTSmartPointer: the object carries the count itself
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// a smart pointer to an object that carries its own reference count
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

// the hash is the CRC of the key's raw value
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // matches every entry
    struct AlwaysMatchFunctor
    {
    };

    // the set's NoOpFunctor, which the shared symbol map knows only by its address
    static void BSTScatterTableKernel_NoOpFunctor_4(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    // the entry that holds the key, or null
    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x1412f5250
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHash, const KeyType& aKey, TFunctor& aFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return this->QSize(); }

private:
    // src: PC_PDB_2019 0x1412f9a60
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    unsigned int QSize() const { return this->QSizeImpl(); }
};

template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;

namespace GameScript
{
    namespace Internal
    {
        // the scripts registered for radiation damage on a target (HandleEvent: src: PC_PDB_2019 0x1412efd70)
        class RadiationDamageRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return RegistrationSet.QSize() == 0; }
            void HandleEvent(BSScript::IVirtualMachine& arVM, const TESObjectREFR& arTarget, bool abFlag);

            BSTSet<ScriptObjectPtr, BSTScatterTableDefaultHashPolicy> RegistrationSet;   // 08
        };
    }

    // the script handler that owns the registrations; its virtual machine sits at +0x20, as MenuEventHandler's does
    class CombatEventHandler
    {
    public:
        unsigned char unused000[0x20];
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;   // 20
    };
}

// the registration set's NoOpFunctor is only in the map at its address, so this instance's ClearImpl names it
// BSTScatterTableKernel_NoOpFunctor_4
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<ScriptObjectPtr, ScriptObjectPtr, BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<ScriptObjectPtr>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<ScriptObjectPtr, ScriptObjectPtr, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<ScriptObjectPtr, ScriptObjectPtr, BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<ScriptObjectPtr>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<ScriptObjectPtr, ScriptObjectPtr, BSTSetKeyValuePolicy> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_4,
              abFreeMemory);
}

// the record the flag of the event is read from
struct RadiationDamageRecord
{
    unsigned char unused000[0x8];
    bool bFlag;   // 0x08
};

typedef BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> RadiationDamageRegistrationListPtr;

// the lambda the handler hands on, written as the closure the compiler makes of it: its three captures and its call
// operator, which lets each registered script know of the radiation damage on the target
struct lambda_898abd2961a84fe7b4220d0b27c32717
{
    void operator()(const RadiationDamageRegistrationListPtr& aspList) const
    {
        aspList->HandleEvent(*__this->pVM, *pTarget, __damage->bFlag);
    }

    GameScript::CombatEventHandler* __this;   // 0x00
    const TESObjectREFR* pTarget;             // 0x08
    const RadiationDamageRecord* __damage;    // 0x10
};

namespace GameScript
{
    // looks one value up, lets the functor work on it, and erases the entry when that leaves it empty
    // src: PC_PDB_2019 0x1412f9220
    template <class Key, class Value, class Functor>
    void GetFromMapCallAndClear(BSTHashMap<Key, Value, BSTDefaultScatterTable>& arMap, const Key& arKeyToFind, const Functor& aFunctor)
    {
        Value spObject;
        if (arMap.GetAt(arKeyToFind, spObject))
        {
            // Q14: whether the registration list is null or has no script left, one flag kept for the bytes
            bool bEmpty = !spObject;
            if (!bEmpty)
            {
                aFunctor(spObject);
                bEmpty = spObject->QEmpty();
            }
            if (bEmpty)
                arMap.Remove(arKeyToFind);
        }
    }
}

typedef BSTHashMap<unsigned __int64, RadiationDamageRegistrationListPtr, BSTDefaultScatterTable> RadiationDamageRegistrationMap;

template void GameScript::GetFromMapCallAndClear<unsigned __int64, RadiationDamageRegistrationListPtr, lambda_898abd2961a84fe7b4220d0b27c32717>(RadiationDamageRegistrationMap&,
                                                                                                                                              const unsigned __int64&,
                                                                                                                                              const lambda_898abd2961a84fe7b4220d0b27c32717&);
}   // namespace f4m_1412f9220

// @f4 0x1412f9360
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::RadiationDamageRegistrationList,<lambda_dea6f23cfcc3712a30805b83caa93cdf> >   bgsgamescriptutils.h:335
namespace f4m_1412f9370 {
// twin propagate: copied from matched 0x14133b490 (byte-identical normalised body), references renamed positionally

struct RegistrationSet {
    uint32_t setState;
    uint32_t setCapacity;
    uint32_t setFree;
    uint32_t setPad;
    uint64_t setSentinel;
    uint64_t setPad2;
    void* setEntries;

    bool IsEmpty() const { return setCapacity - setFree == 0; }
};

struct RegList {
    uint32_t refCount;
    uint32_t pad04;
    uint64_t pad08;
    RegistrationSet objects;
};

struct MapEntry {
    uint64_t key;
    RegList* value;
    MapEntry* next;
};

struct RegMap {
    uint32_t state;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0c;
    MapEntry* sentinel;
    uint64_t pad18;
    MapEntry* entries;
};


struct Owner {
    uint64_t pad;
    RegMap map;
};

struct AlwaysMatchFunctor {};

struct Lambda {
    const uint64_t* pKey;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& hash, uint64_t key, uint32_t seed);
}
bool BSTScatterTableKernel_ConditionalRemoveAt(void* set, void* entries, uint32_t hash, const uint64_t* key, AlwaysMatchFunctor& match);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(void* map, void* entries, uint32_t hash, const uint64_t* key, const AlwaysMatchFunctor& match);
void BSTScatterTableBase_KillTable_4(void* set, void (*handler)(), bool flag);
void BSTScatterTableKernel_NoOpFunctor_4();

struct ListRef {
    RegList* ptr;
    ListRef() : ptr(0) {}
    static void Release(RegList* ptr) {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            BSTScatterTableBase_KillTable_4(&ptr->objects, BSTScatterTableKernel_NoOpFunctor_4, true);
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
    ~ListRef() { Release(ptr); }
    void Assign(RegList* value) {
        if (ptr != value) {
            Release(ptr);
            ptr = value;
            if (value)
                _InterlockedIncrement(reinterpret_cast<long*>(&value->refCount));
        }
    }
};

static inline bool GetFromMap(RegMap* map, const uint64_t* arKey, ListRef& out, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, *arKey, 0);
    MapEntry* found = 0;
    if (map->entries) {
        MapEntry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *arKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool result = (found != 0);
    if (result) {
        out.Assign(found->value);
    }
    return result;
}

static inline void RemoveObject(RegistrationSet& objects, const uint64_t& key, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, key, 0);
    AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt(&objects, objects.setEntries, hash, &key, match);
}

// GameScript::GetFromMapCallAndClear, specialized for the menu event handler lambda.
// src: PC_PDB_2019 0x14133b490
void GameScript_GetFromMapCallAndClear_7(Owner* owner, const uint64_t* arKeyToFind, const Lambda* aFunctor)
{
    RegMap* map = &owner->map;
    ListRef list;
    uint32_t h[3];
    if (GetFromMap(map, arKeyToFind, list, h[0])) {
        bool empty = (list.ptr == 0);
        if (!empty) {
            RemoveObject(list.ptr->objects, *aFunctor->pKey, h[1]);
            empty = list.ptr->objects.IsEmpty();
        }
        if (empty) {
            BSCRC32::GenerateCRC(h[2], *arKeyToFind, 0);
            AlwaysMatchFunctor match;
            BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, h[2], arKeyToFind, match);
        }
    }
}
}   // namespace f4m_1412f9370

// @f4 0x1412f94d0
// GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::RadiationDamageRegistrationList,std::function<void __cdecl(BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationLi   bgsgamescriptutils.h:335
namespace f4m_1412f94e0 {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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


template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int uiHash, const key_type& kKey, F& rFunctor);

    // KillTable<> placeholder (only the RadiationDamageFilterSet instantiation is called here).
    void BSTScatterTableBase_KillTable_4(void (*apfnDestroy)(), bool abFree);

    bool RemoveAt(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        AlwaysMatchFunctor kMatch;
        return ConditionalRemoveAt(this->pEntries, uiHash, kKey, kMatch);
    }
};

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      Release(pObject);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.pObject != pObject) {
      T *pOld = pObject;
      T *pNew = rhs.pObject;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pObject = pNew;
      if (pOld)
        Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }
  T *pObject;

private:
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(reinterpret_cast<long *>(&apObject->uiRefCount));
    return apObject;
  }
  static __forceinline void Release(T *apObject) {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&apObject->uiRefCount)) == 0) {
      apObject->~T();
      MemoryManager::GetSingleton().Deallocate(apObject, false);
    }
  }
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace {
class RadiationDamageFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the RadiationDamageFilterSet table (anonymous-namespace value type) and its entry functor.
extern void BSTScatterTableKernel_NoOpFunctor_4();

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<RadiationDamageFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~RadiationDamageRegistrationList() {
    kFilters.BSTScatterTableBase_KillTable_4(BSTScatterTableKernel_NoOpFunctor_4, true);
  }
  bool QEmpty() const { return kFilters.QSize() == 0; }
  unsigned int uiRefCount;
  FilterMap kFilters;
};
} // namespace Internal

template <class K, class T, class F>
void GetFromMapCallAndClear(
    BSTHashMap<K, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const K &arKeyToFind, const F &aFunctor);

// src: PC_PDB_2019 0x1412f94e0
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::RadiationDamageRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::RadiationDamageRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount>
      pvalue;
  if (arMap.GetValue(arKeyToFind, pvalue)) {
    bool bRemove = !pvalue;
    if (!bRemove) {
      aFunctor(pvalue);
      bRemove = pvalue->QEmpty();
    }
    if (bRemove)
      arMap.RemoveAt(arKeyToFind);
  }
}
} // namespace GameScript
}   // namespace f4m_1412f94e0

// @f4 0x1412f9690
// GameScript::HandleChangedMap<BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> >   bgsgamescriptutils.h:439
namespace f4m_1412f96a0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize) throw();
}

void BSTScatterTableBase_KillTable_5(void* apTable, void (*apFunctor)(), bool abFreeMemory) throw();
void BSTScatterTableKernel_NoOpFunctor_5() throw();

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            _InterlockedIncrement(&apObject->uiRefCount);
        }
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pObject != arOther.pObject)
        {
            T* pOld = pObject;
            T* pNew = arOther.pObject;
            RefCount<T>::Acquire(pNew);
            pObject = pNew;
            RefCount<T>::Release(pOld);
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace GameScript
{
namespace Internal
{

class HitRegistrationList
{
public:
    ~HitRegistrationList()
    {
        BSTScatterTableBase_KillTable_5(kRegistrations, &BSTScatterTableKernel_NoOpFunctor_5, true);
    }

    volatile long uiRefCount;
    uint32_t uiReserved;
    void* pOwnerOrLock;
    uint8_t kRegistrations[0x30];
};

}
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount) throw();
    void Deallocate(Entry* apEntries) throw();
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

struct HandleChangeVisitor
{
    uint64_t uiOldHandle;
    uint64_t uiNewHandle;
};

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> RegListPtr;

typedef BSTScatterTableTraits<
    unsigned __int64,
    RegListPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> >,
    8>
    RegListTableTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries) throw();

    const entry_type* FindEntry(const entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        const entry_type* pFound = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                }
                while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAt(key_type aKey, mapped_type& arOut) const
    {
        unsigned int uiHash = hash_policy()(aKey);
        const entry_type* pFound = BSTScatterTableKernel<Traits>::FindEntry(kAllocator.pEntries, uiHash, aKey);
        bool bFound = (pFound != 0);
        if (bFound)
        {
            arOut = pFound->value;
        }
        return bFound;
    }

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

typedef BSTScatterTableBase<RegListTableTraits> RegListTableBase;
typedef BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> RegListEntry;

void UpdateSingleEntry(RegListPtr& arList, uint64_t aOldHandle, uint64_t aNewHandle);
void NotifyHandleChanged(RegListTableBase* apTable, uint64_t aKey, uint64_t aOldHandle, uint64_t aNewHandle);

void BSTScatterTableBase_ForEachImpl(RegListTableBase* apTable, HandleChangeVisitor* apVisitor)
{
    RegListEntry* pEntries = apTable->kAllocator.pEntries;
    if (!pEntries)
        return;

    uint32_t uiCount = apTable->uiSize;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (pEntries[i].pNext != 0)
        {
            UpdateSingleEntry(pEntries[i].value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiOldHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiNewHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiNewHandle, apVisitor->uiOldHandle);
            for (RegListEntry* pChain = pEntries[i].pNext; pChain && pChain != apTable->pSentinel; pChain = pChain->pNext)
            {
                UpdateSingleEntry(pChain->value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
                if (pChain->key == apVisitor->uiOldHandle)
                    NotifyHandleChanged(apTable, pChain->key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            }
        }
    }
}

bool BSTScatterTableKernel_ConditionalRemoveAt_3(RegListTableBase* apTable, RegListEntry* apEntries, unsigned int auiHash, const unsigned __int64* apKey, RegListTableBase::NoOpPreviousValueFunctor* apFunctor)
{
    if (!apEntries)
        return false;

    RegListEntry* pBucket = &apEntries[auiHash & (apTable->uiSize - 1)];
    if (!pBucket->pNext)
        return false;

    RegListEntry* pPrev = 0;
    for (RegListEntry* pCur = pBucket; pCur && pCur != apTable->pSentinel; pPrev = pCur, pCur = pCur->pNext)
    {
        if (pCur->key == *apKey)
        {
            (*apFunctor)(pCur->value);
            pCur->value = RegListPtr();
            if (pPrev)
            {
                pPrev->pNext = pCur->pNext;
                pCur->pNext = 0;
            }
            else if (pCur->pNext != apTable->pSentinel)
            {
                RegListEntry* pNext = pCur->pNext;
                memcpy_s(pCur, sizeof(RegListEntry), pNext, sizeof(RegListEntry));
                pNext->pNext = 0;
            }
            else
            {
                pCur->pNext = 0;
            }
            ++apTable->uiFreeCount;
            return true;
        }
    }
    return false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable;

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    virtual ~BSTHashMap();
    RegListTableBase kTable;
};

namespace GameScript
{

// src: PC_PDB_2019 0x1412f96a0
template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& aMapToAdjust);

template <>
void HandleChangedMap<RegListPtr>(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, RegListPtr, BSTDefaultScatterTable>& aMapToAdjust)
{
    RegListTableBase& rTable = aMapToAdjust.kTable;
    HandleChangeVisitor kVisitor = { aOldHandle, aNewHandle };
    BSTScatterTableBase_ForEachImpl(&rTable, &kVisitor);

    RegListPtr splistToMove;
    if (rTable.GetAt(aOldHandle, splistToMove))
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<unsigned __int64>()(aOldHandle);
        RegListTableBase::NoOpPreviousValueFunctor kRemoveFunctor;
        BSTScatterTableKernel_ConditionalRemoveAt_3(&rTable, rTable.kAllocator.pEntries, uiHash, &aOldHandle, &kRemoveFunctor);
        if (splistToMove)
        {
            rTable.SetAt(aNewHandle, splistToMove);
        }
    }
}


}
}   // namespace f4m_1412f96a0

// @f4 0x1412f9840
// GameScript::HandleChangedMap<BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> >   bgsgamescriptutils.h:439
namespace f4m_1412f9850 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize);
}

void BSTScatterTableBase_KillTable_6(void* apTable, void (*apFunctor)(), bool abFreeMemory);
void BSTScatterTableKernel_NoOpFunctor_6();

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            _InterlockedIncrement(&apObject->uiRefCount);
        }
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pObject != arOther.pObject)
        {
            T* pOld = pObject;
            T* pNew = arOther.pObject;
            RefCount<T>::Acquire(pNew);
            pObject = pNew;
            RefCount<T>::Release(pOld);
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace GameScript
{
namespace Internal
{

class MagicEffectApplyRegistrationList
{
public:
    ~MagicEffectApplyRegistrationList()
    {
        BSTScatterTableBase_KillTable_6(kRegistrations, &BSTScatterTableKernel_NoOpFunctor_6, true);
    }

    volatile long uiRefCount;
    uint32_t uiReserved;
    void* pOwnerOrLock;
    uint8_t kRegistrations[0x30];
};

}
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount);
    void Deallocate(Entry* apEntries);
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

struct HandleChangeVisitor
{
    uint64_t uiOldHandle;
    uint64_t uiNewHandle;
};

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> RegListPtr;

typedef BSTScatterTableTraits<
    unsigned __int64,
    RegListPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> >,
    8>
    RegListTableTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries);

    const entry_type* FindEntry(const entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        const entry_type* pFound = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                }
                while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAt(key_type aKey, mapped_type& arOut) const
    {
        unsigned int uiHash = hash_policy()(aKey);
        const entry_type* pFound = BSTScatterTableKernel<Traits>::FindEntry(kAllocator.pEntries, uiHash, aKey);
        bool bFound = (pFound != 0);
        if (bFound)
        {
            arOut = pFound->value;
        }
        return bFound;
    }

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

typedef BSTScatterTableBase<RegListTableTraits> RegListTableBase;
typedef BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> RegListEntry;

void UpdateSingleEntry(RegListPtr& arList, uint64_t aOldHandle, uint64_t aNewHandle);
void NotifyHandleChanged(RegListTableBase* apTable, uint64_t aKey, uint64_t aOldHandle, uint64_t aNewHandle);

void BSTScatterTableBase_ForEachImpl_2(RegListTableBase* apTable, HandleChangeVisitor* apVisitor)
{
    RegListEntry* pEntries = apTable->kAllocator.pEntries;
    if (!pEntries)
        return;

    uint32_t uiCount = apTable->uiSize;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (pEntries[i].pNext != 0)
        {
            UpdateSingleEntry(pEntries[i].value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiOldHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiNewHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiNewHandle, apVisitor->uiOldHandle);
            for (RegListEntry* pChain = pEntries[i].pNext; pChain && pChain != apTable->pSentinel; pChain = pChain->pNext)
            {
                UpdateSingleEntry(pChain->value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
                if (pChain->key == apVisitor->uiOldHandle)
                    NotifyHandleChanged(apTable, pChain->key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            }
        }
    }
}

bool BSTScatterTableKernel_ConditionalRemoveAt_4(RegListTableBase* apTable, RegListEntry* apEntries, unsigned int auiHash, const unsigned __int64* apKey, RegListTableBase::NoOpPreviousValueFunctor* apFunctor)
{
    if (!apEntries)
        return false;

    RegListEntry* pBucket = &apEntries[auiHash & (apTable->uiSize - 1)];
    if (!pBucket->pNext)
        return false;

    RegListEntry* pPrev = 0;
    for (RegListEntry* pCur = pBucket; pCur && pCur != apTable->pSentinel; pPrev = pCur, pCur = pCur->pNext)
    {
        if (pCur->key == *apKey)
        {
            (*apFunctor)(pCur->value);
            pCur->value = RegListPtr();
            if (pPrev)
            {
                pPrev->pNext = pCur->pNext;
                pCur->pNext = 0;
            }
            else if (pCur->pNext != apTable->pSentinel)
            {
                RegListEntry* pNext = pCur->pNext;
                memcpy_s(pCur, sizeof(RegListEntry), pNext, sizeof(RegListEntry));
                pNext->pNext = 0;
            }
            else
            {
                pCur->pNext = 0;
            }
            ++apTable->uiFreeCount;
            return true;
        }
    }
    return false;
}

template <class Key, class Value>
class BSTDefaultScatterTable;

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    virtual ~BSTHashMap();
    RegListTableBase kTable;
};

namespace GameScript
{

// src: PC_PDB_2019 0x1412f9850
template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& aMapToAdjust)
{
    RegListTableBase& rTable = aMapToAdjust.kTable;
    HandleChangeVisitor kVisitor = { aOldHandle, aNewHandle };
    BSTScatterTableBase_ForEachImpl_2(&rTable, &kVisitor);

    T splistToMove;
    if (rTable.GetAt(aOldHandle, splistToMove))
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<unsigned __int64>()(aOldHandle);
        RegListTableBase::NoOpPreviousValueFunctor kRemoveFunctor;
        BSTScatterTableKernel_ConditionalRemoveAt_4(&rTable, rTable.kAllocator.pEntries, uiHash, &aOldHandle, &kRemoveFunctor);
        if (splistToMove)
        {
            rTable.SetAt(aNewHandle, splistToMove);
        }
    }
}

template void HandleChangedMap<RegListPtr>(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, RegListPtr, BSTDefaultScatterTable>& aMapToAdjust);

}
}   // namespace f4m_1412f9850

// @f4 0x1412fa730
// GameScript::LoadMap<unsigned __int64,GameScript::Internal::HitRegistrationList,<lambda_f23f4b21db41f4456935e4761e2e3cbc> >   bgsgamescriptutils.h:221
namespace f4m_1412fa740 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BSStorage;

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// @f4-second-body 0x141300020
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    if (arOther.pPtr != pPtr) {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
        pPtr = pNew;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b51c;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b51c)) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit (rsp+0x40)
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

// @f4-second-body 0x1412fc550
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, pEntry->kKey, 0);
        entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
            pHome->pNext = pNew;
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

protected:
    void ReserveImpl(uint32_t auiCount);

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the two calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit (rsp+0x38)
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

struct Unknown1412f9b80Entry;
class Unknown1412f9b80SharedPtr;
void BSTScatterTableKernel_NoOpFunctor_5(Unknown1412f9b80Entry* apEntry, Unknown1412f9b80SharedPtr* apValue);

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class Unknown1412f9b80Table {
public:
    Unknown1412f9b80Table() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b51c), pEntries(0) {}
    void Clear(void (*apFunction)(Unknown1412f9b80Entry*, Unknown1412f9b80SharedPtr*), bool abFree);
    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* unk18;
    Unknown1412f9b80Entry* pEntries;
};

// Q14: stand-in for that hash map
class FilterSetMap {
public:
    ~FilterSetMap() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_5, true); }
    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    Unknown1412f9b80Table kTable;
};

// Q14: stand-in for the key-loading closure LoadMap is given by HitRegistrationList::Load
struct LoadObjectFunctor {
    LoadObjectFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

// Q14: noalias on this out-of-line callee is shaping. The game's compiler knew the callee does not keep the address of
// entryValid, so it stores entryValid = true after the key reader's vtable load, right before the call. Without it
// Visual C++ 2012 places that store before the vtable load.
__declspec(noalias) bool GameScript_LoadMap_4(FilterSetMap& aMapToLoad, const LoadObjectFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid);

namespace GameScript {
namespace Internal {
class HitRegistrationList {
public:
    HitRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IHandleReaderWriter& arHandleReaderWriter,
        const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadMap_4(kMap, LoadObjectFunctor(arStorage, arSaveLoadInterface), arSaveLoadInterface, arHandleReaderWriter, arStorage,
            arDataValid);
    }

    uint32_t uiRefCount;
    FilterSetMap kMap;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412fa740
bool GameScript_LoadMap(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage,
    bool& arDataValid)
{
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    unsigned __int64 key;
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::HitRegistrationList* pnewValue = new GameScript::Internal::HitRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->kMap.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_1412fa740

// @f4 0x1412fa9f0
// GameScript::LoadMap<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_f23f4b21db41f4456935e4761e2e3cbc> >   bgsgamescriptutils.h:221
namespace f4m_1412faa00 {
class BSStorage;

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// @f4-second-body 0x141300020
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    if (arOther.pPtr != pPtr) {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
        pPtr = pNew;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b520;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b520)) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit (rsp+0x40)
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

// @f4-second-body 0x1412fc550
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, pEntry->kKey, 0);
        entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
            pHome->pNext = pNew;
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

protected:
    void ReserveImpl(uint32_t auiCount);

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the two calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit (rsp+0x38)
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

struct Unknown1412f9d00Entry;
class Unknown1412f9d00SharedPtr;
void BSTScatterTableKernel_NoOpFunctor_6(Unknown1412f9d00Entry* apEntry, Unknown1412f9d00SharedPtr* apValue);

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class Unknown1412f9d00Table {
public:
    Unknown1412f9d00Table() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b520), pEntries(0) {}
    void Clear(void (*apFunction)(Unknown1412f9d00Entry*, Unknown1412f9d00SharedPtr*), bool abFree);
    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* unk18;
    Unknown1412f9d00Entry* pEntries;
};

// Q14: stand-in for that hash map
class FilterSetMap {
public:
    ~FilterSetMap() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_6, true); }
    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    Unknown1412f9d00Table kTable;
};

// Q14: stand-in for the key-loading closure LoadMap is given by MagicEffectApplyRegistrationList::Load
struct LoadObjectFunctor {
    LoadObjectFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

// Q14: noalias on this out-of-line callee is shaping. The game's compiler knew the callee does not keep the address of
// entryValid, so it stores entryValid = true after the key reader's vtable load, right before the call. Without it
// Visual C++ 2012 places that store before the vtable load.
__declspec(noalias) bool GameScript_LoadMap_5(FilterSetMap& aMapToLoad, const LoadObjectFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid);

namespace GameScript {
namespace Internal {
class MagicEffectApplyRegistrationList {
public:
    MagicEffectApplyRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IHandleReaderWriter& arHandleReaderWriter,
        const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadMap_5(kMap, LoadObjectFunctor(arStorage, arSaveLoadInterface), arSaveLoadInterface, arHandleReaderWriter, arStorage,
            arDataValid);
    }

    uint32_t uiRefCount;
    FilterSetMap kMap;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412faa00
bool GameScript_LoadMap_2(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage,
    bool& arDataValid)
{
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    unsigned __int64 key;
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::MagicEffectApplyRegistrationList* pnewValue = new GameScript::Internal::MagicEffectApplyRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->kMap.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_1412faa00

// @f4 0x1412fcbe0
// GameScript::`anonymous namespace'::UnregisterForAllEvents<GameScript::Internal::HitRegistrationList>   bgsgamescriptcombateventhandler.cpp:214
namespace f4m_1412fcbf0 {
void BSTScatterTableEntry_dtor(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								BSTScatterTableEntry_dtor(pEntry);
							}
							else
							{
								BSTScatterTableEntry_dtor(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class HitRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~HitRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> HitFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_5(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void BSTScatterTableBase_KillTable_5(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::HitRegistrationList::~HitRegistrationList()
{
	BSTScatterTableBase_KillTable_5(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_5, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList>, BSTDefaultScatterTable> HitMap_t;

struct RemoveObjectClosure_1412fcbf0
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void BSTScatterTableBase_ConditionalRemoveImpl_6(HitMap_t::TableType* apTable, const RemoveObjectClosure_1412fcbf0& arFunctor);

// src: PC_PDB_2019 0x1412fcbf0
void GameScript_UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, HitMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::HitRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure_1412fcbf0 kFunctor = { &apObject };
		BSTScatterTableBase_ConditionalRemoveImpl_6(&arMap.kTable, kFunctor);
	}
}
}   // namespace f4m_1412fcbf0

// @f4 0x1412fcd50
// GameScript::`anonymous namespace'::UnregisterForAllEvents<GameScript::Internal::MagicEffectApplyRegistrationList>   bgsgamescriptcombateventhandler.cpp:214
namespace f4m_1412fcd60 {
void BSTScatterTableEntry_dtor_2(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								BSTScatterTableEntry_dtor_2(pEntry);
							}
							else
							{
								BSTScatterTableEntry_dtor_2(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~MagicEffectApplyRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> MagicEffectApplyFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_6(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void BSTScatterTableBase_KillTable_6(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::MagicEffectApplyRegistrationList::~MagicEffectApplyRegistrationList()
{
	BSTScatterTableBase_KillTable_6(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_6, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList>, BSTDefaultScatterTable> MagicEffectApplyMap_t;

struct RemoveObjectClosure_1412fcd60
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void BSTScatterTableBase_ConditionalRemoveImpl_7(MagicEffectApplyMap_t::TableType* apTable, const RemoveObjectClosure_1412fcd60& arFunctor);

// src: PC_PDB_2019 0x1412fcd60
void GameScript_UnregisterForAllEvents_2(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, MagicEffectApplyMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure_1412fcd60 kFunctor = { &apObject };
		BSTScatterTableBase_ConditionalRemoveImpl_7(&arMap.kTable, kFunctor);
	}
}
}   // namespace f4m_1412fcd60

// @f4 0x1412fcec0
// GameScript::`anonymous namespace'::UnregisterForAllEvents<GameScript::Internal::RadiationDamageRegistrationList>   bgsgamescriptcombateventhandler.cpp:214
namespace f4m_1412fced0 {
void BSTScatterTableEntry_dtor_3(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								BSTScatterTableEntry_dtor_3(pEntry);
							}
							else
							{
								BSTScatterTableEntry_dtor_3(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class RadiationDamageRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~RadiationDamageRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> RadiationDamageFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_4(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void BSTScatterTableBase_KillTable_4(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::RadiationDamageRegistrationList::~RadiationDamageRegistrationList()
{
	BSTScatterTableBase_KillTable_4(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_4, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadiationDamageMap_t;

struct RemoveObjectClosure_1412fced0
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void BSTScatterTableBase_ConditionalRemoveImpl_8(RadiationDamageMap_t::TableType* apTable, const RemoveObjectClosure_1412fced0& arFunctor);

// src: PC_PDB_2019 0x1412fced0
void GameScript_UnregisterForAllEvents_3(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, RadiationDamageMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure_1412fced0 kFunctor = { &apObject };
		BSTScatterTableBase_ConditionalRemoveImpl_8(&arMap.kTable, kFunctor);
	}
}
}   // namespace f4m_1412fced0

// @f4 0x1412ff860
// GameScript::DispatchAndClean<GameScript::Internal::RadiationDamageRegistrationList>::~DispatchAndClean<GameScript::Internal::RadiationDamageRegistrationList>   bgsgamescriptutils.h:368
namespace f4m_1412ff870 {
class TESObjectREFRDef {
public:
    class IAliasFunctor {
    public:
        __forceinline virtual ~IAliasFunctor() {}
        virtual bool operator()(void* alias) = 0;
    };
};

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}

template <class List>
class DispatchAndClean : public TESObjectREFRDef::IAliasFunctor {
public:
    __forceinline virtual ~DispatchAndClean() {}
    virtual bool operator()(void* alias) { return callback(), true; }

    uint64_t unk08;
    uint64_t unk10;
    std::function<void()> callback;
};
}

typedef GameScript::DispatchAndClean<GameScript::Internal::RadiationDamageRegistrationList> RadiationDispatch;

// Destroys the dispatcher (non-deleting).
void GameScript_DispatchAndClean_dtor(RadiationDispatch* dispatch) {
    dispatch->RadiationDispatch::~RadiationDispatch();
}
}   // namespace f4m_1412ff870
