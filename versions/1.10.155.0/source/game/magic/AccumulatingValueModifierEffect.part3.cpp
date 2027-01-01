#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x140c4cfb0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140c4cfc0 {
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
}   // namespace f4m_140c4cfc0

// @f4 0x140c4cfd0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140c4cfe0 {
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
}   // namespace f4m_140c4cfe0

// @f4 0x140c4d010
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140c4d020 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c4d020

// @f4 0x140c4d020
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4d030 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4d030

// @f4 0x140c4d070
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4d080 {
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
}   // namespace f4m_140c4d080

// @f4 0x140c4d230
// AccumulatingValueModifierEffect::SaveGame   accumulatingvaluemodifiereffect.cpp:72
namespace f4m_140c4d240 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct AccumulatingEffectSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(AccumulatingEffectSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void AccumulatingEffectWrite(AccumulatingEffectSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVAccumulatingValueModifierEffect@@, a ValueModifierEffect); fields from this function
struct AccumulatingEffectSaveView {
    uint8_t unk00[0xa8];
    float unkA8;  // A8
    float unkAC;  // AC
    float unkB0;  // B0
};

void ActiveEffect_SaveGame(AccumulatingEffectSaveView* effect, AccumulatingEffectSaveBuffer* buffer);  // ActiveEffect's save

// src: RTTI (slot 11 of AccumulatingValueModifierEffect's vtable); the function's name is not known. Saves the base
// effect, then its three accumulator values.
void AccumulatingValueModifierEffect_SaveGame(AccumulatingEffectSaveView* effect, AccumulatingEffectSaveBuffer* buffer)
{
    ActiveEffect_SaveGame(effect, buffer);
    AccumulatingEffectWrite(buffer, effect->unkA8);
    AccumulatingEffectWrite(buffer, effect->unkAC);
    AccumulatingEffectWrite(buffer, effect->unkB0);
}
}   // namespace f4m_140c4d240

// @f4 0x140c4d2f0
// AccumulatingValueModifierEffect::LoadGame   accumulatingvaluemodifiereffect.cpp:83
namespace f4m_140c4d300 {
class AccumulatingSaveBuffer;
void BGSLoadGameBuffer_LoadDataEndian(AccumulatingSaveBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize);  // BGSSaveFormBuffer::WriteData-style write

// src: RTTI (.?AVAccumulatingValueModifierEffect@@, a ValueModifierEffect); fields from this function
struct AccumulatingValueModifierEffectView {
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
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    float unkA8;  // A8
    float unkAC;  // AC
    float unkB0;  // B0
};

void ActiveEffect_LoadGame(AccumulatingValueModifierEffectView* effect, AccumulatingSaveBuffer* buffer);  // the base effect's save

// src: RTTI (slot 12 of AccumulatingValueModifierEffect's vtable); the function's name is not known. Saves the base
// effect, then its three accumulator values.
void AccumulatingValueModifierEffect_LoadGame(AccumulatingValueModifierEffectView* effect, AccumulatingSaveBuffer* buffer)
{
    ActiveEffect_LoadGame(effect, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &effect->unkA8, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &effect->unkAC, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &effect->unkB0, 4, 4);
}
}   // namespace f4m_140c4d300

// @f4 0x140c4d360
// AccumulatingValueModifierEffect::BeginHold   accumulatingvaluemodifiereffect.cpp:294
namespace f4m_140c4d370 {
extern float DAT_14372e198;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AccumulatingValueModifierEffect_BeginHold(char* arg0)
{
    float value1 = DAT_14372e198;
    *reinterpret_cast<float*>((arg0 + 0xB0)) = value1;
}
}   // namespace f4m_140c4d370

// @f4 0x140c4d380
// AccumulatingValueModifierEffect::Start   accumulatingvaluemodifiereffect.cpp:136
namespace f4m_140c4d390 {
// src: PC_PDB_2019 0x140c4d390

class Actor {
public:
    char pad[0x300];
};

class ActorValue {
public:
    char pad[0x270];
    void* pValue;
};

template <typename T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class EffectSetting {
public:
    char pad[0xd0];
    int eType;
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    char pad[0x98];
    void* pActorValue;
    char pad2[0xac - 0xa0];
    float fMagnitude;
};

struct ActiveEffectList {
    ActiveEffect** data;
    char pad[0x10 - 0x8];
    uint32_t count;
    char pad2[0x18 - 0x14];
    volatile unsigned char lockCount;
    ActiveEffect** begin() const { ActiveEffect** p = 0; if (count) p = data; return p; }
    ActiveEffect** end() const { ActiveEffect** p = 0; if (count) p = data + count; return p; }
};

class MagicTarget {
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual ActiveEffectList* GetActiveEffects() = 0;
    Actor* GetTargetAsActor();
};

class ValueModifierEffect {
protected:
    virtual void Start();
    char pad0[0x50];
    MagicTarget* pTarget;
    char pad1[0x38];
    void* pActorValue;
};

extern "C" float DAT_142c4b1f0;
extern "C" void Actor_SetMaxWardPower(Actor* actor, float max);

class AccumulatingValueModifierEffect : public ValueModifierEffect {
public:
    void Start();
};

void AccumulatingValueModifierEffect::Start()
{
    ValueModifierEffect::Start();
    if (this->pTarget) {
        Actor* pActor = this->pTarget->GetTargetAsActor();
        if (pActor) {
            if (this->pActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pValue) {
                float fMax = DAT_142c4b1f0;
                ActiveEffectList* pList = this->pTarget->GetActiveEffects();
                if (pList) {
                    ++pList->lockCount;
                    uint32_t count = pList->count;
                    ActiveEffect** first = pList->begin();
                    ActiveEffect** last = pList->end();
                    if (first != last) {
                        for (; first != last; ++first) {
                            if (*first && (*first)->QEffectSetting()->eType == 0x20) {
                                ActiveEffect* pEffect = *first;
                                if (pEffect->pActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pValue) {
                                    float fLast = pEffect->fMagnitude;
                                    if (fLast > fMax) fMax = fLast;
                                }
                            }
                        }
                    }
                    --pList->lockCount;
                }
                Actor_SetMaxWardPower(pActor, fMax);
            }
        }
    }
}
}   // namespace f4m_140c4d390

// @f4 0x140c4d6c0
// AccumulatingValueModifierEffect::ShouldModifyOnStart   accumulatingvaluemodifiereffect.cpp:227
namespace f4m_140c4d6d0 {
// Modifies on start when the base test says so, unless bit 30 of the base effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the effect data after CommonLibF4 TESForms.h.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;
};

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting();   // the effect's base object

    unsigned char unknown008[0x8];
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool ValueModifierEffect_ShouldModifyOnStart();   // the value modifier's own test
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    bool AccumulatingValueModifierEffect_ShouldModifyOnStart();
};

bool AccumulatingValueModifierEffect::AccumulatingValueModifierEffect_ShouldModifyOnStart()
{
    return ValueModifierEffect::ValueModifierEffect_ShouldModifyOnStart() && !ActiveEffect_QEffectSetting()->data.IsFlagSet(30);
}
}   // namespace f4m_140c4d6d0

// @f4 0x140c4d700
// AccumulatingValueModifierEffect::ShouldModifyOnUpdate   accumulatingvaluemodifiereffect.cpp:234
namespace f4m_140c4d710 {
// Modifies on update when the base test says so, or when bit 30 of the base effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the effect data after CommonLibF4 TESForms.h.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;
};

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting();   // the effect's base object

    unsigned char unknown008[0x8];
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool ValueModifierEffect_ShouldModifyOnUpdate();   // the value modifier's own test
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    bool AccumulatingValueModifierEffect_ShouldModifyOnUpdate();
};

bool AccumulatingValueModifierEffect::AccumulatingValueModifierEffect_ShouldModifyOnUpdate()
{
    return ValueModifierEffect::ValueModifierEffect_ShouldModifyOnUpdate() || ActiveEffect_QEffectSetting()->data.IsFlagSet(30);
}
}   // namespace f4m_140c4d710

// @f4 0x140c4d740
// AccumulatingValueModifierEffect::ModifyOnUpdate   accumulatingvaluemodifiereffect.cpp:241
namespace f4m_140c4d750 {
class ActorValueInfo;
class PlayerCharacter;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
};

class Actor
{
public:
    uint8_t unk00[0x58];
    ActorValueOwner valueOwner;  // 58

    float Actor_GetMaxWardPower();
};

class MagicTarget
{
public:
    Actor* MagicTarget_GetTargetAsActor();
};

struct PlayerSingletonData
{
    uint8_t unk000[0x270];
    ActorValueInfo* trackedValue;  // 270
};

PlayerSingletonData* BSTSingletonImplicit_QInstance();

class AccumulatingValueModifierEffect
{
public:
    virtual ~AccumulatingValueModifierEffect();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void ModifyActorValue(Actor* actor, float value, ActorValueInfo* info);

    float ActiveEffect_GetMagnitude();
    void AccumulatingValueModifierEffect_ModifyOnUpdate(float delta);

    uint8_t unk08[0x50];
    MagicTarget* target;  // 58
    uint8_t unk60[0x38];
    ActorValueInfo* actorValue;  // 98
    uint8_t unkA0[0x8];
    float accumulated;   // A8
    float maximum;       // AC
    float delayTimer;    // B0
};

void AccumulatingValueModifierEffect::AccumulatingValueModifierEffect_ModifyOnUpdate(float delta)
{
    if (delayTimer > 0.0f) {
        delayTimer -= delta;
        return;
    }
    if (!target)
        return;
    Actor* actor = target->MagicTarget_GetTargetAsActor();
    if (!actor)
        return;
    float amount = ActiveEffect_GetMagnitude() * delta;
    float limit = maximum;
    if (actorValue == BSTSingletonImplicit_QInstance()->trackedValue && actor->Actor_GetMaxWardPower() > 0.0f)
        limit = actor->Actor_GetMaxWardPower();
    float current = actor->valueOwner.GetActorValue(*actorValue);
    if (current + amount > limit)
        amount = limit - current;
    ModifyActorValue(actor, amount, 0);
    accumulated += amount;
}
}   // namespace f4m_140c4d750

// @f4 0x140c4d860
// AccumulatingValueModifierEffect::ModifyOnFinish   accumulatingvaluemodifiereffect.cpp:281
namespace f4m_140c4d870 {
// Finishes modifying: the value at +0x80 takes the accumulated value at +0xA8, then the value modifier finishes with the effect's magnitude.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class Actor;

// src: RTTI (ActiveEffect); the fields are named by their offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    float ActiveEffect_GetMagnitude() const;   // the effect's magnitude

    unsigned char unknown008[0x78];
    float unknown080;   // 080
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void ValueModifierEffect_ModifyOnFinish(Actor* caster, Actor* target, float value);   // the value modifier's own finish
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    void AccumulatingValueModifierEffect_ModifyOnFinish(Actor* caster, Actor* target, float value);

    unsigned char unknown088[0x20];
    float unknown0A8;   // 0A8
};

void AccumulatingValueModifierEffect::AccumulatingValueModifierEffect_ModifyOnFinish(Actor* caster, Actor* target, float value)
{
    unknown080 = unknown0A8;
    ValueModifierEffect::ValueModifierEffect_ModifyOnFinish(caster, target, ActiveEffect_GetMagnitude());
}
}   // namespace f4m_140c4d870

// @f4 0x140c4d8c0
// <lambda_76b6a4f574688c4f11b0a4b482adedf6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4d8d0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_76b6a4f5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4d8d0

// @f4 0x140c4d940
// <lambda_e9d4872546525ce9a11daa22de86e6ce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4d950 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e9d48725_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4d950

// @f4 0x140c4d9c0
// <lambda_9c5f314c1d660fcbb5480061e80fafe1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4d9d0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9c5f314c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4d9d0

// @f4 0x140c4da50
// <lambda_f7e2834157fc5fc3e80e3c083d06543d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4da60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f7e28341_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c4da60

// @f4 0x140c4da70
// <lambda_f7e2834157fc5fc3e80e3c083d06543d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c4da80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_f7e28341(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c4da80

// @f4 0x140c4dac0
// <lambda_64ec4c278a3df3f84bc14527312ceb67>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4dad0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c4dad0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c4dad0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c4dad0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c4dad0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_64ec4c27_op_call(void* context, Entry140c4dad0** item)
{
    EntryManager140c4dad0* manager = DAT_1438ccfd0;
    Entry140c4dad0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c4dad0

// @f4 0x140c4db10
// <lambda_64ec4c278a3df3f84bc14527312ceb67>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c4db20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_64ec4c27(ManagedObject* const& object)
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
}   // namespace f4m_140c4db20

// @f4 0x140c4db70
// <lambda_8bec9e973af6e764a22aa30e7ecacd12>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4db80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c4db80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c4db80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c4db80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c4db80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8bec9e97_op_call(void* context, Entry140c4db80** item)
{
    EntryManager140c4db80* manager = DAT_1458cd0a0;
    Entry140c4db80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c4db80

// @f4 0x140c4dbc0
// <lambda_8bec9e973af6e764a22aa30e7ecacd12>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c4dbd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8bec9e97(ManagedObject* const& object)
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
}   // namespace f4m_140c4dbd0

// @f4 0x140c4dc50
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<FindMaxMagnitudeVisitor>   bstarray.h:676
namespace f4m_140c4dc60 {
// src: PC_PDB_2019 0x140c4dc60
// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<FindMaxMagnitudeVisitor> (Game/Magic/AccumulatingValueModifierEffect.cpp):
// finds the largest magnitude among the other accumulating effects on the same actor value.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class ActorValueInfo;

// src: PC_PDB_2019 (EffectSetting, only what this function uses)
class EffectSetting
{
public:
    char pad000[0xd0];
    unsigned int eArchetype;           // 0d0
};

// src: PC_PDB_2019 (ActiveEffect, only what this function uses)
class ActiveEffect
{
public:
    enum
    {
        kArchetypeAccumulateMagnitude = 0x20
    };

    EffectSetting* QEffectSetting() const;

    char pad000[0x98];
    ActorValueInfo* pModifiedAV;       // 098
    char pad0A0[0xc];
    float fMagnitude;                  // 0ac
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, only what this function uses)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (ActorValue singleton, only what this function uses)
class ActorValue
{
public:
    char pad000[0x270];
    ActorValueInfo* pTargetAV;         // 270
};

// src: PC_PDB_2019
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019
class FindMaxMagnitudeVisitor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& aEffect)
    {
        if (aEffect.get() && aEffect.get() != spIgnoreEffect.get()
            && aEffect->QEffectSetting()->eArchetype == ActiveEffect::kArchetypeAccumulateMagnitude) {
            ActiveEffect* pEffect = aEffect.get();
            if (pEffect->pModifiedAV == BSTSingletonImplicit<ActorValue>::QInstance().pTargetAV
                && pEffect->fMagnitude > fMaxMagnitude)
                fMaxMagnitude = pEffect->fMagnitude;
        }
        return BSContainer::kContinue;
    }

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spIgnoreEffect;  // 00
    float fMaxMagnitude;                                                              // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, only what this function uses)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data;
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data + this->size;
        return p;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor)
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            if (aFunctor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>,
    BSTArrayHeapAllocator>::ForEach<FindMaxMagnitudeVisitor>(FindMaxMagnitudeVisitor& aFunctor);
}   // namespace f4m_140c4dc60

// @f4 0x140c4dcf0
// ActiveEffectList::ForEach<FindMaxMagnitudeVisitor>   magictarget.h:62
namespace f4m_140c4dd00 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140c4dd00

// @f4 0x140c4dd10
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<FinishActiveEffectVisitor>   bstarray.h:676
namespace f4m_140c4dd20 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
namespace EffectArchetypes {enum ArchetypeID {};}
class EffectSetting {public:EffectArchetypes::ArchetypeID Archetype()const{return *reinterpret_cast<const EffectArchetypes::ArchetypeID*>(reinterpret_cast<const char*>(this)+208);}};
class ActiveEffect {public:EffectSetting* QEffectSetting()const;};
class ActorValueInfo;
class ValueModifierEffect:public ActiveEffect {
public:const ActorValueInfo* WhichActorValue()const{return *reinterpret_cast<const ActorValueInfo*const*>(reinterpret_cast<const char*>(this)+152);}
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(F&);
};
class FinishActiveEffectVisitor {
public:
 BSTSmartPointer<ActiveEffect> spEndingEffect;bool bFound;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry) {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(entry.get()&&spEndingEffect.get()&&entry.get()!=spEndingEffect.get()){
   EffectArchetypes::ArchetypeID currentArchetype=entry.get()->QEffectSetting()->Archetype();
   EffectArchetypes::ArchetypeID endingArchetype=spEndingEffect.get()->QEffectSetting()->Archetype();
   if(currentArchetype==endingArchetype){
    bFound=static_cast<ValueModifierEffect*>(spEndingEffect.get())->WhichActorValue()==static_cast<ValueModifierEffect*>(entry.get())->WhichActorValue();
    if(bFound)result=BSContainer::Stop;
   }
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140c4dd20
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<FinishActiveEffectVisitor>(FinishActiveEffectVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}

}   // namespace f4m_140c4dd20

// @f4 0x140c4ddf0
// ActiveEffectList::ForEach<FinishActiveEffectVisitor>   magictarget.h:62
namespace f4m_140c4de00 {
class TESObjectREFR;

void BSTArray_ForEach_2(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_2();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_2()
{
    unk18++;
    BSTArray_ForEach_2(this);
    unk18--;
}
}   // namespace f4m_140c4de00

// @f4 0x140c4de10
// MagicTarget::ForEachActiveEffect<FindMaxMagnitudeVisitor>   magictarget.h:258
namespace f4m_140c4de20 {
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
}   // namespace f4m_140c4de20

// @f4 0x140c4de50
// MagicTarget::ForEachActiveEffect<FinishActiveEffectVisitor>   magictarget.h:258
namespace f4m_140c4de60 {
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

void BSTArray_ForEach_2(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_2(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_2(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c4de60

// @f4 0x140c4df20
// FindMaxMagnitudeVisitor::operator()   accumulatingvaluemodifiereffect.cpp:109
namespace f4m_140c4df30 {
uint64_t ActiveEffect_QEffectSetting(uint64_t);
uint64_t BSTSingletonImplicit_QInstance();

uint32_t FindMaxMagnitudeVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value1 == value2)) {
            const uint64_t callResult1 = ActiveEffect_QEffectSetting(value1);
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(callResult1 + 0xd0);
            if (!(value4 != 0x20)) {
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
                const uint64_t callResult2 = BSTSingletonImplicit_QInstance();
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult2 + 0x270);
                const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5 + 0x98);
                if (!(value8 != value7)) {
                    const float value9 = *reinterpret_cast<const float*>(value5 + 0xac);
                    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
                    if (!(!(value9 > value10))) {
                        *reinterpret_cast<float*>(arg1 + 0x8) = value9;
                        return 1;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c4df30

// @f4 0x140c4dfa0
// FinishActiveEffectVisitor::operator()   accumulatingvaluemodifiereffect.cpp:166
namespace f4m_140c4dfb0 {
struct Info_140c4dfb0
{
    char pad00[0xd0];
    uint32_t kind;
};

struct Node_140c4dfb0
{
    char pad00[0x98];
    uint64_t value;
};

Info_140c4dfb0* ActiveEffect_QEffectSetting(Node_140c4dfb0* node);

struct Ref_140c4dfb0
{
    Node_140c4dfb0* node;
    uint8_t matched;

    int FinishActiveEffectVisitor_op_call(Ref_140c4dfb0* other);
};

int Ref_140c4dfb0::FinishActiveEffectVisitor_op_call(Ref_140c4dfb0* other)
{
    int result = 1;
    if (other->node && node && other->node != node)
    {
        uint32_t kind = ActiveEffect_QEffectSetting(other->node)->kind;
        if (kind == ActiveEffect_QEffectSetting(node)->kind)
        {
            bool same = node->value == other->node->value;
            matched = same;
            if (same)
                result = 0;
        }
    }
    return result;
}
}   // namespace f4m_140c4dfb0

// @f4 0x140c4e030
// AccumulatingValueModifierEffect::`scalar deleting destructor'
namespace f4m_140c4e040 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AccumulatingValueModifierEffect;

void ActiveEffect_dtor(AccumulatingValueModifierEffect* object);  // AccumulatingValueModifierEffect's destructor

// src: RTTI (slot 0 of AccumulatingValueModifierEffect's vtable, .?AVAccumulatingValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AccumulatingValueModifierEffect* object, unsigned int flags)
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
}   // namespace f4m_140c4e040

// @f4 0x142a940d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a940e0 {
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
}   // namespace f4m_142a940e0

// @f4 0x142a94100
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a94110 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a94110

// @f4 0x142a94110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a94120 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a94120

// @f4 0x142a94120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a94130 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a94130

// @f4 0x142a94130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a94140 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a94140

// @f4 0x142a94140
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a94150 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a94150

// @f4 0x142a94160
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a94170 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a94170

// @f4 0x142a94180
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a94190 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a94190

// @f4 0x142a94190
// `anonymous namespace'::`dynamic initializer for 'accumulatorRegistrar''   accumulatingvaluemodifiereffect.cpp:36
namespace f4m_142a941a0 {
extern unsigned char DAT_145a69e90[];

void AccumulatingValueModifierEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ValueModifierEffect_CheckTarget();

void init_accumulatorRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a69e90, 32, AccumulatingValueModifierEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace f4m_142a941a0

// @f4 0x142a941c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a941d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a941d0

// @f4 0x142a941e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a941f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a941f0

// @f4 0x142a94200
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a94210 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a94210

// @f4 0x142a94220
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a94230 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a94230

// @f4 0x142a94240
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a94250 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69eb4;
extern float DAT_145a69eb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69eb4 = fBS2HkScaleSC_f;
	DAT_145a69eb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a94250

// @f4 0x142a94270
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a94280 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69ea4;
extern float DAT_145a69ea8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69ea4 = fHk2BSScaleSC;
	DAT_145a69ea8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a94280

// @f4 0x142bd4700
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4710 {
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
void DestroyNiPtrArray_142bd4710() {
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
}   // namespace f4m_142bd4710

// @f4 0x142bd4760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4770

// @f4 0x142bd4770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4780

// @f4 0x142bd4780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4790
