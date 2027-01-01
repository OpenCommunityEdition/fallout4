#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include <ctype.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include <windows.h>
#include <cstdlib>
#include <stddef.h>

// @f4 0x141370c50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141370c60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141370c60

// @f4 0x141370ca0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141370cb0 {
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
}   // namespace f4m_141370cb0

// @f4 0x141370cf0
// <lambda_f2f156f772303af1af513242257046f3>::operator()   bgsbasealias.h:166
namespace f4m_141370d00 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_f2f156f7_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141370d00

// @f4 0x141370d20
// <lambda_f2f156f772303af1af513242257046f3>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_141370d30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_f2f156f7(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141370d30

// @f4 0x141371800
// GameVM::~GameVM   bgsgamevm.cpp:922
namespace f4m_141371810 {
struct Service {
    virtual void Destroy(unsigned flags);
};
struct Runtime;
struct RuntimeMethods {
    void* commands[59];
    void (*UnregisterSink)(Runtime*, void*);
};
struct Runtime {
    RuntimeMethods* methods;
    volatile long references;
    void Release() {
        if (_InterlockedDecrement(&references)==0)
            reinterpret_cast<Service*>(this)->Destroy(1);
    }
};
struct OwnedComponent { void* methods; };
struct GameRuntime {
    void* methods;
    void* callback;
    void* stats;
    void* input;
    void* position;
    void* formDelete;
    void* formRemap;
    void* initScript;
    void* resolveNPC;
    void* uniqueID;
    void* singletonState;
    template<class T> T& Field(size_t offset) {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }
    OwnedComponent& EventSources() { return Field<OwnedComponent>(0x58); }
    Runtime*& ScriptRuntime() { return Field<Runtime*>(0xb0); }
    void*& RuntimeOwner() { return Field<void*>(0xb8); }
    OwnedComponent& Loader() { return Field<OwnedComponent>(0xc8); }
    OwnedComponent& SaveState() { return Field<OwnedComponent>(0xf8); }
    OwnedComponent& Bindings() { return Field<OwnedComponent>(0x130); }
    OwnedComponent& Policy() { return Field<OwnedComponent>(0x1e0); }
    OwnedComponent& HandleMap() { return Field<OwnedComponent>(0x1f8); }
    OwnedComponent& HandleList() { return Field<OwnedComponent>(0x228); }
    OwnedComponent& HandleLock() { return Field<OwnedComponent>(0x260); }
    OwnedComponent& ObjectStore() { return Field<OwnedComponent>(0x288); }
    Runtime*& ScriptStore() { return Field<Runtime*>(0x360); }
    OwnedComponent& Scripts() { return Field<OwnedComponent>(0x368); }
    OwnedComponent& Dispatch() { return Field<OwnedComponent>(0x4f0); }
    OwnedComponent& Deferred() { return Field<OwnedComponent>(0x5f0); }
    OwnedComponent& FreeListsA() { return Field<OwnedComponent>(0x620); }
    OwnedComponent& QueueA() { return Field<OwnedComponent>(0x2638); }
    OwnedComponent& FreeListsB() { return Field<OwnedComponent>(0x2660); }
    OwnedComponent& QueueB() { return Field<OwnedComponent>(0x4678); }
    OwnedComponent& FreeListsC() { return Field<OwnedComponent>(0x46a0); }
    OwnedComponent& QueueC() { return Field<OwnedComponent>(0x66b8); }
    OwnedComponent& FreeListsD() { return Field<OwnedComponent>(0x66e0); }
    OwnedComponent& QueueD() { return Field<OwnedComponent>(0x86f8); }
    OwnedComponent& Pending() { return Field<OwnedComponent>(0x8760); }
};
extern __declspec(thread) int etMemContextS;
extern GameRuntime* DAT_1458d3308;
extern void* DAT_142d92738[];
extern void* DAT_142d92778[];
extern void* DAT_142d92758[];
extern void* DAT_142d92790[];
extern void* DAT_142d927a8[];
extern void* DAT_142d927c0[];
extern void* DAT_142d927d8[];
extern void* DAT_142d927f0[];
extern void* DAT_142d92808[];
extern void* DAT_142d92820[];
extern void* DAT_142d92668[];
extern void* DAT_142d924a8[];
extern void* DAT_142d92298[];
extern void* DAT_142d92650[];
extern void* DAT_142d92638[];
extern void* DAT_142d92620[];
extern void* DAT_142d92608[];
extern void* DAT_142d925f0[];
extern void* DAT_142c55790[];
extern void* DAT_142d925d8[];
extern void* DAT_142d925c0[];
extern Service* DAT_145add3d0;
extern Service* DAT_145add3c8;
extern Service* DAT_1459da230;
extern Service* DAT_145add3c0;
extern Service* DAT_145add090;
extern Service* DAT_145adcf00;
extern Service* DAT_1459da228;
extern Service* DAT_145adcde0;
extern Service* DAT_145adcc80;
extern Service* DAT_1459da220;
extern Service* DAT_145adccc0;
extern Service* DAT_145adcbb0;
extern Service* DAT_145add3b8;
void GameVM_DropAllRunningData(void*);
void GameVM_UnregisterForAllGameEvents(void*);
void TESObjectREFR_Events_UnregisterForInitScript(void*);
void TESObjectREFR_Events_UnregisterForFormIDRemap(void*);
void GameScript_CleanupAllBindings(void*);
void BSTScatterTableBase_dtor(void*);
void BSTCommonLLMessageQueue_dtor(void*);
void GameScript_SavePatcher_dtor(void*);
void GameScript_Profiler_dtor(void*);
void GameScript_FragmentSystem_dtor(void*);
void GameScript_ObjectBindPolicy_dtor(void*);
void BSTScatterTableBase_dtor_2(void*);
void BSTScatterTableBase_dtor_3(void*);
void BSTScatterTableBase_dtor_4(void*);
void GameScript_Logger_dtor(void*);
void BSScript_CompiledScriptLoader_dtor(void*);
void BSScript_SimpleAllocMemoryPagePolicy_dtor(void*);
void BSTEventSource_dtor(void*);
void BSScript_IStackCallbackSaveInterface_dtor(void*);
void BSScript_IClientVM_dtor(void*);

struct AllocationContext {
    int previous;
    void Enter() { previous=etMemContextS; etMemContextS=18; }
    void Leave() { etMemContextS=previous; }
};
static inline void DestroyService(Service*& service) {
    if (service) {
        service->Destroy(0);
        service=0;
    }
}
void GameVM_dtor(GameRuntime* vm) {
    vm->methods=DAT_142d92738;
    vm->callback=DAT_142d92758;
    vm->stats=DAT_142d92778;
    vm->input=DAT_142d92790;
    vm->position=DAT_142d927a8;
    vm->formDelete=DAT_142d927c0;
    vm->formRemap=DAT_142d927d8;
    vm->initScript=DAT_142d927f0;
    vm->resolveNPC=DAT_142d92808;
    vm->uniqueID=DAT_142d92820;

    AllocationContext context;
    context.Enter();
    GameVM_DropAllRunningData(vm);
    GameVM_UnregisterForAllGameEvents(vm);
    vm->ScriptRuntime()->methods->UnregisterSink(vm->ScriptRuntime(),&vm->stats);
    TESObjectREFR_Events_UnregisterForInitScript(&vm->initScript);
    TESObjectREFR_Events_UnregisterForFormIDRemap(&vm->formRemap);
    DestroyService(DAT_145add3d0);
    DestroyService(DAT_145add3c8);
    DestroyService(DAT_1459da230);
    DestroyService(DAT_145add3c0);
    DestroyService(DAT_145add090);
    DestroyService(DAT_145adcf00);
    DestroyService(DAT_1459da228);
    DestroyService(DAT_145adcde0);
    DestroyService(DAT_145adcc80);
    DestroyService(DAT_1459da220);
    DestroyService(DAT_145adccc0);
    DestroyService(DAT_145adcbb0);
    DestroyService(DAT_145add3b8);

    GameScript_CleanupAllBindings(&vm->ScriptRuntime());
    Runtime*& slot = vm->ScriptRuntime();
    vm->RuntimeOwner() = 0;
    if (Runtime* released = slot) { slot = 0; released->Release(); }
    context.Leave();
    BSTScatterTableBase_dtor(&vm->Pending());
    BSTCommonLLMessageQueue_dtor(&vm->QueueD());
    vm->FreeListsD().methods=DAT_142d92668;
    BSTCommonLLMessageQueue_dtor(&vm->QueueC());
    vm->FreeListsC().methods=DAT_142d92668;
    BSTCommonLLMessageQueue_dtor(&vm->QueueB());
    vm->FreeListsB().methods=DAT_142d92668;
    BSTCommonLLMessageQueue_dtor(&vm->QueueA());
    vm->FreeListsA().methods=DAT_142d92668;

    GameScript_SavePatcher_dtor(&vm->Deferred());
    GameScript_Profiler_dtor(&vm->Dispatch());
    GameScript_FragmentSystem_dtor(&vm->Scripts());
    if(vm->ScriptStore()) vm->ScriptStore()->Release();
    GameScript_ObjectBindPolicy_dtor(&vm->ObjectStore());
    vm->Policy().methods=DAT_142d924a8;
    BSTScatterTableBase_dtor_2(&vm->HandleLock());
    BSTScatterTableBase_dtor_3(&vm->HandleList());
    BSTScatterTableBase_dtor_4(&vm->HandleMap());
    vm->Policy().methods=DAT_142d92298;
    GameScript_Logger_dtor(&vm->Bindings());
    BSScript_CompiledScriptLoader_dtor(&vm->SaveState());
    BSScript_SimpleAllocMemoryPagePolicy_dtor(&vm->Loader());
    if(vm->ScriptRuntime()) vm->ScriptRuntime()->Release();
    BSTEventSource_dtor(&vm->EventSources());
    vm->uniqueID=DAT_142d92650;
    vm->resolveNPC=DAT_142d92638;
    vm->initScript=DAT_142d92620;
    vm->formRemap=DAT_142d92608;
    vm->formDelete=DAT_142d925f0;
    vm->position=DAT_142c55790;
    vm->input=DAT_142d925d8;
    vm->stats=DAT_142d925c0;
    BSScript_IStackCallbackSaveInterface_dtor(&vm->callback);
    BSScript_IClientVM_dtor(vm);
    DAT_1458d3308=0;
}
}   // namespace f4m_141371810

// @f4 0x141371c40
// GameVM::BeginShutdown   bgsgamevm.cpp:962
namespace f4m_141371c50 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct StrRef_1371c50 {
    void* vtbl;
    const char* lit;
    uint64_t bsStr;
};

struct VObj_1371c50 {
    virtual void v0();
    virtual void v8();
    virtual void v10();
    virtual void v18(float f);
    virtual void v20();
    virtual void v28();
    virtual uint8_t v30();
};

struct Obj_1371c50 {
    uint8_t unk00[0xb0];
    VObj_1371c50* vobj;
    uint8_t unkB8[0x130 - 0xb8];
    uint8_t sub130[0x5f8 - 0x130];
    BSSpinLock lock;
    uint8_t flag600;
};

extern float BSPrecisionTimer_fFrequencyMS;
extern float DAT_142c87544;
extern float DAT_143815050;
extern uint8_t DAT_142d8dce0;
extern const char DAT_142d92c70[];

extern "C" int64_t __fastcall BSPrecisionTimer_GetTimer();
extern "C" void __fastcall BSScript_ICachedErrorMessage_ctor(StrRef_1371c50* s);
extern "C" void __fastcall BSFixedString_ctor(uint64_t* bsStr);
extern "C" void __fastcall BSScript_ErrorLogger_PostCachedError(void* sub, StrRef_1371c50* s, uint32_t a3);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* bsStr);
extern "C" void __fastcall BSScript_ICachedErrorMessage_dtor(StrRef_1371c50* s);

void __fastcall target_141371c50(Obj_1371c50* self) {
    {
        LockGuard guard(&self->lock);
        self->flag600 = 1;
    }
    int64_t t0 = BSPrecisionTimer_GetTimer();
    int64_t timeout = static_cast<int64_t>(DAT_142c87544 * BSPrecisionTimer_fFrequencyMS);
    uint8_t logged = 0;
    while (!self->vobj->v30()) {
        if (logged) {
            break;
        }
        self->vobj->v18(DAT_143815050);
        if (BSPrecisionTimer_GetTimer() - t0 > timeout) {
            StrRef_1371c50 s;
            BSScript_ICachedErrorMessage_ctor(&s);
            s.vtbl = &DAT_142d8dce0;
            s.lit = DAT_142d92c70;
            BSFixedString_ctor(&s.bsStr);
            BSScript_ErrorLogger_PostCachedError(self->sub130, &s, 1);
            BSFixedString_dtor(&s.bsStr);
            BSScript_ICachedErrorMessage_dtor(&s);
            logged = 1;
        }
    }
}
}   // namespace f4m_141371c50

// @f4 0x141371d80
// GameVM::PostThreadInit   bgsgamevm.cpp:981
namespace f4m_141371d90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf30;
extern SingletonSource DAT_145add640;
Singleton* GameScript_PathingCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void GameVM_PostThreadInit()
{
    if (!DAT_145adcf30)
        DAT_145adcf30 = GameScript_PathingCallbackMgr_ctor(&DAT_145add640);
}
}   // namespace f4m_141371d90

// @f4 0x141371db0
// GameVM::IsVMFrozen   bgsgamevm.cpp:988
namespace f4m_141371dc0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Object
{
    uint8_t unknown000[0x5f8];
    BSSpinLock lock;
    bool unknown600;
};

bool GameVM_IsVMFrozen(Object* object)
{
    AutoLock guard(object->lock);
    return object->unknown600;
}
}   // namespace f4m_141371dc0

// @f4 0x141371e20
// GameVM::PreSave   bgsgamevm.cpp:995
namespace f4m_141371e30 {
void GameScript_CustomEventHandler_PreSave(char*, char*);
void GameScript_LOSEventHandler_PreSave(char*, char*);
extern char* DAT_1459da228;
extern char* DAT_145adccc0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameVM_PreSave(char* p0)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0xB8));
    char* v2 = DAT_145adccc0;
    GameScript_CustomEventHandler_PreSave(v2, v1);
    char* v4 = *reinterpret_cast<char**>((p0 + 0xB8));
    char* v5 = DAT_1459da228;
    GameScript_LOSEventHandler_PreSave(v5, v4);
}
}   // namespace f4m_141371e30

// @f4 0x141371f80
// GameVM::LoadStackCallback   bgsgamevm.cpp:1035
namespace f4m_141371f90 {
void BaseCallbackAdapter_LoadAndCreate(void*, void*, void*, void*);

void GameVM_LoadStackCallback(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    BaseCallbackAdapter_LoadAndCreate(apArg2, apArg4, apArg3, apArg4);
}
}   // namespace f4m_141371f90

// @f4 0x141371fa0
// GameVM::FinalizeScriptLoad   bgsgamevm.cpp:1042
namespace f4m_141371fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x288];
    unsigned char m288; // +0x288
};

void GameScript_ObjectBindPolicy_ResolveScriptProperties(void*);

void GameVM_FinalizeScriptLoad(Object* apArg1)
{
    GameScript_ObjectBindPolicy_ResolveScriptProperties(&apArg1->m288);
}
}   // namespace f4m_141371fb0

// @f4 0x1413720c0
// GameVM::UpdateGameTime   bgsgamevm.cpp:1074
namespace f4m_1413720d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1413720d0 {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint8_t unk60c[8];
    int32_t val614;
};

extern "C" {
extern void* DAT_1458d0ac0;
float Calendar_GetDaysPassedExact(void* p);
}

void GameVM_UpdateGameTime(Obj_1413720d0* self) {
    LockGuard guard(&self->lock);
    float f = Calendar_GetDaysPassedExact(DAT_1458d0ac0) * 1000.0f;
    self->val614 = static_cast<int32_t>(static_cast<int64_t>(f));
}
}   // namespace f4m_1413720d0

// @f4 0x1413723a0
// GameVM::UpdateTasklets   bgsgamevm.cpp:1146
namespace f4m_1413723b0 {
extern float DAT_143815068;
struct Fader { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Start(float); };
struct Menu {
    char pad[0xb0]; Fader* fader;
    void GameVM_UpdateTasklets(float duration);
};
void Menu::GameVM_UpdateTasklets(float duration) {
    if (fader) fader->Start(duration > 0.0f ? duration : DAT_143815068);
}
}   // namespace f4m_1413723b0

// @f4 0x1413723d0
// GameVM::DispatchRenderSafeCalls   bgsgamevm.cpp:1155
namespace f4m_1413723e0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spin);
extern "C" void GameVM_DispatchFunctors(void* self, void* a, void* b, BSSpinLock* lock, float f);
extern float DAT_143815050;
extern float DAT_142c54428;

struct SpinGuard {
    BSSpinLock* l;
    SpinGuard(BSSpinLock* p) : l(p) { BSSpinLock_Lock(p, 0); }
    ~SpinGuard()
    {
        if (l) {
            l->Unlock();
        }
    }
};

struct Obj {
    char pad0[0x5F8];
    BSSpinLock lockB;
    uint8_t flagB;
    char pad1[0x8720 - 0x601];
    BSSpinLock lockA;
    void* p0;
    void* p1;
};

static inline void Swap(void*& x, void*& y)
{
    void* t = x;
    x = y;
    y = t;
}

void GameVM_DispatchRenderSafeCalls(Obj* self, float f)
{
    BSSpinLock* a = &self->lockA;
    {
        SpinGuard g(a);
        Swap(self->p1, self->p0);
    }
    uint8_t flag;
    {
        SpinGuard g(&self->lockB);
        flag = self->flagB;
    }
    if (!flag) {
        if (!(f > 0.0f))
            f = DAT_142c54428 * DAT_143815050;
        GameVM_DispatchFunctors(self, &self->p0, &self->p1, a, f);
    }
}
}   // namespace f4m_1413723e0

// @f4 0x1413724e0
// GameVM::DispatchPostRenderCalls   bgsgamevm.cpp:1175
namespace f4m_1413724f0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spin);
extern "C" void GameVM_DispatchFunctors(void* self, void* a, void* b, BSSpinLock* lock, float f);
extern float DAT_143815050;
extern float DAT_142c54428;

struct SpinGuard {
    BSSpinLock* l;
    SpinGuard(BSSpinLock* p) : l(p) { BSSpinLock_Lock(p, 0); }
    ~SpinGuard()
    {
        if (l) {
            l->Unlock();
        }
    }
};

struct Obj {
    char pad0[0x5F8];
    BSSpinLock lockB;
    uint8_t flagB;
    char pad1[0x8738 - 0x601];
    BSSpinLock lockA;
    void* p0;
    void* p1;
};

static inline void Swap(void*& x, void*& y)
{
    void* t = x;
    x = y;
    y = t;
}

void GameVM_DispatchPostRenderCalls(Obj* self, float f)
{
    BSSpinLock* a = &self->lockA;
    {
        SpinGuard g(a);
        Swap(self->p1, self->p0);
    }
    uint8_t flag;
    {
        SpinGuard g(&self->lockB);
        flag = self->flagB;
    }
    if (!flag) {
        if (!(f > 0.0f))
            f = DAT_142c54428 * DAT_143815050;
        GameVM_DispatchFunctors(self, &self->p0, &self->p1, a, f);
    }
}
}   // namespace f4m_1413724f0

// @f4 0x1413725f0
// GameVM::ForceFullUpdate   bgsgamevm.cpp:1195
namespace f4m_141372600 {
class BSPrecisionTimer
{
	public:
		static __int64 GetTimer();
};

extern float BSPrecisionTimer_fFrequencyMS;   // timer ticks per millisecond
extern float BSPrecisionTimer_fFrequencyMSRecip;   // milliseconds per timer tick
static const float kfUpdateShare = 0.9f;
static const float kfDispatchShare = 0.05f;

namespace BSScript
{
	class IVirtualMachine
	{
		public:
			virtual ~IVirtualMachine();
			virtual void unk08();
			virtual void unk10();
			virtual void unk18();
			virtual void Update( float afUpdateBudget );   // 20
	};
}

class GameVM
{
	public:
		void ForceFullUpdate( float aTimeInMS );
		void UpdateGameTime();
		void Update( float afBudget );
		void DispatchRenderSafeCalls( float afBudget );
		void DispatchPostRenderCalls( float afBudget );

		uint8_t unk000[0xb0];                  // 000
		BSScript::IVirtualMachine* pImpl;      // 0b0 (BSTSmartPointer<IVirtualMachine>)
};

// src: PC_PDB_2019 0x141372600
void GameVM::ForceFullUpdate( float aTimeInMS )
{
	UpdateGameTime();
	__int64 iStart = BSPrecisionTimer::GetTimer();
	__int64 iDuration = (__int64)( BSPrecisionTimer_fFrequencyMS * aTimeInMS );
	while ( BSPrecisionTimer::GetTimer() - iStart <= iDuration )
	{
		float fRemaining = (float)( iStart + iDuration - BSPrecisionTimer::GetTimer() ) * BSPrecisionTimer_fFrequencyMSRecip;
		float fUpdate = fRemaining * kfUpdateShare;
		float fDispatch = fRemaining * kfDispatchShare;
		Update( fUpdate );
		DispatchRenderSafeCalls( fDispatch );
		DispatchPostRenderCalls( fDispatch );
		pImpl->Update( 0.0f );
	}
}
}   // namespace f4m_141372600

// @f4 0x141372f20
// GameVM::UnregisterForAllEvents   bgsgamevm.cpp:1308
namespace f4m_141372f30 {
void GameScript_AnimCallbackMgr_RemoveAllEvents(char*);
void GameScript_CombatEventHandler_UnregisterForAllHitEvents(char*, char*, char*);
void GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(char*, char*, char*);
void GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(char*, char*);
void GameScript_CustomEventHandler_UnregisterForAllCustomEvents(char*, char*);
void GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents(char*, char*);
void GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters(char*, char*);
void GameScript_LOSEventHandler_UnregisterForAllLOSEvents(char*, char*);
void GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(char*, char*);
void GameScript_MenuEventHandler_UnregisterForLooksMenuEvent(char*, char*);
void GameScript_MenuEventHandler_UnregisterForAllTutorialEvents(char*, char*);
void GameScript_SleepEventHandler_UnregisterObjForEvents(char*, char*);
void GameScript_TeleportEventHandler_UnregisterObjForEvents(char*, char*);
void GameScript_TimerEventHandler_CancelAllTimers(char*, char*);
void GameScript_TimerEventHandler_CancelAllGameTimeTimers(char*, char*);
void GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(char*, char*);
void GameScript_WaitEventHandler_UnregisterObjForEvents(char*, char*);
extern char* DAT_1459da220;
extern char* DAT_1459da228;
extern char* DAT_1459da230;
extern char* DAT_145adc8f8;
extern char* DAT_145adcbb0;
extern char* DAT_145adccc0;
extern char* DAT_145adcde0;
extern char* DAT_145adcf00;
extern char* DAT_145add090;
extern char* DAT_145add3c0;
extern char* DAT_145add3c8;
extern char* DAT_145add3d0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameVM_UnregisterForAllEvents(char* arg0, char* arg1)
{
    char* value1 = DAT_145adc8f8;
    GameScript_AnimCallbackMgr_RemoveAllEvents(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x1E0));
    char* value4 = DAT_145adcbb0;
    char* result5 = (*reinterpret_cast<char* (***)(char*)>((arg0 + 0x1E0)))[6]((arg0 + 0x1E0));
    GameScript_CombatEventHandler_UnregisterForAllHitEvents(value4, arg1, result5);
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x1E0));
    char* value8 = DAT_145adcbb0;
    char* result9 = (*reinterpret_cast<char* (***)(char*)>((arg0 + 0x1E0)))[6]((arg0 + 0x1E0));
    GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(value8, arg1, result9);
    char* value11 = DAT_145adcbb0;
    GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(value11, arg1);
    char* value13 = DAT_145adccc0;
    GameScript_CustomEventHandler_UnregisterForAllCustomEvents(value13, arg1);
    char* value15 = DAT_1459da220;
    GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents(value15, arg1);
    char* value17 = DAT_145adcde0;
    GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters(value17, arg1);
    char* value19 = DAT_1459da228;
    GameScript_LOSEventHandler_UnregisterForAllLOSEvents(value19, arg1);
    char* value21 = DAT_145adcf00;
    GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(value21, arg1);
    char* value23 = DAT_145adcf00;
    GameScript_MenuEventHandler_UnregisterForLooksMenuEvent(value23, arg1);
    char* value25 = DAT_145adcf00;
    GameScript_MenuEventHandler_UnregisterForAllTutorialEvents(value25, arg1);
    char* value27 = DAT_145add090;
    GameScript_SleepEventHandler_UnregisterObjForEvents(value27, arg1);
    char* value29 = DAT_145add3c0;
    GameScript_TeleportEventHandler_UnregisterObjForEvents(value29, arg1);
    char* value31 = DAT_1459da230;
    GameScript_TimerEventHandler_CancelAllTimers(value31, arg1);
    char* value33 = DAT_1459da230;
    GameScript_TimerEventHandler_CancelAllGameTimeTimers(value33, arg1);
    char* value35 = DAT_145add3c8;
    GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(value35, arg1);
    char* value37 = DAT_145add3d0;
    GameScript_WaitEventHandler_UnregisterObjForEvents(value37, arg1);
    char* value39 = *reinterpret_cast<char**>((arg0 + 0xB0));
    char* value40 = *reinterpret_cast<char**>(value39);
    (*reinterpret_cast<void (***)(char*, char*)>(value39))[42](value39, arg1);
}
}   // namespace f4m_141372f30

// @f4 0x141373220
// GameVM::Freeze   bgsgamevm.cpp:1355
namespace f4m_141373230 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, bool initial);

struct Guard {
    BSSpinLock* lock;
    Guard(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, false); }
    ~Guard() {
        if (!lock) return;
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct Owner {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028;
    uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8;
    uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8;
    uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8;
    uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8;
    uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8;
    uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328;
    uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388;
    uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8;
    uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8;
    uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418;
    uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448;
    uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478;
    uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8;
    uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8;
    uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508;
    uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538;
    uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568;
    uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598;
    uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8;
    uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0;
    BSSpinLock lock;
    bool flag;
};

void GameVM_Freeze(Owner* self, bool value)
{
    Guard g(&self->lock);
    self->flag = value;
}
}   // namespace f4m_141373230

// @f4 0x141373290
// GameVM::FreezeAndWait   bgsgamevm.cpp:1362
namespace f4m_1413732a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class BSPrecisionTimer {
public:
    static __int64 GetTimer() throw();
};
extern float BSPrecisionTimer_fFrequencyMS;

struct BSFixedString {
    const char *entry;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
    T message;
    BSFixedString cache;
public:
    explicit CachedErrorMessageImpl(T text) throw() : message(text) {}
    virtual void GetErrorMsg(BSFixedString &) const;
};
}
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
    template <class T> void PostError(T aMessage, Severity aeSeverity) throw() {
        Internal::CachedErrorMessageImpl<T> error(aMessage);
        PostCachedError(error, aeSeverity);
    }
private:
    void PostCachedError(const ICachedErrorMessage &aErrorFunctor, Severity aeSeverity) throw();
};
class IVirtualMachine {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void Update(float afUpdateBudget);
    virtual void vf05();
    virtual bool IsCompletelyFrozen() const;
};
}

class GameVM {
public:
    char pad000[0xb0];
    BSScript::IVirtualMachine *pImpl;
    char pad0b8[0x130 - 0xb8];
    BSScript::ErrorLogger kLogger;
    char pad131[0x5f8 - 0x131];
    BSSpinLock kFreezeLock;
    bool bFrozen;

    void Update(float afUpdateBudgetMS) throw();
    void FreezeAndWait();
};

// src: PC_PDB_2019 0x1413732a0
void GameVM::FreezeAndWait() {
    BSSpinLock &lock = kFreezeLock;
    {
        BSAutoLock<BSSpinLock> autoLock(kFreezeLock);
        bFrozen = true;
    }
    __int64 start = BSPrecisionTimer::GetTimer();
    __int64 timeout = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * 30000.0f);
    bool bTimedOut = false;
    for (;;) {
        bool bVMFrozen = false;
        unsigned thread = GetCurrentThreadId();
        long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&lock.lockCount));
        if (lock.owningThread == thread) {
            _InterlockedIncrement(count);
        } else {
            unsigned spins = 0;
            while (_InterlockedCompareExchange(count, 1, 0)) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            lock.owningThread = thread;
            _mm_mfence();
        }
        if (bFrozen)
            bVMFrozen = pImpl->IsCompletelyFrozen();
        lock.Unlock();
        if (bVMFrozen || bTimedOut)
            break;
        Update(0.0f);
        pImpl->Update(0.0f);
        if (BSPrecisionTimer::GetTimer() - start > timeout) {
            kLogger.PostError("error: VM timed out while waiting to freeze!", BSScript::ErrorLogger::kError);
            bTimedOut = true;
        }
    }
}
}   // namespace f4m_1413732a0

// @f4 0x141373460
// GameVM::IsFrozen   bgsgamevm.cpp:1385
namespace f4m_141373470 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Object
{
    uint8_t unknown000[0x5f8];
    BSSpinLock lock;
    bool unknown600;
};

bool GameVM_IsFrozen(Object* object)
{
    AutoLock guard(object->lock);
    return object->unknown600;
}
}   // namespace f4m_141373470

// @f4 0x1413734d0
// GameVM::IsCompletelyFrozen   bgsgamevm.cpp:1393
namespace f4m_1413734e0 {
struct Object_1413734e0
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
};

struct Holder_1413734e0
{
    uint8_t unk000[0xb0];
    Object_1413734e0* object;    
    uint8_t unk0b8[0x5f8 - 0xb8];
    BSSpinLock lock;             
    uint8_t unk600;              
};

bool GameVM_IsCompletelyFrozen(Holder_1413734e0* holder)
{
    BSSpinLock* lock = &holder->lock;
    bool result = false;

    lock->Lock(0);

    if (holder->unk600 != 0)
    {
        result = holder->object->unk30();
    }

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace f4m_1413734e0

// @f4 0x141373560
// GameVM::ProcessEvent   bgsgamevm.cpp:1406
namespace f4m_141373570 {
struct LockGuard_141373570
{
    BSSpinLock* m_lock;
    LockGuard_141373570(BSSpinLock* a_lock) : m_lock(a_lock)
    {
        m_lock->Lock(0);
    }
    ~LockGuard_141373570()
    {
        if (m_lock)
            m_lock->Unlock();
    }
};

struct S_141373570_Arg
{
    unsigned int m_o0;
    unsigned int m_o4;
};

int GameVM_ProcessEvent(void* a_this, const S_141373570_Arg* a_arg)
{
    bool b1 = a_arg->m_o4 > 100;
    bool b2 = a_arg->m_o0 > 200;
    LockGuard_141373570 guard(reinterpret_cast<BSSpinLock*>(reinterpret_cast<char*>(a_this) + 0x8778));
    unsigned int* flags = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(a_this) + 0x8790);
    if (b1)
        *flags |= 2u;
    else
        *flags &= ~2u;
    if (b2)
        *flags |= 4u;
    else
        *flags &= ~4u;
    return 0;
}
}   // namespace f4m_141373570

// @f4 0x141373600
// GameVM::ProcessEvent   bgsgamevm.cpp:1443
namespace f4m_141373610 {
extern bool DAT_143815110;
extern float DAT_143815080;
struct InputManager;
extern InputManager* DAT_145add3c0;
void GameScript_TeleportEventHandler_PlayerTeleported(InputManager* manager);

struct MenuCursor {
    void GameScript_Profiler_VMPaused(bool show);
};

struct MenuEvent {
    uint32_t type;
    bool handled;
};

struct MenuRoot;
void GameVM_ForceFullUpdate(MenuRoot* root, float delay);

struct MenuEventSink {
    __forceinline MenuCursor* GetCursor() {
        return reinterpret_cast<MenuCursor*>(reinterpret_cast<uint8_t*>(this) + 0x4d0);
    }
    __forceinline MenuRoot* GetRoot() {
        return reinterpret_cast<MenuRoot*>(reinterpret_cast<uint8_t*>(this) - 0x20);
    }

    uint32_t GameVM_ProcessEvent_2(MenuEvent* event);
};

// Shows or hides the cursor for open/close events.
uint32_t MenuEventSink::GameVM_ProcessEvent_2(MenuEvent* event) {
    if (event->type == 0) {
        if (DAT_143815110) {
            MenuCursor* cursor = GetCursor();
            if (cursor) {
                cursor->GameScript_Profiler_VMPaused(true);
            }
        }
    } else if (event->type == 4) {
        if (DAT_143815110) {
            MenuCursor* cursor = GetCursor();
            if (cursor) {
                cursor->GameScript_Profiler_VMPaused(false);
            }
        }
        GameScript_TeleportEventHandler_PlayerTeleported(DAT_145add3c0);
        if (!event->handled) {
            GameVM_ForceFullUpdate(GetRoot(), DAT_143815080);
        }
    }
    return 0;
}
}   // namespace f4m_141373610

// @f4 0x141373690
// GameVM::ProcessEvent   bgsgamevm.cpp:1429
namespace f4m_1413736a0 {
char* GameScript_HandlePolicy_GetHandleForInputEnableLayerID(uint32_t);
void GameVM_ForceReleaseObject(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameVM_ProcessEvent_3(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 != 0xFFFFFFFF) {
        char* result2 = GameScript_HandlePolicy_GetHandleForInputEnableLayerID(value1);
        GameVM_ForceReleaseObject((arg0 - 0x18), result2);
    }
    return 0;
}
}   // namespace f4m_1413736a0

// @f4 0x1413736c0
// GameVM::ProcessEvent   bgsgamevm.cpp:1485
namespace f4m_1413736d0 {
uint64_t GameScript_HandlePolicy_GetHandleForFormID(uint32_t);
uint64_t GameVM_ForceReleaseObject(uint64_t, uint64_t);

uint32_t GameVM_ProcessEvent_4(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = GameScript_HandlePolicy_GetHandleForFormID(value1);
    GameVM_ForceReleaseObject(arg1 - 0x28, callResult1);
    return 0;
}
}   // namespace f4m_1413736d0

// @f4 0x1413736f0
// GameVM::ProcessEvent   bgsgamevm.cpp:1501
namespace f4m_141373700 {
struct Pair_141373700
{
    uint32_t first;  // 0x00
    uint32_t second; // 0x04
};

// The primary base: the first 0x30 bytes.
struct Primary_141373700
{
    virtual void unk00();

    uint8_t unk08[0x28];
};

// The secondary base whose interface the handler implements.
struct Handler_141373700
{
    virtual uint32_t Handle(const Pair_141373700& pair);
};

struct Target_141373700
{
    void GameScript_HandlePolicy_HandleSaveLoadRemap(uint32_t first, uint32_t second);
};

struct Owner_141373700 : Primary_141373700, Handler_141373700
{
    virtual uint32_t Handle(const Pair_141373700& pair);
    void GameVM_HandleIDRemap(uint32_t first, uint32_t second);

    uint8_t          unk038[0x1A8];
    Target_141373700 target;   // 0x1E0
    uint8_t          unk1E1[0x438];
    bool             redirect; // 0x619
};

// Passes the pair on, to the target when redirected and to the owner otherwise.
uint32_t Owner_141373700::Handle(const Pair_141373700& pair)
{
    if (!redirect)
    {
        GameVM_HandleIDRemap(pair.first, pair.second);
        return 0;
    }
    target.GameScript_HandlePolicy_HandleSaveLoadRemap(pair.first, pair.second);
    return 0;
}
}   // namespace f4m_141373700

// @f4 0x141373730
// GameVM::ProcessEvent   bgsgamevm.cpp:1515
namespace f4m_141373740 {
// src: PC_PDB_2019 0x141373740
// GameVM::ProcessEvent: the reference that just received its scripts is turned into a script handle and handed to
// the object bind policy.

enum BSEventNotifyControl
{
    kContinue = 0
};

struct TESInitScriptEvent
{
    TESObjectREFR* hObjectInitialized;   // 0x00
};

template <class T>
class BSTEventSource;

// The virtual machine and the entry at +0x198 that returns its object handle policy.  src: reasoned name
struct IVirtualMachineVtbl
{
    char pad000[0x198];
    void* (*GetObjectHandlePolicy)(void* aThis);
};

struct IVirtualMachine
{
    IVirtualMachineVtbl* vtbl;
};

// The object handle policy and the entry at +0x38 that maps a form type and a reference to a handle.  src: reasoned name
struct IObjectHandlePolicyVtbl
{
    char pad000[0x38];
    unsigned __int64 (*GetHandleForObject)(void* aThis, unsigned int aFormType, TESObjectREFR* aObject);
};

struct IObjectHandlePolicy
{
    IObjectHandlePolicyVtbl* vtbl;
};

namespace GameScript
{
    // The object bind policy; only InitScripts is needed here.  src: reasoned name
    class ObjectBindPolicy
    {
    public:
        void InitScripts(unsigned __int64 aHandle);
    };
}

class GameVM
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESInitScriptEvent const& arEvt, BSTEventSource<TESInitScriptEvent>* apSource);

    char pad008[0x70];                                // 0x08
    IVirtualMachine* pImpl;                           // 0x78
    char pad080[0x1d0];                               // 0x80
    GameScript::ObjectBindPolicy kObjectBindPolicy;   // 0x250
};

BSEventNotifyControl GameVM::ProcessEvent(TESInitScriptEvent const& arEvt, BSTEventSource<TESInitScriptEvent>*)
{
    IVirtualMachine* vm = pImpl;
    IObjectHandlePolicy* handlePolicy = (IObjectHandlePolicy*)vm->vtbl->GetObjectHandlePolicy(vm);
    unsigned __int64 handle = handlePolicy->vtbl->GetHandleForObject(handlePolicy,
        arEvt.hObjectInitialized->cFormType, arEvt.hObjectInitialized);
    kObjectBindPolicy.InitScripts(handle);
    return kContinue;
}
}   // namespace f4m_141373740

// @f4 0x141373790
// GameVM::ProcessEvent   bgsgamevm.cpp:1530
namespace f4m_1413737a0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint64_t);
void GameScript_ObjectBindPolicy_ResolveNPCTemplate(uint64_t, uint64_t);

uint64_t GameVM_ProcessEvent_5(int64_t argument1,uint32_t *argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = TESForm_GetFormByNumericID((uint64_t)(*argument2));

  if ((value1 != 0) && (*(char *)(value1 + 0x1a) == '-')) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x1a0) + 0x38)))((uint64_t)((int64_t *)(argument1 + 0x1a0)), (uint64_t)(0x2d), (uint64_t)(value1));

    GameScript_ObjectBindPolicy_ResolveNPCTemplate((uint64_t)(argument1 + 0x248),(uint64_t)(value2));

  }

  return 0;

}
}   // namespace f4m_1413737a0

// @f4 0x141373920
// GameVM::ForceReleaseObject   bgsgamevm.cpp:1600
namespace f4m_141373930 {
void GameVM_UnregisterForAllEvents_2(char*, char*);
void GameScript_ObjectBindPolicy_HandleObjectDeletion(char*, char*);
void GameScript_CombatEventHandler_ForceReleaseObject(char*, char*);
void GameScript_DistanceEventHandler_ForceReleaseObject(char*, char*);
void GameScript_LOSEventHandler_ForceReleaseObject(char*, char*);
void GameScript_Profiler_UnregisterObjectForProfile(char*, char*);
extern char* DAT_1459da220;
extern char* DAT_1459da228;
extern char* DAT_145adcbb0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameVM_ForceReleaseObject(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1E0));
    char* result2 = (*reinterpret_cast<char* (***)(char*)>((arg0 + 0x1E0)))[6]((arg0 + 0x1E0));
    if (arg1 != result2) {
        GameVM_UnregisterForAllEvents_2(arg0, arg1);
        GameScript_ObjectBindPolicy_HandleObjectDeletion((arg0 + 0x288), arg1);
        char* value5 = DAT_145adcbb0;
        GameScript_CombatEventHandler_ForceReleaseObject(value5, arg1);
        char* value7 = DAT_1459da220;
        GameScript_DistanceEventHandler_ForceReleaseObject(value7, arg1);
        char* value9 = DAT_1459da228;
        GameScript_LOSEventHandler_ForceReleaseObject(value9, arg1);
        GameScript_Profiler_UnregisterObjectForProfile((arg0 + 0x4F0), arg1);
    }
}
}   // namespace f4m_141373930

// @f4 0x1413739b0
// GameVM::StartSaveLoad   bgsgamevm.cpp:1625
namespace f4m_1413739c0 {
struct Member288
{
	char data[0x391];
};

struct Object
{
	char pad00[0x288];
	Member288 k288;
	unsigned char u619;
};
void GameVM_FreezeAndWait(Object* apThis);
void GameScript_ObjectBindPolicy_StartSaveLoad(void* apThis);
void GameVM_UnregisterForAllGameEvents(Object* apThis);

void GameVM_StartSaveLoad(Object* apThis)
{
	GameVM_FreezeAndWait(apThis);
	GameScript_ObjectBindPolicy_StartSaveLoad(&apThis->k288);
	apThis->u619 = 1;
	GameVM_UnregisterForAllGameEvents(apThis);
}
}   // namespace f4m_1413739c0

// @f4 0x1413739f0
// GameVM::EndSaveLoad   bgsgamevm.cpp:1637
namespace f4m_141373a00 {
struct SubObject_141373a00
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
};

struct BigObject_141373a00
{
    uint8_t unk000[0xb8];
    SubObject_141373a00* unkB8;
    uint8_t unkC0[0x120];
    uint8_t unk1e0[0xa8];
    uint8_t unk288[0x370];
    BSSpinLock lock;          
    uint8_t unk600;
    uint8_t unk601[0x18];
    uint8_t unk619;
};

void GameVM_RegisterForAllGameEvents(BigObject_141373a00* object);
void GameScript_HandlePolicy_DropSaveLoadRemapData(void* sub);
void GameScript_ObjectBindPolicy_EndSaveLoad(void* sub);
void GameScript_HandlePolicy_UpdatePersistence(void* sub);

void GameVM_EndSaveLoad(BigObject_141373a00* object)
{
    SubObject_141373a00* sub = object->unkB8;
    if (sub) {
        sub->unk30();
        sub = object->unkB8;
        sub->unk28();
    }

    GameVM_RegisterForAllGameEvents(object);
    object->unk619 = 0;
    GameScript_HandlePolicy_DropSaveLoadRemapData(&object->unk1e0);
    GameScript_ObjectBindPolicy_EndSaveLoad(&object->unk288);
    GameScript_HandlePolicy_UpdatePersistence(&object->unk1e0);

    BSSpinLock* lock = &object->lock;
    lock->Lock(0);
    object->unk600 = 0;
    if (lock)
        lock->Unlock();
}
}   // namespace f4m_141373a00

// @f4 0x141374140
// GameVM::DumpStackFrameToLog   bgsgamevm.cpp:1884
namespace f4m_141374150 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameVM_DumpStackFrameToLog(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xC0));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, char*, char*, uint32_t)>(value1))[2](value1, arg1, arg2, 0);
    }
}
}   // namespace f4m_141374150

// @f4 0x141374160
// GameVM::GetStackFrame   bgsgamevm.cpp:1899
namespace f4m_141374170 {
// Interned-string helpers from BSSmallBlockAllocator/BSFixedString.
// src: BSFixedString
extern "C" void BSFixedString_ctor_2(void** self, const char* text);
extern "C" void BSFixedString_op_assign(void** self, const void* other);

// An interned string: one pointer to a reference-counted block.  src: BSFixedString
struct BSFixedString {
    void* data;  // +0x00

    BSFixedString(const char* text)
    {
        BSFixedString_ctor_2(reinterpret_cast<void**>(this), text);
    }

    BSFixedString& operator=(const BSFixedString& other)
    {
        BSFixedString_op_assign(reinterpret_cast<void**>(this), &other);
        return *this;
    }

    // Constructs an interned string in place.  src: BSFixedString ctor
    static void Construct(void** self, const char* text)
    {
        BSFixedString_ctor_2(self, text);
    }
};

// The handler stored on the owner; the dispatch is its fourth virtual.
// src: reasoned name
struct Handler {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Dispatch(int first, int second, int zero, BSFixedString* name);
};

// The owner of the handler.  src: reasoned name
struct Owner {
    char pad00[0xC0];
    Handler* handler;  // +0xC0
};

// Registers the static's destructor.  src: atexit
extern "C" char atexit_f(void (*destroy)());

// The destructor thunk and the "." literal the static is built from.
// src: reasoned name
extern "C" void QEmptyString_2_destroy_empty();
extern "C" char DAT_142c4bb83[];

// The lazily built static string and its guard.  src: reasoned name
extern "C" void* DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;

// Fills the caller's name from the static "." and forwards the request to the
// owner's handler.  src: reasoned name
void GameVM_GetStackFrame(Owner* self, int first, int second, BSFixedString* name)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString::Construct(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    *name = *reinterpret_cast<BSFixedString*>(&DAT_1458d4170);

    Handler* handler = self->handler;
    if (handler != NULL)
        handler->Dispatch(first, second, 0, name);
}
}   // namespace f4m_141374170

// @f4 0x141374200
// GameVM::DumpPersistenceInformationToLog   bgsgamevm.cpp:1908
namespace f4m_141374210 {
struct BSFixedString_141374210
{
    uint64_t unk00;                       
    uint64_t unk08;                       
};

extern void BSFixedString_ctor(BSFixedString_141374210* str);
extern void BSFixedString_dtor(BSFixedString_141374210* str);

struct LambdaCapture_141374210
{
    uint64_t arg;                         
    void* self;                           
};

struct CachedMessage_141374210
{
    const void* vtable;
    const void* data;
};

union ErrorOrCapture_141374210
{
    CachedMessage_141374210 message;
    LambdaCapture_141374210 capture;
};

union MessageOrString_141374210
{
    struct { uint64_t padding[1]; CachedMessage_141374210 message; } first;
    uint64_t words[4];
};

extern void BSScript_ICachedErrorMessage_ctor(void* message);
extern void BSScript_ErrorLogger_PostCachedError(void* logger, const void* message, int severity);
extern void BSScript_ICachedErrorMessage_dtor(void* message);

extern char DAT_142d8dce0[];
extern char DAT_142d933e0[];

struct TickObject_141374210
{
    virtual void unk00() = 0;             
    virtual void unk08() = 0;             
    virtual void unk10() = 0;             
    virtual void unk18() = 0;             
    virtual void unk20(float dt) = 0;     
};

struct DumpObject_141374210
{
    virtual void unk00() = 0;             
    virtual void unk08() = 0;             
    virtual void unk10() = 0;             
    virtual void unk18() = 0;             
    virtual void unk20(const char* name, uint64_t arg) = 0;  
};

struct StateObject_141374210
{
    virtual void unk00() {}               
    virtual void unk08() {}               
    virtual void unk10() {}               
    virtual void unk18() {}               
    virtual void unk20() {}               
    virtual void unk28() {}               
    virtual uint64_t unk30() { return 0; } 
};

struct ErrorLogger_141374210
{
    uint8_t unk00[0x10];                  
};

struct GameVM_141374210
{
    uint8_t unk00[0xb0];                  
    TickObject_141374210* tickObject;     
    uint8_t unkB8[8];                     
    DumpObject_141374210* dumpObject;     
    uint8_t unkC8[0x68];                  
    ErrorLogger_141374210 logger;         
    uint8_t unk140[0xa0];                 
    StateObject_141374210 stateObject;    
};

extern float BSPrecisionTimer_fFrequencyMS;
extern float DAT_142c87544;
extern const char DAT_142d92e70[];
extern const char DAT_142ca0304[];

extern void GameVM_Freeze(GameVM_141374210* vm, bool freeze);
extern int64_t BSPrecisionTimer_GetTimer();
extern bool GameVM_IsCompletelyFrozen(const GameVM_141374210* vm);
extern void GameVM_Update(GameVM_141374210* vm, float dt);
extern const BSFixedString_141374210& BSFixedString_QEmptyString();

extern void GameScript_AnimCallbackMgr_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_CombatEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, void* extra);
extern void GameScript_CustomEventHandler_DumpPersistenceInformationToLog(void* obj, const char* name, uint64_t arg, const ErrorLogger_141374210& logger);
extern void GameScript_DistanceEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_InventoryEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_LOSEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_MenuEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_SleepEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_TeleportEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_TimerEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_TrackedStatsEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);
extern void GameScript_WaitEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString_141374210& str, const ErrorLogger_141374210& logger);

extern void* DAT_145adc8f8;
extern void* DAT_145adcbb0;
extern void* DAT_145adccc0;
extern void* DAT_1459da220;
extern void* DAT_145adcde0;
extern void* DAT_1459da228;
extern void* DAT_145adcf00;
extern void* DAT_145add090;
extern void* DAT_145add3c0;
extern void* DAT_1459da230;
extern void* DAT_145add3c8;
extern void* DAT_145add3d0;

void GameVM_DumpPersistenceInformationToLog(GameVM_141374210* vm, uint64_t arg)
{
    if (arg == vm->stateObject.unk30())
        return;
    if (!vm->dumpObject)
        return;

    ErrorOrCapture_141374210 errorOrCapture;
    GameVM_Freeze(vm, true);
    int64_t startTime = BSPrecisionTimer_GetTimer();
    int64_t timeout = (int64_t)(DAT_142c87544 * BSPrecisionTimer_fFrequencyMS);
    bool timedOut = false;

    if (!GameVM_IsCompletelyFrozen(vm))
    {
        do
        {
            if (timedOut)
                break;
            GameVM_Update(vm, 0.0f);
            vm->tickObject->unk20(0.0f);
            if (BSPrecisionTimer_GetTimer() - startTime > timeout)
            {
                BSFixedString_141374210 str;
                BSScript_ICachedErrorMessage_ctor(&errorOrCapture.message);
                errorOrCapture.message.vtable = DAT_142d8dce0;
                errorOrCapture.message.data = DAT_142d92e70;
                BSFixedString_ctor(&str);
                BSScript_ErrorLogger_PostCachedError(&vm->logger, &errorOrCapture.message, 2);
                BSFixedString_dtor(&str);
                BSScript_ICachedErrorMessage_dtor(&errorOrCapture.message);
                timedOut = true;
            }
        } while (!GameVM_IsCompletelyFrozen(vm));
        if (timedOut)
            goto skipDumps;
    }

    {
        MessageOrString_141374210 mos;
        errorOrCapture.capture.arg = arg;
        errorOrCapture.capture.self = vm;
        BSScript_ICachedErrorMessage_ctor(&mos.first.message);
        mos.first.message.vtable = DAT_142d933e0;
        mos.first.message.data = &errorOrCapture.capture;
        BSFixedString_ctor((BSFixedString_141374210*)&mos.words[3]);
        BSScript_ErrorLogger_PostCachedError(&vm->logger, &mos.first.message, 0);
        BSFixedString_dtor((BSFixedString_141374210*)&mos.words[3]);
        BSScript_ICachedErrorMessage_dtor(&mos.first.message);
    }

    vm->dumpObject->unk20(DAT_142ca0304, arg);
    void* animMgr = DAT_145adc8f8;
    GameScript_AnimCallbackMgr_DumpEventInformationToLog(animMgr, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* tick = vm->tickObject;
    void* mgr1 = DAT_145adcbb0;
    GameScript_CombatEventHandler_DumpEventInformationToLog(mgr1, DAT_142ca0304, arg, BSFixedString_QEmptyString(), tick);
    GameScript_CustomEventHandler_DumpPersistenceInformationToLog(DAT_145adccc0, DAT_142ca0304, arg, vm->logger);
    void* mgr3 = DAT_1459da220;
    GameScript_DistanceEventHandler_DumpEventInformationToLog(mgr3, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* mgr4 = DAT_145adcde0;
    GameScript_InventoryEventHandler_DumpEventInformationToLog(mgr4, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* mgr5 = DAT_1459da228;
    GameScript_LOSEventHandler_DumpEventInformationToLog(mgr5, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* mgr6 = DAT_145adcf00;
    GameScript_MenuEventHandler_DumpEventInformationToLog(mgr6, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* mgr7 = DAT_145add090;
    GameScript_SleepEventHandler_DumpEventInformationToLog(mgr7, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* mgr8 = DAT_145add3c0;
    GameScript_TeleportEventHandler_DumpEventInformationToLog(mgr8, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* mgr9 = DAT_1459da230;
    GameScript_TimerEventHandler_DumpEventInformationToLog(mgr9, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* mgr10 = DAT_145add3c8;
    GameScript_TrackedStatsEventHandler_DumpEventInformationToLog(mgr10, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);
    void* mgr11 = DAT_145add3d0;
    GameScript_WaitEventHandler_DumpEventInformationToLog(mgr11, DAT_142ca0304, arg, BSFixedString_QEmptyString(), vm->logger);

skipDumps:
    GameVM_Freeze(vm, false);
}
}   // namespace f4m_141374210

// @f4 0x141374810
// GameVM::GetProfiler   bgsgamevm.cpp:2019
namespace f4m_141374820 {
extern uint8_t DAT_143815110;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameVM_GetProfiler(char* arg0)
{
    uint8_t value1 = DAT_143815110;
    if (value1 != 0) {
        return (arg0 + 0x4F0);
    }
    return 0;
}
}   // namespace f4m_141374820

// @f4 0x141374d90
// GameVM::ReloadAllFoundScripts   bgsgamevm.cpp:2142
namespace f4m_141374da0 {
struct Request;
void BSTScatterTableBase_dtor_5(void* member) throw();
void* BSTSingletonImplicit_QInstance() throw();
void ScriptFoundCallback_SwapScriptSet(void* source, Request* request) throw();

extern const int DAT_1436f1284;
extern __declspec(thread) int etMemContextS;

// The part of a request that owns something and is released with it.
struct RequestDetails {
    RequestDetails() throw() : count(0), limit(0), extra(0), source(&DAT_1436f1284), tail(0) {}
    ~RequestDetails() throw() { BSTScatterTableBase_dtor_5(this); }

    uint32_t GetCount() const throw() { return count; }
    uint32_t GetLimit() const throw() { return limit; }

    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t extra;
    const void* source;
    uint64_t unk18;
    uint64_t tail;
};

static bool Same(const uint32_t& a, const uint32_t& b) throw() { return a == b; }
static bool Differ(const uint32_t& a, const uint32_t& b) throw() { return a != b; }

struct Request {
    void* unk00;
    RequestDetails details;
};

// Switches the thread's mode for as long as it lives.
struct ModeScope {
    ModeScope(int mode) throw() : saved(etMemContextS) { etMemContextS = mode; }
    ~ModeScope() throw() { etMemContextS = saved; }

    int saved;
};

struct Worker {
    void GameVM_ReloadAllFoundScripts() throw();
};

void GameVM_ReloadScripts(Worker* worker, Request* request, void* a, void* b, void* c) throw();

// Fills a request from the shared source, with the thread's mode set to 0x12 meanwhile, and runs it when it asks for anything.
void Worker::GameVM_ReloadAllFoundScripts() throw()
{
    ModeScope scope(0x12);
    Request request;
    ScriptFoundCallback_SwapScriptSet(BSTSingletonImplicit_QInstance(), &request);
    if (request.details.count - request.details.limit != 0) {
        GameVM_ReloadScripts(this, &request, 0, 0, 0);
    }
}
}   // namespace f4m_141374da0

// @f4 0x141374e50
// GameVM::GetCurrentVMTime   bgsgamevm.cpp:2156
namespace f4m_141374e60 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_141374e60 {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint32_t val60c;
};

uint32_t GameVM_GetCurrentVMTime(Obj_141374e60* self) {
    LockGuard guard(&self->lock);
    return self->val60c;
}
}   // namespace f4m_141374e60

// @f4 0x141374ec0
// GameVM::GetCurrentVMMenuModeTime   bgsgamevm.cpp:2164
namespace f4m_141374ed0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_141374ed0 {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint32_t unk60c;
    uint32_t val610;
};

uint32_t GameVM_GetCurrentVMMenuModeTime(Obj_141374ed0* self) {
    LockGuard guard(&self->lock);
    return self->val610;
}
}   // namespace f4m_141374ed0

// @f4 0x141374f30
// GameVM::GetCurrentVMGameTime   bgsgamevm.cpp:2172
namespace f4m_141374f40 {
struct SpinLock
{
    uint32_t owner;
    volatile long count;

    void Unlock()
    {
        const long previous = count;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&count, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&count);
        }
    }
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);

struct LockScope
{
    SpinLock* lock;

    void Enter(SpinLock* acquired)
    {
        lock = acquired;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct ScriptState
{
    uint8_t stateHeader[0x604];
    SpinLock stateLock;
    uint32_t pendingCount;
    uint32_t completedCount;
    uint32_t state;
};

uint32_t GameVM_GetCurrentVMGameTime(ScriptState* script)
{
    LockScope scope;
    scope.Enter(&script->stateLock);
    const uint32_t state = script->state;
    scope.Leave();
    return state;
}
}   // namespace f4m_141374f40

// @f4 0x141374fa0
// GameVM::SendEventToObjectAndRelated   bgsgamevm.cpp:2222
namespace f4m_141374fb0 {
struct Object;
struct Arg5;
class Type2_0;
class Type3_b0;

struct Object
{
	char pad00[0xb0];
	Type3_b0* pb0;
};

struct Arg5
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};

class Type3_b0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, Arg5*);
};

unsigned __int64 GameVM_SendEventToRelated(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, Arg5*);

unsigned __int64 GameVM_SendEventToObjectAndRelated(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, Arg5* apArg5)
{
	Type2_0* v0 = (Type2_0*)apArg5->p0;
	if (v0)
	{
	v0->V3();
	}
	apThis->pb0->V43(auiArg1, auiArg2, auiArg3, auiArg4, apArg5);
	unsigned __int64 r2 = GameVM_SendEventToRelated(apThis, auiArg1, auiArg2, auiArg3, auiArg4, apArg5);
	Type2_0* v1 = (Type2_0*)apArg5->p0;
	unsigned __int64 v2;
	v2 = r2;
	if (v1)
	{
	unsigned __int64 r3 = v1->V4();
	v2 = r3;
	}
	return v2;
}
}   // namespace f4m_141374fb0

// @f4 0x141375050
// GameVM::SendEventToRelated   bgsgamevm.cpp:2245
namespace f4m_141375060 {
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor() throw();
  virtual void operator()(BSScript::Variable);
  virtual bool CanSave() const;
  virtual void BeginMultiDispatch();
  virtual void EndMultiDispatch();
  long refCount;
};
} // namespace BSScript
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T> class BSScrapArray;
template <class F> class BSTThreadScrapFunction;
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
    ScriptObject;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)>
    EventArgs;
typedef BSTThreadScrapFunction<bool(const ScriptObject &)> EventFilter;
template <>
class BSTSmartPointer<BSScript::IStackCallbackFunctor,
                      BSTSmartPointerIntrusiveRefCount> {
public:
  BSScript::IStackCallbackFunctor *pPtr;
  BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->refCount);
  }
  ~BSTSmartPointer() {
    BSScript::IStackCallbackFunctor *callback = pPtr;
    if (callback && !_InterlockedDecrement(&callback->refCount))
      delete callback;
  }
};
typedef BSTSmartPointer<BSScript::IStackCallbackFunctor,
                        BSTSmartPointerIntrusiveRefCount>
    CallbackPtr;
class HandlePolicy {
public:
  struct Methods {
    void *handleQueries[12];
    TESObjectREFR *(*GetObjectForHandle)(HandlePolicy *, unsigned, uint64_t);
  } *methods;
  TESObjectREFR *resolve(uint64_t handle) {
    return methods->GetObjectForHandle(this, 64, handle);
  }
};
namespace BSScript {
class IVirtualMachine {
public:
  struct Methods {
    void *scriptOperations[51];
    HandlePolicy *(*GetObjectHandlePolicy)(IVirtualMachine *);
  } *methods;
  HandlePolicy *policy() { return methods->GetObjectHandlePolicy(this); }
};
} // namespace BSScript
extern bool TESObjectREFR_HasAlias(const TESObjectREFR *) throw();
extern void BSFixedString_ctor_3(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~MemoryContext() { etMemContextS = previous; }
};
struct EventName : BSFixedString {
  EventName(const BSFixedString &name) { BSFixedString_ctor_3(this, name); }
  ~EventName() { BSFixedString_dtor(this); }
};
class BGSRefAlias;
class IAliasFunctor {
public:
  virtual int operator()(const BGSRefAlias &) = 0;
};
extern void TESObjectREFR_ForEachAlias(TESObjectREFR *, IAliasFunctor *) throw();
namespace {
class EventRelayFunctor : public IAliasFunctor {
public:
  virtual int operator()(const BGSRefAlias &);
  EventName name;
  const EventArgs &args;
  TESObjectREFR *source;
  BSScript::IVirtualMachine *vm;
  const EventFilter &filter;
  CallbackPtr callback;
  EventRelayFunctor(const BSFixedString &n, const EventArgs &a,
                    TESObjectREFR *s, BSScript::IVirtualMachine *v,
                    const EventFilter &f, const CallbackPtr &c)
      : name(n), args(a), source(s), vm(v), filter(f), callback(c) {}
};
class EffectEventRelayFunctor {
public:
  EventName name;
  const EventArgs &args;
  BSScript::IVirtualMachine *vm;
  const EventFilter &filter;
  CallbackPtr callback;
  EffectEventRelayFunctor(const BSFixedString &n, const EventArgs &a,
                          BSScript::IVirtualMachine *v, const EventFilter &f,
                          const CallbackPtr &c)
      : name(n), args(a), vm(v), filter(f), callback(c) {}
};
} // namespace
struct ActiveEffectList {
  BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>,
           BSTArrayHeapAllocator>
      entries;
  unsigned char iterating;
};
// The magic target returns its active effect list through this interface.
struct EffectAccess {
  struct Methods {
    void *targetOperations[7];
    ActiveEffectList *(*GetActiveEffectList)(EffectAccess *);
  } *methods;
  ActiveEffectList *effects() { return methods->GetActiveEffectList(this); }
};
extern int BSTArray_ForEach(ActiveEffectList *, EffectEventRelayFunctor &) throw();
class GameVM {
public:
  char eventSources[176];
  BSScript::IVirtualMachine *pImpl;
  void SendEventToRelated(uint64_t, const BSFixedString &, const EventArgs &,
                          const EventFilter &, const CallbackPtr &) const
      throw();
};
// src: PC_PDB_2019 0x141375060
void GameVM::SendEventToRelated(uint64_t ahObject,
                                const BSFixedString &asEventName,
                                const EventArgs &aArgs,
                                const EventFilter &aFilter,
                                const CallbackPtr &apCallback) const throw() {
  if (apCallback.pPtr)
    apCallback.pPtr->BeginMultiDispatch();
  TESObjectREFR *ref = pImpl->policy()->resolve(ahObject);
  if (ref) {
    if (TESObjectREFR_HasAlias(ref)) {
      MemoryContext context;
      EventRelayFunctor functor(asEventName, aArgs, ref, pImpl, aFilter,
                                apCallback);
      TESObjectREFR_ForEachAlias(ref, &functor);
    }
    Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
    if (actor) {
      EffectEventRelayFunctor functor(asEventName, aArgs, pImpl, aFilter,
                                      apCallback);
      EffectAccess *target =
          reinterpret_cast<EffectAccess *>(static_cast<MagicTarget *>(actor));
      ActiveEffectList *effects = target->effects();
      if (effects) {
        ++effects->iterating;
        BSTArray_ForEach(effects, functor);
        --effects->iterating;
      }
    }
  }
  if (apCallback.pPtr)
    apCallback.pPtr->EndMultiDispatch();
}
}   // namespace f4m_141375060

// @f4 0x141375600
// GameVM::SetQuestStage   bgsgamevm.cpp:2348
#pragma push_macro("BS_NOVTABLE")
namespace f4m_141375610 {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pTemp = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pTemp;
        }
        return *this;
    }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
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
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};


namespace REFREventCallbacks
{
    // a reference's event callback
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback();
    };
}

class TESQuest;

// the per-thread memory context id
extern __declspec(thread) uint32_t etMemContextS;

// sets the thread's memory context for a scope
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // EventCallbackAdapter: hands the result to a reference's event callback
    class EventCallbackAdapter : public BaseCallbackAdapter
    {
    public:
        explicit EventCallbackAdapter(const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback) : spCallback(arspCallback) {}
        virtual ~EventCallbackAdapter();

        BSTSmartPointer<REFREventCallbacks::IEventCallback> spCallback;    // +0x30
    };
}

class GameVM
{
public:
    void SetQuestStage(const TESQuest* apQuest, uint16_t aStageToSet, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aLogFunctor);

private:
    void SetQuestStageImpl(const TESQuest* apQuest, uint16_t aStageToSet, BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aLogFunctor);
};

// src: PC_PDB_2019 0x141375610
void GameVM::SetQuestStage(const TESQuest* apQuest, uint16_t aStageToSet, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aLogFunctor) throw()
{
    MemoryContextScope kContext(0x12);
    BSTSmartPointer<BSScript::IStackCallbackFunctor> spStackCallback;
    if (aspCallback.pObject)
        spStackCallback = new EventCallbackAdapter(aspCallback);
    SetQuestStageImpl(apQuest, aStageToSet, spStackCallback, aLogFunctor);
}
}   // namespace f4m_141375610
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375780
// GameVM::CallGlobalFunctionLatent   bgsgamevm.cpp:2366
#pragma push_macro("BS_NOVTABLE")
namespace f4m_141375790 {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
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
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};

// vftable of the CachedErrorMessageImpl holding the error lambda
extern const void* const DAT_142d93410[];

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // LatentCallback: returns the result to the latent stack
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID) : pVM(arpVM), uiStackID(auiStackID), bLatent(true) {}
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // +0x30
        uint32_t uiStackID;                                 // +0x38
        bool bLatent;                                       // +0x3c
    };
}

// the error message lambda: captures the script and function names
struct CallGlobalErrorLambda
{
    CallGlobalErrorLambda(const BSFixedString& arScriptName, const BSFixedString& arFuncName) : rScriptName(arScriptName), rFuncName(arFuncName) {}

    const BSFixedString& rScriptName;
    const BSFixedString& rFuncName;
};

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) CallGlobalErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit CallGlobalErrorMessage(const CallGlobalErrorLambda& arFunctor) : CachedErrorMessageBase(DAT_142d93410), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const CallGlobalErrorLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                   // +0x10
        };
    }
}

class GameVM
{
public:
    void CallGlobalFunctionLatent(const BSFixedString& aScriptName, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID);

    uint64_t uiUnk00;    // +0x00
    uint64_t uiUnk08;    // +0x08
    uint64_t uiUnk10;    // +0x10
    uint64_t uiUnk18;    // +0x18
    uint64_t uiUnk20;    // +0x20
    uint64_t uiUnk28;    // +0x28
    uint64_t uiUnk30;    // +0x30
    uint64_t uiUnk38;    // +0x38
    uint64_t uiUnk40;    // +0x40
    uint64_t uiUnk48;    // +0x48
    uint64_t uiUnk50;    // +0x50
    uint64_t uiUnk58;    // +0x58
    uint64_t uiUnk60;    // +0x60
    uint64_t uiUnk68;    // +0x68
    uint64_t uiUnk70;    // +0x70
    uint64_t uiUnk78;    // +0x78
    uint64_t uiUnk80;    // +0x80
    uint64_t uiUnk88;    // +0x88
    uint64_t uiUnk90;    // +0x90
    uint64_t uiUnk98;    // +0x98
    uint64_t uiUnkA0;    // +0xa0
    uint64_t uiUnkA8;    // +0xa8
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;    // +0xb0
};

// src: PC_PDB_2019 0x141375790
void GameVM::CallGlobalFunctionLatent(const BSFixedString& aScriptName, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID) throw()
{
    if (!pImpl->DispatchStaticCall(aScriptName, aFuncName, aArgs, BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID))))
        pImpl->PostError(BSScript::Internal::CallGlobalErrorMessage(CallGlobalErrorLambda(aScriptName, aFuncName)), auiStackID, BSScript::ErrorLogger::kError);
}
}   // namespace f4m_141375790
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375920
// GameVM::CallMemberFunctionLatent   bgsgamevm.cpp:2387
#pragma push_macro("BS_NOVTABLE")
namespace f4m_141375930 {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Object;
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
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
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual bool DispatchMethodCall(const BSTSmartPointer<Object>& arSelf, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2d
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};

// vftable of the CachedErrorMessageImpl holding the error lambda
extern const void* const DAT_142d93428[];

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // LatentCallback: returns the result to the latent stack
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID) : pVM(arpVM), uiStackID(auiStackID), bLatent(true) {}
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // +0x30
        uint32_t uiStackID;                                 // +0x38
        bool bLatent;                                       // +0x3c
    };
}

// the error message lambda: captures the object and the function name
struct CallMemberErrorLambda
{
    CallMemberErrorLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const BSFixedString& arFuncName) : rspObject(arspObject), rFuncName(arFuncName) {}

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const BSFixedString& rFuncName;
};

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) CallMemberErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit CallMemberErrorMessage(const CallMemberErrorLambda& arFunctor) : CachedErrorMessageBase(DAT_142d93428), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const CallMemberErrorLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                   // +0x10
        };
    }
}

class GameVM
{
public:
    void CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID);

    uint64_t uiUnk00;    // +0x00
    uint64_t uiUnk08;    // +0x08
    uint64_t uiUnk10;    // +0x10
    uint64_t uiUnk18;    // +0x18
    uint64_t uiUnk20;    // +0x20
    uint64_t uiUnk28;    // +0x28
    uint64_t uiUnk30;    // +0x30
    uint64_t uiUnk38;    // +0x38
    uint64_t uiUnk40;    // +0x40
    uint64_t uiUnk48;    // +0x48
    uint64_t uiUnk50;    // +0x50
    uint64_t uiUnk58;    // +0x58
    uint64_t uiUnk60;    // +0x60
    uint64_t uiUnk68;    // +0x68
    uint64_t uiUnk70;    // +0x70
    uint64_t uiUnk78;    // +0x78
    uint64_t uiUnk80;    // +0x80
    uint64_t uiUnk88;    // +0x88
    uint64_t uiUnk90;    // +0x90
    uint64_t uiUnk98;    // +0x98
    uint64_t uiUnkA0;    // +0xa0
    uint64_t uiUnkA8;    // +0xa8
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;    // +0xb0
};

// src: PC_PDB_2019 0x141375930
void GameVM::CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID) throw()
{
    if (!pImpl->DispatchMethodCall(aspObject, aFuncName, aArgs, BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID))))
        pImpl->PostError(BSScript::Internal::CallMemberErrorMessage(CallMemberErrorLambda(aspObject, aFuncName)), auiStackID, BSScript::ErrorLogger::kError);
}
}   // namespace f4m_141375930
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375c70
// GameVM::GetPropertyValueLatent   bgsgamevm.cpp:2434
namespace f4m_141375c80 {

namespace BSScript
{
    class Object;
    class IComplexType;
    class IVirtualMachine;
    class IStackCallbackFunctor;
    class ICachedErrorMessage;
}

class GameVM;

// Script string helpers the shared headers do not declare yet.  src: PDB 1.10.155
extern "C" void BSFixedString_ctor(BSFixedString* apThis);                 // BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* apThis);                 // BSFixedString::~BSFixedString
extern "C" const char* BSFixedString_QString(const BSFixedString* apThis);    // BSFixedString::QString

// The script VM's cached error message.  src: PDB 1.10.155
extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* apThis);   // ICachedErrorMessage ctor
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* apThis);   // ICachedErrorMessage dtor

// The message this call logs when the property cannot be read.  src: PDB 1.10.155
extern const unsigned char DAT_142d93458[];

// BSTSmartPointer: one owning pointer.  src: PDB 1.10.155
template<class T0> class BSTSmartPointer
{
public:
    T0* pPtr;   // 0x00
};

// The engine's intrusive reference count; the owning class keeps its table first.
// src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;   // 0x00
};

namespace BSScript
{
    // One script value's type tag: a built-in type or a complex type pointer.  src: PDB 1.10.155
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0
        };

        union UData
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        };

        TypeInfo() { uData.pComplexTypeInfo = 0; uData.eRawType = kNone; }

        UData uData;   // 0x00
    };

    // One script value: its type tag and a 64-bit payload.  src: PDB 1.10.155
    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo VarType;           // 0x00
        unsigned __int64 uiValue;   // 0x08
    };

    // The severity a message is logged with.  src: PDB 1.10.155
    class ErrorLogger
    {
    public:
        enum Severity : unsigned int
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };

    // A callback a stack waits on once the VM has handed it its value.  src: PDB 1.10.155
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();                     // 0x00
        virtual void CallQueued();                            // 0x08
        virtual void CallCanceled();                          // 0x10
        virtual void StartMultiDispatch();                    // 0x18
        virtual void EndMultiDispatch();                      // 0x20
        virtual void operator()(Variable aValue);             // 0x28
        virtual bool CanSave();                               // 0x30
        virtual unsigned int GetCallbackType();               // 0x38
        virtual bool HasCallback();                           // 0x40
        virtual bool SaveImpl(void* apStorage);               // 0x48
        virtual bool LoadImpl(const void* apStorage);         // 0x50
        virtual void CallImpl(const Variable* apResult);      // 0x58
    };

    // Refcounting of a callback, as the engine's smart pointer does it.
    inline void ReleaseFunctor(IStackCallbackFunctor* apFunctor)
    {
        if (apFunctor != 0 && _InterlockedDecrement(&apFunctor->uiRefCount) == 0)
            delete apFunctor;
    }

    // A message the VM's error logger renders only when it logs it.  src: PDB 1.10.155
    class ICachedErrorMessage
    {
    public:
        const void* vftable;   // 0x00
    };

    // A message whose text a callable builds on demand.  src: PDB 1.10.155
    class CachedErrorMessageImpl : public ICachedErrorMessage
    {
    public:
        const void* apCallable;      // 0x08
        BSFixedString sCachedValue;  // 0x10
    };

    // The Papyrus virtual machine.  src: PDB 1.10.155
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();                                                  // 0x000
        virtual void SetLoader(void* apLoader);                                      // 0x008
        virtual void SetLinkedCallback(void* apCallback);                            // 0x010
        virtual void Update(float afInterval);                                       // 0x018
        virtual void UpdateTasklets(float afInterval);                               // 0x020
        virtual void SetOverstressed(bool abOverstressed);                           // 0x028
        virtual bool IsCompletelyFrozen();                                           // 0x030
        virtual bool RegisterObjectType(unsigned int auiType, const char* apName);   // 0x038
        virtual void Unk08();                                                        // 0x040
        virtual void Unk09();                                                        // 0x048
        virtual void Unk0A();                                                        // 0x050
        virtual void Unk0B();                                                        // 0x058
        virtual void Unk0C();                                                        // 0x060
        virtual void Unk0D();                                                        // 0x068
        virtual void Unk0E();                                                        // 0x070
        virtual void Unk0F();                                                        // 0x078
        virtual void Unk10();                                                        // 0x080
        virtual void Unk11();                                                        // 0x088
        virtual void Unk12();                                                        // 0x090
        virtual void Unk13();                                                        // 0x098
        virtual void Unk14();                                                        // 0x0A0
        virtual void Unk15();                                                        // 0x0A8
        virtual void Unk16();                                                        // 0x0B0
        virtual void Unk17();                                                        // 0x0B8
        virtual void Unk18();                                                        // 0x0C0
        virtual void Unk19();                                                        // 0x0C8
        virtual void Unk1A();                                                        // 0x0D0
        virtual void Unk1B();                                                        // 0x0D8
        virtual void Unk1C();                                                        // 0x0E0
        virtual void Unk1D();                                                        // 0x0E8
        virtual void Unk1E();                                                        // 0x0F0
        virtual void Unk1F();                                                        // 0x0F8
        virtual void Unk20();                                                        // 0x100
        virtual void Unk21();                                                        // 0x108
        virtual void Unk22();                                                        // 0x110
        virtual void Unk23();                                                        // 0x118
        virtual bool GetPropertyValue(const BSTSmartPointer<Object>& arObject,
                                      const char* apName,
                                      const BSTSmartPointer<IStackCallbackFunctor>& arCallback);  // 0x120
        virtual void Unk25();                                                        // 0x128
        virtual void Unk26();                                                        // 0x130
        virtual void Unk27();                                                        // 0x138
        virtual void Unk28();                                                        // 0x140
        virtual void Unk29();                                                        // 0x148
        virtual void Unk2A();                                                        // 0x150
        virtual void Unk2B();                                                        // 0x158
        virtual void Unk2C();                                                        // 0x160
        virtual void Unk2D();                                                        // 0x168
        virtual void Unk2E();                                                        // 0x170
        virtual void Unk2F();                                                        // 0x178
        virtual void Unk30();                                                        // 0x180
        virtual void Unk31();                                                        // 0x188
        virtual void Unk32();                                                        // 0x190
        virtual void Unk33();                                                        // 0x198
        virtual void Unk34();                                                        // 0x1A0
        virtual void Unk35();                                                        // 0x1A8
        virtual void Unk36();                                                        // 0x1B0
        virtual void Unk37();                                                        // 0x1B8
        virtual void Unk38();                                                        // 0x1C0
        virtual void Unk39();                                                        // 0x1C8
        virtual void Unk3A();                                                        // 0x1D0
        virtual void Unk3B();                                                        // 0x1D8
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage* apError,
                                             unsigned int auiStackID,
                                             ErrorLogger::Severity aeSeverity);   // 0x1E0
    };
}

namespace
{
    // The base of every callback a stack waits on: a lock, its pending calls and the value the
    // stack gets back.  src: PDB 1.10.155
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : WaitingCalls(0) {}

        // The adapter's lock: built unlocked, then read back whole.
        struct AdapterLock
        {
            AdapterLock()
            {
                kLock.owningThread = 0;
                kLock.lockCount = 0;
                (void)uiPair;
            }

            union
            {
                BSSpinLock kLock;
                volatile unsigned __int64 uiPair;
            };
        } DataLock;                                   // 0x10
        unsigned int WaitingCalls;           // 0x18
        BSScript::Variable ValueToReturn;    // 0x20
    };
}

// The game side of the script VM.  src: PDB 1.10.155
class GameVM
{
public:
    void GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject,
                                const BSFixedString& aPropName,
                                unsigned int auiStackID);

    char reserved000[0xB0];                                // 0x00
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;      // 0xB0
};

namespace
{
    // The callback of a latent property get: it holds the VM and the stack that waits, so the
    // property's value can be handed to that stack when it arrives.  src: PDB 1.10.155
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(GameVM* apVM, unsigned int auiStackID)
        {
            spVM.pPtr = apVM->pImpl.pPtr;
            if (apVM->pImpl.pPtr != 0)
                _InterlockedIncrement(&apVM->pImpl.pPtr->uiRefCount);
            StackID = auiStackID;
            ReturnAValue = true;
        }

        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 0x30
        unsigned int StackID;                             // 0x38
        bool ReturnAValue;                                // 0x3C
    };
}

// GameVM::GetPropertyValueLatent: asks the property system for a property and, when the value
// arrives later, resumes the waiting stack through the callback built here.
// src: PC_PDB_2019 0x141375c80
void GameVM::GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject,
                                    const BSFixedString& aPropName,
                                    unsigned int auiStackID)
{
    LatentCallback* pCallback = new (MemoryManager::Instance().Allocate(sizeof(LatentCallback), 0, false))
        LatentCallback(this, auiStackID);

    BSScript::IVirtualMachine* pVM = pImpl.pPtr;
    BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback;
    spCallback.pPtr = pCallback;
    if (pCallback != 0)
        _InterlockedIncrement(&pCallback->uiRefCount);

    const char* pPropName = BSFixedString_QString(&aPropName);
    bool bFailed = !pVM->GetPropertyValue(aspObject, pPropName, spCallback);

    BSScript::ReleaseFunctor(spCallback.pPtr);

    if (bFailed)
    {
        BSScript::IVirtualMachine* pLoggerVM = pImpl.pPtr;

        // The message reads the property and its object back when the logger renders it.
        struct PropertyErrorArgs
        {
            const BSTSmartPointer<BSScript::Object>* pObject;   // 0x00
            const BSFixedString* pName;                        // 0x08
        };

        PropertyErrorArgs args;
        args.pObject = &aspObject;
        args.pName = &aPropName;

        BSScript::CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vftable = DAT_142d93458;
        errorMessage.apCallable = &args;
        BSFixedString_ctor(&errorMessage.sCachedValue);

        pLoggerVM->PostCachedErrorToLogger(&errorMessage, auiStackID, BSScript::ErrorLogger::ERR_ERROR);

        BSFixedString_dtor(&errorMessage.sCachedValue);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace f4m_141375c80

// @f4 0x141376140
// GameVM::RegisterForAllGameEvents   bgsgamevm.cpp:2179
namespace f4m_141376150 {
// Event sink bases of the menu, in layout order.
class MenuBase
{
public:
    virtual ~MenuBase();
    void* unk08;
    void* unk10;
};

class SinkA
{
public:
    virtual void HandleA();
    void* unk08;
};

class SinkB
{
public:
    virtual void HandleB();
    void* unk08;
    void* unk10;
};

class SinkC
{
public:
    virtual void HandleC();
};

class SinkD
{
public:
    virtual void HandleD();
};

// Menu listening to several event sources (sinks at 0x18, 0x28, 0x40 and 0x48).
class ListeningMenu : public MenuBase, public SinkA, public SinkB, public SinkC, public SinkD
{
};

extern void* DAT_145add3b8;
extern void* DAT_145adcbb0;
extern void* DAT_145adcc80;
extern void* DAT_145adcde0;
extern void* DAT_145adcf00;
extern void* DAT_145add090;
extern void* DAT_145add3c8;
extern void* DAT_145add3d0;
extern void* DAT_1458d0780;

void GameScript_BasicEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_CombatEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_FragmentEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_InventoryEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_MenuEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_SleepEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_TrackedStatsEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_WaitEventHandler_RegisterForAllGameEvents(void* source);
void TESObjectREFR_Events_RegisterForFormDeleteEvent(SinkB* sink);
void TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent(SinkC* sink);
void TESObjectREFR_Events_RegisterForUniqueIDChange(SinkD* sink);
void BSInputEnableManager_RegisterForLayerDestroyed(void* source, SinkA* sink);

// Calls the eight data sources, then registers the menu's event sinks.
void GameVM_RegisterForAllGameEvents(ListeningMenu* menu)
{
    GameScript_BasicEventHandler_RegisterForAllGameEvents(DAT_145add3b8);
    GameScript_CombatEventHandler_RegisterForAllGameEvents(DAT_145adcbb0);
    GameScript_FragmentEventHandler_RegisterForAllGameEvents(DAT_145adcc80);
    GameScript_InventoryEventHandler_RegisterForAllGameEvents(DAT_145adcde0);
    GameScript_MenuEventHandler_RegisterForAllGameEvents(DAT_145adcf00);
    GameScript_SleepEventHandler_RegisterForAllGameEvents(DAT_145add090);
    GameScript_TrackedStatsEventHandler_RegisterForAllGameEvents(DAT_145add3c8);
    GameScript_WaitEventHandler_RegisterForAllGameEvents(DAT_145add3d0);
    TESObjectREFR_Events_RegisterForFormDeleteEvent(menu);
    TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent(menu);
    TESObjectREFR_Events_RegisterForUniqueIDChange(menu);
    BSInputEnableManager_RegisterForLayerDestroyed(DAT_1458d0780, menu);
}
}   // namespace f4m_141376150

// @f4 0x141376210
// GameVM::UnregisterForAllGameEvents   bgsgamevm.cpp:2197
namespace f4m_141376220 {
struct Registry_141376220;
struct Part28_141376220;
struct Part40_141376220;
struct Part48_141376220;
struct Part18_141376220;

// The object being torn down; its parts sit at fixed offsets.
struct Object_141376220 {
    uint8_t unk00[0x18];
    uint8_t part18[0x10];       // 0x18
    uint8_t part28[0x18];       // 0x28
    uint8_t part40[0x8];        // 0x40
    uint8_t part48[0x8];        // 0x48
};

extern void* DAT_145add3b8;
extern void* DAT_145adcbb0;
extern void* DAT_145adcc80;
extern void* DAT_145adcde0;
extern void* DAT_145adcf00;
extern void* DAT_145add090;
extern void* DAT_145add3c8;
extern void* DAT_145add3d0;
extern void* DAT_1458d0780;

void GameScript_BasicEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_CombatEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_FragmentEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_InventoryEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_MenuEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_SleepEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_TrackedStatsEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_WaitEventHandler_UnregisterForAllGameEvents(void* target);
void TESObjectREFR_Events_UnregisterForFormDeleteEvent(void* part);
void TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent(void* part);
void TESObjectREFR_Events_UnregisterForUniqueIDChange(void* part);
void BSInputEnableManager_UnregisterForLayerDestroyed(void* registry, void* part);

void GameVM_UnregisterForAllGameEvents(Object_141376220* object)
{
    GameScript_BasicEventHandler_UnregisterForAllGameEvents(DAT_145add3b8);
    GameScript_CombatEventHandler_UnregisterForAllGameEvents(DAT_145adcbb0);
    GameScript_FragmentEventHandler_UnregisterForAllGameEvents(DAT_145adcc80);
    GameScript_InventoryEventHandler_UnregisterForAllGameEvents(DAT_145adcde0);
    GameScript_MenuEventHandler_UnregisterForAllGameEvents(DAT_145adcf00);
    GameScript_SleepEventHandler_UnregisterForAllGameEvents(DAT_145add090);
    GameScript_TrackedStatsEventHandler_UnregisterForAllGameEvents(DAT_145add3c8);
    GameScript_WaitEventHandler_UnregisterForAllGameEvents(DAT_145add3d0);
    TESObjectREFR_Events_UnregisterForFormDeleteEvent(object ? object->part28 : 0);
    TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent(object ? object->part40 : 0);
    TESObjectREFR_Events_UnregisterForUniqueIDChange(object ? object->part48 : 0);
    BSInputEnableManager_UnregisterForLayerDestroyed(DAT_1458d0780, object ? object->part18 : 0);
}
}   // namespace f4m_141376220

// @f4 0x1413762e0
// GameVM::DropAllRunningData   bgsgamevm.cpp:2515
namespace f4m_1413762f0 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() { etMemContextS = previous; }
};
namespace GameScript {
class DelayFunctor {
public:
  virtual ~DelayFunctor();
  volatile long refCount;
};
class CombatEventHandler {
public:
  void DropAllRunningData();
};
class CustomEventHandler {
public:
  void DropAllRunningData();
};
class DistanceEventHandler {
public:
  void DropAllRunningData();
};
class InventoryEventHandler {
public:
  void DropAllRunningData();
};
class LOSEventHandler {
public:
  void DropAllRunningData();
};
class MenuEventHandler {
public:
  void DropAllRunningData();
};
class SleepEventHandler {
public:
  void DropAllRunningData();
};
class TeleportEventHandler {
public:
  void DropAllRunningData();
};
class TimerEventHandler {
public:
  void DropAllRunningData();
};
class TrackedStatsEventHandler {
public:
  void DropAllRunningData();
};
class WaitEventHandler {
public:
  void DropAllRunningData();
};
class AnimCallbackMgr {
public:
  void DropAllRunningData();
};
class PathingCallbackMgr {
public:
  void DropAllRunningData();
};
class QuestCallbackMgr {
public:
  void DropAllRunningData();
};
class SoundCallbackMgr {
public:
  void DropAllRunningData();
};
class ObjectBindPolicy {
public:
  void DropAllRunningData();
};
class Profiler {
public:
  void DropAllRunningData();
};
class HandlePolicy {
public:
  void DropAllPersistenceData();
};
} // namespace GameScript
struct FunctorPointer {
  GameScript::DelayFunctor *ptr;
  FunctorPointer() : ptr(0) {}
  ~FunctorPointer() {
    GameScript::DelayFunctor *functor = ptr;
    if (functor && !_InterlockedDecrement(&functor->refCount))
      delete functor;
  }
};
struct FunctorQueue {
  virtual ~FunctorQueue();
  virtual bool Push(const FunctorPointer &);
  virtual bool TryPush(const FunctorPointer &);
  virtual bool TryPop(FunctorPointer &);
};
namespace BSScript {
class ErrorLogger {
public:
  virtual ~ErrorLogger();
};
class IVMSaveLoadInterface {
public:
  void DropAllRunningData() {
    struct Methods {
      void *saveLoad[7];
      void (*DropAllRunningData)(IVMSaveLoadInterface *);
    };
    (*reinterpret_cast<Methods **>(this))->DropAllRunningData(this);
  }
};
} // namespace BSScript
extern void BSFixedString_dtor(BSFixedString *);
struct UserLogMap {
  struct Entry {
    BSFixedString key;
    BSScript::ErrorLogger *logger;
    Entry *next;
  };
  char policy[12];
  unsigned capacity, freeCount, freeOffset;
  char allocator[16];
  Entry *entries;
  __forceinline void Clear() {
    Entry *entry = entries;
    if (entry) {
      for (unsigned remaining = capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          delete entry->logger;
          entry->next = 0;
          BSFixedString_dtor(&entry->key);
        }
      }
    } else
      capacity = 0;
    freeCount = capacity;
    freeOffset = capacity;
  }
};
class GameVM {
  char interfaces[0xb8];
  BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
  char scriptServices[0x120];
  GameScript::HandlePolicy kHandlePolicy;
  char handles[0xa7];
  GameScript::ObjectBindPolicy kObjectBindPolicy;
  char bindingsAndFragments[0x267];
  GameScript::Profiler kProfiler;
  char vmStateAndFunctorPools[0x822f];
  BSSpinLock kRenderSafeQueueLock;
  FunctorQueue *pRenderSafeQueueToReadFrom, *pRenderSafeQueueToWriteTo;
  BSSpinLock kPostRenderQueueLock;
  FunctorQueue *pPostRenderQueueToReadFrom, *pPostRenderQueueToWriteTo;
  BSSpinLock kUserLogLock;
  UserLogMap kUserLogs;
  void DropAllRunningData() throw();
};
extern GameScript::CombatEventHandler *DAT_145adcbb0;
extern GameScript::CustomEventHandler *DAT_145adccc0;
extern GameScript::DistanceEventHandler *DAT_1459da220;
extern GameScript::InventoryEventHandler *DAT_145adcde0;
extern GameScript::LOSEventHandler *DAT_1459da228;
extern GameScript::MenuEventHandler *DAT_145adcf00;
extern GameScript::SleepEventHandler *DAT_145add090;
extern GameScript::TeleportEventHandler *DAT_145add3c0;
extern GameScript::TimerEventHandler *DAT_1459da230;
extern GameScript::TrackedStatsEventHandler *DAT_145add3c8;
extern GameScript::WaitEventHandler *DAT_145add3d0;
extern GameScript::AnimCallbackMgr *DAT_145adc8f8;
extern GameScript::PathingCallbackMgr *DAT_145adcf30;
extern GameScript::QuestCallbackMgr *DAT_145adcff0;
extern GameScript::SoundCallbackMgr *DAT_145add0c8;
extern void GameScript_SleepEventHandler_DropAllRunningData(GameScript::SleepEventHandler *);
extern void GameScript_TeleportEventHandler_DropAllRunningData(GameScript::TeleportEventHandler *);
extern void GameScript_WaitEventHandler_DropAllRunningData(GameScript::WaitEventHandler *);
extern void GameScript_ClearAllBindingData();

// src: PC_PDB_2019 0x1413762f0
void GameVM::DropAllRunningData() throw() {
  MemoryContextScope context(0x12);
  FunctorPointer ptemp;
  {
    BSAutoLock<BSSpinLock> guard(kRenderSafeQueueLock);
    while (pRenderSafeQueueToReadFrom->TryPop(ptemp)) {
    }
    while (pRenderSafeQueueToWriteTo->TryPop(ptemp)) {
    }
  }
  {
    BSAutoLock<BSSpinLock> guard(kPostRenderQueueLock);
    while (pPostRenderQueueToReadFrom->TryPop(ptemp)) {
    }
    while (pPostRenderQueueToWriteTo->TryPop(ptemp)) {
    }
  }
  {
    BSAutoLock<BSSpinLock> guard(kUserLogLock);
    kUserLogs.Clear();
  }
  DAT_145adcbb0->DropAllRunningData();
  DAT_145adccc0->DropAllRunningData();
  DAT_1459da220->DropAllRunningData();
  DAT_145adcde0->DropAllRunningData();
  DAT_1459da228->DropAllRunningData();
  DAT_145adcf00->DropAllRunningData();
  GameScript_SleepEventHandler_DropAllRunningData(DAT_145add090);
  GameScript_TeleportEventHandler_DropAllRunningData(DAT_145add3c0);
  DAT_1459da230->DropAllRunningData();
  DAT_145add3c8->DropAllRunningData();
  GameScript_WaitEventHandler_DropAllRunningData(DAT_145add3d0);
  DAT_145adc8f8->DropAllRunningData();
  DAT_145adcf30->DropAllRunningData();
  DAT_145adcff0->DropAllRunningData();
  DAT_145add0c8->DropAllRunningData();
  kObjectBindPolicy.DropAllRunningData();
  kProfiler.DropAllRunningData();
  GameScript_ClearAllBindingData();
  pSaveLoadInterface->DropAllRunningData();
  kHandlePolicy.DropAllPersistenceData();
}
}   // namespace f4m_1413762f0

// @f4 0x141376aa0
// GameVM::SaveDelayedFunctors   bgsgamevm.cpp:2659
namespace f4m_141376ab0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_1376ab0 {
    uint8_t unk00[0x8720];
    BSSpinLock lock1;
    void* a1;
    void* a2;
    BSSpinLock lock2;
    void* b1;
    void* b2;
};

extern "C" uint8_t __fastcall GameVM_SaveDelayFunctorQueue(Obj_1376ab0* self, void* arg2, void* p);

uint8_t __fastcall target_141376ab0(Obj_1376ab0* self, void* arg2) {
    bool ok1;
    {
        LockGuard guard1(&self->lock1);
        ok1 = GameVM_SaveDelayFunctorQueue(self, arg2, self->a1) && GameVM_SaveDelayFunctorQueue(self, arg2, self->a2);
    }
    {
        LockGuard guard2(&self->lock2);
        return ok1 && GameVM_SaveDelayFunctorQueue(self, arg2, self->b1) && GameVM_SaveDelayFunctorQueue(self, arg2, self->b2);
    }
}
}   // namespace f4m_141376ab0

// @f4 0x1413773e0
// GameVM::LoadDelayedFunctors   bgsgamevm.cpp:2809
namespace f4m_1413773f0 {
struct BSStorage;
struct Queue;
template <typename T> struct BSScrapArray;

struct GameVM {
    unsigned char unk0[0x8720];
    BSSpinLock kRenderSafeQueueLock;
    Queue* pRenderSafeQueueToReadFrom;
    Queue* pRenderSafeQueueToWriteTo;
    BSSpinLock kPostRenderQueueLock;
    Queue* pPostRenderQueueToReadFrom;
    Queue* pPostRenderQueueToWriteTo;

    bool LoadDelayedFunctors(const BSStorage& aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid);
};

extern bool GameVM_LoadDelayFunctorQueue(GameVM* vm, const BSStorage& aStorage, unsigned short aLoadedVersion, Queue* q, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid);

// src: PC_PDB_2019 0x1413773f0
bool GameVM::LoadDelayedFunctors(const BSStorage& aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid) {
    bool ok = false;
    kRenderSafeQueueLock.Lock();
    ok = GameVM_LoadDelayFunctorQueue(this, aStorage, aLoadedVersion, pRenderSafeQueueToReadFrom, arFailedLatents, arDataValid) &&
         GameVM_LoadDelayFunctorQueue(this, aStorage, aLoadedVersion, pRenderSafeQueueToWriteTo, arFailedLatents, arDataValid);
    if (&kRenderSafeQueueLock) {
        kRenderSafeQueueLock.Unlock();
    }
    kPostRenderQueueLock.Lock();
    ok = ok &&
         GameVM_LoadDelayFunctorQueue(this, aStorage, aLoadedVersion, pPostRenderQueueToReadFrom, arFailedLatents, arDataValid) &&
         GameVM_LoadDelayFunctorQueue(this, aStorage, aLoadedVersion, pPostRenderQueueToWriteTo, arFailedLatents, arDataValid);
    if (&kPostRenderQueueLock) {
        kPostRenderQueueLock.Unlock();
    }
    return ok;
}
}   // namespace f4m_1413773f0

// @f4 0x1413775e0
// GameVM::HandleChanged   bgsgamevm.cpp:2953
namespace f4m_1413775f0 {
struct Handler_1413775f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t GetCurrent();      // slot 6 (0x30)
};

struct Listener_1413775f0 {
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
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void Changed(uint64_t first, uint64_t second);  // slot 0x20 (0x100)
};

struct Controller_1413775f0 {
    uint8_t unk000[0xb0];
    Listener_1413775f0* listener;       // 0xB0
    uint8_t unkB8[0x128];
    Handler_1413775f0 handler;          // 0x1E0
    uint8_t unk1E8[0x308];
    uint8_t tracker[0x10];              // 0x4F0
};

extern void* DAT_145adcbb0;
extern void* DAT_1459da220;
extern void* DAT_1459da228;

void GameScript_Profiler_HandleObjectMove(void* tracker, uint64_t first, uint64_t second);
void GameScript_CombatEventHandler_HandleChanged(void* target, uint64_t first, uint64_t second);
void GameScript_DistanceEventHandler_HandleChanged(void* target, uint64_t first, uint64_t second);
void GameScript_LOSEventHandler_HandleChanged(void* target, uint64_t first, uint64_t second);

void GameVM_HandleChanged(Controller_1413775f0* controller, uint64_t first, uint64_t second)
{
    if (first == controller->handler.GetCurrent())
        return;
    if (second == controller->handler.GetCurrent())
        return;
    GameScript_Profiler_HandleObjectMove(controller->tracker, first, second);
    controller->listener->Changed(first, second);
    GameScript_CombatEventHandler_HandleChanged(DAT_145adcbb0, first, second);
    GameScript_DistanceEventHandler_HandleChanged(DAT_1459da220, first, second);
    GameScript_LOSEventHandler_HandleChanged(DAT_1459da228, first, second);
}
}   // namespace f4m_1413775f0

// @f4 0x141377970
// GameVM::UpdateGameTimeImpl   bgsgamevm.cpp:3083
namespace f4m_141377980 {
// Returns the current game-time value in seconds.  src: traced callee
extern "C" float Calendar_GetDaysPassedExact(void* pObject);

// The global timing object.  src: data in the executable
extern "C" void* DAT_1458d0ac0;

// Milliseconds per second.  src: data in the executable (1000.0f)
extern "C" const float DAT_142c54438;

// The object holding the converted time.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x614];
    int32_t m_iField614;   // +0x614
};

// Stores the current game time in milliseconds.  src: reasoned name
//
// The conversion goes through int64_t so cl keeps the game's 64-bit
// `cvttss2si rax, xmm0` and then stores the low dword.  Keeping the
// multiplication inside the assignment lets cl fold the constant into the
// `mulss xmm0, [DAT_142c54438]` memory operand.
void GameVM_UpdateGameTimeImpl(Self* self)
{
    self->m_iField614 =
        (int32_t)(int64_t)(Calendar_GetDaysPassedExact(DAT_1458d0ac0) * DAT_142c54438);
}
}   // namespace f4m_141377980

// @f4 0x1413779b0
// GameVM::SaveDelayFunctorQueue   bgsgamevm.cpp:2834
namespace f4m_1413779c0 {
// GameVM::SaveDelayFunctorQueue (0x1413779c0): counts and serializes a queue of delayed script functors.

// src: PC_PDB_2019 (BSStorageDefs::ErrorCode, BSStorageDefs::StreamBuffer)
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    class StreamBuffer
    {
    public:
        unsigned char* pBuffer;
        unsigned __int64 uiSize;
        unsigned char* pCurrent;
    };
}

// src: PC_PDB_2019 (BSStorage)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiBytes, unsigned char* apBuffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const unsigned char* apBuffer) = 0;

    // Writes a POD value through the stream buffer when active, falling back to virtual Write.
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aValue;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiBytes);

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace GameScript
{
    // src: PC_PDB_2019 (GameScript::DelayFunctor)
    class DelayFunctor
    {
    public:
        bool Save(BSStorage& arkStorage) const;
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class T>
class BSTFreeList;

// src: PC_PDB_2019 (BSTFreeListElem)
template <class T>
struct BSTFreeListElem
{
    T RawElem;
    BSTFreeListElem<T>* pNext;
};

// src: PC_PDB_2019 (BSTMessageQueue, BSTCommonMessageQueue, BSTCommonLLMessageQueue)
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage) = 0;
    virtual bool TryPush(const T& arMessage) = 0;
    virtual bool Pop(T& arMessage) = 0;
    virtual bool TryPop(T& arMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    bool TryLockQueue() const
    {
        bool bLocked = (_InterlockedCompareExchange(&uiLock, 1, 0) == 0);
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }

    void UnlockQueue() const
    {
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }

    mutable volatile long uiLock;
};

template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    // Walks all queued elements under the queue lock until the functor returns kAbort.
    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        while (!this->TryLockQueue())
        {
        }
        for (const BSTFreeListElem<T>* pElem = pHead; pElem; pElem = pElem->pNext)
        {
            if (arFunctor(pElem->RawElem) == BSContainer::kAbort)
                break;
        }
        this->UnlockQueue();
    }

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

namespace
{
    // src: PC_PDB_2019 (SaveDelayedFunctorsFunctor)
    class SaveDelayedFunctorsFunctor
    {
    public:
        explicit SaveDelayedFunctorsFunctor(BSStorage& arkStorage)
            : bSuccess(true), rkStorage(arkStorage)
        {
        }

        BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor)
        {
            bSuccess = bSuccess && arFunctor->Save(rkStorage);
            return bSuccess ? BSContainer::kContinue : BSContainer::kAbort;
        }

        bool bSuccess;
        BSStorage& rkStorage;
    };

    class CountFunctor
    {
    public:
        CountFunctor() : uiCount(0) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::DelayFunctor>&)
        {
            ++uiCount;
            return BSContainer::kContinue;
        }

        unsigned int uiCount;
    };
}

// src: PC_PDB_2019 (GameVM)
class GameVM
{
private:
    // src: PC_PDB_2019 0x1413779c0
    bool SaveDelayFunctorQueue(
        BSStorage& arkStorage,
        const BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >* apQueue) const;
};

// src: PC_PDB_2019 0x1413779c0
bool GameVM::SaveDelayFunctorQueue(
    BSStorage& arkStorage,
    const BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >* apQueue) const
{
    CountFunctor kCounter;
    apQueue->ForEach(kCounter);

    bool bSuccess = (arkStorage.Write(kCounter.uiCount) == BSStorageDefs::kSuccess);
    if (bSuccess)
    {
        SaveDelayedFunctorsFunctor kSaver(arkStorage);
        apQueue->ForEach(kSaver);
        bSuccess = kSaver.bSuccess;
    }

    return bSuccess;
}
}   // namespace f4m_1413779c0

// @f4 0x141377f10
// `anonymous namespace'::BaseCallbackAdapter::Save   bgsgamevm.cpp:414
namespace f4m_141377f20 {
namespace BSStorageDefs {
enum ErrorCode { OK = 0 };
struct StreamBuffer {
    uint64_t Capacity;
    void* Buffer;
    uint8_t* pHead;
};
}
class BSStorage {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual int WriteBytes(uint64_t count, const void* data);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t count);
public:
    uint32_t refCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    template <class T> int Write(T code) {
        int error;
        if (UseStreamBuffer && upStreamBuffer) {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == 0) {
                BSStorageDefs::StreamBuffer* stream = upStreamBuffer;
                memcpy(stream->pHead, &code, sizeof(T));
                stream->pHead += sizeof(T);
            }
        } else {
            error = WriteBytes(sizeof(T), &code);
        }
        return error;
    }
};
int BSStorage_Write(BSStorage* storage, unsigned int value);
namespace {
class BaseCallbackAdapter {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual int GetType() const;
    virtual bool HasCallback() const;
    virtual bool SaveCallback(BSStorage& storage) const;
    uint64_t field08;
    uint64_t field10;
    uint32_t data;
    bool Save(BSStorage& storage) const;
};
// src: PC_PDB_2019 0x141377f20
bool BaseCallbackAdapter::Save(BSStorage& storage) const
{
    int type = HasCallback() ? GetType() : 0;
    uint8_t code = (uint8_t)type;
    bool result = storage.Write(code) == 0;
    if (result && type) {
        result = SaveCallback(storage) && BSStorage_Write(&storage, data) == 0;
    }
    return result;
}
}
}   // namespace f4m_141377f20

// @f4 0x141377fe0
// `anonymous namespace'::BaseCallbackAdapter::LoadAndCreate   bgsgamevm.cpp:432
namespace f4m_141377ff0 {
// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
// Q14: throw() keeps this TU in the game's no-exception frame (callees known not to throw).
__forceinline void* operator new(size_t aSize) throw()
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
// Q14: throw() exception specification, as above.
__forceinline void operator delete(void* apPtr) throw()
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141377ff0 (function name, parameter names, no locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1, ...) are ours; bytes no
// member names are gaps named by their offset)

struct CallbackLock
{
    CallbackLock() throw() : owningThread(0), lockCount(0) {}

    unsigned int owningThread;
    volatile unsigned int lockCount;
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    __forceinline unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    __forceinline unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

class BSStorage;

namespace BSScript
{
    class Variable;

    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor() throw();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        virtual void StartMultiDispatch() = 0;
        virtual void EndMultiDispatch() = 0;
        virtual void operator()(Variable aValue) = 0;
        virtual bool CanSave() const;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine() throw();
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };

    enum SeekMode;
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage() throw();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(__int64, BSStorageDefs::SeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64, unsigned char*) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char*) = 0;
};

template <class T0>
struct BSTSmartPointerIntrusiveRefCount
{
    static __forceinline T0* Acquire(T0* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static __forceinline void Release(T0* apPtr) throw()
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs) : pPtr(aRhs.pPtr) { T1<T0>::Acquire(pPtr); }
    BSTSmartPointer(T0* apPtr) : pPtr(apPtr) { T1<T0>::Acquire(pPtr); }
    ~BSTSmartPointer() throw() { T1<T0>::Release(pPtr); }

    __forceinline const BSTSmartPointer<T0, T1>& operator=(T0* apRhs)
    {
        T0* pOldPtr = pPtr;
        T1<T0>::Acquire(apRhs);
        if (pOldPtr != apRhs)
            pPtr = apRhs;
        T1<T0>::Release(pOldPtr);
        return *this;
    }

    T0* pPtr;
};

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType
        {
            kRawType_None = 0
        };

        TypeInfo() { uData.pComplexTypeInfo = 0; uData.eRawType = kRawType_None; }

        union
        {
            RawType eRawType;
            void* pComplexTypeInfo;
        } uData;
    };

    class Variable
    {
    public:
        Variable() : VarType(), uiValue(0) {}

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
}

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback() throw();
    };
}

namespace
{
    enum StackCallbackType
    {
        NO_CALLBACK = 0,
        EVENT_CALLBACK = 1,
        LATENT_CALLBACK = 2,
        MAX_CALLBACK = 3
    };

    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() throw() : DataLock(CallbackLock()), WaitingCalls(0), ValueToReturn() {}

        virtual void CallQueued();
        virtual void CallCanceled();
        virtual void StartMultiDispatch();
        virtual void EndMultiDispatch();
        virtual void operator()(BSScript::Variable aValue);
        virtual bool CanSave() const;
        virtual StackCallbackType GetCallbackType() const = 0;
        virtual bool HasCallback() const = 0;
        virtual bool SaveImpl(BSStorage& aStorage) const = 0;
        virtual bool LoadImpl(const BSStorage& aStorage) = 0;
        virtual void CallImpl(const BSScript::Variable& aValue) = 0;

        static bool LoadAndCreate(const BSStorage& aStorage, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arspCallback);

        CallbackLock DataLock;
        unsigned int WaitingCalls;
        BSScript::Variable ValueToReturn;
    };

    class EventCallbackAdapter : public BaseCallbackAdapter
    {
    public:
        EventCallbackAdapter() throw();

        virtual StackCallbackType GetCallbackType() const;
        virtual bool HasCallback() const;
        virtual bool SaveImpl(BSStorage& aStorage) const;
        virtual bool LoadImpl(const BSStorage& aStorage);
        virtual void CallImpl(const BSScript::Variable& aValue);

        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> spCallback;
    };

    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback() throw();

        virtual StackCallbackType GetCallbackType() const;
        virtual bool HasCallback() const;
        virtual bool SaveImpl(BSStorage& aStorage) const;
        virtual bool LoadImpl(const BSStorage& aStorage);
        virtual void CallImpl(const BSScript::Variable& aValue);

        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
        unsigned int StackID;
        bool ReturnAValue;
    };
}

__forceinline EventCallbackAdapter::EventCallbackAdapter() throw() : BaseCallbackAdapter(), spCallback() {}

// src: PC_PDB_2019 0x141377ff0
bool BaseCallbackAdapter::LoadAndCreate(const BSStorage& aStorage, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arspCallback)
{
    bool bResult;
    unsigned char eCallbackType;
    BaseCallbackAdapter* pCallback = 0;

    if (aStorage.Read(1, reinterpret_cast<unsigned char*>(&eCallbackType)) == BSStorageDefs::NONE && eCallbackType < MAX_CALLBACK)
    {
        bResult = true;
        switch (eCallbackType)
        {
        case NO_CALLBACK:
            goto done;
        case EVENT_CALLBACK:
        {
            void* memory = operator new(sizeof(EventCallbackAdapter));
            if (memory)
                pCallback = new(memory) EventCallbackAdapter();
            break;
        }
        case LATENT_CALLBACK:
        {
            BaseCallbackAdapter* pLatentCallback = new LatentCallback();
            if (!pLatentCallback)
                goto done;
            pCallback = pLatentCallback;
            break;
        }
        default:
            bResult = false;
            goto done;
        }
        if (pCallback)
        {
            unsigned int uiWaitingCalls;
            if (pCallback->LoadImpl(aStorage) && aStorage.Read(4, reinterpret_cast<unsigned char*>(&uiWaitingCalls)) == BSStorageDefs::NONE)
            {
                pCallback->WaitingCalls = uiWaitingCalls;
                bResult = true;
                BSTSmartPointerIntrusiveRefCount<BSScript::IStackCallbackFunctor>::Acquire(pCallback);
                BaseCallbackAdapter* pOldCallback = static_cast<BaseCallbackAdapter*>(arspCallback.pPtr);
                if (pOldCallback != pCallback)
                {
                    arspCallback.pPtr = pCallback;
                    pCallback = pOldCallback;
                }
                BSTSmartPointerIntrusiveRefCount<BSScript::IStackCallbackFunctor>::Release(pCallback);
            }
            else
            {
                bResult = false;
                delete pCallback;
            }
        }
    }
    else
    {
        bResult = false;
    }
done:
    return bResult;
}
}   // namespace f4m_141377ff0

// @f4 0x1413781b0
// `anonymous namespace'::BaseCallbackAdapter::IncrementWaiting   bgsgamevm.cpp:473
namespace f4m_1413781c0 {
struct SpinLock
{
    long ownerThread;
    long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);

struct ScopedLock
{
    SpinLock* lock;

    void Acquire(SpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Release()
    {
        if (lock)
            lock->Release();
    }
};

struct SynchronizedCounter
{
    void* dispatch;
    void* context;
    SpinLock lock;
    uint32_t count;

    void BaseCallbackAdapter_IncrementWaiting();
};

void SynchronizedCounter::BaseCallbackAdapter_IncrementWaiting()
{
    ScopedLock guard;
    guard.Acquire(&lock);
    ++count;
    guard.Release();
}
}   // namespace f4m_1413781c0

// @f4 0x141378210
// `anonymous namespace'::BaseCallbackAdapter::DecrementWaitingAndCall   bgsgamevm.cpp:480
namespace f4m_141378220 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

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

struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other) throw();
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

// An object waiting on several pending results: when the last one arrives, it is notified with the stored value.  src: reasoned (layout from use)
class PendingResultCounter141378220 {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void OnAllResultsReady(PapyrusVariable* value);

    void ReleasePendingResult_141378220();

    void* unk08;
    BSSpinLock lock;
    uint32_t pending;
    PapyrusVariable result;
};

// src: reasoned name (under the lock, counts one pending result down; when none remain, notifies with a copy of the stored value)
void PendingResultCounter141378220::ReleasePendingResult_141378220()
{
    PapyrusVariable value;
    uint32_t remaining;
    {
        BSAutoLock guard(&lock);
        if (pending)
            --pending;
        remaining = pending;
        if (!remaining)
            BSScript_Variable_Assign(&value, &result);
    }
    if (!remaining)
        OnAllResultsReady(&value);
    BSScript_Variable_Cleanup(&value);
}
}   // namespace f4m_141378220

// @f4 0x1413782c0
// `anonymous namespace'::EventCallbackAdapter::SaveImpl   bgsgamevm.cpp:506
namespace f4m_1413782d0 {
// The part of the target's vtable this function uses.  src: reasoned name
struct QueryTarget;

struct QueryTargetVtable
{
    void* m_pUnused[0x10 / 8];
    bool (*m_pQuery)(QueryTarget* aSelf);
};

// The object whose virtual function answers the query.  src: reasoned name
struct QueryTarget
{
    QueryTargetVtable* m_pVtable;  // +0x00
};

// The holder of the target.  src: reasoned name
struct QueryHolder
{
    char pad0[0x30];
    QueryTarget* m_pTarget;  // +0x30
};

// Asks the held target, or answers false when there is none.
// src: reasoned name
bool EventCallbackAdapter_SaveImpl(QueryHolder* self)
{
    QueryTarget* target = self->m_pTarget;
    if (target != NULL)
        return ((QueryTargetVtable*)target->m_pVtable)->m_pQuery(target);
    return false;
}
}   // namespace f4m_1413782d0

// @f4 0x1413782e0
// `anonymous namespace'::EventCallbackAdapter::LoadImpl   bgsgamevm.cpp:519
namespace f4m_1413782f0 {
struct Obj {
    char m_pad_0[0x30];
    char m_arr[1];
};

extern "C" void REFREventCallbacks_IEventCallback_LoadAndCreate(unsigned __int64, void*);
void EventCallbackAdapter_LoadImpl(Obj* self, unsigned __int64 a) { REFREventCallbacks_IEventCallback_LoadAndCreate(a, self->m_arr); }
}   // namespace f4m_1413782f0

// @f4 0x141378300
// `anonymous namespace'::EventCallbackAdapter::CallImpl   bgsgamevm.cpp:526
namespace f4m_141378310 {
// EventCallbackAdapter_CallImpl: calls virtual function 1 of the object held at +0x30.
// src: reasoned (name unknown)
class Inner_141378310 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_141378310 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    Inner_141378310* inner;  // 30

    void EventCallbackAdapter_CallImpl();
};

void Object_141378310::EventCallbackAdapter_CallImpl()
{
    inner->Unk01();
}
}   // namespace f4m_141378310

// @f4 0x141378320
// `anonymous namespace'::LatentCallback::SaveImpl   bgsgamevm.cpp:534
namespace f4m_141378330 {
// Write buffer of a save stream: capacity, start of the data, write cursor.
struct SaveBuffer {
    size_t capacity;
    char* start;
    char* cursor;
};

class SaveStorage {
public:
    virtual ~SaveStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int Write(size_t size, const void* data);

    int BSStorage_PrepareStreamBuffer(size_t size);

    // Writes one value, through the buffer when buffering is on.
    template <class T>
    int WriteValue(T value) {
        if (buffered && buffer) {
            if (BSStorage_PrepareStreamBuffer(sizeof(T)) != 0) return 1;
            SaveBuffer* target = buffer;
            *reinterpret_cast<T*>(target->cursor) = value;
            target->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }

    uint64_t unk08;
    SaveBuffer* buffer;
    bool buffered;
};

class LatentCallback {
public:
    virtual ~LatentCallback();

    bool LatentCallback_SaveImpl(SaveStorage& storage);

    uint8_t unk08[0x30];
    uint32_t unk38;
    uint8_t unk3C;
};

// Saves the callback's id and its flag.
bool LatentCallback::LatentCallback_SaveImpl(SaveStorage& storage) {
    if (storage.WriteValue(unk38) != 0 || storage.WriteValue(unk3C != 0) != 0) return false;
    return true;
}
}   // namespace f4m_141378330

// @f4 0x141378410
// `anonymous namespace'::LatentCallback::LoadImpl   bgsgamevm.cpp:544
namespace f4m_141378420 {
struct Tag {};

struct RefObject_141378420
{
    virtual void Release(uint32_t flags) = 0;              
    long refCount;                                         
};

struct Global_141378420
{
    void* unk00;                                           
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
    void* unk98;                                           
    void* unkA0;                                           
    void* unkA8;                                           
    RefObject_141378420* replacement;                      
};

struct Object_141378420
{
    void* unk00;                                           
    void* unk08;                                           
    void* unk10;                                           
    void* unk18;                                           
    void* unk20;                                           
    void* unk28;                                           
    RefObject_141378420* ref;                              
    uint32_t value;                                        
    uint8_t flag;                                          
};

struct Accessor_141378420
{
    virtual void unk00() = 0;                              
    virtual void unk08() = 0;                              
    virtual void unk10() = 0;                              
    virtual void unk18() = 0;                              
    virtual uint32_t getValue(uint32_t kind, void* out) = 0; 
};

extern Global_141378420* DAT_1458d3308;

bool LatentCallback_LoadImpl(Object_141378420* object, Accessor_141378420* accessor, Tag)
{
    Global_141378420* global = DAT_1458d3308;
    RefObject_141378420* previous = object->ref;
    RefObject_141378420* incoming = global->replacement;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        object->ref = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    uint32_t firstValue;
    uint32_t firstStatus = accessor->getValue(4, &firstValue);
    if (firstStatus == 0)
        object->value = firstValue;

    uint8_t flag = 0;
    uint8_t secondValue;
    bool result;
    if (firstStatus == 0 && accessor->getValue(1, &secondValue) == 0)
    {
        flag = secondValue;
        result = true;
    }
    else
        result = false;

    object->flag = flag != 0;
    return result;
}
}   // namespace f4m_141378420

// @f4 0x1413784d0
// `anonymous namespace'::LatentCallback::CallImpl   bgsgamevm.cpp:558
namespace f4m_1413784e0 {
// src: PC_PDB_2019 0x1413784e0
// `anonymous namespace'::LatentCallback::CallImpl (Game/Script/BGSGameVM.cpp): hands a latent native call's result back to the VM.

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kVar = 6
        };

        TypeInfo() : uiData(0) { eRawType = kNone; }
        TypeInfo(RawType aeType) : uiData(0) { eRawType = aeType; }

        RawType GetRawType() const;

        union {
            uint64_t uiData;
            RawType eRawType;
        };
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
        ~Variable() { Cleanup(); }

        void FromVar(const Variable& arVar) throw();

        TypeInfo VarType;        // 00
        uint64_t uiValue;        // 08

    private:
        void Cleanup() throw();
    };

    class IVirtualMachine
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void VirtualSlot45();
        virtual void VirtualSlot46();
        virtual void VirtualSlot47();
        virtual void VirtualSlot48();
        virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arVal);   // 49
    };
}

extern unsigned int DAT_145a69260;              // guard of noneVar
extern BSScript::Variable DAT_145a69250;        // noneVar
void QNoneValue_2_destroy_noneVar();                           // atexit destructor of noneVar
extern "C" int atexit(void (*apFunc)());

namespace
{
    // the shared "none" value returned by latent functions without a result
    inline const BSScript::Variable& GetNoneVar() throw()
    {
        if (!(DAT_145a69260 & 1)) {
            DAT_145a69260 |= 1;
            new (&DAT_145a69250) BSScript::Variable();
            atexit(QNoneValue_2_destroy_noneVar);
        }
        return DAT_145a69250;
    }

    class LatentCallback
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void CallImpl(const BSScript::Variable& aRetVal) throw();   // 11

        char cBase[0x30 - 0x08];                 // 08 callback base data
        BSScript::IVirtualMachine* pVM;          // 30
        uint32_t uiStackID;                      // 38
        bool bReturnValue;                       // 3C
    };

    void LatentCallback::CallImpl(const BSScript::Variable& aRetVal) throw()
    {
        if (bReturnValue) {
            if (aRetVal.VarType.GetRawType() == BSScript::TypeInfo::kVar) {
                pVM->ReturnFromLatent(uiStackID, aRetVal);
            } else {
                BSScript::Variable var((BSScript::TypeInfo(BSScript::TypeInfo::kVar)));
                var.FromVar(aRetVal);
                pVM->ReturnFromLatent(uiStackID, var);
            }
        } else {
            BSScript::IVirtualMachine* pMachine = pVM;
            pMachine->ReturnFromLatent(uiStackID, GetNoneVar());
        }
    }
}
}   // namespace f4m_1413784e0

// @f4 0x1413785c0
// `anonymous namespace'::ValidateUserLogName   bgsgamevm.cpp:605
namespace f4m_1413785d0 {
const char* BSFixedString_QString(void* self);

bool ValidateUserLogName_f(void* self)
{
    bool valid = true;
    const char* s = BSFixedString_QString(self);
    while (*s && valid) {
        char c = *s;
        if (isalnum(c) || c == ' ' || c == '_')
            valid = true;
        else
            valid = false;
        ++s;
    }
    return valid;
}
}   // namespace f4m_1413785d0

// @f4 0x1413787e0
// <lambda_f3f42e8ea05bba59e9218dd3bb61c98d>::operator()   bgsgamevm.cpp:1292
namespace f4m_1413787f0 {
char* BSTObjectArena_Reserve(char*);
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_f3f42e8e_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = BSTObjectArena_Reserve(value1);
    if (result2 != 0) {
        *reinterpret_cast<char**>(result2) = arg1;
        if (arg1 != 0) {
            BSScript_Object_IncRef(arg1);
        }
    }
    return 1;
}
}   // namespace f4m_1413787f0

// @f4 0x141378830
// <lambda_d9281a0a2b23aa21a9e0a0f8519828da>::operator()   bgsgamevm.cpp:1801
namespace f4m_141378840 {
extern "C" void GameScript_ObjectBindPolicy_InitScripts(void* self, void* ptr);

struct FUN_141378840_Inner {
    uint8_t unk00[0x1e0];
    void* vtable;
};

struct FUN_141378840_Outer {
    FUN_141378840_Inner* inner;
};

extern "C" int lambda_d9281a0a_op_call(FUN_141378840_Outer* self, void* arg)
{
    if (arg != nullptr) {
        FUN_141378840_Inner* inner = self->inner;
        void* vtable = inner->vtable;
        void* result = (*reinterpret_cast<void*(**)(void*, int, void*)>(reinterpret_cast<uint8_t*>(vtable) + 0x38))(reinterpret_cast<uint8_t*>(inner) + 0x1e0, 0x40, arg);
        GameScript_ObjectBindPolicy_InitScripts(reinterpret_cast<uint8_t*>(self->inner) + 0x288, result);
    }
    return 1;
}
}   // namespace f4m_141378840

// @f4 0x1413788a0
// <lambda_381c7b3e9bb0f3141cc09bca24bc8404>::operator()   bgsgamevm.cpp:1938
namespace f4m_1413788b0 {
void BSFixedString_ctor(uint64_t*);
char* BSFixedString_QString(uint64_t*);
void BSStringT_SPrintF(void*, const char*, char*);
void BSFixedString_op_shift_left(char*, char*);
void BSFixedString_dtor(uint64_t*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void lambda_381c7b3e_op_call(char* arg0, char* arg1)
{
    struct Local20 {
        uint64_t f0;
        uint64_t unused8;
        uint64_t unused10;
        uint64_t unused18;
        uint64_t unused20;
        uint64_t unused28;
        uint64_t unused30;
        uint64_t unused38;
        uint64_t unused40;
        uint64_t unused48;
        uint64_t unused50;
        uint64_t unused58;
        uint64_t unused60;
        uint64_t unused68;
        uint64_t unused70;
        uint64_t unused78;
        uint64_t unused80;
        uint64_t unused88;
        uint64_t unused90;
        uint64_t unused98;
        uint64_t unusedA0;
        uint64_t unusedA8;
        uint64_t unusedB0;
        uint64_t unusedB8;
        uint64_t unusedC0;
        uint64_t unusedC8;
        uint64_t unusedD0;
        uint64_t unusedD8;
        uint64_t unusedE0;
        uint64_t unusedE8;
        uint64_t unusedF0;
        uint64_t unusedF8;
        uint64_t unused100;
        uint64_t unused108;
        uint64_t unused110;
        uint64_t unused118;
        uint64_t unused120;
        uint64_t unused128;
        uint64_t unused130;
        uint64_t unused138;
        uint64_t unused140;
        uint64_t unused148;
        uint64_t unused150;
        uint64_t unused158;
        uint64_t unused160;
        uint64_t unused168;
        uint64_t unused170;
        uint64_t unused178;
        uint64_t unused180;
        uint64_t unused188;
        uint64_t unused190;
        uint64_t unused198;
        uint64_t unused1A0;
        uint64_t unused1A8;
        uint64_t unused1B0;
        uint64_t unused1B8;
        uint64_t unused1C0;
        uint64_t unused1C8;
        uint64_t unused1D0;
        uint64_t unused1D8;
        uint64_t unused1E0;
        uint64_t unused1E8;
        uint64_t unused1F0;
        uint64_t unused1F8;
        uint64_t unused200;
        uint64_t unused208;
        uint64_t unused210;
        uint64_t unused218;
        uint64_t unused220;
        uint64_t unused228;
        uint64_t unused230;
        uint64_t unused238;
        uint64_t unused240;
        uint64_t unused248;
        uint64_t unused250;
        uint64_t unused258;
        uint64_t unused260;
        uint64_t unused268;
        uint64_t unused270;
        uint64_t unused278;
        uint64_t unused280;
        uint64_t unused288;
        uint64_t unused290;
        uint64_t unused298;
        uint64_t unused2A0;
        uint64_t unused2A8;
        uint64_t unused2B0;
        uint64_t unused2B8;
        uint64_t unused2C0;
        uint64_t unused2C8;
        uint64_t unused2D0;
        uint64_t unused2D8;
        uint64_t unused2E0;
        uint64_t unused2E8;
        uint64_t unused2F0;
        uint64_t unused2F8;
        uint64_t unused300;
        uint64_t unused308;
        uint64_t unused310;
        uint64_t unused318;
        uint64_t unused320;
        uint64_t unused328;
        uint64_t unused330;
        uint64_t unused338;
        uint64_t unused340;
        uint64_t unused348;
        uint64_t unused350;
        uint64_t unused358;
        uint64_t unused360;
        uint64_t unused368;
        uint64_t unused370;
        uint64_t unused378;
        uint64_t unused380;
        uint64_t unused388;
        uint64_t unused390;
        uint64_t unused398;
        uint64_t unused3A0;
        uint64_t unused3A8;
        uint64_t unused3B0;
        uint64_t unused3B8;
        uint64_t unused3C0;
        uint64_t unused3C8;
        uint64_t unused3D0;
        uint64_t unused3D8;
        uint64_t unused3E0;
        uint64_t unused3E8;
        uint64_t unused3F0;
        uint64_t unused3F8;
        char* f400;
        uint32_t f408;
    };
    Local20 out1;
    uint64_t out2;
    BSFixedString_ctor(&out2);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value3 = *reinterpret_cast<char**>(arg0);
    char* value4 = *reinterpret_cast<char**>((value2 + 0x1E0));
    (*reinterpret_cast<void (***)(char*, char*, uint64_t*)>((value2 + 0x1E0)))[15]((value2 + 0x1E0), value3, &out2);
    out1.f400 = 0;
    out1.f408 = 0;
    char* result6 = BSFixedString_QString(&out2);
    BSStringT_SPrintF(&out1, "Persistence information for %s:", result6);
    char* value8 = out1.f400;
    char* value9 = value8 != 0 ? value8 : DAT_142c4bb83;
    BSFixedString_op_shift_left(arg1, value9);
    out1.f400 = 0;
    BSFixedString_dtor(&out2);
}
}   // namespace f4m_1413788b0

// @f4 0x141378960
// <lambda_452e38260b64d797ca29636ec9f36734>::<lambda_452e38260b64d797ca29636ec9f36734>   bgsgamevm.cpp:1997
namespace f4m_141378970 {
void BSFixedString_ctor_3(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* lambda_452e3826_ctor(char* p0, char* p1, void* p2, char* p3)
{
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x8) - 0x8)) = v1;
    BSFixedString_ctor_3((p0 + 0x8), p2);
    *reinterpret_cast<char**>((p0 + 0x10)) = p3;
    return p0;
}
}   // namespace f4m_141378970

// @f4 0x141378ac0
// <lambda_4483c9eba9e8e929c6fbe34db5737047>::operator()   bgsgamevm.cpp:2371
namespace f4m_141378ad0 {
// Stand-in for an interned string handle: one pointer, assigned from a text pointer.
struct BSFixedString
{
    const char* handle;
};

// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char DAT_142d93000;
extern char DAT_142c4bb83;

void* BSFixedString_QString(void* object);

void BSFixedString_op_shift_left(BSFixedString* target, const char* text);
void BSStringT_SPrintF(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void lambda_4483c9eb_op_call(Owner* owner, BSFixedString* target, void* unusedContext)
{
    FormatBuffer buffer;
    void* first = BSFixedString_QString(owner->second);
    void* second = BSFixedString_QString(owner->first);
    BSStringT_SPrintF(&buffer, &DAT_142d93000, second, first);
    const char* text = buffer.result ? buffer.result : &DAT_142c4bb83;
    BSFixedString_op_shift_left(target, text);
}
}   // namespace f4m_141378ad0

// @f4 0x141378b70
// <lambda_70e12aa87cdb5e4e1e3e37e250caedc3>::operator()   bgsgamevm.cpp:2392
namespace f4m_141378b80 {
struct BSFixedString {
    uint64_t bits;
};

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void BSFixedString_op_shift_left(BSFixedString* name, const char* text);
void BSScript_Object_CastToString(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* BSFixedString_QString(void* node);
void BSStringT_SPrintF(TextBuilder* builder, const char* format, void* value, char* text);

extern char DAT_142d93050;
extern char DAT_142c4bb83;

void lambda_70e12aa8_op_call(NodeOuter* self, BSFixedString* result) {
    char text[0x400];
    BSScript_Object_CastToString(self->middle->inner, text, 0x400, 0);
    TextBuilder builder;
    builder.value = 0;
    builder.length = 0;
    void* node = BSFixedString_QString(self->node);
    BSStringT_SPrintF(&builder, &DAT_142d93050, node, text);
    const char* value = builder.value;
    BSFixedString_op_shift_left(result, value != 0 ? value : &DAT_142c4bb83);
}
}   // namespace f4m_141378b80

// @f4 0x141378c30
// <lambda_ad1e7e20c912169c90e4c6fa3cb88592>::operator()   bgsgamevm.cpp:2416
namespace f4m_141378c40 {
struct BSFixedString {
    uint64_t bits;
};

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void BSFixedString_op_shift_left(BSFixedString* name, const char* text);
void BSScript_Object_CastToString(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* BSFixedString_QString(void* node);
void BSStringT_SPrintF(TextBuilder* builder, const char* format, void* value, char* text);

extern char DAT_142d930c0;
extern char DAT_142c4bb83;

void lambda_ad1e7e20_op_call(NodeOuter* self, BSFixedString* result) {
    char text[0x400];
    BSScript_Object_CastToString(self->middle->inner, text, 0x400, 0);
    TextBuilder builder;
    builder.value = 0;
    builder.length = 0;
    void* node = BSFixedString_QString(self->node);
    BSStringT_SPrintF(&builder, &DAT_142d930c0, node, text);
    const char* value = builder.value;
    BSFixedString_op_shift_left(result, value != 0 ? value : &DAT_142c4bb83);
}
}   // namespace f4m_141378c40

// @f4 0x141378cf0
// <lambda_4b1b555910ca3777fc5821bc75fb556c>::operator()   bgsgamevm.cpp:2439
namespace f4m_141378d00 {
struct BSFixedString {
    uint64_t bits;
};

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void BSFixedString_op_shift_left(BSFixedString* name, const char* text);
void BSScript_Object_CastToString(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* BSFixedString_QString(void* node);
void BSStringT_SPrintF(TextBuilder* builder, const char* format, void* value, char* text);

extern char DAT_142d93130;
extern char DAT_142c4bb83;

void lambda_4b1b5559_op_call(NodeOuter* self, BSFixedString* result) {
    char text[0x400];
    BSScript_Object_CastToString(self->middle->inner, text, 0x400, 0);
    TextBuilder builder;
    builder.value = 0;
    builder.length = 0;
    void* node = BSFixedString_QString(self->node);
    BSStringT_SPrintF(&builder, &DAT_142d93130, node, text);
    const char* value = builder.value;
    BSFixedString_op_shift_left(result, value != 0 ? value : &DAT_142c4bb83);
}
}   // namespace f4m_141378d00

// @f4 0x141378db0
// <lambda_f4e053b2a5fdfe57e54fdfe6a9861709>::operator()   bgsgamevm.cpp:2475
namespace f4m_141378dc0 {
// src: PC_PDB_2019 0x141378dc0

class BSFixedString {
public:
    const char* pData;
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char*);
    const char* QString() const;
};

template <class T, int N, class Policy>
class BSStringT;

class FixedLengthMemoryManagementPol {
public:
};

template <class T, int N, class Policy>
class BSStringT {
public:
    char m_buffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    int SPrintF(const char*, ...);
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> Buffer;

struct Quest {
    void** vtable;
    char pad08[0x0c];
    unsigned int formID;
    const char* GetFormEditorID() const {
        return ((const char* (*)(const Quest*))vtable[0x3a])(this);
    }
};

struct Lambda {
    Quest* quest;
    unsigned short stage;
    const std::function<void(BSFixedString&)>& getSourceName;
};

extern const char DAT_142c4bb83;

void lambda_f4e053b2_op_call(const Lambda* self, BSFixedString& arError) throw()
{
    BSFixedString sourceName;
    if (self->getSourceName) {
        self->getSourceName(sourceName);
    } else {
        sourceName = "<unknown>";
    }

    Buffer buffer;
    const char* sourceNameText = sourceName.QString();
    Quest* quest = self->quest;
    unsigned int formID = quest->formID;
    unsigned short stage = self->stage;
    const char* questName = quest->GetFormEditorID();
    buffer.SPrintF("%s (%08X): Quest stage %u set by %s",
                   questName, formID, stage, sourceNameText);
    arError = buffer.pString ? buffer.pString : &DAT_142c4bb83;
}
}   // namespace f4m_141378dc0

// @f4 0x141378ef0
// <lambda_06310060173b6edb3d4ab2762098609d>::operator()   bgsgamevm.cpp:2716
namespace f4m_141378f00 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* pData;
};

class FixedLengthMemoryManagementPol;

template <class T, unsigned N, class P> class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : ""; }

    T acBuffer[N];
    T* pString;
    uint32_t uiLength;
};

struct VersionErrorFunctor
{
    const uint16_t* pVersion;

    void operator()(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x141378f00
void VersionErrorFunctor::operator()(BSFixedString& arsError) const
{
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> kMessage;
    kMessage.SPrintF("GameVM save file version number is too new. Expected %u or lower, found %u", 0x11, *pVersion);
    arsError = kMessage.c_str();
}
}   // namespace f4m_141378f00

// @f4 0x141379010
// <lambda_c44894a3c61c9f7bda60497d55fd495f>::operator()   bgsgamevm.cpp:3031
namespace f4m_141379020 {
extern "C" {
    extern const char DAT_142d93390[];
    extern const char DAT_142c4bb83[];
    void BSStringT_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_op_shift_left(void* dst, const char* s);
}

struct _FmtBuf_141379020 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141379020() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141379020(void*** a, void* dst) {
    _FmtBuf_141379020 b;
    BSStringT_SPrintF(&b, DAT_142d93390, **a);
    BSFixedString_op_shift_left(dst, b.CStr());
}
}   // namespace f4m_141379020

// @f4 0x141379080
// <lambda_be5b9ff71f6441ac31f8aaba06abaf3f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141379090 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_be5b9ff7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141379090

// @f4 0x141379100
// <lambda_aef38fe043975c88a89b839667e9182f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141379110 {
extern char* DAT_1438ccfd0;
extern void BSResource_Streamer_RescheduleEntry_3(void*, void*, uint32_t);

// Param1: dword at +0x00.
struct P1_187 {
    uint32_t f00;           // +0x00
};

bool lambda_aef38fe0_op_call(P1_187* p1, void** p2)
{
    void* v = *p2;
    if (v) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, v, p1->f00);
    }
    return false;
}
}   // namespace f4m_141379110

// @f4 0x141379170
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_141379180 {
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

// Builds the script variable for a game object of form type 0x40: finds the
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
            if (vm->GetScriptObjectType(0x40, typeInfo))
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
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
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
}   // namespace f4m_141379180

// @f4 0x1413793c0
// <lambda_54d1b4350ebd27934196bb41f15467b9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413793d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_54d1b435_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413793d0

// @f4 0x1413793e0
// <lambda_54d1b4350ebd27934196bb41f15467b9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413793f0 {
struct EventSource;

extern EventSource* DAT_1438ccfd8;

void BSResource_EntryDB_Force(EventSource* source, void* sink);

// Registers the sink with the global event source; always succeeds.
bool lambda_54d1b435(void* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_1413793f0

// @f4 0x141379470
// <lambda_e81fdcc50803db2d2d8a42929b73416c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141379480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e81fdcc5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141379480

// @f4 0x1413794c0
// <lambda_e81fdcc50803db2d2d8a42929b73416c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413794d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e81fdcc5(ManagedObject* const& object)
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
}   // namespace f4m_1413794d0

// @f4 0x141379520
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_141379530 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_141379530

// @f4 0x1413796b0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::SingleSimpleArgument<unsigned int> const    bstscrapfunction.h:74
namespace f4m_1413796c0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f3d8[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_1413796c0 {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable_1413796c0(const SingleSimpleArgumentCallable_1413796c0& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_1413796c0 {
    const void* vtable;
    SingleSimpleArgumentCallable_1413796c0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_1413796c0(const SingleSimpleArgumentCallable_1413796c0& source) : vtable(DAT_142d8f3d8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_1413796c0(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_1413796c0& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_1413796c0 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_1413796c0));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_1413796c0(callable) : 0;
    return function;
}
}   // namespace f4m_1413796c0

// @f4 0x141379950
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Add<BSScript::Object *>   bstobjectarena.h:195
namespace f4m_141379960 {
extern void** BSTObjectArena_Reserve(void* array);
extern void BSScript_Object_IncRef(void* object);
// src: reasoned name; appends and retains an object, returning its final index.
unsigned int AppendRetainedObject(void* array, void* object)
{
    void** slot = BSTObjectArena_Reserve(array);
    if (slot) {
        *slot = object;
        if (object)
            BSScript_Object_IncRef(object);
    }
    return *reinterpret_cast<unsigned int*>(static_cast<char*>(array) + 0x38) - 1;
}
}   // namespace f4m_141379960

// @f4 0x141379990
// BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Allocate<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >   bstfreelist.h:156
namespace f4m_1413799a0 {
// A ref-counted object: the count is the first member of this base (a derived class with a
// vtable has it at +8). DecRef returns the count after the decrement.
struct BSIntrusiveRefCounted
{
    void IncRef() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() throw() { return _InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1; }

    unsigned int uiRefCount;  // 0x00
};

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor() throw();

        unsigned int uiStackID;  // 0x10
    };
}

template <class T0>
struct BSTSmartPointerIntrusiveRefCount
{
    static T0* Acquire(T0* apPtr) throw()
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSIntrusiveRefCounted*>(apPtr)->uiRefCount));
        return apPtr;
    }

    static void Release(T0* apPtr) throw()
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs) throw() : pPtr(aRhs.pPtr) { T1<T0>::Acquire(pPtr); }
    BSTSmartPointer(T0* apPtr) throw() : pPtr(apPtr) { T1<T0>::Acquire(apPtr); }
    ~BSTSmartPointer() throw() { T1<T0>::Release(pPtr); }

    const BSTSmartPointer<T0, T1>& operator=(T0* apRhs) throw()
    {
        T0* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            T1<T0>::Acquire(apRhs);
            pPtr = apRhs;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer<T0, T1>& operator=(const BSTSmartPointer<T0, T1>& aRhs) throw()
    {
        T0* pOldPtr = pPtr;
        if (aRhs.pPtr != pOldPtr)
        {
            T1<T0>::Acquire(aRhs.pPtr);
            pPtr = aRhs.pPtr;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    T0* pPtr;  // 0x00
};

// One slot of a free list: the constructed element and the next free slot.
template <class T0>
struct BSTFreeListElem
{
    T0& Elem() { return *reinterpret_cast<T0*>(RawElem); }

    // Copies aP0 into the slot (the by-value parameter is the caller's copy of the argument).
    template <class T2>
    void ConstructElem(T2 aP0) throw()
    {
        if (this)
            new (&Elem()) T0(aP0);
    }

    unsigned char RawElem[sizeof(T0)];  // 0x00: the element
    BSTFreeListElem<T0>* pNext;         // 0x08
};

template <class T0>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();

    // src: PC_PDB_2019 0x1413799a0
    template <class T2>
    bool Allocate(BSTFreeListElem<T0>*& apResult, T2 aP0)
    {
        // Take the lock (0 = free), pop the head of the free list, release the lock (1 = held).
        bool bResult;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
        }
        _mm_mfence();
        if (pFree)
        {
            apResult = pFree;
            pFree = apResult->pNext;
            apResult->pNext = 0;
            bResult = true;
        }
        else
        {
            bResult = false;
            apResult = 0;
        }
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 0, 1);

        // Q14: the functor pointer is read once, right after the unlock, so that this one load serves
        // the copy into the slot and the release of the parameter on both ways out (the game's code
        // loads it before the bResult test). The test of pPtr keeps that load ahead of the branch;
        // it changes nothing on this path, where bResult is already false.
        GameScript::DelayFunctor* pPtr = aP0.pPtr;
        if (bResult)
        {
            apResult->ConstructElem(aP0);
            return true;
        }
        if (pPtr == 0)
            return false;
        return bResult;
    }

    unsigned int uiLock;              // 0x08
    BSTFreeListElem<T0>* pFree;       // 0x10
};

typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> DelayFunctorPtr;

// The instantiation the game keeps (BGSGameVM.cpp).
template bool BSTFreeList<DelayFunctorPtr>::Allocate<DelayFunctorPtr>(BSTFreeListElem<DelayFunctorPtr>*& apResult, DelayFunctorPtr aP0);
}   // namespace f4m_1413799a0

// @f4 0x141379ad0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:606
namespace f4m_141379ae0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141379ae0
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry141379ae0* next;
};

struct ScatterTable141379ae0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141379ae0* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_141379ae0(ScatterTable141379ae0* table, ScatterTableEntry141379ae0* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141379ae0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141379ae0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141379ae0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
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
}   // namespace f4m_141379ae0

// @f4 0x141379cb0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::SingleSimpleArgument<unsigned int> const &>   bstscrapfunction.h:51
namespace f4m_141379cc0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8f3d8[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_141379cc0 {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable_141379cc0(const SingleSimpleArgumentCallable_141379cc0& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_141379cc0 {
    const void* vtable;
    SingleSimpleArgumentCallable_141379cc0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_141379cc0(const SingleSimpleArgumentCallable_141379cc0& source) : vtable(DAT_142d8f3d8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_141379cc0(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_141379cc0& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_141379cc0 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_141379cc0));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_141379cc0(callable) : 0;
    return function;
}
}   // namespace f4m_141379cc0

// @f4 0x141379d90
// Find<BSTEventSink<GameScript::StatsEvent> *,ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *,BSTEventSink<GameScript::StatsEvent> *>,BSTArrayHeapAllocator,BSTEventSink<GameScript::StatsEvent>    bstarrayalg.h:197
namespace f4m_141379da0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141379da0

// @f4 0x141379de0
// Find<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator,BSTEventSink<GameScript::StatsEvent> *>   bstarrayalg.h:220
namespace f4m_141379df0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141379df0

// @f4 0x141379e80
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::EffectEventRelayFunctor>   bstarray.h:676
namespace f4m_141379e90 {
struct Target_141379e90 { virtual void v0(); };

struct Sub_141379e90 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual Sub_141379e90* Add(uint32_t id, void* item);
};

struct Mgr_141379e90 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual void Apply(Sub_141379e90* s, void* ctx, void* a, void* b, void* c);
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual Sub_141379e90* GetSub();
};

struct Item_141379e90 {
    char pad[0x8c];
    uint16_t count;
};

struct Ctx_141379e90 {
    void* p00;
    void* p08;
    Mgr_141379e90* mgr;
    void* p18;
    char p20[8];
};

struct List_141379e90 {
    Item_141379e90** data;
    uint64_t pad08;
    uint32_t size;

    Item_141379e90** begin() { return size == 0 ? 0 : data; }
    Item_141379e90** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach(List_141379e90* list, Ctx_141379e90* ctx)
{
    Item_141379e90** it = list->begin();
    Item_141379e90** last = list->end();
    for (; it != last; ++it) {
        Item_141379e90* item = *it;
        if (item && item->count) {
            Sub_141379e90* s = ctx->mgr->GetSub();
            Sub_141379e90* r = s->Add(0xa3, *it);
            ctx->mgr->Apply(r, ctx, ctx->p08, ctx->p18, ctx->p20);
        }
    }
    return 1;
}
}   // namespace f4m_141379e90

// @f4 0x141379f30
// ActiveEffectList::ForEach<`anonymous namespace'::EffectEventRelayFunctor>   magictarget.h:62
namespace f4m_141379f40 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ProcessUnk18();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ProcessUnk18()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_141379f40

// @f4 0x141379f50
// BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::ForEach<`anonymous namespace'::SaveDelayedFunctorsFunctor>   bstmessagequeue.h:467
namespace f4m_141379f60 {
struct Node_141379f60
{
    void* data;                 // 0x00
    Node_141379f60* next;       // 0x08
};

struct Query_141379f60
{
    bool ok;                    // 0x00
    void* arg;                  // 0x08
};

bool GameScript_DelayFunctor_Save(void* data, void* arg) throw();

struct Registry_141379f60
{
    char pad00[8];
    volatile long lock;         // 0x08
    char pad0c[0x0c];
    Node_141379f60* head;       // 0x18

    void BSTCommonLLMessageQueue_ForEach(Query_141379f60* q);
};

void Registry_141379f60::BSTCommonLLMessageQueue_ForEach(Query_141379f60* q)
{
    bool acquired;
    do {
        acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    } while (!acquired);
    _mm_mfence();
    for (Node_141379f60* node = head; node; node = node->next)
    {
        q->ok = q->ok && GameScript_DelayFunctor_Save(node->data, q->arg);
        if (!q->ok)
            break;
    }
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace f4m_141379f60

// @f4 0x14137a000
// MagicTarget::ForEachActiveEffect<`anonymous namespace'::EffectEventRelayFunctor>   magictarget.h:258
namespace f4m_14137a010 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_14137a010

// @f4 0x14137a040
// GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<<lambda_d9281a0a2b23aa21a9e0a0f8519828da> > >   gridcell.h:118
namespace f4m_14137a050 {
struct GridEntry_14137a050
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_14137a050** GridCellArray_Get(Grid* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference(GridEntry_14137a050* entry, void* target);

int GridCellArray_ForEachAttachedCell(Grid* grid, void** target, GridEntry_14137a050* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_14137a050* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = TESObjectCELL_ForEachReference(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_14137a050

// @f4 0x14137a0f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1520
namespace f4m_14137a100 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int SaveUserLogFunctor_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = SaveUserLogFunctor_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_14137a100

// @f4 0x14137a190
// TES::ForEachLoadedCell<ForEachReferenceFunc<<lambda_d9281a0a2b23aa21a9e0a0f8519828da> > >   tes.h:522
namespace f4m_14137a1a0 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* tes_f;
extern "C" int GridCellArray_ForEachAttachedCell(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* TES_GetSkyCell(const TES_14053fd70* apTES);
extern "C" int TESObjectCELL_ForEachReference(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int TES_ForEachLoadedCell(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)tes_f + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = TES_GetSkyCell(self);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_14137a1a0

// @f4 0x14137a220
// TES::ForEachLoadedReference<<lambda_d9281a0a2b23aa21a9e0a0f8519828da> >   tes.h:728
namespace f4m_14137a230 {
// src: PC_PDB_2019 0x14137a230
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_d9281a0a2b23aa21a9e0a0f8519828da;
typedef lambda_d9281a0a2b23aa21a9e0a0f8519828da LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell(const ForEachReferenceFunc<LoadedRefFunc>& func, TESObjectCELL* apStartCell);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference(const LoadedRefFunc& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x14137a230
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    // Q14: End the grid callback's lifetime before visiting an individual cell.
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell(func, apStartCell);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference(arFunc);
done:
    return result;
}
}   // namespace f4m_14137a230

// @f4 0x14137a370
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:342
namespace f4m_14137a380 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_14137a380

// @f4 0x14137a3e0
// BSTSingletonSDM<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM<GameVM *>   bstsingleton.h:186
namespace f4m_14137a3f0 {
extern unsigned char DAT_145add7a0[];
extern void* DAT_145add3b8;
void* GameScript_BasicEventHandler_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145add3b8 == 0)
    {
        DAT_145add3b8 = GameScript_BasicEventHandler_ctor(DAT_145add7a0, apArg1);
    }
}
}   // namespace f4m_14137a3f0

// @f4 0x14137a410
// BSTSingletonSDM<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM<GameVM *>   bstsingleton.h:186
namespace f4m_14137a420 {
extern unsigned char DAT_145add9c0[];
extern void* DAT_145adcc80;
void* GameScript_FragmentEventHandler_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145adcc80 == 0)
    {
        DAT_145adcc80 = GameScript_FragmentEventHandler_ctor(DAT_145add9c0, apArg1);
    }
}
}   // namespace f4m_14137a420

// @f4 0x14137a440
// BSTSingletonSDM<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM<GameVM *>   bstsingleton.h:186
namespace f4m_14137a450 {
extern unsigned char DAT_145adda30[];
extern void* DAT_145adcde0;
void* GameScript_InventoryEventHandler_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_3(void* apArg1)
{
    if (DAT_145adcde0 == 0)
    {
        DAT_145adcde0 = GameScript_InventoryEventHandler_ctor(DAT_145adda30, apArg1);
    }
}
}   // namespace f4m_14137a450

// @f4 0x14137a470
// BSTSingletonSDM<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM<GameVM *>   bstsingleton.h:186
namespace f4m_14137a480 {
extern unsigned char DAT_145addab0[];
extern void* DAT_1459da230;
void* GameScript_TimerEventHandler_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_4(void* apArg1)
{
    if (DAT_1459da230 == 0)
    {
        DAT_1459da230 = GameScript_TimerEventHandler_ctor(DAT_145addab0, apArg1);
    }
}
}   // namespace f4m_14137a480

// @f4 0x14137a4a0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler> > >::InitSDM<GameVM *>   bstsingleton.h:111
namespace f4m_14137a4b0 {
extern unsigned char DAT_145add7a0[];
extern void* DAT_145add3b8;
void* GameScript_BasicEventHandler_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145add3b8 == 0)
    {
        DAT_145add3b8 = GameScript_BasicEventHandler_ctor(DAT_145add7a0, apArg1);
    }
}
}   // namespace f4m_14137a4b0

// @f4 0x14137a4d0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler> > >::InitSDM<GameVM *>   bstsingleton.h:111
namespace f4m_14137a4e0 {
extern unsigned char DAT_145add9c0[];
extern void* DAT_145adcc80;
void* GameScript_FragmentEventHandler_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145adcc80 == 0)
    {
        DAT_145adcc80 = GameScript_FragmentEventHandler_ctor(DAT_145add9c0, apArg1);
    }
}
}   // namespace f4m_14137a4e0

// @f4 0x14137a500
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler> > >::InitSDM<GameVM *>   bstsingleton.h:111
namespace f4m_14137a510 {
extern unsigned char DAT_145adda30[];
extern void* DAT_145adcde0;
void* GameScript_InventoryEventHandler_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_3(void* apArg1)
{
    if (DAT_145adcde0 == 0)
    {
        DAT_145adcde0 = GameScript_InventoryEventHandler_ctor(DAT_145adda30, apArg1);
    }
}
}   // namespace f4m_14137a510

// @f4 0x14137a530
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler> > >::InitSDM<GameVM *>   bstsingleton.h:111
namespace f4m_14137a540 {
extern unsigned char DAT_145addab0[];
extern void* DAT_1459da230;
void* GameScript_TimerEventHandler_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_4(void* apArg1)
{
    if (DAT_1459da230 == 0)
    {
        DAT_1459da230 = GameScript_TimerEventHandler_ctor(DAT_145addab0, apArg1);
    }
}
}   // namespace f4m_14137a540

// @f4 0x14137a560
// IsInArray<BSTEventSink<GameScript::StatsEvent> *,ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *,BSTEventSink<GameScript::StatsEvent> *>,BSTArrayHeapAllocator,BSTEventSink<GameScript::StatsEv   bstarrayalg.h:305
namespace f4m_14137a570 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent>*, BSTEventSink<GameScript::StatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkGameScript_StatsEventEqualFunctor {
    bool operator()(const BSTEventSinkGameScript_StatsEvent* a, const BSTEventSinkGameScript_StatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkGameScript_StatsEventPtrArray& array, BSTEventSinkGameScript_StatsEvent*& key, BSTEventSinkGameScript_StatsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkGameScript_StatsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14137a570

// @f4 0x14137a5c0
// IsInArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator,BSTEventSink<GameScript::StatsEvent> *>   bstarrayalg.h:310
namespace f4m_14137a5d0 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkGameScript_StatsEventPtrArray& array, BSTEventSinkGameScript_StatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkGameScript_StatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14137a5d0

// @f4 0x14137a620
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:962
namespace f4m_14137a630 {
struct ObjectPool;

struct RefSlot;
struct EntryObject_14137a630;
// src: RTTI
struct Entry;

void BSScript_BoundScript_ClearProperties(void*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void BSFixedString_dtor(RefSlot*);

extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct EntryTable_14137a630 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

// src: RTTI
struct Entry {
    void* unk00;
    EntryObject_14137a630* object;
    int64_t unk10;
};

struct EntryObject_14137a630 {
    long refCount;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

int BSTScatterTableBase_KillTable(EntryTable_14137a630* self, void (*callback)(Entry*, void*), bool freeAll)
{
    Entry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                callback(entry, &entry->object);
                EntryObject_14137a630* object = entry->object;
                entry->unk10 = 0;
                if (object != nullptr)
                {
                    if (_InterlockedDecrement(&object->refCount) == 0)
                    {
                        BSScript_BoundScript_ClearProperties(object);
                        BSFixedString_dtor((RefSlot*)&object->unk08);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
                        }
                        MemoryManager_Deallocate((ObjectPool*)&DAT_1438cc980, object, 0);
                    }
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            Entry* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
            }
            MemoryManager_Deallocate((ObjectPool*)&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_14137a630

// @f4 0x14137a740
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:962
namespace f4m_14137a750 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void FragmentSystem_PackageFragments_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        FragmentSystem_PackageFragments_dtor(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_14137a750

// @f4 0x14137a850
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaul   bstscattertable.h:962
namespace f4m_14137a860 {
extern char BSTScatterTableKernel_NoOpFunctor;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_3(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_4(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_3(&shared->payload, &BSTScatterTableKernel_NoOpFunctor, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14137a860

// @f4 0x14137a970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:962
namespace f4m_14137a980 {
extern char BSTScatterTableKernel_NoOpFunctor_2;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_5(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_6(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_5(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_2, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14137a980

// @f4 0x14137aa90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:962
namespace f4m_14137aaa0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void FragmentSystem_SceneFragments_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_7(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        FragmentSystem_SceneFragments_dtor(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_14137aaa0

// @f4 0x14137aba0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:962
namespace f4m_14137abb0 {
extern char BSTScatterTableKernel_NoOpFunctor;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_3(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_8(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_3(&shared->payload, &BSTScatterTableKernel_NoOpFunctor, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14137abb0

// @f4 0x14137acc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:962
namespace f4m_14137acd0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_9(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14137acd0

// @f4 0x14137ad80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:962
namespace f4m_14137ad90 {
// Empties a hash table: hands every used entry to a callback, destroys its value and optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown14137ad90Object;

int BSScript_Object_DecRef(Unknown14137ad90Object* object);
void BSScript_Object_dtor(Unknown14137ad90Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Holds a reference to an Unknown14137ad90Object.
class Unknown14137ad90Ref {
public:
    ~Unknown14137ad90Ref()
    {
        Unknown14137ad90Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown14137ad90Object* object;
};

// An 8-byte member of a table value; the class is not identified yet.
struct Unknown14137ad90Member;
void BSScript_MergedBoundScript_dtor(Unknown14137ad90Member* member);

struct Unknown14137ad90Member
{
    ~Unknown14137ad90Member() { BSScript_MergedBoundScript_dtor(this); }

    uint64_t unk00;
};

// The part of a table value that only exists for type 1.
struct Unknown14137ad90ValueData
{
    Unknown14137ad90Ref ref;
    Unknown14137ad90Member member;
};

struct Unknown14137ad90Value
{
    uint32_t type;
    uint32_t unk04;
    Unknown14137ad90ValueData data;
    uint64_t unk20;
};

struct Unknown14137ad90Entry
{
    uint64_t key;
    Unknown14137ad90Value value;
    Unknown14137ad90Entry* next;
};

class Unknown14137ad90Table
{
public:
    typedef void (*EntryCallback)(Unknown14137ad90Entry* entry, Unknown14137ad90Value* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown14137ad90Entry* entries;
};

void Unknown14137ad90Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown14137ad90Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                Unknown14137ad90Value* value = &entry->value;
                callback(entry, value);
                entry->next = 0;
                if (value->type == 1) {
                    value->data.member.~Unknown14137ad90Member();
                    value->data.ref.~Unknown14137ad90Ref();
                }
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace f4m_14137ad90

// @f4 0x14137aeb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:962
namespace f4m_14137aec0 {
extern void BSScript_BoundScript_ClearProperties(void* p);
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_14137aec0(void* p) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, p, false);
}

struct BoundScript_14137aec0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t str;
};

struct SmallSharedArr_14137aec0 {
    uint32_t size;
    uint32_t unk04;
    BoundScript_14137aec0* ptr;

    __forceinline ~SmallSharedArr_14137aec0() {
        if (size == 1) {
            BoundScript_14137aec0* p = ptr;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                BSScript_BoundScript_ClearProperties(p);
                BSFixedString_dtor(&p->str);
                BSFree_14137aec0(p);
            }
        }
    }
};

struct ScatterEntry_14137aec0 {
    uint64_t key;
    SmallSharedArr_14137aec0 value;
    ScatterEntry_14137aec0* next;

    __forceinline ~ScatterEntry_14137aec0() {
        next = 0;
    }
};

typedef void (*Callback_14137aec0)(const uint64_t&, const SmallSharedArr_14137aec0&);

struct ScatterTableBase_14137aec0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14137aec0* sentinel;
    uint64_t unk18;
    ScatterEntry_14137aec0* entries;

    void KillTable(Callback_14137aec0 fn, bool freeMem);
};

// src: PC_PDB_2019 0x14137aec0
void ScatterTableBase_14137aec0::KillTable(Callback_14137aec0 fn, bool freeMem) {
    ScatterEntry_14137aec0* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_14137aec0();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_14137aec0(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_14137aec0

// @f4 0x14137afd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:962
namespace f4m_14137afe0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

class Owned_14137afe0
{
public:
    virtual ~Owned_14137afe0();
};

struct Entry_14137afe0
{
    BSFixedString_FUN_141b41e60 name;   // 0x00
    Owned_14137afe0* object;            // 0x08
    void* handle;                       // 0x10
};

struct Table_14137afe0
{
    char pad00[4];
    uint32_t count;             // 0x04
    uint32_t size;              // 0x08
    uint32_t size2;             // 0x0c
    char pad10[0x10];
    Entry_14137afe0* entries;   // 0x20

    void BSTScatterTableBase_KillTable_10(void* unused, bool freeMemory);
};

void Table_14137afe0::BSTScatterTableBase_KillTable_10(void* unused, bool freeMemory)
{
    Entry_14137afe0* entry = entries;
    if (entry)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (entry->handle)
                {
                    if (entry->object)
                        delete entry->object;
                    entry->handle = 0;
                    entry->name.~BSFixedString_FUN_141b41e60();
                }
                ++entry;
            } while (n != 0);
        }
        if (freeMemory)
        {
            void* memory = entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
            count = 0;
            entries = 0;
        }
    }
    else
        count = 0;
    size = count;
    size2 = count;
}
}   // namespace f4m_14137afe0

// @f4 0x14137b0a0
// BSScript::ErrorLogger::PostError<char const [16]>   bsscripterrorlogger.h:236
namespace f4m_14137b0b0 {
extern char DAT_142d8dce0;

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
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b0b0

// @f4 0x14137b120
// BSScript::ErrorLogger::PostError<char const [18]>   bsscripterrorlogger.h:236
namespace f4m_14137b130 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b130

// @f4 0x14137b1a0
// BSScript::ErrorLogger::PostError<char const [21]>   bsscripterrorlogger.h:236
namespace f4m_14137b1b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b1b0

// @f4 0x14137b220
// BSScript::ErrorLogger::PostError<char const [22]>   bsscripterrorlogger.h:236
namespace f4m_14137b230 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_4(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b230

// @f4 0x14137b2a0
// BSScript::ErrorLogger::PostError<char const [25]>   bsscripterrorlogger.h:236
namespace f4m_14137b2b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_5(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b2b0

// @f4 0x14137b320
// BSScript::ErrorLogger::PostError<char const [26]>   bsscripterrorlogger.h:236
namespace f4m_14137b330 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_6(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b330

// @f4 0x14137b3a0
// BSScript::ErrorLogger::PostError<char const [37]>   bsscripterrorlogger.h:236
namespace f4m_14137b3b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_7(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b3b0

// @f4 0x14137b420
// BSScript::ErrorLogger::PostError<char const [44]>   bsscripterrorlogger.h:236
namespace f4m_14137b430 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_8(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b430

// @f4 0x14137b4a0
// BSScript::ErrorLogger::PostError<char const [45]>   bsscripterrorlogger.h:236
namespace f4m_14137b4b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_9(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b4b0

// @f4 0x14137b520
// BSScript::ErrorLogger::PostError<char const [50]>   bsscripterrorlogger.h:236
namespace f4m_14137b530 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_10(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b530

// @f4 0x14137b5a0
// BSScript::ErrorLogger::PostError<char const [54]>   bsscripterrorlogger.h:236
namespace f4m_14137b5b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_11(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b5b0

// @f4 0x14137b620
// BSScript::ErrorLogger::PostError<char const [56]>   bsscripterrorlogger.h:236
namespace f4m_14137b630 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_12(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b630

// @f4 0x14137b6a0
// BSScript::ErrorLogger::PostError<char const [57]>   bsscripterrorlogger.h:236
namespace f4m_14137b6b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_13(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b6b0

// @f4 0x14137b720
// BSScript::ErrorLogger::PostError<char const [67]>   bsscripterrorlogger.h:236
namespace f4m_14137b730 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_14(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b730

// @f4 0x14137b7a0
// BSScript::ErrorLogger::PostError<char const [72]>   bsscripterrorlogger.h:236
namespace f4m_14137b7b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_15(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b7b0

// @f4 0x14137b820
// BSScript::ErrorLogger::PostError<char const [89]>   bsscripterrorlogger.h:236
namespace f4m_14137b830 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_16(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b830

// @f4 0x14137b8a0
// BSScript::ErrorLogger::PostError<char const [101]>   bsscripterrorlogger.h:236
namespace f4m_14137b8b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_17(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b8b0

// @f4 0x14137b920
// BSScript::ErrorLogger::PostError<char const [109]>   bsscripterrorlogger.h:236
namespace f4m_14137b930 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_18(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b930

// @f4 0x14137b9a0
// BSScript::ErrorLogger::PostError<char const [15]>   bsscripterrorlogger.h:236
namespace f4m_14137b9b0 {
extern char DAT_142d8dce0;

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

void BSScript_ErrorLogger_PostError_19(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137b9b0

// @f4 0x14137ba20
// BSScript::ErrorLogger::PostError<char const *>   bsscripterrorlogger.h:236
namespace f4m_14137ba30 {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* self, void* msg, uint32_t flags);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" uint8_t DAT_142d8dce0[];

struct Cls_14137ba30 {
    uint8_t unk00[0x10];
};

struct Msg_14137ba30 {
    void* vftable;
    void* unk08;
    uint8_t unk10[0x10];
};

extern "C" void BSScript_ErrorLogger_PostError_20(Cls_14137ba30* self, void** src, uint32_t flags)
{
    void* rbx = *src;
    Msg_14137ba30 msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = DAT_142d8dce0;
    msg.unk08 = rbx;
    BSFixedString_ctor(reinterpret_cast<uint8_t*>(&msg) + 0x10);
    BSScript_ErrorLogger_PostCachedError(self, &msg, flags);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(&msg) + 0x10);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace f4m_14137ba30

// @f4 0x14137baa0
// BSScript::ErrorLogger::PostError<<lambda_06310060173b6edb3d4ab2762098609d> >   bsscripterrorlogger.h:236
namespace f4m_14137bab0 {
extern char DAT_142d93488;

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

void BSScript_ErrorLogger_PostError_21(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d93488;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137bab0

// @f4 0x14137bb20
// BSScript::ErrorLogger::PostError<<lambda_381c7b3e9bb0f3141cc09bca24bc8404> >   bsscripterrorlogger.h:236
namespace f4m_14137bb30 {
extern char DAT_142d933e0;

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

void BSScript_ErrorLogger_PostError_22(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d933e0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137bb30

// @f4 0x14137bba0
// BSScript::ErrorLogger::PostError<<lambda_452e38260b64d797ca29636ec9f36734> >   bsscripterrorlogger.h:236
namespace f4m_14137bbb0 {
extern char DAT_142d933f8;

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

void BSScript_ErrorLogger_PostError_23(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d933f8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137bbb0

// @f4 0x14137bc20
// BSScript::ErrorLogger::PostError<<lambda_c44894a3c61c9f7bda60497d55fd495f> >   bsscripterrorlogger.h:236
namespace f4m_14137bc30 {
extern char DAT_142d934a0;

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

void BSScript_ErrorLogger_PostError_24(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d934a0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137bc30

// @f4 0x14137bca0
// BSScript::ErrorLogger::PostError<<lambda_f4e053b2a5fdfe57e54fdfe6a9861709> >   bsscripterrorlogger.h:236
namespace f4m_14137bcb0 {
extern char DAT_142d93470;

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

void BSScript_ErrorLogger_PostError_25(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d93470;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14137bcb0

// @f4 0x14137bff0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:438
namespace f4m_14137c000 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14137c000
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14137c000* m_next;     // 10

	ScatterEntry_14137c000(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14137c000* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14137c000* a_entry, ScatterEntry_14137c000* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14137c000
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14137c000* m_eolPtr;   // 10

	ScatterEntry_14137c000* BSTScatterTableKernel_GetNewEntry(ScatterEntry_14137c000* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14137c000* Find(ScatterEntry_14137c000* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14137c000* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_14137c000* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14137c000::BSTScatterTableKernel_SetAt(ScatterEntry_14137c000* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14137c000* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14137c000(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14137c000* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14137c000* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14137c000* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14137c000* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14137c000), entry, sizeof(ScatterEntry_14137c000));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14137c000

// @f4 0x14137c160
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1058
namespace f4m_14137c170 {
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
}   // namespace f4m_14137c170

// @f4 0x14137c1f0
// std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>::_ApplyX<enum BSContainer::ForEachResult,BSScript::Object *>   xrefwrap:431
namespace f4m_14137c200 {
char* BSTObjectArena_Reserve(char*);
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t std_Callable_obj_ApplyX(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* result3 = BSTObjectArena_Reserve(value1);
    if (result3 != 0) {
        *reinterpret_cast<char**>(result3) = value2;
        if (value2 != 0) {
            BSScript_Object_IncRef(value2);
        }
    }
    return 1;
}
}   // namespace f4m_14137c200

// @f4 0x14137c3e0
// BSMemStorageAllocated<BSMemStorageHeapAllocator>::BSMemStorageAllocated<BSMemStorageHeapAllocator>   bsmemstorage.h:73
namespace f4m_14137c3f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct BSIntrusiveRefCounted
{
    uint32_t refCount;  // 08

    BSIntrusiveRefCounted() : refCount(0) {}
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    BSStorage() : unk10(0), unk18(false) {}

    virtual void* DeleteThis(uint32_t flags);

    void* unk10;  // 10
    bool unk18;   // 18
};

class BSMemStorage : public BSStorage
{
public:
    BSMemStorage() : position(0), data(0) {}

    uint64_t size;      // 20
    uint64_t position;  // 28
    void* data;         // 30
};

class BSMemStorageHeapAllocator;

template <class Allocator>
class BSMemStorageAllocated : public BSMemStorage
{
public:
    BSMemStorageAllocated(uint64_t bufferSize);

    virtual void* DeleteThis(uint32_t flags);
};

// Allocates the storage's buffer from the heap.
template <>
BSMemStorageAllocated<BSMemStorageHeapAllocator>::BSMemStorageAllocated(uint64_t bufferSize)  // src: RTTI
{
    size = bufferSize;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    data = DAT_1438cc980.Allocate(bufferSize, 0, false);
}
}   // namespace f4m_14137c3f0

// @f4 0x14137c460
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14137c470 {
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
}   // namespace f4m_14137c470

// @f4 0x14137c480
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14137c490 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14137c490

// @f4 0x14137c4a0
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::BSTArray<unsigned __int64,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14137c4b0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14137c4b0

// @f4 0x14137c740
// BSTEventSource<GameScript::StatsEvent>::BSTEventSource<GameScript::StatsEvent>   bstevent.h:126
namespace f4m_14137c750 {
// One sink list of an event source: the array heap allocator and the element count.
// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct StatsSinkArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The lock fields are aliased so the pair can be read back whole after the two
// count stores, as the real BSSpinLock's volatile count requires.  src: PDB 1.10.155
struct StatsEventSource {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    StatsSinkArray pSinksA;                  // 0x08
    StatsSinkArray pPendingRegistersA;       // 0x20
    StatsSinkArray pPendingUnregistersA;     // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* a);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);

// BSTEventSource<GameScript::StatsEvent>::BSTEventSource<GameScript::StatsEvent>.  src: PDB 1.10.155
StatsEventSource* BSTEventSource_ctor(StatsEventSource* self)
{
    StatsSinkArray* pSinks = &self->pSinksA;
    self->mLock.owningThread = 0;
    self->mLockCount = 0;
    (void)self->mLockPair;
    BSTArrayHeapAllocator_ctor(&pSinks->allocator);
    BSTArrayBase_ctor(&pSinks->base);
    BSTArrayHeapAllocator_ctor(&self->pPendingRegistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingRegistersA.base);
    BSTArrayHeapAllocator_ctor(&self->pPendingUnregistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingUnregistersA.base);
    self->cNotifying = 0;
    return self;
}
}   // namespace f4m_14137c750

// @f4 0x14137cb30
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObj   bstobjectarena.h:145
namespace f4m_14137cb40 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14137cb40

// @f4 0x14137ceb0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::ErrorLogger *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::ErrorLogger *>   bstscattertable.h:1611
namespace f4m_14137cec0 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14137cec0

// @f4 0x14137cee0
// BSTScatterTableEntry<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_14137cef0 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14137cef0

// @f4 0x14137d250
// BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount>,512>::BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount>,512>   bstfreelist.h:350
namespace f4m_14137d260 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer
{
public:
    T* ptr;
};

namespace GameScript
{
class DelayFunctor;
}

template <class T, int N> class BSTStaticFreeList
{
public:
    struct Entry
    {
        Entry() throw() : next(0) {}
        char storage[sizeof(T)];
        Entry* next;
    };

    BSTStaticFreeList() throw();
    virtual ~BSTStaticFreeList() throw() {}

    volatile long lock;
    Entry* head;
    Entry entries[N];
};

template <class T, int N> BSTStaticFreeList<T, N>::BSTStaticFreeList() throw() : lock(0), head(0)
{
    head = &entries[0];
    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
    }
    _mm_mfence();
    Entry* it = &entries[0];
    for (int i = 0; i < N - 1; ++i)
    {
        it->next = it + 1;
        ++it;
    }
    it->next = 0;
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}

template class BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>;
}   // namespace f4m_14137d260

// @f4 0x14137d2e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:48
namespace f4m_14137d2f0 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTThreadScrapSTLAllocator_ctor(void* self)
{
    return self;
}
}   // namespace f4m_14137d2f0

// @f4 0x14137d2f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:41
namespace f4m_14137d300 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTThreadScrapSTLAllocator_ctor_2(void* self)
{
    return self;
}
}   // namespace f4m_14137d300

// @f4 0x14137d300
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil   bstscrapstlallocator.h:48
namespace f4m_14137d310 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTThreadScrapSTLAllocator_ctor_3(void* self)
{
    return self;
}
}   // namespace f4m_14137d310

// @f4 0x14137d310
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil   bstscrapstlallocator.h:41
namespace f4m_14137d320 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTThreadScrapSTLAllocator_ctor_4(void* self)
{
    return self;
}
}   // namespace f4m_14137d320

// @f4 0x14137d320
// BSScript::Internal::CachedErrorMessageImpl<<lambda_06310060173b6edb3d4ab2762098609d> >::CachedErrorMessageImpl<<lambda_06310060173b6edb3d4ab2762098609d> >   bsscripterrorlogger.h:159
namespace f4m_14137d330 {
extern char DAT_142d93488;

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
    object->vtable = &DAT_142d93488;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d330

// @f4 0x14137d360
// BSScript::Internal::CachedErrorMessageImpl<<lambda_381c7b3e9bb0f3141cc09bca24bc8404> >::CachedErrorMessageImpl<<lambda_381c7b3e9bb0f3141cc09bca24bc8404> >   bsscripterrorlogger.h:159
namespace f4m_14137d370 {
extern char DAT_142d933e0;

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
    object->vtable = &DAT_142d933e0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d370

// @f4 0x14137d3a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4483c9eba9e8e929c6fbe34db5737047> >::CachedErrorMessageImpl<<lambda_4483c9eba9e8e929c6fbe34db5737047> >   bsscripterrorlogger.h:159
namespace f4m_14137d3b0 {
extern char DAT_142d93410;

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
    object->vtable = &DAT_142d93410;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d3b0

// @f4 0x14137d3e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_452e38260b64d797ca29636ec9f36734> >::CachedErrorMessageImpl<<lambda_452e38260b64d797ca29636ec9f36734> >   bsscripterrorlogger.h:159
namespace f4m_14137d3f0 {
extern char DAT_142d933f8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_4(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d933f8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d3f0

// @f4 0x14137d420
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4b1b555910ca3777fc5821bc75fb556c> >::CachedErrorMessageImpl<<lambda_4b1b555910ca3777fc5821bc75fb556c> >   bsscripterrorlogger.h:159
namespace f4m_14137d430 {
extern char DAT_142d93458;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93458;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d430

// @f4 0x14137d460
// BSScript::Internal::CachedErrorMessageImpl<<lambda_70e12aa87cdb5e4e1e3e37e250caedc3> >::CachedErrorMessageImpl<<lambda_70e12aa87cdb5e4e1e3e37e250caedc3> >   bsscripterrorlogger.h:159
namespace f4m_14137d470 {
extern char DAT_142d93428;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_6(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93428;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d470

// @f4 0x14137d4a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad1e7e20c912169c90e4c6fa3cb88592> >::CachedErrorMessageImpl<<lambda_ad1e7e20c912169c90e4c6fa3cb88592> >   bsscripterrorlogger.h:159
namespace f4m_14137d4b0 {
extern char DAT_142d93440;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_7(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93440;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d4b0

// @f4 0x14137d4e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c44894a3c61c9f7bda60497d55fd495f> >::CachedErrorMessageImpl<<lambda_c44894a3c61c9f7bda60497d55fd495f> >   bsscripterrorlogger.h:159
namespace f4m_14137d4f0 {
extern char DAT_142d934a0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_8(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d934a0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d4f0

// @f4 0x14137d520
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f4e053b2a5fdfe57e54fdfe6a9861709> >::CachedErrorMessageImpl<<lambda_f4e053b2a5fdfe57e54fdfe6a9861709> >   bsscripterrorlogger.h:159
namespace f4m_14137d530 {
extern char DAT_142d93470;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_9(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d93470;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14137d530

// @f4 0x14137d670
// `anonymous namespace'::EffectEventRelayFunctor::EffectEventRelayFunctor   bgsgamevm.cpp:784
namespace f4m_14137d680 {
uint64_t BSFixedString_ctor_3();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t EffectEventRelayFunctor_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    BSFixedString_ctor_3();
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg6);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg6);
    if (value7 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value7)->value);
    return arg1;
}
}   // namespace f4m_14137d680

// @f4 0x14137d6d0
// `anonymous namespace'::EventCallbackAdapter::EventCallbackAdapter   bgsgamevm.cpp:334
namespace f4m_14137d6e0 {
extern const unsigned char DAT_142d929a8[];
extern const unsigned char DAT_142d92a18[];

// Intrusively reference-counted callback held by the adapter.  src: PDB 1.10.155
struct EventCallback {
    const void* vftable;
    volatile long refCount;
};

// Smart pointer that keeps the callback alive.  src: PDB 1.10.155
struct CallbackSmartPointer {
    EventCallback* ptr;
};

// Base of the callback adapters: a ref count, a spin lock, and the return value.  src: PDB 1.10.155
struct BaseCallbackAdapter {
    const void* volatile vftable;        // 0x00
    volatile uint32_t uiRefCount;        // 0x08
    union {
        BSSpinLock dataLock;             // 0x10
        struct {
            volatile uint32_t dataLockOwner;
            volatile uint32_t dataLockCount;
        };
        volatile uint64_t dataLockPair;
    };
    volatile uint32_t waitingCalls;      // 0x18
    union {
        volatile uint64_t complexTypeInfo; // 0x20
        volatile uint32_t rawType;         // 0x20
    } varType;
    volatile uint64_t returnValue;       // 0x28
};

// Adapter that forwards an event callback to the script stack.  src: PDB 1.10.155
struct EventCallbackAdapter : BaseCallbackAdapter {
    CallbackSmartPointer callback;       // 0x30
};

// src: PDB 1.10.155 (EventCallbackAdapter constructor)
EventCallbackAdapter* EventCallbackAdapter_ctor(EventCallbackAdapter* adapter, const CallbackSmartPointer* aspCallback)
{
    adapter->uiRefCount = 0;
    adapter->vftable = DAT_142d929a8;
    adapter->dataLock.owningThread = 0;
    adapter->dataLockCount = 0;
    (void)adapter->dataLockPair;
    adapter->waitingCalls = 0;
    adapter->varType.complexTypeInfo = 0;
    adapter->varType.rawType = 0;
    adapter->returnValue = 0;
    adapter->vftable = DAT_142d92a18;
    adapter->callback.ptr = aspCallback->ptr;
    if (aspCallback->ptr != nullptr)
        _InterlockedIncrement(&aspCallback->ptr->refCount);
    return adapter;
}
}   // namespace f4m_14137d6e0

// @f4 0x14137d720
// `anonymous namespace'::EventCallbackAdapter::EventCallbackAdapter   bgsgamevm.cpp:327
namespace f4m_14137d730 {
extern const void* const DAT_142d929a8;  // src: RTTI, BaseCallbackAdapter dispatch table
extern const void* const DAT_142d92a18;  // src: RTTI, EventCallbackAdapter dispatch table

namespace
{
// src: modding community
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : referenceCount(0) {}

    uint32_t referenceCount;
};

// src: reasoned name for the common callback object header
struct CallbackAdapterHeader
{
    CallbackAdapterHeader()
    {
        dispatchTable = &DAT_142d929a8;
    }

    const void* dispatchTable;
    BSIntrusiveRefCounted reference;
};

// src: reasoned name for a lock initialized for the callback queue
struct CallbackLock : BSSpinLock
{
    CallbackLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: reasoned name for the queue's allocation state
union CallbackAllocation
{
    CallbackAllocation() : reserved(0) { capacity = 0; }

    uint64_t reserved;
    uint32_t capacity;
};

// src: reasoned name for the callback array
struct CallbackQueue
{
    CallbackQueue() : count(0), storage(), callbacks(0) {}

    uint32_t count;
    CallbackAllocation storage;
    uint64_t callbacks;
};

// src: RTTI
class BaseCallbackAdapter : protected CallbackAdapterHeader
{
protected:
    explicit BaseCallbackAdapter(const void* adapterTable) : lock(CallbackLock()), queue()
    {
        dispatchTable = adapterTable;
    }

private:
    CallbackLock lock;
    CallbackQueue queue;
};

// src: reasoned name for an optional script event reference
struct ScriptEventReference
{
    ScriptEventReference() : event(0) {}

    void* event;
};

// src: RTTI
class EventCallbackAdapter : public BaseCallbackAdapter
{
public:
    EventCallbackAdapter();

private:
    ScriptEventReference eventSource;
};

// src: PC_PDB_2019 0x14137d730
EventCallbackAdapter::EventCallbackAdapter() : BaseCallbackAdapter(&DAT_142d92a18)
{
}
}
}   // namespace f4m_14137d730

// @f4 0x14137d760
// `anonymous namespace'::EventRelayFunctor::EventRelayFunctor   bgsgamevm.cpp:716
namespace f4m_14137d770 {
void BSFixedString_ctor_3(BSFixedString* self, const BSFixedString& other);

extern const void* DAT_142d92af0[];

struct RefCountedTarget
{
    const void* const* vtable;
    long refCount;
};

struct TargetPointer
{
    RefCountedTarget* object;
};

// Alias functor that relays a named event; holds the event name, four context values and a
// counted reference to the target.  src: RTTI (EventRelayFunctor, base TESObjectREFRDef::IAliasFunctor)
struct EventRelayFunctor
{
    const void* const* vtable;
    BSFixedString eventName;
    const void* unk10;
    const void* unk18;
    const void* unk20;
    const void* unk28;
    TargetPointer target;

    EventRelayFunctor* EventRelayFunctor_ctor(const BSFixedString& name, const void* a, const void* b, const void* c,
                                     const void* d, const TargetPointer& relayTarget);
};

EventRelayFunctor* EventRelayFunctor::EventRelayFunctor_ctor(const BSFixedString& name, const void* a, const void* b,
                                                    const void* c, const void* d, const TargetPointer& relayTarget)
{
    vtable = DAT_142d92af0;
    BSFixedString_ctor_3(&eventName, name);
    unk10 = a;
    unk18 = b;
    unk20 = c;
    unk28 = d;
    target.object = relayTarget.object;
    if (relayTarget.object)
        _InterlockedIncrement(&relayTarget.object->refCount);
    return this;
}
}   // namespace f4m_14137d770

// @f4 0x14137d800
// GameScript::FragmentSystem::FragmentSystem   bgsgamescriptfragmentsystem.h:37
namespace f4m_14137d810 {
extern uint32_t DAT_14381517c;
extern uint32_t DAT_14380b260;
extern uint32_t DAT_143815180;
extern uint32_t DAT_143815184;
extern uint32_t DAT_143815188;
extern uint32_t DAT_14381518c;
extern uint32_t DAT_143815190;

#pragma pack(push, 4)
// src: reasoned
struct FragMap {
    uint32_t pad00, pad04, pad08;
    uint64_t counts;
    uint32_t freeIdx;
    const uint32_t* pEol;
    uint64_t pAlloc;
    uint64_t pEntries;
    void Init(const uint32_t* eol) { pEol = eol; counts = 0; freeIdx = 0; pEntries = 0; }
};
// src: reasoned
struct LockInit { union { struct { volatile uint32_t owningThread; volatile uint32_t lockCount; } f; volatile uint64_t q; }; void Init() { f.owningThread = 0; f.lockCount = 0; uint64_t t = q; (void)t; } };
#pragma pack(pop)

namespace GameScript {
struct FragmentSystem {
    FragMap m0;
    LockInit l0;
    FragMap m1;
    LockInit l1;
    FragMap m2;
    LockInit l2;
    FragMap m3;
    LockInit l3;
    FragMap m4;
    LockInit l4;
    FragMap m5;
    LockInit l5;
    FragMap m6;
    LockInit l6;
};
}
GameScript::FragmentSystem* GameScript_FragmentSystem_ctor(GameScript::FragmentSystem* self) {
    self->m0.Init(&DAT_14381517c);
    self->l0.Init();
    self->m1.Init(&DAT_14380b260);
    self->l1.Init();
    self->m2.Init(&DAT_143815180);
    self->l2.Init();
    self->m3.Init(&DAT_143815184);
    self->l3.Init();
    self->m4.Init(&DAT_143815188);
    self->l4.Init();
    self->m5.Init(&DAT_14381518c);
    self->l5.Init();
    self->m6.Init(&DAT_143815190);
    self->l6.Init();
    return self;
}
}   // namespace f4m_14137d810

// @f4 0x14137d950
// GameScript::HandlePolicy::HandlePolicy
namespace f4m_14137d960 {
extern "C" const unsigned char DAT_142d924a8[];
extern "C" unsigned char DAT_143815174[];
extern "C" unsigned char DAT_14380b2ac[];
extern "C" unsigned char DAT_1436cdad4[];

namespace GameScript {
namespace {

// Recursive spin lock: the owner id and the count, plus the combined value
// read back after the two halves are published.
union SpinLock {
    struct {
        volatile uint32_t owningThread;
        volatile uint32_t lockCount;
    };
    volatile uint64_t combined;
};

// BSTHashMap's scatter-table storage in this build. The count fields, the
// terminator pointer and the table pointer are published independently.
#pragma pack(push, 1)
struct ScatterTable {
    uint8_t reserved00[12];
    volatile uint64_t uiSizeAndFree;
    volatile uint32_t uiLastFree;
    void* volatile pTerminator;
    uint8_t reserved20[8];
    void* volatile pTable;
};

struct ScatterTableChanged {
    uint8_t reserved00[12];
    volatile uint64_t uiSizeAndFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint8_t reserved20[8];
    void* pTable;
};
#pragma pack(pop)

class HandlePolicy {
public:
    HandlePolicy();

private:
    const unsigned char* vftable;
    SpinLock kPersistLock;
    ScatterTable kPersistRefCount;
    ScatterTable kQueuedPromotes;
    SpinLock remapLock;
    ScatterTableChanged changedFormIDs;
};

} // namespace
} // namespace GameScript

// src: PC_PDB_2019 0x14137d960
GameScript::HandlePolicy::HandlePolicy()
{
    vftable = DAT_142d924a8;

    kPersistLock.owningThread = 0;
    kPersistLock.lockCount = 0;
    static_cast<void>(kPersistLock.combined);

    kPersistRefCount.uiSizeAndFree = 0;
    kPersistRefCount.uiLastFree = 0;
    kPersistRefCount.pTable = nullptr;
    kPersistRefCount.pTerminator = DAT_143815174;

    kQueuedPromotes.uiSizeAndFree = 0;
    kQueuedPromotes.uiLastFree = 0;
    kQueuedPromotes.pTable = nullptr;
    kQueuedPromotes.pTerminator = DAT_14380b2ac;

    remapLock.owningThread = 0;
    remapLock.lockCount = 0;
    static_cast<void>(remapLock.combined);

    changedFormIDs.uiSizeAndFree = 0;
    changedFormIDs.pTerminator = DAT_1436cdad4;
    changedFormIDs.uiLastFree = 0;
    changedFormIDs.pTable = nullptr;
}
}   // namespace f4m_14137d960

// @f4 0x14137d9d0
// BSScript::IClientVM::IClientVM
namespace f4m_14137d9e0 {
struct DispatchObject14137d9e0 { const void* dispatch; };
extern const char DAT_142d92450[];

DispatchObject14137d9e0* BSScript_IClientVM_ctor(DispatchObject14137d9e0* self)
{
    self->dispatch = DAT_142d92450;
    return self;
}
}   // namespace f4m_14137d9e0

// @f4 0x14137d9e0
// BSScript::IObjectHandlePolicy::IObjectHandlePolicy
namespace f4m_14137d9f0 {
struct DispatchObject14137d9f0 { const void* dispatch; };
extern const char DAT_142d92298[];

DispatchObject14137d9f0* BSScript_IObjectHandlePolicy_ctor(DispatchObject14137d9f0* self)
{
    self->dispatch = DAT_142d92298;
    return self;
}
}   // namespace f4m_14137d9f0

// @f4 0x14137d9f0
// BSScript::IProfilePolicy::IProfilePolicy
namespace f4m_14137da00 {
struct DispatchObject14137da00 { const void* dispatch; };
extern const char DAT_142d92368[];

DispatchObject14137da00* BSScript_IProfilePolicy_ctor(DispatchObject14137da00* self)
{
    self->dispatch = DAT_142d92368;
    return self;
}
}   // namespace f4m_14137da00

// @f4 0x14137da00
// BSScript::ISavePatcherInterface::ISavePatcherInterface
namespace f4m_14137da10 {
struct DispatchObject14137da10 { const void* dispatch; };
extern const char DAT_142d92490[];

DispatchObject14137da10* BSScript_ISavePatcherInterface_ctor(DispatchObject14137da10* self)
{
    self->dispatch = DAT_142d92490;
    return self;
}
}   // namespace f4m_14137da10

// @f4 0x14137da10
// BSScript::IStackCallbackFunctor::IStackCallbackFunctor
namespace f4m_14137da20 {
extern void* DAT_142d92328[];

void** BSScript_IStackCallbackFunctor_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_142d92328;
	return apThis;
}
}   // namespace f4m_14137da20

// @f4 0x14137da30
// BSScript::IStackCallbackSaveInterface::IStackCallbackSaveInterface
namespace f4m_14137da40 {
struct DispatchObject14137da40 { const void* dispatch; };
extern const char DAT_142d92470[];

DispatchObject14137da40* BSScript_IStackCallbackSaveInterface_ctor(DispatchObject14137da40* self)
{
    self->dispatch = DAT_142d92470;
    return self;
}
}   // namespace f4m_14137da40

// @f4 0x14137da40
// BSScript::IStore::IStore   bsscriptistore.h:26
namespace f4m_14137da50 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
};
extern void* DAT_142d912a8[];

Object* BSScript_IStore_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->pVtable = DAT_142d912a8;
	return apThis;
}
}   // namespace f4m_14137da50

// @f4 0x14137da60
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:526
namespace f4m_14137da70 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14137da70

// @f4 0x14137da70
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:474
namespace f4m_14137da80 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_2(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_14137da80

// @f4 0x14137da90
// `anonymous namespace'::LatentCallback::LatentCallback   bgsgamevm.cpp:376
namespace f4m_14137daa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* volatile m0; // +0x0
    volatile uint32_t m8; // +0x8
    uint8_t padc[0x4]; // +0xc
    union {
        volatile uint64_t wide10; // +0x10
        struct {
            volatile uint32_t m10; // +0x10
            uint32_t m14; // +0x14
        } pair;
    };
    uint32_t m18; // +0x18
    uint8_t pad1c[4]; // +0x1c
    void* __restrict m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint32_t m38; // +0x38
    uint8_t m3c; // +0x3c
};

struct Object2
{
    Object3* __restrict m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    uint32_t m8; // +0x8
};

extern unsigned char DAT_142d929a8[];
extern unsigned char DAT_142d92a88[];

Object* LatentCallback_ctor(Object* apArg1, Object2* apArg2, uint32_t apArg3)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142d929a8;
    apArg1->pair.m10 = 0;
    (&apArg1->pair.m14)[0] = 0;
    apArg1->wide10;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (*(uint32_t*)&apArg1->m20) = 0;
    apArg1->m28 = 0;
    apArg1->m0 = DAT_142d92a88;
    apArg1->m30 = apArg2->m0;
    if ((&apArg2->m0)[0] != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m8);
    }
    apArg1->m38 = apArg3;
    apArg1->m3c = 1;
    return apArg1;
}
}   // namespace f4m_14137daa0

// @f4 0x14137daf0
// `anonymous namespace'::LatentCallback::LatentCallback   bgsgamevm.cpp:386
namespace f4m_14137db00 {
// src: PC_PDB_2019 0x14137db00 (`anonymous namespace'::LatentCallback::LatentCallback, Game/Script/BGSGameVM.cpp)
// The vftables of the file's anonymous-namespace classes are stored by address: their decorated names carry
// the original translation unit's namespace hash.

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;   // 00
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced: BSIntrusiveRefCounted count after the vftable)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();

        volatile long uiRefCount;   // 08
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
    class TypeInfo
    {
    public:
        TypeInfo() : uiRawType(0) {}

        union
        {
            unsigned int eType;
            unsigned __int64 uiRawType;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable, reduced)
    class Variable
    {
    public:
        Variable()
        {
            varType.eType = 0;
            pValue = 0;
        }

        TypeInfo varType;   // 00
        void* pValue;       // 08
    };

    // src: PC_PDB_2019 (BSScript::IStackCallbackFunctor, reduced)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        IStackCallbackFunctor(const void* const* apVftable)
        {
            *reinterpret_cast<const void* const**>(this) = apVftable;
        }
        virtual ~IStackCallbackFunctor();
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (arPointer.pPtr)
            _InterlockedIncrement(&arPointer.pPtr->uiRefCount);
    }

    T* pPtr;
};

// A spin lock that starts unlocked.  Reasoned name.
struct ConstructedSpinLock : BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern const void* const DAT_142d929a8[];   // `anonymous namespace'::BaseCallbackAdapter vftable
extern const void* const DAT_142d92a88[];   // `anonymous namespace'::LatentCallback vftable

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::BaseCallbackAdapter)
    class __declspec(novtable) BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        // apVftable: the most derived class's vftable, set once this part is built.
        BaseCallbackAdapter(const void* const* apVftable) : IStackCallbackFunctor(DAT_142d929a8), uiCount(0)
        {
            *reinterpret_cast<const void* const**>(this) = apVftable;
        }

        ConstructedSpinLock kLock;          // 10
        unsigned int uiCount;               // 18
        BSScript::Variable kReturnValue;    // 20
    };

    // src: PC_PDB_2019 (`anonymous namespace'::LatentCallback)
    class __declspec(novtable) LatentCallback : public BaseCallbackAdapter
    {
    public:
        struct NoReturnValueTag
        {
        };

        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& aspVM, unsigned int aStackID, NoReturnValueTag);

        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;   // 30
        unsigned int uiStackID;                                                               // 38
        bool bHasReturnValue;                                                                 // 3c
    };

    LatentCallback::LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& aspVM, unsigned int aStackID, NoReturnValueTag) :
        BaseCallbackAdapter(DAT_142d92a88),
        spVM(aspVM),
        uiStackID(aStackID),
        bHasReturnValue(false)
    {
    }
}
}   // namespace f4m_14137db00

// @f4 0x14137db50
// `anonymous namespace'::LatentCallback::LatentCallback   bgsgamevm.cpp:365
namespace f4m_14137db60 {
extern const void* const DAT_142d929a8[];
extern const void* const DAT_142d92a88[];

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    long uiRefCount;
};

template <class T>
class SmartPtr {
public:
    T* pObject;

    SmartPtr() : pObject(0) {}

    SmartPtr& operator=(const SmartPtr& rhs) {
        T* pNew = rhs.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew) {
                _InterlockedIncrement(&pNew->uiRefCount);
            }
            pObject = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount)) {
                delete pOld;
            }
        }
        return *this;
    }
};

class GameVM {
public:
    uint64_t m00, m08, m10, m18, m20, m28, m30, m38;
    uint64_t m40, m48, m50, m58, m60, m68, m70, m78;
    uint64_t m80, m88, m90, m98, mA0, mA8;
    SmartPtr<IVirtualMachine> spVM;
};

extern GameVM* DAT_1458d3308;

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t type;
    };

    TypeInfo() {
        raw = 0;
        type = 0;
    }
};

struct ScriptVariable {
    TypeInfo varType;
    uint64_t value;

    ScriptVariable() : varType(), value(0) {}
};

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

class IStackCallbackFunctor {
public:
    const void* const* vtable;
    BSIntrusiveRefCounted refCount;

    IStackCallbackFunctor()
        : refCount()
    {
        vtable = DAT_142d929a8;
    }
};

namespace {

class BaseCallbackAdapter : public IStackCallbackFunctor {
public:
    SpinLockInit lock;
    uint32_t state;
    ScriptVariable result;

    explicit BaseCallbackAdapter(const void* const* derivedVtable)
        : IStackCallbackFunctor()
        , lock()
        , state(0)
        , result()
    {
        vtable = derivedVtable;
    }
};

class LatentCallback : public BaseCallbackAdapter {
public:
    SmartPtr<IVirtualMachine> spVM;
    uint32_t stackId;
    bool active;

    LatentCallback();
};

// src: PC_PDB_2019 0x14137db60
LatentCallback::LatentCallback()
    : BaseCallbackAdapter(DAT_142d92a88)
    , spVM()
    , stackId(0)
    , active(true)
{
    spVM = DAT_1458d3308->spVM;
}

} // anonymous namespace
}   // namespace f4m_14137db60

// @f4 0x14137dbe0
// GameScript::Logger::Logger   bgsgamescriptlogger.h:39
namespace f4m_14137dbf0 {
extern "C" void BSScript_ErrorLogger_ctor(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const char* str);
extern "C" void* DAT_142d8f788;

struct Logger_14137dbf0 {
    void* vtable;
    uint8_t unk08[0x98];
    void* unkA0;
    uint64_t unkA8;
};

extern "C" Logger_14137dbf0* GameScript_Logger_ctor(Logger_14137dbf0* self, const char* name, const char* name2)
{
    BSScript_ErrorLogger_ctor(self);
    self->vtable = &DAT_142d8f788;
    BSFixedString_ctor_2(&self->unkA0, name2);
    self->unkA8 = 0;
    return self;
}
}   // namespace f4m_14137dbf0

// @f4 0x14137dc60
// GameScript::ObjectBindPolicy::ObjectBindPolicy   bgsgamescriptobjectbindpolicy.h:28
namespace f4m_14137dc70 {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// The empty-table sentinels of three scatter table instantiations.
extern uint32_t DAT_143815170;
extern uint32_t DAT_143815178;
extern uint32_t DAT_1436cfe80;

// A spin lock that starts unlocked (the game's BSSpinLock has this inline default constructor).
struct UnlockedSpinLock : BSSpinLock {
    UnlockedSpinLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

// The storage of a scatter table (BSTHashMap / BSTSet), constructed empty.
struct ScatterTable {
    ScatterTable(void* sentinel) {
        capacity = 0;
        free = 0;
        good = 0;
        eol = sentinel;
        entries = 0;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;   // +0x0c
    uint32_t free;       // +0x10
    uint32_t good;       // +0x14
    void* eol;           // +0x18
    uint64_t pad20;
    void* entries;       // +0x28
};

// BSTArray<uint64_t, BSTArrayHeapAllocator>.
struct HandleArray {
    HandleArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSScript {
class ObjectBindPolicy {
public:
    ObjectBindPolicy() : kObjectsTable(&DAT_143815170) {}
    virtual void EnsureBaseDataLoaded(uint64_t handle);

    uint64_t pad08;
    uint64_t pad10;
    UnlockedSpinLock kLock;          // +0x18
    ScatterTable kObjectsTable;      // +0x20
};
}  // namespace BSScript

namespace GameScript {
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    ObjectBindPolicy();

    UnlockedSpinLock kQueueLock;             // +0x50
    bool bResolveCalled;                     // +0x58
    bool bIgnoringClear;                     // +0x59
    bool bInitialLoadDone;                   // +0x5a
    ScatterTable kQueuedObjects;             // +0x60
    HandleArray kQueuedAliases;              // +0x90
    ScatterTable kInitiallyLoadedObjects;    // +0xa8
};

// src: PC_PDB_2019 0x14137dc70
ObjectBindPolicy::ObjectBindPolicy()
    : bResolveCalled(false),
      bIgnoringClear(false),
      bInitialLoadDone(false),
      kQueuedObjects(&DAT_143815178),
      kInitiallyLoadedObjects(&DAT_1436cfe80) {}
}  // namespace GameScript
}   // namespace f4m_14137dc70

// @f4 0x14137dd50
// GameScript::Profiler::Profiler   bgsgamescriptprofiler.h:64
namespace f4m_14137dd60 {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

extern uint8_t DAT_143815194;
extern uint8_t DAT_143815198;
extern uint8_t DAT_14381519c;

class BSTimer {
protected:
    void Init(uint32_t unk);
public:
    BSTimer() { Init(0); }
    uint8_t pad[0x20];
};

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Scatter30 {
    uint32_t pad00[3];
    uint32_t a0;
    uint32_t a1;
    uint32_t b;
    void* sent;
    uint64_t pad20;
    uint64_t c;

    explicit Scatter30(void* s)
        : a0(0), a1(0), b(0), sent(s), c(0)
    {
    }
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

namespace GameScript {
    class Profiler {
    public:
        Profiler();
        virtual void Dummy();

        SpinLockInit lock08;
        uint64_t unk10;
        Scatter30 t1;
        Scatter30 t2;
        Scatter30 t3;
        ArrWrap arrA8;
        BSTimer timerC0;
    };

    Profiler::Profiler()
        : lock08()
        , unk10(0)
        , t1(&DAT_143815194)
        , t2(&DAT_143815198)
        , t3(&DAT_14381519c)
        , arrA8()
        , timerC0()
    {
    }
}
}   // namespace f4m_14137dd60

// @f4 0x14137de80
// GameScript::Store::Store   bgsgamescriptstore.h:40
namespace f4m_14137de90 {
struct BSFixedString;
void BSFixedString_ctor(BSFixedString* string) throw();
void BSFixedString_dtor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString() throw() { BSFixedString_ctor(this); }
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    void* data;
};

// The base of the script stores: a counted object with its own state.
class ScriptStoreBase {
public:
    ScriptStoreBase() throw() : refCount(0), unk10(0), unk18(false) {}
    virtual ~ScriptStoreBase() throw();

    uint32_t refCount;
    void* unk10;
    bool unk18;
};

// A pointer that starts out null.
struct OwnedPointer {
    OwnedPointer() throw() : pointer(0) {}

    void* pointer;
};

// A store that scripts are read from: the base with one more pointer.
class IStore : public ScriptStoreBase {
public:
    IStore() throw() : unk20(0) {}
    virtual ~IStore() throw();

    void* unk20;
};

namespace GameScript {

// The store the game's scripts are loaded from.  src: RTTI
class Store : public IStore {
public:
    Store() throw();
    virtual ~Store() throw();

    OwnedPointer unk28;
    BSFixedString unk30;
    bool unk38;
    bool unk39;
};

// Starts out with nothing open.
Store::Store() throw() : unk38(false), unk39(true)
{
}

}  // namespace GameScript
}   // namespace f4m_14137de90

// @f4 0x14137dee0
// BSMemStorageAllocated<BSMemStorageHeapAllocator>::~BSMemStorageAllocated<BSMemStorageHeapAllocator>   bsmemstorage.h:79
namespace f4m_14137def0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// Allocator for memory storage buffers on the game heap.  src: RTTI (class key)
class BSMemStorageHeapAllocator
{
public:
    static void Free(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

// In-memory storage stream; its teardown runs out of line.
class MemStorage
{
public:
    virtual void Read();

    uint8_t pad08[0x28];
    void* buffer;  // 0x30
};

void BSMemStorage_dtor(MemStorage* storage) throw();

// Memory storage that owns its buffer, freed through Allocator.  src: RTTI
template <class Allocator>
class BSMemStorageAllocated : public MemStorage
{
public:
    virtual ~BSMemStorageAllocated() { Allocator::Free(buffer); }
};

// Owned heap storage.
class HeapMemStorage : public BSMemStorageAllocated<BSMemStorageHeapAllocator>
{
public:
    void BSMemStorageAllocated_dtor();
};

// Destructor: frees the buffer and tears down the storage.
void HeapMemStorage::BSMemStorageAllocated_dtor()
{
    this->BSMemStorageAllocated<BSMemStorageHeapAllocator>::~BSMemStorageAllocated();
    BSMemStorage_dtor(this);
}
}   // namespace f4m_14137def0

// @f4 0x14137df40
// BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>::~BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>
namespace f4m_14137df50 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Entry_14137df50
{
    uint64_t key;                           // 0x00
    BSFixedString_FUN_141b41e60 name;       // 0x08
};

// Allocator with its own header word; its destructor is BSScrapArrayAllocator_Deallocate.
class Allocator_14137df50
{
public:
    void BSScrapArrayAllocator_Deallocate() throw();

    void* header;                           // 0x00
    Entry_14137df50* data;                  // 0x08
    uint32_t capacity;                      // 0x10
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class EntryArray_14137df50 : public Allocator_14137df50, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~EntryArray_14137df50() throw();
};

EntryArray_14137df50::~EntryArray_14137df50() throw()
{
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Entry_14137df50* p = data;
            for (uint64_t i = n; i != 0; --i)
            {
                p->name.~BSFixedString_FUN_141b41e60();
                ++p;
            }
        }
        BSScrapArrayAllocator_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14137df50

// @f4 0x14137dfa0
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14137dfb0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14137dfb0

// @f4 0x14137dfe0
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::~BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14137dff0 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct _14137dff0_Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct _14137dff0_Arr {
    uint64_t pad0;
    _14137dff0_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _14137dff0_Arr::Clear() {
    _14137dff0_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_14137dff0

// @f4 0x14137e040
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::~BSTArray<unsigned __int64,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14137e050 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14137e050

// @f4 0x14137e0a0
// BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::~BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount   bstmessagequeue.h:456
namespace f4m_14137e0b0 {
extern "C" void* DAT_142d926f8;
extern "C" void* DAT_142d92688;

struct Cls_14137e0b0 {
    void* vtable;
    volatile long lock;
};

struct RefCounted_14137e0b0 {
    void* vtable;
    volatile long refCount;
};

extern "C" void BSTCommonLLMessageQueue_dtor(Cls_14137e0b0* self)
{
    self->vtable = &DAT_142d926f8;
    void* item = nullptr;
    long one = 1;
    for (;;) {
        long expected = 0;
        bool acquired = (_InterlockedCompareExchange(&self->lock, one, expected) == 0);
        if (acquired) {
            _mm_mfence();
            void** vtbl = *reinterpret_cast<void***>(self);
            bool r = reinterpret_cast<bool(*)(void*, void**)>(vtbl[6])(self, &item);
            _mm_mfence();
            long prev = _InterlockedCompareExchange(&self->lock, 0, one);
            if (r) {
                continue;
            }
        }
        break;
    }
    void* ptr = item;
    if (ptr != nullptr) {
        RefCounted_14137e0b0* rc = static_cast<RefCounted_14137e0b0*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, long)>(vtbl[0])(rc, 1);
        }
    }
    self->vtable = &DAT_142d92688;
}
}   // namespace f4m_14137e0b0

// @f4 0x14137e260
// BSTEventSource<GameScript::StatsEvent>::~BSTEventSource<GameScript::StatsEvent>
namespace f4m_14137e270 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_14137e270

// @f4 0x14137e570
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTOb   bstobjectarena.h:149
namespace f4m_14137e580 {
void BSTObjectArena_Clear(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_dtor(void* apArg1)
{
    BSTObjectArena_Clear(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace f4m_14137e580

// @f4 0x14137e590
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::~BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaSc   bstobjectarena.h:149
namespace f4m_14137e5a0 {
struct QueueItem
{
    char bytes[0x1010];
};

struct QueueBlock
{
    QueueItem   items[1];
    QueueBlock* next;
};

struct BlockQueue
{
    void*        unk00;
    QueueBlock*  head;      // 08
    QueueBlock** tailLink;  // 10
    QueueBlock*  tail;      // 18
    QueueBlock*  freeList;  // 20
    QueueItem*   writePos;  // 28
    QueueItem*   readPos;   // 30
    uint32_t     count;     // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

void BSTObjectArena_dtor_2(BlockQueue* queue)
{
    while (queue->count != 0)
    {
        QueueBlock* block = queue->head;
        queue->readPos++;
        if (queue->readPos >= &block->items[1])
        {
            QueueBlock* next = block->next;
            if (block == queue->tail)
            {
                queue->writePos = 0;
                queue->readPos = 0;
                queue->tailLink = &queue->head;
                queue->tail = 0;
            }
            else
            {
                queue->readPos = (QueueItem*)next;
            }
            BSTObjectArenaScrapAlloc_Deallocate(queue, block);
            queue->head = next;
        }
        queue->count--;
    }

    while (queue->head != 0)
    {
        QueueBlock* next = queue->head->next;
        if (queue->head == queue->tail)
        {
            queue->writePos = 0;
            queue->readPos = 0;
            queue->tailLink = &queue->head;
            queue->tail = 0;
        }
        else
        {
            queue->readPos = (QueueItem*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->head);
        queue->head = next;
    }

    queue->tail = 0;
    queue->writePos = 0;
    queue->readPos = 0;
    queue->tailLink = &queue->head;

    while (queue->freeList != 0)
    {
        QueueBlock* next = queue->freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeList);
        queue->freeList = next;
    }

    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_14137e5a0

// @f4 0x14137e7a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1024
namespace f4m_14137e7b0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_3(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14137e7b0

// @f4 0x14137e870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1024
namespace f4m_14137e880 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14137e880

// @f4 0x14137ebc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_06310060173b6edb3d4ab2762098609d> >::~CachedErrorMessageImpl<<lambda_06310060173b6edb3d4ab2762098609d> >
namespace f4m_14137ebd0 {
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
}   // namespace f4m_14137ebd0

// @f4 0x14137ebe0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_381c7b3e9bb0f3141cc09bca24bc8404> >::~CachedErrorMessageImpl<<lambda_381c7b3e9bb0f3141cc09bca24bc8404> >
namespace f4m_14137ebf0 {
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
}   // namespace f4m_14137ebf0

// @f4 0x14137ec00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4483c9eba9e8e929c6fbe34db5737047> >::~CachedErrorMessageImpl<<lambda_4483c9eba9e8e929c6fbe34db5737047> >
namespace f4m_14137ec10 {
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
}   // namespace f4m_14137ec10

// @f4 0x14137ec20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_452e38260b64d797ca29636ec9f36734> >::~CachedErrorMessageImpl<<lambda_452e38260b64d797ca29636ec9f36734> >
namespace f4m_14137ec30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14137ec30

// @f4 0x14137ec40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4b1b555910ca3777fc5821bc75fb556c> >::~CachedErrorMessageImpl<<lambda_4b1b555910ca3777fc5821bc75fb556c> >
namespace f4m_14137ec50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14137ec50

// @f4 0x14137ec60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_70e12aa87cdb5e4e1e3e37e250caedc3> >::~CachedErrorMessageImpl<<lambda_70e12aa87cdb5e4e1e3e37e250caedc3> >
namespace f4m_14137ec70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14137ec70

// @f4 0x14137ec80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad1e7e20c912169c90e4c6fa3cb88592> >::~CachedErrorMessageImpl<<lambda_ad1e7e20c912169c90e4c6fa3cb88592> >
namespace f4m_14137ec90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_7();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_7()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14137ec90

// @f4 0x14137eca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c44894a3c61c9f7bda60497d55fd495f> >::~CachedErrorMessageImpl<<lambda_c44894a3c61c9f7bda60497d55fd495f> >
namespace f4m_14137ecb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_8();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_8()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14137ecb0

// @f4 0x14137ecc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f4e053b2a5fdfe57e54fdfe6a9861709> >::~CachedErrorMessageImpl<<lambda_f4e053b2a5fdfe57e54fdfe6a9861709> >
namespace f4m_14137ecd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_9();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_9()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14137ecd0

// @f4 0x14137ed10
// std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>,std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::Str   memory:1398
namespace f4m_14137ed20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSTObjectArena_dtor_2(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_dtor(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_dtor_2(arg1);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_14137ed20

// @f4 0x14137eda0
// `anonymous namespace'::BaseCallbackAdapter::~BaseCallbackAdapter
namespace f4m_14137edb0 {
// BaseCallbackAdapter_dtor: runs BSScript_Variable_Cleanup on its part at +0x20, then BSScript_IStackCallbackFunctor_dtor on itself.
// src: reasoned (name unknown)
struct Inner_14137edb0 {
    uint64_t unk00;  // 00

    void BSScript_Variable_Cleanup();
};

struct Object_14137edb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_14137edb0 part;  // 20

    void BSScript_IStackCallbackFunctor_dtor();
    void BaseCallbackAdapter_dtor();
};

void Object_14137edb0::BaseCallbackAdapter_dtor()
{
    part.BSScript_Variable_Cleanup();
    BSScript_IStackCallbackFunctor_dtor();
}
}   // namespace f4m_14137edb0

// @f4 0x14137edc0
// BSScript::CompiledScriptLoader::~CompiledScriptLoader
namespace f4m_14137edd0 {
extern "C" void std_default_delete_op_call(void* a, void* b);
extern "C" void BSTObjectArena_dtor_2(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint8_t DAT_142d92398[];
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct Cls_14137edd0 {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
    void* unk18;
    void* unk20;
};

struct RefCounted_14137edd0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSScript_CompiledScriptLoader_dtor(Cls_14137edd0* self)
{
    void* p20 = self->unk20;
    if (p20 != nullptr) {
        std_default_delete_op_call(&self->unk20, p20);
    }
    void* p18 = self->unk18;
    if (p18 != nullptr) {
        BSTObjectArena_dtor_2(p18);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p18, false);
    }
    void* p10 = self->unk10;
    if (p10 != nullptr) {
        RefCounted_14137edd0* rc = static_cast<RefCounted_14137edd0*>(p10);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p10);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p10, 1);
        }
    }
    self->vtable = DAT_142d92398;
}
}   // namespace f4m_14137edd0

// @f4 0x14137ee60
// `anonymous namespace'::EffectEventRelayFunctor::~EffectEventRelayFunctor
namespace f4m_14137ee70 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x20.  src: reasoned name
struct Holder {
    char unknown000[0x20];
    RefObject* object;

    void EffectEventRelayFunctor_dtor();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::EffectEventRelayFunctor_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace f4m_14137ee70

// @f4 0x14137ee90
// `anonymous namespace'::EventCallbackAdapter::~EventCallbackAdapter
namespace f4m_14137eea0 {
void BSScript_Variable_Cleanup(char*);
void BSScript_IStackCallbackFunctor_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void EventCallbackAdapter_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    BSScript_Variable_Cleanup((arg0 + 0x20));
    BSScript_IStackCallbackFunctor_dtor(arg0);
}
}   // namespace f4m_14137eea0

// @f4 0x14137eed0
// `anonymous namespace'::EventRelayFunctor::~EventRelayFunctor
namespace f4m_14137eee0 {
// Destructor body of a TESObjectREFRDef alias functor: releases the counted reference at +0x30, releases the string
// at +0x08, then the base TESObjectREFRDef::IAliasFunctor destructor resets the vtable.  src: RTTI (base vtable)

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct BSFixedString
{
	void BSFixedString_dtor() throw();

	const char* data;  // 00
};

namespace TESObjectREFRDef
{
	class IAliasFunctor
	{
	public:
		virtual ~IAliasFunctor() {}
	};
}

class AliasFunctor14137eee0 : public TESObjectREFRDef::IAliasFunctor
{
public:
	void EventRelayFunctor_dtor();

	BSFixedString name;   // 08
	uint64_t unk10;       // 10
	uint64_t unk18;       // 18
	uint64_t unk20;       // 20
	uint64_t unk28;       // 28
	RefCounted* object;   // 30
};

void AliasFunctor14137eee0::EventRelayFunctor_dtor()
{
	RefCounted* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis(1);
	name.BSFixedString_dtor();
	this->TESObjectREFRDef::IAliasFunctor::~IAliasFunctor();
}
}   // namespace f4m_14137eee0

// @f4 0x14137ef20
// GameScript::FragmentSystem::~FragmentSystem
namespace f4m_14137ef30 {
uint64_t BSTScatterTableBase_KillTable(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_8(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_4(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_2(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_7(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_11(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_6(uint64_t, uint64_t, uint8_t);

extern unsigned char BSTScatterTableKernel_NoOpFunctor_5[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_6[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_7[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_8[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_9[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_10[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_11[];

uint64_t GameScript_FragmentSystem_dtor(uint64_t arg1)
{
    BSTScatterTableBase_KillTable((arg1 + 0x158), reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_5), 1);
    BSTScatterTableBase_KillTable_8(arg1 + 0x120, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_6), 1);
    BSTScatterTableBase_KillTable_4(arg1 + 0xe8, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_7), 1);
    BSTScatterTableBase_KillTable_2(arg1 + 0xb0, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_8), 1);
    BSTScatterTableBase_KillTable_7(arg1 + 0x78, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_9), 1);
    BSTScatterTableBase_KillTable_11(arg1 + 0x40, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_10), 1);
    return BSTScatterTableBase_KillTable_6(arg1 + 0x8, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_11), 1);
}
}   // namespace f4m_14137ef30

// @f4 0x14137efc0
// GameScript::HandlePolicy::~HandlePolicy   bgsgamescripthandlepolicy.h:29
namespace f4m_14137efd0 {
struct Member18
{
	char data[0x30];
};

struct Member48
{
	char data[0x38];
};

struct Member80
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
	Member48 k48;
	Member80 k80;
};
extern void* DAT_142d924a8[];
void BSTScatterTableBase_dtor_2(void* apThis);
void BSTScatterTableBase_dtor_3(void* apThis);
void BSTScatterTableBase_dtor_4(void* apThis);
extern void* DAT_142d92298[];

void GameScript_HandlePolicy_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d924a8;
	BSTScatterTableBase_dtor_2(&apThis->k80);
	BSTScatterTableBase_dtor_3(&apThis->k48);
	BSTScatterTableBase_dtor_4(&apThis->k18);
	apThis->pVtable = DAT_142d92298;
}
}   // namespace f4m_14137efd0

// @f4 0x14137f020
// `anonymous namespace'::LatentCallback::~LatentCallback
namespace f4m_14137f030 {
void BSScript_Variable_Cleanup(char*);
void BSScript_IStackCallbackFunctor_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LatentCallback_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    BSScript_Variable_Cleanup((arg0 + 0x20));
    BSScript_IStackCallbackFunctor_dtor(arg0);
}
}   // namespace f4m_14137f030

// @f4 0x14137f060
// GameScript::ObjectBindPolicy::~ObjectBindPolicy
namespace f4m_14137f070 {
// Body of GameScript::ObjectBindPolicy's destructor (called from the scalar deleting destructor in vtable slot 0 of
// ??_7ObjectBindPolicy@GameScript@@6B@); it tears down the members, then runs the BSScript::ObjectBindPolicy
// destructor.  src: RTTI

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTScatterTableKernel_NoOpFunctor_12(void* entry);

// Scatter table member whose entries are released through a callback.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* unk18;        // 18
    void* entries;      // 20

    void BSTScatterTableBase_KillTable_12(void (*release)(void*), bool freeEntries);
};

// Second scatter table member, destroyed out of line.
struct HandleTable {
    uint32_t unk00;
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* unk18;        // 18
    void* entries;      // 20

    void BSTScatterTableBase_dtor_6();
};

// A BSTArray of plain elements.
struct PlainArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

namespace BSScript {
// The script VM's policy for binding script objects to game objects; its members are not modelled here.  src: RTTI
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

    uint8_t unk08[0x60];
};
}

// BSScript::ObjectBindPolicy's destructor body.
void BSScript_ObjectBindPolicy_dtor(BSScript::ObjectBindPolicy* policy);

namespace GameScript {
// The game's object bind policy.  src: RTTI
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    ScatterTable unk68; // 68
    PlainArray unk90;   // 90
    void* unkA8;        // A8
    HandleTable unkB0;  // B0

    void GameScript_ObjectBindPolicy_dtor();
};
}

void GameScript::ObjectBindPolicy::GameScript_ObjectBindPolicy_dtor()
{
    unkB0.BSTScatterTableBase_dtor_6();
    unk90.Destroy();
    unk68.BSTScatterTableBase_KillTable_12(BSTScatterTableKernel_NoOpFunctor_12, true);
    BSScript_ObjectBindPolicy_dtor(this);
}
}   // namespace f4m_14137f070

// @f4 0x14137f0e0
// BSScript::Internal::ReadableStringTable::~ReadableStringTable
namespace f4m_14137f0f0 {
extern "C" void std_default_delete_op_call(void* a, void* b);
extern "C" void BSTObjectArena_dtor_2(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14137f0f0 {
    void* unk00;
    void* unk08;
};

extern "C" void Internal_ReadableStringTable_dtor(Cls_14137f0f0* self)
{
    void* rdx = self->unk08;
    if (rdx != nullptr) {
        std_default_delete_op_call(&self->unk08, rdx);
    }
    void* rbx = self->unk00;
    if (rbx != nullptr) {
        BSTObjectArena_dtor_2(rbx);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
}
}   // namespace f4m_14137f0f0

// @f4 0x14137f150
// `anonymous namespace'::ScriptFoundCallback::~ScriptFoundCallback   bgsgamevm.cpp:173
namespace f4m_14137f160 {
void BSTScatterTableBase_dtor_5(void* member);
extern char DAT_142d92988[];
extern char DAT_142d92248[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d92988, destroys the member at offset 0x18
// with BSTScatterTableBase_dtor_5, then restores the base vtable DAT_142d92248).
void ScriptFoundCallback_dtor(void** object)
{
    object[0] = DAT_142d92988;
    BSTScatterTableBase_dtor_5(reinterpret_cast<char*>(object) + 0x18);
    object[0] = DAT_142d92248;
}
}   // namespace f4m_14137f160

// @f4 0x14137f1b0
// BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14137f1c0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14137f1c0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14137f1c0 {
    RefCounted14137f1c0* object;

    SmartPointer14137f1c0* BSTSmartPointer_op_assign(const SmartPointer14137f1c0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14137f1c0* SmartPointer14137f1c0::BSTSmartPointer_op_assign(const SmartPointer14137f1c0& other)
{
    RefCounted14137f1c0* newObject = other.object;
    RefCounted14137f1c0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14137f1c0

// @f4 0x14137f420
// std::_Func_class<void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_14137f430 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14137f430

// @f4 0x14137f440
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_14137f450 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call_2(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14137f450

// @f4 0x14137f460
// std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> >::operator()   memory:1149
namespace f4m_14137f470 {
extern void BSFixedString_dtor(void* value);
extern void BSScrapArrayAllocator_Deallocate(void* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* base);
extern void ScrapHeap_Deallocate(void* allocator, void* allocation);
struct StringPairEntry { void* key; void* value; };
// src: reasoned name; destroys pair values and releases their owning allocation.
void DestroyAllocatedStringPairs(void* context, void* pairs)
{
    if (pairs) {
        char* state = static_cast<char*>(pairs);
        StringPairEntry* entry = *reinterpret_cast<StringPairEntry**>(state + 8);
        if (entry) {
            unsigned int count = *reinterpret_cast<unsigned int*>(state + 0x18);
            if (count) {
                unsigned __int64 remaining = count;
                do {
                    BSFixedString_dtor(&entry->value);
                    ++entry;
                } while (--remaining);
            }
            BSScrapArrayAllocator_Deallocate(pairs);
            *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(state + 0x18));
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(state - 8), state - 8);
    }
}
}   // namespace f4m_14137f470

// @f4 0x14137f4e0
// std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1> >::operator()   memory:1149
namespace f4m_14137f4f0 {
struct ObjectPool;

// Allocator instance used for the block and the lock word that guards it.
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTObjectArena_dtor_2(void* object);
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_op_call_2(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSTObjectArena_dtor_2(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);

    MemoryManager_Deallocate((ObjectPool*)&DAT_1438cc980, object, false);
}
}   // namespace f4m_14137f4f0

// @f4 0x14137f560
// `anonymous namespace'::BaseCallbackAdapter::operator()   bgsgamevm.cpp:259
namespace f4m_14137f570 {
// Stand-ins (Q5 flagged until include/ has the classes).
struct RefSub14137f570 {
    long f00;           // +0x00
    long f04;           // +0x04
};

class Adapter14137f570 {
public:
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    RefSub14137f570 s10; // +0x10
    void* unk18;        // +0x18
    void* f20;          // +0x20

    void BaseCallbackAdapter_op_call(void* a2);
};

extern void BSSpinLock_Lock(RefSub14137f570*, int);
extern void BSScript_Variable_Assign(void*, void*);
extern void BaseCallbackAdapter_DecrementWaitingAndCall(Adapter14137f570*);
extern void BSScript_Variable_Cleanup(void*);

void Adapter14137f570::BaseCallbackAdapter_op_call(void* a2)
{
    RefSub14137f570* s = &s10;
    BSSpinLock_Lock(s, 0);
    BSScript_Variable_Assign(&f20, a2);
    if (s) {
        long v = s->f04;
        long n = v - 1;
        if (n == 0) {
            s->f00 = n;
            _mm_mfence();
            _InterlockedCompareExchange(&s->f04, n, v);
        } else {
            _InterlockedDecrement(&s->f04);
        }
    }
    BaseCallbackAdapter_DecrementWaitingAndCall(this);
    BSScript_Variable_Cleanup(a2);
}
}   // namespace f4m_14137f570

// @f4 0x14137f5d0
// `anonymous namespace'::EffectEventRelayFunctor::operator()   bgsgamevm.cpp:790
namespace f4m_14137f5e0 {
struct NativeObject {
    uint8_t objectState[0x8c];
    uint16_t bindingCount;
};

struct ObjectHandlePolicy;
struct ScriptVm;
struct ScriptVisitor;
struct ScriptEvent;
struct EventArguments;
struct EventDispatchState;

struct HandlePolicyDispatch {
    void (*operations[7])();
    uint64_t (*GetHandle)(ObjectHandlePolicy* policy, uint32_t type, NativeObject* object);
};

struct ObjectHandlePolicy {
    const HandlePolicyDispatch* dispatch;
};

struct ScriptVmDispatch {
    void (*bindingOperations[43])();
    void (*DispatchEvent)(ScriptVm* vm, uint64_t handle, ScriptVisitor* sender,
                          const ScriptEvent* event, EventArguments* arguments,
                          EventDispatchState* state);
    void (*eventOperations[7])();
    ObjectHandlePolicy* (*GetHandlePolicy)(ScriptVm* vm);
};

struct ScriptVm {
    const ScriptVmDispatch* dispatch;
};

struct EventDispatchState {
    void* pendingCall;
};

struct ScriptVisitor {
    const void* dispatch;
    const ScriptEvent* event;
    ScriptVm* vm;
    EventArguments* arguments;
    EventDispatchState state;

    uint32_t EffectEventRelayFunctor_op_call(NativeObject* const& object);
};

uint32_t ScriptVisitor::EffectEventRelayFunctor_op_call(NativeObject* const& object) {
    if (object && object->bindingCount) {
        ObjectHandlePolicy* policy = vm->dispatch->GetHandlePolicy(vm);
        const uint64_t handle = policy->dispatch->GetHandle(policy, 0xa3, object);
        ScriptVm* runtime = vm;
        runtime->dispatch->DispatchEvent(runtime, handle, this, event, arguments, &state);
    }
    return 1;
}
}   // namespace f4m_14137f5e0

// @f4 0x14137f650
// `anonymous namespace'::EventRelayFunctor::operator()   bgsgamevm.cpp:722
namespace f4m_14137f660 {
struct FixedString {
    const void* data;
};

struct CallbackPointer {
    void* object;
};

// Type record returned by a script object; its first word identifies the type.
struct ScriptTypeInfo {
    const void* id;
};

extern const void* BGSRefAlias_CollType;

struct ScriptObject {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual ScriptTypeInfo* GetTypeInfo();
};

// Converts game objects to script handles.
struct HandlePolicy {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandle(uint32_t type, const void* object);
};

// Base of a stored callable; slot 4 destroys it (freeing heap storage when asked).
struct FunctionImpl {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void DeleteThis(bool deallocate);
};

// Empty allocator object handed to the callable's storage.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
};

extern const void* DAT_142d934b8[];

// The stored callable: it keeps the sending object.
struct ArgsImpl {
    const void* const* vtable;
    const void* capture;
    ScrapAllocator allocator;

    ArgsImpl(const void* owner, const ScrapAllocator& a = ScrapAllocator()) : vtable(DAT_142d934b8), capture(owner), allocator(a) {}
};

// Callable that fills a script argument array, with its small-object storage.
struct ScriptArgsFunction {
    const void* const* vtable;
    const void* capture;
    uint64_t unk10;
    FunctionImpl* impl;
};

struct VirtualMachine {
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
    virtual bool DispatchMethodCall(uint64_t handle, const FixedString& objectName, const ScriptArgsFunction& arguments, const void* functionName, const CallbackPointer& callback);
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual HandlePolicy* GetObjectHandlePolicy();
};

struct ScriptEventSender {
    void* unk00;
    FixedString objectName;
    const ScriptArgsFunction* arguments;
    uint64_t unk18;
    VirtualMachine* vm;
    const void* functionName;
    CallbackPointer callback;

    uint32_t EventRelayFunctor_op_call(ScriptObject* object);
};

// Sends the event to the script attached to object; typed objects get arguments built from this sender.
uint32_t ScriptEventSender::EventRelayFunctor_op_call(ScriptObject* object) {
    ScriptObject* typed = 0;
    if (object && object->GetTypeInfo()->id == BGSRefAlias_CollType) typed = object;
    HandlePolicy* policy = vm->GetObjectHandlePolicy();
    uint64_t handle = policy->EmptyHandle();
    if (typed) {
        handle = policy->GetHandle(0xA5, object);
        if (handle != policy->EmptyHandle()) {
            ScriptArgsFunction builder;
            ::new (static_cast<void*>(&builder)) ArgsImpl(this);
            builder.impl = reinterpret_cast<FunctionImpl*>(&builder);
            vm->DispatchMethodCall(handle, objectName, builder, functionName, callback);
            if (builder.impl) builder.impl->DeleteThis(builder.impl != reinterpret_cast<FunctionImpl*>(&builder));
        }
    } else {
        handle = policy->GetHandle(0xA1, object);
        if (handle != policy->EmptyHandle()) vm->DispatchMethodCall(handle, objectName, *arguments, functionName, callback);
    }
    return 1;
}
}   // namespace f4m_14137f660

// @f4 0x14137f7a0
// `anonymous namespace'::ExitToMainMenuCallback::operator()   bgsgamevm.cpp:816
namespace f4m_14137f7b0 {
struct Type_145aa4278;

struct Type_145aa4278
{
	char pad00[0x25];
	unsigned char u25;
};

extern Type_145aa4278* appMain;

void ExitToMainMenuCallback_op_call()
{
	Type_145aa4278* v0 = appMain;
	appMain->u25 = 1;
}
}   // namespace f4m_14137f7b0

// @f4 0x14137f7b0
// `anonymous namespace'::SaveDelayedFunctorsFunctor::operator()   bgsgamevm.cpp:690
namespace f4m_14137f7c0 {
class BSStorage;

namespace GameScript
{
    class DelayFunctor
    {
    public:
        bool Save(BSStorage& arStorage) const;
    };
}

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// Stand-in for `anonymous namespace'::SaveDelayedFunctorsFunctor (BGSGameVM.cpp)
struct SaveDelayedFunctorsFunctor_14137f7c0
{
    bool bSuccess;
    BSStorage* pStorage;

    BSContainer::ForEachResult SaveDelayedFunctorsFunctor_op_call(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& arkFunctor);
};

// src: PC_PDB_2019 0x14137f7c0 (`anonymous namespace'::SaveDelayedFunctorsFunctor::operator())
BSContainer::ForEachResult SaveDelayedFunctorsFunctor_14137f7c0::SaveDelayedFunctorsFunctor_op_call(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& arkFunctor)
{
    bSuccess = bSuccess && arkFunctor->Save(*pStorage);
    return bSuccess ? BSContainer::FER_CONTINUE : BSContainer::FER_STOP;
}
}   // namespace f4m_14137f7c0

// @f4 0x14137f7f0
// `anonymous namespace'::SaveUserLogFunctor::operator()   bgsgamevm.cpp:631
namespace f4m_14137f800 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes)
class BSFixedString
{
public:
    const char* QString() const;

    void* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into: its start, its size and the write position (names assumed).
    struct StreamBuffer
    {
        char* pBuffer;                 // 0x00
        unsigned __int64 uiSize;       // 0x08
        char* pPos;                    // 0x10

        // Writes a string: its length, then its characters.
        __forceinline void WriteString(const char* apString)
        {
            const unsigned int uiLength = apString ? static_cast<unsigned int>(strlen(apString)) : 0;
            *reinterpret_cast<unsigned int*>(pPos) = uiLength;
            pPos += sizeof(unsigned int);
            if (uiLength)
            {
                memcpy_s(pPos, pBuffer + uiSize - pPos, apString, uiLength);
                pPos += uiLength;
            }
        }
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

    // Writes a string: its length, then its characters (straight into the stream buffer when streaming). True when
    // it was written.
    __forceinline bool WriteString(const char* apString)
    {
        const unsigned int uiLength = apString ? static_cast<unsigned int>(strlen(apString)) : 0;
        if (UseStreamBuffer && upStreamBuffer)
        {
            if (PrepareStreamBuffer(uiLength + sizeof(unsigned int)) != BSStorageDefs::kSuccess)
                return false;
            upStreamBuffer->WriteString(apString);
            return true;
        }
        if (Write(uiLength) != BSStorageDefs::kSuccess)
            return false;
        if (uiLength && WriteBytes(uiLength, apString) != BSStorageDefs::kSuccess)
            return false;
        return true;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSScript
{
    class ErrorLogger;
}

namespace
{
    // Saves the names of the user logs while every write succeeds.
    // src: PC_PDB_2019 (anonymous SaveUserLogFunctor)
    class SaveUserLogFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BSFixedString& arName, const BSScript::ErrorLogger* apLogger);

        bool bSuccess;          // 0x00
        BSStorage* pStorage;    // 0x08
    };

    // src: PC_PDB_2019 0x14137f800
    BSContainer::ForEachResult SaveUserLogFunctor::operator()(const BSFixedString& arName, const BSScript::ErrorLogger* apLogger)
    {
        bSuccess = bSuccess && pStorage->WriteString(arName.QString());
        return bSuccess ? BSContainer::Continue : BSContainer::Stop;
    }
}
}   // namespace f4m_14137f800

// @f4 0x14137fa00
// `anonymous namespace'::UserLogDeleteFunctor::operator()   bgsgamevm.cpp:591
namespace f4m_14137fa10 {
struct Obj_14137fa10
{
    virtual void* Destroy(uint32_t flags);
};

int UserLogDeleteFunctor_op_call(void* a, void* b, Obj_14137fa10* obj)
{
    if (obj)
        obj->Destroy(1);
    return 1;
}
}   // namespace f4m_14137fa10

// @f4 0x14137fa90
// BSMemStorageAllocated<BSMemStorageHeapAllocator>::`scalar deleting destructor'
namespace f4m_14137faa0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSMemStorageHeapAllocator
{
};

class Base_FUN_141b58f10
{
public:
    ~Base_FUN_141b58f10() throw();
    virtual void Dummy0();

    char pad08[0x30 - 0x8];
    void* storage;                  // 0x30
};

inline void FreeMemory_14137faa0(void* memory) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

template <class Allocator>
class BSMemStorageAllocated : public Base_FUN_141b58f10
{
public:
    virtual ~BSMemStorageAllocated() throw()
    {
        FreeMemory_14137faa0(storage);
    }

    static void operator delete(void* memory)
    {
        FreeMemory_14137faa0(memory);
    }

    void* BSMemStorageAllocated_scalar_deleting_destructor(uint32_t flags);
};

template <class Allocator>
void* BSMemStorageAllocated<Allocator>::BSMemStorageAllocated_scalar_deleting_destructor(uint32_t flags)
{
    this->BSMemStorageAllocated<Allocator>::~BSMemStorageAllocated();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class BSMemStorageAllocated<BSMemStorageHeapAllocator>;
}   // namespace f4m_14137faa0

// @f4 0x14137fb30
// BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>::`scalar deleting destructor'
namespace f4m_14137fb40 {
struct BSFixedString { void* data; ~BSFixedString(); };
struct Entry { void* key; BSFixedString name; };
void BSScrapArrayAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void ScrapHeap_Deallocate(void*, void*);
struct EntryArray {
    void* vt; Entry* data; char pad[8]; unsigned int size;
    EntryArray* BSScrapArray_scalar_deleting_destructor(unsigned int flags);
};
EntryArray* EntryArray::BSScrapArray_scalar_deleting_destructor(unsigned int flags) {
    Entry* e = data;
    if (e) {
        unsigned int n = size;
        if (n) {
            unsigned __int64 count = n;
            BSFixedString* s = &e->name;
            do { s->~BSFixedString(); s = (BSFixedString*)((char*)s + sizeof(Entry)); } while (--count);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    if (flags & 1) {
        void** block = (void**)this - 1;
        ScrapHeap_Deallocate(*block, block);
    }
    return this;
}
}   // namespace f4m_14137fb40

// @f4 0x14137fbc0
// BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_14137fbd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTCommonLLMessageQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTCommonLLMessageQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTCommonLLMessageQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_14137fbd0

// @f4 0x14137fc20
// BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_14137fc30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTCommonMessageQueue;

template <class T> class BSTMessageQueue;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (.?AV?$BSTCommonMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> : public BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTCommonMessageQueue() {}
};

// src: RTTI (slot 0 of BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTCommonMessageQueue();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14137fc30

// @f4 0x14137fc70
// BSTEventSink<BSScript::StatsEvent>::`scalar deleting destructor'
namespace f4m_14137fc80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSScript {
    struct StatsEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStatsEvent@BSScript@@@@)
template <>
class BSTEventSink<BSScript::StatsEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSScript::StatsEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSScript::StatsEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSScript::StatsEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14137fc80

// @f4 0x14137fcc0
// BSTEventSink<TESFormDeleteEvent>::`scalar deleting destructor'
namespace f4m_14137fcd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESFormDeleteEvent;

// src: RTTI (BSTEventSink<TESFormDeleteEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<TESFormDeleteEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fcd0

// @f4 0x14137fd10
// BSTEventSink<TESFormIDRemapEvent>::`scalar deleting destructor'
namespace f4m_14137fd20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESFormIDRemapEvent;

// src: RTTI (BSTEventSink<TESFormIDRemapEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<TESFormIDRemapEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fd20

// @f4 0x14137fd60
// BSTEventSink<TESInitScriptEvent>::`scalar deleting destructor'
namespace f4m_14137fd70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESInitScriptEvent;

// src: RTTI (BSTEventSink<TESInitScriptEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<TESInitScriptEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fd70

// @f4 0x14137fdb0
// BSTEventSink<TESResolveNPCTemplatesEvent>::`scalar deleting destructor'
namespace f4m_14137fdc0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESResolveNPCTemplatesEvent;

// src: RTTI (BSTEventSink<TESResolveNPCTemplatesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<TESResolveNPCTemplatesEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fdc0

// @f4 0x14137fe00
// BSTEventSink<TESUniqueIDChangeEvent>::`scalar deleting destructor'
namespace f4m_14137fe10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESUniqueIDChangeEvent;

// src: RTTI (BSTEventSink<TESUniqueIDChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<TESUniqueIDChangeEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fe10

// @f4 0x14137fe50
// BSTEventSink<InputEnableLayerDestroyedEvent>::`scalar deleting destructor'
namespace f4m_14137fe60 {
// vftable of BSTEventSink<InputEnableLayerDestroyedEvent>.  src: RTTI
extern const void* const DAT_142d925d8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for BSTEventSink<InputEnableLayerDestroyedEvent>.
struct EventSink14137fe60 {
    const void* const* vftable;

    EventSink14137fe60* BSTEventSink_scalar_deleting_destructor_6(uint32_t flags);
};

// src: RTTI - BSTEventSink<InputEnableLayerDestroyedEvent>, virtual function slot 0: scalar deleting destructor.
EventSink14137fe60* EventSink14137fe60::BSTEventSink_scalar_deleting_destructor_6(uint32_t flags)
{
    vftable = DAT_142d925d8;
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
}   // namespace f4m_14137fe60

// @f4 0x14137fea0
// BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_14137feb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTFreeList;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTFreeList() {}
};

// src: RTTI (slot 0 of BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTFreeList();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14137feb0

// @f4 0x14137fef0
// BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_14137ff00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTMessageQueue;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (slot 0 of BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTMessageQueue();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14137ff00

// @f4 0x14137ff40
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::`scalar deleting destructor'
namespace f4m_14137ff50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTObjectArena_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTObjectArena_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTObjectArena_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_14137ff50

// @f4 0x14137ffa0
// BSTScatterTableEntry<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14137ffb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14137ffb0

// @f4 0x141380000
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141380010 {
// src: PC_PDB_2019 0x141380010
// Game/Script/BGSGameVM.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript>>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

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

namespace BSScript
{
class BoundScript;
}

// BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>
struct BoundScriptPointer
{
    // BSTSmartPointer's `scalar deleting destructor', called with 0 to destroy the pointer in place.
    void* BSTSmartPointer_scalar_deleting_destructor(unsigned int uiFlags);

    BSScript::BoundScript* pObject;
};

// A shared array that stores a single element in place.
struct BSTSmallSharedArray_BoundScriptPointer
{
    ~BSTSmallSharedArray_BoundScriptPointer()
    {
        if (uiSize == 1)
            reinterpret_cast<BoundScriptPointer*>(&kData)->BSTSmartPointer_scalar_deleting_destructor(0);
    }

    unsigned int uiSize;
    union
    {
        BoundScriptPointer* pHeap;
        unsigned __int64 auiLocal[(sizeof(BoundScriptPointer) + 7) / 8];
    } kData;
};

struct BoundScriptEntry
{
    ~BoundScriptEntry() { pNext = 0; }

    unsigned __int64 kKey;
    BSTSmallSharedArray_BoundScriptPointer kValue;
    BoundScriptEntry* pNext;
};

void* BSTScatterTableEntry_scalar_deleting_destructor_2(BoundScriptEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~BoundScriptEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace f4m_141380010

// @f4 0x141380070
// BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_141380080 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141380080

// @f4 0x1413800e0
// BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount>,512>::`scalar deleting destructor'
namespace f4m_1413800f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTFreeList;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, int T1> class BSTStaticFreeList;

// src: RTTI (.?AV?$BSTFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTFreeList() {}
};

// src: RTTI (.?AV?$BSTStaticFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@$0CAA@@@)
template <>
class BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512> : public BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTStaticFreeList() {}
};

// src: RTTI (slot 0 of BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>* object, unsigned int flags)
{
    object->BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>::~BSTStaticFreeList();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1413800f0

// @f4 0x141380130
// BSScript::Internal::CachedErrorMessageImpl<<lambda_06310060173b6edb3d4ab2762098609d> >::`scalar deleting destructor'
namespace f4m_141380140 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_06310060 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_06310060* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_06310060* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_06310060* CachedErrorMessageImpl_06310060::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141380140

// @f4 0x1413801a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_381c7b3e9bb0f3141cc09bca24bc8404> >::`scalar deleting destructor'
namespace f4m_1413801b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_381c7b3e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_381c7b3e* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_381c7b3e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_381c7b3e* CachedErrorMessageImpl_381c7b3e::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413801b0

// @f4 0x141380210
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4483c9eba9e8e929c6fbe34db5737047> >::`scalar deleting destructor'
namespace f4m_141380220 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ObjectState
{
    void BSFixedString_dtor();
};

struct ObjectWithState
{
    void* dispatchTable;
    void* owner;
    ObjectState state;

    void BSScript_ICachedErrorMessage_dtor();
};

ObjectWithState* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(ObjectWithState* object, uint32_t deletionFlags)
{
    object->state.BSFixedString_dtor();
    object->BSScript_ICachedErrorMessage_dtor();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141380220

// @f4 0x141380280
// BSScript::Internal::CachedErrorMessageImpl<<lambda_452e38260b64d797ca29636ec9f36734> >::`scalar deleting destructor'
namespace f4m_141380290 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_452e3826 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_452e3826* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_452e3826* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_452e3826* CachedErrorMessageImpl_452e3826::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141380290

// @f4 0x1413802f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4b1b555910ca3777fc5821bc75fb556c> >::`scalar deleting destructor'
namespace f4m_141380300 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4b1b5559 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4b1b5559* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4b1b5559* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4b1b5559* CachedErrorMessageImpl_4b1b5559::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141380300

// @f4 0x141380360
// BSScript::Internal::CachedErrorMessageImpl<<lambda_70e12aa87cdb5e4e1e3e37e250caedc3> >::`scalar deleting destructor'
namespace f4m_141380370 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_70e12aa8 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_70e12aa8* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_70e12aa8* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_70e12aa8* CachedErrorMessageImpl_70e12aa8::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141380370

// @f4 0x1413803d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad1e7e20c912169c90e4c6fa3cb88592> >::`scalar deleting destructor'
namespace f4m_1413803e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413803e0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413803e0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413803e0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413803e0* CachedErrorMessageImpl1413803e0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413803e0

// @f4 0x141380440
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c44894a3c61c9f7bda60497d55fd495f> >::`scalar deleting destructor'
namespace f4m_141380450 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c44894a3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c44894a3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c44894a3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c44894a3* CachedErrorMessageImpl_c44894a3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141380450

// @f4 0x1413804b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f4e053b2a5fdfe57e54fdfe6a9861709> >::`scalar deleting destructor'
namespace f4m_1413804c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f4e053b2 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f4e053b2* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f4e053b2* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f4e053b2* CachedErrorMessageImpl_f4e053b2::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413804c0

// @f4 0x141380520
// std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141380530 {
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
}   // namespace f4m_141380530

// @f4 0x141380570
// std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_
namespace f4m_141380580 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c972f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142c972f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141380580

// @f4 0x1413805c0
// BSResource::ArchiveFoundStreamCB::`scalar deleting destructor'
namespace f4m_1413805d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVArchiveFoundStreamCB@BSResource@@)
namespace BSResource {
    class ArchiveFoundStreamCB {
    public:
        virtual ~ArchiveFoundStreamCB() {}
    };
}

// src: RTTI (slot 0 of BSResource::ArchiveFoundStreamCB's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::ArchiveFoundStreamCB* object, unsigned int flags)
{
    object->BSResource::ArchiveFoundStreamCB::~ArchiveFoundStreamCB();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1413805d0

// @f4 0x141380610
// BSCounterStorage::`scalar deleting destructor'
namespace f4m_141380620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStorage_dtor(void*, int);

void* BSCounterStorage_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSStorage_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380620

// @f4 0x141380670
// `anonymous namespace'::BaseCallbackAdapter::`scalar deleting destructor'
namespace f4m_141380680 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
};
void BSScript_Variable_Cleanup(void* apThis);
void BSScript_IStackCallbackFunctor_dtor(Object* apThis);

Object* BaseCallbackAdapter_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSScript_Variable_Cleanup(&apThis->k20);
	BSScript_IStackCallbackFunctor_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141380680

// @f4 0x1413806e0
// `anonymous namespace'::EventCallbackAdapter::`scalar deleting destructor'
namespace f4m_1413806f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Variable_Cleanup(void*);
void* BSScript_IStackCallbackFunctor_dtor(void*);

void* EventCallbackAdapter_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSScript_Variable_Cleanup(&apArg1->m20);
    BSScript_IStackCallbackFunctor_dtor(apArg1);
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
}   // namespace f4m_1413806f0

// @f4 0x141380760
// `anonymous namespace'::EventRelayFunctor::`scalar deleting destructor'
namespace f4m_141380770 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c51f78[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* EventRelayFunctor_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(&apArg1->m8);
    apArg1->m0 = DAT_142c51f78;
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
}   // namespace f4m_141380770

// @f4 0x1413807e0
// `anonymous namespace'::ExitToMainMenuCallback::`scalar deleting destructor'
namespace f4m_1413807f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* ExitToMainMenuCallback_scalar_deleting_destructor(unsigned int flags);
};

void* IMessageBoxCallback::ExitToMainMenuCallback_scalar_deleting_destructor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1413807f0

// @f4 0x141380830
// GameVM::`scalar deleting destructor'
namespace f4m_141380840 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameVM_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameVM_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameVM_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380840

// @f4 0x141380890
// GameScript::HandlePolicy::`scalar deleting destructor'
namespace f4m_1413808a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x30];
};

struct Member48
{
	char data[0x38];
};

struct Member80
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
	Member48 k48;
	Member80 k80;
};
extern void* DAT_142d924a8[];
void BSTScatterTableBase_dtor_2(void* apThis);
void BSTScatterTableBase_dtor_3(void* apThis);
void BSTScatterTableBase_dtor_4(void* apThis);
extern void* DAT_142d92298[];

Object* GameScript_HandlePolicy_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d924a8;
	BSTScatterTableBase_dtor_2(&apThis->k80);
	BSTScatterTableBase_dtor_3(&apThis->k48);
	BSTScatterTableBase_dtor_4(&apThis->k18);
	apThis->pVtable = DAT_142d92298;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1413808a0

// @f4 0x141380910
// BSScript::IClientVM::`scalar deleting destructor'
namespace f4m_141380920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IClientVM_dtor(void*, int);

void* BSScript_IClientVM_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_IClientVM_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380920

// @f4 0x141380970
// BSScript::ILoader::`scalar deleting destructor'
namespace f4m_141380980 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUILoader@BSScript@@)
namespace BSScript {
    struct ILoader {
    public:
        virtual ~ILoader() {}
    };
}

// src: RTTI (slot 0 of BSScript::ILoader's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSScript::ILoader* object, unsigned int flags)
{
    object->BSScript::ILoader::~ILoader();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141380980

// @f4 0x1413809c0
// BSScript::IObjectHandlePolicy::`scalar deleting destructor'
namespace f4m_1413809d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUIObjectHandlePolicy@BSScript@@)
namespace BSScript {
    struct IObjectHandlePolicy {
    public:
        virtual ~IObjectHandlePolicy() {}
    };
}

// src: RTTI (slot 0 of BSScript::IObjectHandlePolicy's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSScript::IObjectHandlePolicy* object, unsigned int flags)
{
    object->BSScript::IObjectHandlePolicy::~IObjectHandlePolicy();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1413809d0

// @f4 0x141380a10
// BSScript::IProfilePolicy::`scalar deleting destructor'
namespace f4m_141380a20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IProfilePolicy_dtor(void*, int);

void* BSScript_IProfilePolicy_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_IProfilePolicy_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380a20

// @f4 0x141380a70
// BSScript::ISavePatcherInterface::`scalar deleting destructor'
namespace f4m_141380a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_ISavePatcherInterface_dtor(void*, int);

void* BSScript_ISavePatcherInterface_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_ISavePatcherInterface_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380a80

// @f4 0x141380ad0
// BSScript::IStackCallbackFunctor::`scalar deleting destructor'
namespace f4m_141380ae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IStackCallbackFunctor_dtor(void*, int);

void* BSScript_IStackCallbackFunctor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_IStackCallbackFunctor_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380ae0

// @f4 0x141380b30
// BSScript::IStackCallbackSaveInterface::`scalar deleting destructor'
namespace f4m_141380b40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IStackCallbackSaveInterface_dtor(void*, int);

void* BSScript_IStackCallbackSaveInterface_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_IStackCallbackSaveInterface_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380b40

// @f4 0x141380b90
// `anonymous namespace'::LatentCallback::`scalar deleting destructor'
namespace f4m_141380ba0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Variable_Cleanup(void*);
void* BSScript_IStackCallbackFunctor_dtor(void*);

void* LatentCallback_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSScript_Variable_Cleanup(&apArg1->m20);
    BSScript_IStackCallbackFunctor_dtor(apArg1);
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
}   // namespace f4m_141380ba0

// @f4 0x141380c10
// BSScript::ObjectBindPolicy::`scalar deleting destructor'
namespace f4m_141380c20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_ObjectBindPolicy_dtor(void*, int);

void* BSScript_ObjectBindPolicy_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_ObjectBindPolicy_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380c20

// @f4 0x141380c70
// GameScript::ObjectBindPolicy::`scalar deleting destructor'
namespace f4m_141380c80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_ObjectBindPolicy_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_ObjectBindPolicy_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_ObjectBindPolicy_dtor(apArg1, apArg2);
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
}   // namespace f4m_141380c80

// @f4 0x141380cd0
// `anonymous namespace'::ScriptFoundCallback::`scalar deleting destructor'
namespace f4m_141380ce0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142d92988[];
void BSTScatterTableBase_dtor_5(void* apThis);
extern void* DAT_142d92248[];

Object* ScriptFoundCallback_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d92988;
	BSTScatterTableBase_dtor_5(&apThis->k18);
	apThis->pVtable = DAT_142d92248;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141380ce0

// @f4 0x141380d40
// BSScript::Internal::ReadableStringTable::StringEntry::`scalar deleting destructor'
namespace f4m_141380d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* ReadableStringTable_StringEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_141380d50

// @f4 0x141380de0
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141380df0 {
struct ScriptValue;
struct ScriptValueArray;
extern const void* const DAT_142c4a948[];

struct ArrayAllocator
{
    const void* dispatch;
    ScriptValueArray* array;

    explicit ArrayAllocator(ScriptValueArray* owner) : dispatch(DAT_142c4a948), array(owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

struct ScriptValueArray
{
    ScriptValue** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t BSTArray_Add(ScriptValue* const& value);
};

uint32_t ScriptValueArray::BSTArray_Add(ScriptValue* const& value)
{
    const uint32_t available = capacity;
    ArrayAllocator allocator(this);
    const uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, available, sizeof(*entries));
    if (index != UINT32_MAX)
        new (entries + index) ScriptValue*(value);
    return index;
}
}   // namespace f4m_141380df0

// @f4 0x141380e40
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141380e50 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkGameScript_StatsEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkGameScript_StatsEvent*));
}
}   // namespace f4m_141380e50

// @f4 0x141380e80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141380e90 {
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
}   // namespace f4m_141380e90

// @f4 0x141380ed0
// BSMemStorageHeapAllocator::Allocate   bsmemstorage.h:88
namespace f4m_141380ee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSMemStorageHeapAllocator_Allocate(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_141380ee0

// @f4 0x141380f10
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141380f20 {
struct PageOwner;

struct RecordPage
{
    unsigned char data[0x100];
    unsigned char* next;
};

struct RecordIterator
{
    unsigned char* position;
    PageOwner* owner;
};

struct RecordRange
{
    void* dispatch;
    PageOwner* owner;
    RecordPage* firstPage;
    RecordPage* currentPage;
    unsigned char* first;
    unsigned char* position;
    unsigned char* boundary;

    RecordIterator EndOfPage(unsigned char* position) const
    {
        if (currentPage && position >= reinterpret_cast<const unsigned char*>(&currentPage->next))
        {
            if (currentPage->next)
                position = currentPage->next;
        }
        RecordIterator result = {position, 0};
        return result;
    }

    RecordIterator CurrentEnd(unsigned char* boundary) const
    {
        PageOwner* pageOwner = owner;
        RecordIterator result = {pageOwner ? boundary : 0, pageOwner};
        return result;
    }

    RecordIterator BSTObjectArena_Begin() const;
};

RecordIterator RecordRange::BSTObjectArena_Begin() const
{
    unsigned char* end = boundary;
    unsigned char* current = position;
    return end == current ? EndOfPage(current) : CurrentEnd(end);
}
}   // namespace f4m_141380f20

// @f4 0x141380fc0
// `anonymous namespace'::BaseCallbackAdapter::CallCanceled   bgsgamevm.cpp:240
namespace f4m_141380fd0 {
void BaseCallbackAdapter_DecrementWaitingAndCall();

void BaseCallbackAdapter_CallCanceled(void)
{
    BaseCallbackAdapter_DecrementWaitingAndCall();
    return;
}
}   // namespace f4m_141380fd0

// @f4 0x141380fd0
// `anonymous namespace'::BaseCallbackAdapter::CallQueued   bgsgamevm.cpp:234
namespace f4m_141380fe0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141380fe0
{
    explicit BSAutoLock_141380fe0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141380fe0() throw()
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

// Stand-in for the anonymous-namespace BaseCallbackAdapter (src: RTTI).
class BaseCallbackAdapter_141380fe0
{
public:
    void BaseCallbackAdapter_CallQueued();

    void* vtable;           // 0x00
    char pad08[0x10 - 0x8];
    BSSpinLock lock;        // 0x10
    uint32_t count;         // 0x18
};

// Virtual slot 1: increments the count under the lock.
void BaseCallbackAdapter_141380fe0::BaseCallbackAdapter_CallQueued()
{
    BSAutoLock_141380fe0 guard(&lock);
    ++count;
}
}   // namespace f4m_141380fe0

// @f4 0x141381030
// `anonymous namespace'::BaseCallbackAdapter::CanSave   bgsgamevm.cpp:274
namespace f4m_141381040 {
// Always true (a trivial override).
bool BaseCallbackAdapter_CanSave()
{
    return true;
}
}   // namespace f4m_141381040

// @f4 0x141381040
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141381050 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkGameScript_StatsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141381050

// @f4 0x141381070
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141381080 {
struct BSFixedString
{
    uint64_t unknown000;
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);

void BSTArray_Clear(Object* object, bool flag)
{
    BSFixedString* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            BSFixedString* current = entries + 1;
            uint64_t remaining = count;
            do
            {
                current->~BSFixedString();
                current += 2;
            } while (--remaining != 0);
        }
        if (flag)
            BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
}
}   // namespace f4m_141381080

// @f4 0x1413810e0
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1413810f0 {
// Empties a block-linked queue of object references, releasing each held reference and either
// freeing the blocks or keeping them on the queue's free list.

// A reference-counted object; the class is not identified yet.
class Unknown1413810f0Object;

int BSScript_Object_DecRef(Unknown1413810f0Object* object);
void BSScript_Object_dtor(Unknown1413810f0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413810f0Object.
class Unknown1413810f0Ref {
public:
    ~Unknown1413810f0Ref()
    {
        Unknown1413810f0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413810f0Object* object;
};

// One block of queued references, linked to the next block.
struct Unknown1413810f0Block
{
    Unknown1413810f0Ref items[32];
    Unknown1413810f0Block* next;
};

class Unknown1413810f0Queue;
void BSTObjectArenaScrapAlloc_Deallocate(Unknown1413810f0Queue* queue, Unknown1413810f0Block* block);

class Unknown1413810f0Queue
{
public:
    void BSTObjectArena_Clear(bool freeBlocks);

private:
    void PopBlock(bool freeBlocks)
    {
        Unknown1413810f0Block* next = head->next;
        if (head == tail) {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readPos = next->items;
        }
        if (freeBlocks) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = next;
    }

    uint64_t unk00;
    Unknown1413810f0Block* head;
    Unknown1413810f0Block** tailLink;
    Unknown1413810f0Block* tail;
    Unknown1413810f0Block* freeList;
    Unknown1413810f0Ref* writePos;
    Unknown1413810f0Ref* readPos;
    uint32_t count;
};

void Unknown1413810f0Queue::BSTObjectArena_Clear(bool freeBlocks)
{
    while (count != 0) {
        readPos->~Unknown1413810f0Ref();
        ++readPos;
        if (readPos >= head->items + 32) {
            PopBlock(freeBlocks);
        }
        --count;
    }
    while (head) {
        PopBlock(freeBlocks);
    }
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    if (freeBlocks) {
        while (freeList) {
            Unknown1413810f0Block* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1413810f0

// @f4 0x141381280
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::Clear   bstobjectarena.h:367
namespace f4m_141381290 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[4112];
    };

    struct Page {
        Elem items[1];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void BSTObjectArena_Clear_2(bool freePages);
};

void BSTObjectArena::BSTObjectArena_Clear_2(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 1) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_141381290

// @f4 0x1413813d0
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1413813e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);
void BSTObjectArena_RemoveHeadPage(char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTObjectArena_ClearFront(char* arg0, uint8_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value2 != 0) {
        uint32_t result3 = BSScript_Object_DecRef(value2);
        if (result3 == 0) {
            BSScript_Object_dtor(value2);
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value2, false);
        }
    }
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<uint64_t*>((arg0 + 0x30)) += 0x8;
    char* value12 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value12 >= (value11 + 0x100)) {
        BSTObjectArena_RemoveHeadPage(arg0, arg1);
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) -= 1;
}
}   // namespace f4m_1413813e0

// @f4 0x141381470
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::ClearFront   bstobjectarena.h:346
namespace f4m_141381480 {
// src: PC_PDB_2019 0x141381480 (declaration types; members are read and written at byte offsets)

void BSTObjectArenaScrapAlloc_Deallocate(uint8_t*, uint8_t*);

void BSTObjectArena_ClearFront_2(uint8_t* self, bool a1)
{
    uint64_t t0;
    uint64_t t1;
    *(uint64_t*)(self + 0x30) = (*(uint64_t*)(self + 0x30) + (uint64_t)0x1010);
    t0 = *(uint64_t*)((self + 0x8));
    if ((*(uint64_t*)(self + 0x30) >= (t0 + (uint64_t)0x1010))) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x1010));
        if ((t0 == *(uint64_t*)(self + 0x18))) {
            *(uint64_t*)(self + 0x10) = (uint64_t)(self + 0x8);
            *(uint64_t*)(self + 0x28) = (uint64_t)0;
            *(uint64_t*)(self + 0x30) = (uint64_t)0;
            *(uint64_t*)(self + 0x18) = (uint64_t)0;
        } else {
            *(uint64_t*)(self + 0x30) = t1;
        }
        if (((uint8_t)(uint8_t)a1 != (uint8_t)0x0)) {
            BSTObjectArenaScrapAlloc_Deallocate(self, (uint8_t*)t0);
        } else {
            *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x1010)) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)(self + 0x20) = *(uint64_t*)((self + 0x8));
        }
        *(uint64_t*)((self + 0x8)) = t1;
    }
    *(uint32_t*)(self + 0x38) = (*(uint32_t*)(self + 0x38) - 1);
}
}   // namespace f4m_141381480

// @f4 0x141381500
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:209
namespace f4m_141381510 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_3(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_3(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141381510

// @f4 0x1413815f0
// BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Deallocate   bstfreelist.h:171
namespace f4m_141381600 {
// Reference-counted object deleted through its virtual destructor.
struct RefCounted
{
    virtual ~RefCounted();

    long refCount;  // 0x08
};

// Pooled node holding one reference.
struct PoolNode
{
    RefCounted* object;  // 0x00
    PoolNode* next;      // 0x08
};

// Free list of nodes guarded by a simple lock word.
struct NodePool
{
    void* owner;         // 0x00
    long lock;           // 0x08
    uint32_t pad0c;
    PoolNode* freeList;  // 0x10

    void BSTFreeList_Deallocate(PoolNode*& node);
};

// Drops the node's reference and returns the node to the free list, clearing the caller's pointer.
void NodePool::BSTFreeList_Deallocate(PoolNode*& node)
{
    RefCounted* object = node->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;

    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
    }
    _mm_mfence();
    node->next = freeList;
    freeList = node;
    node = 0;
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace f4m_141381600

// @f4 0x141381660
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141381670 {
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
}   // namespace f4m_141381670

// @f4 0x1413816a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage> >::Dea   bstscattertable.h:1666
namespace f4m_1413816b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413816b0

// @f4 0x1413817b0
// BSMemStorageHeapAllocator::Destroy   bsmemstorage.h:89
namespace f4m_1413817c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSMemStorageHeapAllocator_Destroy(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413817c0

// @f4 0x141381850
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141381860 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Element_141381860
{
    void* first;                            // 0x00
    BSFixedString_FUN_141b41e60 name;       // 0x08
};

struct Container_141381860
{
    void* pad;                              // 0x00
    Element_141381860* elements;            // 0x08
    void BSTArray_DestructItems(uint32_t start, uint32_t count);
};

void Container_141381860::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    Element_141381860* item = elements + start;
    for (uint32_t i = 0; i < count; ++i)
        item[i].~Element_141381860();
}
}   // namespace f4m_141381860

// @f4 0x141381940
// BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::DoTryPop   bstmessagequeue.h:513
namespace f4m_141381950 {
namespace GameScript {
    // src: RTTI (intrusive count at +0x08, deleting destructor in vtable slot 0)
    class DelayFunctor {
    public:
        virtual ~DelayFunctor();

        long uiRefCount;
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* object = other.pPtr;
        T* old = pPtr;
        if (object != old) {
            if (object) {
                _InterlockedIncrement(&object->uiRefCount);
            }
            pPtr = object;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* pPtr;
};

typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> DelayFunctorPtr;

// src: PC_PDB_2019 (class names)
template <class T>
struct BSTFreeListElem {
    T elem;
    BSTFreeListElem* next;
};

// A free list guarded by a non-reentrant spin lock.  src: PC_PDB_2019 (class name)
template <class T>
class BSTFreeList {
public:
    void Release(BSTFreeListElem<T>* element)
    {
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
        }
        _mm_mfence();
        element->next = free;
        free = element;
        _mm_mfence();
        _InterlockedCompareExchange(&lock, 0, 1);
    }

    void* vtable;
    long lock;
    BSTFreeListElem<T>* free;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonMessageQueue {
public:
    virtual ~BSTCommonMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage);
    virtual bool DoTryPop(T& aMessage);

    long lock;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    virtual bool DoTryPop(T& aMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

// src: PC_PDB_2019 0x141381950
template <>
bool BSTCommonLLMessageQueue<DelayFunctorPtr>::DoTryPop(DelayFunctorPtr& aMessage)
{
    BSTFreeListElem<DelayFunctorPtr>* head = pHead;
    if (head) {
        aMessage = head->elem;
        pHead = head->next;
        BSTFreeList<DelayFunctorPtr>* freeList = pFreeList;
        head->elem.~DelayFunctorPtr();
        freeList->Release(head);
        return true;
    }
    return false;
}
}   // namespace f4m_141381950

// @f4 0x141381a10
// BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::DoTryPop   bstmessagequeue.h:85
namespace f4m_141381a20 {
// Always false (a trivial override).
bool BSTCommonMessageQueue_DoTryPop()
{
    return false;
}
}   // namespace f4m_141381a20

// @f4 0x141381a20
// BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::DoTryPush   bstmessagequeue.h:489
namespace f4m_141381a30 {
char BSTFreeList_Allocate(__int64, __int64, __int64);

namespace GameScript {
// A script functor held alive by an intrusive reference count.  src: PDB 1.10.155
class DelayFunctor {
public:
    virtual ~DelayFunctor();

    long uiRefCount;    // 08
};
}

// An owning reference: the payload of a queued message.  src: PDB 1.10.155
struct DelayMessage {
    GameScript::DelayFunctor* pPtr;    // 00
};

// One linked slot of the message queue's free list.  src: PDB 1.10.155
struct FreeListElem {
    DelayMessage value;    // 00
    FreeListElem* pNext;   // 08
};

// A FIFO of messages stored in slots from a free list.  src: RTTI
class MessageQueue {
public:
    void* reserved[2];       // 00
    void* pFreeList;         // 10
    FreeListElem* pHead;     // 18
    FreeListElem** ppTail;   // 20
};

// BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> >::DoTryPush.  src: PDB 1.10.155
bool BSTCommonLLMessageQueue_DoTryPush(MessageQueue* self, const DelayMessage* aMessage)
{
    FreeListElem* pElem = nullptr;
    if (self->pFreeList != nullptr)
    {
        DelayMessage adopted;
        adopted.pPtr = aMessage->pPtr;
        if (adopted.pPtr)
            _InterlockedIncrement(&adopted.pPtr->uiRefCount);

        if (BSTFreeList_Allocate((__int64)self->pFreeList, (__int64)&pElem, (__int64)&adopted))
        {
            if (self->pHead == nullptr)
                self->ppTail = &self->pHead;

            FreeListElem** nextSlot = (FreeListElem**)pElem;
            *self->ppTail = pElem;
            *++nextSlot = nullptr;
            self->ppTail = nextSlot;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141381a30

// @f4 0x141381aa0
// BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::DoTryPush   bstmessagequeue.h:84
namespace f4m_141381ab0 {
// Always false (a trivial override).
bool BSTCommonMessageQueue_DoTryPush()
{
    return false;
}
}   // namespace f4m_141381ab0

// @f4 0x141381ab0
// BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Elem   bstfreelist.h:122
namespace f4m_141381ac0 {
void* BSTFreeListElem_Elem(void* value)
{
    return value;
}
}   // namespace f4m_141381ac0

// @f4 0x141381ac0
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_141381ad0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End() const;
};

Position PagedBuffer::BSTObjectArena_End() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_141381ad0

// @f4 0x141381b00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1340
namespace f4m_141381b10 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_141381b10

// @f4 0x141381b30
// `anonymous namespace'::BaseCallbackAdapter::EndMultiDispatch   bgsgamevm.cpp:252
namespace f4m_141381b40 {
void BaseCallbackAdapter_DecrementWaitingAndCall();

void BaseCallbackAdapter_EndMultiDispatch(void)
{
    BaseCallbackAdapter_DecrementWaitingAndCall();
    return;
}
}   // namespace f4m_141381b40

// @f4 0x141381b40
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::ErrorLogger *,BSTDefaultScatterTable<BSFixedString,BSScript::ErrorLogger *> > >::GetAt   bsthashmap.h:211
namespace f4m_141381b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_141381b50

// @f4 0x141381b50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:301
namespace f4m_141381b60 {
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
}   // namespace f4m_141381b60

// @f4 0x141381bb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1133
namespace f4m_141381bc0 {
struct ScatterEntry141381bc0 {
    const void* key;
    void* value;
    ScatterEntry141381bc0* next;
};

struct ScatterTable141381bc0 {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ScatterEntry141381bc0* sentinel;
    void* allocator;
    ScatterEntry141381bc0* entries;

    bool Get(const void** key, void** value);
};

extern void BSCRC32_GenerateCRC(unsigned int* hash, const void* key, unsigned int seed);

// src: reasoned name (finds the key in the scatter table and copies out its value)
bool ScatterTable141381bc0::Get(const void** key, void** value)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    ScatterEntry141381bc0* result = 0;
    if (entries) {
        ScatterEntry141381bc0* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace f4m_141381bc0

// @f4 0x141381c50
// `anonymous namespace'::EventCallbackAdapter::GetCallbackType   bgsgamevm.cpp:341
namespace f4m_141381c60 {
// Returns the fixed value 0x1; what the value means is not known yet.
int EventCallbackAdapter_GetCallbackType()
{
    return 0x1;
}
}   // namespace f4m_141381c60

// @f4 0x141381c60
// `anonymous namespace'::LatentCallback::GetCallbackType   bgsgamevm.cpp:393
namespace f4m_141381c70 {
// Returns the fixed value 0x2; what the value means is not known yet.
int LatentCallback_GetCallbackType()
{
    return 0x2;
}
}   // namespace f4m_141381c70

// @f4 0x141381c70
// BSScript::SimpleAllocMemoryPagePolicy::GetCurrentMemorySize   bsscriptmemorypagepolicy.h:162
namespace f4m_141381c80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};
int BSScript_SimpleAllocMemoryPagePolicy_GetCurrentMemorySize(const UnknownRecord* record)
{
    return record->unk24;
}
}   // namespace f4m_141381c80

// @f4 0x141381c80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_06310060173b6edb3d4ab2762098609d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141381c90 {
struct Object2_141381c90 {
    const char* data;               
};

struct WordHolder_141381c90 {
    uint16_t value;                 
};

struct Source_141381c90 {
    WordHolder_141381c90* holder;   
};

struct Object_141381c90 {
    uint64_t unk00;                 
    Source_141381c90* source;       
    Object2_141381c90 name;   
};

struct FormatState_141381c90 {
    char buffer[0x400];             
    const char* formatted;          
    uint32_t unk404;                
};

extern "C" int DAT_1458d4178;
extern "C" Object2_141381c90 DAT_1458d4170;
extern "C" const char DAT_142c4bb83;
extern "C" const char DAT_142d932b0;
extern "C" char QEmptyString_2_destroy_empty;

void BSFixedString_ctor_2(void* obj, const char* text);
void BSFixedString_op_shift_left(void* obj, const char* text);
void atexit_f(void* target);
void BSStringT_SPrintF(FormatState_141381c90* state, const char* format, int arg1, int arg2);
int BSFixedString_op_assign(void* target, Object2_141381c90* name);

int Internal_CachedErrorMessageImpl_GetErrorMsg(Object_141381c90* object, void* target)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    if (object->name.data == DAT_1458d4170.data) {
        FormatState_141381c90 state;
        state.formatted = 0;
        state.unk404 = 0;
        BSStringT_SPrintF(&state, &DAT_142d932b0, 0x11, object->source->holder->value);
        const char* text = state.formatted;
        BSFixedString_op_shift_left(&object->name, text ? text : &DAT_142c4bb83);
    }

    return BSFixedString_op_assign(target, &object->name);
}
}   // namespace f4m_141381c90

// @f4 0x141381d60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_381c7b3e9bb0f3141cc09bca24bc8404> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141381d70 {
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
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_381c7b3e_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_381c7b3e_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141381d70

// @f4 0x141381de0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4483c9eba9e8e929c6fbe34db5737047> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141381df0 {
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
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_4483c9eb_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_4483c9eb_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141381df0

// @f4 0x141381e60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_452e38260b64d797ca29636ec9f36734> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141381e70 {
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
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_452e3826_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_4(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_452e3826_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141381e70

// @f4 0x141381ee0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4b1b555910ca3777fc5821bc75fb556c> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141381ef0 {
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
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_4b1b5559_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_5(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_4b1b5559_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141381ef0

// @f4 0x141381f60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_70e12aa87cdb5e4e1e3e37e250caedc3> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141381f70 {
struct FixedString
{
    const void* entry;
};

struct ErrorSource;
struct CachedErrorMessage
{
    const void* dispatch;
    ErrorSource* source;
    FixedString message;

    void Internal_CachedErrorMessageImpl_GetErrorMsg_6(FixedString& output);
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());
void BSFixedString_ctor_2(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* string, const FixedString* source);
void lambda_70e12aa8_op_call(ErrorSource* source, FixedString* message);

inline const FixedString& EmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

void CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_6(FixedString& output)
{
    if (message.entry == EmptyString().entry)
        lambda_70e12aa8_op_call(source, &message);
    BSFixedString_op_assign(&output, &message);
}
}   // namespace f4m_141381f70

// @f4 0x141381fe0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad1e7e20c912169c90e4c6fa3cb88592> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141381ff0 {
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
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_ad1e7e20_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_7(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_ad1e7e20_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141381ff0

// @f4 0x141382060
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c44894a3c61c9f7bda60497d55fd495f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141382070 {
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
extern char DAT_142d93390[];

void BSFixedString_ctor_2(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
void* BSStringT_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_8(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_2(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF(&buffer, DAT_142d93390, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_141382070

// @f4 0x141382130
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f4e053b2a5fdfe57e54fdfe6a9861709> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141382140 {
struct CachedErrorMessage141382140 {
    void* vtable;
    void* context;
    void* message;
};

extern uint32_t DAT_1458d4178;
extern void* DAT_1458d4170;
extern void QEmptyString_2_destroy_empty();
void BSFixedString_ctor_2(void** str, const char* text);
int atexit_f(void (*func)());
void lambda_f4e053b2_op_call(void* context, void** message);
void BSFixedString_op_assign(void** out, void** message);

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda> (virtual slot 1): builds the message on first use
// and copies it out.
void CachedErrorMessageImpl_GetErrorMessage(CachedErrorMessage141382140* self, void** out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (self->message == DAT_1458d4170) {
        lambda_f4e053b2_op_call(self->context, &self->message);
    }
    BSFixedString_op_assign(out, &self->message);
}
}   // namespace f4m_141382140

// @f4 0x1413821b0
// GameScript::ObjectBindPolicy::GetExtraInfoSize   bgsgamescriptobjectbindpolicy.h:92
namespace f4m_1413821c0 {
int GameScript_ObjectBindPolicy_GetExtraInfoSize()
{
    return 0;
}
}   // namespace f4m_1413821c0

// @f4 0x1413821c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:236
namespace f4m_1413821d0 {
// BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger*>: one slot of the hash table.
struct BSFixedStringBSScript_ErrorLoggerEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_ErrorLoggerEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::ErrorLogger*: the counts of a hash table.
struct BSFixedStringBSScript_ErrorLoggerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_ErrorLoggerEntry* GetNewEntry(BSFixedStringBSScript_ErrorLoggerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_ErrorLoggerEntry* BSFixedStringBSScript_ErrorLoggerEntryKernel::GetNewEntry(BSFixedStringBSScript_ErrorLoggerEntry* entries)
{
    BSFixedStringBSScript_ErrorLoggerEntry* entry = nullptr;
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
}   // namespace f4m_1413821d0

// @f4 0x141382240
// GameScript::HandlePolicy::GetPersistCount   bgsgamescripthandlepolicy.h:108
namespace f4m_141382250 {
struct SpinLock
{
    uint32_t owner;
    volatile long depth;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);

struct SpinLockScope
{
    SpinLock* lock;

    void Enter(SpinLock* acquiredLock)
    {
        lock = acquiredLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            const long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct LockedTable
{
    void* vtable;
    SpinLock lock;
    void* allocator;
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
};

uint32_t GameScript_HandlePolicy_GetPersistCount(LockedTable* table)
{
    SpinLockScope scope;
    scope.Enter(&table->lock);
    const uint32_t used = table->capacity - table->freeCount;
    scope.Leave();
    return used;
}
}   // namespace f4m_141382250

// @f4 0x1413822a0
// `anonymous namespace'::EventCallbackAdapter::HasCallback   bgsgamevm.cpp:345
namespace f4m_1413822b0 {
// EventCallbackAdapter_HasCallback: whether the pointer at +0x30 is set.
// src: reasoned (name unknown)
struct Object_1413822b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30

    bool EventCallbackAdapter_HasCallback();
};

bool Object_1413822b0::EventCallbackAdapter_HasCallback()
{
    return value != 0;
}
}   // namespace f4m_1413822b0

// @f4 0x1413822b0
// `anonymous namespace'::LatentCallback::HasCallback   bgsgamevm.cpp:397
namespace f4m_1413822c0 {
// Always true (a trivial override).
bool LatentCallback_HasCallback()
{
    return true;
}
}   // namespace f4m_1413822c0

// @f4 0x1413822c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:217
namespace f4m_1413822d0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1413822d0

// @f4 0x1413822e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:215
namespace f4m_1413822f0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1413822f0

// @f4 0x141382300
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:213
namespace f4m_141382310 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141382310

// @f4 0x141382310
// BSScript::SimpleAllocMemoryPagePolicy::IgnoreUpperMemoryLimit   bsscriptmemorypagepolicy.h:174
namespace f4m_141382320 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    unsigned char unk18;
};
void BSScript_SimpleAllocMemoryPagePolicy_IgnoreUpperMemoryLimit(UnknownRecord* record, unsigned char value)
{
    record->unk18 = value;
}
}   // namespace f4m_141382320

// @f4 0x141382320
// BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Init   bstfreelist.h:233
namespace f4m_141382330 {
// Free-list node: an eight-byte payload followed by the link to the next node.
struct BSTFreeListElem {
    unsigned char m_payload[8];
    BSTFreeListElem* pNext;
};

// Free-list header: vtable pointer, lock word, padding, head pointer.
struct BSTFreeList {
    void* m_vftable;
    volatile long uiLock;
    unsigned int m_pad0;
    BSTFreeListElem* pFree;
};

// src: PDB 1.10.155  BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Init
void BSTFreeList_Init(BSTFreeList* aThis, unsigned int auiNumElem, BSTFreeListElem* apElem)
{
    aThis->pFree = apElem;

    while (_InterlockedCompareExchange(&aThis->uiLock, 1, 0) != 0)
        ;

    _mm_mfence();

    unsigned int count = auiNumElem - 1;
    if (count != 0)
    {
        unsigned __int64 remaining = count;
        do
        {
            apElem->pNext = apElem + 1;
            ++apElem;
            --remaining;
        } while (remaining != 0);
    }

    apElem->pNext = nullptr;

    _mm_mfence();
    _InterlockedCompareExchange(&aThis->uiLock, 0, 1);
}
}   // namespace f4m_141382330

// @f4 0x141382380
// BSTSingletonSDM<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141382390 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcbb0;
extern SingletonSource DAT_145add3e0;
Singleton* GameScript_CombatEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_5()
{
    if (!DAT_145adcbb0)
        DAT_145adcbb0 = GameScript_CombatEventHandler_ctor(&DAT_145add3e0);
}
}   // namespace f4m_141382390

// @f4 0x1413823b0
// BSTSingletonSDM<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1413823c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adccc0;
extern SingletonSource DAT_145add4b0;
Singleton* GameScript_CustomEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_6()
{
    if (!DAT_145adccc0)
        DAT_145adccc0 = GameScript_CustomEventHandler_ctor(&DAT_145add4b0);
}
}   // namespace f4m_1413823c0

// @f4 0x1413823e0
// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1413823f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da220;
extern SingletonSource DAT_145add500;
Singleton* GameScript_DistanceEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_7()
{
    if (!DAT_1459da220)
        DAT_1459da220 = GameScript_DistanceEventHandler_ctor(&DAT_145add500);
}
}   // namespace f4m_1413823f0

// @f4 0x141382410
// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141382420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da228;
extern SingletonSource DAT_145add540;
Singleton* GameScript_LOSEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_8()
{
    if (!DAT_1459da228)
        DAT_1459da228 = GameScript_LOSEventHandler_ctor(&DAT_145add540);
}
}   // namespace f4m_141382420

// @f4 0x141382440
// BSTSingletonSDM<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141382450 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf00;
extern SingletonSource DAT_145add580;
Singleton* GameScript_MenuEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_9()
{
    if (!DAT_145adcf00)
        DAT_145adcf00 = GameScript_MenuEventHandler_ctor(&DAT_145add580);
}
}   // namespace f4m_141382450

// @f4 0x141382470
// BSTSingletonSDM<GameScript::PathingCallbackMgr,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141382480 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf30;
extern SingletonSource DAT_145add640;
Singleton* GameScript_PathingCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_10()
{
    if (!DAT_145adcf30)
        DAT_145adcf30 = GameScript_PathingCallbackMgr_ctor(&DAT_145add640);
}
}   // namespace f4m_141382480

// @f4 0x1413824a0
// BSTSingletonSDM<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1413824b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add090;
extern SingletonSource DAT_145add690;
Singleton* GameScript_SleepEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_11()
{
    if (!DAT_145add090)
        DAT_145add090 = GameScript_SleepEventHandler_ctor(&DAT_145add690);
}
}   // namespace f4m_1413824b0

// @f4 0x1413824d0
// BSTSingletonSDM<GameScript::TeleportEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1413824e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3c0;
extern SingletonSource DAT_145add6d0;
Singleton* GameScript_TeleportEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_12()
{
    if (!DAT_145add3c0)
        DAT_145add3c0 = GameScript_TeleportEventHandler_ctor(&DAT_145add6d0);
}
}   // namespace f4m_1413824e0

// @f4 0x141382500
// BSTSingletonSDM<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141382510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3c8;
extern SingletonSource DAT_145add710;
Singleton* GameScript_TrackedStatsEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_13()
{
    if (!DAT_145add3c8)
        DAT_145add3c8 = GameScript_TrackedStatsEventHandler_ctor(&DAT_145add710);
}
}   // namespace f4m_141382510

// @f4 0x141382530
// BSTSingletonSDM<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141382540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3d0;
extern SingletonSource DAT_145add760;
Singleton* GameScript_WaitEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_14()
{
    if (!DAT_145add3d0)
        DAT_145add3d0 = GameScript_WaitEventHandler_ctor(&DAT_145add760);
}
}   // namespace f4m_141382540

// @f4 0x141382560
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_141382570 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcbb0;
extern SingletonSource DAT_145add3e0;
Singleton* GameScript_CombatEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_5()
{
    if (!DAT_145adcbb0)
        DAT_145adcbb0 = GameScript_CombatEventHandler_ctor(&DAT_145add3e0);
}
}   // namespace f4m_141382570

// @f4 0x141382590
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_1413825a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adccc0;
extern SingletonSource DAT_145add4b0;
Singleton* GameScript_CustomEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_6()
{
    if (!DAT_145adccc0)
        DAT_145adccc0 = GameScript_CustomEventHandler_ctor(&DAT_145add4b0);
}
}   // namespace f4m_1413825a0

// @f4 0x1413825c0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_1413825d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da220;
extern SingletonSource DAT_145add500;
Singleton* GameScript_DistanceEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_7()
{
    if (!DAT_1459da220)
        DAT_1459da220 = GameScript_DistanceEventHandler_ctor(&DAT_145add500);
}
}   // namespace f4m_1413825d0

// @f4 0x1413825f0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_141382600 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da228;
extern SingletonSource DAT_145add540;
Singleton* GameScript_LOSEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_8()
{
    if (!DAT_1459da228)
        DAT_1459da228 = GameScript_LOSEventHandler_ctor(&DAT_145add540);
}
}   // namespace f4m_141382600

// @f4 0x141382620
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_141382630 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf00;
extern SingletonSource DAT_145add580;
Singleton* GameScript_MenuEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_9()
{
    if (!DAT_145adcf00)
        DAT_145adcf00 = GameScript_MenuEventHandler_ctor(&DAT_145add580);
}
}   // namespace f4m_141382630

// @f4 0x141382650
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::PathingCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr> > >::InitSDM   bstsingleton.h:101
namespace f4m_141382660 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145adcf30;
extern SingletonSource DAT_145add640;
Singleton* GameScript_PathingCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_10()
{
    if (!DAT_145adcf30)
        DAT_145adcf30 = GameScript_PathingCallbackMgr_ctor(&DAT_145add640);
}
}   // namespace f4m_141382660

// @f4 0x141382680
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_141382690 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add090;
extern SingletonSource DAT_145add690;
Singleton* GameScript_SleepEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_11()
{
    if (!DAT_145add090)
        DAT_145add090 = GameScript_SleepEventHandler_ctor(&DAT_145add690);
}
}   // namespace f4m_141382690

// @f4 0x1413826b0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_1413826c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3c0;
extern SingletonSource DAT_145add6d0;
Singleton* GameScript_TeleportEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_12()
{
    if (!DAT_145add3c0)
        DAT_145add3c0 = GameScript_TeleportEventHandler_ctor(&DAT_145add6d0);
}
}   // namespace f4m_1413826c0

// @f4 0x1413826e0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_1413826f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3c8;
extern SingletonSource DAT_145add710;
Singleton* GameScript_TrackedStatsEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_13()
{
    if (!DAT_145add3c8)
        DAT_145add3c8 = GameScript_TrackedStatsEventHandler_ctor(&DAT_145add710);
}
}   // namespace f4m_1413826f0

// @f4 0x141382710
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_141382720 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add3d0;
extern SingletonSource DAT_145add760;
Singleton* GameScript_WaitEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_14()
{
    if (!DAT_145add3d0)
        DAT_145add3d0 = GameScript_WaitEventHandler_ctor(&DAT_145add760);
}
}   // namespace f4m_141382720

// @f4 0x141382760
// BSTSingletonSDM<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382770 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145add3b8;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145add3b8) {
        DAT_145add3b8->Destroy(false);
        DAT_145add3b8 = nullptr;
    }
}
}   // namespace f4m_141382770

// @f4 0x141382790
// BSTSingletonSDM<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1413827a0 {
// GameScript::CombatEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_CombatEventHandler {
public:
    virtual ~GameScript_CombatEventHandler();
};

extern GameScript_CombatEventHandler* g_145adcbb0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_CombatEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CombatEventHandlerSDM::KillSDM()
{
    if (g_145adcbb0) {
        g_145adcbb0->~GameScript_CombatEventHandler();
        g_145adcbb0 = nullptr;
    }
}
}   // namespace f4m_1413827a0

// @f4 0x1413827c0
// BSTSingletonSDM<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1413827d0 {
// GameScript::CustomEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_CustomEventHandler {
public:
    virtual ~GameScript_CustomEventHandler();
};

extern GameScript_CustomEventHandler* g_145adccc0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_CustomEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CustomEventHandlerSDM::KillSDM()
{
    if (g_145adccc0) {
        g_145adccc0->~GameScript_CustomEventHandler();
        g_145adccc0 = nullptr;
    }
}
}   // namespace f4m_1413827d0

// @f4 0x1413827f0
// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382800 {
// GameScript::DistanceEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_DistanceEventHandler {
public:
    virtual ~GameScript_DistanceEventHandler();
};

extern GameScript_DistanceEventHandler* g_1459da220;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_DistanceEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_DistanceEventHandlerSDM::KillSDM()
{
    if (g_1459da220) {
        g_1459da220->~GameScript_DistanceEventHandler();
        g_1459da220 = nullptr;
    }
}
}   // namespace f4m_141382800

// @f4 0x141382820
// BSTSingletonSDM<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382830 {
// GameScript::FragmentEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_FragmentEventHandler {
public:
    virtual ~GameScript_FragmentEventHandler();
};

extern GameScript_FragmentEventHandler* g_145adcc80;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_FragmentEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_FragmentEventHandlerSDM::KillSDM()
{
    if (g_145adcc80) {
        g_145adcc80->~GameScript_FragmentEventHandler();
        g_145adcc80 = nullptr;
    }
}
}   // namespace f4m_141382830

// @f4 0x141382850
// BSTSingletonSDM<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382860 {
// GameScript::InventoryEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_InventoryEventHandler {
public:
    virtual ~GameScript_InventoryEventHandler();
};

extern GameScript_InventoryEventHandler* g_145adcde0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_InventoryEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_InventoryEventHandlerSDM::KillSDM()
{
    if (g_145adcde0) {
        g_145adcde0->~GameScript_InventoryEventHandler();
        g_145adcde0 = nullptr;
    }
}
}   // namespace f4m_141382860

// @f4 0x141382880
// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382890 {
// GameScript::LOSEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_LOSEventHandler {
public:
    virtual ~GameScript_LOSEventHandler();
};

extern GameScript_LOSEventHandler* g_1459da228;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_LOSEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_LOSEventHandlerSDM::KillSDM()
{
    if (g_1459da228) {
        g_1459da228->~GameScript_LOSEventHandler();
        g_1459da228 = nullptr;
    }
}
}   // namespace f4m_141382890

// @f4 0x1413828b0
// BSTSingletonSDM<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1413828c0 {
// GameScript::MenuEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_MenuEventHandler {
public:
    virtual ~GameScript_MenuEventHandler();
};

extern GameScript_MenuEventHandler* g_145adcf00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_MenuEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_MenuEventHandlerSDM::KillSDM()
{
    if (g_145adcf00) {
        g_145adcf00->~GameScript_MenuEventHandler();
        g_145adcf00 = nullptr;
    }
}
}   // namespace f4m_1413828c0

// @f4 0x1413828e0
// BSTSingletonSDM<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1413828f0 {
// GameScript::SleepEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_SleepEventHandler {
public:
    virtual ~GameScript_SleepEventHandler();
};

extern GameScript_SleepEventHandler* g_145add090;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_SleepEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SleepEventHandlerSDM::KillSDM()
{
    if (g_145add090) {
        g_145add090->~GameScript_SleepEventHandler();
        g_145add090 = nullptr;
    }
}
}   // namespace f4m_1413828f0

// @f4 0x141382910
// BSTSingletonSDM<GameScript::TeleportEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382920 {
struct ScriptRegistration {
    virtual void Destroy(uint32_t deleteFlags);
};

extern ScriptRegistration* DAT_145add3c0;

void BSTSingletonSDM_KillSDM_2()
{
    if (DAT_145add3c0) {
        DAT_145add3c0->Destroy(0);
        DAT_145add3c0 = 0;
    }
}
}   // namespace f4m_141382920

// @f4 0x141382940
// BSTSingletonSDM<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382950 {
// GameScript::TimerEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TimerEventHandler {
public:
    virtual ~GameScript_TimerEventHandler();
};

extern GameScript_TimerEventHandler* g_1459da230;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_TimerEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TimerEventHandlerSDM::KillSDM()
{
    if (g_1459da230) {
        g_1459da230->~GameScript_TimerEventHandler();
        g_1459da230 = nullptr;
    }
}
}   // namespace f4m_141382950

// @f4 0x141382970
// BSTSingletonSDM<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382980 {
// GameScript::TrackedStatsEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TrackedStatsEventHandler {
public:
    virtual ~GameScript_TrackedStatsEventHandler();
};

extern GameScript_TrackedStatsEventHandler* g_145add3c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_TrackedStatsEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TrackedStatsEventHandlerSDM::KillSDM()
{
    if (g_145add3c8) {
        g_145add3c8->~GameScript_TrackedStatsEventHandler();
        g_145add3c8 = nullptr;
    }
}
}   // namespace f4m_141382980

// @f4 0x1413829a0
// BSTSingletonSDM<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1413829b0 {
// GameScript::WaitEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_WaitEventHandler {
public:
    virtual ~GameScript_WaitEventHandler();
};

extern GameScript_WaitEventHandler* g_145add3d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_WaitEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_WaitEventHandlerSDM::KillSDM()
{
    if (g_145add3d0) {
        g_145add3d0->~GameScript_WaitEventHandler();
        g_145add3d0 = nullptr;
    }
}
}   // namespace f4m_1413829b0

// @f4 0x1413829d0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_1413829e0 {
// GameScript::BasicEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_BasicEventHandler {
public:
    virtual ~GameScript_BasicEventHandler();
};

extern GameScript_BasicEventHandler* g_145add3b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>
struct GameScript_BasicEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_BasicEventHandlerSDMBase::KillSDM()
{
    if (g_145add3b8) {
        g_145add3b8->~GameScript_BasicEventHandler();
        g_145add3b8 = nullptr;
    }
}
}   // namespace f4m_1413829e0

// @f4 0x141382a00
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382a10 {
// GameScript::CombatEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_CombatEventHandler {
public:
    virtual ~GameScript_CombatEventHandler();
};

extern GameScript_CombatEventHandler* g_145adcbb0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>>>
struct GameScript_CombatEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CombatEventHandlerSDMBase::KillSDM()
{
    if (g_145adcbb0) {
        g_145adcbb0->~GameScript_CombatEventHandler();
        g_145adcbb0 = nullptr;
    }
}
}   // namespace f4m_141382a10

// @f4 0x141382a30
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382a40 {
// GameScript::CustomEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_CustomEventHandler {
public:
    virtual ~GameScript_CustomEventHandler();
};

extern GameScript_CustomEventHandler* g_145adccc0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>>>
struct GameScript_CustomEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CustomEventHandlerSDMBase::KillSDM()
{
    if (g_145adccc0) {
        g_145adccc0->~GameScript_CustomEventHandler();
        g_145adccc0 = nullptr;
    }
}
}   // namespace f4m_141382a40

// @f4 0x141382a60
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382a70 {
// GameScript::DistanceEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_DistanceEventHandler {
public:
    virtual ~GameScript_DistanceEventHandler();
};

extern GameScript_DistanceEventHandler* g_1459da220;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>
struct GameScript_DistanceEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_DistanceEventHandlerSDMBase::KillSDM()
{
    if (g_1459da220) {
        g_1459da220->~GameScript_DistanceEventHandler();
        g_1459da220 = nullptr;
    }
}
}   // namespace f4m_141382a70

// @f4 0x141382a90
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382aa0 {
// GameScript::FragmentEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_FragmentEventHandler {
public:
    virtual ~GameScript_FragmentEventHandler();
};

extern GameScript_FragmentEventHandler* g_145adcc80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>>>
struct GameScript_FragmentEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_FragmentEventHandlerSDMBase::KillSDM()
{
    if (g_145adcc80) {
        g_145adcc80->~GameScript_FragmentEventHandler();
        g_145adcc80 = nullptr;
    }
}
}   // namespace f4m_141382aa0

// @f4 0x141382ac0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382ad0 {
// GameScript::InventoryEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_InventoryEventHandler {
public:
    virtual ~GameScript_InventoryEventHandler();
};

extern GameScript_InventoryEventHandler* g_145adcde0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>>>
struct GameScript_InventoryEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_InventoryEventHandlerSDMBase::KillSDM()
{
    if (g_145adcde0) {
        g_145adcde0->~GameScript_InventoryEventHandler();
        g_145adcde0 = nullptr;
    }
}
}   // namespace f4m_141382ad0

// @f4 0x141382af0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382b00 {
// GameScript::LOSEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_LOSEventHandler {
public:
    virtual ~GameScript_LOSEventHandler();
};

extern GameScript_LOSEventHandler* g_1459da228;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>>>
struct GameScript_LOSEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_LOSEventHandlerSDMBase::KillSDM()
{
    if (g_1459da228) {
        g_1459da228->~GameScript_LOSEventHandler();
        g_1459da228 = nullptr;
    }
}
}   // namespace f4m_141382b00

// @f4 0x141382b20
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382b30 {
// GameScript::MenuEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_MenuEventHandler {
public:
    virtual ~GameScript_MenuEventHandler();
};

extern GameScript_MenuEventHandler* g_145adcf00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>
struct GameScript_MenuEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_MenuEventHandlerSDMBase::KillSDM()
{
    if (g_145adcf00) {
        g_145adcf00->~GameScript_MenuEventHandler();
        g_145adcf00 = nullptr;
    }
}
}   // namespace f4m_141382b30

// @f4 0x141382b50
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382b60 {
// GameScript::SleepEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_SleepEventHandler {
public:
    virtual ~GameScript_SleepEventHandler();
};

extern GameScript_SleepEventHandler* g_145add090;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>
struct GameScript_SleepEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SleepEventHandlerSDMBase::KillSDM()
{
    if (g_145add090) {
        g_145add090->~GameScript_SleepEventHandler();
        g_145add090 = nullptr;
    }
}
}   // namespace f4m_141382b60

// @f4 0x141382b80
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382b90 {
// GameScript::TeleportEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TeleportEventHandler {
public:
    virtual ~GameScript_TeleportEventHandler();
};

extern GameScript_TeleportEventHandler* g_145add3c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>>>
struct GameScript_TeleportEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TeleportEventHandlerSDMBase::KillSDM()
{
    if (g_145add3c0) {
        g_145add3c0->~GameScript_TeleportEventHandler();
        g_145add3c0 = nullptr;
    }
}
}   // namespace f4m_141382b90

// @f4 0x141382bb0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382bc0 {
// GameScript::TimerEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TimerEventHandler {
public:
    virtual ~GameScript_TimerEventHandler();
};

extern GameScript_TimerEventHandler* g_1459da230;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>
struct GameScript_TimerEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TimerEventHandlerSDMBase::KillSDM()
{
    if (g_1459da230) {
        g_1459da230->~GameScript_TimerEventHandler();
        g_1459da230 = nullptr;
    }
}
}   // namespace f4m_141382bc0

// @f4 0x141382be0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382bf0 {
// GameScript::TrackedStatsEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_TrackedStatsEventHandler {
public:
    virtual ~GameScript_TrackedStatsEventHandler();
};

extern GameScript_TrackedStatsEventHandler* g_145add3c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>
struct GameScript_TrackedStatsEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TrackedStatsEventHandlerSDMBase::KillSDM()
{
    if (g_145add3c8) {
        g_145add3c8->~GameScript_TrackedStatsEventHandler();
        g_145add3c8 = nullptr;
    }
}
}   // namespace f4m_141382bf0

// @f4 0x141382c10
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382c20 {
// GameScript::WaitEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_WaitEventHandler {
public:
    virtual ~GameScript_WaitEventHandler();
};

extern GameScript_WaitEventHandler* g_145add3d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>>>
struct GameScript_WaitEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_WaitEventHandlerSDMBase::KillSDM()
{
    if (g_145add3d0) {
        g_145add3d0->~GameScript_WaitEventHandler();
        g_145add3d0 = nullptr;
    }
}
}   // namespace f4m_141382c20

// @f4 0x141382c40
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141382c50 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkGameScript_StatsEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkGameScript_StatsEvent*));
}
}   // namespace f4m_141382c50

// @f4 0x141382c70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:148
namespace f4m_141382c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_13()
{
}
}   // namespace f4m_141382c80

// @f4 0x141382c80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:148
namespace f4m_141382c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_14()
{
}
}   // namespace f4m_141382c90

// @f4 0x141382c90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:148
namespace f4m_141382ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_15()
{
}
}   // namespace f4m_141382ca0

// @f4 0x141382ca0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:148
namespace f4m_141382cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_16()
{
}
}   // namespace f4m_141382cb0

// @f4 0x141382cb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:148
namespace f4m_141382cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_17()
{
}
}   // namespace f4m_141382cc0

// @f4 0x141382cc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:148
namespace f4m_141382cd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_18()
{
}
}   // namespace f4m_141382cd0

// @f4 0x141382cd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:148
namespace f4m_141382ce0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_141382ce0

// @f4 0x141382ce0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:148
namespace f4m_141382cf0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_12()
{
}
}   // namespace f4m_141382cf0

// @f4 0x141382cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:148
namespace f4m_141382d00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_19()
{
}
}   // namespace f4m_141382d00

// @f4 0x141382d00
// BSTEventSource<GameScript::StatsEvent>::Notify   bstevent.h:207
namespace f4m_141382d10 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141382d10Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141382d10Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141382d10;
class Unknown141382d10;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141382d10 {
public:
    virtual ~UnknownSink141382d10();
    virtual int ProcessEvent(const UnknownEvent141382d10* event, Unknown141382d10* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141382d10 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141382d10*> sinks;
    BSTArray<UnknownSink141382d10*> pendingRegisters;
    BSTArray<UnknownSink141382d10*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141382d10* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141382d10::BSTEventSource_Notify(const UnknownEvent141382d10* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141382d10

// @f4 0x141383030
// BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Pop   bstmessagequeue.h:119
namespace f4m_141383040 {
struct LockedCaller_141383040;
typedef bool (*Fn_141383040)(LockedCaller_141383040* self, void* arg);
struct LockedCaller_141383040 { Fn_141383040* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller_141383040::CallLocked(void* arg) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, arg); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace f4m_141383040

// @f4 0x141383080
// BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Push   bstmessagequeue.h:97
namespace f4m_141383090 {
// BSTCommonMessageQueue<T>::Push(const T&): locks, forwards to the virtual
// PushInternal (slot 5) and unlocks.
class Queue_141383090
{
public:
	virtual void v00();
	virtual bool Push(const void* item);
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual bool PushInternal(const void* item);
	bool BSTCommonMessageQueue_Push(const void* item);

	long lock;		// 0x08
};

bool Queue_141383090::BSTCommonMessageQueue_Push(const void* item)
{
	bool acquired;
	do {
		acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
	} while (!acquired);
	_mm_mfence();
	bool result = PushInternal(item);
	_mm_mfence();
	_InterlockedCompareExchange(&lock, 0, 1);
	return result;
}
}   // namespace f4m_141383090

// @f4 0x1413831e0
// BSTSingletonImplicit<`anonymous namespace'::ScriptFoundCallback>::QInstance   bstsingleton.h:412
namespace f4m_1413831f0 {
extern const unsigned int DAT_1436f1284;
extern long DAT_145add360;
extern unsigned int DAT_145add3b0;
extern const void* DAT_142d92988;
void QInstance_10_destroy_instance();

class ScriptMap
{
public:
    ScriptMap()
        : m_size(0), m_freeCount(0), m_growThreshold(0), m_chainEnd(&DAT_1436f1284), m_table(0)
    {
    }

    ~ScriptMap();

    void* m_pAllocator;             // 0x00
    unsigned int m_pad08;           // 0x08
    unsigned int m_size;            // 0x0C
    unsigned int m_freeCount;       // 0x10
    unsigned int m_growThreshold;   // 0x14
    const void* m_chainEnd;         // 0x18
    void* m_pad20;                  // 0x20
    void* m_table;                  // 0x28
};

namespace
{
    struct CallbackLock : BSSpinLock
    {
        CallbackLock()
        {
            owningThread = 0;
            lockCount = 0;
        }
    };

    class ScriptFoundCallback
    {
    public:
        ScriptFoundCallback()
            : m_vftable(&DAT_142d92988), m_lock(CallbackLock())
        {
        }

    private:
        const void* m_vftable;      // 0x00
        CallbackLock m_lock;        // 0x08
        ScriptMap m_scripts;        // 0x10
    };
}

extern ScriptFoundCallback DAT_145add370;

// src: PC_PDB_2019 0x1413831f0
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = DAT_145add360;

        long state = initBarrier;
        if (state != 2)
        {
            state = _InterlockedCompareExchange(&initBarrier, 1, 0);
            if (state == 1)
            {
                unsigned int spin = 0;
                for (;;)
                {
                    if (spin < 10000)
                    {
                        ++spin;
                        Sleep(0);
                    }
                    else
                        Sleep(1);
                    const long newState = initBarrier;
                    state = newState;
                    if (newState != 1)
                        break;
                }
            }
        }

        if ((DAT_145add3b0 & 1) == 0)
        {
            DAT_145add3b0 |= 1;
            new (&DAT_145add370) T();
            atexit(QInstance_10_destroy_instance);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return DAT_145add370;
    }
};

template class BSTSingletonImplicit<ScriptFoundCallback>;
}   // namespace f4m_1413831f0

// @f4 0x1413836b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:916
namespace f4m_1413836c0 {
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
}   // namespace f4m_1413836c0

// @f4 0x1413837e0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::ErrorLogger *,BSTDefaultScatterTable<BSFixedString,BSScript::ErrorLogger *> > >::Remove   bsthashmap.h:238
namespace f4m_1413837f0 {
struct UnkTable_1413837f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1413837f0
{
    uint64_t unk00;
    UnkTable_1413837f0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1413837f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1413837f0* owner, uint64_t* key)
{
    UnkTable_1413837f0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1413837f0

// @f4 0x141383830
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:691
namespace f4m_141383840 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_141383840

// @f4 0x141383850
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141383860 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141383860

// @f4 0x1413838b0
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1413838c0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1413838c0

// @f4 0x141383930
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141383940 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_141383940 {
    uint8_t items[0x1010];
    Page_141383940* next;
};

struct ChunkQueue_141383940 {
    uint64_t unk00;
    Page_141383940* head;
    Page_141383940** tailNext;
    Page_141383940* tail;
    Page_141383940* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141383940(ChunkQueue_141383940* queue, bool freePages) {
    Page_141383940* cur = queue->head;
    Page_141383940* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_141383940

// @f4 0x1413839b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1159
namespace f4m_1413839c0 {
struct HashMap_1413839c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1413839c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_1413839c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1413839c0

// @f4 0x141383a00
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141383a10 {
// A block of 32 eight-byte slots followed by the link to the next block.
struct SlotBlock
{
    uint64_t slots[32];
    SlotBlock* next;  // 0x100
};

// Grows in fixed blocks; freed blocks are kept on a list for reuse.
struct SlotAllocator
{
    uint8_t unk00[0x10];
    SlotBlock** tailLink;    // 0x10
    SlotBlock* current;      // 0x18
    SlotBlock* freeBlocks;   // 0x20
    uint64_t* cursor;        // 0x28
    SlotBlock* firstBlock;   // 0x30
    uint32_t count;          // 0x38

    uint64_t* BSTObjectArena_Reserve();
};

SlotBlock* BSTObjectArenaScrapAlloc_Allocate(SlotAllocator* allocator, size_t size);

// Hands out the next slot, starting a new (reused or freshly allocated) block when the current one is full.
uint64_t* SlotAllocator::BSTObjectArena_Reserve()
{
    if (!current || cursor == current->slots + 32)
    {
        SlotBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(SlotBlock));
        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!firstBlock)
            firstBlock = block;
    }
    uint64_t* slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141383a10

// @f4 0x141383aa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:370
namespace f4m_141383ab0 {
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
}   // namespace f4m_141383ab0

// @f4 0x141383bf0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ErrorLogger *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1077
namespace f4m_141383c00 {
struct HashMap_141383c00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141383c00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141383c00* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141383c00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141383c00

// @f4 0x141383cb0
// `anonymous namespace'::BaseCallbackAdapter::StartMultiDispatch   bgsgamevm.cpp:246
namespace f4m_141383cc0 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};


void BaseCallbackAdapter_StartMultiDispatch(int64_t argument1)
{
  uint32_t *value1;

  value1 = (uint32_t *)(argument1 + 0x10);
  SpinLockGuard guard((BSSpinLock *)(value1));
  *(int *)(argument1 + 0x18) = *(int *)(argument1 + 0x18) + 1;

  return;
}
}   // namespace f4m_141383cc0

// @f4 0x141383e00
// `anonymous namespace'::ScriptFoundCallback::SwapScriptSet   bgsgamevm.cpp:200
namespace f4m_141383e10 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141383e10
{
    explicit BSAutoLock_141383e10(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141383e10() throw()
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

struct Data_141383e10
{
    uint32_t pad00;
    uint32_t a;                 // 0x04
    uint32_t b;                 // 0x08
    uint32_t c;                 // 0x0c
    uint64_t d;                 // 0x10
    uint64_t pad18;
    uint64_t e;                 // 0x20
};

struct Other_141383e10
{
    uint64_t pad00;
    Data_141383e10 data;        // 0x08
};

template <class T>
static inline void Swap_141383e10(T& x, T& y)
{
    T tmp = y;
    y = x;
    x = tmp;
}

struct Owner_141383e10
{
    uint64_t pad00;
    BSSpinLock lock;            // 0x08
    char pad10[0x18 - 0x10];
    Data_141383e10 data;        // 0x18

    void ScriptFoundCallback_SwapScriptSet(Other_141383e10* other);
};

void Owner_141383e10::ScriptFoundCallback_SwapScriptSet(Other_141383e10* other)
{
    BSAutoLock_141383e10 guard(&lock);
    Data_141383e10* o = other ? &other->data : 0;
    Swap_141383e10(data.a, o->a);
    Swap_141383e10(data.b, o->b);
    Swap_141383e10(data.c, o->c);
    Swap_141383e10(data.d, o->d);
    Swap_141383e10(data.e, o->e);
}
}   // namespace f4m_141383e10

// @f4 0x141383ee0
// BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::TryPop   bstmessagequeue.h:160
namespace f4m_141383ef0 {
namespace GameScript {
class DelayFunctor;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    uint32_t uiLock;
};

// src: PC_PDB_2019 0x141383ef0
template <class T>
bool BSTCommonMessageQueue<T>::TryPop(T& aMessage)
{
    bool result = false;
    bool acquired = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();
        result = DoTryPop(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}

template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >::TryPop(
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& aMessage);
}   // namespace f4m_141383ef0

// @f4 0x141383f40
// BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::TryPush   bstmessagequeue.h:142
namespace f4m_141383f50 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
};

namespace GameScript {
class DelayFunctor;
}

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPush(const T& aMessage);

protected:
    virtual bool PushImpl(const T& aMessage);

private:
    bool TryLock() {
        const bool acquired = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) == 0;
        if (acquired) {
            _mm_mfence();
        }
        return acquired;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 0, 1);
    }

    unsigned int uiLock;
};

typedef BSTSmartPointer<GameScript::DelayFunctor> DelayFunctorPtr;

// src: PC_PDB_2019 0x141383f50
template <>
bool BSTCommonMessageQueue<DelayFunctorPtr>::TryPush(const DelayFunctorPtr& aMessage) {
    bool pushed = false;
    if (TryLock()) {
        pushed = PushImpl(aMessage);
        Unlock();
    }
    return pushed;
}
}   // namespace f4m_141383f50

// @f4 0x141383fb0
// GameScript::ObjectBindPolicy::WriteExtraInfo   bgsgamescriptobjectbindpolicy.h:98
namespace f4m_141383fc0 {
// Does nothing (an empty override or callback).
void GameScript_ObjectBindPolicy_WriteExtraInfo()
{
}
}   // namespace f4m_141383fc0

// @f4 0x141383fc0
// std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141383fd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d934b8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6d02d13e57cb3dd99fefd56472403b09>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_6d02d13e_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d934b8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141383fd0

// @f4 0x141384040
// std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_141384050 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d934f8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_f3f42e8e_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d934f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141384050

// @f4 0x1413840d0
// std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>,std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::Str   memory:1442
namespace f4m_1413840e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSTObjectArena_dtor_2(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_Delete(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_dtor_2(arg1);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_1413840e0

// @f4 0x141384140
// std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141384150 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6d02d13e...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda6d02d13eFuncImpl
{
    virtual Lambda6d02d13eFuncImpl* _Copy(void* where) = 0;
    virtual Lambda6d02d13eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6d02d13eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6d02d13eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141384150

// @f4 0x1413841a0
// std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_1413841b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f3f42e8e...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaf3f42e8eFuncImpl
{
    virtual Lambdaf3f42e8eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf3f42e8eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf3f42e8eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaf3f42e8eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413841b0

// @f4 0x141384200
// std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141384210 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_070e0ad7_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_070e0ad7_op_call(&apArg1->m8);
}
}   // namespace f4m_141384210

// @f4 0x141384210
// std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_141384220 {
char* BSTObjectArena_Reserve(char*);
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t std_Func_impl_Do_call_2(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* result3 = BSTObjectArena_Reserve(value1);
    if (result3 != 0) {
        *reinterpret_cast<char**>(result3) = value2;
        if (value2 != 0) {
            BSScript_Object_IncRef(value2);
        }
    }
    return 1;
}
}   // namespace f4m_141384220

// @f4 0x1413842a0
// std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413842b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413842b0

// @f4 0x1413842b0
// std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_1413842c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413842c0

// @f4 0x1413842c0
// std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413842d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d934b8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6d02d13e57cb3dd99fefd56472403b09>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_6d02d13e_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d934b8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413842d0

// @f4 0x141384340
// std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_141384350 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d934f8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_f3f42e8e_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d934f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141384350

// @f4 0x1413843c0
// std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413843d0 {
// src: reasoned name

extern unsigned char DAT_1438151b0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438151b0;
}
}   // namespace f4m_1413843d0

// @f4 0x1413843d0
// std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_   functional:239
namespace f4m_1413843e0 {
// src: reasoned name

extern unsigned char DAT_1438151f0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438151f0;
}
}   // namespace f4m_1413843e0

// @f4 0x1413843e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1413843f0 {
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
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413843f0

// @f4 0x141384430
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_141384440 {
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
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141384440

// @f4 0x1413844a0
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1413844b0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1413844b0

// @f4 0x141384510
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_070e0ad789e821c749ce9775d354103d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141384520 {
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
}   // namespace f4m_141384520

// @f4 0x141384560
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>,0>,BSTThreadScrapSTLAllocator<void>,enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_141384570 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141384570

// @f4 0x141384690
// std::unique_ptr<`anonymous namespace'::BaseCallbackAdapter,std::default_delete<`anonymous namespace'::BaseCallbackAdapter> >::reset   memory:1432
namespace f4m_1413846a0 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_1413846a0

// @f4 0x142ad5330
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ad5340 {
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
}   // namespace f4m_142ad5340

// @f4 0x142ad5360
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ad5370 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ad5370

// @f4 0x142ad5370
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142ad5380 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad5380()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ad5380

// @f4 0x142ad53c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad53d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad53d0

// @f4 0x142ad53d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ad53e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad53e0

// @f4 0x142ad53e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad53f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ad53f0

// @f4 0x142ad53f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ad5400 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ad5400

// @f4 0x142ad5400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad5410 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ad5410

// @f4 0x142ad5410
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad5420 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad5420

// @f4 0x142ad5430
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad5440 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad5440

// @f4 0x142ad5450
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad5460 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad5460

// @f4 0x142ad5460
// `anonymous namespace'::`dynamic initializer for 'ScriptExtIDC''   bgsgamevm.cpp:166
namespace f4m_142ad5470 {
extern unsigned char ScriptExtIDC_f[];
void BSResource_ID_ctor(void*, const char*);

void init_ScriptExtIDC()
{
    BSResource_ID_ctor(ScriptExtIDC_f, ".pex");
}
}   // namespace f4m_142ad5470

// @f4 0x142ad55a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad55b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad55b0

// @f4 0x142ad55c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad55d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad55d0

// @f4 0x142ad55e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad55f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad55f0

// @f4 0x142ad5600
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad5610 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad5610

// @f4 0x142ad58f0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad5900 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad5900

// @f4 0x142ad5920
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad5930 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad5930

// @f4 0x142ad5950
// `anonymous namespace'::`dynamic initializer for 'sQuestScriptC''   bgsgamevm.cpp:107
namespace f4m_142ad5960 {
class BSFixedString;
extern BSFixedString sQuestScriptC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sQuestScriptC();
int atexit_f(void (*cleanup)());

void init_sQuestScriptC()
{
    BSFixedString_ctor_2(&sQuestScriptC_f, "Quest");
    atexit_f(destroy_sQuestScriptC);
}
}   // namespace f4m_142ad5960

// @f4 0x142ad5980
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad5990 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad5990

// @f4 0x142ad59b0
// `anonymous namespace'::`dynamic initializer for 'sSetStageFuncC''   bgsgamevm.cpp:108
namespace f4m_142ad59c0 {
class BSFixedString;
extern BSFixedString sSetStageFuncC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sSetStageFuncC();
int atexit_f(void (*cleanup)());

void init_sSetStageFuncC()
{
    BSFixedString_ctor_2(&sSetStageFuncC_f, "SetCurrentStageID");
    atexit_f(destroy_sSetStageFuncC);
}
}   // namespace f4m_142ad59c0

// @f4 0x142ad59e0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad59f0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad59f0

// @f4 0x142ad5a10
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad5a20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad5a20

// @f4 0x142ad5a40
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad5a50 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad5a50

// @f4 0x142ad5a70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad5a80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145add354;
extern float DAT_145add358;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145add354 = fBS2HkScaleSC_f;
	DAT_145add358 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad5a80

// @f4 0x142ad5aa0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad5ab0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145add344;
extern float DAT_145add348;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145add344 = fHk2BSScaleSC;
	DAT_145add348 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad5ab0

// @f4 0x142bf7eb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf7ec0 {
// An entry of the slot array released by this routine.  src: reasoned name from the
// layout decoded at the call site (16-byte stride, leading object pointer).
struct LockSlot {
    struct Lockable* object;   // +0
    uint64_t reserved;         // +8
};

// An object whose reference/lock count is released.  src: reasoned name; the second
// virtual slot is invoked when the decremented count reaches a 0x400 boundary.
struct Lockable {
    virtual void notifyA() = 0;                  // vtable slot 0
    virtual void notifyB() = 0;                  // vtable slot 1
    volatile long lockCount;                     // +8
};

// One-past-the-end marker of the slot array walked backwards by the cleanup loop.
extern LockSlot DAT_1458cd038;

// src: reasoned name - releases the lock count held on every populated slot.
void ReleaseAllSlotLocks()
{
    int i = 0x1fffff;
    LockSlot* slot = &DAT_1458cd038;
    for (; i >= 0; --i) {
        LockSlot* cur = --slot;
        Lockable* obj = cur->object;
        if (obj) {
            if ((_InterlockedDecrement(&obj->lockCount) & 0x3ff) == 0)
                obj->notifyB();
        }
    }
}
}   // namespace f4m_142bf7ec0

// @f4 0x142bf7f10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf7f20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf7f20

// @f4 0x142bf7f20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bf7f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf7f30

// @f4 0x142bf7f30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf7f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf7f40

// @f4 0x142bf7f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bf7f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf7f50

// @f4 0x142bf7f50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf7f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf7f60

// @f4 0x142bf81e0
// `BSTSingletonImplicit<`anonymous namespace'::ScriptFoundCallback>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bf81f0 {
extern "C" void* DAT_142d92988;
extern "C" void* DAT_142d92248;
extern "C" void* DAT_145add370;
extern "C" void* DAT_145add388;
extern "C" void BSTScatterTableBase_dtor_5(void* self);

extern "C" void QInstance_10_destroy_instance()
{
    DAT_145add370 = &DAT_142d92988;
    BSTScatterTableBase_dtor_5(&DAT_145add388);
    DAT_145add370 = &DAT_142d92248;
}
}   // namespace f4m_142bf81f0

// @f4 0x142bf8220
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf8230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf8230

// @f4 0x142bf8230
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf8240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf8240

// @f4 0x142bf8240
// `anonymous namespace'::`dynamic atexit destructor for 'sQuestScriptC''
namespace f4m_142bf8250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sQuestScriptC_f;
void BSFixedString_dtor(void *object);

void destroy_sQuestScriptC() { BSFixedString_dtor(&sQuestScriptC_f); }
}   // namespace f4m_142bf8250

// @f4 0x142bf8250
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf8260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf8260

// @f4 0x142bf8260
// `anonymous namespace'::`dynamic atexit destructor for 'sSetStageFuncC''
namespace f4m_142bf8270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSetStageFuncC_f;
void BSFixedString_dtor(void *object);

void destroy_sSetStageFuncC() { BSFixedString_dtor(&sSetStageFuncC_f); }
}   // namespace f4m_142bf8270

// @f4 0x142bf8270
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf8280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf8280

// @f4 0x142bf8280
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf8290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf8290

// @f4 0x142bf8290
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf82a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf82a0
