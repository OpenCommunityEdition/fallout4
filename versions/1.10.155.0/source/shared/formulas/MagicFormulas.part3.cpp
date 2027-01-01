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
