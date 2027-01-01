#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <new>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "NiExtraData.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPointer_NiTexture.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>

// @f4 0x14034e880
// WeaponProperties::`anonymous namespace'::ModKeywords   tesobjectweapbridge.cxx:41
namespace f4m_14034e890 {
void BGSKeywordForm_ModKeywords();

void WeaponProperties_ModKeywords(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace f4m_14034e890

// @f4 0x14034e8c0
// WeaponProperties::`anonymous namespace'::GetDamageTypes   tesobjectweapbridge.cxx:57
namespace f4m_14034e8d0 {
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* damageTypes;  // +0xb0
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSModPropertyValue
{
    void SetPairList(void* value)
    {
        type = 3;
        p = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vdDamageTypeValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDamageTypeValuesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetPairList(data->damageTypes);
    return true;
}
}   // namespace f4m_14034e8d0

// @f4 0x14034e950
// WeaponProperties::`anonymous namespace'::GetActorValues   tesobjectweapbridge.cxx:77
namespace f4m_14034e960 {
struct ActorValueArray;  // list of (actor value, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb8];
    ActorValueArray* actorValues;  // +0xb8
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSModPropertyValue
{
    void SetPairList(void* value)
    {
        type = 3;
        p = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vaActorValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponActorValuesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetPairList(data->actorValues);
    return true;
}
}   // namespace f4m_14034e960

// @f4 0x14034e970
// WeaponProperties::`anonymous namespace'::ModEnchantments   tesobjectweapbridge.cxx:88
namespace f4m_14034e980 {
void EnchantmentItem_ModEnchantments();

void WeaponProperties_ModEnchantments(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}
}   // namespace f4m_14034e980

// @f4 0x14034e980
// WeaponProperties::`anonymous namespace'::ModMaterialSwaps   tesobjectweapbridge.cxx:98
namespace f4m_14034e990 {
void BGSMaterialSwap_ModMaterialSwaps();

void WeaponProperties_ModMaterialSwaps(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}
}   // namespace f4m_14034e990

// @f4 0x14034f040
// WeaponProperties::`anonymous namespace'::ModBlockBashImpactData   tesobjectweapbridge.cxx:333
namespace f4m_14034f050 {
void BGSBlockBashData_ModBlockBashImpactData();

void WeaponProperties_ModBlockBashImpactData(void)
{
    BGSBlockBashData_ModBlockBashImpactData();
    return;
}
}   // namespace f4m_14034f050

// @f4 0x14034f050
// WeaponProperties::`anonymous namespace'::ModBlockBashMaterial   tesobjectweapbridge.cxx:343
namespace f4m_14034f060 {
void BGSBlockBashData_ModBlockBashMaterial();

void WeaponProperties_ModBlockBashMaterial(void)
{
    BGSBlockBashData_ModBlockBashMaterial();
    return;
}
}   // namespace f4m_14034f060

// @f4 0x14034f930
// WeaponProperties::GeteHitBehavior   tesobjectweapbridge.cxx:544
namespace f4m_14034f940 {
class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int hitBehavior;  // +0x118
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ehhitbehavior" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHitBehaviorProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->hitBehavior);
    return true;
}
}   // namespace f4m_14034f940

// @f4 0x14034f9e0
// WeaponProperties::GetusRank   tesobjectweapbridge.cxx:545
namespace f4m_14034f9f0 {
class TBO_InstanceData
{
public:
    char m_pad[0x134];
    unsigned short rank;  // +0x134
};

// A typed property value: type 0 holds a float, type 1 an int.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        float f;
        int i;
        void* p;
    };
};

// src: reasoned name. Getter of the "irank" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRankProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->rank);
    return true;
}
}   // namespace f4m_14034f9f0

// @f4 0x14034fa90
// WeaponProperties::GetusAmmoCapacity   tesobjectweapbridge.cxx:546
namespace f4m_14034faa0 {
class TBO_InstanceData
{
public:
    char m_pad[0x130];
    unsigned short ammoCapacity;  // +0x130
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "iammocapacity" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoCapacityProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->ammoCapacity);
    return true;
}
}   // namespace f4m_14034faa0

// @f4 0x14034fb80
// WeaponProperties::GeteType   tesobjectweapbridge.cxx:548
namespace f4m_14034fb90 {
class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char weaponType;  // +0x137
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ewtype" weapon instance property (the string sits next to it in the property table).
bool GetWeaponTypeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->weaponType);
    return true;
}
}   // namespace f4m_14034fb90

// @f4 0x14034fba0
// WeaponProperties::ModPlayerOnly   tesobjectweapbridge.cxx:549
namespace f4m_14034fbb0 {
class TESBoundObject;
class BGSModPropertyMod;

class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 0 = player only
};

// Applies one property mod to a bool value.
bool Property_Mod_StepValue_3(const BGSModPropertyMod* mod, bool value, bool baseValue);

// src: reasoned name. Setter of the "bplayeronly" weapon instance property (the string sits next to it
// in the property table): applies the mod to the player-only flag.
void SetWeaponPlayerOnlyProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (Property_Mod_StepValue_3(mod, (data->flags & 1) != 0, false))
        data->flags |= 1;
    else
        data->flags &= ~1u;
}
}   // namespace f4m_14034fbb0

// @f4 0x14034fc10
// WeaponProperties::ModNPCUseAmmo   tesobjectweapbridge.cxx:550
namespace f4m_14034fc20 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNPCUseAmmo(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 1;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fc20

// @f4 0x14034fc60
// WeaponProperties::GetNPCUseAmmo   tesobjectweapbridge.cxx:550
namespace f4m_14034fc70 {
struct FUN_14034fc70_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports bit 1 of the flags at 0x110 as a kind-1 result.
struct FUN_14034fc70_Object
{
    bool WeaponProperties_GetNPCUseAmmo(FUN_14034fc70_Result* result) const;

    uint8_t  unk000[0x110];
    uint32_t flags; // 0x110
};

bool FUN_14034fc70_Object::WeaponProperties_GetNPCUseAmmo(FUN_14034fc70_Result* result) const
{
    uint32_t f = flags;
    result->kind = 1;
    result->value = (f >> 1) & 1;
    return true;
}
}   // namespace f4m_14034fc70

// @f4 0x14034fc80
// WeaponProperties::ModJam   tesobjectweapbridge.cxx:551
namespace f4m_14034fc90 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModJam(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 2;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fc90

// @f4 0x14034fcf0
// WeaponProperties::ModCharge   tesobjectweapbridge.cxx:552
namespace f4m_14034fd00 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCharge(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 3;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fd00

// @f4 0x14034fd40
// WeaponProperties::GetCharge   tesobjectweapbridge.cxx:552
namespace f4m_14034fd50 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 3 = charging reload
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bchargingreload" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingReloadProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 8) != 0);
    return true;
}
}   // namespace f4m_14034fd50

// @f4 0x14034fd60
// WeaponProperties::ModChargeAttack   tesobjectweapbridge.cxx:553
namespace f4m_14034fd70 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModChargeAttack(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 9;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fd70

// @f4 0x14034fdb0
// WeaponProperties::GetChargeAttack   tesobjectweapbridge.cxx:553
namespace f4m_14034fdc0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 9 = charging-attack
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bChargingAttack" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingAttackProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x200) != 0);
    return true;
}
}   // namespace f4m_14034fdc0

// @f4 0x14034fdd0
// WeaponProperties::ModCrime   tesobjectweapbridge.cxx:554
namespace f4m_14034fde0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCrime(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 4;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fde0

// @f4 0x14034fe20
// WeaponProperties::GetCrime   tesobjectweapbridge.cxx:554
namespace f4m_14034fe30 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 4 = minor crime
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bminorcrime" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinorCrimeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x10) != 0);
    return true;
}
}   // namespace f4m_14034fe30

// @f4 0x14034fe40
// WeaponProperties::ModFixedRange   tesobjectweapbridge.cxx:555
namespace f4m_14034fe50 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModFixedRange(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 5;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fe50

// @f4 0x14034fe90
// WeaponProperties::GetFixedRange   tesobjectweapbridge.cxx:555
namespace f4m_14034fea0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 5 = fixed range
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bfixedrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFixedRangeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x20) != 0);
    return true;
}
}   // namespace f4m_14034fea0

// @f4 0x14034feb0
// WeaponProperties::ModPreventUse   tesobjectweapbridge.cxx:556
namespace f4m_14034fec0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModPreventUse(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 6;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fec0

// @f4 0x14034ff20
// WeaponProperties::ModOverrideDamage   tesobjectweapbridge.cxx:557
namespace f4m_14034ff30 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModOverrideDamage(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 7;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034ff30

// @f4 0x14034ff90
// WeaponProperties::ModEffectOnDeath   tesobjectweapbridge.cxx:558
namespace f4m_14034ffa0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModEffectOnDeath(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 8;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034ffa0

// @f4 0x14034ffe0
// WeaponProperties::GetEffectOnDeath   tesobjectweapbridge.cxx:558
namespace f4m_14034fff0 {
struct Target_14034fff0 {
    uint8_t unk00[0x110];
    uint32_t val110;
};

extern "C" uint8_t WeaponProperties_GetEffectOnDeath(Target_14034fff0* rcx, uint32_t* rdx)
{
    uint32_t val = rcx->val110;
    rdx[0] = 1;
    rdx[2] = (val >> 8) & 1;
    return 1;
}
}   // namespace f4m_14034fff0

// @f4 0x140350000
// WeaponProperties::ModAlternateRumble   tesobjectweapbridge.cxx:559
namespace f4m_140350010 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModAlternateRumble(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 10;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350010

// @f4 0x140350050
// WeaponProperties::GetAlternateRumble   tesobjectweapbridge.cxx:559
namespace f4m_140350060 {
// A game object whose state word at offset 0x110 encodes a boolean flag in bit 10.
struct FlagSource {
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00c;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01c;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02c;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03c;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04c;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05c;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06c;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07c;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08c;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09c;
    uint32_t unk0a0;
    uint32_t unk0a4;
    uint32_t unk0a8;
    uint32_t unk0ac;
    uint32_t unk0b0;
    uint32_t unk0b4;
    uint32_t unk0b8;
    uint32_t unk0bc;
    uint32_t unk0c0;
    uint32_t unk0c4;
    uint32_t unk0c8;
    uint32_t unk0cc;
    uint32_t unk0d0;
    uint32_t unk0d4;
    uint32_t unk0d8;
    uint32_t unk0dc;
    uint32_t unk0e0;
    uint32_t unk0e4;
    uint32_t unk0e8;
    uint32_t unk0ec;
    uint32_t unk0f0;
    uint32_t unk0f4;
    uint32_t unk0f8;
    uint32_t unk0fc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110; // bit 10 is the flag extracted below
};

// Output block written by the target.
struct FlagResult {
    int unk00;
    int unk04;
    int unk08;
};

bool WeaponProperties_GetAlternateRumble(FlagSource* self, FlagResult* out) {
    uint32_t state = self->unk110;
    out->unk00 = 1;
    out->unk08 = (int)((state >> 10) & 1u);
    return true;
}
}   // namespace f4m_140350060

// @f4 0x140350070
// WeaponProperties::ModHoldInputToPower   tesobjectweapbridge.cxx:560
namespace f4m_140350080 {
struct ConditionState;
struct ConditionalRecord;

bool Property_Mod_StepValue_3(const ConditionState* condition, bool currentValue, bool defaultValue, const void* context);

struct ConditionalRecord
{
    uint32_t& StateFlags()
    {
        const size_t stateFlagsOffset = 0x110;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + stateFlagsOffset);
    }

    void WeaponProperties_ModHoldInputToPower(const ConditionState* condition, bool defaultValue, const void* context);
};

void ConditionalRecord::WeaponProperties_ModHoldInputToPower(const ConditionState* condition, bool defaultValue, const void* context)
{
    const uint32_t conditionPassed = 1u << 11;
    if (Property_Mod_StepValue_3(condition, (StateFlags() >> 11) & 1, false, context))
        StateFlags() |= conditionPassed;
    else
        StateFlags() &= ~conditionPassed;
}
}   // namespace f4m_140350080

// @f4 0x1403500c0
// WeaponProperties::GetHoldInputToPower   tesobjectweapbridge.cxx:560
namespace f4m_1403500d0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 11 = hold-input-to-power
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bHoldInputToPower" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHoldInputToPowerProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x800) != 0);
    return true;
}
}   // namespace f4m_1403500d0

// @f4 0x1403500e0
// WeaponProperties::ModRepeatableSingleFire   tesobjectweapbridge.cxx:561
namespace f4m_1403500f0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModRepeatableSingleFire(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 16;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403500f0

// @f4 0x140350150
// WeaponProperties::ModNonHostile   tesobjectweapbridge.cxx:562
namespace f4m_140350160 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNonHostile(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 12;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350160

// @f4 0x1403501a0
// WeaponProperties::GetNonHostile   tesobjectweapbridge.cxx:562
namespace f4m_1403501b0 {
// src: reasoned — exports object flag 12 into a tagged output value.
bool ExportObjectFlag12(const void *object, uint32_t *output) {
  uint32_t flags = *reinterpret_cast<const uint32_t *>(
      static_cast<const uint8_t *>(object) + 0x110);
  output[0] = 1;
  output[2] = (flags >> 12) & 1;
  return true;
}
}   // namespace f4m_1403501b0

// @f4 0x1403501c0
// WeaponProperties::ModBound   tesobjectweapbridge.cxx:563
namespace f4m_1403501d0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModBound(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 13;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403501d0

// @f4 0x140350230
// WeaponProperties::ModIgnoreResist   tesobjectweapbridge.cxx:564
namespace f4m_140350240 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModIgnoreResist(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 14;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350240

// @f4 0x140350280
// WeaponProperties::GetIgnoreResist   tesobjectweapbridge.cxx:564
namespace f4m_140350290 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 14 = ignore resistance
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bignoreresist" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIgnoreResistProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x4000) != 0);
    return true;
}
}   // namespace f4m_140350290

// @f4 0x1403502a0
// WeaponProperties::ModAutomatic   tesobjectweapbridge.cxx:565
namespace f4m_1403502b0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModAutomatic(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 15;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403502b0

// @f4 0x1403502f0
// WeaponProperties::GetAutomatic   tesobjectweapbridge.cxx:565
namespace f4m_140350300 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 15 = automatic
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bautomatic" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAutomaticProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x8000) != 0);
    return true;
}
}   // namespace f4m_140350300

// @f4 0x140350310
// WeaponProperties::ModCantDrop   tesobjectweapbridge.cxx:566
namespace f4m_140350320 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCantDrop(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 17;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350320

// @f4 0x140350360
// WeaponProperties::GetCantDrop   tesobjectweapbridge.cxx:566
namespace f4m_140350370 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 17 = can't drop
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bcantdrop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCantDropProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x20000) != 0);
    return true;
}
}   // namespace f4m_140350370

// @f4 0x140350380
// WeaponProperties::ModHidePackpack   tesobjectweapbridge.cxx:567
namespace f4m_140350390 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModHidePackpack(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 18;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350390

// @f4 0x1403503f0
// WeaponProperties::ModNonPlayable   tesobjectweapbridge.cxx:568
namespace f4m_140350400 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNonPlayable(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 20;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350400

// @f4 0x140350440
// WeaponProperties::GetNonPlayable   tesobjectweapbridge.cxx:568
namespace f4m_140350450 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 20 = non-playable
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bnonplayable" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNonPlayableProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x100000) != 0);
    return true;
}
}   // namespace f4m_140350450

// @f4 0x1403504f0
// WeaponProperties::GetusAttackDamage   tesobjectweapbridge.cxx:569
namespace f4m_140350500 {
class TBO_InstanceData
{
public:
    char m_pad[0x132];
    unsigned short attackDamage;  // +0x132
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "iattackdamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDamageProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackDamage);
    return true;
}
}   // namespace f4m_140350500

// @f4 0x1403505a0
// WeaponProperties::GetuiValue   tesobjectweapbridge.cxx:570
namespace f4m_1403505b0 {
class TBO_InstanceData
{
public:
    char m_pad[0x10c];
    int value;  // +0x10c
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ivalue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponValueProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->value);
    return true;
}
}   // namespace f4m_1403505b0

// @f4 0x140350be0
// WeaponProperties::GetAMuAimModelConeDecreaseDelayMs   tesobjectweapbridge.cxx:577
namespace f4m_140350bf0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreaseDelayMsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetInt(aimData.coneDecreaseDelayMs);
    return true;
}
}   // namespace f4m_140350bf0

// @f4 0x1403513c0
// WeaponProperties::GetAMuAimModelRecoilShotsForRunaway   tesobjectweapbridge.cxx:584
namespace f4m_1403513d0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilShotsForRunawayProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetInt(aimData.recoilShotsForRunaway);
    return true;
}
}   // namespace f4m_1403513d0

// @f4 0x1403519d0
// WeaponProperties::ModHasScope   tesobjectweapbridge.cxx:591
namespace f4m_1403519e0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModHasScope(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 21;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403519e0

// @f4 0x140351a20
// WeaponProperties::GetHasScope   tesobjectweapbridge.cxx:591
namespace f4m_140351a30 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 21 = has scope
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bHasScope" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHasScopeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x200000) != 0);
    return true;
}
}   // namespace f4m_140351a30

// @f4 0x140352160
// WeaponProperties::GeteSoundLevel   tesobjectweapbridge.cxx:608
namespace f4m_140352170 {
class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int soundLevel;  // +0x114
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "elSoundLevel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->soundLevel);
    return true;
}
}   // namespace f4m_140352170

// @f4 0x1403522c0
// WeaponProperties::GetcAccuracyBonus   tesobjectweapbridge.cxx:611
namespace f4m_1403522d0 {
class TBO_InstanceData
{
public:
    char m_pad[0x136];
    unsigned char accuracyBonus;  // +0x136
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "cAccuracyBonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAccuracyBonusProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->accuracyBonus);
    return true;
}
}   // namespace f4m_1403522d0

// @f4 0x1403525a0
// WeaponProperties::ModBoltAction   tesobjectweapbridge.cxx:616
namespace f4m_1403525b0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModBoltAction(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 22;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403525b0

// @f4 0x1403525f0
// WeaponProperties::GetBoltAction   tesobjectweapbridge.cxx:616
namespace f4m_140352600 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 22 = bolt-action
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bBoltAction" weapon instance property (the string sits next to it in the property table).
bool GetWeaponBoltActionProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x400000) != 0);
    return true;
}
}   // namespace f4m_140352600

// @f4 0x140352610
// WeaponProperties::ModDisableShells   tesobjectweapbridge.cxx:617
namespace f4m_140352620 {
struct FlagSource;

// Holds a flag word; only the bit this function updates is named.
class FlaggedObject
{
public:
    enum
    {
        kFlagBit = 0x1000000
    };

    void WeaponProperties_ModDisableShells(FlagSource* source);

    uint8_t baseData[0x110];
    uint32_t flags;  // 0x110
};

bool Property_Mod_StepValue_3(FlagSource* source, bool current, bool force);

// Asks the source whether the flag should be set, given its current value, and stores the answer.
void FlaggedObject::WeaponProperties_ModDisableShells(FlagSource* source)
{
    if (Property_Mod_StepValue_3(source, (flags >> 24) & 1, false))
        flags |= kFlagBit;
    else
        flags &= ~kFlagBit;
}
}   // namespace f4m_140352620

// @f4 0x1403526a0
// WeaponProperties::GeteStaggerValue   tesobjectweapbridge.cxx:618
namespace f4m_1403526b0 {
class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int staggerValue;  // +0x108
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "esStaggerValue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponStaggerValueProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->staggerValue);
    return true;
}
}   // namespace f4m_1403526b0

// @f4 0x1429c6f10
// `dynamic initializer for 'fCombatSneakStaffMult''   tesobjectweap.cpp:640
namespace f4m_1429c6f20 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fCombatSneakStaffMult_f;
void SettingDestructor_fCombatSneakStaffMult();
int atexit_f(void (*apFunc)());

// src: STRING "fCombatSneakStaffMult"
void InitGameSetting_fCombatSneakStaffMult()
{
    GameSettingCollection::Register(&fCombatSneakStaffMult_f, 1.0f);
    atexit_f(SettingDestructor_fCombatSneakStaffMult);
}
}   // namespace f4m_1429c6f20

// @f4 0x1429c7030
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapcNumProjectiles''   tesobjectweapbridge.cxx:594
namespace f4m_1429c7040 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapcNumProjectiles;
void SettingDestructor_fPropModScaleWeapcNumProjectiles();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapcNumProjectiles"
void InitGameSetting_fPropModScaleWeapcNumProjectiles()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapcNumProjectiles, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapcNumProjectiles);
}
}   // namespace f4m_1429c7040

// @f4 0x1429c70a0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapeHitBehavior''   tesobjectweapbridge.cxx:544
namespace f4m_1429c70b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeHitBehavior;
void SettingDestructor_fPropModScaleWeapeHitBehavior();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapeHitBehavior"
void InitGameSetting_fPropModScaleWeapeHitBehavior()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeHitBehavior, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapeHitBehavior);
}
}   // namespace f4m_1429c70b0

// @f4 0x1429c7110
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapeSoundLevel''   tesobjectweapbridge.cxx:608
namespace f4m_1429c7120 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeSoundLevel;
void SettingDestructor_fPropModScaleWeapeSoundLevel();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapeSoundLevel"
void InitGameSetting_fPropModScaleWeapeSoundLevel()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeSoundLevel, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapeSoundLevel);
}
}   // namespace f4m_1429c7120

// @f4 0x1429c71f0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapeType''   tesobjectweapbridge.cxx:548
namespace f4m_1429c7200 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeType;
void SettingDestructor_fPropModScaleWeapeType();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapeType"
void InitGameSetting_fPropModScaleWeapeType()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeType, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapeType);
}
}   // namespace f4m_1429c7200

// @f4 0x1429c7260
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelBaseStability''   tesobjectweapbridge.cxx:588
namespace f4m_1429c7270 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelBaseStability;
void SettingDestructor_fPropModScaleWeapfAimModelBaseStability();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelBaseStability"
void InitGameSetting_fPropModScaleWeapfAimModelBaseStability()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelBaseStability);
}
}   // namespace f4m_1429c7270

// @f4 0x1429c72d0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelConeDecreasePerSec''   tesobjectweapbridge.cxx:576
namespace f4m_1429c72e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec;
void SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeDecreasePerSec"
void InitGameSetting_fPropModScaleWeapfAimModelConeDecreasePerSec()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_1429c72e0

// @f4 0x1429c7340
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelConeIncreasePerShot''   tesobjectweapbridge.cxx:575
namespace f4m_1429c7350 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot;
void SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeIncreasePerShot"
void InitGameSetting_fPropModScaleWeapfAimModelConeIncreasePerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_1429c7350

// @f4 0x1429c73b0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelConeIronSightsMultiplier''   tesobjectweapbridge.cxx:587
namespace f4m_1429c73c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier;
void SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeIronSightsMultiplier"
void InitGameSetting_fPropModScaleWeapfAimModelConeIronSightsMultiplier()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_1429c73c0

// @f4 0x1429c7420
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelConeSneakMultiplier''   tesobjectweapbridge.cxx:578
namespace f4m_1429c7430 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier;
void SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeSneakMultiplier"
void InitGameSetting_fPropModScaleWeapfAimModelConeSneakMultiplier()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_1429c7430

// @f4 0x1429c7490
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelMaxConeDegrees''   tesobjectweapbridge.cxx:574
namespace f4m_1429c74a0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees;
void SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelMaxConeDegrees"
void InitGameSetting_fPropModScaleWeapfAimModelMaxConeDegrees()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_1429c74a0

// @f4 0x1429c7570
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilArcDeg''   tesobjectweapbridge.cxx:585
namespace f4m_1429c7580 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilArcDeg"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilArcDeg()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_1429c7580

// @f4 0x1429c75e0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilArcRotateDeg''   tesobjectweapbridge.cxx:586
namespace f4m_1429c75f0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilArcRotateDeg"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilArcRotateDeg()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_1429c75f0

// @f4 0x1429c7650
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilDiminishSightsMult''   tesobjectweapbridge.cxx:580
namespace f4m_1429c7660 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSightsMult"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilDiminishSightsMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_1429c7660

// @f4 0x1429c76c0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilDiminishSpringForce''   tesobjectweapbridge.cxx:579
namespace f4m_1429c76d0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSpringForce"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilDiminishSpringForce()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_1429c76d0

// @f4 0x1429c7730
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilHipMult''   tesobjectweapbridge.cxx:583
namespace f4m_1429c7740 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilHipMult"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilHipMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_1429c7740

// @f4 0x1429c77a0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilMaxDegPerShot''   tesobjectweapbridge.cxx:581
namespace f4m_1429c77b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilMaxDegPerShot"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilMaxDegPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_1429c77b0

// @f4 0x1429c7810
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilMinDegPerShot''   tesobjectweapbridge.cxx:582
namespace f4m_1429c7820 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilMinDegPerShot"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilMinDegPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_1429c7820

// @f4 0x1429c7880
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAttackActionPointCost''   tesobjectweapbridge.cxx:613
namespace f4m_1429c7890 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackActionPointCost;
void SettingDestructor_fPropModScaleWeapfAttackActionPointCost();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackActionPointCost"
void InitGameSetting_fPropModScaleWeapfAttackActionPointCost()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAttackActionPointCost);
}
}   // namespace f4m_1429c7890

// @f4 0x1429c78f0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAttackDelaySec''   tesobjectweapbridge.cxx:539
namespace f4m_1429c7900 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackDelaySec;
void SettingDestructor_fPropModScaleWeapfAttackDelaySec();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackDelaySec"
void InitGameSetting_fPropModScaleWeapfAttackDelaySec()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackDelaySec, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAttackDelaySec);
}
}   // namespace f4m_1429c7900

// @f4 0x1429c7960
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAttackSeconds''   tesobjectweapbridge.cxx:612
namespace f4m_1429c7970 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackSeconds;
void SettingDestructor_fPropModScaleWeapfAttackSeconds();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackSeconds"
void InitGameSetting_fPropModScaleWeapfAttackSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackSeconds, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAttackSeconds);
}
}   // namespace f4m_1429c7970

// @f4 0x1429c79d0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfColorRemappingIndex''   tesobjectweapbridge.cxx:619
namespace f4m_1429c79e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfColorRemappingIndex;
void SettingDestructor_fPropModScaleWeapfColorRemappingIndex();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfColorRemappingIndex"
void InitGameSetting_fPropModScaleWeapfColorRemappingIndex()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfColorRemappingIndex);
}
}   // namespace f4m_1429c79e0

// @f4 0x1429c7a40
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfCriticalChargeBonus''   tesobjectweapbridge.cxx:543
namespace f4m_1429c7a50 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfCriticalChargeBonus;
void SettingDestructor_fPropModScaleWeapfCriticalChargeBonus();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfCriticalChargeBonus"
void InitGameSetting_fPropModScaleWeapfCriticalChargeBonus()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfCriticalChargeBonus);
}
}   // namespace f4m_1429c7a50

// @f4 0x1429c7ab0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfCriticalDamageMult''   tesobjectweapbridge.cxx:547
namespace f4m_1429c7ac0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfCriticalDamageMult;
void SettingDestructor_fPropModScaleWeapfCriticalDamageMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfCriticalDamageMult"
void InitGameSetting_fPropModScaleWeapfCriticalDamageMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfCriticalDamageMult);
}
}   // namespace f4m_1429c7ac0

// @f4 0x1429c7b90
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfFOVMult''   tesobjectweapbridge.cxx:590
namespace f4m_1429c7ba0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFOVMult;
void SettingDestructor_fPropModScaleWeapfFOVMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFOVMult"
void InitGameSetting_fPropModScaleWeapfFOVMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFOVMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfFOVMult);
}
}   // namespace f4m_1429c7ba0

// @f4 0x1429c7c00
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfFireSeconds''   tesobjectweapbridge.cxx:592
namespace f4m_1429c7c10 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFireSeconds;
void SettingDestructor_fPropModScaleWeapfFireSeconds();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFireSeconds"
void InitGameSetting_fPropModScaleWeapfFireSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFireSeconds, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfFireSeconds);
}
}   // namespace f4m_1429c7c10

// @f4 0x1429c7c70
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfFullPowerSeconds''   tesobjectweapbridge.cxx:614
namespace f4m_1429c7c80 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFullPowerSeconds;
void SettingDestructor_fPropModScaleWeapfFullPowerSeconds();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFullPowerSeconds"
void InitGameSetting_fPropModScaleWeapfFullPowerSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfFullPowerSeconds);
}
}   // namespace f4m_1429c7c80

// @f4 0x1429c7ce0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfMaxRange''   tesobjectweapbridge.cxx:538
namespace f4m_1429c7cf0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMaxRange;
void SettingDestructor_fPropModScaleWeapfMaxRange();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMaxRange"
void InitGameSetting_fPropModScaleWeapfMaxRange()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMaxRange, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfMaxRange);
}
}   // namespace f4m_1429c7cf0

// @f4 0x1429c7d50
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfMinPowerPerShot''   tesobjectweapbridge.cxx:615
namespace f4m_1429c7d60 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMinPowerPerShot;
void SettingDestructor_fPropModScaleWeapfMinPowerPerShot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMinPowerPerShot"
void InitGameSetting_fPropModScaleWeapfMinPowerPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfMinPowerPerShot);
}
}   // namespace f4m_1429c7d60

// @f4 0x1429c7dc0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfMinRange''   tesobjectweapbridge.cxx:537
namespace f4m_1429c7dd0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMinRange;
void SettingDestructor_fPropModScaleWeapfMinRange();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMinRange"
void InitGameSetting_fPropModScaleWeapfMinRange()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMinRange, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfMinRange);
}
}   // namespace f4m_1429c7dd0

// @f4 0x1429c7e30
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfOutOfRangeDamageMult''   tesobjectweapbridge.cxx:541
namespace f4m_1429c7e40 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult;
void SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfOutOfRangeDamageMult"
void InitGameSetting_fPropModScaleWeapfOutOfRangeDamageMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_1429c7e40

// @f4 0x1429c7ea0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfReach''   tesobjectweapbridge.cxx:536
namespace f4m_1429c7eb0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfReach;
void SettingDestructor_fPropModScaleWeapfReach();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfReach"
void InitGameSetting_fPropModScaleWeapfReach()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfReach, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfReach);
}
}   // namespace f4m_1429c7eb0

// @f4 0x1429c7f10
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfReloadSpeed''   tesobjectweapbridge.cxx:535
namespace f4m_1429c7f20 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfReloadSpeed;
void SettingDestructor_fPropModScaleWeapfReloadSpeed();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfReloadSpeed"
void InitGameSetting_fPropModScaleWeapfReloadSpeed()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfReloadSpeed, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfReloadSpeed);
}
}   // namespace f4m_1429c7f20

// @f4 0x1429c7ff0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfSightedTransitionSeconds''   tesobjectweapbridge.cxx:593
namespace f4m_1429c8000 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds;
void SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSightedTransitionSeconds"
void InitGameSetting_fPropModScaleWeapfSightedTransitionSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds);
}
}   // namespace f4m_1429c8000

// @f4 0x1429c8060
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfSoundLevelMult''   tesobjectweapbridge.cxx:610
namespace f4m_1429c8070 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSoundLevelMult;
void SettingDestructor_fPropModScaleWeapfSoundLevelMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSoundLevelMult"
void InitGameSetting_fPropModScaleWeapfSoundLevelMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSoundLevelMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfSoundLevelMult);
}
}   // namespace f4m_1429c8070

// @f4 0x1429c80d0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfSpeed''   tesobjectweapbridge.cxx:534
namespace f4m_1429c80e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSpeed;
void SettingDestructor_fPropModScaleWeapfSpeed();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSpeed"
void InitGameSetting_fPropModScaleWeapfSpeed()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSpeed, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfSpeed);
}
}   // namespace f4m_1429c80e0

// @f4 0x1429c8140
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfWeight''   tesobjectweapbridge.cxx:571
namespace f4m_1429c8150 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfWeight;
void SettingDestructor_fPropModScaleWeapfWeight();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfWeight"
void InitGameSetting_fPropModScaleWeapfWeight()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfWeight, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfWeight);
}
}   // namespace f4m_1429c8150

// @f4 0x1429c81b0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAmmo''   tesobjectweapbridge.cxx:604
namespace f4m_1429c81c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAmmo;
void SettingDestructor_fPropModScaleWeappAmmo();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAmmo"
void InitGameSetting_fPropModScaleWeappAmmo()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAmmo, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAmmo);
}
}   // namespace f4m_1429c81c0

// @f4 0x1429c8220
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAttackFailSound''   tesobjectweapbridge.cxx:598
namespace f4m_1429c8230 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackFailSound;
void SettingDestructor_fPropModScaleWeappAttackFailSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackFailSound"
void InitGameSetting_fPropModScaleWeappAttackFailSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackFailSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAttackFailSound);
}
}   // namespace f4m_1429c8230

// @f4 0x1429c8290
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAttackLoop''   tesobjectweapbridge.cxx:597
namespace f4m_1429c82a0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackLoop;
void SettingDestructor_fPropModScaleWeappAttackLoop();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackLoop"
void InitGameSetting_fPropModScaleWeappAttackLoop()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackLoop, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAttackLoop);
}
}   // namespace f4m_1429c82a0

// @f4 0x1429c8300
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAttackSound2D''   tesobjectweapbridge.cxx:596
namespace f4m_1429c8310 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackSound2D;
void SettingDestructor_fPropModScaleWeappAttackSound2D();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackSound2D"
void InitGameSetting_fPropModScaleWeappAttackSound2D()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackSound2D, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAttackSound2D);
}
}   // namespace f4m_1429c8310

// @f4 0x1429c8370
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAttackSound''   tesobjectweapbridge.cxx:595
namespace f4m_1429c8380 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackSound;
void SettingDestructor_fPropModScaleWeappAttackSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackSound"
void InitGameSetting_fPropModScaleWeappAttackSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAttackSound);
}
}   // namespace f4m_1429c8380

// @f4 0x1429c83e0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappEffect''   tesobjectweapbridge.cxx:607
namespace f4m_1429c83f0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEffect;
void SettingDestructor_fPropModScaleWeappEffect();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappEffect"
void InitGameSetting_fPropModScaleWeappEffect()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEffect, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappEffect);
}
}   // namespace f4m_1429c83f0

// @f4 0x1429c8450
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappEquipSlot''   tesobjectweapbridge.cxx:606
namespace f4m_1429c8460 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEquipSlot;
void SettingDestructor_fPropModScaleWeappEquipSlot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappEquipSlot"
void InitGameSetting_fPropModScaleWeappEquipSlot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEquipSlot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappEquipSlot);
}
}   // namespace f4m_1429c8460

// @f4 0x1429c84c0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappEquipSound''   tesobjectweapbridge.cxx:600
namespace f4m_1429c84d0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEquipSound;
void SettingDestructor_fPropModScaleWeappEquipSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappEquipSound"
void InitGameSetting_fPropModScaleWeappEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEquipSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappEquipSound);
}
}   // namespace f4m_1429c84d0

// @f4 0x1429c8530
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappFastEquipSound''   tesobjectweapbridge.cxx:602
namespace f4m_1429c8540 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappFastEquipSound;
void SettingDestructor_fPropModScaleWeappFastEquipSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappFastEquipSound"
void InitGameSetting_fPropModScaleWeappFastEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappFastEquipSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappFastEquipSound);
}
}   // namespace f4m_1429c8540

// @f4 0x1429c85a0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappIdleSound''   tesobjectweapbridge.cxx:599
namespace f4m_1429c85b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappIdleSound;
void SettingDestructor_fPropModScaleWeappIdleSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappIdleSound"
void InitGameSetting_fPropModScaleWeappIdleSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappIdleSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappIdleSound);
}
}   // namespace f4m_1429c85b0

// @f4 0x1429c8610
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappImpactDataSet''   tesobjectweapbridge.cxx:603
namespace f4m_1429c8620 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappImpactDataSet;
void SettingDestructor_fPropModScaleWeappImpactDataSet();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappImpactDataSet"
void InitGameSetting_fPropModScaleWeappImpactDataSet()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappImpactDataSet, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappImpactDataSet);
}
}   // namespace f4m_1429c8620

// @f4 0x1429c86f0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappUnEquipSound''   tesobjectweapbridge.cxx:601
namespace f4m_1429c8700 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappUnEquipSound;
void SettingDestructor_fPropModScaleWeappUnEquipSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappUnEquipSound"
void InitGameSetting_fPropModScaleWeappUnEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappUnEquipSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappUnEquipSound);
}
}   // namespace f4m_1429c8700

// @f4 0x1429c8760
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapuAimModelConeDecreaseDelayMs''   tesobjectweapbridge.cxx:577
namespace f4m_1429c8770 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs;
void SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapuAimModelConeDecreaseDelayMs"
void InitGameSetting_fPropModScaleWeapuAimModelConeDecreaseDelayMs()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_1429c8770

// @f4 0x1429c87d0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapuAimModelRecoilShotsForRunaway''   tesobjectweapbridge.cxx:584
namespace f4m_1429c87e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway;
void SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapuAimModelRecoilShotsForRunaway"
void InitGameSetting_fPropModScaleWeapuAimModelRecoilShotsForRunaway()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_1429c87e0

// @f4 0x1429c88b0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapusAmmoCapacity''   tesobjectweapbridge.cxx:546
namespace f4m_1429c88c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusAmmoCapacity;
void SettingDestructor_fPropModScaleWeapusAmmoCapacity();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapusAmmoCapacity"
void InitGameSetting_fPropModScaleWeapusAmmoCapacity()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusAmmoCapacity, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapusAmmoCapacity);
}
}   // namespace f4m_1429c88c0

// @f4 0x1429c8920
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapusAttackDamage''   tesobjectweapbridge.cxx:569
namespace f4m_1429c8930 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusAttackDamage;
void SettingDestructor_fPropModScaleWeapusAttackDamage();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapusAttackDamage"
void InitGameSetting_fPropModScaleWeapusAttackDamage()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusAttackDamage, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapusAttackDamage);
}
}   // namespace f4m_1429c8930

// @f4 0x1429c8990
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapusRank''   tesobjectweapbridge.cxx:545
namespace f4m_1429c89a0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusRank;
void SettingDestructor_fPropModScaleWeapusRank();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapusRank"
void InitGameSetting_fPropModScaleWeapusRank()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusRank, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapusRank);
}
}   // namespace f4m_1429c89a0

// @f4 0x1429c8b90
// `dynamic initializer for 'fStaggerDaggerAR''   tesobjectweap.cpp:2209
namespace f4m_1429c8ba0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fStaggerDaggerAR_f;
void SettingDestructor_fStaggerDaggerAR();
int atexit_f(void (*apFunc)());

// src: STRING "fStaggerDaggerAR"
void InitGameSetting_fStaggerDaggerAR()
{
    GameSettingCollection::Register(&fStaggerDaggerAR_f, 5.0f);
    atexit_f(SettingDestructor_fStaggerDaggerAR);
}
}   // namespace f4m_1429c8ba0

// @f4 0x1429c8c00
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapEnchantment''   tesobjectweapbridge.cxx:609
namespace f4m_1429c8c10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapEnchantment[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapEnchantment();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapEnchantment; registers the game setting and its exit handler.
int RegisterSPropModNameWeapEnchantment() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapEnchantment);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapEnchantment);
}
}   // namespace f4m_1429c8c10

// @f4 0x1429c8c60
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapcAccuracyBonus''   tesobjectweapbridge.cxx:611
namespace f4m_1429c8c70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapcAccuracyBonus[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapcAccuracyBonus();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapcAccuracyBonus; registers the game setting and its exit handler.
int RegisterSPropModNameWeapcAccuracyBonus() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapcAccuracyBonus);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapcAccuracyBonus);
}
}   // namespace f4m_1429c8c70

// @f4 0x1429c8cc0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapcNumProjectiles''   tesobjectweapbridge.cxx:594
namespace f4m_1429c8cd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapcNumProjectiles[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapcNumProjectiles();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapcNumProjectiles; registers the game setting and its exit handler.
int RegisterSPropModNameWeapcNumProjectiles() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapcNumProjectiles);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapcNumProjectiles);
}
}   // namespace f4m_1429c8cd0

// @f4 0x1429c8d20
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapeHitBehavior''   tesobjectweapbridge.cxx:544
namespace f4m_1429c8d30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeHitBehavior[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapeHitBehavior();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapeHitBehavior; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeHitBehavior() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapeHitBehavior);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapeHitBehavior);
}
}   // namespace f4m_1429c8d30

// @f4 0x1429c8d80
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapeSoundLevel''   tesobjectweapbridge.cxx:608
namespace f4m_1429c8d90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeSoundLevel[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapeSoundLevel();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapeSoundLevel; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeSoundLevel() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapeSoundLevel);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapeSoundLevel);
}
}   // namespace f4m_1429c8d90

// @f4 0x1429c8de0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapeStaggerValue''   tesobjectweapbridge.cxx:618
namespace f4m_1429c8df0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeStaggerValue[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapeStaggerValue();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapeStaggerValue; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeStaggerValue() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapeStaggerValue);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapeStaggerValue);
}
}   // namespace f4m_1429c8df0

// @f4 0x1429c8e40
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapeType''   tesobjectweapbridge.cxx:548
namespace f4m_1429c8e50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeType[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapeType();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapeType; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeType() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapeType);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapeType);
}
}   // namespace f4m_1429c8e50

// @f4 0x1429c8ea0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelBaseStability''   tesobjectweapbridge.cxx:588
namespace f4m_1429c8eb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelBaseStability[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelBaseStability();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelBaseStability; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelBaseStability() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelBaseStability);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelBaseStability);
}
}   // namespace f4m_1429c8eb0

// @f4 0x1429c8f00
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelConeDecreasePerSec''   tesobjectweapbridge.cxx:576
namespace f4m_1429c8f10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelConeDecreasePerSec();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelConeDecreasePerSec; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeDecreasePerSec() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_1429c8f10

// @f4 0x1429c8f60
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelConeIncreasePerShot''   tesobjectweapbridge.cxx:575
namespace f4m_1429c8f70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelConeIncreasePerShot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelConeIncreasePerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeIncreasePerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_1429c8f70

// @f4 0x1429c8fc0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelConeIronSightsMultiplier''   tesobjectweapbridge.cxx:587
namespace f4m_1429c8fd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelConeIronSightsMultiplier();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelConeIronSightsMultiplier; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeIronSightsMultiplier() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_1429c8fd0

// @f4 0x1429c9020
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelConeSneakMultiplier''   tesobjectweapbridge.cxx:578
namespace f4m_1429c9030 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelConeSneakMultiplier();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelConeSneakMultiplier; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeSneakMultiplier() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_1429c9030

// @f4 0x1429c9080
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelMaxConeDegrees''   tesobjectweapbridge.cxx:574
namespace f4m_1429c9090 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelMaxConeDegrees();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelMaxConeDegrees; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelMaxConeDegrees() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_1429c9090

// @f4 0x1429c90e0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelMinConeDegrees''   tesobjectweapbridge.cxx:573
namespace f4m_1429c90f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelMinConeDegrees();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelMinConeDegrees; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelMinConeDegrees() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelMinConeDegrees);
}
}   // namespace f4m_1429c90f0

// @f4 0x1429c9140
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilArcDeg''   tesobjectweapbridge.cxx:585
namespace f4m_1429c9150 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilArcDeg();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilArcDeg; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilArcDeg() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_1429c9150

// @f4 0x1429c91a0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilArcRotateDeg''   tesobjectweapbridge.cxx:586
namespace f4m_1429c91b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilArcRotateDeg();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilArcRotateDeg; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilArcRotateDeg() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_1429c91b0

// @f4 0x1429c9200
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilDiminishSightsMult''   tesobjectweapbridge.cxx:580
namespace f4m_1429c9210 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilDiminishSightsMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilDiminishSightsMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilDiminishSightsMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_1429c9210

// @f4 0x1429c9260
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilDiminishSpringForce''   tesobjectweapbridge.cxx:579
namespace f4m_1429c9270 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilDiminishSpringForce();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilDiminishSpringForce; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilDiminishSpringForce() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_1429c9270

// @f4 0x1429c92c0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilHipMult''   tesobjectweapbridge.cxx:583
namespace f4m_1429c92d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilHipMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilHipMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilHipMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_1429c92d0

// @f4 0x1429c9320
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilMaxDegPerShot''   tesobjectweapbridge.cxx:581
namespace f4m_1429c9330 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilMaxDegPerShot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilMaxDegPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilMaxDegPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_1429c9330

// @f4 0x1429c9380
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilMinDegPerShot''   tesobjectweapbridge.cxx:582
namespace f4m_1429c9390 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilMinDegPerShot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilMinDegPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilMinDegPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_1429c9390

// @f4 0x1429c93e0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAttackActionPointCost''   tesobjectweapbridge.cxx:613
namespace f4m_1429c93f0 {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* SettingT_pCollection;
extern Registration WeaponProperties_sPropModNameWeapfAttackActionPointCost;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAttackActionPointCost();
void atexit_f(void (*cleanup)());

void WeaponProperties_init_sPropModNameWeapfAttackActionPointCost()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);
    etMemContextS = previousContext;
    atexit_f(WeaponProperties_destroy_sPropModNameWeapfAttackActionPointCost);
}
}   // namespace f4m_1429c93f0

// @f4 0x1429c9440
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAttackDelaySec''   tesobjectweapbridge.cxx:539
namespace f4m_1429c9450 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAttackDelaySec[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAttackDelaySec();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAttackDelaySec; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAttackDelaySec() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAttackDelaySec);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAttackDelaySec);
}
}   // namespace f4m_1429c9450

// @f4 0x1429c94a0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAttackSeconds''   tesobjectweapbridge.cxx:612
namespace f4m_1429c94b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAttackSeconds[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAttackSeconds();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAttackSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAttackSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAttackSeconds);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAttackSeconds);
}
}   // namespace f4m_1429c94b0

// @f4 0x1429c9500
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfColorRemappingIndex''   tesobjectweapbridge.cxx:619
namespace f4m_1429c9510 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfColorRemappingIndex[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfColorRemappingIndex();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfColorRemappingIndex; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfColorRemappingIndex() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfColorRemappingIndex);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfColorRemappingIndex);
}
}   // namespace f4m_1429c9510

// @f4 0x1429c9560
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfCriticalChargeBonus''   tesobjectweapbridge.cxx:543
namespace f4m_1429c9570 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfCriticalChargeBonus[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfCriticalChargeBonus();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfCriticalChargeBonus; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfCriticalChargeBonus() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfCriticalChargeBonus);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfCriticalChargeBonus);
}
}   // namespace f4m_1429c9570

// @f4 0x1429c95c0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfCriticalDamageMult''   tesobjectweapbridge.cxx:547
namespace f4m_1429c95d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfCriticalDamageMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfCriticalDamageMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfCriticalDamageMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfCriticalDamageMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfCriticalDamageMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfCriticalDamageMult);
}
}   // namespace f4m_1429c95d0

// @f4 0x1429c9620
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfDamageToWeaponMult''   tesobjectweapbridge.cxx:540
namespace f4m_1429c9630 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfDamageToWeaponMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfDamageToWeaponMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfDamageToWeaponMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfDamageToWeaponMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfDamageToWeaponMult);
}
}   // namespace f4m_1429c9630

// @f4 0x1429c9680
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfFOVMult''   tesobjectweapbridge.cxx:590
namespace f4m_1429c9690 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFOVMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfFOVMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfFOVMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFOVMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfFOVMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfFOVMult);
}
}   // namespace f4m_1429c9690

// @f4 0x1429c96e0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfFireSeconds''   tesobjectweapbridge.cxx:592
namespace f4m_1429c96f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFireSeconds[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfFireSeconds();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfFireSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFireSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfFireSeconds);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfFireSeconds);
}
}   // namespace f4m_1429c96f0

// @f4 0x1429c9740
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfFullPowerSeconds''   tesobjectweapbridge.cxx:614
namespace f4m_1429c9750 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFullPowerSeconds[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfFullPowerSeconds();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfFullPowerSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFullPowerSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfFullPowerSeconds);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfFullPowerSeconds);
}
}   // namespace f4m_1429c9750

// @f4 0x1429c97a0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfMaxRange''   tesobjectweapbridge.cxx:538
namespace f4m_1429c97b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMaxRange[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfMaxRange();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfMaxRange; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMaxRange() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfMaxRange);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfMaxRange);
}
}   // namespace f4m_1429c97b0

// @f4 0x1429c9800
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfMinPowerPerShot''   tesobjectweapbridge.cxx:615
namespace f4m_1429c9810 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMinPowerPerShot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfMinPowerPerShot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfMinPowerPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMinPowerPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfMinPowerPerShot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfMinPowerPerShot);
}
}   // namespace f4m_1429c9810

// @f4 0x1429c9860
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfMinRange''   tesobjectweapbridge.cxx:537
namespace f4m_1429c9870 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMinRange[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfMinRange();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfMinRange; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMinRange() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfMinRange);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfMinRange);
}
}   // namespace f4m_1429c9870

// @f4 0x1429c98c0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfOutOfRangeDamageMult''   tesobjectweapbridge.cxx:541
namespace f4m_1429c98d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfOutOfRangeDamageMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfOutOfRangeDamageMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfOutOfRangeDamageMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_1429c98d0

// @f4 0x1429c9920
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfReach''   tesobjectweapbridge.cxx:536
namespace f4m_1429c9930 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfReach[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfReach();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfReach; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfReach() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfReach);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfReach);
}
}   // namespace f4m_1429c9930

// @f4 0x1429c9980
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfReloadSpeed''   tesobjectweapbridge.cxx:535
namespace f4m_1429c9990 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfReloadSpeed[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfReloadSpeed();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfReloadSpeed; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfReloadSpeed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfReloadSpeed);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfReloadSpeed);
}
}   // namespace f4m_1429c9990

// @f4 0x1429c99e0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfSecondaryDamage''   tesobjectweapbridge.cxx:542
namespace f4m_1429c99f0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection;   // the GameSettingCollection singleton
extern Setting WeaponProperties_sPropModNameWeapfSecondaryDamage;   // GameSetting "sPropModNameWeapfSecondaryDamage"
void SettingT_InitCollection();   // creates the GameSettingCollection singleton on first use
void WeaponProperties_destroy_sPropModNameWeapfSecondaryDamage();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "sPropModNameWeapfSecondaryDamage": registers it with the GameSettingCollection.
// src: STRING "sPropModNameWeapfSecondaryDamage" (the key of the setting at WeaponProperties_sPropModNameWeapfSecondaryDamage)
void InitGameSetting_sPropModNameWeapfSecondaryDamage()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&WeaponProperties_sPropModNameWeapfSecondaryDamage);
    etMemContextS = uiSaved;
    atexit_f(WeaponProperties_destroy_sPropModNameWeapfSecondaryDamage);
}
}   // namespace f4m_1429c99f0

// @f4 0x1429c9a40
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfSightedTransitionSeconds''   tesobjectweapbridge.cxx:593
namespace f4m_1429c9a50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSightedTransitionSeconds[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfSightedTransitionSeconds();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfSightedTransitionSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSightedTransitionSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfSightedTransitionSeconds);
}
}   // namespace f4m_1429c9a50

// @f4 0x1429c9aa0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfSoundLevelMult''   tesobjectweapbridge.cxx:610
namespace f4m_1429c9ab0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSoundLevelMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfSoundLevelMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfSoundLevelMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSoundLevelMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfSoundLevelMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfSoundLevelMult);
}
}   // namespace f4m_1429c9ab0

// @f4 0x1429c9b00
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfSpeed''   tesobjectweapbridge.cxx:534
namespace f4m_1429c9b10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSpeed[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfSpeed();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfSpeed; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSpeed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfSpeed);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfSpeed);
}
}   // namespace f4m_1429c9b10

// @f4 0x1429c9b60
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfWeight''   tesobjectweapbridge.cxx:571
namespace f4m_1429c9b70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfWeight[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfWeight();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfWeight; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfWeight() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfWeight);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfWeight);
}
}   // namespace f4m_1429c9b70

// @f4 0x1429c9bc0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAmmo''   tesobjectweapbridge.cxx:604
namespace f4m_1429c9bd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAmmo[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAmmo();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAmmo; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAmmo() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAmmo);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAmmo);
}
}   // namespace f4m_1429c9bd0

// @f4 0x1429c9c20
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAttackFailSound''   tesobjectweapbridge.cxx:598
namespace f4m_1429c9c30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackFailSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAttackFailSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAttackFailSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackFailSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAttackFailSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAttackFailSound);
}
}   // namespace f4m_1429c9c30

// @f4 0x1429c9c80
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAttackLoop''   tesobjectweapbridge.cxx:597
namespace f4m_1429c9c90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackLoop[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAttackLoop();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAttackLoop; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackLoop() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAttackLoop);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAttackLoop);
}
}   // namespace f4m_1429c9c90

// @f4 0x1429c9ce0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAttackSound2D''   tesobjectweapbridge.cxx:596
namespace f4m_1429c9cf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackSound2D[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAttackSound2D();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAttackSound2D; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackSound2D() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAttackSound2D);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAttackSound2D);
}
}   // namespace f4m_1429c9cf0

// @f4 0x1429c9d40
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAttackSound''   tesobjectweapbridge.cxx:595
namespace f4m_1429c9d50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAttackSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAttackSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAttackSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAttackSound);
}
}   // namespace f4m_1429c9d50

// @f4 0x1429c9da0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappEffect''   tesobjectweapbridge.cxx:607
namespace f4m_1429c9db0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEffect[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappEffect();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappEffect; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEffect() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappEffect);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappEffect);
}
}   // namespace f4m_1429c9db0

// @f4 0x1429c9e00
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappEquipSlot''   tesobjectweapbridge.cxx:606
namespace f4m_1429c9e10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEquipSlot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappEquipSlot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappEquipSlot; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEquipSlot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappEquipSlot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappEquipSlot);
}
}   // namespace f4m_1429c9e10

// @f4 0x1429c9e60
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappEquipSound''   tesobjectweapbridge.cxx:600
namespace f4m_1429c9e70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEquipSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappEquipSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappEquipSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappEquipSound);
}
}   // namespace f4m_1429c9e70

// @f4 0x1429c9ec0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappFastEquipSound''   tesobjectweapbridge.cxx:602
namespace f4m_1429c9ed0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappFastEquipSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappFastEquipSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappFastEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappFastEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappFastEquipSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappFastEquipSound);
}
}   // namespace f4m_1429c9ed0

// @f4 0x1429c9f20
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappIdleSound''   tesobjectweapbridge.cxx:599
namespace f4m_1429c9f30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappIdleSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappIdleSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappIdleSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappIdleSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappIdleSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappIdleSound);
}
}   // namespace f4m_1429c9f30

// @f4 0x1429c9f80
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappImpactDataSet''   tesobjectweapbridge.cxx:603
namespace f4m_1429c9f90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappImpactDataSet[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappImpactDataSet();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappImpactDataSet; registers the game setting and its exit handler.
int RegisterSPropModNameWeappImpactDataSet() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappImpactDataSet);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappImpactDataSet);
}
}   // namespace f4m_1429c9f90

// @f4 0x1429c9fe0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappNPCAddAmmoList''   tesobjectweapbridge.cxx:605
namespace f4m_1429c9ff0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappNPCAddAmmoList[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappNPCAddAmmoList();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappNPCAddAmmoList; registers the game setting and its exit handler.
int RegisterSPropModNameWeappNPCAddAmmoList() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappNPCAddAmmoList);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappNPCAddAmmoList);
}
}   // namespace f4m_1429c9ff0

// @f4 0x1429ca040
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappUnEquipSound''   tesobjectweapbridge.cxx:601
namespace f4m_1429ca050 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappUnEquipSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappUnEquipSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappUnEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappUnEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappUnEquipSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappUnEquipSound);
}
}   // namespace f4m_1429ca050

// @f4 0x1429ca0a0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapuAimModelConeDecreaseDelayMs''   tesobjectweapbridge.cxx:577
namespace f4m_1429ca0b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapuAimModelConeDecreaseDelayMs();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapuAimModelConeDecreaseDelayMs; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuAimModelConeDecreaseDelayMs() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_1429ca0b0

// @f4 0x1429ca100
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapuAimModelRecoilShotsForRunaway''   tesobjectweapbridge.cxx:584
namespace f4m_1429ca110 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapuAimModelRecoilShotsForRunaway();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapuAimModelRecoilShotsForRunaway; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuAimModelRecoilShotsForRunaway() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_1429ca110

// @f4 0x1429ca160
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapuiValue''   tesobjectweapbridge.cxx:570
namespace f4m_1429ca170 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuiValue[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapuiValue();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapuiValue; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuiValue() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapuiValue);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapuiValue);
}
}   // namespace f4m_1429ca170

// @f4 0x1429ca1c0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapusAmmoCapacity''   tesobjectweapbridge.cxx:546
namespace f4m_1429ca1d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusAmmoCapacity[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapusAmmoCapacity();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapusAmmoCapacity; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusAmmoCapacity() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapusAmmoCapacity);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapusAmmoCapacity);
}
}   // namespace f4m_1429ca1d0

// @f4 0x1429ca220
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapusAttackDamage''   tesobjectweapbridge.cxx:569
namespace f4m_1429ca230 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusAttackDamage[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapusAttackDamage();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapusAttackDamage; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusAttackDamage() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapusAttackDamage);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapusAttackDamage);
}
}   // namespace f4m_1429ca230

// @f4 0x1429ca280
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapusRank''   tesobjectweapbridge.cxx:545
namespace f4m_1429ca290 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusRank[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapusRank();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapusRank; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusRank() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapusRank);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapusRank);
}
}   // namespace f4m_1429ca290

// @f4 0x142b65840
// `dynamic atexit destructor for 'f3PArrowTiltUpAngle''
namespace f4m_142b65850 {
// vftable of SettingT<INISettingCollection>  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a930[];
// the f3PArrowTiltUpAngle INI setting object  // src: PDB 1.10.155
extern unsigned __int64 f3PArrowTiltUpAngle_f;
// SettingT<INISettingCollection>::pCollection  // src: PDB 1.10.155
extern unsigned __int64 SettingT_pCollection_2;

extern void SettingT_InitCollection_2();         // SettingT<INISettingCollection>::InitCollection
extern void Setting_dtor(void *);   // Setting::~Setting

// A settings entry; only the slots the destructor calls are named.
struct Setting
{
	virtual void Unk_00();                  // 0x00
	virtual void Unk_01();                  // 0x08
	virtual void Remove(Setting *setting);  // 0x10
};

// atexit destructor for f3PArrowTiltUpAngle: restores the base vftable, drops the
// setting from the INI collection and runs the base destructor.
void destroy_f3PArrowTiltUpAngle()
{
	*(const void **)&f3PArrowTiltUpAngle_f = DAT_142c4a930;
	SettingT_InitCollection_2();
	((Setting *)SettingT_pCollection_2)->Remove((Setting *)&f3PArrowTiltUpAngle_f);
	Setting_dtor(&f3PArrowTiltUpAngle_f);
}
}   // namespace f4m_142b65850

// @f4 0x142b65b40
// `dynamic atexit destructor for 'fCombatSneakStaffMult''
namespace f4m_142b65b50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fCombatSneakStaffMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fCombatSneakStaffMult_f;

void SettingDestructor_fCombatSneakStaffMult()
{
    fCombatSneakStaffMult_f = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&fCombatSneakStaffMult_f);

    Setting_dtor(&fCombatSneakStaffMult_f);
}
}   // namespace f4m_142b65b50

// @f4 0x142b65b80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapcAccuracyBonus''
namespace f4m_142b65b90 {
struct GameSetting
{
    const void* vtable;
};

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern GameSetting WeaponProperties_fPropModScaleWeapcAccuracyBonus;
extern GameSettings* SettingT_pCollection;
extern const void* DAT_142c4a918;

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void WeaponProperties_destroy_fPropModScaleWeapcAccuracyBonus()
{
    WeaponProperties_fPropModScaleWeapcAccuracyBonus.vtable = &DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapcAccuracyBonus);
    return Setting_dtor(&WeaponProperties_fPropModScaleWeapcAccuracyBonus);
}
}   // namespace f4m_142b65b90

// @f4 0x142b65bc0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapcNumProjectiles''
namespace f4m_142b65bd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapcNumProjectiles" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapcNumProjectiles;

void SettingDestructor_fPropModScaleWeapcNumProjectiles()
{
    WeaponProperties_fPropModScaleWeapcNumProjectiles = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapcNumProjectiles);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapcNumProjectiles);
}
}   // namespace f4m_142b65bd0

// @f4 0x142b65c00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapeHitBehavior''
namespace f4m_142b65c10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapeHitBehavior" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeHitBehavior;

void SettingDestructor_fPropModScaleWeapeHitBehavior()
{
    WeaponProperties_fPropModScaleWeapeHitBehavior = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeHitBehavior);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeHitBehavior);
}
}   // namespace f4m_142b65c10

// @f4 0x142b65c40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapeSoundLevel''
namespace f4m_142b65c50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapeSoundLevel" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeSoundLevel;

void SettingDestructor_fPropModScaleWeapeSoundLevel()
{
    WeaponProperties_fPropModScaleWeapeSoundLevel = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeSoundLevel);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeSoundLevel);
}
}   // namespace f4m_142b65c50

// @f4 0x142b65c80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapeStaggerValue''
namespace f4m_142b65c90 {
class GameSettingCollection;

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* SettingT_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> WeaponProperties_fPropModScaleWeapeStaggerValue;

// At-exit destructor of a game setting.
void WeaponProperties_destroy_fPropModScaleWeapeStaggerValue()
{
    WeaponProperties_fPropModScaleWeapeStaggerValue.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b65c90

// @f4 0x142b65cc0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapeType''
namespace f4m_142b65cd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapeType" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeType;

void SettingDestructor_fPropModScaleWeapeType()
{
    WeaponProperties_fPropModScaleWeapeType = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeType);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeType);
}
}   // namespace f4m_142b65cd0

// @f4 0x142b65d00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelBaseStability''
namespace f4m_142b65d10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelBaseStability" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelBaseStability;

void SettingDestructor_fPropModScaleWeapfAimModelBaseStability()
{
    WeaponProperties_fPropModScaleWeapfAimModelBaseStability = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability);
}
}   // namespace f4m_142b65d10

// @f4 0x142b65d40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelConeDecreasePerSec''
namespace f4m_142b65d50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeDecreasePerSec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec;

void SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_142b65d50

// @f4 0x142b65d80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelConeIncreasePerShot''
namespace f4m_142b65d90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeIncreasePerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot;

void SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_142b65d90

// @f4 0x142b65dc0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelConeIronSightsMultiplier''
namespace f4m_142b65dd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeIronSightsMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier;

void SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_142b65dd0

// @f4 0x142b65e00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelConeSneakMultiplier''
namespace f4m_142b65e10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeSneakMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier;

void SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_142b65e10

// @f4 0x142b65e40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelMaxConeDegrees''
namespace f4m_142b65e50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelMaxConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees;

void SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees()
{
    WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_142b65e50

// @f4 0x142b65e80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelMinConeDegrees''
namespace f4m_142b65e90 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_fPropModScaleWeapfAimModelMinConeDegrees()
{
    WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
}
}   // namespace f4m_142b65e90

// @f4 0x142b65ec0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilArcDeg''
namespace f4m_142b65ed0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilArcDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_142b65ed0

// @f4 0x142b65f00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilArcRotateDeg''
namespace f4m_142b65f10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilArcRotateDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_142b65f10

// @f4 0x142b65f40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilDiminishSightsMult''
namespace f4m_142b65f50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSightsMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_142b65f50

// @f4 0x142b65f80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilDiminishSpringForce''
namespace f4m_142b65f90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSpringForce" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_142b65f90

// @f4 0x142b65fc0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilHipMult''
namespace f4m_142b65fd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilHipMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_142b65fd0

// @f4 0x142b66000
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilMaxDegPerShot''
namespace f4m_142b66010 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilMaxDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_142b66010

// @f4 0x142b66040
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilMinDegPerShot''
namespace f4m_142b66050 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilMinDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_142b66050

// @f4 0x142b66080
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAttackActionPointCost''
namespace f4m_142b66090 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAttackActionPointCost" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackActionPointCost;

void SettingDestructor_fPropModScaleWeapfAttackActionPointCost()
{
    WeaponProperties_fPropModScaleWeapfAttackActionPointCost = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost);
}
}   // namespace f4m_142b66090

// @f4 0x142b660c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAttackDelaySec''
namespace f4m_142b660d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAttackDelaySec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackDelaySec;

void SettingDestructor_fPropModScaleWeapfAttackDelaySec()
{
    WeaponProperties_fPropModScaleWeapfAttackDelaySec = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackDelaySec);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackDelaySec);
}
}   // namespace f4m_142b660d0

// @f4 0x142b66100
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAttackSeconds''
namespace f4m_142b66110 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAttackSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackSeconds;

void SettingDestructor_fPropModScaleWeapfAttackSeconds()
{
    WeaponProperties_fPropModScaleWeapfAttackSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackSeconds);
}
}   // namespace f4m_142b66110

// @f4 0x142b66140
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfColorRemappingIndex''
namespace f4m_142b66150 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfColorRemappingIndex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfColorRemappingIndex;

void SettingDestructor_fPropModScaleWeapfColorRemappingIndex()
{
    WeaponProperties_fPropModScaleWeapfColorRemappingIndex = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex);
}
}   // namespace f4m_142b66150

// @f4 0x142b66180
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfCriticalChargeBonus''
namespace f4m_142b66190 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfCriticalChargeBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfCriticalChargeBonus;

void SettingDestructor_fPropModScaleWeapfCriticalChargeBonus()
{
    WeaponProperties_fPropModScaleWeapfCriticalChargeBonus = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus);
}
}   // namespace f4m_142b66190

// @f4 0x142b661c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfCriticalDamageMult''
namespace f4m_142b661d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfCriticalDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfCriticalDamageMult;

void SettingDestructor_fPropModScaleWeapfCriticalDamageMult()
{
    WeaponProperties_fPropModScaleWeapfCriticalDamageMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult);
}
}   // namespace f4m_142b661d0

// @f4 0x142b66200
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfDamageToWeaponMult''
namespace f4m_142b66210 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfDamageToWeaponMult;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_fPropModScaleWeapfDamageToWeaponMult()
{
    WeaponProperties_fPropModScaleWeapfDamageToWeaponMult.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
}
}   // namespace f4m_142b66210

// @f4 0x142b66240
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfFOVMult''
namespace f4m_142b66250 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfFOVMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFOVMult;

void SettingDestructor_fPropModScaleWeapfFOVMult()
{
    WeaponProperties_fPropModScaleWeapfFOVMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFOVMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFOVMult);
}
}   // namespace f4m_142b66250

// @f4 0x142b66280
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfFireSeconds''
namespace f4m_142b66290 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfFireSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFireSeconds;

void SettingDestructor_fPropModScaleWeapfFireSeconds()
{
    WeaponProperties_fPropModScaleWeapfFireSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFireSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFireSeconds);
}
}   // namespace f4m_142b66290

// @f4 0x142b662c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfFullPowerSeconds''
namespace f4m_142b662d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfFullPowerSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFullPowerSeconds;

void SettingDestructor_fPropModScaleWeapfFullPowerSeconds()
{
    WeaponProperties_fPropModScaleWeapfFullPowerSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds);
}
}   // namespace f4m_142b662d0

// @f4 0x142b66300
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfMaxRange''
namespace f4m_142b66310 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfMaxRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMaxRange;

void SettingDestructor_fPropModScaleWeapfMaxRange()
{
    WeaponProperties_fPropModScaleWeapfMaxRange = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMaxRange);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMaxRange);
}
}   // namespace f4m_142b66310

// @f4 0x142b66340
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfMinPowerPerShot''
namespace f4m_142b66350 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfMinPowerPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMinPowerPerShot;

void SettingDestructor_fPropModScaleWeapfMinPowerPerShot()
{
    WeaponProperties_fPropModScaleWeapfMinPowerPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot);
}
}   // namespace f4m_142b66350

// @f4 0x142b66380
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfMinRange''
namespace f4m_142b66390 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfMinRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMinRange;

void SettingDestructor_fPropModScaleWeapfMinRange()
{
    WeaponProperties_fPropModScaleWeapfMinRange = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMinRange);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMinRange);
}
}   // namespace f4m_142b66390

// @f4 0x142b663c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfOutOfRangeDamageMult''
namespace f4m_142b663d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfOutOfRangeDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult;

void SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult()
{
    WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_142b663d0

// @f4 0x142b66400
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfReach''
namespace f4m_142b66410 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfReach" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfReach;

void SettingDestructor_fPropModScaleWeapfReach()
{
    WeaponProperties_fPropModScaleWeapfReach = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfReach);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfReach);
}
}   // namespace f4m_142b66410

// @f4 0x142b66440
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfReloadSpeed''
namespace f4m_142b66450 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfReloadSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfReloadSpeed;

void SettingDestructor_fPropModScaleWeapfReloadSpeed()
{
    WeaponProperties_fPropModScaleWeapfReloadSpeed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfReloadSpeed);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfReloadSpeed);
}
}   // namespace f4m_142b66450

// @f4 0x142b66480
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfSecondaryDamage''
namespace f4m_142b66490 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfSecondaryDamage;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_fPropModScaleWeapfSecondaryDamage()
{
    WeaponProperties_fPropModScaleWeapfSecondaryDamage.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSecondaryDamage);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSecondaryDamage);
}
}   // namespace f4m_142b66490

// @f4 0x142b664c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfSightedTransitionSeconds''
namespace f4m_142b664d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfSightedTransitionSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds;

void SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds()
{
    WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds);
}
}   // namespace f4m_142b664d0

// @f4 0x142b66500
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfSoundLevelMult''
namespace f4m_142b66510 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfSoundLevelMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSoundLevelMult;

void SettingDestructor_fPropModScaleWeapfSoundLevelMult()
{
    WeaponProperties_fPropModScaleWeapfSoundLevelMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSoundLevelMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSoundLevelMult);
}
}   // namespace f4m_142b66510

// @f4 0x142b66540
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfSpeed''
namespace f4m_142b66550 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSpeed;

void SettingDestructor_fPropModScaleWeapfSpeed()
{
    WeaponProperties_fPropModScaleWeapfSpeed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSpeed);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSpeed);
}
}   // namespace f4m_142b66550

// @f4 0x142b66580
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfWeight''
namespace f4m_142b66590 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfWeight" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfWeight;

void SettingDestructor_fPropModScaleWeapfWeight()
{
    WeaponProperties_fPropModScaleWeapfWeight = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfWeight);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfWeight);
}
}   // namespace f4m_142b66590

// @f4 0x142b665c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAmmo''
namespace f4m_142b665d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAmmo" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAmmo;

void SettingDestructor_fPropModScaleWeappAmmo()
{
    WeaponProperties_fPropModScaleWeappAmmo = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAmmo);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAmmo);
}
}   // namespace f4m_142b665d0

// @f4 0x142b66600
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAttackFailSound''
namespace f4m_142b66610 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAttackFailSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackFailSound;

void SettingDestructor_fPropModScaleWeappAttackFailSound()
{
    WeaponProperties_fPropModScaleWeappAttackFailSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackFailSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackFailSound);
}
}   // namespace f4m_142b66610

// @f4 0x142b66640
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAttackLoop''
namespace f4m_142b66650 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAttackLoop" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackLoop;

void SettingDestructor_fPropModScaleWeappAttackLoop()
{
    WeaponProperties_fPropModScaleWeappAttackLoop = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackLoop);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackLoop);
}
}   // namespace f4m_142b66650

// @f4 0x142b66680
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAttackSound2D''
namespace f4m_142b66690 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAttackSound2D" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackSound2D;

void SettingDestructor_fPropModScaleWeappAttackSound2D()
{
    WeaponProperties_fPropModScaleWeappAttackSound2D = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackSound2D);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackSound2D);
}
}   // namespace f4m_142b66690

// @f4 0x142b666c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAttackSound''
namespace f4m_142b666d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAttackSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackSound;

void SettingDestructor_fPropModScaleWeappAttackSound()
{
    WeaponProperties_fPropModScaleWeappAttackSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackSound);
}
}   // namespace f4m_142b666d0

// @f4 0x142b66700
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappEffect''
namespace f4m_142b66710 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappEffect" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEffect;

void SettingDestructor_fPropModScaleWeappEffect()
{
    WeaponProperties_fPropModScaleWeappEffect = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEffect);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEffect);
}
}   // namespace f4m_142b66710

// @f4 0x142b66740
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappEquipSlot''
namespace f4m_142b66750 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappEquipSlot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEquipSlot;

void SettingDestructor_fPropModScaleWeappEquipSlot()
{
    WeaponProperties_fPropModScaleWeappEquipSlot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEquipSlot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEquipSlot);
}
}   // namespace f4m_142b66750

// @f4 0x142b66780
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappEquipSound''
namespace f4m_142b66790 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEquipSound;

void SettingDestructor_fPropModScaleWeappEquipSound()
{
    WeaponProperties_fPropModScaleWeappEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEquipSound);
}
}   // namespace f4m_142b66790

// @f4 0x142b667c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappFastEquipSound''
namespace f4m_142b667d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappFastEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappFastEquipSound;

void SettingDestructor_fPropModScaleWeappFastEquipSound()
{
    WeaponProperties_fPropModScaleWeappFastEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappFastEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappFastEquipSound);
}
}   // namespace f4m_142b667d0

// @f4 0x142b66800
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappIdleSound''
namespace f4m_142b66810 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappIdleSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappIdleSound;

void SettingDestructor_fPropModScaleWeappIdleSound()
{
    WeaponProperties_fPropModScaleWeappIdleSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappIdleSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappIdleSound);
}
}   // namespace f4m_142b66810

// @f4 0x142b66840
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappImpactDataSet''
namespace f4m_142b66850 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappImpactDataSet" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappImpactDataSet;

void SettingDestructor_fPropModScaleWeappImpactDataSet()
{
    WeaponProperties_fPropModScaleWeappImpactDataSet = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappImpactDataSet);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappImpactDataSet);
}
}   // namespace f4m_142b66850

// @f4 0x142b66880
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappNPCAddAmmoList''
namespace f4m_142b66890 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeappNPCAddAmmoList;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_fPropModScaleWeappNPCAddAmmoList()
{
    WeaponProperties_fPropModScaleWeappNPCAddAmmoList.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
    Setting_dtor(&WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
}
}   // namespace f4m_142b66890

// @f4 0x142b668c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappUnEquipSound''
namespace f4m_142b668d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappUnEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappUnEquipSound;

void SettingDestructor_fPropModScaleWeappUnEquipSound()
{
    WeaponProperties_fPropModScaleWeappUnEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappUnEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappUnEquipSound);
}
}   // namespace f4m_142b668d0

// @f4 0x142b66900
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapuAimModelConeDecreaseDelayMs''
namespace f4m_142b66910 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapuAimModelConeDecreaseDelayMs" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs;

void SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs()
{
    WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_142b66910

// @f4 0x142b66940
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapuAimModelRecoilShotsForRunaway''
namespace f4m_142b66950 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapuAimModelRecoilShotsForRunaway" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway;

void SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway()
{
    WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_142b66950

// @f4 0x142b66980
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapuiValue''
namespace f4m_142b66990 {
class GameSettingCollection;

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* SettingT_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> WeaponProperties_fPropModScaleWeapuiValue;

// At-exit destructor of a game setting.
void WeaponProperties_destroy_fPropModScaleWeapuiValue()
{
    WeaponProperties_fPropModScaleWeapuiValue.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b66990

// @f4 0x142b669c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapusAmmoCapacity''
namespace f4m_142b669d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapusAmmoCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusAmmoCapacity;

void SettingDestructor_fPropModScaleWeapusAmmoCapacity()
{
    WeaponProperties_fPropModScaleWeapusAmmoCapacity = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusAmmoCapacity);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusAmmoCapacity);
}
}   // namespace f4m_142b669d0

// @f4 0x142b66a00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapusAttackDamage''
namespace f4m_142b66a10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapusAttackDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusAttackDamage;

void SettingDestructor_fPropModScaleWeapusAttackDamage()
{
    WeaponProperties_fPropModScaleWeapusAttackDamage = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusAttackDamage);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusAttackDamage);
}
}   // namespace f4m_142b66a10

// @f4 0x142b66a40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapusRank''
namespace f4m_142b66a50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapusRank" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusRank;

void SettingDestructor_fPropModScaleWeapusRank()
{
    WeaponProperties_fPropModScaleWeapusRank = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusRank);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusRank);
}
}   // namespace f4m_142b66a50

// @f4 0x142b66b40
// `dynamic atexit destructor for 'fStaggerDaggerAR''
namespace f4m_142b66b50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fStaggerDaggerAR" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fStaggerDaggerAR_f;

void SettingDestructor_fStaggerDaggerAR()
{
    fStaggerDaggerAR_f = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&fStaggerDaggerAR_f);

    Setting_dtor(&fStaggerDaggerAR_f);
}
}   // namespace f4m_142b66b50

// @f4 0x142b66b80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapEnchantment''
namespace f4m_142b66b90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapEnchantment" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapEnchantment;

void SettingDestructor_sPropModNameWeapEnchantment()
{
    WeaponProperties_sPropModNameWeapEnchantment = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapEnchantment);

    Setting_dtor(&WeaponProperties_sPropModNameWeapEnchantment);
}
}   // namespace f4m_142b66b90

// @f4 0x142b66bc0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapcAccuracyBonus''
namespace f4m_142b66bd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapcAccuracyBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapcAccuracyBonus;

void SettingDestructor_sPropModNameWeapcAccuracyBonus()
{
    WeaponProperties_sPropModNameWeapcAccuracyBonus = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapcAccuracyBonus);

    Setting_dtor(&WeaponProperties_sPropModNameWeapcAccuracyBonus);
}
}   // namespace f4m_142b66bd0

// @f4 0x142b66c00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapcNumProjectiles''
namespace f4m_142b66c10 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeapcNumProjectiles;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeapcNumProjectiles()
{
    WeaponProperties_sPropModNameWeapcNumProjectiles.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapcNumProjectiles);
    Setting_dtor(&WeaponProperties_sPropModNameWeapcNumProjectiles);
}
}   // namespace f4m_142b66c10

// @f4 0x142b66c40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapeHitBehavior''
namespace f4m_142b66c50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapeHitBehavior" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeHitBehavior;

void SettingDestructor_sPropModNameWeapeHitBehavior()
{
    WeaponProperties_sPropModNameWeapeHitBehavior = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapeHitBehavior);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeHitBehavior);
}
}   // namespace f4m_142b66c50

// @f4 0x142b66c80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapeSoundLevel''
namespace f4m_142b66c90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapeSoundLevel" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeSoundLevel;

void SettingDestructor_sPropModNameWeapeSoundLevel()
{
    WeaponProperties_sPropModNameWeapeSoundLevel = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapeSoundLevel);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeSoundLevel);
}
}   // namespace f4m_142b66c90

// @f4 0x142b66cc0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapeStaggerValue''
namespace f4m_142b66cd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapeStaggerValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeStaggerValue;

void SettingDestructor_sPropModNameWeapeStaggerValue()
{
    WeaponProperties_sPropModNameWeapeStaggerValue = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapeStaggerValue);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeStaggerValue);
}
}   // namespace f4m_142b66cd0

// @f4 0x142b66d00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapeType''
namespace f4m_142b66d10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapeType" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeType;

void SettingDestructor_sPropModNameWeapeType()
{
    WeaponProperties_sPropModNameWeapeType = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapeType);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeType);
}
}   // namespace f4m_142b66d10

// @f4 0x142b66d40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelBaseStability''
namespace f4m_142b66d50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelBaseStability" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelBaseStability;

void SettingDestructor_sPropModNameWeapfAimModelBaseStability()
{
    WeaponProperties_sPropModNameWeapfAimModelBaseStability = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelBaseStability);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelBaseStability);
}
}   // namespace f4m_142b66d50

// @f4 0x142b66d80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelConeDecreasePerSec''
namespace f4m_142b66d90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeDecreasePerSec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec;

void SettingDestructor_sPropModNameWeapfAimModelConeDecreasePerSec()
{
    WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_142b66d90

// @f4 0x142b66dc0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelConeIncreasePerShot''
namespace f4m_142b66dd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeIncreasePerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot;

void SettingDestructor_sPropModNameWeapfAimModelConeIncreasePerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_142b66dd0

// @f4 0x142b66e00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelConeIronSightsMultiplier''
namespace f4m_142b66e10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeIronSightsMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier;

void SettingDestructor_sPropModNameWeapfAimModelConeIronSightsMultiplier()
{
    WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_142b66e10

// @f4 0x142b66e40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelConeSneakMultiplier''
namespace f4m_142b66e50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeSneakMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier;

void SettingDestructor_sPropModNameWeapfAimModelConeSneakMultiplier()
{
    WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_142b66e50

// @f4 0x142b66e80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelMaxConeDegrees''
namespace f4m_142b66e90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelMaxConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees;

void SettingDestructor_sPropModNameWeapfAimModelMaxConeDegrees()
{
    WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_142b66e90

// @f4 0x142b66ec0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelMinConeDegrees''
namespace f4m_142b66ed0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelMinConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees;

void SettingDestructor_sPropModNameWeapfAimModelMinConeDegrees()
{
    WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);
}
}   // namespace f4m_142b66ed0

// @f4 0x142b66f00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilArcDeg''
namespace f4m_142b66f10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilArcDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg;

void SettingDestructor_sPropModNameWeapfAimModelRecoilArcDeg()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_142b66f10

// @f4 0x142b66f40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilArcRotateDeg''
namespace f4m_142b66f50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilArcRotateDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg;

void SettingDestructor_sPropModNameWeapfAimModelRecoilArcRotateDeg()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_142b66f50

// @f4 0x142b66f80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilDiminishSightsMult''
namespace f4m_142b66f90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilDiminishSightsMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult;

void SettingDestructor_sPropModNameWeapfAimModelRecoilDiminishSightsMult()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_142b66f90

// @f4 0x142b66fc0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilDiminishSpringForce''
namespace f4m_142b66fd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilDiminishSpringForce" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce;

void SettingDestructor_sPropModNameWeapfAimModelRecoilDiminishSpringForce()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_142b66fd0

// @f4 0x142b67000
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilHipMult''
namespace f4m_142b67010 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilHipMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult;

void SettingDestructor_sPropModNameWeapfAimModelRecoilHipMult()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_142b67010

// @f4 0x142b67040
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilMaxDegPerShot''
namespace f4m_142b67050 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilMaxDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot;

void SettingDestructor_sPropModNameWeapfAimModelRecoilMaxDegPerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_142b67050

// @f4 0x142b67080
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilMinDegPerShot''
namespace f4m_142b67090 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilMinDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot;

void SettingDestructor_sPropModNameWeapfAimModelRecoilMinDegPerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_142b67090

// @f4 0x142b670c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAttackActionPointCost''
namespace f4m_142b670d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAttackActionPointCost" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackActionPointCost;

void SettingDestructor_sPropModNameWeapfAttackActionPointCost()
{
    WeaponProperties_sPropModNameWeapfAttackActionPointCost = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);
}
}   // namespace f4m_142b670d0

// @f4 0x142b67100
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAttackDelaySec''
namespace f4m_142b67110 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAttackDelaySec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackDelaySec;

void SettingDestructor_sPropModNameWeapfAttackDelaySec()
{
    WeaponProperties_sPropModNameWeapfAttackDelaySec = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackDelaySec);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackDelaySec);
}
}   // namespace f4m_142b67110

// @f4 0x142b67140
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAttackSeconds''
namespace f4m_142b67150 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAttackSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackSeconds;

void SettingDestructor_sPropModNameWeapfAttackSeconds()
{
    WeaponProperties_sPropModNameWeapfAttackSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackSeconds);
}
}   // namespace f4m_142b67150

// @f4 0x142b67180
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfColorRemappingIndex''
namespace f4m_142b67190 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfColorRemappingIndex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfColorRemappingIndex;

void SettingDestructor_sPropModNameWeapfColorRemappingIndex()
{
    WeaponProperties_sPropModNameWeapfColorRemappingIndex = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfColorRemappingIndex);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfColorRemappingIndex);
}
}   // namespace f4m_142b67190

// @f4 0x142b671c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfCriticalChargeBonus''
namespace f4m_142b671d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfCriticalChargeBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfCriticalChargeBonus;

void SettingDestructor_sPropModNameWeapfCriticalChargeBonus()
{
    WeaponProperties_sPropModNameWeapfCriticalChargeBonus = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfCriticalChargeBonus);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfCriticalChargeBonus);
}
}   // namespace f4m_142b671d0

// @f4 0x142b67200
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfCriticalDamageMult''
namespace f4m_142b67210 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfCriticalDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfCriticalDamageMult;

void SettingDestructor_sPropModNameWeapfCriticalDamageMult()
{
    WeaponProperties_sPropModNameWeapfCriticalDamageMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfCriticalDamageMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfCriticalDamageMult);
}
}   // namespace f4m_142b67210

// @f4 0x142b67240
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfDamageToWeaponMult''
namespace f4m_142b67250 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeapfDamageToWeaponMult;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeapfDamageToWeaponMult()
{
    WeaponProperties_sPropModNameWeapfDamageToWeaponMult.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
    Setting_dtor(&WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
}
}   // namespace f4m_142b67250

// @f4 0x142b67280
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfFOVMult''
namespace f4m_142b67290 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfFOVMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFOVMult;

void SettingDestructor_sPropModNameWeapfFOVMult()
{
    WeaponProperties_sPropModNameWeapfFOVMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFOVMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFOVMult);
}
}   // namespace f4m_142b67290

// @f4 0x142b672c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfFireSeconds''
namespace f4m_142b672d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfFireSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFireSeconds;

void SettingDestructor_sPropModNameWeapfFireSeconds()
{
    WeaponProperties_sPropModNameWeapfFireSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFireSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFireSeconds);
}
}   // namespace f4m_142b672d0

// @f4 0x142b67300
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfFullPowerSeconds''
namespace f4m_142b67310 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfFullPowerSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFullPowerSeconds;

void SettingDestructor_sPropModNameWeapfFullPowerSeconds()
{
    WeaponProperties_sPropModNameWeapfFullPowerSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFullPowerSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFullPowerSeconds);
}
}   // namespace f4m_142b67310

// @f4 0x142b67340
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfMaxRange''
namespace f4m_142b67350 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfMaxRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMaxRange;

void SettingDestructor_sPropModNameWeapfMaxRange()
{
    WeaponProperties_sPropModNameWeapfMaxRange = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMaxRange);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMaxRange);
}
}   // namespace f4m_142b67350

// @f4 0x142b67380
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfMinPowerPerShot''
namespace f4m_142b67390 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfMinPowerPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMinPowerPerShot;

void SettingDestructor_sPropModNameWeapfMinPowerPerShot()
{
    WeaponProperties_sPropModNameWeapfMinPowerPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMinPowerPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMinPowerPerShot);
}
}   // namespace f4m_142b67390

// @f4 0x142b673c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfMinRange''
namespace f4m_142b673d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfMinRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMinRange;

void SettingDestructor_sPropModNameWeapfMinRange()
{
    WeaponProperties_sPropModNameWeapfMinRange = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMinRange);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMinRange);
}
}   // namespace f4m_142b673d0

// @f4 0x142b67400
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfOutOfRangeDamageMult''
namespace f4m_142b67410 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfOutOfRangeDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult;

void SettingDestructor_sPropModNameWeapfOutOfRangeDamageMult()
{
    WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_142b67410

// @f4 0x142b67440
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfReach''
namespace f4m_142b67450 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfReach" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfReach;

void SettingDestructor_sPropModNameWeapfReach()
{
    WeaponProperties_sPropModNameWeapfReach = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfReach);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfReach);
}
}   // namespace f4m_142b67450

// @f4 0x142b67480
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfReloadSpeed''
namespace f4m_142b67490 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfReloadSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfReloadSpeed;

void SettingDestructor_sPropModNameWeapfReloadSpeed()
{
    WeaponProperties_sPropModNameWeapfReloadSpeed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfReloadSpeed);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfReloadSpeed);
}
}   // namespace f4m_142b67490

// @f4 0x142b674c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfSecondaryDamage''
namespace f4m_142b674d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfSecondaryDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSecondaryDamage;

void SettingDestructor_sPropModNameWeapfSecondaryDamage()
{
    WeaponProperties_sPropModNameWeapfSecondaryDamage = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSecondaryDamage);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSecondaryDamage);
}
}   // namespace f4m_142b674d0

// @f4 0x142b67500
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfSightedTransitionSeconds''
namespace f4m_142b67510 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfSightedTransitionSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSightedTransitionSeconds;

void SettingDestructor_sPropModNameWeapfSightedTransitionSeconds()
{
    WeaponProperties_sPropModNameWeapfSightedTransitionSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);
}
}   // namespace f4m_142b67510

// @f4 0x142b67540
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfSoundLevelMult''
namespace f4m_142b67550 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfSoundLevelMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSoundLevelMult;

void SettingDestructor_sPropModNameWeapfSoundLevelMult()
{
    WeaponProperties_sPropModNameWeapfSoundLevelMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSoundLevelMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSoundLevelMult);
}
}   // namespace f4m_142b67550

// @f4 0x142b67580
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfSpeed''
namespace f4m_142b67590 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSpeed;

void SettingDestructor_sPropModNameWeapfSpeed()
{
    WeaponProperties_sPropModNameWeapfSpeed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSpeed);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSpeed);
}
}   // namespace f4m_142b67590

// @f4 0x142b675c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfWeight''
namespace f4m_142b675d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfWeight" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfWeight;

void SettingDestructor_sPropModNameWeapfWeight()
{
    WeaponProperties_sPropModNameWeapfWeight = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfWeight);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfWeight);
}
}   // namespace f4m_142b675d0

// @f4 0x142b67600
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAmmo''
namespace f4m_142b67610 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAmmo;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeappAmmo()
{
    WeaponProperties_sPropModNameWeappAmmo.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAmmo);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAmmo);
}
}   // namespace f4m_142b67610

// @f4 0x142b67640
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAttackFailSound''
namespace f4m_142b67650 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackFailSound;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeappAttackFailSound()
{
    WeaponProperties_sPropModNameWeappAttackFailSound.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackFailSound);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackFailSound);
}
}   // namespace f4m_142b67650

// @f4 0x142b67680
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAttackLoop''
namespace f4m_142b67690 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackLoop;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeappAttackLoop()
{
    WeaponProperties_sPropModNameWeappAttackLoop.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackLoop);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackLoop);
}
}   // namespace f4m_142b67690

// @f4 0x142b676c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAttackSound2D''
namespace f4m_142b676d0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackSound2D;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeappAttackSound2D()
{
    WeaponProperties_sPropModNameWeappAttackSound2D.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackSound2D);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackSound2D);
}
}   // namespace f4m_142b676d0

// @f4 0x142b67700
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAttackSound''
namespace f4m_142b67710 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappAttackSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappAttackSound;

void SettingDestructor_sPropModNameWeappAttackSound()
{
    WeaponProperties_sPropModNameWeappAttackSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackSound);
}
}   // namespace f4m_142b67710

// @f4 0x142b67740
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappEffect''
namespace f4m_142b67750 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappEffect" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEffect;

void SettingDestructor_sPropModNameWeappEffect()
{
    WeaponProperties_sPropModNameWeappEffect = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappEffect);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEffect);
}
}   // namespace f4m_142b67750

// @f4 0x142b67780
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappEquipSlot''
namespace f4m_142b67790 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappEquipSlot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEquipSlot;

void SettingDestructor_sPropModNameWeappEquipSlot()
{
    WeaponProperties_sPropModNameWeappEquipSlot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappEquipSlot);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEquipSlot);
}
}   // namespace f4m_142b67790

// @f4 0x142b677c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappEquipSound''
namespace f4m_142b677d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEquipSound;

void SettingDestructor_sPropModNameWeappEquipSound()
{
    WeaponProperties_sPropModNameWeappEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEquipSound);
}
}   // namespace f4m_142b677d0

// @f4 0x142b67800
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappFastEquipSound''
namespace f4m_142b67810 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappFastEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappFastEquipSound;

void SettingDestructor_sPropModNameWeappFastEquipSound()
{
    WeaponProperties_sPropModNameWeappFastEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappFastEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappFastEquipSound);
}
}   // namespace f4m_142b67810

// @f4 0x142b67840
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappIdleSound''
namespace f4m_142b67850 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappIdleSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappIdleSound;

void SettingDestructor_sPropModNameWeappIdleSound()
{
    WeaponProperties_sPropModNameWeappIdleSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappIdleSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappIdleSound);
}
}   // namespace f4m_142b67850

// @f4 0x142b67880
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappImpactDataSet''
namespace f4m_142b67890 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappImpactDataSet" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappImpactDataSet;

void SettingDestructor_sPropModNameWeappImpactDataSet()
{
    WeaponProperties_sPropModNameWeappImpactDataSet = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappImpactDataSet);

    Setting_dtor(&WeaponProperties_sPropModNameWeappImpactDataSet);
}
}   // namespace f4m_142b67890

// @f4 0x142b678c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappNPCAddAmmoList''
namespace f4m_142b678d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappNPCAddAmmoList" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappNPCAddAmmoList;

void SettingDestructor_sPropModNameWeappNPCAddAmmoList()
{
    WeaponProperties_sPropModNameWeappNPCAddAmmoList = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappNPCAddAmmoList);

    Setting_dtor(&WeaponProperties_sPropModNameWeappNPCAddAmmoList);
}
}   // namespace f4m_142b678d0

// @f4 0x142b67900
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappUnEquipSound''
namespace f4m_142b67910 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappUnEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappUnEquipSound;

void SettingDestructor_sPropModNameWeappUnEquipSound()
{
    WeaponProperties_sPropModNameWeappUnEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappUnEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappUnEquipSound);
}
}   // namespace f4m_142b67910

// @f4 0x142b67940
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapuAimModelConeDecreaseDelayMs''
namespace f4m_142b67950 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapuAimModelConeDecreaseDelayMs" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs;

void SettingDestructor_sPropModNameWeapuAimModelConeDecreaseDelayMs()
{
    WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_142b67950

// @f4 0x142b67980
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapuAimModelRecoilShotsForRunaway''
namespace f4m_142b67990 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapuAimModelRecoilShotsForRunaway" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway;

void SettingDestructor_sPropModNameWeapuAimModelRecoilShotsForRunaway()
{
    WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_142b67990

// @f4 0x142b679c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapuiValue''
namespace f4m_142b679d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapuiValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuiValue;

void SettingDestructor_sPropModNameWeapuiValue()
{
    WeaponProperties_sPropModNameWeapuiValue = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapuiValue);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuiValue);
}
}   // namespace f4m_142b679d0

// @f4 0x142b67a00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapusAmmoCapacity''
namespace f4m_142b67a10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapusAmmoCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusAmmoCapacity;

void SettingDestructor_sPropModNameWeapusAmmoCapacity()
{
    WeaponProperties_sPropModNameWeapusAmmoCapacity = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapusAmmoCapacity);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusAmmoCapacity);
}
}   // namespace f4m_142b67a10

// @f4 0x142b67a40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapusAttackDamage''
namespace f4m_142b67a50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapusAttackDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusAttackDamage;

void SettingDestructor_sPropModNameWeapusAttackDamage()
{
    WeaponProperties_sPropModNameWeapusAttackDamage = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapusAttackDamage);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusAttackDamage);
}
}   // namespace f4m_142b67a50

// @f4 0x142b67a80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapusRank''
namespace f4m_142b67a90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapusRank" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusRank;

void SettingDestructor_sPropModNameWeapusRank()
{
    WeaponProperties_sPropModNameWeapusRank = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapusRank);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusRank);
}
}   // namespace f4m_142b67a90
