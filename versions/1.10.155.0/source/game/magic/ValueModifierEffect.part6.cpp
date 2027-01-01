#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c8a810
// ValueModifierEffect::ValueModifierEffect   valuemodifiereffect.cpp:45
namespace f4m_140c8a820 {
uint64_t ActiveEffect_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142d33ba8[];

uint64_t ValueModifierEffect_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    ActiveEffect_ctor(arg1, arg2, arg3, arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d33ba8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg4 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0xd8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg4 + 0x10);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value7 + 0x70);
    if ((static_cast<uint8_t>((value8 >> 10)) & 1) == 0) {
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 0x3f800000;
    return arg1;
}
}   // namespace f4m_140c8a820

// @f4 0x140c8a880
// ValueModifierEffect::ValueModifierEffect   valuemodifiereffect.cpp:59
namespace f4m_140c8a890 {
uint64_t ActiveEffect_ctor();

extern unsigned char DAT_142d33ba8[];

uint64_t ValueModifierEffect_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    ActiveEffect_ctor();
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d33ba8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = arg5;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg4 + 0x10);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x70);
    if ((static_cast<uint8_t>((value6 >> 10)) & 1) == 0) {
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 0x3f800000;
    return arg1;
}
}   // namespace f4m_140c8a890

// @f4 0x140c8a8f0
// ValueModifierEffect::ClearTargetImpl   valuemodifiereffect.cpp:68
namespace f4m_140c8a900 {
// Stand-in for ActiveEffect (src: RTTI); its slot-21 implementation is ActiveEffect_ClearTargetImpl.
class ActiveEffect_140c8a900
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
    virtual void Unk17();                  // 0xB8
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual bool Unk1F();                  // 0xF8

    void ActiveEffect_ClearTargetImpl();

    bool IsFlag16() const { return (flags >> 16) & 1; }
    bool IsFlag17() const { return (flags >> 17) & 1; }

    char pad08[0x84 - 0x8];
    uint32_t flags;             // 0x84
};

// src: RTTI (class name)
class AbsorbEffect : public ActiveEffect_140c8a900
{
public:
    void ValueModifierEffect_ClearTargetImpl();
};

// Virtual slot 21: once (flag 0x20000), runs slot 23 when slot 31 allows it and flag 0x10000 is set; then the base version.
void AbsorbEffect::ValueModifierEffect_ClearTargetImpl()
{
    if (Unk1F() && IsFlag16() && !IsFlag17())
    {
        Unk17();
        flags |= 0x20000;
    }
    ActiveEffect_ClearTargetImpl();
}
}   // namespace f4m_140c8a900

// @f4 0x140c8aa60
// ValueModifierEffect::CheckTarget   valuemodifiereffect.cpp:98
namespace f4m_140c8aa70 {
struct Holder
{
    void* unknown000;
};

struct Target
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool unknown600(bool value);
};

extern void* MagicTarget_GetTargetAsActor(void* pointer);

bool ValueModifierEffect_CheckTarget(Holder* holder)
{
    void* pointer = holder->unknown000;
    if (pointer != 0)
    {
        Target* target = (Target*)MagicTarget_GetTargetAsActor(pointer);
        if (target != 0 && !target->unknown600(true))
            return true;
    }
    return false;
}
}   // namespace f4m_140c8aa70

// @f4 0x140c8aaa0
// ValueModifierEffect::IsCausingHealthDamage   valuemodifiereffect.cpp:387
namespace f4m_140c8aab0 {
class ActorValueInfo;

// src: reasoned (field offset only)
class ActorValue {
public:
    char pad[0xd8];
    ActorValueInfo* Health;
};

// src: PC_PDB_2019 0x140c8aab0
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: PC_PDB_2019 0x140c8aab0
class ActiveEffect {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual bool FUN_vslot29();  // src: reasoned

    float GetMagnitude() const;

    char pad[0x90];
};

// src: PC_PDB_2019 0x140c8aab0
class ValueModifierEffect : public ActiveEffect {
public:
    virtual bool IsCausingHealthDamage();

    const ActorValueInfo* pWhichActorValue;
};

bool ValueModifierEffect::IsCausingHealthDamage()
{
    if (!(GetMagnitude() >= 0.0f)) {
        const ActorValueInfo* health = BSTSingletonImplicit<ActorValue>::QInstance().Health;
        if (health == pWhichActorValue && FUN_vslot29())
            return true;
    }
    return false;
}
}   // namespace f4m_140c8aab0

// @f4 0x140c8ab00
// ValueModifierEffect::IsCausingRadDamage   valuemodifiereffect.cpp:398
namespace f4m_140c8ab10 {
// ValueModifierEffect::IsCausingRadDamage (0x140c8ab10)  // src: PDB 1.10.155

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue
{
public:
    uint8_t unk_000[0x1D0];   // +0x000
    void* activeValue;        // +0x1D0
};

class ActiveEffect
{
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
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual bool Unk_29();

    float GetMagnitude() const;

    uint8_t unk_000[0x90];    // +0x008
    ActorValue* actorValue;   // +0x098
};

class ValueModifierEffect : public ActiveEffect
{
};

bool ValueModifierEffect_IsCausingRadDamage(ValueModifierEffect* self)
{
    if (self->GetMagnitude() > 0.0f) {
        void* value = BSTSingletonImplicit<ActorValue>::QInstance().activeValue;
        if (value == self->actorValue) {
            if (self->Unk_29()) {
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_140c8ab10

// @f4 0x140c8abd0
// ValueModifierEffect::IsZeroDurationException   valuemodifiereffect.cpp:122
namespace f4m_140c8abe0 {
struct Target_140c8abe0;

// src: reasoned (vtable slots 103 and 105 of the target)
struct TargetVtbl_140c8abe0 {
    void* slots0[103];                         // src: reasoned
    int (*GetSlot103)(const Target_140c8abe0*);  // src: reasoned
    void* slot104;                             // src: reasoned
    int (*GetSlot105)(const Target_140c8abe0*);  // src: reasoned
};

struct Target_140c8abe0 {
    TargetVtbl_140c8abe0* vtbl;  // src: reasoned
};

// src: PC_PDB_2019 0x140c8abe0 (ValueModifierEffect, fields read only)
struct Effect_140c8abe0 {
    uint8_t pad00[0x48];        // src: reasoned
    Target_140c8abe0* pTarget;  // src: reasoned
    uint8_t pad50[0x34];        // src: reasoned
    uint32_t uiFlags;           // src: reasoned
    bool GetFlag8() const { return (uiFlags >> 8) & 1; }  // src: reasoned
    bool ValueModifierEffect_IsZeroDurationException() const;
};

// src: PC_PDB_2019 0x140c8abe0 (ValueModifierEffect::IsZeroDurationException)
bool Effect_140c8abe0::ValueModifierEffect_IsZeroDurationException() const {
    bool result = false;
    if (GetFlag8()) {
        result = true;
    } else if (pTarget->vtbl->GetSlot105(pTarget) == 2) {
        result = true;
    } else {
        switch (pTarget->vtbl->GetSlot103(pTarget)) {
        case 1:
        case 4:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c8abe0

// @f4 0x140c8af20
// ValueModifierEffect::ShouldModifyOnFinish   valuemodifiereffect.cpp:249
namespace f4m_140c8af30 {
// Whether the effect modifies its value when it finishes: bit 1 of its base effect's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The effect data after CommonLibF4 TESForms.h, with a bit test of our own.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;   // 000
};

// src: RTTI (EffectSetting); data after CommonLibF4 TESForms.h
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;   // 070
};


// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting() const;   // the effect's base object

};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool ValueModifierEffect_ShouldModifyOnFinish() const;
};

bool ValueModifierEffect::ValueModifierEffect_ShouldModifyOnFinish() const
{
    return ActiveEffect_QEffectSetting()->data.IsFlagSet(1);
}
}   // namespace f4m_140c8af30

// @f4 0x140c8b5d0
// ValueModifierEffect::CheckCustomSkillUseConditions   valuemodifiereffect.cpp:200
namespace f4m_140c8b5e0 {
// src: PC_PDB_2019 0x140c8b5e0 (declaration types; members are read and written at byte offsets)

class Actor;
class ActorValueInfo;

struct ActorVtbl140c8b5e0 {
    void* unk000[0x7f0 / 8];
    bool (*CanUseSkill)(Actor* self);  // 7F0
};

class Actor {
public:
    ActorVtbl140c8b5e0* vtbl;  // 00
    uint8_t unk008[0x2d0 - 0x8];
    uint32_t boolFlags;        // 2D0

    bool GetSkillFlag() const { return (boolFlags >> 18) & 1; }
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class ActorValue {
public:
    uint8_t unk000[0xa8];
    ActorValueInfo* avA8;   // A8
    uint8_t unk0b0[0x270 - 0xb0];
    ActorValueInfo* av270;  // 270
    uint8_t unk278[0x8];
    ActorValueInfo* av280;  // 280
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ValueModifierEffect {
public:
    virtual ~ValueModifierEffect();

protected:
    virtual bool CheckCustomSkillUseConditions() const;

public:
    uint8_t unk008[0x58 - 0x8];
    MagicTarget* target;          // 58
    uint8_t unk060[0x98 - 0x60];
    ActorValueInfo* actorValue;   // 98
};

bool ValueModifierEffect::CheckCustomSkillUseConditions() const
{
    bool result = true;
    Actor* targetActor = target->GetTargetAsActor();
    if (actorValue == BSTSingletonImplicit<ActorValue>::QInstance().av270
        || actorValue == BSTSingletonImplicit<ActorValue>::QInstance().avA8) {
        result = targetActor->vtbl->CanUseSkill(targetActor);
    } else if (actorValue == BSTSingletonImplicit<ActorValue>::QInstance().av280) {
        result = targetActor->GetSkillFlag();
    }
    return result;
}
}   // namespace f4m_140c8b5e0

// @f4 0x140c8b950
// <lambda_7887cee1ce4d03d2bd6553ddf23666e9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c8b960 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7887cee1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8b960

// @f4 0x140c8bb20
// <lambda_d6b9f9fcc8d9e4bed699bf1e79cef201>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c8bb30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d6b9f9fc_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c8bb30

// @f4 0x140c8bcf0
// ValueModifierEffect::`scalar deleting destructor'
namespace f4m_140c8bd00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ValueModifierEffect;

void ActiveEffect_dtor(ValueModifierEffect* object);  // ValueModifierEffect's destructor

// src: RTTI (slot 0 of ValueModifierEffect's vtable, .?AVValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ValueModifierEffect* object, unsigned int flags)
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
}   // namespace f4m_140c8bd00
