#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include "Setting.h"
#include <intrin.h>

// @f4 0x140665b20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140665b30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140665b30

// @f4 0x140665b70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140665b80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140665b80

// @f4 0x140665be0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140665bf0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140665bf0

// @f4 0x140665c40
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140665c50 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140665c50;

class Checker_140665c50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140665c50* a_item);  // 20
};

struct Callback_140665c50 {
    bool*              result;   // 00
    Checker_140665c50* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140665c50* a_item);
};

uint32_t Callback_140665c50::lambda_8070c6ed_op_call(void* a_key, Item_140665c50* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140665c50

// @f4 0x140665c80
// MagicFormulas::GetMagicEffectCost   magicformulas.cpp:270
namespace f4m_140665c90 {
extern "C" float powf_f(float base, float exponent);
extern "C" float DAT_142c48d60;
extern "C" float DAT_14372d340;
extern "C" float DAT_14372d358;
extern "C" float DAT_14372de38;
extern "C" float DAT_14372d370;

extern "C" float MagicFormulas_GetMagicEffectCost(float a, int b, int c, float d, bool f, bool e)
{
    float one = DAT_142c48d60;
    float x7 = static_cast<float>(b);
    x7 = x7 * DAT_14372d340;
    if (!(x7 > one)) {
        x7 = one;
    }
    float x3 = d;
    if (!(x3 > one)) {
        x3 = one;
    }
    float x0;
    if (!e && c >= 1) {
        x0 = static_cast<float>(c) * DAT_14372d358;
    } else {
        x0 = one;
    }
    float x1 = DAT_14372de38;
    x0 = powf_f(x0 * x3, x1);
    x7 = x7 * a;
    x0 = x0 * x7;
    float x6 = one;
    if (f) {
        x6 = DAT_14372d370;
    }
    return x6 * x0;
}
}   // namespace f4m_140665c90

// @f4 0x140665d40
// MagicFormulas::AdjustMagicSpellCost   magicformulas.cpp:290
namespace f4m_140665d50 {
extern "C" float powf(float value, float exponent);

extern float DAT_142c48d60;
extern float DAT_14372d388;
extern float DAT_14372d3a0;
extern float DAT_14372d3b8;
extern float DAT_14372d3d0;
extern float DAT_14372de50;
extern float DAT_14372de68;

struct Node_140665d50
{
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
    virtual bool unk50(); 
};

float MagicFormulas_AdjustMagicSpellCost(Node_140665d50* node, float value, int count)
{
    int clamped = count > 0 ? count : 0;
    float scaledCount = (float)clamped;

    if (node != 0 && node->unk50())
    {
        float probability = powf(DAT_14372d3b8 * scaledCount, DAT_14372de68);
        float adjustedValue = DAT_14372d3d0 * value;
        return (DAT_142c48d60 - probability) * adjustedValue;
    }
    else
    {
        float probability = powf(DAT_14372d388 * scaledCount, DAT_14372de50);
        float adjustedValue = DAT_14372d3a0 * value;
        return (DAT_142c48d60 - probability) * adjustedValue;
    }
}
}   // namespace f4m_140665d50

// @f4 0x140665de0
// MagicFormulas::GetEnchantmentCharge   magicformulas.cpp:313
namespace f4m_140665df0 {
extern "C" float DAT_14372d400;
extern "C" float DAT_14372d3e8;

float MagicFormulas_GetEnchantmentCharge(float scalar)
{
    float multiplier = DAT_14372d400;
    float offset = DAT_14372d3e8;
    
    float result = (scalar * multiplier) + offset;
    
    return result;
}
}   // namespace f4m_140665df0

// @f4 0x140665e00
// MagicFormulas::CheckExplosionStrength   magicformulas.cpp:326
namespace f4m_140665e10 {
extern float DAT_142c48d60;
extern float DAT_14372d568;
extern float DAT_14372d550;
extern float DAT_14372d580;

float MagicFormulas_CheckExplosionStrength(int a, int b, float c, int d)
{
    float factor = DAT_142c48d60;
    if (b > 0) {
        float fb = (float)b;
        float ratio = c / fb;
        factor -= ratio * ratio;
    }
    float result = DAT_14372d568 * factor * (float)a;
    result += DAT_14372d550;
    result -= (float)d * DAT_14372d580;
    return result;
}
}   // namespace f4m_140665e10

// @f4 0x140665e60
// MagicFormulas::CalcMagickaReturn   magicformulas.cpp:358
namespace f4m_140665e70 {
extern volatile float DAT_142c4b198;
extern float DAT_14372d718;
extern float DAT_14372d700;
// src: PC_PDB_2019 0x140665e70
float MagicFormulas_CalcMagickaReturn(int aiWillpower, int aiStuntedMagicka, float afMaxMagicka)
{
    if (aiStuntedMagicka > 0) return 0.0f;
    float scaled = afMaxMagicka * DAT_142c4b198;
    return (static_cast<float>(aiWillpower) * DAT_14372d718 + DAT_14372d700) * scaled;

}
}   // namespace f4m_140665e70

// @f4 0x140665ea0
// MagicFormulas::GetWortcraftChance   magicformulas.cpp:368
namespace f4m_140665eb0 {
extern float DAT_14372d730;
extern float DAT_14372d748;

float MagicFormulas_GetWortcraftChance(int first, int second, int third)
{
    float firstValue = (float)first;
    float secondValue = (float)second;
    float thirdValue = (float)third;
    return thirdValue * DAT_14372d730 + firstValue + secondValue * DAT_14372d748;
}
}   // namespace f4m_140665eb0

// @f4 0x140665ee0
// MagicFormulas::GetWortcraftEffectStrength   magicformulas.cpp:383
namespace f4m_140665ef0 {
extern "C" float DAT_14372d790;
extern "C" float DAT_14372d7a8;

extern "C" float MagicFormulas_GetWortcraftEffectStrength(float scalar)
{
    float multiplier = DAT_14372d790;
    float scale = DAT_14372d7a8;
    
    float result = (scalar * multiplier) * scale;
    
    return result;
}
}   // namespace f4m_140665ef0

// @f4 0x140665f00
// MagicFormulas::CalcWortcraftDuration   magicformulas.cpp:396
namespace f4m_140665f10 {
// truncates a float toward zero
int MagicFormulas_CalcWortcraftDuration(float value)
{
    return (int)value;
}
}   // namespace f4m_140665f10

// @f4 0x140665f50
// MagicFormulas::CalcConstantEffectEnchantmentDrain   magicformulas.cpp:416
namespace f4m_140665f60 {
extern "C" float DAT_14372d430;
extern "C" float DAT_14372d418;

float MagicFormulas_CalcConstantEffectEnchantmentDrain(float scalar)
{
    float multiplier = DAT_14372d430;
    float offset = DAT_14372d418;
    
    float result = (scalar * multiplier) + offset;
    
    return result;
}
}   // namespace f4m_140665f60

// @f4 0x140665fb0
// MagicFormulas::CalcDiseaseTransferChance   magicformulas.cpp:436
namespace f4m_140665fc0 {
extern const float DAT_14372db08;
extern const float DAT_14372daf0;

// Maps a 0-100 rating (clamped at 100) linearly: the lower the rating, the larger the result.
float MagicFormulas_CalcDiseaseTransferChance(int32_t rating) {
    int32_t clamped = rating < 100 ? rating : 100;
    return static_cast<float>(100 - clamped) * DAT_14372db08 + DAT_14372daf0;
}
}   // namespace f4m_140665fc0

// @f4 0x140665fe0
// MagicFormulas::CalcAccumulatingModifierEffectRate   magicformulas.cpp:490
namespace f4m_140665ff0 {
uint64_t BSTSingletonImplicit_QInstance();

extern float DAT_14372e1b0;
extern float DAT_14372e1e0;
extern float DAT_14372e1c8;

float MagicFormulas_CalcAccumulatingModifierEffectRate(uint64_t arg1, float arg2, float arg3)
{
    const float value1 = DAT_14372e1b0;
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x270);
    if (!(arg1 != value3)) {
        const float value4 = DAT_14372e1e0;
        const float value5 = DAT_14372e1c8;
        return (((value4 * arg3) + value5) * arg2);
    }
    return value1;
}
}   // namespace f4m_140665ff0

// @f4 0x140666050
// MagicFormulas::CalcActiveEffectMagnitude   magicformulas.cpp:461
namespace f4m_140666060 {
// MagicFormulas_CalcActiveEffectMagnitude: power-curve falloff: scales a_value by a_scale * (distance / range)^exponent,
// with distance clamped at zero. At or beyond the range the value is returned unchanged; a
// negative exponent at a positive distance yields the largest float of the value's sign.

extern float DAT_142c48d68;
extern float DAT_142c4b1f4;

float MagicFormulas_CalcActiveEffectMagnitude(float a_value, float a_distance, float a_range, float a_scale, float a_exponent)
{
    if (!(a_distance >= 0.0f)) {
        a_distance = 0.0f;
    }
    if (!(a_distance >= a_range)) {
        if (a_distance > 0.0f && !(a_exponent >= 0.0f)) {
            return a_value > 0.0f ? DAT_142c48d68 : DAT_142c4b1f4;
        }
        a_value *= powf(a_distance / a_range, a_exponent) * a_scale;
    }
    return a_value;
}
}   // namespace f4m_140666060

// @f4 0x1406660f0
// MagicFormulas::CalcDualCastingTime   magicformulas.cpp:510
namespace f4m_140666100 {
extern float DAT_14372e210;
extern float DAT_14372e1f8;

float MagicFormulas_CalcDualCastingTime(float input, float value)
{
    return DAT_14372e210 * value + DAT_14372e1f8;
}
}   // namespace f4m_140666100

// @f4 0x140666110
// MagicFormulas::CalcDualCastingEffectivenessMult   magicformulas.cpp:521
namespace f4m_140666120 {
extern float DAT_14372e240;
extern float DAT_14372e228;

float MagicFormulas_CalcDualCastingEffectivenessMult(float input, float value)
{
    return DAT_14372e240 * value + DAT_14372e228;
}
}   // namespace f4m_140666120

// @f4 0x140666130
// MagicFormulas::CalcDualCastCost   magicformulas.cpp:532
namespace f4m_140666140 {
extern const float DAT_14372e270;  // scale (1.5)
extern const float DAT_14372e258;  // offset (0.0)

// Linear curve using the shared scale and offset constants.
struct LinearCurve
{
    float MagicFormulas_CalcDualCastCost(float input) const;
};

// Evaluates the curve at the input.
float LinearCurve::MagicFormulas_CalcDualCastCost(float input) const
{
    return DAT_14372e270 * input + DAT_14372e258;
}
}   // namespace f4m_140666140

// @f4 0x140666150
// MagicFormulas::GetActorSoulLevel   magicformulas.cpp:542
namespace f4m_140666160 {
// The soul level for an actor level against the four threshold settings: 5 for a grand soul (or when asked for
// one), then 4, 3, 2 and 1 down to the lowest threshold.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 Settings.h (SETTING_VALUE)
union SETTING_VALUE
{
    int8_t c;
    bool b;
    float f;
    uint8_t h;
    int32_t i;
    char* s;
    uint32_t u;
    uint32_t r;
    uint32_t a;
};

// src: RTTI (Setting), members and getters after CommonLibF4 Settings.h
class Setting
{
public:
    virtual ~Setting();

    float GetFloat() const { return _value.f; }
    uint32_t GetUInt() const { return _value.u; }

    SETTING_VALUE _value;   // 08
    const char* _key;       // 10
};

extern Setting iGrandSoulActorLevel_f;
extern Setting iGreaterSoulActorLevel_f;
extern Setting iCommonSoulActorLevel_f;
extern Setting iLesserSoulActorLevel_f;

int32_t MagicFormulas_GetActorSoulLevel(uint32_t actorLevel, bool grandSoul)
{
    if (grandSoul || actorLevel >= iGrandSoulActorLevel_f.GetUInt())
        return 5;
    if (actorLevel >= iGreaterSoulActorLevel_f.GetUInt())
        return 4;
    if (actorLevel >= iCommonSoulActorLevel_f.GetUInt())
        return 3;
    return actorLevel < iLesserSoulActorLevel_f.GetUInt() ? 1 : 2;
}
}   // namespace f4m_140666160

// @f4 0x140666190
// MagicFormulas::CalcMaxPlayerRunes   magicformulas.cpp:563
namespace f4m_1406661a0 {
uint64_t BGSEntryPoint_HandleEntryPoint(uint32_t, uint64_t, uint64_t);

extern uint32_t DAT_14372e288;
extern uint64_t pPlayer;

uint32_t MagicFormulas_CalcMaxPlayerRunes()
{
    uint32_t outputValue1;
    const uint32_t value1 = DAT_14372e288;
    const uint64_t value2 = pPlayer;
    outputValue1 = value1;
    BGSEntryPoint_HandleEntryPoint(0x13, value2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value5 = outputValue1;
    return value5;
}
}   // namespace f4m_1406661a0

// @f4 0x1406661e0
// <lambda_8b73b357d6748effa961b460a3fbd634>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406661f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8b73b357_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406661f0

// @f4 0x140666260
// <lambda_6599fd09851f4c71e18c32fca40a84c1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140666270 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6599fd09_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140666270

// @f4 0x1406662f0
// <lambda_702474e99c86368d4203085b422c074a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140666300 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_702474e9_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140666300

// @f4 0x140666310
// <lambda_702474e99c86368d4203085b422c074a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140666320 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_702474e9(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140666320

// @f4 0x140666380
// <lambda_a2b0195433fad2073771ae90f0b6a663>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140666390 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_a2b01954_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140666390

// @f4 0x1406663d0
// <lambda_a2b0195433fad2073771ae90f0b6a663>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406663e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a2b01954(ManagedObject* const& object)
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
}   // namespace f4m_1406663e0

// @f4 0x140666430
// ActorValue::QWARD_POWER   actorvalue.h:270
namespace f4m_140666440 {
// ActorValue_QWARD_POWER: the pointer at +0x270 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140666440 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    void*    value;  // 270
};

Inner_140666440* BSTSingletonImplicit_QInstance();

void* ActorValue_QWARD_POWER()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140666440

// @f4 0x142a37c10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a37c20 {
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
}   // namespace f4m_142a37c20

// @f4 0x142a37c40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a37c50 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a37c50

// @f4 0x142a37c50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a37c60 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a37c60

// @f4 0x142a37c60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a37c70 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a37c70

// @f4 0x142a37c70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a37c80 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a37c80

// @f4 0x142a37c80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a37c90 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a37c90

// @f4 0x142a37c90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a37ca0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a37ca0

// @f4 0x142a37cb0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a37cc0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a37cc0

// @f4 0x142a37cd0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a37ce0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a37ce0

// @f4 0x142a37ce0
// `dynamic initializer for 'VANSpellObject''   magicformulas.cpp:248
namespace f4m_142a37cf0 {
extern unsigned char VANSpellObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VANSpellObject();

void init_VANSpellObject()
{
    BGSDefaultObject_ctor(VANSpellObject_f, "VANSpellObject", 0x19, "Spell used for the VANS perk effect. Should be Concentration on Self.");
    atexit_f(destroy_VANSpellObject);
}
}   // namespace f4m_142a37cf0

// @f4 0x142a37d20
// `dynamic initializer for 'fActiveEffectConditionUpdateInterval''   magicformulas.cpp:208
namespace f4m_142a37d30 {
// src: PC_PDB_2019 0x142a37d30: fActiveEffectConditionUpdateInterval. One definition, two functions: its dynamic initializer 0x142a37d30 and its atexit
// destructor 0x142ba67a0.
SettingT<GameSettingCollection> fActiveEffectConditionUpdateInterval("fActiveEffectConditionUpdateInterval", 1.0f);
}   // namespace f4m_142a37d30

// @f4 0x142a37d90
// `dynamic initializer for 'fAddictionUsageMonitorThreshold''   magicformulas.cpp:215
namespace f4m_142a37da0 {
// src: PC_PDB_2019 0x142a37da0: fAddictionUsageMonitorThreshold. One definition, two functions: its dynamic initializer 0x142a37da0 and its atexit
// destructor 0x142ba67e0.
SettingT<GameSettingCollection> fAddictionUsageMonitorThreshold("fAddictionUsageMonitorThreshold", 25.0f);
}   // namespace f4m_142a37da0

// @f4 0x142a37e00
// `dynamic initializer for 'fAlchemyGoldMult''   magicformulas.cpp:107
namespace f4m_142a37e10 {
// src: PC_PDB_2019 0x142a37e10: fAlchemyGoldMult. One definition, two functions: its dynamic initializer 0x142a37e10 and its atexit
// destructor 0x142ba6820.
SettingT<GameSettingCollection> fAlchemyGoldMult("fAlchemyGoldMult", 1.0f);
}   // namespace f4m_142a37e10

// @f4 0x142a37e70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a37e80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a37e80

// @f4 0x142a37e90
// `dynamic initializer for 'fConcussionTimer''   magicformulas.cpp:210
namespace f4m_142a37ea0 {
// src: PC_PDB_2019 0x142a37ea0: fConcussionTimer. One definition, two functions: its dynamic initializer 0x142a37ea0 and its atexit
// destructor 0x142ba6860.
SettingT<GameSettingCollection> fConcussionTimer("fConcussionTimer", 15.0f);
}   // namespace f4m_142a37ea0

// @f4 0x142a37f00
// `dynamic initializer for 'fEnchantmentGoldMult''   magicformulas.cpp:106
namespace f4m_142a37f10 {
// src: PC_PDB_2019 0x142a37f10: fEnchantmentGoldMult. One definition, two functions: its dynamic initializer 0x142a37f10 and its atexit
// destructor 0x142ba68a0.
SettingT<GameSettingCollection> fEnchantmentGoldMult("fEnchantmentGoldMult", 1.0f);
}   // namespace f4m_142a37f10

// @f4 0x142a37f70
// `dynamic initializer for 'fHazardMaxWaitTime''   magicformulas.cpp:229
namespace f4m_142a37f80 {
// src: PC_PDB_2019 0x142a37f80: fHazardMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a37f80 and its atexit
// destructor 0x142ba68e0.
SettingT<GameSettingCollection> fHazardMaxWaitTime("fHazardMaxWaitTime", 3.0f);
}   // namespace f4m_142a37f80

// @f4 0x142a37fe0
// `dynamic initializer for 'fHazardSpacingMult''   magicformulas.cpp:230
namespace f4m_142a37ff0 {
// src: PC_PDB_2019 0x142a37ff0: fHazardSpacingMult. One definition, two functions: its dynamic initializer 0x142a37ff0 and its atexit
// destructor 0x142ba6920.
SettingT<GameSettingCollection> fHazardSpacingMult("fHazardSpacingMult", 0.8f);
}   // namespace f4m_142a37ff0

// @f4 0x142a38050
// `dynamic initializer for 'fItemPointsMult''   magicformulas.cpp:108
namespace f4m_142a38060 {
// src: PC_PDB_2019 0x142a38060: fItemPointsMult. One definition, two functions: its dynamic initializer 0x142a38060 and its atexit
// destructor 0x142ba6960.
SettingT<GameSettingCollection> fItemPointsMult("fItemPointsMult", 1.0f);
}   // namespace f4m_142a38060

// @f4 0x142a380c0
// `dynamic initializer for 'fMagicAbsorbDistanceReachMult''   magicformulas.cpp:61
namespace f4m_142a380d0 {
// src: PC_PDB_2019 0x142a380d0: fMagicAbsorbDistanceReachMult. One definition, two functions: its dynamic initializer 0x142a380d0 and its atexit
// destructor 0x142ba69a0.
SettingT<GameSettingCollection> fMagicAbsorbDistanceReachMult("fMagicAbsorbDistanceReachMult", 3.0f);
}   // namespace f4m_142a380d0

// @f4 0x142a38130
// `dynamic initializer for 'fMagicAbsorbVisualTimer''   magicformulas.cpp:194
namespace f4m_142a38140 {
// src: PC_PDB_2019 0x142a38140: fMagicAbsorbVisualTimer. One definition, two functions: its dynamic initializer 0x142a38140 and its atexit
// destructor 0x142ba69e0.
SettingT<GameSettingCollection> fMagicAbsorbVisualTimer("fMagicAbsorbVisualTimer", 4.0f);
}   // namespace f4m_142a38140

// @f4 0x142a381a0
// `dynamic initializer for 'fMagicAccumulatingModifierEffectHoldDuration''   magicformulas.cpp:479
namespace f4m_142a381b0 {
// src: PC_PDB_2019 0x142a381b0: fMagicAccumulatingModifierEffectHoldDuration. One definition, two functions: its dynamic initializer 0x142a381b0 and its atexit
// destructor 0x142ba6a20.
SettingT<GameSettingCollection> fMagicAccumulatingModifierEffectHoldDuration("fMagicAccumulatingModifierEffectHoldDuration", 0.5f);
}   // namespace f4m_142a381b0

// @f4 0x142a38210
// `dynamic initializer for 'fMagicAreaBaseCostMult''   magicformulas.cpp:39
namespace f4m_142a38220 {
// src: PC_PDB_2019 0x142a38220: fMagicAreaBaseCostMult. One definition, two functions: its dynamic initializer 0x142a38220 and its atexit
// destructor 0x142ba6a60.
SettingT<GameSettingCollection> fMagicAreaBaseCostMult("fMagicAreaBaseCostMult", 0.15f);
}   // namespace f4m_142a38220

// @f4 0x142a38280
// `dynamic initializer for 'fMagicAreaScale''   magicformulas.cpp:79
namespace f4m_142a38290 {
// src: PC_PDB_2019 0x142a38290: fMagicAreaScale. One definition, two functions: its dynamic initializer 0x142a38290 and its atexit
// destructor 0x142ba6aa0.
SettingT<GameSettingCollection> fMagicAreaScale("fMagicAreaScale", 1.75f);
}   // namespace f4m_142a38290

// @f4 0x142a382f0
// `dynamic initializer for 'fMagicAreaScaleMax''   magicformulas.cpp:80
namespace f4m_142a38300 {
// src: PC_PDB_2019 0x142a38300: fMagicAreaScaleMax. One definition, two functions: its dynamic initializer 0x142a38300 and its atexit
// destructor 0x142ba6ae0.
SettingT<GameSettingCollection> fMagicAreaScaleMax("fMagicAreaScaleMax", 100.0f);
}   // namespace f4m_142a38300

// @f4 0x142a38360
// `dynamic initializer for 'fMagicAreaScaleMin''   magicformulas.cpp:81
namespace f4m_142a38370 {
// src: PC_PDB_2019 0x142a38370: fMagicAreaScaleMin. One definition, two functions: its dynamic initializer 0x142a38370 and its atexit
// destructor 0x142ba6b20.
SettingT<GameSettingCollection> fMagicAreaScaleMin("fMagicAreaScaleMin", 2.5f);
}   // namespace f4m_142a38370

// @f4 0x142a383d0
// `dynamic initializer for 'fMagicBarrierDepth''   magicformulas.cpp:223
namespace f4m_142a383e0 {
// src: PC_PDB_2019 0x142a383e0: fMagicBarrierDepth. One definition, two functions: its dynamic initializer 0x142a383e0 and its atexit
// destructor 0x142ba6b60.
SettingT<GameSettingCollection> fMagicBarrierDepth("fMagicBarrierDepth", 30.0f);
}   // namespace f4m_142a383e0

// @f4 0x142a38440
// `dynamic initializer for 'fMagicBarrierHeight''   magicformulas.cpp:222
namespace f4m_142a38450 {
// src: PC_PDB_2019 0x142a38450: fMagicBarrierHeight. One definition, two functions: its dynamic initializer 0x142a38450 and its atexit
// destructor 0x142ba6ba0.
SettingT<GameSettingCollection> fMagicBarrierHeight("fMagicBarrierHeight", 500.0f);
}   // namespace f4m_142a38450

// @f4 0x142a384b0
// `dynamic initializer for 'fMagicBarrierSpacing''   magicformulas.cpp:221
namespace f4m_142a384c0 {
// src: PC_PDB_2019 0x142a384c0: fMagicBarrierSpacing. One definition, two functions: its dynamic initializer 0x142a384c0 and its atexit
// destructor 0x142ba6be0.
SettingT<GameSettingCollection> fMagicBarrierSpacing("fMagicBarrierSpacing", 25.0f);
}   // namespace f4m_142a384c0

// @f4 0x142a38520
// `dynamic initializer for 'fMagicBoltDuration''   magicformulas.cpp:64
namespace f4m_142a38530 {
// src: PC_PDB_2019 0x142a38530: fMagicBoltDuration. One definition, two functions: its dynamic initializer 0x142a38530 and its atexit
// destructor 0x142ba6c20.
SettingT<GameSettingCollection> fMagicBoltDuration("fMagicBoltDuration", 1.5f);
}   // namespace f4m_142a38530

// @f4 0x142a38590
// `dynamic initializer for 'fMagicBoltSegmentLength''   magicformulas.cpp:63
namespace f4m_142a385a0 {
// src: PC_PDB_2019 0x142a385a0: fMagicBoltSegmentLength. One definition, two functions: its dynamic initializer 0x142a385a0 and its atexit
// destructor 0x142ba6c60.
SettingT<GameSettingCollection> fMagicBoltSegmentLength("fMagicBoltSegmentLength", 300.0f);
}   // namespace f4m_142a385a0

// @f4 0x142a38600
// `dynamic initializer for 'fMagicCEEnchantMagOffset''   magicformulas.cpp:149
namespace f4m_142a38610 {
// src: PC_PDB_2019 0x142a38610: fMagicCEEnchantMagOffset. One definition, two functions: its dynamic initializer 0x142a38610 and its atexit
// destructor 0x142ba6ca0.
SettingT<GameSettingCollection> fMagicCEEnchantMagOffset("fMagicCEEnchantMagOffset", 5.0f);
}   // namespace f4m_142a38610

// @f4 0x142a38670
// `dynamic initializer for 'fMagicCasterPCSkillCostBase''   magicformulas.cpp:45
namespace f4m_142a38680 {
// src: PC_PDB_2019 0x142a38680: fMagicCasterPCSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38680 and its atexit
// destructor 0x142ba6ce0.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostBase("fMagicCasterPCSkillCostBase", 0.005f);
}   // namespace f4m_142a38680

// @f4 0x142a386e0
// `dynamic initializer for 'fMagicCasterPCSkillCostMult''   magicformulas.cpp:46
namespace f4m_142a386f0 {
// src: PC_PDB_2019 0x142a386f0: fMagicCasterPCSkillCostMult. One definition, two functions: its dynamic initializer 0x142a386f0 and its atexit
// destructor 0x142ba6d20.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostMult("fMagicCasterPCSkillCostMult", 1.0f);
}   // namespace f4m_142a386f0

// @f4 0x142a38750
// `dynamic initializer for 'fMagicCasterSkillCostBase''   magicformulas.cpp:43
namespace f4m_142a38760 {
// src: PC_PDB_2019 0x142a38760: fMagicCasterSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38760 and its atexit
// destructor 0x142ba6d60.
SettingT<GameSettingCollection> fMagicCasterSkillCostBase("fMagicCasterSkillCostBase", 0.005f);
}   // namespace f4m_142a38760

// @f4 0x142a387c0
// `dynamic initializer for 'fMagicCasterSkillCostMult''   magicformulas.cpp:44
namespace f4m_142a387d0 {
// src: PC_PDB_2019 0x142a387d0: fMagicCasterSkillCostMult. One definition, two functions: its dynamic initializer 0x142a387d0 and its atexit
// destructor 0x142ba6da0.
SettingT<GameSettingCollection> fMagicCasterSkillCostMult("fMagicCasterSkillCostMult", 1.0f);
}   // namespace f4m_142a387d0

// @f4 0x142a38830
// `dynamic initializer for 'fMagicChainExplosionEffectivenessDelta''   magicformulas.cpp:76
namespace f4m_142a38840 {
// src: PC_PDB_2019 0x142a38840: fMagicChainExplosionEffectivenessDelta. One definition, two functions: its dynamic initializer 0x142a38840 and its atexit
// destructor 0x142ba6de0.
SettingT<GameSettingCollection> fMagicChainExplosionEffectivenessDelta("fMagicChainExplosionEffectivenessDelta", 0.35f);
}   // namespace f4m_142a38840

// @f4 0x142a388a0
// `dynamic initializer for 'fMagicCloudAreaMin''   magicformulas.cpp:91
namespace f4m_142a388b0 {
// src: PC_PDB_2019 0x142a388b0: fMagicCloudAreaMin. One definition, two functions: its dynamic initializer 0x142a388b0 and its atexit
// destructor 0x142ba6e20.
SettingT<GameSettingCollection> fMagicCloudAreaMin("fMagicCloudAreaMin", 1.0f);
}   // namespace f4m_142a388b0

// @f4 0x142a38910
// `dynamic initializer for 'fMagicCloudDurationMin''   magicformulas.cpp:90
namespace f4m_142a38920 {
// src: PC_PDB_2019 0x142a38920: fMagicCloudDurationMin. One definition, two functions: its dynamic initializer 0x142a38920 and its atexit
// destructor 0x142ba6e60.
SettingT<GameSettingCollection> fMagicCloudDurationMin("fMagicCloudDurationMin", 5.0f);
}   // namespace f4m_142a38920

// @f4 0x142a38980
// `dynamic initializer for 'fMagicCloudFindTargetTime''   magicformulas.cpp:89
namespace f4m_142a38990 {
// src: PC_PDB_2019 0x142a38990: fMagicCloudFindTargetTime. One definition, two functions: its dynamic initializer 0x142a38990 and its atexit
// destructor 0x142ba6ea0.
SettingT<GameSettingCollection> fMagicCloudFindTargetTime("fMagicCloudFindTargetTime", 0.25f);
}   // namespace f4m_142a38990

// @f4 0x142a389f0
// `dynamic initializer for 'fMagicCloudLifeScale''   magicformulas.cpp:85
namespace f4m_142a38a00 {
// src: PC_PDB_2019 0x142a38a00: fMagicCloudLifeScale. One definition, two functions: its dynamic initializer 0x142a38a00 and its atexit
// destructor 0x142ba6ee0.
SettingT<GameSettingCollection> fMagicCloudLifeScale("fMagicCloudLifeScale", 0.5f);
}   // namespace f4m_142a38a00

// @f4 0x142a38a60
// `dynamic initializer for 'fMagicCloudSizeScale''   magicformulas.cpp:87
namespace f4m_142a38a70 {
// src: PC_PDB_2019 0x142a38a70: fMagicCloudSizeScale. One definition, two functions: its dynamic initializer 0x142a38a70 and its atexit
// destructor 0x142ba6f20.
SettingT<GameSettingCollection> fMagicCloudSizeScale("fMagicCloudSizeScale", 2.0f);
}   // namespace f4m_142a38a70

// @f4 0x142a38ad0
// `dynamic initializer for 'fMagicCloudSlowdownRate''   magicformulas.cpp:88
namespace f4m_142a38ae0 {
// src: PC_PDB_2019 0x142a38ae0: fMagicCloudSlowdownRate. One definition, two functions: its dynamic initializer 0x142a38ae0 and its atexit
// destructor 0x142ba6f60.
SettingT<GameSettingCollection> fMagicCloudSlowdownRate("fMagicCloudSlowdownRate", 0.2f);
}   // namespace f4m_142a38ae0

// @f4 0x142a38b40
// `dynamic initializer for 'fMagicCloudSpeedBase''   magicformulas.cpp:83
namespace f4m_142a38b50 {
// src: PC_PDB_2019 0x142a38b50: fMagicCloudSpeedBase. One definition, two functions: its dynamic initializer 0x142a38b50 and its atexit
// destructor 0x142ba6fa0.
SettingT<GameSettingCollection> fMagicCloudSpeedBase("fMagicCloudSpeedBase", 750.0f);
}   // namespace f4m_142a38b50

// @f4 0x142a38bb0
// `dynamic initializer for 'fMagicCloudSpeedScale''   magicformulas.cpp:86
namespace f4m_142a38bc0 {
// src: PC_PDB_2019 0x142a38bc0: fMagicCloudSpeedScale. One definition, two functions: its dynamic initializer 0x142a38bc0 and its atexit
// destructor 0x142ba6fe0.
SettingT<GameSettingCollection> fMagicCloudSpeedScale("fMagicCloudSpeedScale", 0.75f);
}   // namespace f4m_142a38bc0

// @f4 0x142a38c20
// `dynamic initializer for 'fMagicConcentrationNotCasterMaintainedTimer''   magicformulas.cpp:257
namespace f4m_142a38c30 {
// src: PC_PDB_2019 0x142a38c30: fMagicConcentrationNotCasterMaintainedTimer. One definition, two functions: its dynamic initializer 0x142a38c30 and its atexit
// destructor 0x142ba7020.
SettingT<GameSettingCollection> fMagicConcentrationNotCasterMaintainedTimer("fMagicConcentrationNotCasterMaintainedTimer", 1.0f);
}   // namespace f4m_142a38c30

// @f4 0x142a38c90
// `dynamic initializer for 'fMagicCostScale''   magicformulas.cpp:196
namespace f4m_142a38ca0 {
// src: PC_PDB_2019 0x142a38ca0: fMagicCostScale. One definition, two functions: its dynamic initializer 0x142a38ca0 and its atexit
// destructor 0x142ba7060.
SettingT<GameSettingCollection> fMagicCostScale("fMagicCostScale", 1.1f);
}   // namespace f4m_142a38ca0

// @f4 0x142a38d00
// `dynamic initializer for 'fMagicDefaultAccumulatingModifierEffectRate''   magicformulas.cpp:480
namespace f4m_142a38d10 {
// src: PC_PDB_2019 0x142a38d10: fMagicDefaultAccumulatingModifierEffectRate. One definition, two functions: its dynamic initializer 0x142a38d10 and its atexit
// destructor 0x142ba70a0.
SettingT<GameSettingCollection> fMagicDefaultAccumulatingModifierEffectRate("fMagicDefaultAccumulatingModifierEffectRate", 1.0f);
}   // namespace f4m_142a38d10

// @f4 0x142a38d70
// `dynamic initializer for 'fMagicDefaultTouchDistance''   magicformulas.cpp:59
namespace f4m_142a38d80 {
// src: PC_PDB_2019 0x142a38d80: fMagicDefaultTouchDistance. One definition, two functions: its dynamic initializer 0x142a38d80 and its atexit
// destructor 0x142ba70e0.
SettingT<GameSettingCollection> fMagicDefaultTouchDistance("fMagicDefaultTouchDistance", 256.0f);
}   // namespace f4m_142a38d80

// @f4 0x142a38de0
// `dynamic initializer for 'fMagicDiseaseTransferBase''   magicformulas.cpp:151
namespace f4m_142a38df0 {
// src: PC_PDB_2019 0x142a38df0: fMagicDiseaseTransferBase. One definition, two functions: its dynamic initializer 0x142a38df0 and its atexit
// destructor 0x142ba7120.
SettingT<GameSettingCollection> fMagicDiseaseTransferBase("fMagicDiseaseTransferBase", 0.0f);
}   // namespace f4m_142a38df0

// @f4 0x142a38e50
// `dynamic initializer for 'fMagicDiseaseTransferMult''   magicformulas.cpp:152
namespace f4m_142a38e60 {
// src: PC_PDB_2019 0x142a38e60: fMagicDiseaseTransferMult. One definition, two functions: its dynamic initializer 0x142a38e60 and its atexit
// destructor 0x142ba7160.
SettingT<GameSettingCollection> fMagicDiseaseTransferMult("fMagicDiseaseTransferMult", 1.0f);
}   // namespace f4m_142a38e60

// @f4 0x142a38ec0
// `dynamic initializer for 'fMagicDispelMagnitudeMult''   magicformulas.cpp:147
namespace f4m_142a38ed0 {
// src: PC_PDB_2019 0x142a38ed0: fMagicDispelMagnitudeMult. One definition, two functions: its dynamic initializer 0x142a38ed0 and its atexit
// destructor 0x142ba71a0.
SettingT<GameSettingCollection> fMagicDispelMagnitudeMult("fMagicDispelMagnitudeMult", 5.0f);
}   // namespace f4m_142a38ed0

// @f4 0x142a38f30
// `dynamic initializer for 'fMagicDualCastingCostBase''   magicformulas.cpp:525
namespace f4m_142a38f40 {
// src: PC_PDB_2019 0x142a38f40: fMagicDualCastingCostBase. One definition, two functions: its dynamic initializer 0x142a38f40 and its atexit
// destructor 0x142ba71e0.
SettingT<GameSettingCollection> fMagicDualCastingCostBase("fMagicDualCastingCostBase", 0.0f);
}   // namespace f4m_142a38f40

// @f4 0x142a38fa0
// `dynamic initializer for 'fMagicDualCastingCostMult''   magicformulas.cpp:526
namespace f4m_142a38fb0 {
// src: PC_PDB_2019 0x142a38fb0: fMagicDualCastingCostMult. One definition, two functions: its dynamic initializer 0x142a38fb0 and its atexit
// destructor 0x142ba7220.
SettingT<GameSettingCollection> fMagicDualCastingCostMult("fMagicDualCastingCostMult", 1.5f);
}   // namespace f4m_142a38fb0

// @f4 0x142a39010
// `dynamic initializer for 'fMagicDualCastingEffectivenessBase''   magicformulas.cpp:514
namespace f4m_142a39020 {
// src: PC_PDB_2019 0x142a39020: fMagicDualCastingEffectivenessBase. One definition, two functions: its dynamic initializer 0x142a39020 and its atexit
// destructor 0x142ba7260.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessBase("fMagicDualCastingEffectivenessBase", 2.0f);
}   // namespace f4m_142a39020

// @f4 0x142a39080
// `dynamic initializer for 'fMagicDualCastingEffectivenessMult''   magicformulas.cpp:515
namespace f4m_142a39090 {
// src: PC_PDB_2019 0x142a39090: fMagicDualCastingEffectivenessMult. One definition, two functions: its dynamic initializer 0x142a39090 and its atexit
// destructor 0x142ba72a0.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessMult("fMagicDualCastingEffectivenessMult", 0.0f);
}   // namespace f4m_142a39090

// @f4 0x142a390f0
// `dynamic initializer for 'fMagicDualCastingTimeBase''   magicformulas.cpp:503
namespace f4m_142a39100 {
// src: PC_PDB_2019 0x142a39100: fMagicDualCastingTimeBase. One definition, two functions: its dynamic initializer 0x142a39100 and its atexit
// destructor 0x142ba72e0.
SettingT<GameSettingCollection> fMagicDualCastingTimeBase("fMagicDualCastingTimeBase", 0.0f);
}   // namespace f4m_142a39100

// @f4 0x142a39160
// `dynamic initializer for 'fMagicDualCastingTimeMult''   magicformulas.cpp:504
namespace f4m_142a39170 {
// src: PC_PDB_2019 0x142a39170: fMagicDualCastingTimeMult. One definition, two functions: its dynamic initializer 0x142a39170 and its atexit
// destructor 0x142ba7320.
SettingT<GameSettingCollection> fMagicDualCastingTimeMult("fMagicDualCastingTimeMult", 1.5f);
}   // namespace f4m_142a39170

// @f4 0x142a391d0
// `dynamic initializer for 'fMagicDurMagBaseCostMult''   magicformulas.cpp:40
namespace f4m_142a391e0 {
// src: PC_PDB_2019 0x142a391e0: fMagicDurMagBaseCostMult. One definition, two functions: its dynamic initializer 0x142a391e0 and its atexit
// destructor 0x142ba7360.
SettingT<GameSettingCollection> fMagicDurMagBaseCostMult("fMagicDurMagBaseCostMult", 0.1f);
}   // namespace f4m_142a391e0

// @f4 0x142a39240
// `dynamic initializer for 'fMagicEnchantmentChargeBase''   magicformulas.cpp:48
namespace f4m_142a39250 {
// src: PC_PDB_2019 0x142a39250: fMagicEnchantmentChargeBase. One definition, two functions: its dynamic initializer 0x142a39250 and its atexit
// destructor 0x142ba73a0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeBase("fMagicEnchantmentChargeBase", 0.0f);
}   // namespace f4m_142a39250

// @f4 0x142a392b0
// `dynamic initializer for 'fMagicEnchantmentChargeMult''   magicformulas.cpp:49
namespace f4m_142a392c0 {
// src: PC_PDB_2019 0x142a392c0: fMagicEnchantmentChargeMult. One definition, two functions: its dynamic initializer 0x142a392c0 and its atexit
// destructor 0x142ba73e0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeMult("fMagicEnchantmentChargeMult", 1.0f);
}   // namespace f4m_142a392c0

// @f4 0x142a39320
// `dynamic initializer for 'fMagicEnchantmentDrainBase''   magicformulas.cpp:51
namespace f4m_142a39330 {
// src: PC_PDB_2019 0x142a39330: fMagicEnchantmentDrainBase. One definition, two functions: its dynamic initializer 0x142a39330 and its atexit
// destructor 0x142ba7420.
SettingT<GameSettingCollection> fMagicEnchantmentDrainBase("fMagicEnchantmentDrainBase", 0.0f);
}   // namespace f4m_142a39330

// @f4 0x142a39390
// `dynamic initializer for 'fMagicEnchantmentDrainMult''   magicformulas.cpp:52
namespace f4m_142a393a0 {
// src: PC_PDB_2019 0x142a393a0: fMagicEnchantmentDrainMult. One definition, two functions: its dynamic initializer 0x142a393a0 and its atexit
// destructor 0x142ba7460.
SettingT<GameSettingCollection> fMagicEnchantmentDrainMult("fMagicEnchantmentDrainMult", 0.25f);
}   // namespace f4m_142a393a0

// @f4 0x142a39400
// `dynamic initializer for 'fMagicExplosionAgilityMult''   magicformulas.cpp:72
namespace f4m_142a39410 {
// src: PC_PDB_2019 0x142a39410: fMagicExplosionAgilityMult. One definition, two functions: its dynamic initializer 0x142a39410 and its atexit
// destructor 0x142ba74a0.
SettingT<GameSettingCollection> fMagicExplosionAgilityMult("fMagicExplosionAgilityMult", 0.0f);
}   // namespace f4m_142a39410

// @f4 0x142a39470
// `dynamic initializer for 'fMagicExplosionClutterMult''   magicformulas.cpp:78
namespace f4m_142a39480 {
// src: PC_PDB_2019 0x142a39480: fMagicExplosionClutterMult. One definition, two functions: its dynamic initializer 0x142a39480 and its atexit
// destructor 0x142ba74e0.
SettingT<GameSettingCollection> fMagicExplosionClutterMult("fMagicExplosionClutterMult", 6.5f);
}   // namespace f4m_142a39480

// @f4 0x142a394e0
// `dynamic initializer for 'fMagicExplosionIncorporealMult''   magicformulas.cpp:73
namespace f4m_142a394f0 {
// src: PC_PDB_2019 0x142a394f0: fMagicExplosionIncorporealMult. One definition, two functions: its dynamic initializer 0x142a394f0 and its atexit
// destructor 0x142ba7520.
SettingT<GameSettingCollection> fMagicExplosionIncorporealMult("fMagicExplosionIncorporealMult", 600.0f);
}   // namespace f4m_142a394f0

// @f4 0x142a39550
// `dynamic initializer for 'fMagicExplosionIncorporealTime''   magicformulas.cpp:74
namespace f4m_142a39560 {
// src: PC_PDB_2019 0x142a39560: fMagicExplosionIncorporealTime. One definition, two functions: its dynamic initializer 0x142a39560 and its atexit
// destructor 0x142ba7560.
SettingT<GameSettingCollection> fMagicExplosionIncorporealTime("fMagicExplosionIncorporealTime", 1.25f);
}   // namespace f4m_142a39560

// @f4 0x142a395c0
// `dynamic initializer for 'fMagicExplosionPowerBase''   magicformulas.cpp:70
namespace f4m_142a395d0 {
// src: PC_PDB_2019 0x142a395d0: fMagicExplosionPowerBase. One definition, two functions: its dynamic initializer 0x142a395d0 and its atexit
// destructor 0x142ba75a0.
SettingT<GameSettingCollection> fMagicExplosionPowerBase("fMagicExplosionPowerBase", 100.0f);
}   // namespace f4m_142a395d0

// @f4 0x142a39630
// `dynamic initializer for 'fMagicExplosionPowerMax''   magicformulas.cpp:69
namespace f4m_142a39640 {
// src: PC_PDB_2019 0x142a39640: fMagicExplosionPowerMax. One definition, two functions: its dynamic initializer 0x142a39640 and its atexit
// destructor 0x142ba75e0.
SettingT<GameSettingCollection> fMagicExplosionPowerMax("fMagicExplosionPowerMax", 100.0f);
}   // namespace f4m_142a39640

// @f4 0x142a396a0
// `dynamic initializer for 'fMagicExplosionPowerMin''   magicformulas.cpp:68
namespace f4m_142a396b0 {
// src: PC_PDB_2019 0x142a396b0: fMagicExplosionPowerMin. One definition, two functions: its dynamic initializer 0x142a396b0 and its atexit
// destructor 0x142ba7620.
SettingT<GameSettingCollection> fMagicExplosionPowerMin("fMagicExplosionPowerMin", 0.0f);
}   // namespace f4m_142a396b0

// @f4 0x142a39710
// `dynamic initializer for 'fMagicExplosionPowerMult''   magicformulas.cpp:71
namespace f4m_142a39720 {
// src: PC_PDB_2019 0x142a39720: fMagicExplosionPowerMult. One definition, two functions: its dynamic initializer 0x142a39720 and its atexit
// destructor 0x142ba7660.
SettingT<GameSettingCollection> fMagicExplosionPowerMult("fMagicExplosionPowerMult", 0.4f);
}   // namespace f4m_142a39720

// @f4 0x142a39780
// `dynamic initializer for 'fMagicGuideSpacing''   magicformulas.cpp:244
namespace f4m_142a39790 {
// src: PC_PDB_2019 0x142a39790: fMagicGuideSpacing. One definition, two functions: its dynamic initializer 0x142a39790 and its atexit
// destructor 0x142ba76a0.
SettingT<GameSettingCollection> fMagicGuideSpacing("fMagicGuideSpacing", 500.0f);
}   // namespace f4m_142a39790

// @f4 0x142a397f0
// `dynamic initializer for 'fMagicLesserPowerCooldownTimer''   magicformulas.cpp:253
namespace f4m_142a39800 {
// src: PC_PDB_2019 0x142a39800: fMagicLesserPowerCooldownTimer. One definition, two functions: its dynamic initializer 0x142a39800 and its atexit
// destructor 0x142ba76e0.
SettingT<GameSettingCollection> fMagicLesserPowerCooldownTimer("fMagicLesserPowerCooldownTimer", 3.0f);
}   // namespace f4m_142a39800

// @f4 0x142a39860
// `dynamic initializer for 'fMagicLightForwardOffset''   magicformulas.cpp:113
namespace f4m_142a39870 {
// src: PC_PDB_2019 0x142a39870: fMagicLightForwardOffset. One definition, two functions: its dynamic initializer 0x142a39870 and its atexit
// destructor 0x142ba7720.
SettingT<GameSettingCollection> fMagicLightForwardOffset("fMagicLightForwardOffset", 22.0f);
}   // namespace f4m_142a39870

// @f4 0x142a398d0
// `dynamic initializer for 'fMagicLightHeightOffset''   magicformulas.cpp:114
namespace f4m_142a398e0 {
// src: PC_PDB_2019 0x142a398e0: fMagicLightHeightOffset. One definition, two functions: its dynamic initializer 0x142a398e0 and its atexit
// destructor 0x142ba7760.
SettingT<GameSettingCollection> fMagicLightHeightOffset("fMagicLightHeightOffset", 10.0f);
}   // namespace f4m_142a398e0

// @f4 0x142a39940
// `dynamic initializer for 'fMagicLightRadiusBase''   magicformulas.cpp:116
namespace f4m_142a39950 {
// src: PC_PDB_2019 0x142a39950: fMagicLightRadiusBase. One definition, two functions: its dynamic initializer 0x142a39950 and its atexit
// destructor 0x142ba77a0.
SettingT<GameSettingCollection> fMagicLightRadiusBase("fMagicLightRadiusBase", 0.0f);
}   // namespace f4m_142a39950

// @f4 0x142a399b0
// `dynamic initializer for 'fMagicLightSideOffset''   magicformulas.cpp:115
namespace f4m_142a399c0 {
// src: PC_PDB_2019 0x142a399c0: fMagicLightSideOffset. One definition, two functions: its dynamic initializer 0x142a399c0 and its atexit
// destructor 0x142ba77e0.
SettingT<GameSettingCollection> fMagicLightSideOffset("fMagicLightSideOffset", 0.0f);
}   // namespace f4m_142a399c0

// @f4 0x142a39a20
// `dynamic initializer for 'fMagicNightEyeAmbient''   magicformulas.cpp:145
namespace f4m_142a39a30 {
// src: PC_PDB_2019 0x142a39a30: fMagicNightEyeAmbient. One definition, two functions: its dynamic initializer 0x142a39a30 and its atexit
// destructor 0x142ba7820.
SettingT<GameSettingCollection> fMagicNightEyeAmbient("fMagicNightEyeAmbient", 0.75f);
}   // namespace f4m_142a39a30

// @f4 0x142a39a90
// `dynamic initializer for 'fMagicPCSkillCostScale''   magicformulas.cpp:198
namespace f4m_142a39aa0 {
// src: PC_PDB_2019 0x142a39aa0: fMagicPCSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39aa0 and its atexit
// destructor 0x142ba7860.
SettingT<GameSettingCollection> fMagicPCSkillCostScale("fMagicPCSkillCostScale", 0.5f);
}   // namespace f4m_142a39aa0

// @f4 0x142a39b00
// `dynamic initializer for 'fMagicPlayerMinimumInvisibility''   magicformulas.cpp:110
namespace f4m_142a39b10 {
// src: PC_PDB_2019 0x142a39b10: fMagicPlayerMinimumInvisibility. One definition, two functions: its dynamic initializer 0x142a39b10 and its atexit
// destructor 0x142ba78a0.
SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility("fMagicPlayerMinimumInvisibility", 0.1f);
}   // namespace f4m_142a39b10

// @f4 0x142a39b70
// `dynamic initializer for 'fMagicPostDrawCastDelay''   magicformulas.cpp:225
namespace f4m_142a39b80 {
// src: PC_PDB_2019 0x142a39b80: fMagicPostDrawCastDelay. One definition, two functions: its dynamic initializer 0x142a39b80 and its atexit
// destructor 0x142ba78e0.
SettingT<GameSettingCollection> fMagicPostDrawCastDelay("fMagicPostDrawCastDelay", 1.5f);
}   // namespace f4m_142a39b80

// @f4 0x142a39be0
// `dynamic initializer for 'fMagicProjectileMaxDistance''   magicformulas.cpp:66
namespace f4m_142a39bf0 {
// src: PC_PDB_2019 0x142a39bf0: fMagicProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a39bf0 and its atexit
// destructor 0x142ba7920.
SettingT<GameSettingCollection> fMagicProjectileMaxDistance("fMagicProjectileMaxDistance", 10000.0f);
}   // namespace f4m_142a39bf0

// @f4 0x142a39c50
// `dynamic initializer for 'fMagicRangeTargetCostMult''   magicformulas.cpp:41
namespace f4m_142a39c60 {
// src: PC_PDB_2019 0x142a39c60: fMagicRangeTargetCostMult. One definition, two functions: its dynamic initializer 0x142a39c60 and its atexit
// destructor 0x142ba7960.
SettingT<GameSettingCollection> fMagicRangeTargetCostMult("fMagicRangeTargetCostMult", 1.5f);
}   // namespace f4m_142a39c60

// @f4 0x142a39cc0
// `dynamic initializer for 'fMagicResistActorSkillBase''   magicformulas.cpp:54
namespace f4m_142a39cd0 {
// src: PC_PDB_2019 0x142a39cd0: fMagicResistActorSkillBase. One definition, two functions: its dynamic initializer 0x142a39cd0 and its atexit
// destructor 0x142ba79a0.
SettingT<GameSettingCollection> fMagicResistActorSkillBase("fMagicResistActorSkillBase", 0.0f);
}   // namespace f4m_142a39cd0

// @f4 0x142a39d30
// `dynamic initializer for 'fMagicResistActorSkillMult''   magicformulas.cpp:55
namespace f4m_142a39d40 {
// src: PC_PDB_2019 0x142a39d40: fMagicResistActorSkillMult. One definition, two functions: its dynamic initializer 0x142a39d40 and its atexit
// destructor 0x142ba79e0.
SettingT<GameSettingCollection> fMagicResistActorSkillMult("fMagicResistActorSkillMult", -0.0025f);
}   // namespace f4m_142a39d40

// @f4 0x142a39da0
// `dynamic initializer for 'fMagicResistTargetWillpowerBase''   magicformulas.cpp:56
namespace f4m_142a39db0 {
// src: PC_PDB_2019 0x142a39db0: fMagicResistTargetWillpowerBase. One definition, two functions: its dynamic initializer 0x142a39db0 and its atexit
// destructor 0x142ba7a20.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerBase("fMagicResistTargetWillpowerBase", 0.0f);
}   // namespace f4m_142a39db0

// @f4 0x142a39e10
// `dynamic initializer for 'fMagicResistTargetWillpowerMult''   magicformulas.cpp:57
namespace f4m_142a39e20 {
// src: PC_PDB_2019 0x142a39e20: fMagicResistTargetWillpowerMult. One definition, two functions: its dynamic initializer 0x142a39e20 and its atexit
// destructor 0x142ba7a60.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerMult("fMagicResistTargetWillpowerMult", 0.005f);
}   // namespace f4m_142a39e20

// @f4 0x142a39e80
// `dynamic initializer for 'fMagicSkillCostScale''   magicformulas.cpp:197
namespace f4m_142a39e90 {
// src: PC_PDB_2019 0x142a39e90: fMagicSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39e90 and its atexit
// destructor 0x142ba7aa0.
SettingT<GameSettingCollection> fMagicSkillCostScale("fMagicSkillCostScale", 0.5f);
}   // namespace f4m_142a39e90

// @f4 0x142a39ef0
// `dynamic initializer for 'fMagicSummonMaxAppearTime''   magicformulas.cpp:203
namespace f4m_142a39f00 {
// src: PC_PDB_2019 0x142a39f00: fMagicSummonMaxAppearTime. One definition, two functions: its dynamic initializer 0x142a39f00 and its atexit
// destructor 0x142ba7ae0.
SettingT<GameSettingCollection> fMagicSummonMaxAppearTime("fMagicSummonMaxAppearTime", 4.0f);
}   // namespace f4m_142a39f00

// @f4 0x142a39f60
// `dynamic initializer for 'fMagicTelekinesiDistanceMult''   magicformulas.cpp:133
namespace f4m_142a39f70 {
// src: PC_PDB_2019 0x142a39f70: fMagicTelekinesiDistanceMult. One definition, two functions: its dynamic initializer 0x142a39f70 and its atexit
// destructor 0x142ba7b20.
SettingT<GameSettingCollection> fMagicTelekinesiDistanceMult("fMagicTelekinesiDistanceMult", 1.0f);
}   // namespace f4m_142a39f70

// @f4 0x142a39fd0
// `dynamic initializer for 'fMagicTelekinesisBaseDistance''   magicformulas.cpp:137
namespace f4m_142a39fe0 {
// src: PC_PDB_2019 0x142a39fe0: fMagicTelekinesisBaseDistance. One definition, two functions: its dynamic initializer 0x142a39fe0 and its atexit
// destructor 0x142ba7b60.
SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance("fMagicTelekinesisBaseDistance", 15.0f);
}   // namespace f4m_142a39fe0

// @f4 0x142a3a040
// `dynamic initializer for 'fMagicTelekinesisComplexMaxForce''   magicformulas.cpp:131
namespace f4m_142a3a050 {
// src: PC_PDB_2019 0x142a3a050: fMagicTelekinesisComplexMaxForce. One definition, two functions: its dynamic initializer 0x142a3a050 and its atexit
// destructor 0x142ba7ba0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexMaxForce("fMagicTelekinesisComplexMaxForce", 1000.0f);
}   // namespace f4m_142a3a050

// @f4 0x142a3a0b0
// `dynamic initializer for 'fMagicTelekinesisComplexObjectDamping''   magicformulas.cpp:130
namespace f4m_142a3a0c0 {
// src: PC_PDB_2019 0x142a3a0c0: fMagicTelekinesisComplexObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a0c0 and its atexit
// destructor 0x142ba7be0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexObjectDamping("fMagicTelekinesisComplexObjectDamping", 0.7f);
}   // namespace f4m_142a3a0c0

// @f4 0x142a3a120
// `dynamic initializer for 'fMagicTelekinesisComplexSpringDamping''   magicformulas.cpp:128
namespace f4m_142a3a130 {
// src: PC_PDB_2019 0x142a3a130: fMagicTelekinesisComplexSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a130 and its atexit
// destructor 0x142ba7c20.
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringDamping("fMagicTelekinesisComplexSpringDamping", 0.9f);
}   // namespace f4m_142a3a130

// @f4 0x142a3a190
// `dynamic initializer for 'fMagicTelekinesisComplexSpringElasticity''   magicformulas.cpp:129
namespace f4m_142a3a1a0 {
// src: PC_PDB_2019 0x142a3a1a0: fMagicTelekinesisComplexSpringElasticity. One definition, two functions: its dynamic initializer 0x142a3a1a0 and its atexit
// destructor 0x142ba7c60.
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringElasticity("fMagicTelekinesisComplexSpringElasticity", 0.1f);
}   // namespace f4m_142a3a1a0

// @f4 0x142a3a200
// `dynamic initializer for 'fMagicTelekinesisDamageBase''   magicformulas.cpp:140
namespace f4m_142a3a210 {
// src: PC_PDB_2019 0x142a3a210: fMagicTelekinesisDamageBase. One definition, two functions: its dynamic initializer 0x142a3a210 and its atexit
// destructor 0x142ba7ca0.
SettingT<GameSettingCollection> fMagicTelekinesisDamageBase("fMagicTelekinesisDamageBase", 5.0f);
}   // namespace f4m_142a3a210

// @f4 0x142a3a270
// `dynamic initializer for 'fMagicTelekinesisDamageMult''   magicformulas.cpp:138
namespace f4m_142a3a280 {
// src: PC_PDB_2019 0x142a3a280: fMagicTelekinesisDamageMult. One definition, two functions: its dynamic initializer 0x142a3a280 and its atexit
// destructor 0x142ba7ce0.
SettingT<GameSettingCollection> fMagicTelekinesisDamageMult("fMagicTelekinesisDamageMult", 1.0f);
}   // namespace f4m_142a3a280

// @f4 0x142a3a2e0
// `dynamic initializer for 'fMagicTelekinesisDistanceMin''   magicformulas.cpp:122
namespace f4m_142a3a2f0 {
// src: PC_PDB_2019 0x142a3a2f0: fMagicTelekinesisDistanceMin. One definition, two functions: its dynamic initializer 0x142a3a2f0 and its atexit
// destructor 0x142ba7d20.
SettingT<GameSettingCollection> fMagicTelekinesisDistanceMin("fMagicTelekinesisDistanceMin", 48.0f);
}   // namespace f4m_142a3a2f0

// @f4 0x142a3a350
// `dynamic initializer for 'fMagicTelekinesisDualCastDamageMult''   magicformulas.cpp:139
namespace f4m_142a3a360 {
// src: PC_PDB_2019 0x142a3a360: fMagicTelekinesisDualCastDamageMult. One definition, two functions: its dynamic initializer 0x142a3a360 and its atexit
// destructor 0x142ba7d60.
SettingT<GameSettingCollection> fMagicTelekinesisDualCastDamageMult("fMagicTelekinesisDualCastDamageMult", 2.0f);
}   // namespace f4m_142a3a360

// @f4 0x142a3a3c0
// `dynamic initializer for 'fMagicTelekinesisDualCastThrowMult''   magicformulas.cpp:136
namespace f4m_142a3a3d0 {
// src: PC_PDB_2019 0x142a3a3d0: fMagicTelekinesisDualCastThrowMult. One definition, two functions: its dynamic initializer 0x142a3a3d0 and its atexit
// destructor 0x142ba7da0.
SettingT<GameSettingCollection> fMagicTelekinesisDualCastThrowMult("fMagicTelekinesisDualCastThrowMult", 2.0f);
}   // namespace f4m_142a3a3d0

// @f4 0x142a3a430
// `dynamic initializer for 'fMagicTelekinesisLiftPowerMult''   magicformulas.cpp:132
namespace f4m_142a3a440 {
// src: PC_PDB_2019 0x142a3a440: fMagicTelekinesisLiftPowerMult. One definition, two functions: its dynamic initializer 0x142a3a440 and its atexit
// destructor 0x142ba7de0.
SettingT<GameSettingCollection> fMagicTelekinesisLiftPowerMult("fMagicTelekinesisLiftPowerMult", 0.5f);
}   // namespace f4m_142a3a440

// @f4 0x142a3a4a0
// `dynamic initializer for 'fMagicTelekinesisMaxForce''   magicformulas.cpp:127
namespace f4m_142a3a4b0 {
// src: PC_PDB_2019 0x142a3a4b0: fMagicTelekinesisMaxForce. One definition, two functions: its dynamic initializer 0x142a3a4b0 and its atexit
// destructor 0x142ba7e20.
SettingT<GameSettingCollection> fMagicTelekinesisMaxForce("fMagicTelekinesisMaxForce", 1000.0f);
}   // namespace f4m_142a3a4b0

// @f4 0x142a3a510
// `dynamic initializer for 'fMagicTelekinesisMoveAccelerate''   magicformulas.cpp:120
namespace f4m_142a3a520 {
// src: PC_PDB_2019 0x142a3a520: fMagicTelekinesisMoveAccelerate. One definition, two functions: its dynamic initializer 0x142a3a520 and its atexit
// destructor 0x142ba7e60.
SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate("fMagicTelekinesisMoveAccelerate", 400.0f);
}   // namespace f4m_142a3a520

// @f4 0x142a3a580
// `dynamic initializer for 'fMagicTelekinesisMoveBase''   magicformulas.cpp:119
namespace f4m_142a3a590 {
// src: PC_PDB_2019 0x142a3a590: fMagicTelekinesisMoveBase. One definition, two functions: its dynamic initializer 0x142a3a590 and its atexit
// destructor 0x142ba7ea0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveBase("fMagicTelekinesisMoveBase", 50.0f);
}   // namespace f4m_142a3a590

// @f4 0x142a3a5f0
// `dynamic initializer for 'fMagicTelekinesisMoveMax''   magicformulas.cpp:121
namespace f4m_142a3a600 {
// src: PC_PDB_2019 0x142a3a600: fMagicTelekinesisMoveMax. One definition, two functions: its dynamic initializer 0x142a3a600 and its atexit
// destructor 0x142ba7ee0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveMax("fMagicTelekinesisMoveMax", 1000.0f);
}   // namespace f4m_142a3a600

// @f4 0x142a3a660
// `dynamic initializer for 'fMagicTelekinesisObjectDamping''   magicformulas.cpp:126
namespace f4m_142a3a670 {
// src: PC_PDB_2019 0x142a3a670: fMagicTelekinesisObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a670 and its atexit
// destructor 0x142ba7f20.
SettingT<GameSettingCollection> fMagicTelekinesisObjectDamping("fMagicTelekinesisObjectDamping", 0.95f);
}   // namespace f4m_142a3a670

// @f4 0x142a3a6d0
// `dynamic initializer for 'fMagicTelekinesisSpringDamping''   magicformulas.cpp:124
namespace f4m_142a3a6e0 {
// src: PC_PDB_2019 0x142a3a6e0: fMagicTelekinesisSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a6e0 and its atexit
// destructor 0x142ba7f60.
SettingT<GameSettingCollection> fMagicTelekinesisSpringDamping("fMagicTelekinesisSpringDamping", 0.5f);
}   // namespace f4m_142a3a6e0

// @f4 0x142a3a740
// `dynamic initializer for 'fMagicTelekinesisSpringElasticity''   magicformulas.cpp:125
namespace f4m_142a3a750 {
// src: PC_PDB_2019 0x142a3a750: fMagicTelekinesisSpringElasticity. One definition, two functions: its dynamic initializer 0x142a3a750 and its atexit
// destructor 0x142ba7fa0.
SettingT<GameSettingCollection> fMagicTelekinesisSpringElasticity("fMagicTelekinesisSpringElasticity", 0.075f);
}   // namespace f4m_142a3a750

// @f4 0x142a3a7b0
// `dynamic initializer for 'fMagicTelekinesisThrow''   magicformulas.cpp:123
namespace f4m_142a3a7c0 {
// src: PC_PDB_2019 0x142a3a7c0: fMagicTelekinesisThrow. One definition, two functions: its dynamic initializer 0x142a3a7c0 and its atexit
// destructor 0x142ba7fe0.
SettingT<GameSettingCollection> fMagicTelekinesisThrow("fMagicTelekinesisThrow", 1000.0f);
}   // namespace f4m_142a3a7c0

// @f4 0x142a3a820
// `dynamic initializer for 'fMagicTelekinesisThrowAccelerate''   magicformulas.cpp:135
namespace f4m_142a3a830 {
// src: PC_PDB_2019 0x142a3a830: fMagicTelekinesisThrowAccelerate. One definition, two functions: its dynamic initializer 0x142a3a830 and its atexit
// destructor 0x142ba8020.
SettingT<GameSettingCollection> fMagicTelekinesisThrowAccelerate("fMagicTelekinesisThrowAccelerate", 10.0f);
}   // namespace f4m_142a3a830

// @f4 0x142a3a890
// `dynamic initializer for 'fMagicTelekinesisThrowMax''   magicformulas.cpp:134
namespace f4m_142a3a8a0 {
// src: PC_PDB_2019 0x142a3a8a0: fMagicTelekinesisThrowMax. One definition, two functions: its dynamic initializer 0x142a3a8a0 and its atexit
// destructor 0x142ba8060.
SettingT<GameSettingCollection> fMagicTelekinesisThrowMax("fMagicTelekinesisThrowMax", 30.0f);
}   // namespace f4m_142a3a8a0

// @f4 0x142a3a900
// `dynamic initializer for 'fMagicTrackingLimit''   magicformulas.cpp:154
namespace f4m_142a3a910 {
// src: PC_PDB_2019 0x142a3a910: fMagicTrackingLimit. One definition, two functions: its dynamic initializer 0x142a3a910 and its atexit
// destructor 0x142ba80a0.
SettingT<GameSettingCollection> fMagicTrackingLimit("fMagicTrackingLimit", 3.0f);
}   // namespace f4m_142a3a910

// @f4 0x142a3a970
// `dynamic initializer for 'fMagicTrackingLimitComplex''   magicformulas.cpp:155
namespace f4m_142a3a980 {
// src: PC_PDB_2019 0x142a3a980: fMagicTrackingLimitComplex. One definition, two functions: its dynamic initializer 0x142a3a980 and its atexit
// destructor 0x142ba80e0.
SettingT<GameSettingCollection> fMagicTrackingLimitComplex("fMagicTrackingLimitComplex", 1.0f);
}   // namespace f4m_142a3a980

// @f4 0x142a3a9e0
// `dynamic initializer for 'fMagicTrackingMultBall''   magicformulas.cpp:156
namespace f4m_142a3a9f0 {
// src: PC_PDB_2019 0x142a3a9f0: fMagicTrackingMultBall. One definition, two functions: its dynamic initializer 0x142a3a9f0 and its atexit
// destructor 0x142ba8120.
SettingT<GameSettingCollection> fMagicTrackingMultBall("fMagicTrackingMultBall", 1.0f);
}   // namespace f4m_142a3a9f0

// @f4 0x142a3aa50
// `dynamic initializer for 'fMagicTrackingMultBolt''   magicformulas.cpp:157
namespace f4m_142a3aa60 {
// src: PC_PDB_2019 0x142a3aa60: fMagicTrackingMultBolt. One definition, two functions: its dynamic initializer 0x142a3aa60 and its atexit
// destructor 0x142ba8160.
SettingT<GameSettingCollection> fMagicTrackingMultBolt("fMagicTrackingMultBolt", 0.5f);
}   // namespace f4m_142a3aa60

// @f4 0x142a3aac0
// `dynamic initializer for 'fMagicTrackingMultFog''   magicformulas.cpp:158
namespace f4m_142a3aad0 {
// src: PC_PDB_2019 0x142a3aad0: fMagicTrackingMultFog. One definition, two functions: its dynamic initializer 0x142a3aad0 and its atexit
// destructor 0x142ba81a0.
SettingT<GameSettingCollection> fMagicTrackingMultFog("fMagicTrackingMultFog", 1.0f);
}   // namespace f4m_142a3aad0

// @f4 0x142a3ab30
// `dynamic initializer for 'fMagicUnitsPerFoot''   magicformulas.cpp:37
namespace f4m_142a3ab40 {
// src: PC_PDB_2019 0x142a3ab40: fMagicUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a3ab40 and its atexit
// destructor 0x142ba81e0.
SettingT<GameSettingCollection> fMagicUnitsPerFoot("fMagicUnitsPerFoot", 22.0f);
}   // namespace f4m_142a3ab40

// @f4 0x142a3aba0
// `dynamic initializer for 'fMagicVACNoPartTargetedMult''   magicformulas.cpp:213
namespace f4m_142a3abb0 {
// src: PC_PDB_2019 0x142a3abb0: fMagicVACNoPartTargetedMult. One definition, two functions: its dynamic initializer 0x142a3abb0 and its atexit
// destructor 0x142ba8220.
SettingT<GameSettingCollection> fMagicVACNoPartTargetedMult("fMagicVACNoPartTargetedMult", 0.1f);
}   // namespace f4m_142a3abb0

// @f4 0x142a3ac10
// `dynamic initializer for 'fMagicVACPartTargetedMult''   magicformulas.cpp:212
namespace f4m_142a3ac20 {
// src: PC_PDB_2019 0x142a3ac20: fMagicVACPartTargetedMult. One definition, two functions: its dynamic initializer 0x142a3ac20 and its atexit
// destructor 0x142ba8260.
SettingT<GameSettingCollection> fMagicVACPartTargetedMult("fMagicVACPartTargetedMult", 0.1f);
}   // namespace f4m_142a3ac20

// @f4 0x142a3ac80
// `dynamic initializer for 'fMagicWardPowerMaxBase''   magicformulas.cpp:481
namespace f4m_142a3ac90 {
// src: PC_PDB_2019 0x142a3ac90: fMagicWardPowerMaxBase. One definition, two functions: its dynamic initializer 0x142a3ac90 and its atexit
// destructor 0x142ba82a0.
SettingT<GameSettingCollection> fMagicWardPowerMaxBase("fMagicWardPowerMaxBase", 0.5f);
}   // namespace f4m_142a3ac90

// @f4 0x142a3acf0
// `dynamic initializer for 'fMagicWardPowerMaxMult''   magicformulas.cpp:482
namespace f4m_142a3ad00 {
// src: PC_PDB_2019 0x142a3ad00: fMagicWardPowerMaxMult. One definition, two functions: its dynamic initializer 0x142a3ad00 and its atexit
// destructor 0x142ba82e0.
SettingT<GameSettingCollection> fMagicWardPowerMaxMult("fMagicWardPowerMaxMult", 0.0f);
}   // namespace f4m_142a3ad00

// @f4 0x142a3ad60
// `dynamic initializer for 'fMagickaReturnBase''   magicformulas.cpp:93
namespace f4m_142a3ad70 {
// src: PC_PDB_2019 0x142a3ad70: fMagickaReturnBase. One definition, two functions: its dynamic initializer 0x142a3ad70 and its atexit
// destructor 0x142ba8320.
SettingT<GameSettingCollection> fMagickaReturnBase("fMagickaReturnBase", 0.75f);
}   // namespace f4m_142a3ad70

// @f4 0x142a3add0
// `dynamic initializer for 'fMagickaReturnMult''   magicformulas.cpp:94
namespace f4m_142a3ade0 {
// src: PC_PDB_2019 0x142a3ade0: fMagickaReturnMult. One definition, two functions: its dynamic initializer 0x142a3ade0 and its atexit
// destructor 0x142ba8360.
SettingT<GameSettingCollection> fMagickaReturnMult("fMagickaReturnMult", 0.02f);
}   // namespace f4m_142a3ade0

// @f4 0x142a3ae40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a3ae50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a3ae50

// @f4 0x142a3ae60
// `dynamic initializer for 'fModelReferenceEffectMaxWaitTime''   magicformulas.cpp:228
namespace f4m_142a3ae70 {
// src: PC_PDB_2019 0x142a3ae70: fModelReferenceEffectMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a3ae70 and its atexit
// destructor 0x142ba83a0.
SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime("fModelReferenceEffectMaxWaitTime", 3.0f);
}   // namespace f4m_142a3ae70

// @f4 0x142a3aed0
// `dynamic initializer for 'fReflectedAbsorbChanceReduction''   magicformulas.cpp:206
namespace f4m_142a3aee0 {
// src: PC_PDB_2019 0x142a3aee0: fReflectedAbsorbChanceReduction. One definition, two functions: its dynamic initializer 0x142a3aee0 and its atexit
// destructor 0x142ba83e0.
SettingT<GameSettingCollection> fReflectedAbsorbChanceReduction("fReflectedAbsorbChanceReduction", 0.5f);
}   // namespace f4m_142a3aee0

// @f4 0x142a3af40
// `dynamic initializer for 'fScrollCostMult''   magicformulas.cpp:200
namespace f4m_142a3af50 {
// src: PC_PDB_2019 0x142a3af50: fScrollCostMult. One definition, two functions: its dynamic initializer 0x142a3af50 and its atexit
// destructor 0x142ba8420.
SettingT<GameSettingCollection> fScrollCostMult("fScrollCostMult", 0.5f);
}   // namespace f4m_142a3af50

// @f4 0x142a3afb0
// `dynamic initializer for 'fShockBoltGrowWidth''   magicformulas.cpp:164
namespace f4m_142a3afc0 {
// src: PC_PDB_2019 0x142a3afc0: fShockBoltGrowWidth. One definition, two functions: its dynamic initializer 0x142a3afc0 and its atexit
// destructor 0x142ba8460.
SettingT<GameSettingCollection> fShockBoltGrowWidth("fShockBoltGrowWidth", 1.0f);
}   // namespace f4m_142a3afc0

// @f4 0x142a3b020
// `dynamic initializer for 'fShockBoltSmallWidth''   magicformulas.cpp:163
namespace f4m_142a3b030 {
// src: PC_PDB_2019 0x142a3b030: fShockBoltSmallWidth. One definition, two functions: its dynamic initializer 0x142a3b030 and its atexit
// destructor 0x142ba84a0.
SettingT<GameSettingCollection> fShockBoltSmallWidth("fShockBoltSmallWidth", 3.0f);
}   // namespace f4m_142a3b030

// @f4 0x142a3b090
// `dynamic initializer for 'fShockBoltsLength''   magicformulas.cpp:160
namespace f4m_142a3b0a0 {
// src: PC_PDB_2019 0x142a3b0a0: fShockBoltsLength. One definition, two functions: its dynamic initializer 0x142a3b0a0 and its atexit
// destructor 0x142ba84e0.
SettingT<GameSettingCollection> fShockBoltsLength("fShockBoltsLength", 1024.0f);
}   // namespace f4m_142a3b0a0

// @f4 0x142a3b100
// `dynamic initializer for 'fShockBoltsRadius''   magicformulas.cpp:161
namespace f4m_142a3b110 {
// src: PC_PDB_2019 0x142a3b110: fShockBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b110 and its atexit
// destructor 0x142ba8520.
SettingT<GameSettingCollection> fShockBoltsRadius("fShockBoltsRadius", 48.0f);
}   // namespace f4m_142a3b110

// @f4 0x142a3b170
// `dynamic initializer for 'fShockBoltsRadiusStrength''   magicformulas.cpp:162
namespace f4m_142a3b180 {
// src: PC_PDB_2019 0x142a3b180: fShockBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b180 and its atexit
// destructor 0x142ba8560.
SettingT<GameSettingCollection> fShockBoltsRadiusStrength("fShockBoltsRadiusStrength", 3.0f);
}   // namespace f4m_142a3b180

// @f4 0x142a3b1e0
// `dynamic initializer for 'fShockBranchBoltsRadius''   magicformulas.cpp:184
namespace f4m_142a3b1f0 {
// src: PC_PDB_2019 0x142a3b1f0: fShockBranchBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b1f0 and its atexit
// destructor 0x142ba85a0.
SettingT<GameSettingCollection> fShockBranchBoltsRadius("fShockBranchBoltsRadius", 24.0f);
}   // namespace f4m_142a3b1f0

// @f4 0x142a3b250
// `dynamic initializer for 'fShockBranchBoltsRadiusStrength''   magicformulas.cpp:185
namespace f4m_142a3b260 {
// src: PC_PDB_2019 0x142a3b260: fShockBranchBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b260 and its atexit
// destructor 0x142ba85e0.
SettingT<GameSettingCollection> fShockBranchBoltsRadiusStrength("fShockBranchBoltsRadiusStrength", 3.0f);
}   // namespace f4m_142a3b260

// @f4 0x142a3b2c0
// `dynamic initializer for 'fShockBranchLifetime''   magicformulas.cpp:190
namespace f4m_142a3b2d0 {
// src: PC_PDB_2019 0x142a3b2d0: fShockBranchLifetime. One definition, two functions: its dynamic initializer 0x142a3b2d0 and its atexit
// destructor 0x142ba8620.
SettingT<GameSettingCollection> fShockBranchLifetime("fShockBranchLifetime", 1.0f);
}   // namespace f4m_142a3b2d0

// @f4 0x142a3b330
// `dynamic initializer for 'fShockBranchSegmentLength''   magicformulas.cpp:187
namespace f4m_142a3b340 {
// src: PC_PDB_2019 0x142a3b340: fShockBranchSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b340 and its atexit
// destructor 0x142ba8660.
SettingT<GameSettingCollection> fShockBranchSegmentLength("fShockBranchSegmentLength", 32.0f);
}   // namespace f4m_142a3b340

// @f4 0x142a3b3a0
// `dynamic initializer for 'fShockBranchSegmentVariance''   magicformulas.cpp:188
namespace f4m_142a3b3b0 {
// src: PC_PDB_2019 0x142a3b3b0: fShockBranchSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b3b0 and its atexit
// destructor 0x142ba86a0.
SettingT<GameSettingCollection> fShockBranchSegmentVariance("fShockBranchSegmentVariance", 20.0f);
}   // namespace f4m_142a3b3b0

// @f4 0x142a3b410
// `dynamic initializer for 'fShockBranchSubSegmentVariance''   magicformulas.cpp:189
namespace f4m_142a3b420 {
// src: PC_PDB_2019 0x142a3b420: fShockBranchSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b420 and its atexit
// destructor 0x142ba86e0.
SettingT<GameSettingCollection> fShockBranchSubSegmentVariance("fSubSegmentVariance", 0.0f);
}   // namespace f4m_142a3b420

// @f4 0x142a3b480
// `dynamic initializer for 'fShockCastVOffset''   magicformulas.cpp:166
namespace f4m_142a3b490 {
// src: PC_PDB_2019 0x142a3b490: fShockCastVOffset. One definition, two functions: its dynamic initializer 0x142a3b490 and its atexit
// destructor 0x142ba8720.
SettingT<GameSettingCollection> fShockCastVOffset("fShockCastVOffset", -5.0f);
}   // namespace f4m_142a3b490

// @f4 0x142a3b4f0
// `dynamic initializer for 'fShockCoreColorB''   magicformulas.cpp:170
namespace f4m_142a3b500 {
// src: PC_PDB_2019 0x142a3b500: fShockCoreColorB. One definition, two functions: its dynamic initializer 0x142a3b500 and its atexit
// destructor 0x142ba8760.
SettingT<GameSettingCollection> fShockCoreColorB("fShockCoreColorB", 1.0f);
}   // namespace f4m_142a3b500

// @f4 0x142a3b560
// `dynamic initializer for 'fShockCoreColorG''   magicformulas.cpp:169
namespace f4m_142a3b570 {
// src: PC_PDB_2019 0x142a3b570: fShockCoreColorG. One definition, two functions: its dynamic initializer 0x142a3b570 and its atexit
// destructor 0x142ba87a0.
SettingT<GameSettingCollection> fShockCoreColorG("fShockCoreColorG", 1.0f);
}   // namespace f4m_142a3b570

// @f4 0x142a3b5d0
// `dynamic initializer for 'fShockCoreColorR''   magicformulas.cpp:168
namespace f4m_142a3b5e0 {
// src: PC_PDB_2019 0x142a3b5e0: fShockCoreColorR. One definition, two functions: its dynamic initializer 0x142a3b5e0 and its atexit
// destructor 0x142ba87e0.
SettingT<GameSettingCollection> fShockCoreColorR("fShockCoreColorR", 1.0f);
}   // namespace f4m_142a3b5e0

// @f4 0x142a3b640
// `dynamic initializer for 'fShockGlowColorB''   magicformulas.cpp:174
namespace f4m_142a3b650 {
// src: PC_PDB_2019 0x142a3b650: fShockGlowColorB. One definition, two functions: its dynamic initializer 0x142a3b650 and its atexit
// destructor 0x142ba8820.
SettingT<GameSettingCollection> fShockGlowColorB("fShockGlowColorB", 1.0f);
}   // namespace f4m_142a3b650

// @f4 0x142a3b6b0
// `dynamic initializer for 'fShockGlowColorG''   magicformulas.cpp:173
namespace f4m_142a3b6c0 {
// src: PC_PDB_2019 0x142a3b6c0: fShockGlowColorG. One definition, two functions: its dynamic initializer 0x142a3b6c0 and its atexit
// destructor 0x142ba8860.
SettingT<GameSettingCollection> fShockGlowColorG("fShockGlowColorG", 0.6f);
}   // namespace f4m_142a3b6c0

// @f4 0x142a3b720
// `dynamic initializer for 'fShockGlowColorR''   magicformulas.cpp:172
namespace f4m_142a3b730 {
// src: PC_PDB_2019 0x142a3b730: fShockGlowColorR. One definition, two functions: its dynamic initializer 0x142a3b730 and its atexit
// destructor 0x142ba88a0.
SettingT<GameSettingCollection> fShockGlowColorR("fShockGlowColorR", 0.0f);
}   // namespace f4m_142a3b730

// @f4 0x142a3b790
// `dynamic initializer for 'fShockSegmentLength''   magicformulas.cpp:177
namespace f4m_142a3b7a0 {
// src: PC_PDB_2019 0x142a3b7a0: fShockSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b7a0 and its atexit
// destructor 0x142ba88e0.
SettingT<GameSettingCollection> fShockSegmentLength("fShockSegmentLength", 32.0f);
}   // namespace f4m_142a3b7a0

// @f4 0x142a3b800
// `dynamic initializer for 'fShockSegmentVariance''   magicformulas.cpp:178
namespace f4m_142a3b810 {
// src: PC_PDB_2019 0x142a3b810: fShockSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b810 and its atexit
// destructor 0x142ba8920.
SettingT<GameSettingCollection> fShockSegmentVariance("fShockSegmentVariance", 20.0f);
}   // namespace f4m_142a3b810

// @f4 0x142a3b870
// `dynamic initializer for 'fShockSubSegmentVariance''   magicformulas.cpp:181
namespace f4m_142a3b880 {
// src: PC_PDB_2019 0x142a3b880: fShockSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b880 and its atexit
// destructor 0x142ba8960.
SettingT<GameSettingCollection> fShockSubSegmentVariance("fShockSubSegmentVariance", 0.0f);
}   // namespace f4m_142a3b880

// @f4 0x142a3b8e0
// `dynamic initializer for 'fShoutTime1''   magicformulas.cpp:217
namespace f4m_142a3b8f0 {
// src: PC_PDB_2019 0x142a3b8f0: fShoutTime1. One definition, two functions: its dynamic initializer 0x142a3b8f0 and its atexit
// destructor 0x142ba89a0.
SettingT<GameSettingCollection> fShoutTime1("fShoutTime1", 0.2f);
}   // namespace f4m_142a3b8f0

// @f4 0x142a3b950
// `dynamic initializer for 'fShoutTime2''   magicformulas.cpp:218
namespace f4m_142a3b960 {
// src: PC_PDB_2019 0x142a3b960: fShoutTime2. One definition, two functions: its dynamic initializer 0x142a3b960 and its atexit
// destructor 0x142ba89e0.
SettingT<GameSettingCollection> fShoutTime2("fShoutTime2", 0.9f);
}   // namespace f4m_142a3b960

// @f4 0x142a3b9c0
// `dynamic initializer for 'fShoutTimeout''   magicformulas.cpp:219
namespace f4m_142a3b9d0 {
// src: PC_PDB_2019 0x142a3b9d0: fShoutTimeout. One definition, two functions: its dynamic initializer 0x142a3b9d0 and its atexit
// destructor 0x142ba8a20.
SettingT<GameSettingCollection> fShoutTimeout("fShoutTimeout", 8.0f);
}   // namespace f4m_142a3b9d0

// @f4 0x142a3ba30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a3ba40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a3ba40

// @f4 0x142a3ba50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a3ba60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a3ba60

// @f4 0x142a3ba70
// `dynamic initializer for 'fSpellmakingGoldMult''   magicformulas.cpp:105
namespace f4m_142a3ba80 {
// src: PC_PDB_2019 0x142a3ba80: fSpellmakingGoldMult. One definition, two functions: its dynamic initializer 0x142a3ba80 and its atexit
// destructor 0x142ba8a60.
SettingT<GameSettingCollection> fSpellmakingGoldMult("fSpellmakingGoldMult", 1.0f);
}   // namespace f4m_142a3ba80

// @f4 0x142a3bae0
// `dynamic initializer for 'fSummonDistanceCheckThreshold''   magicformulas.cpp:234
namespace f4m_142a3baf0 {
// src: PC_PDB_2019 0x142a3baf0: fSummonDistanceCheckThreshold. One definition, two functions: its dynamic initializer 0x142a3baf0 and its atexit
// destructor 0x142ba8aa0.
SettingT<GameSettingCollection> fSummonDistanceCheckThreshold("fSummonDistanceCheckThreshold", 750.0f);
}   // namespace f4m_142a3baf0

// @f4 0x142a3bb50
// `dynamic initializer for 'fSummonedCreatureSearchRadius''   magicformulas.cpp:204
namespace f4m_142a3bb60 {
// src: PC_PDB_2019 0x142a3bb60: fSummonedCreatureSearchRadius. One definition, two functions: its dynamic initializer 0x142a3bb60 and its atexit
// destructor 0x142ba8ae0.
SettingT<GameSettingCollection> fSummonedCreatureSearchRadius("fSummonedCreatureSearchRadius", 512.0f);
}   // namespace f4m_142a3bb60

// @f4 0x142a3bbc0
// `dynamic initializer for 'fVANSButtonHeldThreshold''   magicformulas.cpp:247
namespace f4m_142a3bbd0 {
// src: PC_PDB_2019 0x142a3bbd0: fVANSButtonHeldThreshold. One definition, two functions: its dynamic initializer 0x142a3bbd0 and its atexit
// destructor 0x142ba8b20.
SettingT<GameSettingCollection> fVANSButtonHeldThreshold("fVANSButtonHeldThreshold", 0.25f);
}   // namespace f4m_142a3bbd0

// @f4 0x142a3bc30
// `dynamic initializer for 'fWardAngleForExplosions''   magicformulas.cpp:250
namespace f4m_142a3bc40 {
// src: PC_PDB_2019 0x142a3bc40: fWardAngleForExplosions. One definition, two functions: its dynamic initializer 0x142a3bc40 and its atexit
// destructor 0x142ba8b60.
SettingT<GameSettingCollection> fWardAngleForExplosions("fWardAngleForExplosions", 90.0f);
}   // namespace f4m_142a3bc40

// @f4 0x142a3bca0
// `dynamic initializer for 'fWortAlchmult''   magicformulas.cpp:101
namespace f4m_142a3bcb0 {
// src: PC_PDB_2019 0x142a3bcb0: fWortAlchmult. One definition, two functions: its dynamic initializer 0x142a3bcb0 and its atexit
// destructor 0x142ba8ba0.
SettingT<GameSettingCollection> fWortAlchmult("fWortalchmult", 1.0f);
}   // namespace f4m_142a3bcb0

// @f4 0x142a3bd10
// `dynamic initializer for 'fWortFailSkillUseMagnitude''   magicformulas.cpp:103
namespace f4m_142a3bd20 {
// src: PC_PDB_2019 0x142a3bd20: fWortFailSkillUseMagnitude. One definition, two functions: its dynamic initializer 0x142a3bd20 and its atexit
// destructor 0x142ba8be0.
SettingT<GameSettingCollection> fWortFailSkillUseMagnitude("fWortFailSkillUseMagnitude", 1.0f);
}   // namespace f4m_142a3bd20

// @f4 0x142a3bd80
// `dynamic initializer for 'fWortStrMult''   magicformulas.cpp:102
namespace f4m_142a3bd90 {
// src: PC_PDB_2019 0x142a3bd90: fWortStrMult. One definition, two functions: its dynamic initializer 0x142a3bd90 and its atexit
// destructor 0x142ba8c20.
SettingT<GameSettingCollection> fWortStrMult("fWortStrMult", 0.2f);
}   // namespace f4m_142a3bd90

// @f4 0x142a3bdf0
// `dynamic initializer for 'fWortcraftChanceIntDenom''   magicformulas.cpp:96
namespace f4m_142a3be00 {
// src: PC_PDB_2019 0x142a3be00: fWortcraftChanceIntDenom. One definition, two functions: its dynamic initializer 0x142a3be00 and its atexit
// destructor 0x142ba8c60.
SettingT<GameSettingCollection> fWortcraftChanceIntDenom("fWortcraftChanceIntDenom", 5.0f);
}   // namespace f4m_142a3be00

// @f4 0x142a3be60
// `dynamic initializer for 'fWortcraftChanceLuckDenom''   magicformulas.cpp:97
namespace f4m_142a3be70 {
// src: PC_PDB_2019 0x142a3be70: fWortcraftChanceLuckDenom. One definition, two functions: its dynamic initializer 0x142a3be70 and its atexit
// destructor 0x142ba8ca0.
SettingT<GameSettingCollection> fWortcraftChanceLuckDenom("fWortcraftChanceLuckDenom", 10.0f);
}   // namespace f4m_142a3be70

// @f4 0x142a3bed0
// `dynamic initializer for 'fWortcraftStrChanceDenom''   magicformulas.cpp:98
namespace f4m_142a3bee0 {
// src: PC_PDB_2019 0x142a3bee0: fWortcraftStrChanceDenom. One definition, two functions: its dynamic initializer 0x142a3bee0 and its atexit
// destructor 0x142ba8ce0.
SettingT<GameSettingCollection> fWortcraftStrChanceDenom("fWortcraftStrChanceDenom", 4.0f);
}   // namespace f4m_142a3bee0

// @f4 0x142a3bf40
// `dynamic initializer for 'fWortcraftStrCostDenom''   magicformulas.cpp:99
namespace f4m_142a3bf50 {
// src: PC_PDB_2019 0x142a3bf50: fWortcraftStrCostDenom. One definition, two functions: its dynamic initializer 0x142a3bf50 and its atexit
// destructor 0x142ba8d20.
SettingT<GameSettingCollection> fWortcraftStrCostDenom("fWortcraftStrCostDenom", 10.0f);
}   // namespace f4m_142a3bf50

// @f4 0x142a3bfb0
// `dynamic initializer for 'iCommonSoulActorLevel''   magicformulas.cpp:238
namespace f4m_142a3bfc0 {
// src: PC_PDB_2019 0x142a3bfc0: iCommonSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3bfc0 and its atexit
// destructor 0x142ba8d60.
SettingT<GameSettingCollection> iCommonSoulActorLevel("iCommonSoulActorLevel", 8);
}   // namespace f4m_142a3bfc0

// @f4 0x142a3c010
// `dynamic initializer for 'iGrandSoulActorLevel''   magicformulas.cpp:240
namespace f4m_142a3c020 {
// src: PC_PDB_2019 0x142a3c020: iGrandSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c020 and its atexit
// destructor 0x142ba8da0.
SettingT<GameSettingCollection> iGrandSoulActorLevel("iGrandSoulActorLevel", 19);
}   // namespace f4m_142a3c020

// @f4 0x142a3c070
// `dynamic initializer for 'iGreaterSoulActorLevel''   magicformulas.cpp:239
namespace f4m_142a3c080 {
// src: PC_PDB_2019 0x142a3c080: iGreaterSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c080 and its atexit
// destructor 0x142ba8de0.
SettingT<GameSettingCollection> iGreaterSoulActorLevel("iGreaterSoulActorLevel", 14);
}   // namespace f4m_142a3c080

// @f4 0x142a3c0d0
// `dynamic initializer for 'iLesserSoulActorLevel''   magicformulas.cpp:237
namespace f4m_142a3c0e0 {
// src: PC_PDB_2019 0x142a3c0e0: iLesserSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c0e0 and its atexit
// destructor 0x142ba8e20.
SettingT<GameSettingCollection> iLesserSoulActorLevel("iLesserSoulActorLevel", 2);
}   // namespace f4m_142a3c0e0

// @f4 0x142a3c130
// `dynamic initializer for 'iMagicGuideWaypoints''   magicformulas.cpp:243
namespace f4m_142a3c140 {
// src: PC_PDB_2019 0x142a3c140: iMagicGuideWaypoints. One definition, two functions: its dynamic initializer 0x142a3c140 and its atexit
// destructor 0x142ba8e60.
SettingT<GameSettingCollection> iMagicGuideWaypoints("iMagicGuideWaypoints", 10);
}   // namespace f4m_142a3c140

// @f4 0x142a3c190
// `dynamic initializer for 'iMagicLightMaxCount''   magicformulas.cpp:112
namespace f4m_142a3c1a0 {
// src: PC_PDB_2019 0x142a3c1a0: iMagicLightMaxCount. One definition, two functions: its dynamic initializer 0x142a3c1a0 and its atexit
// destructor 0x142ba8ea0.
SettingT<GameSettingCollection> iMagicLightMaxCount("iMagicLightMaxCount", 4);
}   // namespace f4m_142a3c1a0

// @f4 0x142a3c1f0
// `dynamic initializer for 'iMaxPlayerRunes''   magicformulas.cpp:559
namespace f4m_142a3c200 {
// src: PC_PDB_2019 0x142a3c200: iMaxPlayerRunes. One definition, two functions: its dynamic initializer 0x142a3c200 and its atexit
// destructor 0x142ba8ee0.
SettingT<GameSettingCollection> iMaxPlayerRunes("iMaxPlayerRunes", 6);
}   // namespace f4m_142a3c200

// @f4 0x142a3c250
// `dynamic initializer for 'iMaxSummonedCreatures''   magicformulas.cpp:202
namespace f4m_142a3c260 {
// src: PC_PDB_2019 0x142a3c260: iMaxSummonedCreatures. One definition, two functions: its dynamic initializer 0x142a3c260 and its atexit
// destructor 0x142ba8f20.
SettingT<GameSettingCollection> iMaxSummonedCreatures("iMaxSummonedCreatures", 1);
}   // namespace f4m_142a3c260

// @f4 0x142a3c2b0
// `dynamic initializer for 'iShockBranchNumBolts''   magicformulas.cpp:183
namespace f4m_142a3c2c0 {
// src: PC_PDB_2019 0x142a3c2c0: iShockBranchNumBolts. One definition, two functions: its dynamic initializer 0x142a3c2c0 and its atexit
// destructor 0x142ba8f60.
SettingT<GameSettingCollection> iShockBranchNumBolts("iShockBranchNumBolts", 3);
}   // namespace f4m_142a3c2c0

// @f4 0x142a3c310
// `dynamic initializer for 'iShockBranchSegmentsPerBolt''   magicformulas.cpp:186
namespace f4m_142a3c320 {
// src: PC_PDB_2019 0x142a3c320: iShockBranchSegmentsPerBolt. One definition, two functions: its dynamic initializer 0x142a3c320 and its atexit
// destructor 0x142ba8fa0.
SettingT<GameSettingCollection> iShockBranchSegmentsPerBolt("iShockBranchSegmentsPerBolt", 50);
}   // namespace f4m_142a3c320

// @f4 0x142a3c370
// `dynamic initializer for 'iShockDebug''   magicformulas.cpp:192
namespace f4m_142a3c380 {
// src: PC_PDB_2019 0x142a3c380: iShockDebug. One definition, two functions: its dynamic initializer 0x142a3c380 and its atexit
// destructor 0x142ba8fe0.
SettingT<GameSettingCollection> iShockDebug("iShockDebug", 0);
}   // namespace f4m_142a3c380

// @f4 0x142a3c3d0
// `dynamic initializer for 'iShockNumBolts''   magicformulas.cpp:165
namespace f4m_142a3c3e0 {
// src: PC_PDB_2019 0x142a3c3e0: iShockNumBolts. One definition, two functions: its dynamic initializer 0x142a3c3e0 and its atexit
// destructor 0x142ba9020.
SettingT<GameSettingCollection> iShockNumBolts("iShockNumBolts", 8);
}   // namespace f4m_142a3c3e0

// @f4 0x142a3c430
// `dynamic initializer for 'iShockSegmentsPerBolt''   magicformulas.cpp:176
namespace f4m_142a3c440 {
// src: PC_PDB_2019 0x142a3c440: iShockSegmentsPerBolt. One definition, two functions: its dynamic initializer 0x142a3c440 and its atexit
// destructor 0x142ba9060.
SettingT<GameSettingCollection> iShockSegmentsPerBolt("iShockSegmentsPerBolt", 25);
}   // namespace f4m_142a3c440

// @f4 0x142a3c490
// `dynamic initializer for 'iShockSubSegments''   magicformulas.cpp:180
namespace f4m_142a3c4a0 {
// src: PC_PDB_2019 0x142a3c4a0: iShockSubSegments. One definition, two functions: its dynamic initializer 0x142a3c4a0 and its atexit
// destructor 0x142ba90a0.
SettingT<GameSettingCollection> iShockSubSegments("iShockSubSegments", 1);
}   // namespace f4m_142a3c4a0

// @f4 0x142a3c4f0
// `dynamic initializer for 'sMagicGuideNoMarker''   magicformulas.cpp:245
namespace f4m_142a3c500 {
// src: PC_PDB_2019 0x142a3c500: sMagicGuideNoMarker. One definition, two functions: its dynamic initializer 0x142a3c500 and its atexit
// destructor 0x142ba90e0.
SettingT<GameSettingCollection> sMagicGuideNoMarker("sMagicGuideNoMarker", "You must have an active quest or have placed a marker on the map.");
}   // namespace f4m_142a3c500

// @f4 0x142a3c550
// `dynamic initializer for 'sMagicGuideNoPath''   magicformulas.cpp:246
namespace f4m_142a3c560 {
// src: PC_PDB_2019 0x142a3c560: sMagicGuideNoPath. One definition, two functions: its dynamic initializer 0x142a3c560 and its atexit
// destructor 0x142ba9120.
SettingT<GameSettingCollection> sMagicGuideNoPath("sMagicGuideNoPath", "There's no way to get to the nearest active quest location or map marker.");
}   // namespace f4m_142a3c560

// @f4 0x142a3c5b0
// `dynamic initializer for 'sMagicSlowTimeNoRecast''   magicformulas.cpp:143
namespace f4m_142a3c5c0 {
// src: PC_PDB_2019 0x142a3c5c0: sMagicSlowTimeNoRecast. One definition, two functions: its dynamic initializer 0x142a3c5c0 and its atexit
// destructor 0x142ba9160.
SettingT<GameSettingCollection> sMagicSlowTimeNoRecast("sMagicSlowTimeNoRecast", "Time is already slowed.");
}   // namespace f4m_142a3c5c0

// @f4 0x142a3c610
// `dynamic initializer for 'sMagicTelekinesisNoRecast''   magicformulas.cpp:142
namespace f4m_142a3c620 {
// src: PC_PDB_2019 0x142a3c620: sMagicTelekinesisNoRecast. One definition, two functions: its dynamic initializer 0x142a3c620 and its atexit
// destructor 0x142ba91a0.
SettingT<GameSettingCollection> sMagicTelekinesisNoRecast("sMagicTelekinesisNoRecast", "You're already holding something.");
}   // namespace f4m_142a3c620

// @f4 0x142a3c670
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a3c680 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459dc3a4;
extern float DAT_1459dc3a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459dc3a4 = fBS2HkScaleSC_f;
	DAT_1459dc3a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a3c680

// @f4 0x142a3c6a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a3c6b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459dc394;
extern float DAT_1459dc398;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459dc394 = fHk2BSScaleSC;
	DAT_1459dc398 = fHk2BSScaleSC;
}
}   // namespace f4m_142a3c6b0

// @f4 0x142ba66e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142ba66f0 {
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
void DestroyNiPtrArray_142ba66f0() {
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
}   // namespace f4m_142ba66f0

// @f4 0x142ba6740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142ba6750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142ba6750

// @f4 0x142ba6750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142ba6760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142ba6760

// @f4 0x142ba6760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142ba6770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142ba6770

// @f4 0x142ba6770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142ba6780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142ba6780

// @f4 0x142ba6780
// `dynamic atexit destructor for 'VANSpellObject''
namespace f4m_142ba6790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VANSpellObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VANSpellObject() { BGSDefaultObject_dtor(&VANSpellObject_f); }
}   // namespace f4m_142ba6790

// @f4 0x142ba6790
// `dynamic atexit destructor for 'fActiveEffectConditionUpdateInterval''
namespace f4m_142ba67a0 {
// src: PC_PDB_2019 0x142a37d30: fActiveEffectConditionUpdateInterval. One definition, two functions: its dynamic initializer 0x142a37d30 and its atexit
// destructor 0x142ba67a0.
SettingT<GameSettingCollection> fActiveEffectConditionUpdateInterval("fActiveEffectConditionUpdateInterval", 1.0f);
}   // namespace f4m_142ba67a0

// @f4 0x142ba67d0
// `dynamic atexit destructor for 'fAddictionUsageMonitorThreshold''
namespace f4m_142ba67e0 {
// src: PC_PDB_2019 0x142a37da0: fAddictionUsageMonitorThreshold. One definition, two functions: its dynamic initializer 0x142a37da0 and its atexit
// destructor 0x142ba67e0.
SettingT<GameSettingCollection> fAddictionUsageMonitorThreshold("fAddictionUsageMonitorThreshold", 25.0f);
}   // namespace f4m_142ba67e0

// @f4 0x142ba6810
// `dynamic atexit destructor for 'fAlchemyGoldMult''
namespace f4m_142ba6820 {
// src: PC_PDB_2019 0x142a37e10: fAlchemyGoldMult. One definition, two functions: its dynamic initializer 0x142a37e10 and its atexit
// destructor 0x142ba6820.
SettingT<GameSettingCollection> fAlchemyGoldMult("fAlchemyGoldMult", 1.0f);
}   // namespace f4m_142ba6820

// @f4 0x142ba6850
// `dynamic atexit destructor for 'fConcussionTimer''
namespace f4m_142ba6860 {
// src: PC_PDB_2019 0x142a37ea0: fConcussionTimer. One definition, two functions: its dynamic initializer 0x142a37ea0 and its atexit
// destructor 0x142ba6860.
SettingT<GameSettingCollection> fConcussionTimer("fConcussionTimer", 15.0f);
}   // namespace f4m_142ba6860

// @f4 0x142ba6890
// `dynamic atexit destructor for 'fEnchantmentGoldMult''
namespace f4m_142ba68a0 {
// src: PC_PDB_2019 0x142a37f10: fEnchantmentGoldMult. One definition, two functions: its dynamic initializer 0x142a37f10 and its atexit
// destructor 0x142ba68a0.
SettingT<GameSettingCollection> fEnchantmentGoldMult("fEnchantmentGoldMult", 1.0f);
}   // namespace f4m_142ba68a0

// @f4 0x142ba68d0
// `dynamic atexit destructor for 'fHazardMaxWaitTime''
namespace f4m_142ba68e0 {
// src: PC_PDB_2019 0x142a37f80: fHazardMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a37f80 and its atexit
// destructor 0x142ba68e0.
SettingT<GameSettingCollection> fHazardMaxWaitTime("fHazardMaxWaitTime", 3.0f);
}   // namespace f4m_142ba68e0

// @f4 0x142ba6910
// `dynamic atexit destructor for 'fHazardSpacingMult''
namespace f4m_142ba6920 {
// src: PC_PDB_2019 0x142a37ff0: fHazardSpacingMult. One definition, two functions: its dynamic initializer 0x142a37ff0 and its atexit
// destructor 0x142ba6920.
SettingT<GameSettingCollection> fHazardSpacingMult("fHazardSpacingMult", 0.8f);
}   // namespace f4m_142ba6920

// @f4 0x142ba6950
// `dynamic atexit destructor for 'fItemPointsMult''
namespace f4m_142ba6960 {
// src: PC_PDB_2019 0x142a38060: fItemPointsMult. One definition, two functions: its dynamic initializer 0x142a38060 and its atexit
// destructor 0x142ba6960.
SettingT<GameSettingCollection> fItemPointsMult("fItemPointsMult", 1.0f);
}   // namespace f4m_142ba6960

// @f4 0x142ba6990
// `dynamic atexit destructor for 'fMagicAbsorbDistanceReachMult''
namespace f4m_142ba69a0 {
// src: PC_PDB_2019 0x142a380d0: fMagicAbsorbDistanceReachMult. One definition, two functions: its dynamic initializer 0x142a380d0 and its atexit
// destructor 0x142ba69a0.
SettingT<GameSettingCollection> fMagicAbsorbDistanceReachMult("fMagicAbsorbDistanceReachMult", 3.0f);
}   // namespace f4m_142ba69a0

// @f4 0x142ba69d0
// `dynamic atexit destructor for 'fMagicAbsorbVisualTimer''
namespace f4m_142ba69e0 {
// src: PC_PDB_2019 0x142a38140: fMagicAbsorbVisualTimer. One definition, two functions: its dynamic initializer 0x142a38140 and its atexit
// destructor 0x142ba69e0.
SettingT<GameSettingCollection> fMagicAbsorbVisualTimer("fMagicAbsorbVisualTimer", 4.0f);
}   // namespace f4m_142ba69e0

// @f4 0x142ba6a10
// `dynamic atexit destructor for 'fMagicAccumulatingModifierEffectHoldDuration''
namespace f4m_142ba6a20 {
// src: PC_PDB_2019 0x142a381b0: fMagicAccumulatingModifierEffectHoldDuration. One definition, two functions: its dynamic initializer 0x142a381b0 and its atexit
// destructor 0x142ba6a20.
SettingT<GameSettingCollection> fMagicAccumulatingModifierEffectHoldDuration("fMagicAccumulatingModifierEffectHoldDuration", 0.5f);
}   // namespace f4m_142ba6a20

// @f4 0x142ba6a50
// `dynamic atexit destructor for 'fMagicAreaBaseCostMult''
namespace f4m_142ba6a60 {
// src: PC_PDB_2019 0x142a38220: fMagicAreaBaseCostMult. One definition, two functions: its dynamic initializer 0x142a38220 and its atexit
// destructor 0x142ba6a60.
SettingT<GameSettingCollection> fMagicAreaBaseCostMult("fMagicAreaBaseCostMult", 0.15f);
}   // namespace f4m_142ba6a60

// @f4 0x142ba6a90
// `dynamic atexit destructor for 'fMagicAreaScale''
namespace f4m_142ba6aa0 {
// src: PC_PDB_2019 0x142a38290: fMagicAreaScale. One definition, two functions: its dynamic initializer 0x142a38290 and its atexit
// destructor 0x142ba6aa0.
SettingT<GameSettingCollection> fMagicAreaScale("fMagicAreaScale", 1.75f);
}   // namespace f4m_142ba6aa0

// @f4 0x142ba6ad0
// `dynamic atexit destructor for 'fMagicAreaScaleMax''
namespace f4m_142ba6ae0 {
// src: PC_PDB_2019 0x142a38300: fMagicAreaScaleMax. One definition, two functions: its dynamic initializer 0x142a38300 and its atexit
// destructor 0x142ba6ae0.
SettingT<GameSettingCollection> fMagicAreaScaleMax("fMagicAreaScaleMax", 100.0f);
}   // namespace f4m_142ba6ae0

// @f4 0x142ba6b10
// `dynamic atexit destructor for 'fMagicAreaScaleMin''
namespace f4m_142ba6b20 {
// src: PC_PDB_2019 0x142a38370: fMagicAreaScaleMin. One definition, two functions: its dynamic initializer 0x142a38370 and its atexit
// destructor 0x142ba6b20.
SettingT<GameSettingCollection> fMagicAreaScaleMin("fMagicAreaScaleMin", 2.5f);
}   // namespace f4m_142ba6b20

// @f4 0x142ba6b50
// `dynamic atexit destructor for 'fMagicBarrierDepth''
namespace f4m_142ba6b60 {
// src: PC_PDB_2019 0x142a383e0: fMagicBarrierDepth. One definition, two functions: its dynamic initializer 0x142a383e0 and its atexit
// destructor 0x142ba6b60.
SettingT<GameSettingCollection> fMagicBarrierDepth("fMagicBarrierDepth", 30.0f);
}   // namespace f4m_142ba6b60

// @f4 0x142ba6b90
// `dynamic atexit destructor for 'fMagicBarrierHeight''
namespace f4m_142ba6ba0 {
// src: PC_PDB_2019 0x142a38450: fMagicBarrierHeight. One definition, two functions: its dynamic initializer 0x142a38450 and its atexit
// destructor 0x142ba6ba0.
SettingT<GameSettingCollection> fMagicBarrierHeight("fMagicBarrierHeight", 500.0f);
}   // namespace f4m_142ba6ba0

// @f4 0x142ba6bd0
// `dynamic atexit destructor for 'fMagicBarrierSpacing''
namespace f4m_142ba6be0 {
// src: PC_PDB_2019 0x142a384c0: fMagicBarrierSpacing. One definition, two functions: its dynamic initializer 0x142a384c0 and its atexit
// destructor 0x142ba6be0.
SettingT<GameSettingCollection> fMagicBarrierSpacing("fMagicBarrierSpacing", 25.0f);
}   // namespace f4m_142ba6be0

// @f4 0x142ba6c10
// `dynamic atexit destructor for 'fMagicBoltDuration''
namespace f4m_142ba6c20 {
// src: PC_PDB_2019 0x142a38530: fMagicBoltDuration. One definition, two functions: its dynamic initializer 0x142a38530 and its atexit
// destructor 0x142ba6c20.
SettingT<GameSettingCollection> fMagicBoltDuration("fMagicBoltDuration", 1.5f);
}   // namespace f4m_142ba6c20

// @f4 0x142ba6c50
// `dynamic atexit destructor for 'fMagicBoltSegmentLength''
namespace f4m_142ba6c60 {
// src: PC_PDB_2019 0x142a385a0: fMagicBoltSegmentLength. One definition, two functions: its dynamic initializer 0x142a385a0 and its atexit
// destructor 0x142ba6c60.
SettingT<GameSettingCollection> fMagicBoltSegmentLength("fMagicBoltSegmentLength", 300.0f);
}   // namespace f4m_142ba6c60

// @f4 0x142ba6c90
// `dynamic atexit destructor for 'fMagicCEEnchantMagOffset''
namespace f4m_142ba6ca0 {
// src: PC_PDB_2019 0x142a38610: fMagicCEEnchantMagOffset. One definition, two functions: its dynamic initializer 0x142a38610 and its atexit
// destructor 0x142ba6ca0.
SettingT<GameSettingCollection> fMagicCEEnchantMagOffset("fMagicCEEnchantMagOffset", 5.0f);
}   // namespace f4m_142ba6ca0

// @f4 0x142ba6cd0
// `dynamic atexit destructor for 'fMagicCasterPCSkillCostBase''
namespace f4m_142ba6ce0 {
// src: PC_PDB_2019 0x142a38680: fMagicCasterPCSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38680 and its atexit
// destructor 0x142ba6ce0.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostBase("fMagicCasterPCSkillCostBase", 0.005f);
}   // namespace f4m_142ba6ce0

// @f4 0x142ba6d10
// `dynamic atexit destructor for 'fMagicCasterPCSkillCostMult''
namespace f4m_142ba6d20 {
// src: PC_PDB_2019 0x142a386f0: fMagicCasterPCSkillCostMult. One definition, two functions: its dynamic initializer 0x142a386f0 and its atexit
// destructor 0x142ba6d20.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostMult("fMagicCasterPCSkillCostMult", 1.0f);
}   // namespace f4m_142ba6d20

// @f4 0x142ba6d50
// `dynamic atexit destructor for 'fMagicCasterSkillCostBase''
namespace f4m_142ba6d60 {
// src: PC_PDB_2019 0x142a38760: fMagicCasterSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38760 and its atexit
// destructor 0x142ba6d60.
SettingT<GameSettingCollection> fMagicCasterSkillCostBase("fMagicCasterSkillCostBase", 0.005f);
}   // namespace f4m_142ba6d60

// @f4 0x142ba6d90
// `dynamic atexit destructor for 'fMagicCasterSkillCostMult''
namespace f4m_142ba6da0 {
// src: PC_PDB_2019 0x142a387d0: fMagicCasterSkillCostMult. One definition, two functions: its dynamic initializer 0x142a387d0 and its atexit
// destructor 0x142ba6da0.
SettingT<GameSettingCollection> fMagicCasterSkillCostMult("fMagicCasterSkillCostMult", 1.0f);
}   // namespace f4m_142ba6da0

// @f4 0x142ba6dd0
// `dynamic atexit destructor for 'fMagicChainExplosionEffectivenessDelta''
namespace f4m_142ba6de0 {
// src: PC_PDB_2019 0x142a38840: fMagicChainExplosionEffectivenessDelta. One definition, two functions: its dynamic initializer 0x142a38840 and its atexit
// destructor 0x142ba6de0.
SettingT<GameSettingCollection> fMagicChainExplosionEffectivenessDelta("fMagicChainExplosionEffectivenessDelta", 0.35f);
}   // namespace f4m_142ba6de0

// @f4 0x142ba6e10
// `dynamic atexit destructor for 'fMagicCloudAreaMin''
namespace f4m_142ba6e20 {
// src: PC_PDB_2019 0x142a388b0: fMagicCloudAreaMin. One definition, two functions: its dynamic initializer 0x142a388b0 and its atexit
// destructor 0x142ba6e20.
SettingT<GameSettingCollection> fMagicCloudAreaMin("fMagicCloudAreaMin", 1.0f);
}   // namespace f4m_142ba6e20

// @f4 0x142ba6e50
// `dynamic atexit destructor for 'fMagicCloudDurationMin''
namespace f4m_142ba6e60 {
// src: PC_PDB_2019 0x142a38920: fMagicCloudDurationMin. One definition, two functions: its dynamic initializer 0x142a38920 and its atexit
// destructor 0x142ba6e60.
SettingT<GameSettingCollection> fMagicCloudDurationMin("fMagicCloudDurationMin", 5.0f);
}   // namespace f4m_142ba6e60

// @f4 0x142ba6e90
// `dynamic atexit destructor for 'fMagicCloudFindTargetTime''
namespace f4m_142ba6ea0 {
// src: PC_PDB_2019 0x142a38990: fMagicCloudFindTargetTime. One definition, two functions: its dynamic initializer 0x142a38990 and its atexit
// destructor 0x142ba6ea0.
SettingT<GameSettingCollection> fMagicCloudFindTargetTime("fMagicCloudFindTargetTime", 0.25f);
}   // namespace f4m_142ba6ea0

// @f4 0x142ba6ed0
// `dynamic atexit destructor for 'fMagicCloudLifeScale''
namespace f4m_142ba6ee0 {
// src: PC_PDB_2019 0x142a38a00: fMagicCloudLifeScale. One definition, two functions: its dynamic initializer 0x142a38a00 and its atexit
// destructor 0x142ba6ee0.
SettingT<GameSettingCollection> fMagicCloudLifeScale("fMagicCloudLifeScale", 0.5f);
}   // namespace f4m_142ba6ee0

// @f4 0x142ba6f10
// `dynamic atexit destructor for 'fMagicCloudSizeScale''
namespace f4m_142ba6f20 {
// src: PC_PDB_2019 0x142a38a70: fMagicCloudSizeScale. One definition, two functions: its dynamic initializer 0x142a38a70 and its atexit
// destructor 0x142ba6f20.
SettingT<GameSettingCollection> fMagicCloudSizeScale("fMagicCloudSizeScale", 2.0f);
}   // namespace f4m_142ba6f20

// @f4 0x142ba6f50
// `dynamic atexit destructor for 'fMagicCloudSlowdownRate''
namespace f4m_142ba6f60 {
// src: PC_PDB_2019 0x142a38ae0: fMagicCloudSlowdownRate. One definition, two functions: its dynamic initializer 0x142a38ae0 and its atexit
// destructor 0x142ba6f60.
SettingT<GameSettingCollection> fMagicCloudSlowdownRate("fMagicCloudSlowdownRate", 0.2f);
}   // namespace f4m_142ba6f60

// @f4 0x142ba6f90
// `dynamic atexit destructor for 'fMagicCloudSpeedBase''
namespace f4m_142ba6fa0 {
// src: PC_PDB_2019 0x142a38b50: fMagicCloudSpeedBase. One definition, two functions: its dynamic initializer 0x142a38b50 and its atexit
// destructor 0x142ba6fa0.
SettingT<GameSettingCollection> fMagicCloudSpeedBase("fMagicCloudSpeedBase", 750.0f);
}   // namespace f4m_142ba6fa0

// @f4 0x142ba6fd0
// `dynamic atexit destructor for 'fMagicCloudSpeedScale''
namespace f4m_142ba6fe0 {
// src: PC_PDB_2019 0x142a38bc0: fMagicCloudSpeedScale. One definition, two functions: its dynamic initializer 0x142a38bc0 and its atexit
// destructor 0x142ba6fe0.
SettingT<GameSettingCollection> fMagicCloudSpeedScale("fMagicCloudSpeedScale", 0.75f);
}   // namespace f4m_142ba6fe0

// @f4 0x142ba7010
// `dynamic atexit destructor for 'fMagicConcentrationNotCasterMaintainedTimer''
namespace f4m_142ba7020 {
// src: PC_PDB_2019 0x142a38c30: fMagicConcentrationNotCasterMaintainedTimer. One definition, two functions: its dynamic initializer 0x142a38c30 and its atexit
// destructor 0x142ba7020.
SettingT<GameSettingCollection> fMagicConcentrationNotCasterMaintainedTimer("fMagicConcentrationNotCasterMaintainedTimer", 1.0f);
}   // namespace f4m_142ba7020

// @f4 0x142ba7050
// `dynamic atexit destructor for 'fMagicCostScale''
namespace f4m_142ba7060 {
// src: PC_PDB_2019 0x142a38ca0: fMagicCostScale. One definition, two functions: its dynamic initializer 0x142a38ca0 and its atexit
// destructor 0x142ba7060.
SettingT<GameSettingCollection> fMagicCostScale("fMagicCostScale", 1.1f);
}   // namespace f4m_142ba7060

// @f4 0x142ba7090
// `dynamic atexit destructor for 'fMagicDefaultAccumulatingModifierEffectRate''
namespace f4m_142ba70a0 {
// src: PC_PDB_2019 0x142a38d10: fMagicDefaultAccumulatingModifierEffectRate. One definition, two functions: its dynamic initializer 0x142a38d10 and its atexit
// destructor 0x142ba70a0.
SettingT<GameSettingCollection> fMagicDefaultAccumulatingModifierEffectRate("fMagicDefaultAccumulatingModifierEffectRate", 1.0f);
}   // namespace f4m_142ba70a0

// @f4 0x142ba70d0
// `dynamic atexit destructor for 'fMagicDefaultTouchDistance''
namespace f4m_142ba70e0 {
// src: PC_PDB_2019 0x142a38d80: fMagicDefaultTouchDistance. One definition, two functions: its dynamic initializer 0x142a38d80 and its atexit
// destructor 0x142ba70e0.
SettingT<GameSettingCollection> fMagicDefaultTouchDistance("fMagicDefaultTouchDistance", 256.0f);
}   // namespace f4m_142ba70e0

// @f4 0x142ba7110
// `dynamic atexit destructor for 'fMagicDiseaseTransferBase''
namespace f4m_142ba7120 {
// src: PC_PDB_2019 0x142a38df0: fMagicDiseaseTransferBase. One definition, two functions: its dynamic initializer 0x142a38df0 and its atexit
// destructor 0x142ba7120.
SettingT<GameSettingCollection> fMagicDiseaseTransferBase("fMagicDiseaseTransferBase", 0.0f);
}   // namespace f4m_142ba7120

// @f4 0x142ba7150
// `dynamic atexit destructor for 'fMagicDiseaseTransferMult''
namespace f4m_142ba7160 {
// src: PC_PDB_2019 0x142a38e60: fMagicDiseaseTransferMult. One definition, two functions: its dynamic initializer 0x142a38e60 and its atexit
// destructor 0x142ba7160.
SettingT<GameSettingCollection> fMagicDiseaseTransferMult("fMagicDiseaseTransferMult", 1.0f);
}   // namespace f4m_142ba7160

// @f4 0x142ba7190
// `dynamic atexit destructor for 'fMagicDispelMagnitudeMult''
namespace f4m_142ba71a0 {
// src: PC_PDB_2019 0x142a38ed0: fMagicDispelMagnitudeMult. One definition, two functions: its dynamic initializer 0x142a38ed0 and its atexit
// destructor 0x142ba71a0.
SettingT<GameSettingCollection> fMagicDispelMagnitudeMult("fMagicDispelMagnitudeMult", 5.0f);
}   // namespace f4m_142ba71a0

// @f4 0x142ba71d0
// `dynamic atexit destructor for 'fMagicDualCastingCostBase''
namespace f4m_142ba71e0 {
// src: PC_PDB_2019 0x142a38f40: fMagicDualCastingCostBase. One definition, two functions: its dynamic initializer 0x142a38f40 and its atexit
// destructor 0x142ba71e0.
SettingT<GameSettingCollection> fMagicDualCastingCostBase("fMagicDualCastingCostBase", 0.0f);
}   // namespace f4m_142ba71e0

// @f4 0x142ba7210
// `dynamic atexit destructor for 'fMagicDualCastingCostMult''
namespace f4m_142ba7220 {
// src: PC_PDB_2019 0x142a38fb0: fMagicDualCastingCostMult. One definition, two functions: its dynamic initializer 0x142a38fb0 and its atexit
// destructor 0x142ba7220.
SettingT<GameSettingCollection> fMagicDualCastingCostMult("fMagicDualCastingCostMult", 1.5f);
}   // namespace f4m_142ba7220

// @f4 0x142ba7250
// `dynamic atexit destructor for 'fMagicDualCastingEffectivenessBase''
namespace f4m_142ba7260 {
// src: PC_PDB_2019 0x142a39020: fMagicDualCastingEffectivenessBase. One definition, two functions: its dynamic initializer 0x142a39020 and its atexit
// destructor 0x142ba7260.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessBase("fMagicDualCastingEffectivenessBase", 2.0f);
}   // namespace f4m_142ba7260

// @f4 0x142ba7290
// `dynamic atexit destructor for 'fMagicDualCastingEffectivenessMult''
namespace f4m_142ba72a0 {
// src: PC_PDB_2019 0x142a39090: fMagicDualCastingEffectivenessMult. One definition, two functions: its dynamic initializer 0x142a39090 and its atexit
// destructor 0x142ba72a0.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessMult("fMagicDualCastingEffectivenessMult", 0.0f);
}   // namespace f4m_142ba72a0

// @f4 0x142ba72d0
// `dynamic atexit destructor for 'fMagicDualCastingTimeBase''
namespace f4m_142ba72e0 {
// src: PC_PDB_2019 0x142a39100: fMagicDualCastingTimeBase. One definition, two functions: its dynamic initializer 0x142a39100 and its atexit
// destructor 0x142ba72e0.
SettingT<GameSettingCollection> fMagicDualCastingTimeBase("fMagicDualCastingTimeBase", 0.0f);
}   // namespace f4m_142ba72e0

// @f4 0x142ba7310
// `dynamic atexit destructor for 'fMagicDualCastingTimeMult''
namespace f4m_142ba7320 {
// src: PC_PDB_2019 0x142a39170: fMagicDualCastingTimeMult. One definition, two functions: its dynamic initializer 0x142a39170 and its atexit
// destructor 0x142ba7320.
SettingT<GameSettingCollection> fMagicDualCastingTimeMult("fMagicDualCastingTimeMult", 1.5f);
}   // namespace f4m_142ba7320

// @f4 0x142ba7350
// `dynamic atexit destructor for 'fMagicDurMagBaseCostMult''
namespace f4m_142ba7360 {
// src: PC_PDB_2019 0x142a391e0: fMagicDurMagBaseCostMult. One definition, two functions: its dynamic initializer 0x142a391e0 and its atexit
// destructor 0x142ba7360.
SettingT<GameSettingCollection> fMagicDurMagBaseCostMult("fMagicDurMagBaseCostMult", 0.1f);
}   // namespace f4m_142ba7360

// @f4 0x142ba7390
// `dynamic atexit destructor for 'fMagicEnchantmentChargeBase''
namespace f4m_142ba73a0 {
// src: PC_PDB_2019 0x142a39250: fMagicEnchantmentChargeBase. One definition, two functions: its dynamic initializer 0x142a39250 and its atexit
// destructor 0x142ba73a0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeBase("fMagicEnchantmentChargeBase", 0.0f);
}   // namespace f4m_142ba73a0

// @f4 0x142ba73d0
// `dynamic atexit destructor for 'fMagicEnchantmentChargeMult''
namespace f4m_142ba73e0 {
// src: PC_PDB_2019 0x142a392c0: fMagicEnchantmentChargeMult. One definition, two functions: its dynamic initializer 0x142a392c0 and its atexit
// destructor 0x142ba73e0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeMult("fMagicEnchantmentChargeMult", 1.0f);
}   // namespace f4m_142ba73e0

// @f4 0x142ba7410
// `dynamic atexit destructor for 'fMagicEnchantmentDrainBase''
namespace f4m_142ba7420 {
// src: PC_PDB_2019 0x142a39330: fMagicEnchantmentDrainBase. One definition, two functions: its dynamic initializer 0x142a39330 and its atexit
// destructor 0x142ba7420.
SettingT<GameSettingCollection> fMagicEnchantmentDrainBase("fMagicEnchantmentDrainBase", 0.0f);
}   // namespace f4m_142ba7420

// @f4 0x142ba7450
// `dynamic atexit destructor for 'fMagicEnchantmentDrainMult''
namespace f4m_142ba7460 {
// src: PC_PDB_2019 0x142a393a0: fMagicEnchantmentDrainMult. One definition, two functions: its dynamic initializer 0x142a393a0 and its atexit
// destructor 0x142ba7460.
SettingT<GameSettingCollection> fMagicEnchantmentDrainMult("fMagicEnchantmentDrainMult", 0.25f);
}   // namespace f4m_142ba7460

// @f4 0x142ba7490
// `dynamic atexit destructor for 'fMagicExplosionAgilityMult''
namespace f4m_142ba74a0 {
// src: PC_PDB_2019 0x142a39410: fMagicExplosionAgilityMult. One definition, two functions: its dynamic initializer 0x142a39410 and its atexit
// destructor 0x142ba74a0.
SettingT<GameSettingCollection> fMagicExplosionAgilityMult("fMagicExplosionAgilityMult", 0.0f);
}   // namespace f4m_142ba74a0

// @f4 0x142ba74d0
// `dynamic atexit destructor for 'fMagicExplosionClutterMult''
namespace f4m_142ba74e0 {
// src: PC_PDB_2019 0x142a39480: fMagicExplosionClutterMult. One definition, two functions: its dynamic initializer 0x142a39480 and its atexit
// destructor 0x142ba74e0.
SettingT<GameSettingCollection> fMagicExplosionClutterMult("fMagicExplosionClutterMult", 6.5f);
}   // namespace f4m_142ba74e0

// @f4 0x142ba7510
// `dynamic atexit destructor for 'fMagicExplosionIncorporealMult''
namespace f4m_142ba7520 {
// src: PC_PDB_2019 0x142a394f0: fMagicExplosionIncorporealMult. One definition, two functions: its dynamic initializer 0x142a394f0 and its atexit
// destructor 0x142ba7520.
SettingT<GameSettingCollection> fMagicExplosionIncorporealMult("fMagicExplosionIncorporealMult", 600.0f);
}   // namespace f4m_142ba7520

// @f4 0x142ba7550
// `dynamic atexit destructor for 'fMagicExplosionIncorporealTime''
namespace f4m_142ba7560 {
// src: PC_PDB_2019 0x142a39560: fMagicExplosionIncorporealTime. One definition, two functions: its dynamic initializer 0x142a39560 and its atexit
// destructor 0x142ba7560.
SettingT<GameSettingCollection> fMagicExplosionIncorporealTime("fMagicExplosionIncorporealTime", 1.25f);
}   // namespace f4m_142ba7560

// @f4 0x142ba7590
// `dynamic atexit destructor for 'fMagicExplosionPowerBase''
namespace f4m_142ba75a0 {
// src: PC_PDB_2019 0x142a395d0: fMagicExplosionPowerBase. One definition, two functions: its dynamic initializer 0x142a395d0 and its atexit
// destructor 0x142ba75a0.
SettingT<GameSettingCollection> fMagicExplosionPowerBase("fMagicExplosionPowerBase", 100.0f);
}   // namespace f4m_142ba75a0

// @f4 0x142ba75d0
// `dynamic atexit destructor for 'fMagicExplosionPowerMax''
namespace f4m_142ba75e0 {
// src: PC_PDB_2019 0x142a39640: fMagicExplosionPowerMax. One definition, two functions: its dynamic initializer 0x142a39640 and its atexit
// destructor 0x142ba75e0.
SettingT<GameSettingCollection> fMagicExplosionPowerMax("fMagicExplosionPowerMax", 100.0f);
}   // namespace f4m_142ba75e0

// @f4 0x142ba7610
// `dynamic atexit destructor for 'fMagicExplosionPowerMin''
namespace f4m_142ba7620 {
// src: PC_PDB_2019 0x142a396b0: fMagicExplosionPowerMin. One definition, two functions: its dynamic initializer 0x142a396b0 and its atexit
// destructor 0x142ba7620.
SettingT<GameSettingCollection> fMagicExplosionPowerMin("fMagicExplosionPowerMin", 0.0f);
}   // namespace f4m_142ba7620

// @f4 0x142ba7650
// `dynamic atexit destructor for 'fMagicExplosionPowerMult''
namespace f4m_142ba7660 {
// src: PC_PDB_2019 0x142a39720: fMagicExplosionPowerMult. One definition, two functions: its dynamic initializer 0x142a39720 and its atexit
// destructor 0x142ba7660.
SettingT<GameSettingCollection> fMagicExplosionPowerMult("fMagicExplosionPowerMult", 0.4f);
}   // namespace f4m_142ba7660

// @f4 0x142ba7690
// `dynamic atexit destructor for 'fMagicGuideSpacing''
namespace f4m_142ba76a0 {
// src: PC_PDB_2019 0x142a39790: fMagicGuideSpacing. One definition, two functions: its dynamic initializer 0x142a39790 and its atexit
// destructor 0x142ba76a0.
SettingT<GameSettingCollection> fMagicGuideSpacing("fMagicGuideSpacing", 500.0f);
}   // namespace f4m_142ba76a0

// @f4 0x142ba76d0
// `dynamic atexit destructor for 'fMagicLesserPowerCooldownTimer''
namespace f4m_142ba76e0 {
// src: PC_PDB_2019 0x142a39800: fMagicLesserPowerCooldownTimer. One definition, two functions: its dynamic initializer 0x142a39800 and its atexit
// destructor 0x142ba76e0.
SettingT<GameSettingCollection> fMagicLesserPowerCooldownTimer("fMagicLesserPowerCooldownTimer", 3.0f);
}   // namespace f4m_142ba76e0

// @f4 0x142ba7710
// `dynamic atexit destructor for 'fMagicLightForwardOffset''
namespace f4m_142ba7720 {
// src: PC_PDB_2019 0x142a39870: fMagicLightForwardOffset. One definition, two functions: its dynamic initializer 0x142a39870 and its atexit
// destructor 0x142ba7720.
SettingT<GameSettingCollection> fMagicLightForwardOffset("fMagicLightForwardOffset", 22.0f);
}   // namespace f4m_142ba7720

// @f4 0x142ba7750
// `dynamic atexit destructor for 'fMagicLightHeightOffset''
namespace f4m_142ba7760 {
// src: PC_PDB_2019 0x142a398e0: fMagicLightHeightOffset. One definition, two functions: its dynamic initializer 0x142a398e0 and its atexit
// destructor 0x142ba7760.
SettingT<GameSettingCollection> fMagicLightHeightOffset("fMagicLightHeightOffset", 10.0f);
}   // namespace f4m_142ba7760

// @f4 0x142ba7790
// `dynamic atexit destructor for 'fMagicLightRadiusBase''
namespace f4m_142ba77a0 {
// src: PC_PDB_2019 0x142a39950: fMagicLightRadiusBase. One definition, two functions: its dynamic initializer 0x142a39950 and its atexit
// destructor 0x142ba77a0.
SettingT<GameSettingCollection> fMagicLightRadiusBase("fMagicLightRadiusBase", 0.0f);
}   // namespace f4m_142ba77a0

// @f4 0x142ba77d0
// `dynamic atexit destructor for 'fMagicLightSideOffset''
namespace f4m_142ba77e0 {
// src: PC_PDB_2019 0x142a399c0: fMagicLightSideOffset. One definition, two functions: its dynamic initializer 0x142a399c0 and its atexit
// destructor 0x142ba77e0.
SettingT<GameSettingCollection> fMagicLightSideOffset("fMagicLightSideOffset", 0.0f);
}   // namespace f4m_142ba77e0

// @f4 0x142ba7810
// `dynamic atexit destructor for 'fMagicNightEyeAmbient''
namespace f4m_142ba7820 {
// src: PC_PDB_2019 0x142a39a30: fMagicNightEyeAmbient. One definition, two functions: its dynamic initializer 0x142a39a30 and its atexit
// destructor 0x142ba7820.
SettingT<GameSettingCollection> fMagicNightEyeAmbient("fMagicNightEyeAmbient", 0.75f);
}   // namespace f4m_142ba7820

// @f4 0x142ba7850
// `dynamic atexit destructor for 'fMagicPCSkillCostScale''
namespace f4m_142ba7860 {
// src: PC_PDB_2019 0x142a39aa0: fMagicPCSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39aa0 and its atexit
// destructor 0x142ba7860.
SettingT<GameSettingCollection> fMagicPCSkillCostScale("fMagicPCSkillCostScale", 0.5f);
}   // namespace f4m_142ba7860

// @f4 0x142ba7890
// `dynamic atexit destructor for 'fMagicPlayerMinimumInvisibility''
namespace f4m_142ba78a0 {
// src: PC_PDB_2019 0x142a39b10: fMagicPlayerMinimumInvisibility. One definition, two functions: its dynamic initializer 0x142a39b10 and its atexit
// destructor 0x142ba78a0.
SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility("fMagicPlayerMinimumInvisibility", 0.1f);
}   // namespace f4m_142ba78a0

// @f4 0x142ba78d0
// `dynamic atexit destructor for 'fMagicPostDrawCastDelay''
namespace f4m_142ba78e0 {
// src: PC_PDB_2019 0x142a39b80: fMagicPostDrawCastDelay. One definition, two functions: its dynamic initializer 0x142a39b80 and its atexit
// destructor 0x142ba78e0.
SettingT<GameSettingCollection> fMagicPostDrawCastDelay("fMagicPostDrawCastDelay", 1.5f);
}   // namespace f4m_142ba78e0

// @f4 0x142ba7910
// `dynamic atexit destructor for 'fMagicProjectileMaxDistance''
namespace f4m_142ba7920 {
// src: PC_PDB_2019 0x142a39bf0: fMagicProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a39bf0 and its atexit
// destructor 0x142ba7920.
SettingT<GameSettingCollection> fMagicProjectileMaxDistance("fMagicProjectileMaxDistance", 10000.0f);
}   // namespace f4m_142ba7920

// @f4 0x142ba7950
// `dynamic atexit destructor for 'fMagicRangeTargetCostMult''
namespace f4m_142ba7960 {
// src: PC_PDB_2019 0x142a39c60: fMagicRangeTargetCostMult. One definition, two functions: its dynamic initializer 0x142a39c60 and its atexit
// destructor 0x142ba7960.
SettingT<GameSettingCollection> fMagicRangeTargetCostMult("fMagicRangeTargetCostMult", 1.5f);
}   // namespace f4m_142ba7960

// @f4 0x142ba7990
// `dynamic atexit destructor for 'fMagicResistActorSkillBase''
namespace f4m_142ba79a0 {
// src: PC_PDB_2019 0x142a39cd0: fMagicResistActorSkillBase. One definition, two functions: its dynamic initializer 0x142a39cd0 and its atexit
// destructor 0x142ba79a0.
SettingT<GameSettingCollection> fMagicResistActorSkillBase("fMagicResistActorSkillBase", 0.0f);
}   // namespace f4m_142ba79a0

// @f4 0x142ba79d0
// `dynamic atexit destructor for 'fMagicResistActorSkillMult''
namespace f4m_142ba79e0 {
// src: PC_PDB_2019 0x142a39d40: fMagicResistActorSkillMult. One definition, two functions: its dynamic initializer 0x142a39d40 and its atexit
// destructor 0x142ba79e0.
SettingT<GameSettingCollection> fMagicResistActorSkillMult("fMagicResistActorSkillMult", -0.0025f);
}   // namespace f4m_142ba79e0

// @f4 0x142ba7a10
// `dynamic atexit destructor for 'fMagicResistTargetWillpowerBase''
namespace f4m_142ba7a20 {
// src: PC_PDB_2019 0x142a39db0: fMagicResistTargetWillpowerBase. One definition, two functions: its dynamic initializer 0x142a39db0 and its atexit
// destructor 0x142ba7a20.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerBase("fMagicResistTargetWillpowerBase", 0.0f);
}   // namespace f4m_142ba7a20

// @f4 0x142ba7a50
// `dynamic atexit destructor for 'fMagicResistTargetWillpowerMult''
namespace f4m_142ba7a60 {
// src: PC_PDB_2019 0x142a39e20: fMagicResistTargetWillpowerMult. One definition, two functions: its dynamic initializer 0x142a39e20 and its atexit
// destructor 0x142ba7a60.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerMult("fMagicResistTargetWillpowerMult", 0.005f);
}   // namespace f4m_142ba7a60

// @f4 0x142ba7a90
// `dynamic atexit destructor for 'fMagicSkillCostScale''
namespace f4m_142ba7aa0 {
// src: PC_PDB_2019 0x142a39e90: fMagicSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39e90 and its atexit
// destructor 0x142ba7aa0.
SettingT<GameSettingCollection> fMagicSkillCostScale("fMagicSkillCostScale", 0.5f);
}   // namespace f4m_142ba7aa0

// @f4 0x142ba7ad0
// `dynamic atexit destructor for 'fMagicSummonMaxAppearTime''
namespace f4m_142ba7ae0 {
// src: PC_PDB_2019 0x142a39f00: fMagicSummonMaxAppearTime. One definition, two functions: its dynamic initializer 0x142a39f00 and its atexit
// destructor 0x142ba7ae0.
SettingT<GameSettingCollection> fMagicSummonMaxAppearTime("fMagicSummonMaxAppearTime", 4.0f);
}   // namespace f4m_142ba7ae0

// @f4 0x142ba7b10
// `dynamic atexit destructor for 'fMagicTelekinesiDistanceMult''
namespace f4m_142ba7b20 {
// src: PC_PDB_2019 0x142a39f70: fMagicTelekinesiDistanceMult. One definition, two functions: its dynamic initializer 0x142a39f70 and its atexit
// destructor 0x142ba7b20.
SettingT<GameSettingCollection> fMagicTelekinesiDistanceMult("fMagicTelekinesiDistanceMult", 1.0f);
}   // namespace f4m_142ba7b20

// @f4 0x142ba7b50
// `dynamic atexit destructor for 'fMagicTelekinesisBaseDistance''
namespace f4m_142ba7b60 {
// src: PC_PDB_2019 0x142a39fe0: fMagicTelekinesisBaseDistance. One definition, two functions: its dynamic initializer 0x142a39fe0 and its atexit
// destructor 0x142ba7b60.
SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance("fMagicTelekinesisBaseDistance", 15.0f);
}   // namespace f4m_142ba7b60

// @f4 0x142ba7b90
// `dynamic atexit destructor for 'fMagicTelekinesisComplexMaxForce''
namespace f4m_142ba7ba0 {
// src: PC_PDB_2019 0x142a3a050: fMagicTelekinesisComplexMaxForce. One definition, two functions: its dynamic initializer 0x142a3a050 and its atexit
// destructor 0x142ba7ba0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexMaxForce("fMagicTelekinesisComplexMaxForce", 1000.0f);
}   // namespace f4m_142ba7ba0

// @f4 0x142ba7bd0
// `dynamic atexit destructor for 'fMagicTelekinesisComplexObjectDamping''
namespace f4m_142ba7be0 {
// src: PC_PDB_2019 0x142a3a0c0: fMagicTelekinesisComplexObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a0c0 and its atexit
// destructor 0x142ba7be0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexObjectDamping("fMagicTelekinesisComplexObjectDamping", 0.7f);
}   // namespace f4m_142ba7be0

// @f4 0x142ba7c10
// `dynamic atexit destructor for 'fMagicTelekinesisComplexSpringDamping''
namespace f4m_142ba7c20 {
// src: PC_PDB_2019 0x142a3a130: fMagicTelekinesisComplexSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a130 and its atexit
// destructor 0x142ba7c20.
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringDamping("fMagicTelekinesisComplexSpringDamping", 0.9f);
}   // namespace f4m_142ba7c20

// @f4 0x142ba7c50
// `dynamic atexit destructor for 'fMagicTelekinesisComplexSpringElasticity''
namespace f4m_142ba7c60 {
// src: PC_PDB_2019 0x142a3a1a0: fMagicTelekinesisComplexSpringElasticity. One definition, two functions: its dynamic initializer 0x142a3a1a0 and its atexit
// destructor 0x142ba7c60.
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringElasticity("fMagicTelekinesisComplexSpringElasticity", 0.1f);
}   // namespace f4m_142ba7c60

// @f4 0x142ba7c90
// `dynamic atexit destructor for 'fMagicTelekinesisDamageBase''
namespace f4m_142ba7ca0 {
// src: PC_PDB_2019 0x142a3a210: fMagicTelekinesisDamageBase. One definition, two functions: its dynamic initializer 0x142a3a210 and its atexit
// destructor 0x142ba7ca0.
SettingT<GameSettingCollection> fMagicTelekinesisDamageBase("fMagicTelekinesisDamageBase", 5.0f);
}   // namespace f4m_142ba7ca0

// @f4 0x142ba7cd0
// `dynamic atexit destructor for 'fMagicTelekinesisDamageMult''
namespace f4m_142ba7ce0 {
// src: PC_PDB_2019 0x142a3a280: fMagicTelekinesisDamageMult. One definition, two functions: its dynamic initializer 0x142a3a280 and its atexit
// destructor 0x142ba7ce0.
SettingT<GameSettingCollection> fMagicTelekinesisDamageMult("fMagicTelekinesisDamageMult", 1.0f);
}   // namespace f4m_142ba7ce0

// @f4 0x142ba7d10
// `dynamic atexit destructor for 'fMagicTelekinesisDistanceMin''
namespace f4m_142ba7d20 {
// src: PC_PDB_2019 0x142a3a2f0: fMagicTelekinesisDistanceMin. One definition, two functions: its dynamic initializer 0x142a3a2f0 and its atexit
// destructor 0x142ba7d20.
SettingT<GameSettingCollection> fMagicTelekinesisDistanceMin("fMagicTelekinesisDistanceMin", 48.0f);
}   // namespace f4m_142ba7d20

// @f4 0x142ba7d50
// `dynamic atexit destructor for 'fMagicTelekinesisDualCastDamageMult''
namespace f4m_142ba7d60 {
// src: PC_PDB_2019 0x142a3a360: fMagicTelekinesisDualCastDamageMult. One definition, two functions: its dynamic initializer 0x142a3a360 and its atexit
// destructor 0x142ba7d60.
SettingT<GameSettingCollection> fMagicTelekinesisDualCastDamageMult("fMagicTelekinesisDualCastDamageMult", 2.0f);
}   // namespace f4m_142ba7d60

// @f4 0x142ba7d90
// `dynamic atexit destructor for 'fMagicTelekinesisDualCastThrowMult''
namespace f4m_142ba7da0 {
// src: PC_PDB_2019 0x142a3a3d0: fMagicTelekinesisDualCastThrowMult. One definition, two functions: its dynamic initializer 0x142a3a3d0 and its atexit
// destructor 0x142ba7da0.
SettingT<GameSettingCollection> fMagicTelekinesisDualCastThrowMult("fMagicTelekinesisDualCastThrowMult", 2.0f);
}   // namespace f4m_142ba7da0

// @f4 0x142ba7dd0
// `dynamic atexit destructor for 'fMagicTelekinesisLiftPowerMult''
namespace f4m_142ba7de0 {
// src: PC_PDB_2019 0x142a3a440: fMagicTelekinesisLiftPowerMult. One definition, two functions: its dynamic initializer 0x142a3a440 and its atexit
// destructor 0x142ba7de0.
SettingT<GameSettingCollection> fMagicTelekinesisLiftPowerMult("fMagicTelekinesisLiftPowerMult", 0.5f);
}   // namespace f4m_142ba7de0

// @f4 0x142ba7e10
// `dynamic atexit destructor for 'fMagicTelekinesisMaxForce''
namespace f4m_142ba7e20 {
// src: PC_PDB_2019 0x142a3a4b0: fMagicTelekinesisMaxForce. One definition, two functions: its dynamic initializer 0x142a3a4b0 and its atexit
// destructor 0x142ba7e20.
SettingT<GameSettingCollection> fMagicTelekinesisMaxForce("fMagicTelekinesisMaxForce", 1000.0f);
}   // namespace f4m_142ba7e20

// @f4 0x142ba7e50
// `dynamic atexit destructor for 'fMagicTelekinesisMoveAccelerate''
namespace f4m_142ba7e60 {
// src: PC_PDB_2019 0x142a3a520: fMagicTelekinesisMoveAccelerate. One definition, two functions: its dynamic initializer 0x142a3a520 and its atexit
// destructor 0x142ba7e60.
SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate("fMagicTelekinesisMoveAccelerate", 400.0f);
}   // namespace f4m_142ba7e60

// @f4 0x142ba7e90
// `dynamic atexit destructor for 'fMagicTelekinesisMoveBase''
namespace f4m_142ba7ea0 {
// src: PC_PDB_2019 0x142a3a590: fMagicTelekinesisMoveBase. One definition, two functions: its dynamic initializer 0x142a3a590 and its atexit
// destructor 0x142ba7ea0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveBase("fMagicTelekinesisMoveBase", 50.0f);
}   // namespace f4m_142ba7ea0

// @f4 0x142ba7ed0
// `dynamic atexit destructor for 'fMagicTelekinesisMoveMax''
namespace f4m_142ba7ee0 {
// src: PC_PDB_2019 0x142a3a600: fMagicTelekinesisMoveMax. One definition, two functions: its dynamic initializer 0x142a3a600 and its atexit
// destructor 0x142ba7ee0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveMax("fMagicTelekinesisMoveMax", 1000.0f);
}   // namespace f4m_142ba7ee0

// @f4 0x142ba7f10
// `dynamic atexit destructor for 'fMagicTelekinesisObjectDamping''
namespace f4m_142ba7f20 {
// src: PC_PDB_2019 0x142a3a670: fMagicTelekinesisObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a670 and its atexit
// destructor 0x142ba7f20.
SettingT<GameSettingCollection> fMagicTelekinesisObjectDamping("fMagicTelekinesisObjectDamping", 0.95f);
}   // namespace f4m_142ba7f20

// @f4 0x142ba7f50
// `dynamic atexit destructor for 'fMagicTelekinesisSpringDamping''
namespace f4m_142ba7f60 {
// src: PC_PDB_2019 0x142a3a6e0: fMagicTelekinesisSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a6e0 and its atexit
// destructor 0x142ba7f60.
SettingT<GameSettingCollection> fMagicTelekinesisSpringDamping("fMagicTelekinesisSpringDamping", 0.5f);
}   // namespace f4m_142ba7f60

// @f4 0x142ba7f90
// `dynamic atexit destructor for 'fMagicTelekinesisSpringElasticity''
namespace f4m_142ba7fa0 {
// src: PC_PDB_2019 0x142a3a750: fMagicTelekinesisSpringElasticity. One definition, two functions: its dynamic initializer 0x142a3a750 and its atexit
// destructor 0x142ba7fa0.
SettingT<GameSettingCollection> fMagicTelekinesisSpringElasticity("fMagicTelekinesisSpringElasticity", 0.075f);
}   // namespace f4m_142ba7fa0

// @f4 0x142ba7fd0
// `dynamic atexit destructor for 'fMagicTelekinesisThrow''
namespace f4m_142ba7fe0 {
// src: PC_PDB_2019 0x142a3a7c0: fMagicTelekinesisThrow. One definition, two functions: its dynamic initializer 0x142a3a7c0 and its atexit
// destructor 0x142ba7fe0.
SettingT<GameSettingCollection> fMagicTelekinesisThrow("fMagicTelekinesisThrow", 1000.0f);
}   // namespace f4m_142ba7fe0

// @f4 0x142ba8010
// `dynamic atexit destructor for 'fMagicTelekinesisThrowAccelerate''
namespace f4m_142ba8020 {
// src: PC_PDB_2019 0x142a3a830: fMagicTelekinesisThrowAccelerate. One definition, two functions: its dynamic initializer 0x142a3a830 and its atexit
// destructor 0x142ba8020.
SettingT<GameSettingCollection> fMagicTelekinesisThrowAccelerate("fMagicTelekinesisThrowAccelerate", 10.0f);
}   // namespace f4m_142ba8020

// @f4 0x142ba8050
// `dynamic atexit destructor for 'fMagicTelekinesisThrowMax''
namespace f4m_142ba8060 {
// src: PC_PDB_2019 0x142a3a8a0: fMagicTelekinesisThrowMax. One definition, two functions: its dynamic initializer 0x142a3a8a0 and its atexit
// destructor 0x142ba8060.
SettingT<GameSettingCollection> fMagicTelekinesisThrowMax("fMagicTelekinesisThrowMax", 30.0f);
}   // namespace f4m_142ba8060

// @f4 0x142ba8090
// `dynamic atexit destructor for 'fMagicTrackingLimit''
namespace f4m_142ba80a0 {
// src: PC_PDB_2019 0x142a3a910: fMagicTrackingLimit. One definition, two functions: its dynamic initializer 0x142a3a910 and its atexit
// destructor 0x142ba80a0.
SettingT<GameSettingCollection> fMagicTrackingLimit("fMagicTrackingLimit", 3.0f);
}   // namespace f4m_142ba80a0

// @f4 0x142ba80d0
// `dynamic atexit destructor for 'fMagicTrackingLimitComplex''
namespace f4m_142ba80e0 {
// src: PC_PDB_2019 0x142a3a980: fMagicTrackingLimitComplex. One definition, two functions: its dynamic initializer 0x142a3a980 and its atexit
// destructor 0x142ba80e0.
SettingT<GameSettingCollection> fMagicTrackingLimitComplex("fMagicTrackingLimitComplex", 1.0f);
}   // namespace f4m_142ba80e0

// @f4 0x142ba8110
// `dynamic atexit destructor for 'fMagicTrackingMultBall''
namespace f4m_142ba8120 {
// src: PC_PDB_2019 0x142a3a9f0: fMagicTrackingMultBall. One definition, two functions: its dynamic initializer 0x142a3a9f0 and its atexit
// destructor 0x142ba8120.
SettingT<GameSettingCollection> fMagicTrackingMultBall("fMagicTrackingMultBall", 1.0f);
}   // namespace f4m_142ba8120

// @f4 0x142ba8150
// `dynamic atexit destructor for 'fMagicTrackingMultBolt''
namespace f4m_142ba8160 {
// src: PC_PDB_2019 0x142a3aa60: fMagicTrackingMultBolt. One definition, two functions: its dynamic initializer 0x142a3aa60 and its atexit
// destructor 0x142ba8160.
SettingT<GameSettingCollection> fMagicTrackingMultBolt("fMagicTrackingMultBolt", 0.5f);
}   // namespace f4m_142ba8160

// @f4 0x142ba8190
// `dynamic atexit destructor for 'fMagicTrackingMultFog''
namespace f4m_142ba81a0 {
// src: PC_PDB_2019 0x142a3aad0: fMagicTrackingMultFog. One definition, two functions: its dynamic initializer 0x142a3aad0 and its atexit
// destructor 0x142ba81a0.
SettingT<GameSettingCollection> fMagicTrackingMultFog("fMagicTrackingMultFog", 1.0f);
}   // namespace f4m_142ba81a0

// @f4 0x142ba81d0
// `dynamic atexit destructor for 'fMagicUnitsPerFoot''
namespace f4m_142ba81e0 {
// src: PC_PDB_2019 0x142a3ab40: fMagicUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a3ab40 and its atexit
// destructor 0x142ba81e0.
SettingT<GameSettingCollection> fMagicUnitsPerFoot("fMagicUnitsPerFoot", 22.0f);
}   // namespace f4m_142ba81e0

// @f4 0x142ba8210
// `dynamic atexit destructor for 'fMagicVACNoPartTargetedMult''
namespace f4m_142ba8220 {
// src: PC_PDB_2019 0x142a3abb0: fMagicVACNoPartTargetedMult. One definition, two functions: its dynamic initializer 0x142a3abb0 and its atexit
// destructor 0x142ba8220.
SettingT<GameSettingCollection> fMagicVACNoPartTargetedMult("fMagicVACNoPartTargetedMult", 0.1f);
}   // namespace f4m_142ba8220

// @f4 0x142ba8250
// `dynamic atexit destructor for 'fMagicVACPartTargetedMult''
namespace f4m_142ba8260 {
// src: PC_PDB_2019 0x142a3ac20: fMagicVACPartTargetedMult. One definition, two functions: its dynamic initializer 0x142a3ac20 and its atexit
// destructor 0x142ba8260.
SettingT<GameSettingCollection> fMagicVACPartTargetedMult("fMagicVACPartTargetedMult", 0.1f);
}   // namespace f4m_142ba8260

// @f4 0x142ba8290
// `dynamic atexit destructor for 'fMagicWardPowerMaxBase''
namespace f4m_142ba82a0 {
// src: PC_PDB_2019 0x142a3ac90: fMagicWardPowerMaxBase. One definition, two functions: its dynamic initializer 0x142a3ac90 and its atexit
// destructor 0x142ba82a0.
SettingT<GameSettingCollection> fMagicWardPowerMaxBase("fMagicWardPowerMaxBase", 0.5f);
}   // namespace f4m_142ba82a0

// @f4 0x142ba82d0
// `dynamic atexit destructor for 'fMagicWardPowerMaxMult''
namespace f4m_142ba82e0 {
// src: PC_PDB_2019 0x142a3ad00: fMagicWardPowerMaxMult. One definition, two functions: its dynamic initializer 0x142a3ad00 and its atexit
// destructor 0x142ba82e0.
SettingT<GameSettingCollection> fMagicWardPowerMaxMult("fMagicWardPowerMaxMult", 0.0f);
}   // namespace f4m_142ba82e0

// @f4 0x142ba8310
// `dynamic atexit destructor for 'fMagickaReturnBase''
namespace f4m_142ba8320 {
// src: PC_PDB_2019 0x142a3ad70: fMagickaReturnBase. One definition, two functions: its dynamic initializer 0x142a3ad70 and its atexit
// destructor 0x142ba8320.
SettingT<GameSettingCollection> fMagickaReturnBase("fMagickaReturnBase", 0.75f);
}   // namespace f4m_142ba8320

// @f4 0x142ba8350
// `dynamic atexit destructor for 'fMagickaReturnMult''
namespace f4m_142ba8360 {
// src: PC_PDB_2019 0x142a3ade0: fMagickaReturnMult. One definition, two functions: its dynamic initializer 0x142a3ade0 and its atexit
// destructor 0x142ba8360.
SettingT<GameSettingCollection> fMagickaReturnMult("fMagickaReturnMult", 0.02f);
}   // namespace f4m_142ba8360

// @f4 0x142ba8390
// `dynamic atexit destructor for 'fModelReferenceEffectMaxWaitTime''
namespace f4m_142ba83a0 {
// src: PC_PDB_2019 0x142a3ae70: fModelReferenceEffectMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a3ae70 and its atexit
// destructor 0x142ba83a0.
SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime("fModelReferenceEffectMaxWaitTime", 3.0f);
}   // namespace f4m_142ba83a0

// @f4 0x142ba83d0
// `dynamic atexit destructor for 'fReflectedAbsorbChanceReduction''
namespace f4m_142ba83e0 {
// src: PC_PDB_2019 0x142a3aee0: fReflectedAbsorbChanceReduction. One definition, two functions: its dynamic initializer 0x142a3aee0 and its atexit
// destructor 0x142ba83e0.
SettingT<GameSettingCollection> fReflectedAbsorbChanceReduction("fReflectedAbsorbChanceReduction", 0.5f);
}   // namespace f4m_142ba83e0

// @f4 0x142ba8410
// `dynamic atexit destructor for 'fScrollCostMult''
namespace f4m_142ba8420 {
// src: PC_PDB_2019 0x142a3af50: fScrollCostMult. One definition, two functions: its dynamic initializer 0x142a3af50 and its atexit
// destructor 0x142ba8420.
SettingT<GameSettingCollection> fScrollCostMult("fScrollCostMult", 0.5f);
}   // namespace f4m_142ba8420

// @f4 0x142ba8450
// `dynamic atexit destructor for 'fShockBoltGrowWidth''
namespace f4m_142ba8460 {
// src: PC_PDB_2019 0x142a3afc0: fShockBoltGrowWidth. One definition, two functions: its dynamic initializer 0x142a3afc0 and its atexit
// destructor 0x142ba8460.
SettingT<GameSettingCollection> fShockBoltGrowWidth("fShockBoltGrowWidth", 1.0f);
}   // namespace f4m_142ba8460

// @f4 0x142ba8490
// `dynamic atexit destructor for 'fShockBoltSmallWidth''
namespace f4m_142ba84a0 {
// src: PC_PDB_2019 0x142a3b030: fShockBoltSmallWidth. One definition, two functions: its dynamic initializer 0x142a3b030 and its atexit
// destructor 0x142ba84a0.
SettingT<GameSettingCollection> fShockBoltSmallWidth("fShockBoltSmallWidth", 3.0f);
}   // namespace f4m_142ba84a0

// @f4 0x142ba84d0
// `dynamic atexit destructor for 'fShockBoltsLength''
namespace f4m_142ba84e0 {
// src: PC_PDB_2019 0x142a3b0a0: fShockBoltsLength. One definition, two functions: its dynamic initializer 0x142a3b0a0 and its atexit
// destructor 0x142ba84e0.
SettingT<GameSettingCollection> fShockBoltsLength("fShockBoltsLength", 1024.0f);
}   // namespace f4m_142ba84e0

// @f4 0x142ba8510
// `dynamic atexit destructor for 'fShockBoltsRadius''
namespace f4m_142ba8520 {
// src: PC_PDB_2019 0x142a3b110: fShockBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b110 and its atexit
// destructor 0x142ba8520.
SettingT<GameSettingCollection> fShockBoltsRadius("fShockBoltsRadius", 48.0f);
}   // namespace f4m_142ba8520

// @f4 0x142ba8550
// `dynamic atexit destructor for 'fShockBoltsRadiusStrength''
namespace f4m_142ba8560 {
// src: PC_PDB_2019 0x142a3b180: fShockBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b180 and its atexit
// destructor 0x142ba8560.
SettingT<GameSettingCollection> fShockBoltsRadiusStrength("fShockBoltsRadiusStrength", 3.0f);
}   // namespace f4m_142ba8560

// @f4 0x142ba8590
// `dynamic atexit destructor for 'fShockBranchBoltsRadius''
namespace f4m_142ba85a0 {
// src: PC_PDB_2019 0x142a3b1f0: fShockBranchBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b1f0 and its atexit
// destructor 0x142ba85a0.
SettingT<GameSettingCollection> fShockBranchBoltsRadius("fShockBranchBoltsRadius", 24.0f);
}   // namespace f4m_142ba85a0

// @f4 0x142ba85d0
// `dynamic atexit destructor for 'fShockBranchBoltsRadiusStrength''
namespace f4m_142ba85e0 {
// src: PC_PDB_2019 0x142a3b260: fShockBranchBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b260 and its atexit
// destructor 0x142ba85e0.
SettingT<GameSettingCollection> fShockBranchBoltsRadiusStrength("fShockBranchBoltsRadiusStrength", 3.0f);
}   // namespace f4m_142ba85e0

// @f4 0x142ba8610
// `dynamic atexit destructor for 'fShockBranchLifetime''
namespace f4m_142ba8620 {
// src: PC_PDB_2019 0x142a3b2d0: fShockBranchLifetime. One definition, two functions: its dynamic initializer 0x142a3b2d0 and its atexit
// destructor 0x142ba8620.
SettingT<GameSettingCollection> fShockBranchLifetime("fShockBranchLifetime", 1.0f);
}   // namespace f4m_142ba8620

// @f4 0x142ba8650
// `dynamic atexit destructor for 'fShockBranchSegmentLength''
namespace f4m_142ba8660 {
// src: PC_PDB_2019 0x142a3b340: fShockBranchSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b340 and its atexit
// destructor 0x142ba8660.
SettingT<GameSettingCollection> fShockBranchSegmentLength("fShockBranchSegmentLength", 32.0f);
}   // namespace f4m_142ba8660

// @f4 0x142ba8690
// `dynamic atexit destructor for 'fShockBranchSegmentVariance''
namespace f4m_142ba86a0 {
// src: PC_PDB_2019 0x142a3b3b0: fShockBranchSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b3b0 and its atexit
// destructor 0x142ba86a0.
SettingT<GameSettingCollection> fShockBranchSegmentVariance("fShockBranchSegmentVariance", 20.0f);
}   // namespace f4m_142ba86a0

// @f4 0x142ba86d0
// `dynamic atexit destructor for 'fShockBranchSubSegmentVariance''
namespace f4m_142ba86e0 {
// src: PC_PDB_2019 0x142a3b420: fShockBranchSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b420 and its atexit
// destructor 0x142ba86e0.
SettingT<GameSettingCollection> fShockBranchSubSegmentVariance("fSubSegmentVariance", 0.0f);
}   // namespace f4m_142ba86e0

// @f4 0x142ba8710
// `dynamic atexit destructor for 'fShockCastVOffset''
namespace f4m_142ba8720 {
// src: PC_PDB_2019 0x142a3b490: fShockCastVOffset. One definition, two functions: its dynamic initializer 0x142a3b490 and its atexit
// destructor 0x142ba8720.
SettingT<GameSettingCollection> fShockCastVOffset("fShockCastVOffset", -5.0f);
}   // namespace f4m_142ba8720

// @f4 0x142ba8750
// `dynamic atexit destructor for 'fShockCoreColorB''
namespace f4m_142ba8760 {
// src: PC_PDB_2019 0x142a3b500: fShockCoreColorB. One definition, two functions: its dynamic initializer 0x142a3b500 and its atexit
// destructor 0x142ba8760.
SettingT<GameSettingCollection> fShockCoreColorB("fShockCoreColorB", 1.0f);
}   // namespace f4m_142ba8760

// @f4 0x142ba8790
// `dynamic atexit destructor for 'fShockCoreColorG''
namespace f4m_142ba87a0 {
// src: PC_PDB_2019 0x142a3b570: fShockCoreColorG. One definition, two functions: its dynamic initializer 0x142a3b570 and its atexit
// destructor 0x142ba87a0.
SettingT<GameSettingCollection> fShockCoreColorG("fShockCoreColorG", 1.0f);
}   // namespace f4m_142ba87a0

// @f4 0x142ba87d0
// `dynamic atexit destructor for 'fShockCoreColorR''
namespace f4m_142ba87e0 {
// src: PC_PDB_2019 0x142a3b5e0: fShockCoreColorR. One definition, two functions: its dynamic initializer 0x142a3b5e0 and its atexit
// destructor 0x142ba87e0.
SettingT<GameSettingCollection> fShockCoreColorR("fShockCoreColorR", 1.0f);
}   // namespace f4m_142ba87e0

// @f4 0x142ba8810
// `dynamic atexit destructor for 'fShockGlowColorB''
namespace f4m_142ba8820 {
// src: PC_PDB_2019 0x142a3b650: fShockGlowColorB. One definition, two functions: its dynamic initializer 0x142a3b650 and its atexit
// destructor 0x142ba8820.
SettingT<GameSettingCollection> fShockGlowColorB("fShockGlowColorB", 1.0f);
}   // namespace f4m_142ba8820

// @f4 0x142ba8850
// `dynamic atexit destructor for 'fShockGlowColorG''
namespace f4m_142ba8860 {
// src: PC_PDB_2019 0x142a3b6c0: fShockGlowColorG. One definition, two functions: its dynamic initializer 0x142a3b6c0 and its atexit
// destructor 0x142ba8860.
SettingT<GameSettingCollection> fShockGlowColorG("fShockGlowColorG", 0.6f);
}   // namespace f4m_142ba8860

// @f4 0x142ba8890
// `dynamic atexit destructor for 'fShockGlowColorR''
namespace f4m_142ba88a0 {
// src: PC_PDB_2019 0x142a3b730: fShockGlowColorR. One definition, two functions: its dynamic initializer 0x142a3b730 and its atexit
// destructor 0x142ba88a0.
SettingT<GameSettingCollection> fShockGlowColorR("fShockGlowColorR", 0.0f);
}   // namespace f4m_142ba88a0

// @f4 0x142ba88d0
// `dynamic atexit destructor for 'fShockSegmentLength''
namespace f4m_142ba88e0 {
// src: PC_PDB_2019 0x142a3b7a0: fShockSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b7a0 and its atexit
// destructor 0x142ba88e0.
SettingT<GameSettingCollection> fShockSegmentLength("fShockSegmentLength", 32.0f);
}   // namespace f4m_142ba88e0

// @f4 0x142ba8910
// `dynamic atexit destructor for 'fShockSegmentVariance''
namespace f4m_142ba8920 {
// src: PC_PDB_2019 0x142a3b810: fShockSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b810 and its atexit
// destructor 0x142ba8920.
SettingT<GameSettingCollection> fShockSegmentVariance("fShockSegmentVariance", 20.0f);
}   // namespace f4m_142ba8920

// @f4 0x142ba8950
// `dynamic atexit destructor for 'fShockSubSegmentVariance''
namespace f4m_142ba8960 {
// src: PC_PDB_2019 0x142a3b880: fShockSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b880 and its atexit
// destructor 0x142ba8960.
SettingT<GameSettingCollection> fShockSubSegmentVariance("fShockSubSegmentVariance", 0.0f);
}   // namespace f4m_142ba8960

// @f4 0x142ba8990
// `dynamic atexit destructor for 'fShoutTime1''
namespace f4m_142ba89a0 {
// src: PC_PDB_2019 0x142a3b8f0: fShoutTime1. One definition, two functions: its dynamic initializer 0x142a3b8f0 and its atexit
// destructor 0x142ba89a0.
SettingT<GameSettingCollection> fShoutTime1("fShoutTime1", 0.2f);
}   // namespace f4m_142ba89a0

// @f4 0x142ba89d0
// `dynamic atexit destructor for 'fShoutTime2''
namespace f4m_142ba89e0 {
// src: PC_PDB_2019 0x142a3b960: fShoutTime2. One definition, two functions: its dynamic initializer 0x142a3b960 and its atexit
// destructor 0x142ba89e0.
SettingT<GameSettingCollection> fShoutTime2("fShoutTime2", 0.9f);
}   // namespace f4m_142ba89e0

// @f4 0x142ba8a10
// `dynamic atexit destructor for 'fShoutTimeout''
namespace f4m_142ba8a20 {
// src: PC_PDB_2019 0x142a3b9d0: fShoutTimeout. One definition, two functions: its dynamic initializer 0x142a3b9d0 and its atexit
// destructor 0x142ba8a20.
SettingT<GameSettingCollection> fShoutTimeout("fShoutTimeout", 8.0f);
}   // namespace f4m_142ba8a20

// @f4 0x142ba8a50
// `dynamic atexit destructor for 'fSpellmakingGoldMult''
namespace f4m_142ba8a60 {
// src: PC_PDB_2019 0x142a3ba80: fSpellmakingGoldMult. One definition, two functions: its dynamic initializer 0x142a3ba80 and its atexit
// destructor 0x142ba8a60.
SettingT<GameSettingCollection> fSpellmakingGoldMult("fSpellmakingGoldMult", 1.0f);
}   // namespace f4m_142ba8a60

// @f4 0x142ba8a90
// `dynamic atexit destructor for 'fSummonDistanceCheckThreshold''
namespace f4m_142ba8aa0 {
// src: PC_PDB_2019 0x142a3baf0: fSummonDistanceCheckThreshold. One definition, two functions: its dynamic initializer 0x142a3baf0 and its atexit
// destructor 0x142ba8aa0.
SettingT<GameSettingCollection> fSummonDistanceCheckThreshold("fSummonDistanceCheckThreshold", 750.0f);
}   // namespace f4m_142ba8aa0

// @f4 0x142ba8ad0
// `dynamic atexit destructor for 'fSummonedCreatureSearchRadius''
namespace f4m_142ba8ae0 {
// src: PC_PDB_2019 0x142a3bb60: fSummonedCreatureSearchRadius. One definition, two functions: its dynamic initializer 0x142a3bb60 and its atexit
// destructor 0x142ba8ae0.
SettingT<GameSettingCollection> fSummonedCreatureSearchRadius("fSummonedCreatureSearchRadius", 512.0f);
}   // namespace f4m_142ba8ae0

// @f4 0x142ba8b10
// `dynamic atexit destructor for 'fVANSButtonHeldThreshold''
namespace f4m_142ba8b20 {
// src: PC_PDB_2019 0x142a3bbd0: fVANSButtonHeldThreshold. One definition, two functions: its dynamic initializer 0x142a3bbd0 and its atexit
// destructor 0x142ba8b20.
SettingT<GameSettingCollection> fVANSButtonHeldThreshold("fVANSButtonHeldThreshold", 0.25f);
}   // namespace f4m_142ba8b20

// @f4 0x142ba8b50
// `dynamic atexit destructor for 'fWardAngleForExplosions''
namespace f4m_142ba8b60 {
// src: PC_PDB_2019 0x142a3bc40: fWardAngleForExplosions. One definition, two functions: its dynamic initializer 0x142a3bc40 and its atexit
// destructor 0x142ba8b60.
SettingT<GameSettingCollection> fWardAngleForExplosions("fWardAngleForExplosions", 90.0f);
}   // namespace f4m_142ba8b60

// @f4 0x142ba8b90
// `dynamic atexit destructor for 'fWortAlchmult''
namespace f4m_142ba8ba0 {
// src: PC_PDB_2019 0x142a3bcb0: fWortAlchmult. One definition, two functions: its dynamic initializer 0x142a3bcb0 and its atexit
// destructor 0x142ba8ba0.
SettingT<GameSettingCollection> fWortAlchmult("fWortalchmult", 1.0f);
}   // namespace f4m_142ba8ba0

// @f4 0x142ba8bd0
// `dynamic atexit destructor for 'fWortFailSkillUseMagnitude''
namespace f4m_142ba8be0 {
// src: PC_PDB_2019 0x142a3bd20: fWortFailSkillUseMagnitude. One definition, two functions: its dynamic initializer 0x142a3bd20 and its atexit
// destructor 0x142ba8be0.
SettingT<GameSettingCollection> fWortFailSkillUseMagnitude("fWortFailSkillUseMagnitude", 1.0f);
}   // namespace f4m_142ba8be0

// @f4 0x142ba8c10
// `dynamic atexit destructor for 'fWortStrMult''
namespace f4m_142ba8c20 {
// src: PC_PDB_2019 0x142a3bd90: fWortStrMult. One definition, two functions: its dynamic initializer 0x142a3bd90 and its atexit
// destructor 0x142ba8c20.
SettingT<GameSettingCollection> fWortStrMult("fWortStrMult", 0.2f);
}   // namespace f4m_142ba8c20

// @f4 0x142ba8c50
// `dynamic atexit destructor for 'fWortcraftChanceIntDenom''
namespace f4m_142ba8c60 {
// src: PC_PDB_2019 0x142a3be00: fWortcraftChanceIntDenom. One definition, two functions: its dynamic initializer 0x142a3be00 and its atexit
// destructor 0x142ba8c60.
SettingT<GameSettingCollection> fWortcraftChanceIntDenom("fWortcraftChanceIntDenom", 5.0f);
}   // namespace f4m_142ba8c60

// @f4 0x142ba8c90
// `dynamic atexit destructor for 'fWortcraftChanceLuckDenom''
namespace f4m_142ba8ca0 {
// src: PC_PDB_2019 0x142a3be70: fWortcraftChanceLuckDenom. One definition, two functions: its dynamic initializer 0x142a3be70 and its atexit
// destructor 0x142ba8ca0.
SettingT<GameSettingCollection> fWortcraftChanceLuckDenom("fWortcraftChanceLuckDenom", 10.0f);
}   // namespace f4m_142ba8ca0

// @f4 0x142ba8cd0
// `dynamic atexit destructor for 'fWortcraftStrChanceDenom''
namespace f4m_142ba8ce0 {
// src: PC_PDB_2019 0x142a3bee0: fWortcraftStrChanceDenom. One definition, two functions: its dynamic initializer 0x142a3bee0 and its atexit
// destructor 0x142ba8ce0.
SettingT<GameSettingCollection> fWortcraftStrChanceDenom("fWortcraftStrChanceDenom", 4.0f);
}   // namespace f4m_142ba8ce0

// @f4 0x142ba8d10
// `dynamic atexit destructor for 'fWortcraftStrCostDenom''
namespace f4m_142ba8d20 {
// src: PC_PDB_2019 0x142a3bf50: fWortcraftStrCostDenom. One definition, two functions: its dynamic initializer 0x142a3bf50 and its atexit
// destructor 0x142ba8d20.
SettingT<GameSettingCollection> fWortcraftStrCostDenom("fWortcraftStrCostDenom", 10.0f);
}   // namespace f4m_142ba8d20

// @f4 0x142ba8d50
// `dynamic atexit destructor for 'iCommonSoulActorLevel''
namespace f4m_142ba8d60 {
// src: PC_PDB_2019 0x142a3bfc0: iCommonSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3bfc0 and its atexit
// destructor 0x142ba8d60.
SettingT<GameSettingCollection> iCommonSoulActorLevel("iCommonSoulActorLevel", 8);
}   // namespace f4m_142ba8d60

// @f4 0x142ba8d90
// `dynamic atexit destructor for 'iGrandSoulActorLevel''
namespace f4m_142ba8da0 {
// src: PC_PDB_2019 0x142a3c020: iGrandSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c020 and its atexit
// destructor 0x142ba8da0.
SettingT<GameSettingCollection> iGrandSoulActorLevel("iGrandSoulActorLevel", 19);
}   // namespace f4m_142ba8da0

// @f4 0x142ba8dd0
// `dynamic atexit destructor for 'iGreaterSoulActorLevel''
namespace f4m_142ba8de0 {
// src: PC_PDB_2019 0x142a3c080: iGreaterSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c080 and its atexit
// destructor 0x142ba8de0.
SettingT<GameSettingCollection> iGreaterSoulActorLevel("iGreaterSoulActorLevel", 14);
}   // namespace f4m_142ba8de0

// @f4 0x142ba8e10
// `dynamic atexit destructor for 'iLesserSoulActorLevel''
namespace f4m_142ba8e20 {
// src: PC_PDB_2019 0x142a3c0e0: iLesserSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c0e0 and its atexit
// destructor 0x142ba8e20.
SettingT<GameSettingCollection> iLesserSoulActorLevel("iLesserSoulActorLevel", 2);
}   // namespace f4m_142ba8e20

// @f4 0x142ba8e50
// `dynamic atexit destructor for 'iMagicGuideWaypoints''
namespace f4m_142ba8e60 {
// src: PC_PDB_2019 0x142a3c140: iMagicGuideWaypoints. One definition, two functions: its dynamic initializer 0x142a3c140 and its atexit
// destructor 0x142ba8e60.
SettingT<GameSettingCollection> iMagicGuideWaypoints("iMagicGuideWaypoints", 10);
}   // namespace f4m_142ba8e60

// @f4 0x142ba8e90
// `dynamic atexit destructor for 'iMagicLightMaxCount''
namespace f4m_142ba8ea0 {
// src: PC_PDB_2019 0x142a3c1a0: iMagicLightMaxCount. One definition, two functions: its dynamic initializer 0x142a3c1a0 and its atexit
// destructor 0x142ba8ea0.
SettingT<GameSettingCollection> iMagicLightMaxCount("iMagicLightMaxCount", 4);
}   // namespace f4m_142ba8ea0

// @f4 0x142ba8ed0
// `dynamic atexit destructor for 'iMaxPlayerRunes''
namespace f4m_142ba8ee0 {
// src: PC_PDB_2019 0x142a3c200: iMaxPlayerRunes. One definition, two functions: its dynamic initializer 0x142a3c200 and its atexit
// destructor 0x142ba8ee0.
SettingT<GameSettingCollection> iMaxPlayerRunes("iMaxPlayerRunes", 6);
}   // namespace f4m_142ba8ee0

// @f4 0x142ba8f10
// `dynamic atexit destructor for 'iMaxSummonedCreatures''
namespace f4m_142ba8f20 {
// src: PC_PDB_2019 0x142a3c260: iMaxSummonedCreatures. One definition, two functions: its dynamic initializer 0x142a3c260 and its atexit
// destructor 0x142ba8f20.
SettingT<GameSettingCollection> iMaxSummonedCreatures("iMaxSummonedCreatures", 1);
}   // namespace f4m_142ba8f20

// @f4 0x142ba8f50
// `dynamic atexit destructor for 'iShockBranchNumBolts''
namespace f4m_142ba8f60 {
// src: PC_PDB_2019 0x142a3c2c0: iShockBranchNumBolts. One definition, two functions: its dynamic initializer 0x142a3c2c0 and its atexit
// destructor 0x142ba8f60.
SettingT<GameSettingCollection> iShockBranchNumBolts("iShockBranchNumBolts", 3);
}   // namespace f4m_142ba8f60

// @f4 0x142ba8f90
// `dynamic atexit destructor for 'iShockBranchSegmentsPerBolt''
namespace f4m_142ba8fa0 {
// src: PC_PDB_2019 0x142a3c320: iShockBranchSegmentsPerBolt. One definition, two functions: its dynamic initializer 0x142a3c320 and its atexit
// destructor 0x142ba8fa0.
SettingT<GameSettingCollection> iShockBranchSegmentsPerBolt("iShockBranchSegmentsPerBolt", 50);
}   // namespace f4m_142ba8fa0

// @f4 0x142ba8fd0
// `dynamic atexit destructor for 'iShockDebug''
namespace f4m_142ba8fe0 {
// src: PC_PDB_2019 0x142a3c380: iShockDebug. One definition, two functions: its dynamic initializer 0x142a3c380 and its atexit
// destructor 0x142ba8fe0.
SettingT<GameSettingCollection> iShockDebug("iShockDebug", 0);
}   // namespace f4m_142ba8fe0

// @f4 0x142ba9010
// `dynamic atexit destructor for 'iShockNumBolts''
namespace f4m_142ba9020 {
// src: PC_PDB_2019 0x142a3c3e0: iShockNumBolts. One definition, two functions: its dynamic initializer 0x142a3c3e0 and its atexit
// destructor 0x142ba9020.
SettingT<GameSettingCollection> iShockNumBolts("iShockNumBolts", 8);
}   // namespace f4m_142ba9020

// @f4 0x142ba9050
// `dynamic atexit destructor for 'iShockSegmentsPerBolt''
namespace f4m_142ba9060 {
// src: PC_PDB_2019 0x142a3c440: iShockSegmentsPerBolt. One definition, two functions: its dynamic initializer 0x142a3c440 and its atexit
// destructor 0x142ba9060.
SettingT<GameSettingCollection> iShockSegmentsPerBolt("iShockSegmentsPerBolt", 25);
}   // namespace f4m_142ba9060

// @f4 0x142ba9090
// `dynamic atexit destructor for 'iShockSubSegments''
namespace f4m_142ba90a0 {
// src: PC_PDB_2019 0x142a3c4a0: iShockSubSegments. One definition, two functions: its dynamic initializer 0x142a3c4a0 and its atexit
// destructor 0x142ba90a0.
SettingT<GameSettingCollection> iShockSubSegments("iShockSubSegments", 1);
}   // namespace f4m_142ba90a0

// @f4 0x142ba90d0
// `dynamic atexit destructor for 'sMagicGuideNoMarker''
namespace f4m_142ba90e0 {
// src: PC_PDB_2019 0x142a3c500: sMagicGuideNoMarker. One definition, two functions: its dynamic initializer 0x142a3c500 and its atexit
// destructor 0x142ba90e0.
SettingT<GameSettingCollection> sMagicGuideNoMarker("sMagicGuideNoMarker", "You must have an active quest or have placed a marker on the map.");
}   // namespace f4m_142ba90e0

// @f4 0x142ba9110
// `dynamic atexit destructor for 'sMagicGuideNoPath''
namespace f4m_142ba9120 {
// src: PC_PDB_2019 0x142a3c560: sMagicGuideNoPath. One definition, two functions: its dynamic initializer 0x142a3c560 and its atexit
// destructor 0x142ba9120.
SettingT<GameSettingCollection> sMagicGuideNoPath("sMagicGuideNoPath", "There's no way to get to the nearest active quest location or map marker.");
}   // namespace f4m_142ba9120

// @f4 0x142ba9150
// `dynamic atexit destructor for 'sMagicSlowTimeNoRecast''
namespace f4m_142ba9160 {
// src: PC_PDB_2019 0x142a3c5c0: sMagicSlowTimeNoRecast. One definition, two functions: its dynamic initializer 0x142a3c5c0 and its atexit
// destructor 0x142ba9160.
SettingT<GameSettingCollection> sMagicSlowTimeNoRecast("sMagicSlowTimeNoRecast", "Time is already slowed.");
}   // namespace f4m_142ba9160

// @f4 0x142ba9190
// `dynamic atexit destructor for 'sMagicTelekinesisNoRecast''
namespace f4m_142ba91a0 {
// src: PC_PDB_2019 0x142a3c620: sMagicTelekinesisNoRecast. One definition, two functions: its dynamic initializer 0x142a3c620 and its atexit
// destructor 0x142ba91a0.
SettingT<GameSettingCollection> sMagicTelekinesisNoRecast("sMagicTelekinesisNoRecast", "You're already holding something.");
}   // namespace f4m_142ba91a0
