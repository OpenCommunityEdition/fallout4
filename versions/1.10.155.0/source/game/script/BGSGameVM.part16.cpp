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

// @f4 0x1413822b0
// `anonymous namespace'::LatentCallback::HasCallback   bgsgamevm.cpp:397
namespace f4m_1413822c0 {
// Always true (a trivial override).
bool LatentCallback_HasCallback()
{
    return true;
}
}   // namespace f4m_1413822c0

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
