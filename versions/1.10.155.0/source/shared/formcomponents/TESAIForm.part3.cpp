#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14014c8c0
// TESAIForm::TESAIForm   tesaiform.cpp:50
namespace f4m_14014c8d0 {
// The sub-object initialiser.  src: reasoned name
extern "C" void PackageList_ctor(void* aSub);

// The AI form.  src: RTTI (??_7TESAIForm@@6B@)
class TESAIForm
{
public:
    TESAIForm();
    virtual void Slot00();

    volatile unsigned int m_u8;     // 0x08
    unsigned int m_u0c;    // 0x0c
    unsigned short m_w10;  // 0x10
    char pad012[0x06];     // 0x12
    char m_sub18[0x08];    // 0x18
};

// Initialises the AI form.
// src: reasoned name
TESAIForm::TESAIForm()
{
    PackageList_ctor(&m_sub18);
    m_u8 = (m_u8 & 0xffe06010) | 0x6010;
    m_u0c = 0;
    m_w10 = 0;
}
}   // namespace f4m_14014c8d0

// @f4 0x14014c960
// TESAIForm::InitializeDataComponent   tesaiform.cpp:68
namespace f4m_14014c970 {
// Gives a new AI form component its default AI data: confidence 4 and morality 3, everything else zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the AI data after CommonLibF4 FormComponents.h.
struct AIDATA_GAME
{
    uint32_t aggression : 2;
    uint32_t confidence : 3;
    uint32_t energy : 8;
    uint32_t morality : 2;
    uint32_t unused : 3;
    uint32_t assistance : 2;
    uint32_t useAggroRadius : 1;
    uint16_t aggroRadius[3];
    uint32_t noSlowApproach : 1;
};

// src: RTTI (TESAIForm)
class TESAIForm
{
public:
    virtual ~TESAIForm();
    void TESAIForm_InitializeDataComponent();   // InitializeDataComponent (src: CommonLibF4 FormComponents.h)

    AIDATA_GAME aiData;
};

void TESAIForm::TESAIForm_InitializeDataComponent()
{
    aiData.aggression = 0;
    aiData.confidence = 4;
    aiData.energy = 0;
    aiData.morality = 3;
    aiData.unused = 0;
    aiData.assistance = 0;
    aiData.useAggroRadius = 0;
    aiData.aggroRadius[0] = 0;
    aiData.aggroRadius[1] = 0;
    aiData.aggroRadius[2] = 0;
}
}   // namespace f4m_14014c970

// @f4 0x14014c990
// TESAIForm::CopyComponent   tesaiform.cpp:333
namespace f4m_14014c9a0 {
// Copies the AI data and the package list of another AI component.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: CommonLibF4 FormComponents.h (AIDATA_GAME is 0x10 bytes of bit-fields and values)
struct AIDATA_GAME
{
    unsigned char unknown000[0x10];
};

// src: CommonLibF4 FormComponents.h (PackageList, a list of packages)
class PackageList
{
public:
    void PackageList_Copy(const PackageList& other);   // copies another list

    unsigned char unknown000[0x10];
};

// src: RTTI (TESAIForm), members after CommonLibF4 FormComponents.h
class TESAIForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    AIDATA_GAME aiData;      // 08
    PackageList aiPackList;  // 18
};

void TESAIForm::CopyComponent(BaseFormComponent* copy)
{
    TESAIForm* other = dynamic_cast<TESAIForm*>(copy);
    if (other)
    {
        memcpy_s(&aiData, sizeof(aiData), &other->aiData, sizeof(aiData));
        aiPackList.PackageList_Copy(other->aiPackList);
    }
}
}   // namespace f4m_14014c9a0

// @f4 0x14014ca20
// TESAIForm::CopyAIData   tesaiform.cpp:345
namespace f4m_14014ca30 {
extern "C" {
    extern void* imp_memcpy_s;
}

typedef size_t (*memcpy_s_t)(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void TESAIForm_CopyAIData(void* rcx, void* rdx, void* r8, uint32_t r9d)
{
    void* dest = (void*)((uintptr_t)rcx + 8);
    void* src = (void*)((uintptr_t)rdx + 8);
    uint32_t count = 0x10;
    uint32_t destSize = 0x10;

    memcpy_s_t memcpy_s = (memcpy_s_t)imp_memcpy_s;
    memcpy_s(dest, destSize, src, count);
}
}   // namespace f4m_14014ca30

// @f4 0x14014ca60
// TESAIForm::GetAggression   tesaiform.cpp:95
namespace f4m_14014ca70 {
unsigned TESAIForm_GetAggression(unsigned* values) {
    return values[2] & 3u;
}
}   // namespace f4m_14014ca70

// @f4 0x14014ca70
// TESAIForm::SetAggression   tesaiform.cpp:106
namespace f4m_14014ca80 {
class DispatchInterface14014ca80_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void TESAIForm_SetAggression(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) & 0xfffffffcu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) | (static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 3));
    if (static_cast<uint8_t>(arg3) == 0) {
        return;
    }
    if ((arg1 + 0xffffffffffffff08ULL) == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface14014ca80_23*>((arg1 + 0xffffffffffffff08ULL))->Invoke(8);
    return;
}
}   // namespace f4m_14014ca80

// @f4 0x14014caa0
// TESAIForm::GetAssistance   tesaiform.cpp:121
namespace f4m_14014cab0 {
// An object with packed flags at +0x8.  src: reasoned name
struct Flags {
    char unknown000[0x8];
    uint32_t bits;

    uint32_t TESAIForm_GetAssistance() const;
};

// The 2-bit field at bit 18.
uint32_t Flags::TESAIForm_GetAssistance() const
{
    return (bits >> 18) & 3;
}
}   // namespace f4m_14014cab0

// @f4 0x14014cab0
// TESAIForm::SetAssistance   tesaiform.cpp:132
namespace f4m_14014cac0 {
class DispatchInterface14014cac0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESAIForm_SetAssistance(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) & 0xfff3ffffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) | ((static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 3) << 0x12));
    if ((arg1 + 0xffffffffffffff08ULL) == 0) {
        return static_cast<uint64_t>(((static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 3) << 0x12));
    }
    return reinterpret_cast<DispatchInterface14014cac0_24*>((arg1 + 0xffffffffffffff08ULL))->Invoke(8);
}
}   // namespace f4m_14014cac0

// @f4 0x14014cae0
// TESAIForm::GetConfidenceLevel   tesaiform.cpp:199
namespace f4m_14014caf0 {
extern "C" {
    extern void* pConfidenceLevelsA[];
}

float TESAIForm_GetConfidenceLevel(void* rcx) {
    struct Target {
        uint64_t unk00;
        float val;
    };
    struct Input {
        uint8_t unk00[8];
        uint32_t val08;
    };
    Input* input = (Input*)rcx;
    uint32_t val = input->val08;
    void* ptr = pConfidenceLevelsA[(val >> 2) & 7];
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace f4m_14014caf0

// @f4 0x14014cb40
// TESAIForm::GetConfidenceLevel   tesaiform.cpp:216
namespace f4m_14014cb50 {
extern const float DAT_142c4b1b4;  // maximum
extern const float DAT_142c48d60;  // 1.0

struct CurveKey
{
	uint64_t unk00;  // 00
	float    value;  // 08
};

extern CurveKey* pConfidenceLevelsA[];

inline float FloorValue(float a_value)
{
	float truncated = static_cast<float>(static_cast<int32_t>(a_value));
	return a_value - truncated >= 0.0f ? truncated : truncated - DAT_142c48d60;
}

inline float CeilValue(float a_value)
{
	float result = static_cast<float>(static_cast<int32_t>(a_value));
	if (!(result - a_value >= 0.0f))
		result += DAT_142c48d60;
	return result;
}

float TESAIForm_GetConfidenceLevel_3(float a_time)
{
	if (a_time > DAT_142c4b1b4)
		a_time = DAT_142c4b1b4;
	else if (!(a_time >= 0.0f))
		a_time = 0.0f;
	uint32_t low = static_cast<uint32_t>(FloorValue(a_time));
	uint32_t high = static_cast<uint32_t>(CeilValue(a_time));
	float lowValue = pConfidenceLevelsA[low]->value;
	float highValue = pConfidenceLevelsA[high]->value;
	return lowValue + (highValue - lowValue) * (a_time - static_cast<float>(low));
}
}   // namespace f4m_14014cb50

// @f4 0x14014cbe0
// TESAIForm::GetConfidence   tesaiform.cpp:193
namespace f4m_14014cbf0 {
// An object with packed flags at +0x8.  src: reasoned name
struct Flags {
    char unknown000[0x8];
    uint32_t bits;

    uint32_t TESAIForm_GetConfidence() const;
};

// The 3-bit field at bit 2.
uint32_t Flags::TESAIForm_GetConfidence() const
{
    return (bits >> 2) & 7;
}
}   // namespace f4m_14014cbf0

// @f4 0x14014cbf0
// TESAIForm::SetConfidence   tesaiform.cpp:236
namespace f4m_14014cc00 {
// The object whose flag word is updated.  src: reasoned name
struct Flagged {
    char pad00[0x08];
    uint32_t flags;  // +0x08
};

// The base object reached by backing up 0xF8 bytes.  src: reasoned name
struct Base {
    void** vtbl;  // +0x00
};

typedef void (*BaseSlot13)(Base*, int);

// Sets the mode bits and forwards to the base object when requested.
// src: reasoned name
void TESAIForm_SetConfidence(Flagged* self, uint8_t mode, bool apply)
{
    self->flags = (self->flags & 0xFFFFFFE3u) |
                  ((static_cast<uint32_t>(mode) & 7u) << 2);

    if (apply)
    {
        Base* base = reinterpret_cast<Base*>(reinterpret_cast<char*>(self) - 0xF8);
        if (base != NULL)
        {
            void** vtbl = base->vtbl;
            BaseSlot13 call = reinterpret_cast<BaseSlot13>(vtbl[13]);
            call(base, 8);
        }
    }
}
}   // namespace f4m_14014cc00

// @f4 0x14014cc30
// TESAIForm::GetEnergy   tesaiform.cpp:253
namespace f4m_14014cc40 {
unsigned TESAIForm_GetEnergy(unsigned* values) {
    return values[2] >> 5;
}
}   // namespace f4m_14014cc40

// @f4 0x14014cc40
// TESAIForm::SetEnergy   tesaiform.cpp:264
namespace f4m_14014cc50 {
// Only the slot this file needs is named; the earlier ones keep the layout.
class TESForm {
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
    virtual void AddChange(uint32_t changeFlags);  // 13
};

// The AI settings of an actor base.  src: RTTI (TESAIForm); bit widths from the setters next to this one
struct AIDATA {
    uint32_t aggression : 2;
    uint32_t confidence : 3;
    uint32_t energyLevel : 8;
};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: RTTI
class TESAIForm : public BaseFormComponent {
public:
    void SetEnergyLevel(uint8_t energyLevel, bool markChanged);

    AIDATA aiData;  // 08
};

// The earlier part of TESActorBase (TESForm and the components before TESAIForm), as one block.
class TESActorBaseHead : public TESForm {
public:
    char m_pad08[0xf0];
};

// src: RTTI; TESAIForm sits at +0xF8.
class TESActorBase : public TESActorBaseHead, public TESAIForm {
public:
    enum ChangeFlags {
        CHANGE_ACTOR_BASE_AIDATA = 1 << 3
    };
};

// src: reasoned name (third AIDATA field after aggression and confidence; the actor base default writes 50)
void TESAIForm::SetEnergyLevel(uint8_t energyLevel, bool markChanged)
{
    aiData.energyLevel = energyLevel;
    if (markChanged) {
        TESActorBase* actorBase = static_cast<TESActorBase*>(this);
        if (actorBase)
            actorBase->AddChange(TESActorBase::CHANGE_ACTOR_BASE_AIDATA);
    }
}
}   // namespace f4m_14014cc50

// @f4 0x14014cc80
// TESAIForm::SetMorality   tesaiform.cpp:278
namespace f4m_14014cc90 {
class ModeOwner_14014cc90
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Refresh(int32_t mode);

    uint32_t flags;
};

void TESAIForm_SetMorality(ModeOwner_14014cc90* owner, uint8_t mode, bool notify)
{
    if (mode >= 4)
        return;

    owner->flags &= 0xFFFF9FFF;
    owner->flags |= (uint32_t)(mode & 3) << 13;

    if (notify)
    {
        ModeOwner_14014cc90* self = (ModeOwner_14014cc90*)((uint8_t*)owner - 0xF8);
        if (self != 0)
            self->Refresh(8);
    }
}
}   // namespace f4m_14014cc90

// @f4 0x14014ccc0
// TESAIForm::SetAIData   tesaiform.cpp:298
namespace f4m_14014ccd0 {
// src: PC_PDB_2019 0x14014ccd0

struct TESForm_14014ccd0 {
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
    virtual void v12();
    virtual void SetChanged(uint32_t flags);
};

struct AIData_14014ccd0 {
    uint8_t aggro;
    uint8_t confidence;
    uint8_t energy;
    uint8_t responsibility;
    uint8_t unk04;
    uint8_t mood;
    uint8_t aggroRadiusBehavior;
    uint8_t unk07;
    uint32_t radii[3];
    uint8_t noSlowApproach;
};

struct TESAIForm_14014ccd0 {
    uint8_t unk00[8];
    uint32_t aggro : 2;
    uint32_t confidence : 3;
    uint32_t energy : 8;
    uint32_t responsibility : 2;
    uint32_t unkBit15 : 3;
    uint32_t mood : 2;
    uint32_t aggroRadiusBehavior : 1;
    uint32_t unkBit21 : 11;
    uint16_t radii[3];
    uint8_t unk12[2];
    uint32_t noSlowApproach : 1;

    void SetAIData(const AIData_14014ccd0* data);
};

void TESAIForm_14014ccd0::SetAIData(const AIData_14014ccd0* data) {
    if (!data) {
        return;
    }
    TESForm_14014ccd0* form = (TESForm_14014ccd0*)((uintptr_t)this - 0xF8);
    aggro = data->aggro;
    if (form) {
        form->SetChanged(8);
    }
    mood = data->mood;
    if (form) {
        form->SetChanged(8);
    }
    confidence = data->confidence;
    if (form) {
        form->SetChanged(8);
    }
    energy = data->energy;
    if (form) {
        form->SetChanged(8);
    }
    if (data->responsibility < 4) {
        responsibility = data->responsibility;
        if (form) {
            form->SetChanged(8);
        }
    }
    aggroRadiusBehavior = data->aggroRadiusBehavior;
    if (form) {
        form->SetChanged(8);
    }
    noSlowApproach = data->noSlowApproach;
    for (int i = 0; i < 3; ++i) {
        uint32_t r = data->radii[i];
        radii[i] = (uint16_t)(r < 0xFFFF ? r : 0xFFFF);
        if (form) {
            form->SetChanged(8);
        }
    }
    if (confidence >= 5) {
        confidence = 0;
    }
}
}   // namespace f4m_14014ccd0

// @f4 0x14014ce60
// TESAIForm::HasAnAggroRadius   tesaiform.cpp:141
namespace f4m_14014ce70 {
struct Object_14014ce70
{
    uint32_t TESAIForm_HasAnAggroRadius() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 20; // 0x08
    uint32_t flag : 1;    // bit 20
};

// Returns flag bit 20.
uint32_t Object_14014ce70::TESAIForm_HasAnAggroRadius() const
{
    return flag;
}
}   // namespace f4m_14014ce70

// @f4 0x14014ce70
// TESAIForm::SetHasAggroRadius   tesaiform.cpp:147
namespace f4m_14014ce80 {
class DispatchInterface14014ce80_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESAIForm_SetHasAggroRadius(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) & 0xffefffffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) | ((static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 1) << 0x14));
    if ((arg1 + 0xffffffffffffff08ULL) == 0) {
        return static_cast<uint64_t>(((static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 1) << 0x14));
    }
    return reinterpret_cast<DispatchInterface14014ce80_24*>((arg1 + 0xffffffffffffff08ULL))->Invoke(8);
}
}   // namespace f4m_14014ce80

// @f4 0x14014cea0
// TESAIForm::GetNoSlowApproachAggroRadius   tesaiform.cpp:157
namespace f4m_14014ceb0 {
unsigned TESAIForm_GetNoSlowApproachAggroRadius(unsigned* values) {
    return values[5] & 1u;
}
}   // namespace f4m_14014ceb0

// @f4 0x14014ceb0
// TESAIForm::SetNoSlowApproachAggroRadius   tesaiform.cpp:163
namespace f4m_14014cec0 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};



void TESAIForm_SetNoSlowApproachAggroRadius(Object* apThis, unsigned char auiArg1)
{
	apThis->u14 = apThis->u14 & 0xfffffffe;
	apThis->u14 = apThis->u14 | ((unsigned char)auiArg1 & 1);
}
}   // namespace f4m_14014cec0

// @f4 0x14014cee0
// TESAIForm::SetAggroRadius   tesaiform.cpp:178
namespace f4m_14014cef0 {
extern "C" void TESAIForm_SetAggroRadius(void* self, uint32_t index, uint32_t value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint16_t clamped = 0xFFFFU;
    if (value < 0xFFFFU)
        clamped = static_cast<uint16_t>(value);
    *reinterpret_cast<uint16_t*>(base + (static_cast<uint64_t>(index) * 2) + 0xC) = clamped;
    if (self != nullptr) {
        uint8_t* obj = base - 0xF8;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void (*Func)(void*, uint32_t);
            Func fn = reinterpret_cast<Func>(vtable[0xD]);
            fn(obj, 8);
        }
    }
}
}   // namespace f4m_14014cef0

// @f4 0x14014cf70
// TESAIForm::AddFormChange   tesaiform.cpp:1110
namespace f4m_14014cf80 {
// The record that holds the part at 0xf8 (virtual 0x68).
class FUN_14014cf80_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Run();
};

struct FUN_14014cf80_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void TESAIForm_AddFormChange(FUN_14014cf80_Inner* part)
{
    if (part)
    {
        FUN_14014cf80_Outer* outer = reinterpret_cast<FUN_14014cf80_Outer*>(reinterpret_cast<char*>(part) - 0xf8);
        if (outer)
            outer->Run();
    }
}
}   // namespace f4m_14014cf80

// @f4 0x14014cf90
// TESAIForm::SaveGame   tesaiform.cpp:1123
namespace f4m_14014cfa0 {
// addr: 0x14014cfa0
// src: reasoned layout, PC_PDB_2019 0x14014cfa0

struct AIDATA_GAME_14014cfa0
{
    unsigned int aggression : 2;
    unsigned int confidence : 3;
    unsigned int energyLevel : 8;
    unsigned int morality : 2;
    unsigned int mood : 3;
    unsigned int assistance : 2;
    unsigned int aggroRadiusBehavior : 1;
    unsigned short aggroRadius[3];
    unsigned int noSlowApproach : 1;
};

struct AIDATA_SAVE_14014cfa0
{
    unsigned char aggression;
    unsigned char confidence;
    unsigned char energyLevel;
    unsigned char morality;
    unsigned char mood;
    unsigned char assistance;
    unsigned char aggroRadiusBehavior;
    unsigned int aggroRadius[3];
    bool noSlowApproach;
};

struct PackageList_14014cfa0
{
    void* head;
    void* next;
};

struct SaveBufferLayout_14014cfa0
{
    unsigned char pad[0x18];
    unsigned char flags[8];
};

class BGSSaveGameBuffer : public SaveBufferLayout_14014cfa0
{
public:

    bool GetFlag(unsigned int auiBit) const
    {
        return ((*(const unsigned int*)(flags + (auiBit >> 3))) >> (auiBit & 7)) & 1;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);
};

struct TESAIFormLayout_14014cfa0
{
    void* vtbl;
    AIDATA_GAME_14014cfa0 AIData;
    PackageList_14014cfa0 AIPackList;
};

class TESAIForm : public TESAIFormLayout_14014cfa0
{
public:

    void TESAIForm_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

void TESAIForm::TESAIForm_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer->GetFlag(27))
    {
        AIDATA_SAVE_14014cfa0 data;
        data.aggression = AIData.aggression;
        data.confidence = AIData.confidence;
        data.energyLevel = AIData.energyLevel;
        data.morality = AIData.morality;
        data.mood = AIData.mood;
        data.assistance = AIData.assistance;
        data.aggroRadiusBehavior = AIData.aggroRadiusBehavior;
        data.aggroRadius[0] = AIData.aggroRadius[0];
        data.aggroRadius[1] = AIData.aggroRadius[1];
        data.aggroRadius[2] = AIData.aggroRadius[2];
        data.noSlowApproach = AIData.noSlowApproach;
        apSaveGameBuffer->SaveDataEndian(&data, sizeof(data), 1, 0);
    }
}
}   // namespace f4m_14014cfa0

// @f4 0x14014d050
// TESAIForm::LoadGame   tesaiform.cpp:1145
namespace f4m_14014d060 {
// Stand-in for the object whose flag word at offset 0x40 is inspected: bit 3 of that word
// decides whether the scratch record is built and handed on.
struct Flaggable
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
};

// Stand-in for the 0x20-byte scratch record the first call fills and the second consumes.
struct Scratch
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
};

void BGSLoadGameBuffer_LoadDataEndian(Flaggable* source, Scratch* out, uint32_t kind, int32_t flags);
void TESAIForm_SetAIData(void* target, Scratch* data);

void TESAIForm_LoadGame(void* target, Flaggable* source)
{
    bool enabled = (source->unk40 >> 3) & 1;
    if (enabled)
    {
        Scratch scratch;
        BGSLoadGameBuffer_LoadDataEndian(source, &scratch, 0x18, 1);
        TESAIForm_SetAIData(target, &scratch);
    }
}
}   // namespace f4m_14014d060

// @f4 0x14014d0c0
// <lambda_537554c4054fab46f0c4bbfabe230296>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14014d0d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_537554c4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014d0d0

// @f4 0x14014d150
// <lambda_62660755a936a7f73e09aa06c0c5e125>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14014d160 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_62660755_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014d160

// @f4 0x14014d170
// <lambda_62660755a936a7f73e09aa06c0c5e125>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14014d180 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_62660755(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014d180

// @f4 0x1429ab7a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ab7b0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ab7b0

// @f4 0x142b57880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b57890
