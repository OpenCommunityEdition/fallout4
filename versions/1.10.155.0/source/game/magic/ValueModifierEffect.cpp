#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c8a770
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c8a780 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8a780

// @f4 0x140c8a7c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c8a7d0 {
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
}   // namespace f4m_140c8a7d0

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

// @f4 0x140c8ab60
// ValueModifierEffect::OnAdd   valuemodifiereffect.cpp:109
namespace f4m_140c8ab70 {
struct Object;

struct Object
{
	char pad00[0x80];
	float f80;
	char pad84[0x14];
	unsigned __int64 u98;
};

unsigned __int64 ActiveEffect_QEffectSetting();
unsigned char EffectSetting_ShouldNegateMagnitude(unsigned __int64, unsigned __int64);
float ActiveEffect_GetMagnitude(Object*);
void ActiveEffect_OnAdd(Object*, unsigned __int64);

void ValueModifierEffect_OnAdd(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u98;
	unsigned __int64 r0 = ActiveEffect_QEffectSetting();
	unsigned char r1 = EffectSetting_ShouldNegateMagnitude(r0, v0);
	if ((unsigned char)r1)
	{
	float r2 = ActiveEffect_GetMagnitude(apThis);
	apThis->f80 = -r2;
	}
	ActiveEffect_OnAdd(apThis, auiArg1);
}
}   // namespace f4m_140c8ab70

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

// @f4 0x140c8ac30
// ValueModifierEffect::GetAllowMultipleCastingSourceStacking   valuemodifiereffect.cpp:447
namespace f4m_140c8ac40 {
class AbsorbEffect;

bool ValueModifierEffect_GetAllowMultipleCastingSourceStacking(const AbsorbEffect*)
{
    return true;
}
}   // namespace f4m_140c8ac40

// @f4 0x140c8ac40
// ValueModifierEffect::GetTarget   valuemodifiereffect.cpp:440
namespace f4m_140c8ac50 {
struct FUN_140c8ac50_Object;
uint32_t MagicTarget_GetTargetAsActor(FUN_140c8ac50_Object* object);

// Reasoned: MagicTarget_GetTargetAsActor of the object at 0x58, or 0.
struct FUN_140c8ac50_Owner
{
    uint32_t ValueModifierEffect_GetTarget() const;

    uint8_t               unk00[0x58];
    FUN_140c8ac50_Object* object; // 0x58
};

uint32_t FUN_140c8ac50_Owner::ValueModifierEffect_GetTarget() const
{
    return object ? MagicTarget_GetTargetAsActor(object) : 0;
}
}   // namespace f4m_140c8ac50

// @f4 0x140c8acc0
// ValueModifierEffect::ModifyOnStart   valuemodifiereffect.cpp:152
namespace f4m_140c8acd0 {
class ActorValueInfo
{
public:
    unsigned int GetFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x170); }
};

class ActorValueOwner
{
public:
    virtual void VirtualSlot00();
    virtual float GetActorValue(ActorValueInfo* actorValue);
};

class Actor
{
public:
    ActorValueOwner* GetActorValueOwner() { return reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(this) + 0x58); }
};

class MagicTarget;

Actor* MagicTarget_GetTargetAsActor(MagicTarget* target);
void MagicTarget_AdjustResistedEffects(MagicTarget* target, ActorValueInfo* actorValue);
struct ActorValueList
{
    ActorValueInfo* GetHealth() const { return *reinterpret_cast<ActorValueInfo* const*>(reinterpret_cast<const char*>(this) + 0xd8); }
};
ActorValueList* BSTSingletonImplicit_QInstance();

// Only the slot this function calls is named; the earlier slots keep the layout.
class AccumulatingValueModifierEffect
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
    virtual void ModifyActorValue(Actor* actor, float value, ActorValueInfo* actorValue);

    float ActiveEffect_GetMagnitude();
    void ApplyAccumulatedValue();
    bool IsAccumulationDisabled() const { return (flags >> 7) & 1; }

    void* unk08[10];
    MagicTarget* target;            // 58
    void* unk60[4];
    float accumulatedValue;         // 80
    unsigned int flags;             // 84
    void* unk88[2];
    ActorValueInfo* actorValue;     // 98
};

// src: reasoned name (vtable slot 28 of AccumulatingValueModifierEffect, RTTI): clamps the magnitude so the
// actor value does not drop below zero, stores it, then applies it to the target actor.
void AccumulatingValueModifierEffect::ApplyAccumulatedValue()
{
    float magnitude = ActiveEffect_GetMagnitude();
    if (!IsAccumulationDisabled() && target) {
        Actor* actor = MagicTarget_GetTargetAsActor(target);
        if (actor && !(actorValue->GetFlags() & ~2u) &&
            actorValue != BSTSingletonImplicit_QInstance()->GetHealth()) {
            if (!(magnitude > 0.0f)) {
                float result = actor->GetActorValueOwner()->GetActorValue(actorValue) + magnitude;
                if (!(result >= 0.0f)) {
                    magnitude -= result;
                }
            }
        }
    }
    accumulatedValue = magnitude;
    Actor* actor = target ? MagicTarget_GetTargetAsActor(target) : 0;
    ModifyActorValue(actor, ActiveEffect_GetMagnitude(), 0);
    if (target) {
        MagicTarget_AdjustResistedEffects(target, actorValue);
    }
}
}   // namespace f4m_140c8acd0

// @f4 0x140c8add0
// ValueModifierEffect::Start   valuemodifiereffect.cpp:164
namespace f4m_140c8ade0 {
// Starts the effect: runs the virtual at +0xE0 when the virtual at +0xD8 says so.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); virtual slots by their vtable offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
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
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual bool unknown0D8();
    virtual void unknown0E0();
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void ValueModifierEffect_Start();
};

void ValueModifierEffect::ValueModifierEffect_Start()
{
    if (unknown0D8())
        unknown0E0();
}
}   // namespace f4m_140c8ade0

// @f4 0x140c8ae60
// ValueModifierEffect::ModifyOnUpdate   valuemodifiereffect.cpp:181
namespace f4m_140c8ae70 {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" float ActiveEffect_GetMagnitude(void* self);

struct Cls_140c8ae70 {
    void* vtable;
    uint8_t unk08[0x50];
    void* unk58;
};

extern "C" void ValueModifierEffect_ModifyOnUpdate(Cls_140c8ae70* self, float scale)
{
    void* rsi;
    if (self->unk58 != nullptr) {
        rsi = MagicTarget_GetTargetAsActor(self->unk58);
    } else {
        rsi = nullptr;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    float v = ActiveEffect_GetMagnitude(self) * scale;
    void (*fn)(void*, void*, float, int) = reinterpret_cast<void (*)(void*, void*, float, int)>(vtbl[0x108 / 8]);
    fn(self, rsi, v, 0);
}
}   // namespace f4m_140c8ae70

// @f4 0x140c8aed0
// ValueModifierEffect::Update   valuemodifiereffect.cpp:189
namespace f4m_140c8aee0 {
// Updates the effect: when it modifies on update, it does so for the elapsed seconds; then the effect's skill
// use is counted for them.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; virtual slots no allowed source names by their offset.
// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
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
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual bool unknown0E8();                // whether the effect modifies its value on update
    virtual void unknown0F0(float seconds);   // modifies the value on update

    void ActiveEffect_DoStandardCustomSkillUsage(float seconds);   // counts the effect's skill use
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void ValueModifierEffect_Update(float seconds);
};

void ValueModifierEffect::ValueModifierEffect_Update(float seconds)
{
    if (unknown0E8())
        unknown0F0(seconds);
    ActiveEffect_DoStandardCustomSkillUsage(seconds);
}
}   // namespace f4m_140c8aee0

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

// @f4 0x140c8b7f0
// <lambda_a94235c9fc68c3515675ecdbc826527a>::operator()   aiprocess.h:1380
namespace f4m_140c8b800 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a94235c9_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140c8b800

// @f4 0x140c8b820
// <lambda_d148fe26e9e823d6a9cad4fb7b7d55f8>::operator()   aiprocess.h:1395
namespace f4m_140c8b830 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d148fe26_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140c8b830

// @f4 0x140c8b850
// <lambda_db67f4662924e811021a3e25eb71b953>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c8b860 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_db67f466_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8b860

// @f4 0x140c8b8d0
// <lambda_5066df53ca1ff2d56cf3e9153c69ab4c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c8b8e0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5066df53_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8b8e0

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

// @f4 0x140c8b9e0
// <lambda_d53f41c65ff7fc20622a90257edb81e0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c8b9f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d53f41c6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c8b9f0

// @f4 0x140c8ba00
// <lambda_d53f41c65ff7fc20622a90257edb81e0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c8ba10 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d53f41c6(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c8ba10

// @f4 0x140c8ba50
// <lambda_123fb89b7456a6e391ad8413cb7e9947>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c8ba60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c8ba60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c8ba60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c8ba60* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c8ba60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_123fb89b_op_call(void* context, Entry140c8ba60** item)
{
    EntryManager140c8ba60* manager = DAT_1438ccfd0;
    Entry140c8ba60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c8ba60

// @f4 0x140c8baa0
// <lambda_123fb89b7456a6e391ad8413cb7e9947>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c8bab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_123fb89b(ManagedObject* const& object)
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
}   // namespace f4m_140c8bab0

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

// @f4 0x140c8bb70
// <lambda_d6b9f9fcc8d9e4bed699bf1e79cef201>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c8bb80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d6b9f9fc(ManagedObject* const& object)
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
}   // namespace f4m_140c8bb80

// @f4 0x140c8bbf0
// <lambda_d229ee97c85565b998c28bd5c09026e7>::operator()   aiprocess.h:1441
namespace f4m_140c8bc00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_d229ee97_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c8bc00

// @f4 0x140c8bc30
// <lambda_ca9c4543e393283ae837064a07161474>::operator()   aiprocess.h:1453
namespace f4m_140c8bc40 {
void BSTArray_Add_2(void* apArg1);

int lambda_ca9c4543_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140c8bc40

// @f4 0x140c8bc70
// <lambda_c2cbe7f15fc89f9452ba5af3b493efe3>::operator()   aiprocess.h:1441
namespace f4m_140c8bc80 {
struct SourceByte {
    uint8_t value;              // +0x00
};

struct CompareByte {
    uint64_t unk00;             // +0x00
    uint64_t unk08;             // +0x08
    uint64_t unk10;             // +0x10
    uint16_t unk18;             // +0x18
    uint8_t  code;              // +0x1a
};

struct CallArg;
struct Holder { CallArg* target; };
struct Wrapper { Holder* holder; };
struct Arg1 { SourceByte* byteSource; Wrapper* chain; };
struct Arg2 { CompareByte* cmp; };
void BSTArray_Add_2(CallArg*, Arg2*);

int lambda_c2cbe7f1_op_call(Arg1* a, Arg2* b) {
    if (b->cmp->code == a->byteSource->value)
        BSTArray_Add_2(a->chain->holder->target, b);
    return 1;
}
}   // namespace f4m_140c8bc80

// @f4 0x140c8bca0
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >::operator=   bspointerhandlesmartpointer.h:101
namespace f4m_140c8bcb0 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* BSPointerHandleSmartPointer_op_assign(RefObject* rhs);
};

PtrHolder* PtrHolder::BSPointerHandleSmartPointer_op_assign(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140c8bcb0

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

// @f4 0x140c8bd50
// ActorValue::QWATER_BREATHING   actorvalue.h:272
namespace f4m_140c8bd60 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot280() {
    return BSTSingletonImplicit_QInstance()[80];
}
}   // namespace f4m_140c8bd60

// @f4 0x142a993f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a99400 {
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
}   // namespace f4m_142a99400

// @f4 0x142a99420
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a99430 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a99430

// @f4 0x142a99430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a99440 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a99440

// @f4 0x142a99440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a99450 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a99450

// @f4 0x142a99450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a99460 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a99460

// @f4 0x142a99460
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a99470 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a99470

// @f4 0x142a99470
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a99480 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a99480

// @f4 0x142a99490
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a994a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a994a0

// @f4 0x142a994b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a994c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a994c0

// @f4 0x142a994c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a994d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a994d0

// @f4 0x142a994e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a994f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a994f0

// @f4 0x142a99500
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a99510 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a99510

// @f4 0x142a99520
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a99530 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a99530

// @f4 0x142a99540
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a99550 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a99550

// @f4 0x142a99560
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a99570 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6b054;
extern float DAT_145a6b058;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6b054 = fBS2HkScaleSC_f;
	DAT_145a6b058 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a99570

// @f4 0x142a99590
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a995a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6b044;
extern float DAT_145a6b048;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6b044 = fHk2BSScaleSC;
	DAT_145a6b048 = fHk2BSScaleSC;
}
}   // namespace f4m_142a995a0

// @f4 0x142a995c0
// `anonymous namespace'::`dynamic initializer for 'valueModifierRegistrar''   valuemodifiereffect.cpp:36
namespace f4m_142a995d0 {
// callee and data/function references resolve by their addresses in the symbol names (src: executable addresses).
extern "C" {
void ActiveEffectFactory_AutoAERegistrar_ctor(void* arg0, uintptr_t arg1, void* arg2, uintptr_t arg3, void* arg4);
extern unsigned char DAT_145a6b034;
void ValueModifierEffect_Instantiate();
void ValueModifierEffect_CheckTarget();
}

// src: reasoned name -- registers a handler table with the runtime.
void RegisterHandlerTable()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(&DAT_145a6b034, 0, (void*)&ValueModifierEffect_Instantiate, 0, (void*)&ValueModifierEffect_CheckTarget);
}
}   // namespace f4m_142a995d0

// @f4 0x142bd6470
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd6480 {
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
void DestroyNiPtrArray_142bd6480() {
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
}   // namespace f4m_142bd6480

// @f4 0x142bd64d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd64e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd64e0

// @f4 0x142bd64e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd64f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd64f0

// @f4 0x142bd64f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd6500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd6500

// @f4 0x142bd6500
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd6510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd6510
