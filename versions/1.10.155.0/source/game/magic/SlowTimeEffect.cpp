#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <atomic>

// @f4 0x140c82f60
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140c82f70 {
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
}   // namespace f4m_140c82f70

// @f4 0x140c82f80
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140c82f90 {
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
}   // namespace f4m_140c82f90

// @f4 0x140c82fc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140c82fd0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c82fd0

// @f4 0x140c82fd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c82fe0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c82fe0

// @f4 0x140c83020
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c83030 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c83030 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c83030 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c83030* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c83030* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c83030** item)
{
    EntryManager140c83030* manager = DAT_1458cd0a0;
    Entry140c83030* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c83030

// @f4 0x140c83070
// SlowTimeEffect::SlowTimeEffect   slowtimeeffect.cpp:79
namespace f4m_140c83080 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned int mb0; // +0xb0
    uint8_t mb4;
    uint8_t mb4_hi; // +0xb4
    uint8_t padb6[0x2];
    int mb8; // +0xb8
    unsigned char mbc; // +0xbc
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern Object3* DAT_1458d0898;
extern unsigned char DAT_142d32258[];
extern unsigned char DAT_142d32338[];
void BSTEventSource_RegisterSink(void*, Object2*);
void ScriptEffect_ctor(void*);

void* SlowTimeEffect_ctor(Object* apArg1)
{
    ScriptEffect_ctor(apArg1);
    apArg1->m0 = DAT_142d32258;
    Object2* sub = (Object2*)&apArg1->ma8;
    sub->m0 = DAT_142d32338;
    apArg1->mb0 = 0xffffffff;
    apArg1->mb4 = 0x0; apArg1->mb4_hi = 0x0;
    apArg1->mb8 = 0;
    apArg1->mbc = 0;
    BSTEventSource_RegisterSink(&DAT_1458d0898->m18, sub);
    return apArg1;
}
}   // namespace f4m_140c83080

// @f4 0x140c830e0
// SlowTimeEffect::~SlowTimeEffect   slowtimeeffect.cpp:85
namespace f4m_140c830f0 {
extern "C" void* DAT_142d32258;
extern "C" void* DAT_142d32338;
extern "C" void* DAT_142cb9d28;
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1458e2a30;
extern "C" float DAT_142c48d60;
extern "C" void BSTEventSource_UnregisterSink(void* self, void* sink);
extern "C" void VATS_SetMagicTimeSlowdown(void* self, float a, float b);
extern "C" void ScriptEffect_dtor(void* self);

struct SlowTimeEffect_140c830f0 {
    void* vtable;
    uint8_t unk08[0xa0];
    void* vtableA8;
};

extern "C" void SlowTimeEffect_dtor(SlowTimeEffect_140c830f0* self)
{
    self->vtable = &DAT_142d32258;
    self->vtableA8 = &DAT_142d32338;
    BSTEventSource_UnregisterSink(static_cast<uint8_t*>(DAT_1458d0898) + 0x18, &self->vtableA8);
    VATS_SetMagicTimeSlowdown(DAT_1458e2a30, 0.0f, DAT_142c48d60);
    self->vtableA8 = &DAT_142cb9d28;
    ScriptEffect_dtor(self);
}
}   // namespace f4m_140c830f0

// @f4 0x140c83160
// SlowTimeEffect::EvaluateConditions   slowtimeeffect.cpp:169
namespace f4m_140c83170 {
// Base-class handler forwarded to when this override is inactive.
void ActiveEffect_EvaluateConditions(void* self);

// State used by this override: an activity byte and a cached value.
struct SlowTimeEffectData {
    unsigned char pad00[0x88];
    unsigned int value;
    unsigned char pad8C[0x30];
    unsigned char active;
};

void SlowTimeEffect_EvaluateConditions(SlowTimeEffectData* self) {
    if (self->active) {
        self->value = 0;
        return;
    }
    ActiveEffect_EvaluateConditions(self);
}
}   // namespace f4m_140c83170

// @f4 0x140c83180
// SlowTimeEffect::Update   slowtimeeffect.cpp:144
namespace f4m_140c83190 {
extern float BSTimer_fGlobalTimeMultiplier;  // the global time multiplier the slowdown divides by

// src: RTTI (.?AVSlowTimeEffect@@, an ActiveEffect); fields from this function
struct SlowTimeEffectView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    float elapsedSeconds;     // 78
    uint32_t unk7C;
    void* unk80;
    uint32_t unk88;           // 88
    uint8_t unk8C[0xb8 - 0x8c];
    volatile long pendingState;  // B8 1 or 2, taken (and reset to 0) by the update
};

bool ActiveEffect_IsExpired(SlowTimeEffectView* effect);                       // whether the effect's time is not scaled
void ActiveEffect_EvaluateActiveStatus(SlowTimeEffectView* effect, float value, bool flag);  // ActiveEffect slot taken when the state was 2
void ScriptEffect_Update(SlowTimeEffectView* effect, float elapsed);       // the base effect's update

// src: modding community (ActiveEffect::Update, slot 5, overridden by SlowTimeEffect) and RTTI. Counts the effect's
// elapsed time in real seconds while the world is slowed, handles a pending state change, then runs the base update.
void Update(SlowTimeEffectView* effect, float elapsed)
{
    if (!ActiveEffect_IsExpired(effect) && BSTimer_fGlobalTimeMultiplier > 0.0f) {
        effect->elapsedSeconds = effect->elapsedSeconds - elapsed + elapsed / BSTimer_fGlobalTimeMultiplier;
    }
    if (_InterlockedCompareExchange(&effect->pendingState, 0, 1) == 1) {
        effect->unk88 = 0;
    } else if (_InterlockedCompareExchange(&effect->pendingState, 0, 2) == 2) {
        ActiveEffect_EvaluateActiveStatus(effect, 0.0f, true);
    }
    ScriptEffect_Update(effect, elapsed);
}
}   // namespace f4m_140c83190

// @f4 0x140c83330
// SlowTimeEffect::ProcessEvent   slowtimeeffect.cpp:182
namespace f4m_140c83340 {
struct Event_140c83340
{
    void* source; // 0x00
    bool  flag;   // 0x08
};

struct Object_140c83340;
void** InterfaceStrings_QVATSMenu(Object_140c83340* object, const Event_140c83340* event);

struct Object_140c83340
{
    int SlowTimeEffect_ProcessEvent(const Event_140c83340* event);

    uint8_t       unk00[0x10];
    volatile long state; // 0x10
    bool          flag;  // 0x14
};

int Object_140c83340::SlowTimeEffect_ProcessEvent(const Event_140c83340* event)
{
    if (event->source == *InterfaceStrings_QVATSMenu(this, event))
    {
        bool f = event->flag;
        flag = f;
        _InterlockedExchange(&state, f ? 1 : 2);
    }
    return 0;
}
}   // namespace f4m_140c83340

// @f4 0x140c83380
// SlowTimeEffect::SaveGame   slowtimeeffect.cpp:195
namespace f4m_140c83390 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const long* source, unsigned int size, unsigned int elementCount = 1)
    {
        if (size != sizeof(*source)) {
            SaveDataEndian(source, size, sizeof(*source), elementCount);
            return;
        }
        const long value = *source;
        const uint32_t end = position + sizeof(value);
        if (end > capacity) {
            ExpandBuffer(end);
        }
        memcpy(buffer + position, &value, sizeof(value));
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize,
                        unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class ActiveEffect {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    uint8_t effectData[0x98 - sizeof(void*)];
};

class ScriptEffect : public ActiveEffect {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    uint8_t scriptData[0x10];
};

struct MenuOpenCloseEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

class SlowTimeEffect : public ScriptEffect, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    BSSoundHandle activeSound;
    long pendingMenuChange;
    bool vatsMenuOpen;
};

// src: PC_PDB_2019 0x140c83390
void SlowTimeEffect::SaveGame(BGSSaveFormBuffer* buffer) const
{
    ScriptEffect::SaveGame(buffer);
    const long change = pendingMenuChange;
    buffer->SaveData(&change, sizeof(change));
}
}   // namespace f4m_140c83390

// @f4 0x140c833e0
// SlowTimeEffect::LoadGame   slowtimeeffect.cpp:205
namespace f4m_140c833f0 {
extern "C" void ScriptEffect_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);

struct Cls_140c833f0 {
    uint8_t unk00[0xb8];
    uint32_t field0b8;
};

extern "C" void SlowTimeEffect_LoadGame(Cls_140c833f0* self, void* obj)
{
    ScriptEffect_LoadGame(self);
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = reinterpret_cast<Fn>(vtbl[1])(obj);
    if (result >= 0xc) {
        uint32_t out = 0;
        BGSLoadGameBuffer_LoadDataEndian(obj, &out, 4, 4);
        self->field0b8 = out;
    }
}
}   // namespace f4m_140c833f0

// @f4 0x140c83440
// SlowTimeEffect::GetNoRecastString   slowtimeeffect.cpp:69
namespace f4m_140c83450 {
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* DAT_14372da90;

void* SlowTimeEffect_GetNoRecastString()
{
    return DAT_14372da90;
}
}   // namespace f4m_140c83450

// @f4 0x140c83450
// SlowTimeEffect::Start   slowtimeeffect.cpp:96
namespace f4m_140c83460 {
extern "C" float DAT_143726978;
extern "C" void* DAT_1458e2a30;
extern "C" const char DAT_142d32348[];

struct RefCountedHandle_140c83460
{
    virtual void unk00(int flags) = 0;
    long refCount;                          
};

struct EffectData_140c83460
{
    uint64_t unk00;                         
    RefCountedHandle_140c83460* handle;     
};

struct ShoutState_140c83460
{
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
    uint64_t unk40;                         
    void* source;                           
    uint64_t unk50;                         
    void* target;                           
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
    uint8_t effect[0x40];                   
};

void BGSObjectInstance_ctor(EffectData_140c83460* data, void* source, int zero);
void* MagicTarget_GetTargetAsActor(void* target);
void BGSEntryPoint_HandleEntryPoint(int id, void* ptr, EffectData_140c83460* data, float* scale);
float ActiveEffect_GetMagnitude(ShoutState_140c83460* state);
void VATS_SetMagicTimeSlowdown(void* global, float first, float second);
void* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandleByName(void* source, void* effect, const char* name, float value, uint32_t flags, void* unused);
void BSSoundHandle_Play(void* effect);
void ScriptEffect_Start(ShoutState_140c83460* state);

void SlowTimeEffect_Start(ShoutState_140c83460* state)
{
    float scale = DAT_143726978;
    EffectData_140c83460 data;

    BGSObjectInstance_ctor(&data, state->source, 0);

    void* ptr = MagicTarget_GetTargetAsActor(state->target);
    BGSEntryPoint_HandleEntryPoint(0x46, ptr, &data, &scale);

    void* global = DAT_1458e2a30;
    float adjustment = ActiveEffect_GetMagnitude(state);
    VATS_SetMagicTimeSlowdown(global, adjustment, scale);

    void* result = BSAudioManager_QInstance();
    BSAudioManager_GetSoundHandleByName(result, state->effect, DAT_142d32348, 0.0f, 0x802, 0);

    BSSoundHandle_Play(state->effect);
    ScriptEffect_Start(state);

    RefCountedHandle_140c83460* handle = data.handle;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);
}
}   // namespace f4m_140c83460

// @f4 0x140c83530
// SlowTimeEffect::Finish   slowtimeeffect.cpp:114
namespace f4m_140c83540 {
extern const float DAT_142c48d60;

struct BSSoundHandle
{
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
    bool BSSoundHandle_Stop();
    bool BSSoundHandle_Release(bool value);
    bool BSSoundHandle_Play();
};

struct BSAudioManager
{
    bool BSAudioManager_GetSoundHandleByName(BSSoundHandle& handle, const char* editorID, float value, uint32_t flags, void* extra);
};

BSAudioManager* BSAudioManager_QInstance();

struct TimeMultiplier
{
    void VATS_SetMagicTimeSlowdown(float from, float to);
};

extern TimeMultiplier* DAT_1458e2a30;

// Slow-time magic effect.  src: RTTI
class SlowTimeEffect
{
public:
    uint8_t unk00[0xb0];
    BSSoundHandle loopSound;

    void ScriptEffect_Finish();
    void SlowTimeEffect_Finish();
};

void SlowTimeEffect::SlowTimeEffect_Finish()
{
    loopSound.BSSoundHandle_Stop();
    loopSound.BSSoundHandle_Release(true);
    DAT_1458e2a30->VATS_SetMagicTimeSlowdown(0.0f, DAT_142c48d60);
    BSSoundHandle sound;
    BSAudioManager_QInstance()->BSAudioManager_GetSoundHandleByName(sound, "MAGShoutSlowTimeOut", 0.0f, 0x12, 0);
    sound.BSSoundHandle_Play();
    ScriptEffect_Finish();
}
}   // namespace f4m_140c83540

// @f4 0x140c83640
// <lambda_144355c7830765becc1ee7a099acd25f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c83650 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_144355c7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c83650

// @f4 0x140c836c0
// <lambda_4e2609c4c79d0030ba83481465e14046>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c836d0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4e2609c4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c836d0

// @f4 0x140c83750
// <lambda_ec4fa2f95226c3cb11c65018758375d8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c83760 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ec4fa2f9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c83760

// @f4 0x140c83770
// <lambda_ec4fa2f95226c3cb11c65018758375d8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c83780 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_ec4fa2f9(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c83780

// @f4 0x140c837c0
// <lambda_8e8e7bec35496d07da317bc0dee1b2df>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c837d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c837d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c837d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c837d0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c837d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8e8e7bec_op_call(void* context, Entry140c837d0** item)
{
    EntryManager140c837d0* manager = DAT_1438ccfd0;
    Entry140c837d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c837d0

// @f4 0x140c83810
// <lambda_8e8e7bec35496d07da317bc0dee1b2df>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c83820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8e8e7bec(ManagedObject* const& object)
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
}   // namespace f4m_140c83820

// @f4 0x140c83880
// SlowTimeEffect::`scalar deleting destructor'
namespace f4m_140c83890 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SlowTimeEffect;

void SlowTimeEffect_dtor(SlowTimeEffect* object);  // SlowTimeEffect's destructor

// src: RTTI (slot 0 of SlowTimeEffect's vtable, .?AVSlowTimeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SlowTimeEffect* object, unsigned int flags)
{
    SlowTimeEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c83890

// @f4 0x140c83910
// `anonymous namespace'::TargetIsPlayer   slowtimeeffect.cpp:38
namespace f4m_140c83920 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 TESObjectREFR_pPlayerRefr;
unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);

unsigned char TargetIsPlayer_f(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(v0);
	if (r0)
	{
	unsigned __int64 r1 = MagicTarget_GetTargetAsActor(apThis->u0);
	unsigned __int64 v1 = r1;
	if (v1 == TESObjectREFR_pPlayerRefr)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c83920

// @f4 0x142a984c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a984d0 {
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
}   // namespace f4m_142a984d0

// @f4 0x142a984f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a98500 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a98500

// @f4 0x142a98500
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a98510 {
// A 3x3 rotation matrix stored as three 16-byte rows (the fourth float of each row is padding).
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Static initializer of an identity matrix: clears every entry, then sets the diagonal to one.
void init_Identity()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Render_Matrix3x4_Identity.entry[row][column] = 0.0f;
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142a98510

// @f4 0x142a98550
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a98560 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a98560

// @f4 0x142a98560
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a98570 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a98570

// @f4 0x142a98570
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a98580 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a98580

// @f4 0x142a98580
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a98590 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a98590

// @f4 0x142a985a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a985b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a985b0

// @f4 0x142a985c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a985d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a985d0

// @f4 0x142a985d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a985e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a985e0

// @f4 0x142a985f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a98600 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a98600

// @f4 0x142a98610
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a98620 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a98620

// @f4 0x142a98630
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a98640 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a98640

// @f4 0x142a98650
// `anonymous namespace'::`dynamic initializer for 'slowtimeRegistrar''   slowtimeeffect.cpp:55
namespace f4m_142a98660 {
extern unsigned char DAT_145a6adf0[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), void (*)(), void (*)());
void SlowTimeEffect_Instantiate();
void TimeNotAlreadySlowed();
void TargetIsPlayer_f();

void init_slowtimeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6adf0, 37, SlowTimeEffect_Instantiate, TimeNotAlreadySlowed, TargetIsPlayer_f);
}
}   // namespace f4m_142a98660

// @f4 0x142a98690
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a986a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6ae14;
extern float DAT_145a6ae18;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6ae14 = fBS2HkScaleSC_f;
	DAT_145a6ae18 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a986a0

// @f4 0x142a986c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a986d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6ae04;
extern float DAT_145a6ae08;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6ae04 = fHk2BSScaleSC;
	DAT_145a6ae08 = fHk2BSScaleSC;
}
}   // namespace f4m_142a986d0

// @f4 0x142bd5fe0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5ff0 {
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
void DestroyNiPtrArray_142bd5ff0() {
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
}   // namespace f4m_142bd5ff0

// @f4 0x142bd6040
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd6050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd6050

// @f4 0x142bd6050
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd6060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd6060

// @f4 0x142bd6060
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd6070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd6070
