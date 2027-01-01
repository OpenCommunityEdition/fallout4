#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>

// @f4 0x1406639c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406639d0 {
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
}   // namespace f4m_1406639d0

// @f4 0x140663a10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140663a20 {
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
}   // namespace f4m_140663a20

// @f4 0x140663a80
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140663a90 {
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
}   // namespace f4m_140663a90

// @f4 0x140663ae0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140663af0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140663af0;

class Checker_140663af0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140663af0* a_item);  // 20
};

struct Callback_140663af0 {
    bool*              result;   // 00
    Checker_140663af0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140663af0* a_item);
};

uint32_t Callback_140663af0::lambda_8070c6ed_op_call(void* a_key, Item_140663af0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140663af0

// @f4 0x140663b20
// GamePlayFormulas::GetMovementSpeedBase   gameplayformulas.cpp:618
namespace f4m_140663b30 {
struct ActorValue;
struct ActorValueCatalog
{
    ActorValue* entries[72];
};

struct ValueOwner;
struct ValueOwnerDispatch
{
    void (*destroy)(ValueOwner*);
    float (*readValue)(ValueOwner*, const ActorValue*);
};

struct ValueOwner
{
    const ValueOwnerDispatch* dispatch;
};

extern float DAT_14372c6f0;
extern float DAT_14372c6d8;
extern float DAT_14372c708;
ActorValueCatalog* BSTSingletonImplicit_QInstance();

float GamePlayFormulas_GetMovementSpeedBase(ValueOwner* owner, float baseAmount, float rating)
{
    const float maximum = DAT_14372c6f0;
    const float clampedRating = rating > maximum ? maximum : rating;

    const float adjustment = DAT_14372c6d8;
    float amount = (1.0f - ((adjustment + clampedRating) / (maximum - adjustment)) * DAT_14372c708) * baseAmount;
    ActorValueCatalog* catalog = BSTSingletonImplicit_QInstance();
    const ValueOwnerDispatch* dispatch = owner->dispatch;
    const float multiplier = dispatch->readValue(owner, catalog->entries[0x238 / sizeof(void*)]) * 0.01f;
    if (multiplier > 0.0f)
        amount *= multiplier;
    return amount;
}
}   // namespace f4m_140663b30

// @f4 0x140663bb0
// GamePlayFormulas::GetHavokMovementMult   gameplayformulas.cpp:638
namespace f4m_140663bc0 {
// addr: 0x140663bc0
// src: public symbols, PC_PDB_2019 0x140663bc0 GamePlayFormulas::GetHavokMovementMult
extern float DAT_142c48d60;
extern float DAT_14372c6f0;
extern float DAT_14372c6d8;
extern float DAT_14372c738;
float GamePlayFormulas_GetHavokMovementMult(float afDrawnWeaponWeight) {
    float result = DAT_142c48d60;
    if (afDrawnWeaponWeight > 0.0f) {
        float hi = DAT_14372c6f0;
        float w = afDrawnWeaponWeight;
        if (w >= hi) w = hi;
        float lo = DAT_14372c6d8;
        if (!(w > lo)) w = lo;
        result = (DAT_142c48d60 - (w - lo) / (hi - lo)) * (DAT_142c48d60 - DAT_14372c738) + DAT_14372c738;
    }
    return result;
}
}   // namespace f4m_140663bc0

// @f4 0x140663cc0
// GamePlayFormulas::GetActorRunSpeed   gameplayformulas.cpp:677
namespace f4m_140663cd0 {
extern SettingT<GameSettingCollection> fMoveWeightMin, fMoveWeightMax, fMoveEncumEffect, fMoveCharRunBase;

extern float DAT_14372c7b0;

class ActorValueInfo;
class ActorValue {
public:
    ActorValueInfo* precedingValues[71];
    ActorValueInfo* speedMult;
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
};
extern class ActorValue& BSTSingletonImplicit_QInstance();

namespace GamePlayFormulas {
// src: PC_PDB_2019 0x140663cd0
float GetActorRunSpeed(ActorValueOwner* apActor, float afEquippedWeight, bool abSneaking, bool abSprinting) {
    float speed = fMoveCharRunBase.uValue.f;
    float maximum = fMoveWeightMax.uValue.f;
    if (afEquippedWeight > maximum)
        afEquippedWeight = maximum;
    float minimum = fMoveWeightMin.uValue.f;
    float encumbrance = (minimum + afEquippedWeight) / (maximum - minimum);
    speed *= 1.0f - encumbrance * fMoveEncumEffect.uValue.f;
    ActorValue& values = BSTSingletonImplicit_QInstance();
    float multiplier = apActor->GetActorValue(*values.speedMult) * 0.01f;
    if (multiplier > 0.0f)
        speed *= multiplier;
    float result = speed;
    if (abSprinting) result = DAT_14372c7b0 * speed;
    return result;
}
}
}   // namespace f4m_140663cd0

// @f4 0x140663d90
// GamePlayFormulas::GetActorFlyWalkSpeed   gameplayformulas.cpp:695
namespace f4m_140663da0 {
extern "C" float DAT_14372c768;

extern "C" float GamePlayFormulas_GetActorWalkSpeed();

float GamePlayFormulas_GetActorFlyWalkSpeed(float scalar)
{
    float val = GamePlayFormulas_GetActorWalkSpeed();
    float factor = DAT_14372c768;
    return val * factor;
}
}   // namespace f4m_140663da0

// @f4 0x140663dc0
// GamePlayFormulas::GetActorFlyRunSpeed   gameplayformulas.cpp:708
namespace f4m_140663dd0 {
extern "C" float DAT_14372c780;

extern "C" float GamePlayFormulas_GetActorRunSpeed();

float GamePlayFormulas_GetActorFlyRunSpeed(float scalar)
{
    float val = GamePlayFormulas_GetActorRunSpeed();
    float factor = DAT_14372c780;
    return val * factor;
}
}   // namespace f4m_140663dd0

// @f4 0x140663df0
// GamePlayFormulas::GetActorAmmoDesirability   gameplayformulas.cpp:584
namespace f4m_140663e00 {
// Reasoned: a 16-bit value as a float (SSE2 integer conversion).
float GamePlayFormulas_GetActorAmmoDesirability(uint16_t value)
{
    return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(value)));
}
}   // namespace f4m_140663e00

// @f4 0x140663e10
// GamePlayFormulas::GetActorClothingDesirability   gameplayformulas.cpp:592
namespace f4m_140663e20 {
// Reasoned: an unsigned 32-bit value as a float.
float GamePlayFormulas_GetActorClothingDesirability(uint32_t value)
{
    return (float)value;
}
}   // namespace f4m_140663e20

// @f4 0x140663e30
// GamePlayFormulas::GetActorArmorDesirability   gameplayformulas.cpp:601
namespace f4m_140663e40 {
// Adds two floats.
float GamePlayFormulas_GetActorArmorDesirability(float left, float right)
{
    return left + right;
}
}   // namespace f4m_140663e40

// @f4 0x140663e40
// GamePlayFormulas::GetActorMaxEncumbrance   gameplayformulas.cpp:718
namespace f4m_140663e50 {
extern "C" float DAT_14372ad58;

extern "C" float GamePlayFormulas_GetActorMaxEncumbrance(float a)
{
    float b = DAT_14372ad58 * a;
    return b >= 0.0f ? b : 0.0f;
}
}   // namespace f4m_140663e50

// @f4 0x140663e60
// GamePlayFormulas::GetActorObjectDesirability   gameplayformulas.cpp:731
namespace f4m_140663e70 {
// Reasoned: an unsigned 32-bit value as a float.
float GamePlayFormulas_GetActorObjectDesirability(uint32_t value)
{
    return (float)value;
}
}   // namespace f4m_140663e70

// @f4 0x140663e80
// GamePlayFormulas::CalcLowLevelNPCHealthMult   gameplayformulas.cpp:740
namespace f4m_140663e90 {
extern int DAT_14372a728;
extern float DAT_14372a710;

float GamePlayFormulas_CalcLowLevelNPCHealthMult(int index)
{
    int count = DAT_14372a728;
    float result = 1.0f;
    if (index < count)
    {
        float range = 1.0f - DAT_14372a710;
        float ratio = (float)index / (float)count;
        result = ratio * range + DAT_14372a710;
    }
    return result;
}
}   // namespace f4m_140663e90

// @f4 0x140663ed0
// GamePlayFormulas::CalcPCBaseHealth   gameplayformulas.cpp:763
namespace f4m_140663ee0 {
extern float DAT_14372afb0; // 2.0

// Reasoned: scales a count by 2 (the scale is a float constant truncated to an integer).
struct FUN_140663ee0_Owner
{
    int32_t GamePlayFormulas_CalcPCBaseHealth(int32_t count) const;
};

int32_t FUN_140663ee0_Owner::GamePlayFormulas_CalcPCBaseHealth(int32_t count) const
{
    return (int32_t)DAT_14372afb0 * count;
}
}   // namespace f4m_140663ee0

// @f4 0x140663f30
// GamePlayFormulas::GetRepairedCondition   gameplayformulas.cpp:780
namespace f4m_140663f40 {
extern float DAT_14372b190;
extern float DAT_14372b1a8;
extern float DAT_14372b1f0;
extern float DAT_14372b1c0;
extern float DAT_14372b1d8;

static inline float RoundHalfUp(float f)
{
    int i = (int)f;
    return (float)(i + ((f - (float)i) >= 0.5f ? 1 : 0));
}

namespace GamePlayFormulas { float GetRepairedCondition(int, float, float, int*); }

// src: PC_PDB_2019 0x140663f40
float GamePlayFormulas::GetRepairedCondition(int aiRepairSkill, float afCondition1, float afCondition2, int* apiMinSkillNeeded)
{
    float fSkill = (float)aiRepairSkill;
    afCondition2 = afCondition2 * 0.1f;
    afCondition1 = afCondition1 * 0.1f;
    float skillBonus = (DAT_14372b1a8 - DAT_14372b190) * fSkill * 0.01f;
    float lo = !(afCondition1 >= afCondition2) ? afCondition1 : afCondition2;
    lo = lo * DAT_14372b1c0;
    float range = DAT_14372b1f0 - DAT_14372b1d8;
    float cap = range * fSkill * 0.01f + DAT_14372b1d8;
    float hi = afCondition1 > afCondition2 ? afCondition1 : afCondition2;
    float result = DAT_14372b190 + hi + skillBonus + lo;
    if (result >= cap)
        result = cap;
    if (apiMinSkillNeeded) {
        int hh = (int)RoundHalfUp(hi * 100.0f);
        int rr = (int)RoundHalfUp(result * 100.0f);
        if (rr <= hh)
            *apiMinSkillNeeded = (int)((hi + 0.1f - DAT_14372b1d8) * 100.0f / range);
    }
    return result * 10.0f;
}
}   // namespace f4m_140663f40

// @f4 0x140664170
// GamePlayFormulas::CalculatePotionDurationMagnitude   gameplayformulas.cpp:850
namespace f4m_140664180 {
extern float DAT_14372b250;  // fPotionT1MagMult
extern float DAT_14372de38;  // fMagicCostScale
extern float DAT_14372d358;  // fMagicDurMagBaseCostMult
extern float DAT_14372b268;  // fPotionT1RetMagMult
extern float DAT_14372b280;  // fPotionT1RetDurMult
extern float DAT_14372b2c8;  // fPotionT1AleMagMult
extern float DAT_14372b2e0;  // fPotionT1AleDurMult
extern float DAT_14372b298;  // fPotionT1CalMagMult

enum ApparatusMode { Retort = 1, Alembic, Calcinator, RetortAndCalcinator, AlembicAndCalcinator };

void GamePlayFormulas_CalculatePotionDurationMagnitude(float& magnitude, float& duration, float baseCost, float potionValue,
    int apparatus, bool harmful, float retort, float alembic, float calcinator, bool suppress)
{
    magnitude = powf(DAT_14372b250 * potionValue / baseCost, 1.0f / (DAT_14372de38 + 1.0f));
    duration = magnitude / DAT_14372b250 / DAT_14372d358;
    switch (apparatus) {
    case RetortAndCalcinator:
        if (!harmful && !suppress) {
            magnitude += magnitude * retort * DAT_14372b268 + duration * calcinator * DAT_14372b298;
            duration += duration * retort * DAT_14372b280 + duration * calcinator * DAT_14372b298;
        } else {
            magnitude += DAT_14372b298 * calcinator * magnitude;
            duration += DAT_14372b298 * calcinator * duration;
        }
        break;
    case Retort:
        if (!harmful && !suppress) {
            magnitude *= DAT_14372b268 * retort + 1.0f;
            duration *= DAT_14372b280 * retort + 1.0f;
        }
        // A harmful effect also receives the alembic adjustment.
    case Alembic:
        if (harmful && !suppress) {
            magnitude *= DAT_14372b2c8 * alembic + 1.0f;
            duration *= DAT_14372b2e0 * alembic + 1.0f;
        }
        break;
    case AlembicAndCalcinator:
        if (harmful && !suppress) {
            float magnitudeAdjustment = DAT_14372b298 * calcinator * magnitude;
            magnitudeAdjustment += DAT_14372b2c8 * alembic * magnitude;
            magnitude += magnitudeAdjustment;
            float durationAdjustment = DAT_14372b298 * calcinator * duration;
            durationAdjustment += DAT_14372b2e0 * alembic * duration;
            duration += durationAdjustment;
        } else {
            magnitude += DAT_14372b298 * calcinator * magnitude;
            duration += DAT_14372b298 * calcinator * duration;
        }
        // Apply the standalone calcinator adjustment after the combined one.
    case Calcinator:
        magnitude += DAT_14372b298 * calcinator * magnitude;
        duration += DAT_14372b298 * calcinator * duration;
        break;
    }
}
}   // namespace f4m_140664180

// @f4 0x140664570
// GamePlayFormulas::CalculatePotionMagnitude   gameplayformulas.cpp:952
namespace f4m_140664580 {
extern float DAT_14372d358;   // the ratio divisor setting
extern float DAT_14372de38;   // the curve exponent setting (its reciprocal is used)
extern float DAT_14372b340;   // the first bonus factor setting
extern float DAT_14372b358;   // the extra bonus factor setting
extern float DAT_14372b370;   // the second bonus factor setting

// src: reasoned name (a scaled chance; the real name is not known yet).
// The base value is (value / scale / divisor) ^ (1 / exponent); kinds 1-5 add bonuses from the given factors
// unless excluded.
void GamePlayFormulas_CalculatePotionMagnitude(float* result, float scale, float value, int32_t kind, bool second, float first, float secondValue,
                   float extra, bool excluded)
{
    const float base = powf(value / scale / DAT_14372d358, 1.0f / DAT_14372de38);
    *result = base;
    switch (kind) {
    case 1:
        if (!second) {
            if (!excluded) {
                *result = base * first * DAT_14372b340 + base;
            }
            break;
        }
        // fall through
    case 2:
        if (second && !excluded) {
            *result = base * secondValue * DAT_14372b370 + base;
        }
        break;
    case 4:
        if (!second && !excluded) {
            *result = base * first * DAT_14372b340 * extra * DAT_14372b358 + base;
            break;
        }
        // fall through
    case 3:
        *result = base * extra * DAT_14372b358 + base;
        break;
    case 5:
        if (second && !excluded) {
            *result = base * secondValue * DAT_14372b370 * extra * DAT_14372b358 + base;
        } else {
            *result = base * extra * DAT_14372b358 + base;
        }
        break;
    }
}
}   // namespace f4m_140664580

// @f4 0x1406646e0
// GamePlayFormulas::SwimBreathTime   gameplayformulas.cpp:1003
namespace f4m_1406646f0 {
extern float DAT_14372ad70;

void BGSEntryPoint_HandleEntryPoint(void* unused, void* object, float* outValue);

struct FormWithType_1406646f0 {
    uint8_t unk00[0x1a];
    uint8_t typeCode;
};

float GamePlayFormulas_SwimBreathTime(FormWithType_1406646f0* form)
{
    float value;
    FormWithType_1406646f0* target = 0;
    if (form->typeCode == 0x41)
        target = form;
    value = DAT_14372ad70;

    if (target != 0)
        BGSEntryPoint_HandleEntryPoint(0, target, &value);

    return value;
}
}   // namespace f4m_1406646f0

// @f4 0x140664720
// GamePlayFormulas::SwimBreathDamage   gameplayformulas.cpp:1020
namespace f4m_140664730 {
extern "C" float DAT_14372ad88;

float GamePlayFormulas_SwimBreathDamage(int32_t scalar)
{
    float factor = DAT_14372ad88;
    float val = (float)scalar;
    return val * factor;
}
}   // namespace f4m_140664730

// @f4 0x140664740
// GamePlayFormulas::CalcImpactShaderAmount   gameplayformulas.cpp:1046
namespace f4m_140664750 {
extern "C" float DAT_14372c7e0;
extern "C" float DAT_142c48d60;
extern "C" float DAT_14372c810;
extern "C" float DAT_14372c7f8;

extern "C" float GamePlayFormulas_CalcImpactShaderAmount(float x)
{
    float limit = DAT_14372c7e0;
    if (x > limit) {
        return 0.0f;
    }
    float t = x / limit;
    float result = (DAT_142c48d60 - t) * (DAT_14372c810 - DAT_14372c7f8) + DAT_14372c7f8;
    return result;
}
}   // namespace f4m_140664750

// @f4 0x140664790
// GamePlayFormulas::GetForceLockChance   gameplayformulas.cpp:1306
namespace f4m_1406647a0 {
extern "C" float DAT_14372cd38;
extern "C" float DAT_14372cd20;
extern "C" float DAT_14372cd50;
extern "C" float DAT_142c4b198;
extern "C" float DAT_14372cd68;

extern "C" float GamePlayFormulas_GetForceLockChance(float xmm0, int edx)
{
    float v = DAT_14372cd38 * xmm0;
    v = v + DAT_14372cd20;
    v = v - static_cast<float>(edx);
    v = v * DAT_142c4b198;
    if (v >= DAT_14372cd50) {
        v = DAT_14372cd50;
    }
    float result = DAT_14372cd68;
    if (v > result) {
        result = v;
    }
    return result;
}
}   // namespace f4m_1406647a0

// @f4 0x1406647e0
// GamePlayFormulas::CanPickLockGateCheck   gameplayformulas.cpp:1314
namespace f4m_1406647f0 {
extern float DAT_142c4b1f0;
extern void* pPlayer;

void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* context, float* value);

bool GamePlayFormulas_CanPickLockGateCheck(uint32_t threshold)
{
    float value = DAT_142c4b1f0;
    BGSEntryPoint_HandleEntryPoint(0x3e, pPlayer, &value);
    return value >= (float)(int)threshold;
}
}   // namespace f4m_1406647f0

// @f4 0x1406648c0
// GamePlayFormulas::GetHackingWordLength   gameplayformulas.cpp:1347
namespace f4m_1406648d0 {
// Returns 4 + 2 * index, plus one when the flag is set, capped at 12.  src: reasoned name
unsigned int GetClampedSlot(unsigned int index, bool flag)
{
    unsigned int slot = index * 2 + (flag ? 1 : 0) + 4;
    return slot > 12 ? 12 : slot;
}
}   // namespace f4m_1406648d0

// @f4 0x1406648e0
// GamePlayFormulas::CanHackGateCheck   gameplayformulas.cpp:1364
namespace f4m_1406648f0 {
extern "C" void BGSEntryPoint_HandleEntryPoint(int id, void* param, float* out);
extern "C" float DAT_142c4b1f0;
extern "C" void* pPlayer;

extern "C" bool GamePlayFormulas_CanHackGateCheck(int value)
{
    float result = DAT_142c4b1f0;
    BGSEntryPoint_HandleEntryPoint(0x62, pPlayer, &result);
    return result >= static_cast<float>(value);
}
}   // namespace f4m_1406648f0

// @f4 0x140664930
// GamePlayFormulas::GetLockXPReward   gameplayformulas.cpp:1383
namespace f4m_140664940 {
float GamePlayFormulas_GetLockXPReward(unsigned int auiArg0)
{
	float uResult = 0.0f;
	switch (auiArg0)
	{
	case 0:
		uResult = 30.0f;
		break;
	case 1:
		uResult = 40.0f;
		break;
	case 2:
		uResult = 50.0f;
		break;
	case 3:
		uResult = 60.0f;
		break;
	}
	return uResult;
}
}   // namespace f4m_140664940

// @f4 0x140664970
// GamePlayFormulas::CalcSprintingActionPoints   gameplayformulas.cpp:1707
namespace f4m_140664980 {
extern "C" float DAT_14372d1b8;
extern "C" float DAT_14372d1a0;
extern "C" float DAT_14372d1e8;
extern "C" float DAT_14372d1d0;
extern "C" float DAT_14372acf8;

extern "C" float GamePlayFormulas_CalcSprintingActionPoints(float x, float y, float z)
{
    float a = DAT_14372d1b8 * x + DAT_14372d1a0;
    a *= y;
    float b = DAT_14372d1e8 * z + DAT_14372d1d0;
    return a * b * DAT_14372acf8;
}
}   // namespace f4m_140664980

// @f4 0x1406649c0
// GamePlayFormulas::SetBarterRef   gameplayformulas.cpp:1662
namespace f4m_1406649d0 {
extern uint32_t nsCalculateItemValue_hBarterRef;

// Stores the value globally.
void GamePlayFormulas_SetBarterRef(const uint32_t* value)
{
    nsCalculateItemValue_hBarterRef = *value;
}
}   // namespace f4m_1406649d0

// @f4 0x1406649d0
// GamePlayFormulas::SetBarterSelling   gameplayformulas.cpp:1667
namespace f4m_1406649e0 {
// mov byte ptr [rip -> nsCalculateItemValue_bSellingItem], cl. // src: reasoned name

extern "C" { extern unsigned char nsCalculateItemValue_bSellingItem; }

void GamePlayFormulas_SetBarterSelling(char v)
{
    nsCalculateItemValue_bSellingItem = v;
}
}   // namespace f4m_1406649e0

// @f4 0x1406649e0
// GamePlayFormulas::CalculateItemValue   gameplayformulas.cpp:1675
namespace f4m_1406649f0 {
class ActorValueInfo;
class BGSKeyword;
class TBO_InstanceData;

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& actorValue) const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T> class RetainedRef {
public:
    explicit RetainedRef(T* ptr) : ptr(ptr) {}
    ~RetainedRef() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* const ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue {
public:
    ActorValueInfo* precedingValues[17];
    ActorValueInfo* barterActorValue;
};

class AiFormulas {
public:
    static float GetBarterValue(float value, float actorValue, bool selling, TESObjectREFR* merchant);
};

extern Setting* ExtraHealth_HealthPrefixData;
extern Setting* DAT_1436d2858;
extern TESObjectREFR* pPlayer;
extern BSPointerHandle<Actor> nsCalculateItemValue_hBarterRef;
extern bool nsCalculateItemValue_bSellingItem;

namespace GamePlayFormulas {
// src: PC_PDB_2019 0x1406649f0
float CalculateItemValue(float value, float valueModifier) {
    float minimum;
    float spread;
    if (ExtraHealth_HealthPrefixData && DAT_1436d2858) {
        minimum = ExtraHealth_HealthPrefixData->uValue.f;
        spread = DAT_1436d2858->uValue.f - minimum;
    } else {
        minimum = 1.0f;
        spread = 0.0f;
    }
    const float maximum = spread + minimum;

    NiPointer<Actor> resolved;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(nsCalculateItemValue_hBarterRef, resolved);
    const RetainedRef<Actor> merchant(resolved.get());
    if (merchant.ptr) {
        TESObjectREFR* player = pPlayer;
        const ActorValueInfo& actorValue = *BSTSingletonImplicit<ActorValue>::QInstance().barterActorValue;
        const float playerValue = player->GetActorValue(actorValue);
        value = AiFormulas::GetBarterValue(value, playerValue, nsCalculateItemValue_bSellingItem, merchant.ptr);
    }
    if (maximum > 1.0f) {
        value *= (valueModifier - 1.0f) / (maximum - 1.0f) + 1.0f;
    }
    return value;
}
}
}   // namespace f4m_1406649f0

// @f4 0x140664b20
// GamePlayFormulas::GetRequiredExperiencePoints   gameplayformulas.cpp:1065
namespace f4m_140664b30 {
extern int DAT_14372c840;
extern int DAT_14372c828;
extern float DAT_142c4b1a0;

// src: reasoned name - quadratic response curve
float GamePlayFormulas_GetRequiredExperiencePoints(unsigned int x) {
    float base = (float)DAT_14372c840;
    float x1 = (float)(x - 1);
    float x2 = (float)(x - 2);
    unsigned int product = (x - 1) * DAT_14372c828;
    float extra = (float)product;
    return base * DAT_142c4b1a0 * x1 * x2 + extra;
}
}   // namespace f4m_140664b30

// @f4 0x140664c40
// GamePlayFormulas::GetDifficultyMultiplier   gameplayformulas.cpp:1159
namespace f4m_140664c50 {
extern void** BSTSingletonImplicit_QInstance();
extern Setting* pDiffMultHPToPC[];
extern Setting* pDiffMultHPByPC[];
extern Setting* pDiffMultXP[];
extern float DAT_142c48d60;

float GamePlayFormulas_GetDifficultyMultiplier(int index, void* key, bool flag)
{
    if (key == BSTSingletonImplicit_QInstance()[27]) {
        if (flag)
            return pDiffMultHPToPC[index]->uValue.f;
        return pDiffMultHPByPC[index]->uValue.f;
    }
    if (key == BSTSingletonImplicit_QInstance()[26])
        return pDiffMultXP[index]->uValue.f;
    return DAT_142c48d60;
}
}   // namespace f4m_140664c50

// @f4 0x140664d00
// GamePlayFormulas::GetDifficultyLegendaryMultipliers   gameplayformulas.cpp:1218
namespace f4m_140664d10 {
struct Entry
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Table
{
    uint8_t unknown000[0x3729fc0];
    Entry* entries[11];
};

extern Table DAT_140000000;

void GamePlayFormulas_GetDifficultyLegendaryMultipliers(int index, uint32_t* firstOut, uint32_t* secondOut)
{
    firstOut[0] = DAT_140000000.entries[index]->value;
    secondOut[0] = DAT_140000000.entries[index + 10]->value;
}
}   // namespace f4m_140664d10

// @f4 0x140664da0
// GamePlayFormulas::ShouldRewardExperienceForKill   gameplayformulas.cpp:1291
namespace f4m_140664db0 {
extern "C" float DAT_14372cd08;

bool GamePlayFormulas_ShouldRewardExperienceForKill(float val, float scalar)
{
    float threshold = DAT_14372cd08;
    float limit = scalar * threshold;
    return val >= limit;
}
}   // namespace f4m_140664db0

// @f4 0x140664dc0
// GamePlayFormulas::GetLockPickSkillUsage   gameplayformulas.cpp:1415
namespace f4m_140664dd0 {
float GamePlayFormulas_GetLockPickSkillUsage(unsigned int auiArg0)
{
	float uResult = 0.0f;
	switch (auiArg0)
	{
	case 0:
		uResult = 2.0f;
		break;
	case 1:
		uResult = 3.0f;
		break;
	case 2:
		uResult = 4.0f;
		break;
	case 3:
		uResult = 5.0f;
		break;
	}
	return uResult;
}
}   // namespace f4m_140664dd0

// @f4 0x140664e00
// GamePlayFormulas::GetLockPickBrokenSkillUsage   gameplayformulas.cpp:1443
namespace f4m_140664e10 {
extern float DAT_14372ce70;

float GamePlayFormulas_GetLockPickBrokenSkillUsage()
{
    return DAT_14372ce70;
}
}   // namespace f4m_140664e10

// @f4 0x140664e10
// GamePlayFormulas::GetSweetSpotAngle   gameplayformulas.cpp:1458
namespace f4m_140664e20 {
// GamePlayFormulas_GetSweetSpotAngle: computes a scaled value: (rate * a_value + offset) * a_scale times the
// multiplier for a_kind (0..3, none otherwise), plus a_count times the per-unit bonus.

extern float DAT_14372ceb8;
extern float DAT_14372cea0;
extern float DAT_14372ce88;
extern float DAT_14372ced0;
extern float DAT_14372cee8;
extern float DAT_14372cf00;
extern float DAT_14372cf18;

float GamePlayFormulas_GetSweetSpotAngle(float a_value, int a_kind, unsigned int a_count, float a_scale)
{
    float base = (DAT_14372ceb8 * a_value + DAT_14372cea0) * a_scale;
    float bonus = static_cast<float>(a_count) * DAT_14372ce88;
    float multiplier = 0.0f;
    switch (a_kind) {
    case 0:
        multiplier = DAT_14372ced0;
        break;
    case 1:
        multiplier = DAT_14372cee8;
        break;
    case 2:
        multiplier = DAT_14372cf00;
        break;
    case 3:
        multiplier = DAT_14372cf18;
        break;
    }
    return multiplier * base + bonus;
}
}   // namespace f4m_140664e20

// @f4 0x140664ea0
// GamePlayFormulas::GetPartialPickAngle   gameplayformulas.cpp:1481
namespace f4m_140664eb0 {
extern float DAT_14372cf30;  // fLockpickSkillPartialPickBase
extern float DAT_14372cf48;  // fLockpickSkillPartialPickMult
extern float DAT_14372cf60;  // fPartialPickEasy
extern float DAT_14372cf78;  // fPartialPickAverage
extern float DAT_14372cf90;  // fPartialPickHard
extern float DAT_14372cfa8;  // fPartialPickVeryHard

// src: PDB 1.10.155
// GamePlayFormulas::GetPartialPickAngle
float GamePlayFormulas_GetPartialPickAngle(float afPlayerSkill, unsigned int auiLockLevel)
{
    float v2 = DAT_14372cf48 * afPlayerSkill;
    float v4 = v2 + DAT_14372cf30;
    float f = 0.0f;
    if (auiLockLevel != 0)
    {
        switch (auiLockLevel)
        {
        case 1:
            return DAT_14372cf78 * v4;
        case 2:
            return DAT_14372cf90 * v4;
        case 3:
            return DAT_14372cfa8 * v4;
        default:
            break;
        }
    }
    else
    {
        f = DAT_14372cf60;
    }
    return f * v4;
}
}   // namespace f4m_140664eb0

// @f4 0x140664f10
// GamePlayFormulas::GetPickBreakSeconds   gameplayformulas.cpp:1507
namespace f4m_140664f20 {
extern const float DAT_14372cfc0;
extern const float DAT_14372cfd8;
extern const float DAT_14372cff0;
extern const float DAT_14372d008;
extern const float DAT_14372d020;
extern const float DAT_14372d038;

float GamePlayFormulas_GetPickBreakSeconds(float input, int32_t level, float scale)
{
    float levelScale = 0.0f;
    switch (level)
    {
    case 0: levelScale = DAT_14372cff0; break;
    case 1: levelScale = DAT_14372d008; break;
    case 2: levelScale = DAT_14372d020; break;
    case 3: levelScale = DAT_14372d038; break;
    }

    return (DAT_14372cfd8 * input + DAT_14372cfc0) * (levelScale * scale);
}
}   // namespace f4m_140664f20

// @f4 0x140664f70
// GamePlayFormulas::GetSneakPerSecondSkillUsage   gameplayformulas.cpp:1529
namespace f4m_140664f80 {
extern int DAT_14372d068;
extern float DAT_14372d080;

float GamePlayFormulas_GetSneakPerSecondSkillUsage(int a1) {
    if (a1 == 0 || a1 >= DAT_14372d068 || a1 == -1000)
        return 0.0f;
    return DAT_14372d080;
}
}   // namespace f4m_140664f80

// @f4 0x140664fa0
// GamePlayFormulas::GetRechargeSkillUsage   gameplayformulas.cpp:1550
namespace f4m_140664fb0 {
extern "C" float DAT_14372d0b0;

float GamePlayFormulas_GetRechargeSkillUsage(float scalar)
{
    float factor = DAT_14372d0b0;
    return scalar * factor;
}
}   // namespace f4m_140664fb0

// @f4 0x140664fc0
// GamePlayFormulas::CalculateEnchantingPower   gameplayformulas.cpp:1574
namespace f4m_140664fd0 {
extern SettingT<GameSettingCollection> fEnchantingSkillFactor;

namespace GamePlayFormulas {
float CalculateEnchantingPower(float basePower, float skill)  // src: PC_PDB_2019 0x140664fd0
{
    const float skillPower = (skill * 0.01f) * (fEnchantingSkillFactor.uValue.f - 1.0f) + 1.0f;
    const float skillScale = (skill - 14.0f) * (1.0f / 85.0f);
    const float scale = skillScale > 0.01f ? skillScale : 0.01f;
    return ((skillPower - 1.0f) * scale + 1.0f) * basePower;
}
}
}   // namespace f4m_140664fd0

// @f4 0x140665020
// GamePlayFormulas::CalculateEnchantingCost   gameplayformulas.cpp:1588
namespace f4m_140665030 {
extern float DAT_14372d0e0;
extern float DAT_14372d110;
extern float DAT_14372d128;
extern float DAT_14372d0f8;
extern const float DAT_142c48d60;

// Falloff curve: (1 - (k0 * distance)^k1) * strength^k2 * k3.
float GamePlayFormulas_CalculateEnchantingCost(float strength, float distance) {
    float falloff = DAT_142c48d60 - powf(DAT_14372d0e0 * distance, DAT_14372d110);
    return falloff * (powf(strength, DAT_14372d128) * DAT_14372d0f8);
}
}   // namespace f4m_140665030

// @f4 0x1406652a0
// GamePlayFormulas::CalculateVATSCriticalChargeReward   gameplayformulas.cpp:1729
namespace f4m_1406652b0 {
struct ActorValueInfo;

// Global settings; 0x140 holds the actor value the calculation reads.
struct GameSettings
{
    uint8_t pad000[0x140];
    ActorValueInfo* actorValue;  // 0x140
};

// Actor value owner; slot 1 reads a value.
class ActorValueOwner
{
public:
    virtual void Function00();
    virtual float GetActorValue(ActorValueInfo* info);
};

struct ItemBase
{
    uint8_t pad000[0x280];
    float weight;  // 0x280
};

struct ItemExtra
{
    uint8_t pad00[0xe8];
    float weight;  // 0xe8
};

// An item and its optional extra data.
struct ItemData
{
    ItemBase* base;    // 0x00
    ItemExtra* extra;  // 0x08
};

struct Actor;

extern const float DAT_14372d218;
extern const float DAT_14372d230;
extern const float DAT_14372d248;
extern Actor* pPlayer;

GameSettings* BSTSingletonImplicit_QInstance();
void BGSEntryPoint_HandleEntryPoint(int entryPoint, Actor* actor, float* value);

// Computes the value from the owner's actor value plus the item's weight, then applies perk entry point 0x77.
float GamePlayFormulas_CalculateVATSCriticalChargeReward(ActorValueOwner* owner, ItemData* item)
{
    float scale = DAT_14372d218;
    float offset = DAT_14372d230;
    ActorValueInfo* info = BSTSingletonImplicit_QInstance()->actorValue;
    float value = owner->GetActorValue(info) * scale + offset;
    if (item->base)
    {
        value += (item->extra ? item->extra->weight : item->base->weight) * DAT_14372d248;
    }
    BGSEntryPoint_HandleEntryPoint(0x77, pPlayer, &value);
    return value;
}
}   // namespace f4m_1406652b0

// @f4 0x140665510
// <lambda_ee28a736fdd314f07df90680c77323a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140665520 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ee28a736_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140665520

// @f4 0x140665590
// <lambda_8add289a71f1391aef28e063f572021e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406655a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8add289a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406655a0

// @f4 0x140665610
// <lambda_a70f166cd36a3295e8cec0680afd51be>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140665620 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a70f166c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140665620

// @f4 0x140665690
// <lambda_3397413c8b045a9fd36882e07b15b23d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406656a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3397413c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406656a0

// @f4 0x140665710
// <lambda_226023108fe244518179b03befd5a296>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140665720 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_22602310_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140665720

// @f4 0x1406657a0
// <lambda_e0316cb834059517dfe4e6727ddb39b9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406657b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e0316cb8_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406657b0

// @f4 0x1406657c0
// <lambda_e0316cb834059517dfe4e6727ddb39b9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406657d0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e0316cb8(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406657d0

// @f4 0x140665830
// <lambda_ec161006aa57aeaffef2e81fd9749dca>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140665840 {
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

bool lambda_ec161006_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140665840

// @f4 0x140665880
// <lambda_ec161006aa57aeaffef2e81fd9749dca>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140665890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ec161006(ManagedObject* const& object)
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
}   // namespace f4m_140665890

// @f4 0x1406658e0
// <lambda_8c3fbd092e92a91a3f560eefd89d477f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406658f0 {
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

bool lambda_8c3fbd09_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406658f0

// @f4 0x140665930
// <lambda_8c3fbd092e92a91a3f560eefd89d477f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140665940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c3fbd09(ManagedObject* const& object)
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
}   // namespace f4m_140665940

// @f4 0x140665990
// <lambda_1e7dba1c7e1d8a2c339c56841feb1540>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406659a0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_1e7dba1c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1406659a0

// @f4 0x1406659b0
// <lambda_1e7dba1c7e1d8a2c339c56841feb1540>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406659c0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_1e7dba1c(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_1406659c0

// @f4 0x1406659e0
// <lambda_2810fcd9f462d928fa82c1671f982ac7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406659f0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_2810fcd9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1406659f0

// @f4 0x140665a00
// <lambda_2810fcd9f462d928fa82c1671f982ac7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140665a10 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_2810fcd9(void* object) {
    BSResource_EntryDB_Force_3(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140665a10

// @f4 0x140665a70
// ActorValue::QEXPERIENCE   actorvalue.h:217
namespace f4m_140665a80 {
// ActorValue_QEXPERIENCE: the pointer at +0xD0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140665a80 {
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
    void*    value;  // D0
};

Inner_140665a80* BSTSingletonImplicit_QInstance();

void* ActorValue_QEXPERIENCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140665a80

// @f4 0x140665a90
// ActorValue::QLUCK   actorvalue.h:231
namespace f4m_140665aa0 {
// ActorValue_QLUCK: the pointer at +0x140 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140665aa0 {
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
    void*    value;  // 140
};

Inner_140665aa0* BSTSingletonImplicit_QInstance();

void* ActorValue_QLUCK()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140665aa0

// @f4 0x142a297d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a297e0 {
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
}   // namespace f4m_142a297e0

// @f4 0x142a29800
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a29810 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a29810

// @f4 0x142a29810
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a29820 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a29820()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a29820

// @f4 0x142a29860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a29870 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a29870

// @f4 0x142a29870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a29880 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a29880

// @f4 0x142a29880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a29890 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a29890

// @f4 0x142a29890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a298a0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a298a0

// @f4 0x142a298a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a298b0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a298b0

// @f4 0x142a298b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a298c0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a298c0

// @f4 0x142a298c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a298d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a298d0

// @f4 0x142a298e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a298f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a298f0

// @f4 0x142a29900
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a29910 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a29910

// @f4 0x142a29910
// `dynamic initializer for 'fAPRestoredOnPowerArmorExit''   gameplayformulas.cpp:552
namespace f4m_142a29920 {
// src: PC_PDB_2019 0x142a29920: fAPRestoredOnPowerArmorExit. One definition, two functions: its dynamic initializer 0x142a29920 and its atexit
// destructor 0x142b9e270.
SettingT<GameSettingCollection> fAPRestoredOnPowerArmorExit("fAPRestoredOnPowerArmorExit", 30.0f);
}   // namespace f4m_142a29920

// @f4 0x142a29980
// `dynamic initializer for 'fActorAnimZAdjust''   gameplayformulas.cpp:407
namespace f4m_142a29990 {
// src: PC_PDB_2019 0x142a29990: fActorAnimZAdjust. One definition, two functions: its dynamic initializer 0x142a29990 and its atexit
// destructor 0x142b9e2b0.
SettingT<GameSettingCollection> fActorAnimZAdjust("fActorAnimZAdjust", 1.8f);
}   // namespace f4m_142a29990

// @f4 0x142a299f0
// `dynamic initializer for 'fActorArmorDesirabilityDamageMult''   gameplayformulas.cpp:46
namespace f4m_142a29a00 {
// src: PC_PDB_2019 0x142a29a00: fActorArmorDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29a00 and its atexit
// destructor 0x142b9e2f0.
SettingT<GameSettingCollection> fActorArmorDesirabilityDamageMult("fActorArmorDesirabilityDamageMult", 0.5f);
}   // namespace f4m_142a29a00

// @f4 0x142a29a60
// `dynamic initializer for 'fActorArmorDesirabilitySkillMult''   gameplayformulas.cpp:47
namespace f4m_142a29a70 {
// src: PC_PDB_2019 0x142a29a70: fActorArmorDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29a70 and its atexit
// destructor 0x142b9e330.
SettingT<GameSettingCollection> fActorArmorDesirabilitySkillMult("fActorArmorDesirabilitySkillMult", 10.0f);
}   // namespace f4m_142a29a70

// @f4 0x142a29ad0
// `dynamic initializer for 'fActorLeaveWaterBreathTimer''   gameplayformulas.cpp:97
namespace f4m_142a29ae0 {
// src: PC_PDB_2019 0x142a29ae0: fActorLeaveWaterBreathTimer. One definition, two functions: its dynamic initializer 0x142a29ae0 and its atexit
// destructor 0x142b9e370.
SettingT<GameSettingCollection> fActorLeaveWaterBreathTimer("fActorLeaveWaterBreathTimer", 4.0f);
}   // namespace f4m_142a29ae0

// @f4 0x142a29b40
// `dynamic initializer for 'fActorLuckSkillMult''   gameplayformulas.cpp:39
namespace f4m_142a29b50 {
// src: PC_PDB_2019 0x142a29b50: fActorLuckSkillMult. One definition, two functions: its dynamic initializer 0x142a29b50 and its atexit
// destructor 0x142b9e3b0.
SettingT<GameSettingCollection> fActorLuckSkillMult("fActorLuckSkillMult", 0.4f);
}   // namespace f4m_142a29b50

// @f4 0x142a29bb0
// `dynamic initializer for 'fActorStrengthEncumbranceMult''   gameplayformulas.cpp:94
namespace f4m_142a29bc0 {
// src: PC_PDB_2019 0x142a29bc0: fActorStrengthEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a29bc0 and its atexit
// destructor 0x142b9e3f0.
SettingT<GameSettingCollection> fActorStrengthEncumbranceMult("fActorStrengthEncumbranceMult", 5.0f);
}   // namespace f4m_142a29bc0

// @f4 0x142a29c20
// `dynamic initializer for 'fActorSwimBreathDamage''   gameplayformulas.cpp:96
namespace f4m_142a29c30 {
// src: PC_PDB_2019 0x142a29c30: fActorSwimBreathDamage. One definition, two functions: its dynamic initializer 0x142a29c30 and its atexit
// destructor 0x142b9e430.
SettingT<GameSettingCollection> fActorSwimBreathDamage("fActorSwimBreathDamage", 0.2f);
}   // namespace f4m_142a29c30

// @f4 0x142a29c90
// `dynamic initializer for 'fActorSwimBreathTime''   gameplayformulas.cpp:95
namespace f4m_142a29ca0 {
// src: PC_PDB_2019 0x142a29ca0: fActorSwimBreathTime. One definition, two functions: its dynamic initializer 0x142a29ca0 and its atexit
// destructor 0x142b9e470.
SettingT<GameSettingCollection> fActorSwimBreathTime("fActorSwimBreathTime", 35.0f);
}   // namespace f4m_142a29ca0

// @f4 0x142a29d00
// `dynamic initializer for 'fActorWeaponDesirabilityDamageMult''   gameplayformulas.cpp:44
namespace f4m_142a29d10 {
// src: PC_PDB_2019 0x142a29d10: fActorWeaponDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29d10 and its atexit
// destructor 0x142b9e4b0.
SettingT<GameSettingCollection> fActorWeaponDesirabilityDamageMult("fActorWeaponDesirabilityDamageMult", 0.5f);
}   // namespace f4m_142a29d10

// @f4 0x142a29d70
// `dynamic initializer for 'fActorWeaponDesirabilitySkillMult''   gameplayformulas.cpp:45
namespace f4m_142a29d80 {
// src: PC_PDB_2019 0x142a29d80: fActorWeaponDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29d80 and its atexit
// destructor 0x142b9e4f0.
SettingT<GameSettingCollection> fActorWeaponDesirabilitySkillMult("fActorWeaponDesirabilitySkillMult", 10.0f);
}   // namespace f4m_142a29d80

// @f4 0x142a29de0
// `dynamic initializer for 'fAlchemyIngredientInitMult''   gameplayformulas.cpp:1592
namespace f4m_142a29df0 {
// src: PC_PDB_2019 0x142a29df0: fAlchemyIngredientInitMult. One definition, two functions: its dynamic initializer 0x142a29df0 and its atexit
// destructor 0x142b9e530.
SettingT<GameSettingCollection> fAlchemyIngredientInitMult("fAlchemyIngredientInitMult", 4.0f);
}   // namespace f4m_142a29df0

// @f4 0x142a29e50
// `dynamic initializer for 'fAlchemySkillFactor''   gameplayformulas.cpp:1593
namespace f4m_142a29e60 {
// src: PC_PDB_2019 0x142a29e60: fAlchemySkillFactor. One definition, two functions: its dynamic initializer 0x142a29e60 and its atexit
// destructor 0x142b9e570.
SettingT<GameSettingCollection> fAlchemySkillFactor("fAlchemySkillFactor", 2.0f);
}   // namespace f4m_142a29e60

// @f4 0x142a29ec0
// `dynamic initializer for 'fArmorWeightLightMaxMod''   gameplayformulas.cpp:41
namespace f4m_142a29ed0 {
// src: PC_PDB_2019 0x142a29ed0: fArmorWeightLightMaxMod. One definition, two functions: its dynamic initializer 0x142a29ed0 and its atexit
// destructor 0x142b9e5b0.
SettingT<GameSettingCollection> fArmorWeightLightMaxMod("fArmorWeightLightMaxMod", 0.6f);
}   // namespace f4m_142a29ed0

// @f4 0x142a29f30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a29f40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a29f40

// @f4 0x142a29f50
// `dynamic initializer for 'fBSUnitsPerFoot''   gameplayformulas.cpp:36
namespace f4m_142a29f60 {
// src: PC_PDB_2019 0x142a29f60: fBSUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a29f60 and its atexit
// destructor 0x142b9e5f0.
SettingT<GameSettingCollection> fBSUnitsPerFoot("fBSUnitsPerFoot", 22.0f);
}   // namespace f4m_142a29f60

// @f4 0x142a29fc0
// `dynamic initializer for 'fBowZoomActionPointsDrainMult''   gameplayformulas.cpp:91
namespace f4m_142a29fd0 {
// src: PC_PDB_2019 0x142a29fd0: fBowZoomActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a29fd0 and its atexit
// destructor 0x142b9e630.
SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult("fBowZoomActionPointsDrainMult", 15.0f);
}   // namespace f4m_142a29fd0

// @f4 0x142a2a030
// `dynamic initializer for 'fBowZoomActionPointsRegenDelay''   gameplayformulas.cpp:92
namespace f4m_142a2a040 {
// src: PC_PDB_2019 0x142a2a040: fBowZoomActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2a040 and its atexit
// destructor 0x142b9e670.
SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay("fBowZoomActionPointsRegenDelay", 0.0f);
}   // namespace f4m_142a2a040

// @f4 0x142a2a0a0
// `dynamic initializer for 'fBribeBase''   gameplayformulas.cpp:189
namespace f4m_142a2a0b0 {
// src: PC_PDB_2019 0x142a2a0b0: fBribeBase. One definition, two functions: its dynamic initializer 0x142a2a0b0 and its atexit
// destructor 0x142b9e6b0.
SettingT<GameSettingCollection> fBribeBase("fBribeBase", 10.0f);
}   // namespace f4m_142a2a0b0

// @f4 0x142a2a110
// `dynamic initializer for 'fBribeMult''   gameplayformulas.cpp:190
namespace f4m_142a2a120 {
// src: PC_PDB_2019 0x142a2a120: fBribeMult. One definition, two functions: its dynamic initializer 0x142a2a120 and its atexit
// destructor 0x142b9e6f0.
SettingT<GameSettingCollection> fBribeMult("fBribeMult", 0.3f);
}   // namespace f4m_142a2a120

// @f4 0x142a2a180
// `dynamic initializer for 'fBuildableScrapCountMultBase''   gameplayformulas.cpp:1742
namespace f4m_142a2a190 {
// src: PC_PDB_2019 0x142a2a190: fBuildableScrapCountMultBase. One definition, two functions: its dynamic initializer 0x142a2a190 and its atexit
// destructor 0x142b9e730.
SettingT<GameSettingCollection> fBuildableScrapCountMultBase("fBuildableScrapCountMultBase", 0.5f);
}   // namespace f4m_142a2a190

// @f4 0x142a2a1f0
// `dynamic initializer for 'fBuoyancyMultBody''   gameplayformulas.cpp:272
namespace f4m_142a2a200 {
// src: PC_PDB_2019 0x142a2a200: fBuoyancyMultBody. One definition, two functions: its dynamic initializer 0x142a2a200 and its atexit
// destructor 0x142b9e770.
SettingT<GameSettingCollection> fBuoyancyMultBody("fBuoyancyMultBody", 1.0f);
}   // namespace f4m_142a2a200

// @f4 0x142a2a260
// `dynamic initializer for 'fBuoyancyMultExtremity''   gameplayformulas.cpp:273
namespace f4m_142a2a270 {
// src: PC_PDB_2019 0x142a2a270: fBuoyancyMultExtremity. One definition, two functions: its dynamic initializer 0x142a2a270 and its atexit
// destructor 0x142b9e7b0.
SettingT<GameSettingCollection> fBuoyancyMultExtremity("fBuoyancyMultExtremity", -0.3f);
}   // namespace f4m_142a2a270

// @f4 0x142a2a2d0
// `dynamic initializer for 'fCameraShakeDistFadeDelta''   gameplayformulas.cpp:498
namespace f4m_142a2a2e0 {
// src: PC_PDB_2019 0x142a2a2e0: fCameraShakeDistFadeDelta. One definition, two functions: its dynamic initializer 0x142a2a2e0 and its atexit
// destructor 0x142b9e7f0.
SettingT<GameSettingCollection> fCameraShakeDistFadeDelta("fCameraShakeDistFadeDelta", 2500.0f);
}   // namespace f4m_142a2a2e0

// @f4 0x142a2a340
// `dynamic initializer for 'fCameraShakeDistFadeStart''   gameplayformulas.cpp:497
namespace f4m_142a2a350 {
// src: PC_PDB_2019 0x142a2a350: fCameraShakeDistFadeStart. One definition, two functions: its dynamic initializer 0x142a2a350 and its atexit
// destructor 0x142b9e830.
SettingT<GameSettingCollection> fCameraShakeDistFadeStart("fCameraShakeDistFadeStart", 2000.0f);
}   // namespace f4m_142a2a350

// @f4 0x142a2a3b0
// `dynamic initializer for 'fCameraShakeDistMin''   gameplayformulas.cpp:496
namespace f4m_142a2a3c0 {
// src: PC_PDB_2019 0x142a2a3c0: fCameraShakeDistMin. One definition, two functions: its dynamic initializer 0x142a2a3c0 and its atexit
// destructor 0x142b9e870.
SettingT<GameSettingCollection> fCameraShakeDistMin("fCameraShakeDistMin", 300.0f);
}   // namespace f4m_142a2a3c0

// @f4 0x142a2a420
// `dynamic initializer for 'fCameraShakeExplosionDistMult''   gameplayformulas.cpp:499
namespace f4m_142a2a430 {
// src: PC_PDB_2019 0x142a2a430: fCameraShakeExplosionDistMult. One definition, two functions: its dynamic initializer 0x142a2a430 and its atexit
// destructor 0x142b9e8b0.
SettingT<GameSettingCollection> fCameraShakeExplosionDistMult("fCameraShakeExplosionDistMult", 0.001f);
}   // namespace f4m_142a2a430

// @f4 0x142a2a490
// `dynamic initializer for 'fCameraShakeFadeTime''   gameplayformulas.cpp:494
namespace f4m_142a2a4a0 {
// src: PC_PDB_2019 0x142a2a4a0: fCameraShakeFadeTime. One definition, two functions: its dynamic initializer 0x142a2a4a0 and its atexit
// destructor 0x142b9e8f0.
SettingT<GameSettingCollection> fCameraShakeFadeTime("fCameraShakeFadeTime", 0.25f);
}   // namespace f4m_142a2a4a0

// @f4 0x142a2a500
// `dynamic initializer for 'fCameraShakeMultMin''   gameplayformulas.cpp:495
namespace f4m_142a2a510 {
// src: PC_PDB_2019 0x142a2a510: fCameraShakeMultMin. One definition, two functions: its dynamic initializer 0x142a2a510 and its atexit
// destructor 0x142b9e930.
SettingT<GameSettingCollection> fCameraShakeMultMin("fCameraShakeMultMin", 0.0f);
}   // namespace f4m_142a2a510

// @f4 0x142a2a570
// `dynamic initializer for 'fCameraShakeTime''   gameplayformulas.cpp:493
namespace f4m_142a2a580 {
// src: PC_PDB_2019 0x142a2a580: fCameraShakeTime. One definition, two functions: its dynamic initializer 0x142a2a580 and its atexit
// destructor 0x142b9e970.
SettingT<GameSettingCollection> fCameraShakeTime("fCameraShakeTime", 1.25f);
}   // namespace f4m_142a2a580

// @f4 0x142a2a5e0
// `dynamic initializer for 'fChaseDetectionTimerSetting''   gameplayformulas.cpp:183
namespace f4m_142a2a5f0 {
// src: PC_PDB_2019 0x142a2a5f0: fChaseDetectionTimerSetting. One definition, two functions: its dynamic initializer 0x142a2a5f0 and its atexit
// destructor 0x142b9e9b0.
SettingT<GameSettingCollection> fChaseDetectionTimerSetting("fChaseDetectionTimerSetting", 3.0f);
}   // namespace f4m_142a2a5f0

// @f4 0x142a2a650
// `dynamic initializer for 'fClothingArmorBase''   gameplayformulas.cpp:313
namespace f4m_142a2a660 {
// src: PC_PDB_2019 0x142a2a660: fClothingArmorBase. One definition, two functions: its dynamic initializer 0x142a2a660 and its atexit
// destructor 0x142b9e9f0.
SettingT<GameSettingCollection> fClothingArmorBase("fClothingArmorBase", 0.0f);
}   // namespace f4m_142a2a660

// @f4 0x142a2a6c0
// `dynamic initializer for 'fClothingArmorScale''   gameplayformulas.cpp:312
namespace f4m_142a2a6d0 {
// src: PC_PDB_2019 0x142a2a6d0: fClothingArmorScale. One definition, two functions: its dynamic initializer 0x142a2a6d0 and its atexit
// destructor 0x142b9ea30.
SettingT<GameSettingCollection> fClothingArmorScale("fClothingArmorScale", 0.25f);
}   // namespace f4m_142a2a6d0

// @f4 0x142a2a730
// `dynamic initializer for 'fClothingBase''   gameplayformulas.cpp:310
namespace f4m_142a2a740 {
// src: PC_PDB_2019 0x142a2a740: fClothingBase. One definition, two functions: its dynamic initializer 0x142a2a740 and its atexit
// destructor 0x142b9ea70.
SettingT<GameSettingCollection> fClothingBase("fClothingBase", 0.0f);
}   // namespace f4m_142a2a740

// @f4 0x142a2a7a0
// `dynamic initializer for 'fClothingClassScale''   gameplayformulas.cpp:311
namespace f4m_142a2a7b0 {
// src: PC_PDB_2019 0x142a2a7b0: fClothingClassScale. One definition, two functions: its dynamic initializer 0x142a2a7b0 and its atexit
// destructor 0x142b9eab0.
SettingT<GameSettingCollection> fClothingClassScale("fClothingClassScale", 2.0f);
}   // namespace f4m_142a2a7b0

// @f4 0x142a2a810
// `dynamic initializer for 'fClothingJewelryBase''   gameplayformulas.cpp:308
namespace f4m_142a2a820 {
// src: PC_PDB_2019 0x142a2a820: fClothingJewelryBase. One definition, two functions: its dynamic initializer 0x142a2a820 and its atexit
// destructor 0x142b9eaf0.
SettingT<GameSettingCollection> fClothingJewelryBase("fClothingJewelryBase", 5.0f);
}   // namespace f4m_142a2a820

// @f4 0x142a2a880
// `dynamic initializer for 'fClothingJewelryScale''   gameplayformulas.cpp:309
namespace f4m_142a2a890 {
// src: PC_PDB_2019 0x142a2a890: fClothingJewelryScale. One definition, two functions: its dynamic initializer 0x142a2a890 and its atexit
// destructor 0x142b9eb30.
SettingT<GameSettingCollection> fClothingJewelryScale("fClothingJewelryScale", 0.05f);
}   // namespace f4m_142a2a890

// @f4 0x142a2a8f0
// `dynamic initializer for 'fCommentOnPlayerActionsTimer''   gameplayformulas.cpp:488
namespace f4m_142a2a900 {
// src: PC_PDB_2019 0x142a2a900: fCommentOnPlayerActionsTimer. One definition, two functions: its dynamic initializer 0x142a2a900 and its atexit
// destructor 0x142b9eb70.
SettingT<GameSettingCollection> fCommentOnPlayerActionsTimer("fCommentOnPlayerActionsTimer", 10.0f);
}   // namespace f4m_142a2a900

// @f4 0x142a2a960
// `dynamic initializer for 'fCommentOnPlayerKnockingThings''   gameplayformulas.cpp:490
namespace f4m_142a2a970 {
// src: PC_PDB_2019 0x142a2a970: fCommentOnPlayerKnockingThings. One definition, two functions: its dynamic initializer 0x142a2a970 and its atexit
// destructor 0x142b9ebb0.
SettingT<GameSettingCollection> fCommentOnPlayerKnockingThings("fCommentOnPlayerKnockingThings", 20.0f);
}   // namespace f4m_142a2a970

// @f4 0x142a2a9d0
// `dynamic initializer for 'fConcussionIModInterval''   gameplayformulas.cpp:325
namespace f4m_142a2a9e0 {
// src: PC_PDB_2019 0x142a2a9e0: fConcussionIModInterval. One definition, two functions: its dynamic initializer 0x142a2a9e0 and its atexit
// destructor 0x142b9ebf0.
SettingT<GameSettingCollection> fConcussionIModInterval("fConcussionIModInterval", 40.0f);
}   // namespace f4m_142a2a9e0

// @f4 0x142a2aa40
// `dynamic initializer for 'fConeProjectileEnvironmentDistance''   gameplayformulas.cpp:432
namespace f4m_142a2aa50 {
// src: PC_PDB_2019 0x142a2aa50: fConeProjectileEnvironmentDistance. One definition, two functions: its dynamic initializer 0x142a2aa50 and its atexit
// destructor 0x142b9ec30.
SettingT<GameSettingCollection> fConeProjectileEnvironmentDistance("fConeProjectileEnvironmentDistance", 500.0f);
}   // namespace f4m_142a2aa50

// @f4 0x142a2aab0
// `dynamic initializer for 'fConeProjectileEnvironmentTimer''   gameplayformulas.cpp:431
namespace f4m_142a2aac0 {
// src: PC_PDB_2019 0x142a2aac0: fConeProjectileEnvironmentTimer. One definition, two functions: its dynamic initializer 0x142a2aac0 and its atexit
// destructor 0x142b9ec70.
SettingT<GameSettingCollection> fConeProjectileEnvironmentTimer("fConeProjectileEnvironmentTimer", 0.1f);
}   // namespace f4m_142a2aac0

// @f4 0x142a2ab20
// `dynamic initializer for 'fConeProjectileForceBase''   gameplayformulas.cpp:427
namespace f4m_142a2ab30 {
// src: PC_PDB_2019 0x142a2ab30: fConeProjectileForceBase. One definition, two functions: its dynamic initializer 0x142a2ab30 and its atexit
// destructor 0x142b9ecb0.
SettingT<GameSettingCollection> fConeProjectileForceBase("fConeProjectileForceBase", 0.5f);
}   // namespace f4m_142a2ab30

// @f4 0x142a2ab90
// `dynamic initializer for 'fConeProjectileForceMult''   gameplayformulas.cpp:428
namespace f4m_142a2aba0 {
// src: PC_PDB_2019 0x142a2aba0: fConeProjectileForceMult. One definition, two functions: its dynamic initializer 0x142a2aba0 and its atexit
// destructor 0x142b9ecf0.
SettingT<GameSettingCollection> fConeProjectileForceMult("fConeProjectileForceMult", 1.0f);
}   // namespace f4m_142a2aba0

// @f4 0x142a2ac00
// `dynamic initializer for 'fConeProjectileForceMultAngular''   gameplayformulas.cpp:430
namespace f4m_142a2ac10 {
// src: PC_PDB_2019 0x142a2ac10: fConeProjectileForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2ac10 and its atexit
// destructor 0x142b9ed30.
SettingT<GameSettingCollection> fConeProjectileForceMultAngular("fConeProjectileForceMultAngular", 0.5f);
}   // namespace f4m_142a2ac10

// @f4 0x142a2ac70
// `dynamic initializer for 'fConeProjectileForceMultLinear''   gameplayformulas.cpp:429
namespace f4m_142a2ac80 {
// src: PC_PDB_2019 0x142a2ac80: fConeProjectileForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2ac80 and its atexit
// destructor 0x142b9ed70.
SettingT<GameSettingCollection> fConeProjectileForceMultLinear("fConeProjectileForceMultLinear", 1.0f);
}   // namespace f4m_142a2ac80

// @f4 0x142a2ace0
// `dynamic initializer for 'fConeProjectileWaterScaleMult''   gameplayformulas.cpp:433
namespace f4m_142a2acf0 {
// src: PC_PDB_2019 0x142a2acf0: fConeProjectileWaterScaleMult. One definition, two functions: its dynamic initializer 0x142a2acf0 and its atexit
// destructor 0x142b9edb0.
SettingT<GameSettingCollection> fConeProjectileWaterScaleMult("fConeProjectileWaterScaleMult", 100.0f);
}   // namespace f4m_142a2acf0

// @f4 0x142a2ad50
// `dynamic initializer for 'fCrimeDispAttack''   gameplayformulas.cpp:109
namespace f4m_142a2ad60 {
// src: PC_PDB_2019 0x142a2ad60: fCrimeDispAttack. One definition, two functions: its dynamic initializer 0x142a2ad60 and its atexit
// destructor 0x142b9edf0.
SettingT<GameSettingCollection> fCrimeDispAttack("fCrimeDispAttack", -10.0f);
}   // namespace f4m_142a2ad60

// @f4 0x142a2adc0
// `dynamic initializer for 'fCrimeDispMurder''   gameplayformulas.cpp:110
namespace f4m_142a2add0 {
// src: PC_PDB_2019 0x142a2add0: fCrimeDispMurder. One definition, two functions: its dynamic initializer 0x142a2add0 and its atexit
// destructor 0x142b9ee30.
SettingT<GameSettingCollection> fCrimeDispMurder("fCrimeDispMurder", -50.0f);
}   // namespace f4m_142a2add0

// @f4 0x142a2ae30
// `dynamic initializer for 'fCrimeDispPersonal''   gameplayformulas.cpp:114
namespace f4m_142a2ae40 {
// src: PC_PDB_2019 0x142a2ae40: fCrimeDispPersonal. One definition, two functions: its dynamic initializer 0x142a2ae40 and its atexit
// destructor 0x142b9ee70.
SettingT<GameSettingCollection> fCrimeDispPersonal("fCrimeDispPersonal", 2.0f);
}   // namespace f4m_142a2ae40

// @f4 0x142a2aea0
// `dynamic initializer for 'fCrimeDispPickpocket''   gameplayformulas.cpp:112
namespace f4m_142a2aeb0 {
// src: PC_PDB_2019 0x142a2aeb0: fCrimeDispPickpocket. One definition, two functions: its dynamic initializer 0x142a2aeb0 and its atexit
// destructor 0x142b9eeb0.
SettingT<GameSettingCollection> fCrimeDispPickpocket("fCrimeDispPickpocket", -25.0f);
}   // namespace f4m_142a2aeb0

// @f4 0x142a2af10
// `dynamic initializer for 'fCrimeDispSteal''   gameplayformulas.cpp:111
namespace f4m_142a2af20 {
// src: PC_PDB_2019 0x142a2af20: fCrimeDispSteal. One definition, two functions: its dynamic initializer 0x142a2af20 and its atexit
// destructor 0x142b9eef0.
SettingT<GameSettingCollection> fCrimeDispSteal("fCrimeDispSteal", -0.5f);
}   // namespace f4m_142a2af20

// @f4 0x142a2af80
// `dynamic initializer for 'fCrimeDispTresspass''   gameplayformulas.cpp:113
namespace f4m_142a2af90 {
// src: PC_PDB_2019 0x142a2af90: fCrimeDispTresspass. One definition, two functions: its dynamic initializer 0x142a2af90 and its atexit
// destructor 0x142b9ef30.
SettingT<GameSettingCollection> fCrimeDispTresspass("fCrimeDispTresspass", -20.0f);
}   // namespace f4m_142a2af90

// @f4 0x142a2aff0
// `dynamic initializer for 'fCrimeGoldSkillPenaltyMult''   gameplayformulas.cpp:107
namespace f4m_142a2b000 {
// src: PC_PDB_2019 0x142a2b000: fCrimeGoldSkillPenaltyMult. One definition, two functions: its dynamic initializer 0x142a2b000 and its atexit
// destructor 0x142b9ef70.
SettingT<GameSettingCollection> fCrimeGoldSkillPenaltyMult("fCrimeGoldSkillPenaltyMult", 0.1f);
}   // namespace f4m_142a2b000

// @f4 0x142a2b060
// `dynamic initializer for 'fCrimeGoldSteal''   gameplayformulas.cpp:101
namespace f4m_142a2b070 {
// src: PC_PDB_2019 0x142a2b070: fCrimeGoldSteal. One definition, two functions: its dynamic initializer 0x142a2b070 and its atexit
// destructor 0x142b9efb0.
SettingT<GameSettingCollection> fCrimeGoldSteal("fCrimeGoldSteal", 0.5f);
}   // namespace f4m_142a2b070

// @f4 0x142a2b0d0
// `dynamic initializer for 'fDamagedAPRegenDelay''   gameplayformulas.cpp:329
namespace f4m_142a2b0e0 {
// src: PC_PDB_2019 0x142a2b0e0: fDamagedAPRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b0e0 and its atexit
// destructor 0x142b9eff0.
SettingT<GameSettingCollection> fDamagedAPRegenDelay("fDamagedAPRegenDelay", 1.0f);
}   // namespace f4m_142a2b0e0

// @f4 0x142a2b140
// `dynamic initializer for 'fDamagedAVRegenDelay''   gameplayformulas.cpp:327
namespace f4m_142a2b150 {
// src: PC_PDB_2019 0x142a2b150: fDamagedAVRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b150 and its atexit
// destructor 0x142b9f030.
SettingT<GameSettingCollection> fDamagedAVRegenDelay("fDamagedAVRegenDelay", 1.0f);
}   // namespace f4m_142a2b150

// @f4 0x142a2b1b0
// `dynamic initializer for 'fDamagedConditionRegenDelay''   gameplayformulas.cpp:331
namespace f4m_142a2b1c0 {
// src: PC_PDB_2019 0x142a2b1c0: fDamagedConditionRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b1c0 and its atexit
// destructor 0x142b9f070.
SettingT<GameSettingCollection> fDamagedConditionRegenDelay("fDamagedConditionRegenDelay", 5.0f);
}   // namespace f4m_142a2b1c0

// @f4 0x142a2b220
// `dynamic initializer for 'fDamagedHealthRegenDelay''   gameplayformulas.cpp:328
namespace f4m_142a2b230 {
// src: PC_PDB_2019 0x142a2b230: fDamagedHealthRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b230 and its atexit
// destructor 0x142b9f0b0.
SettingT<GameSettingCollection> fDamagedHealthRegenDelay("fDamagedHealthRegenDelay", 1.0f);
}   // namespace f4m_142a2b230

// @f4 0x142a2b290
// `dynamic initializer for 'fDamagedRadsRegenDelay''   gameplayformulas.cpp:332
namespace f4m_142a2b2a0 {
// src: PC_PDB_2019 0x142a2b2a0: fDamagedRadsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b2a0 and its atexit
// destructor 0x142b9f0f0.
SettingT<GameSettingCollection> fDamagedRadsRegenDelay("fDamagedRadsRegenDelay", 1.0f);
}   // namespace f4m_142a2b2a0

// @f4 0x142a2b300
// `dynamic initializer for 'fDamagedStaminaRegenDelay''   gameplayformulas.cpp:330
namespace f4m_142a2b310 {
// src: PC_PDB_2019 0x142a2b310: fDamagedStaminaRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b310 and its atexit
// destructor 0x142b9f130.
SettingT<GameSettingCollection> fDamagedStaminaRegenDelay("fDamagedStaminaRegenDelay", 1.0f);
}   // namespace f4m_142a2b310

// @f4 0x142a2b370
// `dynamic initializer for 'fDeathSoundMaxDistance''   gameplayformulas.cpp:408
namespace f4m_142a2b380 {
// src: PC_PDB_2019 0x142a2b380: fDeathSoundMaxDistance. One definition, two functions: its dynamic initializer 0x142a2b380 and its atexit
// destructor 0x142b9f170.
SettingT<GameSettingCollection> fDeathSoundMaxDistance("fDeathSoundMaxDistance", 1000.0f);
}   // namespace f4m_142a2b380

// @f4 0x142a2b3e0
// `dynamic initializer for 'fDemandBase''   gameplayformulas.cpp:191
namespace f4m_142a2b3f0 {
// src: PC_PDB_2019 0x142a2b3f0: fDemandBase. One definition, two functions: its dynamic initializer 0x142a2b3f0 and its atexit
// destructor 0x142b9f1b0.
SettingT<GameSettingCollection> fDemandBase("fDemandBase", 10.0f);
}   // namespace f4m_142a2b3f0

// @f4 0x142a2b450
// `dynamic initializer for 'fDemandMult''   gameplayformulas.cpp:192
namespace f4m_142a2b460 {
// src: PC_PDB_2019 0x142a2b460: fDemandMult. One definition, two functions: its dynamic initializer 0x142a2b460 and its atexit
// destructor 0x142b9f1f0.
SettingT<GameSettingCollection> fDemandMult("fDemandMult", 0.3f);
}   // namespace f4m_142a2b460

// @f4 0x142a2b4c0
// `dynamic initializer for 'fDetectionNightEyeBonus''   gameplayformulas.cpp:261
namespace f4m_142a2b4d0 {
// src: PC_PDB_2019 0x142a2b4d0: fDetectionNightEyeBonus. One definition, two functions: its dynamic initializer 0x142a2b4d0 and its atexit
// destructor 0x142b9f230.
SettingT<GameSettingCollection> fDetectionNightEyeBonus("fDetectionNightEyeBonus", 3.0f);
}   // namespace f4m_142a2b4d0

// @f4 0x142a2b530
// `dynamic initializer for 'fDialogueChangeRateFOV''   gameplayformulas.cpp:461
namespace f4m_142a2b540 {
// src: PC_PDB_2019 0x142a2b540: fDialogueChangeRateFOV. One definition, two functions: its dynamic initializer 0x142a2b540 and its atexit
// destructor 0x142b9f270.
SettingT<GameSettingCollection> fDialogueChangeRateFOV("fDialogueChangeRateFOV", 1.0f);
}   // namespace f4m_142a2b540

// @f4 0x142a2b5a0
// `dynamic initializer for 'fDialogueDefaultInterruptPercent''   gameplayformulas.cpp:540
namespace f4m_142a2b5b0 {
// src: PC_PDB_2019 0x142a2b5b0: fDialogueDefaultInterruptPercent. One definition, two functions: its dynamic initializer 0x142a2b5b0 and its atexit
// destructor 0x142b9f2b0.
SettingT<GameSettingCollection> fDialogueDefaultInterruptPercent("fDialogueDefaultInterruptPercent", 0.08f);
}   // namespace f4m_142a2b5b0

// @f4 0x142a2b610
// `dynamic initializer for 'fDialogueFirstMenuFOV''   gameplayformulas.cpp:460
namespace f4m_142a2b620 {
// src: PC_PDB_2019 0x142a2b620: fDialogueFirstMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b620 and its atexit
// destructor 0x142b9f2f0.
SettingT<GameSettingCollection> fDialogueFirstMenuFOV("fDialogueFirstMenuFOV", 50.0f);
}   // namespace f4m_142a2b620

// @f4 0x142a2b680
// `dynamic initializer for 'fDialogueMenuFOV''   gameplayformulas.cpp:459
namespace f4m_142a2b690 {
// src: PC_PDB_2019 0x142a2b690: fDialogueMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b690 and its atexit
// destructor 0x142b9f330.
SettingT<GameSettingCollection> fDialogueMenuFOV("fDialogueMenuFOV", 50.0f);
}   // namespace f4m_142a2b690

// @f4 0x142a2b6f0
// `dynamic initializer for 'fDialogueMenuPlayerSlowDownMult''   gameplayformulas.cpp:462
namespace f4m_142a2b700 {
// src: PC_PDB_2019 0x142a2b700: fDialogueMenuPlayerSlowDownMult. One definition, two functions: its dynamic initializer 0x142a2b700 and its atexit
// destructor 0x142b9f370.
SettingT<GameSettingCollection> fDialogueMenuPlayerSlowDownMult("fDialogueMenuPlayerSlowDownMult", 0.4f);
}   // namespace f4m_142a2b700

// @f4 0x142a2b760
// `dynamic initializer for 'fDialoguePaddedAudioLengthMin''   gameplayformulas.cpp:542
namespace f4m_142a2b770 {
// src: PC_PDB_2019 0x142a2b770: fDialoguePaddedAudioLengthMin. One definition, two functions: its dynamic initializer 0x142a2b770 and its atexit
// destructor 0x142b9f3b0.
SettingT<GameSettingCollection> fDialoguePaddedAudioLengthMin("fDialoguePaddedAudioLengthMin", 2.5f);
}   // namespace f4m_142a2b770

// @f4 0x142a2b7d0
// `dynamic initializer for 'fDialoguePaddedAudioSubtitlePercent''   gameplayformulas.cpp:541
namespace f4m_142a2b7e0 {
// src: PC_PDB_2019 0x142a2b7e0: fDialoguePaddedAudioSubtitlePercent. One definition, two functions: its dynamic initializer 0x142a2b7e0 and its atexit
// destructor 0x142b9f3f0.
SettingT<GameSettingCollection> fDialoguePaddedAudioSubtitlePercent("fDialoguePaddedAudioSubtitlePercent", 0.3f);
}   // namespace f4m_142a2b7e0

// @f4 0x142a2b840
// `dynamic initializer for 'fDialogueSmartCameraCheckHeightOffset''   gameplayformulas.cpp:505
namespace f4m_142a2b850 {
// src: PC_PDB_2019 0x142a2b850: fDialogueSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a2b850 and its atexit
// destructor 0x142b9f430.
SettingT<GameSettingCollection> fDialogueSmartCameraCheckHeightOffset("fDialogueSmartCameraCheckHeightOffset", -10.0f);
}   // namespace f4m_142a2b850

// @f4 0x142a2b8b0
// `dynamic initializer for 'fDiffMultEffectDuration_E''   gameplayformulas.cpp:1244
namespace f4m_142a2b8c0 {
// src: PC_PDB_2019 0x142a2b8c0: fDiffMultEffectDuration_E. One definition, two functions: its dynamic initializer 0x142a2b8c0 and its atexit
// destructor 0x142b9f470.
SettingT<GameSettingCollection> fDiffMultEffectDuration_E("fDiffMultEffectDuration_E", 1.0f);
}   // namespace f4m_142a2b8c0

// @f4 0x142a2b920
// `dynamic initializer for 'fDiffMultEffectDuration_H''   gameplayformulas.cpp:1246
namespace f4m_142a2b930 {
// src: PC_PDB_2019 0x142a2b930: fDiffMultEffectDuration_H. One definition, two functions: its dynamic initializer 0x142a2b930 and its atexit
// destructor 0x142b9f4b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_H("fDiffMultEffectDuration_H", 1.0f);
}   // namespace f4m_142a2b930

// @f4 0x142a2b990
// `dynamic initializer for 'fDiffMultEffectDuration_N''   gameplayformulas.cpp:1245
namespace f4m_142a2b9a0 {
// src: PC_PDB_2019 0x142a2b9a0: fDiffMultEffectDuration_N. One definition, two functions: its dynamic initializer 0x142a2b9a0 and its atexit
// destructor 0x142b9f4f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_N("fDiffMultEffectDuration_N", 1.0f);
}   // namespace f4m_142a2b9a0

// @f4 0x142a2ba00
// `dynamic initializer for 'fDiffMultEffectDuration_SV''   gameplayformulas.cpp:1248
namespace f4m_142a2ba10 {
// src: PC_PDB_2019 0x142a2ba10: fDiffMultEffectDuration_SV. One definition, two functions: its dynamic initializer 0x142a2ba10 and its atexit
// destructor 0x142b9f530.
SettingT<GameSettingCollection> fDiffMultEffectDuration_SV("fDiffMultEffectDuration_SV", 0.1f);
}   // namespace f4m_142a2ba10

// @f4 0x142a2ba70
// `dynamic initializer for 'fDiffMultEffectDuration_TSV''   gameplayformulas.cpp:1249
namespace f4m_142a2ba80 {
// src: PC_PDB_2019 0x142a2ba80: fDiffMultEffectDuration_TSV. One definition, two functions: its dynamic initializer 0x142a2ba80 and its atexit
// destructor 0x142b9f570.
SettingT<GameSettingCollection> fDiffMultEffectDuration_TSV("fDiffMultEffectDuration_TSV", 0.1f);
}   // namespace f4m_142a2ba80

// @f4 0x142a2bae0
// `dynamic initializer for 'fDiffMultEffectDuration_VE''   gameplayformulas.cpp:1243
namespace f4m_142a2baf0 {
// src: PC_PDB_2019 0x142a2baf0: fDiffMultEffectDuration_VE. One definition, two functions: its dynamic initializer 0x142a2baf0 and its atexit
// destructor 0x142b9f5b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VE("fDiffMultEffectDuration_VE", 1.0f);
}   // namespace f4m_142a2baf0

// @f4 0x142a2bb50
// `dynamic initializer for 'fDiffMultEffectDuration_VH''   gameplayformulas.cpp:1247
namespace f4m_142a2bb60 {
// src: PC_PDB_2019 0x142a2bb60: fDiffMultEffectDuration_VH. One definition, two functions: its dynamic initializer 0x142a2bb60 and its atexit
// destructor 0x142b9f5f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VH("fDiffMultEffectDuration_VH", 1.0f);
}   // namespace f4m_142a2bb60

// @f4 0x142a2bbc0
// `dynamic initializer for 'fDiffMultEffectMagnitude_E''   gameplayformulas.cpp:1224
namespace f4m_142a2bbd0 {
// src: PC_PDB_2019 0x142a2bbd0: fDiffMultEffectMagnitude_E. One definition, two functions: its dynamic initializer 0x142a2bbd0 and its atexit
// destructor 0x142b9f630.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_E("fDiffMultEffectMagnitude_E", 1.0f);
}   // namespace f4m_142a2bbd0

// @f4 0x142a2bc30
// `dynamic initializer for 'fDiffMultEffectMagnitude_H''   gameplayformulas.cpp:1226
namespace f4m_142a2bc40 {
// src: PC_PDB_2019 0x142a2bc40: fDiffMultEffectMagnitude_H. One definition, two functions: its dynamic initializer 0x142a2bc40 and its atexit
// destructor 0x142b9f670.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_H("fDiffMultEffectMagnitude_H", 1.0f);
}   // namespace f4m_142a2bc40

// @f4 0x142a2bca0
// `dynamic initializer for 'fDiffMultEffectMagnitude_N''   gameplayformulas.cpp:1225
namespace f4m_142a2bcb0 {
// src: PC_PDB_2019 0x142a2bcb0: fDiffMultEffectMagnitude_N. One definition, two functions: its dynamic initializer 0x142a2bcb0 and its atexit
// destructor 0x142b9f6b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_N("fDiffMultEffectMagnitude_N", 1.0f);
}   // namespace f4m_142a2bcb0

// @f4 0x142a2bd10
// `dynamic initializer for 'fDiffMultEffectMagnitude_SV''   gameplayformulas.cpp:1228
namespace f4m_142a2bd20 {
// src: PC_PDB_2019 0x142a2bd20: fDiffMultEffectMagnitude_SV. One definition, two functions: its dynamic initializer 0x142a2bd20 and its atexit
// destructor 0x142b9f6f0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_SV("fDiffMultEffectMagnitude_SV", 0.1f);
}   // namespace f4m_142a2bd20

// @f4 0x142a2bd80
// `dynamic initializer for 'fDiffMultEffectMagnitude_TSV''   gameplayformulas.cpp:1229
namespace f4m_142a2bd90 {
// src: PC_PDB_2019 0x142a2bd90: fDiffMultEffectMagnitude_TSV. One definition, two functions: its dynamic initializer 0x142a2bd90 and its atexit
// destructor 0x142b9f730.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_TSV("fDiffMultEffectMagnitude_TSV", 0.1f);
}   // namespace f4m_142a2bd90

// @f4 0x142a2bdf0
// `dynamic initializer for 'fDiffMultEffectMagnitude_VE''   gameplayformulas.cpp:1223
namespace f4m_142a2be00 {
// src: PC_PDB_2019 0x142a2be00: fDiffMultEffectMagnitude_VE. One definition, two functions: its dynamic initializer 0x142a2be00 and its atexit
// destructor 0x142b9f770.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VE("fDiffMultEffectMagnitude_VE", 1.0f);
}   // namespace f4m_142a2be00

// @f4 0x142a2be60
// `dynamic initializer for 'fDiffMultEffectMagnitude_VH''   gameplayformulas.cpp:1227
namespace f4m_142a2be70 {
// src: PC_PDB_2019 0x142a2be70: fDiffMultEffectMagnitude_VH. One definition, two functions: its dynamic initializer 0x142a2be70 and its atexit
// destructor 0x142b9f7b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VH("fDiffMultEffectMagnitude_VH", 1.0f);
}   // namespace f4m_142a2be70

// @f4 0x142a2bed0
// `dynamic initializer for 'fDiffMultHPByPC_E''   gameplayformulas.cpp:1102
namespace f4m_142a2bee0 {
// src: PC_PDB_2019 0x142a2bee0: fDiffMultHPByPC_E. One definition, two functions: its dynamic initializer 0x142a2bee0 and its atexit
// destructor 0x142b9f7f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_E("fDiffMultHPByPCE", 1.5f);
}   // namespace f4m_142a2bee0

// @f4 0x142a2bf40
// `dynamic initializer for 'fDiffMultHPByPC_H''   gameplayformulas.cpp:1104
namespace f4m_142a2bf50 {
// src: PC_PDB_2019 0x142a2bf50: fDiffMultHPByPC_H. One definition, two functions: its dynamic initializer 0x142a2bf50 and its atexit
// destructor 0x142b9f830.
SettingT<GameSettingCollection> fDiffMultHPByPC_H("fDiffMultHPByPCH", 0.75f);
}   // namespace f4m_142a2bf50

// @f4 0x142a2bfb0
// `dynamic initializer for 'fDiffMultHPByPC_N''   gameplayformulas.cpp:1103
namespace f4m_142a2bfc0 {
// src: PC_PDB_2019 0x142a2bfc0: fDiffMultHPByPC_N. One definition, two functions: its dynamic initializer 0x142a2bfc0 and its atexit
// destructor 0x142b9f870.
SettingT<GameSettingCollection> fDiffMultHPByPC_N("fDiffMultHPByPCN", 1.0f);
}   // namespace f4m_142a2bfc0

// @f4 0x142a2c020
// `dynamic initializer for 'fDiffMultHPByPC_SV''   gameplayformulas.cpp:1106
namespace f4m_142a2c030 {
// src: PC_PDB_2019 0x142a2c030: fDiffMultHPByPC_SV. One definition, two functions: its dynamic initializer 0x142a2c030 and its atexit
// destructor 0x142b9f8b0.
SettingT<GameSettingCollection> fDiffMultHPByPC_SV("fDiffMultHPByPCSV", 0.5f);
}   // namespace f4m_142a2c030

// @f4 0x142a2c090
// `dynamic initializer for 'fDiffMultHPByPC_TSV''   gameplayformulas.cpp:1107
namespace f4m_142a2c0a0 {
// src: PC_PDB_2019 0x142a2c0a0: fDiffMultHPByPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c0a0 and its atexit
// destructor 0x142b9f8f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_TSV("fDiffMultHPByPCTSV", 0.5f);
}   // namespace f4m_142a2c0a0

// @f4 0x142a2c100
// `dynamic initializer for 'fDiffMultHPByPC_VE''   gameplayformulas.cpp:1101
namespace f4m_142a2c110 {
// src: PC_PDB_2019 0x142a2c110: fDiffMultHPByPC_VE. One definition, two functions: its dynamic initializer 0x142a2c110 and its atexit
// destructor 0x142b9f930.
SettingT<GameSettingCollection> fDiffMultHPByPC_VE("fDiffMultHPByPCVE", 2.0f);
}   // namespace f4m_142a2c110

// @f4 0x142a2c170
// `dynamic initializer for 'fDiffMultHPByPC_VH''   gameplayformulas.cpp:1105
namespace f4m_142a2c180 {
// src: PC_PDB_2019 0x142a2c180: fDiffMultHPByPC_VH. One definition, two functions: its dynamic initializer 0x142a2c180 and its atexit
// destructor 0x142b9f970.
SettingT<GameSettingCollection> fDiffMultHPByPC_VH("fDiffMultHPByPCVH", 0.5f);
}   // namespace f4m_142a2c180

// @f4 0x142a2c1e0
// `dynamic initializer for 'fDiffMultHPToPC_E''   gameplayformulas.cpp:1094
namespace f4m_142a2c1f0 {
// src: PC_PDB_2019 0x142a2c1f0: fDiffMultHPToPC_E. One definition, two functions: its dynamic initializer 0x142a2c1f0 and its atexit
// destructor 0x142b9f9b0.
SettingT<GameSettingCollection> fDiffMultHPToPC_E("fDiffMultHPToPCE", 0.75f);
}   // namespace f4m_142a2c1f0

// @f4 0x142a2c250
// `dynamic initializer for 'fDiffMultHPToPC_H''   gameplayformulas.cpp:1096
namespace f4m_142a2c260 {
// src: PC_PDB_2019 0x142a2c260: fDiffMultHPToPC_H. One definition, two functions: its dynamic initializer 0x142a2c260 and its atexit
// destructor 0x142b9f9f0.
SettingT<GameSettingCollection> fDiffMultHPToPC_H("fDiffMultHPToPCH", 1.5f);
}   // namespace f4m_142a2c260

// @f4 0x142a2c2c0
// `dynamic initializer for 'fDiffMultHPToPC_N''   gameplayformulas.cpp:1095
namespace f4m_142a2c2d0 {
// src: PC_PDB_2019 0x142a2c2d0: fDiffMultHPToPC_N. One definition, two functions: its dynamic initializer 0x142a2c2d0 and its atexit
// destructor 0x142b9fa30.
SettingT<GameSettingCollection> fDiffMultHPToPC_N("fDiffMultHPToPCN", 1.0f);
}   // namespace f4m_142a2c2d0

// @f4 0x142a2c330
// `dynamic initializer for 'fDiffMultHPToPC_SV''   gameplayformulas.cpp:1098
namespace f4m_142a2c340 {
// src: PC_PDB_2019 0x142a2c340: fDiffMultHPToPC_SV. One definition, two functions: its dynamic initializer 0x142a2c340 and its atexit
// destructor 0x142b9fa70.
SettingT<GameSettingCollection> fDiffMultHPToPC_SV("fDiffMultHPToPCSV", 2.0f);
}   // namespace f4m_142a2c340

// @f4 0x142a2c3a0
// `dynamic initializer for 'fDiffMultHPToPC_TSV''   gameplayformulas.cpp:1099
namespace f4m_142a2c3b0 {
// src: PC_PDB_2019 0x142a2c3b0: fDiffMultHPToPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c3b0 and its atexit
// destructor 0x142b9fab0.
SettingT<GameSettingCollection> fDiffMultHPToPC_TSV("fDiffMultHPToPCTSV", 2.0f);
}   // namespace f4m_142a2c3b0

// @f4 0x142a2c410
// `dynamic initializer for 'fDiffMultHPToPC_VE''   gameplayformulas.cpp:1093
namespace f4m_142a2c420 {
// src: PC_PDB_2019 0x142a2c420: fDiffMultHPToPC_VE. One definition, two functions: its dynamic initializer 0x142a2c420 and its atexit
// destructor 0x142b9faf0.
SettingT<GameSettingCollection> fDiffMultHPToPC_VE("fDiffMultHPToPCVE", 0.5f);
}   // namespace f4m_142a2c420

// @f4 0x142a2c480
// `dynamic initializer for 'fDiffMultHPToPC_VH''   gameplayformulas.cpp:1097
namespace f4m_142a2c490 {
// src: PC_PDB_2019 0x142a2c490: fDiffMultHPToPC_VH. One definition, two functions: its dynamic initializer 0x142a2c490 and its atexit
// destructor 0x142b9fb30.
SettingT<GameSettingCollection> fDiffMultHPToPC_VH("fDiffMultHPToPCVH", 2.0f);
}   // namespace f4m_142a2c490

// @f4 0x142a2c4f0
// `dynamic initializer for 'fDiffMultLegendaryChance_E''   gameplayformulas.cpp:1172
namespace f4m_142a2c500 {
// src: PC_PDB_2019 0x142a2c500: fDiffMultLegendaryChance_E. One definition, two functions: its dynamic initializer 0x142a2c500 and its atexit
// destructor 0x142b9fb70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_E("fDiffMultLegendaryChance_E", 1.0f);
}   // namespace f4m_142a2c500

// @f4 0x142a2c560
// `dynamic initializer for 'fDiffMultLegendaryChance_H''   gameplayformulas.cpp:1174
namespace f4m_142a2c570 {
// src: PC_PDB_2019 0x142a2c570: fDiffMultLegendaryChance_H. One definition, two functions: its dynamic initializer 0x142a2c570 and its atexit
// destructor 0x142b9fbb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_H("fDiffMultLegendaryChance_H", 5.0f);
}   // namespace f4m_142a2c570

// @f4 0x142a2c5d0
// `dynamic initializer for 'fDiffMultLegendaryChance_N''   gameplayformulas.cpp:1173
namespace f4m_142a2c5e0 {
// src: PC_PDB_2019 0x142a2c5e0: fDiffMultLegendaryChance_N. One definition, two functions: its dynamic initializer 0x142a2c5e0 and its atexit
// destructor 0x142b9fbf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_N("fDiffMultLegendaryChance_N", 2.0f);
}   // namespace f4m_142a2c5e0

// @f4 0x142a2c640
// `dynamic initializer for 'fDiffMultLegendaryChance_SV''   gameplayformulas.cpp:1176
namespace f4m_142a2c650 {
// src: PC_PDB_2019 0x142a2c650: fDiffMultLegendaryChance_SV. One definition, two functions: its dynamic initializer 0x142a2c650 and its atexit
// destructor 0x142b9fc30.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_SV("fDiffMultLegendaryChance_SV", 20.0f);
}   // namespace f4m_142a2c650

// @f4 0x142a2c6b0
// `dynamic initializer for 'fDiffMultLegendaryChance_TSV''   gameplayformulas.cpp:1177
namespace f4m_142a2c6c0 {
// src: PC_PDB_2019 0x142a2c6c0: fDiffMultLegendaryChance_TSV. One definition, two functions: its dynamic initializer 0x142a2c6c0 and its atexit
// destructor 0x142b9fc70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_TSV("fDiffMultLegendaryChance_TSV", 20.0f);
}   // namespace f4m_142a2c6c0

// @f4 0x142a2c720
// `dynamic initializer for 'fDiffMultLegendaryChance_VE''   gameplayformulas.cpp:1171
namespace f4m_142a2c730 {
// src: PC_PDB_2019 0x142a2c730: fDiffMultLegendaryChance_VE. One definition, two functions: its dynamic initializer 0x142a2c730 and its atexit
// destructor 0x142b9fcb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VE("fDiffMultLegendaryChance_VE", 0.5f);
}   // namespace f4m_142a2c730

// @f4 0x142a2c790
// `dynamic initializer for 'fDiffMultLegendaryChance_VH''   gameplayformulas.cpp:1175
namespace f4m_142a2c7a0 {
// src: PC_PDB_2019 0x142a2c7a0: fDiffMultLegendaryChance_VH. One definition, two functions: its dynamic initializer 0x142a2c7a0 and its atexit
// destructor 0x142b9fcf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VH("fDiffMultLegendaryChance_VH", 10.0f);
}   // namespace f4m_142a2c7a0

// @f4 0x142a2c800
// `dynamic initializer for 'fDiffMultLegendaryRarity_E''   gameplayformulas.cpp:1192
namespace f4m_142a2c810 {
// src: PC_PDB_2019 0x142a2c810: fDiffMultLegendaryRarity_E. One definition, two functions: its dynamic initializer 0x142a2c810 and its atexit
// destructor 0x142b9fd30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_E("fDiffMultLegendaryRarity_E", 5.0f);
}   // namespace f4m_142a2c810

// @f4 0x142a2c870
// `dynamic initializer for 'fDiffMultLegendaryRarity_H''   gameplayformulas.cpp:1194
namespace f4m_142a2c880 {
// src: PC_PDB_2019 0x142a2c880: fDiffMultLegendaryRarity_H. One definition, two functions: its dynamic initializer 0x142a2c880 and its atexit
// destructor 0x142b9fd70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_H("fDiffMultLegendaryRarity_H", 1.0f);
}   // namespace f4m_142a2c880

// @f4 0x142a2c8e0
// `dynamic initializer for 'fDiffMultLegendaryRarity_N''   gameplayformulas.cpp:1193
namespace f4m_142a2c8f0 {
// src: PC_PDB_2019 0x142a2c8f0: fDiffMultLegendaryRarity_N. One definition, two functions: its dynamic initializer 0x142a2c8f0 and its atexit
// destructor 0x142b9fdb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_N("fDiffMultLegendaryRarity_N", 2.0f);
}   // namespace f4m_142a2c8f0

// @f4 0x142a2c950
// `dynamic initializer for 'fDiffMultLegendaryRarity_SV''   gameplayformulas.cpp:1196
namespace f4m_142a2c960 {
// src: PC_PDB_2019 0x142a2c960: fDiffMultLegendaryRarity_SV. One definition, two functions: its dynamic initializer 0x142a2c960 and its atexit
// destructor 0x142b9fdf0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_SV("fDiffMultLegendaryRarity_SV", 0.1f);
}   // namespace f4m_142a2c960

// @f4 0x142a2c9c0
// `dynamic initializer for 'fDiffMultLegendaryRarity_TSV''   gameplayformulas.cpp:1197
namespace f4m_142a2c9d0 {
// src: PC_PDB_2019 0x142a2c9d0: fDiffMultLegendaryRarity_TSV. One definition, two functions: its dynamic initializer 0x142a2c9d0 and its atexit
// destructor 0x142b9fe30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_TSV("fDiffMultLegendaryRarity_TSV", 0.1f);
}   // namespace f4m_142a2c9d0

// @f4 0x142a2ca30
// `dynamic initializer for 'fDiffMultLegendaryRarity_VE''   gameplayformulas.cpp:1191
namespace f4m_142a2ca40 {
// src: PC_PDB_2019 0x142a2ca40: fDiffMultLegendaryRarity_VE. One definition, two functions: its dynamic initializer 0x142a2ca40 and its atexit
// destructor 0x142b9fe70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VE("fDiffMultLegendaryRarity_VE", 10.0f);
}   // namespace f4m_142a2ca40

// @f4 0x142a2caa0
// `dynamic initializer for 'fDiffMultLegendaryRarity_VH''   gameplayformulas.cpp:1195
namespace f4m_142a2cab0 {
// src: PC_PDB_2019 0x142a2cab0: fDiffMultLegendaryRarity_VH. One definition, two functions: its dynamic initializer 0x142a2cab0 and its atexit
// destructor 0x142b9feb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VH("fDiffMultLegendaryRarity_VH", 0.5f);
}   // namespace f4m_142a2cab0

// @f4 0x142a2cb10
// `dynamic initializer for 'fDiffMultXP_E''   gameplayformulas.cpp:1110
namespace f4m_142a2cb20 {
// src: PC_PDB_2019 0x142a2cb20: fDiffMultXP_E. One definition, two functions: its dynamic initializer 0x142a2cb20 and its atexit
// destructor 0x142b9fef0.
SettingT<GameSettingCollection> fDiffMultXP_E("fDiffMultXPE", 0.75f);
}   // namespace f4m_142a2cb20

// @f4 0x142a2cb80
// `dynamic initializer for 'fDiffMultXP_H''   gameplayformulas.cpp:1112
namespace f4m_142a2cb90 {
// src: PC_PDB_2019 0x142a2cb90: fDiffMultXP_H. One definition, two functions: its dynamic initializer 0x142a2cb90 and its atexit
// destructor 0x142b9ff30.
SettingT<GameSettingCollection> fDiffMultXP_H("fDiffMultXPH", 1.5f);
}   // namespace f4m_142a2cb90

// @f4 0x142a2cbf0
// `dynamic initializer for 'fDiffMultXP_N''   gameplayformulas.cpp:1111
namespace f4m_142a2cc00 {
// src: PC_PDB_2019 0x142a2cc00: fDiffMultXP_N. One definition, two functions: its dynamic initializer 0x142a2cc00 and its atexit
// destructor 0x142b9ff70.
SettingT<GameSettingCollection> fDiffMultXP_N("fDiffMultXPN", 1.0f);
}   // namespace f4m_142a2cc00

// @f4 0x142a2cc60
// `dynamic initializer for 'fDiffMultXP_SV''   gameplayformulas.cpp:1114
namespace f4m_142a2cc70 {
// src: PC_PDB_2019 0x142a2cc70: fDiffMultXP_SV. One definition, two functions: its dynamic initializer 0x142a2cc70 and its atexit
// destructor 0x142b9ffb0.
SettingT<GameSettingCollection> fDiffMultXP_SV("fDiffMultXPSV", 2.0f);
}   // namespace f4m_142a2cc70

// @f4 0x142a2ccd0
// `dynamic initializer for 'fDiffMultXP_TSV''   gameplayformulas.cpp:1115
namespace f4m_142a2cce0 {
// src: PC_PDB_2019 0x142a2cce0: fDiffMultXP_TSV. One definition, two functions: its dynamic initializer 0x142a2cce0 and its atexit
// destructor 0x142b9fff0.
SettingT<GameSettingCollection> fDiffMultXP_TSV("fDiffMultXPTSV", 2.0f);
}   // namespace f4m_142a2cce0

// @f4 0x142a2cd40
// `dynamic initializer for 'fDiffMultXP_VE''   gameplayformulas.cpp:1109
namespace f4m_142a2cd50 {
// src: PC_PDB_2019 0x142a2cd50: fDiffMultXP_VE. One definition, two functions: its dynamic initializer 0x142a2cd50 and its atexit
// destructor 0x142ba0030.
SettingT<GameSettingCollection> fDiffMultXP_VE("fDiffMultXPVE", 0.5f);
}   // namespace f4m_142a2cd50

// @f4 0x142a2cdb0
// `dynamic initializer for 'fDiffMultXP_VH''   gameplayformulas.cpp:1113
namespace f4m_142a2cdc0 {
// src: PC_PDB_2019 0x142a2cdc0: fDiffMultXP_VH. One definition, two functions: its dynamic initializer 0x142a2cdc0 and its atexit
// destructor 0x142ba0070.
SettingT<GameSettingCollection> fDiffMultXP_VH("fDiffMultXPVH", 2.0f);
}   // namespace f4m_142a2cdc0

// @f4 0x142a2ce20
// `dynamic initializer for 'fDifficultyDefaultValue''   gameplayformulas.cpp:305
namespace f4m_142a2ce30 {
// src: PC_PDB_2019 0x142a2ce30: fDifficultyDefaultValue. One definition, two functions: its dynamic initializer 0x142a2ce30 and its atexit
// destructor 0x142ba00b0.
SettingT<GameSettingCollection> fDifficultyDefaultValue("fDifficultyDefaultValue", 0.0f);
}   // namespace f4m_142a2ce30

// @f4 0x142a2ce90
// `dynamic initializer for 'fDifficultyMaxValue''   gameplayformulas.cpp:304
namespace f4m_142a2cea0 {
// src: PC_PDB_2019 0x142a2cea0: fDifficultyMaxValue. One definition, two functions: its dynamic initializer 0x142a2cea0 and its atexit
// destructor 0x142ba00f0.
SettingT<GameSettingCollection> fDifficultyMaxValue("fDifficultyMaxValue", 2.0f);
}   // namespace f4m_142a2cea0

// @f4 0x142a2cf00
// `dynamic initializer for 'fDifficultyMinValue''   gameplayformulas.cpp:303
namespace f4m_142a2cf10 {
// src: PC_PDB_2019 0x142a2cf10: fDifficultyMinValue. One definition, two functions: its dynamic initializer 0x142a2cf10 and its atexit
// destructor 0x142ba0130.
SettingT<GameSettingCollection> fDifficultyMinValue("fDifficultyMinValue", -2.0f);
}   // namespace f4m_142a2cf10

// @f4 0x142a2cf70
// `dynamic initializer for 'fDisenchantSkillUse''   gameplayformulas.cpp:268
namespace f4m_142a2cf80 {
// src: PC_PDB_2019 0x142a2cf80: fDisenchantSkillUse. One definition, two functions: its dynamic initializer 0x142a2cf80 and its atexit
// destructor 0x142ba0170.
SettingT<GameSettingCollection> fDisenchantSkillUse("fDisenchantSkillUse", 6.0f);
}   // namespace f4m_142a2cf80

// @f4 0x142a2cfe0
// `dynamic initializer for 'fDistanceAutomaticallyActivateDoor''   gameplayformulas.cpp:511
namespace f4m_142a2cff0 {
// src: PC_PDB_2019 0x142a2cff0: fDistanceAutomaticallyActivateDoor. One definition, two functions: its dynamic initializer 0x142a2cff0 and its atexit
// destructor 0x142ba01b0.
SettingT<GameSettingCollection> fDistanceAutomaticallyActivateDoor("fDistanceAutomaticallyActivateDoor", 250.0f);
}   // namespace f4m_142a2cff0

// @f4 0x142a2d050
// `dynamic initializer for 'fDistanceFadeActorAutoLoadDoor''   gameplayformulas.cpp:512
namespace f4m_142a2d060 {
// src: PC_PDB_2019 0x142a2d060: fDistanceFadeActorAutoLoadDoor. One definition, two functions: its dynamic initializer 0x142a2d060 and its atexit
// destructor 0x142ba01f0.
SettingT<GameSettingCollection> fDistanceFadeActorAutoLoadDoor("fDistanceFadeActorAutoLoadDoor", 150.0f);
}   // namespace f4m_142a2d060

// @f4 0x142a2d0c0
// `dynamic initializer for 'fEnchantingCostExponent''   gameplayformulas.cpp:1583
namespace f4m_142a2d0d0 {
// src: PC_PDB_2019 0x142a2d0d0: fEnchantingCostExponent. One definition, two functions: its dynamic initializer 0x142a2d0d0 and its atexit
// destructor 0x142ba0230.
SettingT<GameSettingCollection> fEnchantingCostExponent("fEnchantingCostExponent", 1.1f);
}   // namespace f4m_142a2d0d0

// @f4 0x142a2d130
// `dynamic initializer for 'fEnchantingSkillCostBase''   gameplayformulas.cpp:1580
namespace f4m_142a2d140 {
// src: PC_PDB_2019 0x142a2d140: fEnchantingSkillCostBase. One definition, two functions: its dynamic initializer 0x142a2d140 and its atexit
// destructor 0x142ba0270.
SettingT<GameSettingCollection> fEnchantingSkillCostBase("fEnchantingSkillCostBase", 0.005f);
}   // namespace f4m_142a2d140

// @f4 0x142a2d1a0
// `dynamic initializer for 'fEnchantingSkillCostMult''   gameplayformulas.cpp:1581
namespace f4m_142a2d1b0 {
// src: PC_PDB_2019 0x142a2d1b0: fEnchantingSkillCostMult. One definition, two functions: its dynamic initializer 0x142a2d1b0 and its atexit
// destructor 0x142ba02b0.
SettingT<GameSettingCollection> fEnchantingSkillCostMult("fEnchantingSkillCostMult", 3.0f);
}   // namespace f4m_142a2d1b0

// @f4 0x142a2d210
// `dynamic initializer for 'fEnchantingSkillCostScale''   gameplayformulas.cpp:1582
namespace f4m_142a2d220 {
// src: PC_PDB_2019 0x142a2d220: fEnchantingSkillCostScale. One definition, two functions: its dynamic initializer 0x142a2d220 and its atexit
// destructor 0x142ba02f0.
SettingT<GameSettingCollection> fEnchantingSkillCostScale("fEnchantingSkillCostScale", 0.5f);
}   // namespace f4m_142a2d220

// @f4 0x142a2d280
// `dynamic initializer for 'fEnchantingSkillFactor''   gameplayformulas.cpp:1569
namespace f4m_142a2d290 {
// src: PC_PDB_2019 0x142a2d290: fEnchantingSkillFactor. One definition, two functions: its dynamic initializer 0x142a2d290 and its atexit
// destructor 0x142ba0330.
SettingT<GameSettingCollection> fEnchantingSkillFactor("fEnchantingSkillFactor", 3.0f);
}   // namespace f4m_142a2d290

// @f4 0x142a2d2f0
// `dynamic initializer for 'fEnchantmentEffectPointsMult''   gameplayformulas.cpp:267
namespace f4m_142a2d300 {
// src: PC_PDB_2019 0x142a2d300: fEnchantmentEffectPointsMult. One definition, two functions: its dynamic initializer 0x142a2d300 and its atexit
// destructor 0x142ba0370.
SettingT<GameSettingCollection> fEnchantmentEffectPointsMult("fEnchantmentEffectPointsMult", 0.4f);
}   // namespace f4m_142a2d300

// @f4 0x142a2d360
// `dynamic initializer for 'fEnchantmentPointsMult''   gameplayformulas.cpp:266
namespace f4m_142a2d370 {
// src: PC_PDB_2019 0x142a2d370: fEnchantmentPointsMult. One definition, two functions: its dynamic initializer 0x142a2d370 and its atexit
// destructor 0x142ba03b0.
SettingT<GameSettingCollection> fEnchantmentPointsMult("fEnchantmentPointsMult", 0.4f);
}   // namespace f4m_142a2d370

// @f4 0x142a2d3d0
// `dynamic initializer for 'fEssentialCompanionDeathTime''   gameplayformulas.cpp:382
namespace f4m_142a2d3e0 {
// src: PC_PDB_2019 0x142a2d3e0: fEssentialCompanionDeathTime. One definition, two functions: its dynamic initializer 0x142a2d3e0 and its atexit
// destructor 0x142ba03f0.
SettingT<GameSettingCollection> fEssentialCompanionDeathTime("fEssentialCompanionDeathTime", 10.0f);
}   // namespace f4m_142a2d3e0

// @f4 0x142a2d440
// `dynamic initializer for 'fEssentialDeathTime''   gameplayformulas.cpp:381
namespace f4m_142a2d450 {
// src: PC_PDB_2019 0x142a2d450: fEssentialDeathTime. One definition, two functions: its dynamic initializer 0x142a2d450 and its atexit
// destructor 0x142ba0430.
SettingT<GameSettingCollection> fEssentialDeathTime("fEssentialDeathTime", 30.0f);
}   // namespace f4m_142a2d450

// @f4 0x142a2d4b0
// `dynamic initializer for 'fEssentialHealthPercentReGain''   gameplayformulas.cpp:383
namespace f4m_142a2d4c0 {
// src: PC_PDB_2019 0x142a2d4c0: fEssentialHealthPercentReGain. One definition, two functions: its dynamic initializer 0x142a2d4c0 and its atexit
// destructor 0x142ba0470.
SettingT<GameSettingCollection> fEssentialHealthPercentReGain("fEssentialHealthPercentReGain", 0.3f);
}   // namespace f4m_142a2d4c0

// @f4 0x142a2d520
// `dynamic initializer for 'fEssentialStimpakTime''   gameplayformulas.cpp:380
namespace f4m_142a2d530 {
// src: PC_PDB_2019 0x142a2d530: fEssentialStimpakTime. One definition, two functions: its dynamic initializer 0x142a2d530 and its atexit
// destructor 0x142ba04b0.
SettingT<GameSettingCollection> fEssentialStimpakTime("fEssentialStimpakTime", 2.0f);
}   // namespace f4m_142a2d530

// @f4 0x142a2d590
// `dynamic initializer for 'fExplosionDecalMinObjectSize''   gameplayformulas.cpp:422
namespace f4m_142a2d5a0 {
// src: PC_PDB_2019 0x142a2d5a0: fExplosionDecalMinObjectSize. One definition, two functions: its dynamic initializer 0x142a2d5a0 and its atexit
// destructor 0x142ba04f0.
SettingT<GameSettingCollection> fExplosionDecalMinObjectSize("fExplosionDecalMinObjectSize", 64.0f);
}   // namespace f4m_142a2d5a0

// @f4 0x142a2d600
// `dynamic initializer for 'fExplosionForceClutterUpBias''   gameplayformulas.cpp:412
namespace f4m_142a2d610 {
// src: PC_PDB_2019 0x142a2d610: fExplosionForceClutterUpBias. One definition, two functions: its dynamic initializer 0x142a2d610 and its atexit
// destructor 0x142ba0530.
SettingT<GameSettingCollection> fExplosionForceClutterUpBias("fExplosionForceClutterUpBias", 0.5f);
}   // namespace f4m_142a2d610

// @f4 0x142a2d670
// `dynamic initializer for 'fExplosionForceKnockdownMinimum''   gameplayformulas.cpp:411
namespace f4m_142a2d680 {
// src: PC_PDB_2019 0x142a2d680: fExplosionForceKnockdownMinimum. One definition, two functions: its dynamic initializer 0x142a2d680 and its atexit
// destructor 0x142ba0570.
SettingT<GameSettingCollection> fExplosionForceKnockdownMinimum("fExplosionForceKnockdownMinimum", 0.15f);
}   // namespace f4m_142a2d680

// @f4 0x142a2d6e0
// `dynamic initializer for 'fExplosionForceMultAngular''   gameplayformulas.cpp:414
namespace f4m_142a2d6f0 {
// src: PC_PDB_2019 0x142a2d6f0: fExplosionForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2d6f0 and its atexit
// destructor 0x142ba05b0.
SettingT<GameSettingCollection> fExplosionForceMultAngular("fExplosionForceMultAngular", 1.0f);
}   // namespace f4m_142a2d6f0

// @f4 0x142a2d750
// `dynamic initializer for 'fExplosionForceMultLinear''   gameplayformulas.cpp:413
namespace f4m_142a2d760 {
// src: PC_PDB_2019 0x142a2d760: fExplosionForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2d760 and its atexit
// destructor 0x142ba05f0.
SettingT<GameSettingCollection> fExplosionForceMultLinear("fExplosionForceMultLinear", 1.0f);
}   // namespace f4m_142a2d760

// @f4 0x142a2d7c0
// `dynamic initializer for 'fExplosionImageSpaceSwapPower''   gameplayformulas.cpp:416
namespace f4m_142a2d7d0 {
// src: PC_PDB_2019 0x142a2d7d0: fExplosionImageSpaceSwapPower. One definition, two functions: its dynamic initializer 0x142a2d7d0 and its atexit
// destructor 0x142ba0630.
SettingT<GameSettingCollection> fExplosionImageSpaceSwapPower("fExplosionImageSpaceSwapPower", 0.6f);
}   // namespace f4m_142a2d7d0

// @f4 0x142a2d830
// `dynamic initializer for 'fExplosionKnockStateExplodeDownTime''   gameplayformulas.cpp:410
namespace f4m_142a2d840 {
// src: PC_PDB_2019 0x142a2d840: fExplosionKnockStateExplodeDownTime. One definition, two functions: its dynamic initializer 0x142a2d840 and its atexit
// destructor 0x142ba0670.
SettingT<GameSettingCollection> fExplosionKnockStateExplodeDownTime("fExplosionKnockStateExplodeDownTime", 15.0f);
}   // namespace f4m_142a2d840

// @f4 0x142a2d8a0
// `dynamic initializer for 'fExplosionLOSBuffer''   gameplayformulas.cpp:415
namespace f4m_142a2d8b0 {
// src: PC_PDB_2019 0x142a2d8b0: fExplosionLOSBuffer. One definition, two functions: its dynamic initializer 0x142a2d8b0 and its atexit
// destructor 0x142ba06b0.
SettingT<GameSettingCollection> fExplosionLOSBuffer("fExplosionLOSBuffer", 3.0f);
}   // namespace f4m_142a2d8b0

// @f4 0x142a2d910
// `dynamic initializer for 'fExplosionLOSBufferDistance''   gameplayformulas.cpp:420
namespace f4m_142a2d920 {
// src: PC_PDB_2019 0x142a2d920: fExplosionLOSBufferDistance. One definition, two functions: its dynamic initializer 0x142a2d920 and its atexit
// destructor 0x142ba06f0.
SettingT<GameSettingCollection> fExplosionLOSBufferDistance("fExplosionLOSBufferDistance", 24.0f);
}   // namespace f4m_142a2d920

// @f4 0x142a2d980
// `dynamic initializer for 'fExplosionMaxImpulse''   gameplayformulas.cpp:419
namespace f4m_142a2d990 {
// src: PC_PDB_2019 0x142a2d990: fExplosionMaxImpulse. One definition, two functions: its dynamic initializer 0x142a2d990 and its atexit
// destructor 0x142ba0730.
SettingT<GameSettingCollection> fExplosionMaxImpulse("fExplosionMaxImpulse", 8000.0f);
}   // namespace f4m_142a2d990

// @f4 0x142a2d9f0
// `dynamic initializer for 'fExplosionSourceRefMult''   gameplayformulas.cpp:424
namespace f4m_142a2da00 {
// src: PC_PDB_2019 0x142a2da00: fExplosionSourceRefMult. One definition, two functions: its dynamic initializer 0x142a2da00 and its atexit
// destructor 0x142ba0770.
SettingT<GameSettingCollection> fExplosionSourceRefMult("fExplosionSourceRefMult", 1.0f);
}   // namespace f4m_142a2da00

// @f4 0x142a2da60
// `dynamic initializer for 'fExplosionSplashRadius''   gameplayformulas.cpp:418
namespace f4m_142a2da70 {
// src: PC_PDB_2019 0x142a2da70: fExplosionSplashRadius. One definition, two functions: its dynamic initializer 0x142a2da70 and its atexit
// destructor 0x142ba07b0.
SettingT<GameSettingCollection> fExplosionSplashRadius("fExplosionSplashRadius", 1.0f);
}   // namespace f4m_142a2da70

// @f4 0x142a2dad0
// `dynamic initializer for 'fExplosionWaterRadiusRatio''   gameplayformulas.cpp:421
namespace f4m_142a2dae0 {
// src: PC_PDB_2019 0x142a2dae0: fExplosionWaterRadiusRatio. One definition, two functions: its dynamic initializer 0x142a2dae0 and its atexit
// destructor 0x142ba07f0.
SettingT<GameSettingCollection> fExplosionWaterRadiusRatio("fExplosionWaterRadiusRatio", 0.75f);
}   // namespace f4m_142a2dae0

// @f4 0x142a2db40
// `dynamic initializer for 'fFallLegDamageMult''   gameplayformulas.cpp:86
namespace f4m_142a2db50 {
// src: PC_PDB_2019 0x142a2db50: fFallLegDamageMult. One definition, two functions: its dynamic initializer 0x142a2db50 and its atexit
// destructor 0x142ba0830.
SettingT<GameSettingCollection> fFallLegDamageMult("fFallLegDamageMult", 0.5f);
}   // namespace f4m_142a2db50

// @f4 0x142a2dbb0
// `dynamic initializer for 'fFastTravelSpeedMult''   gameplayformulas.cpp:509
namespace f4m_142a2dbc0 {
// src: PC_PDB_2019 0x142a2dbc0: fFastTravelSpeedMult. One definition, two functions: its dynamic initializer 0x142a2dbc0 and its atexit
// destructor 0x142ba0870.
SettingT<GameSettingCollection> fFastTravelSpeedMult("fFastTravelSpeedMult", 1.0f);
}   // namespace f4m_142a2dbc0

// @f4 0x142a2dc20
// `dynamic initializer for 'fFeetUnderwaterThreshold''   gameplayformulas.cpp:51
namespace f4m_142a2dc30 {
// src: PC_PDB_2019 0x142a2dc30: fFeetUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a2dc30 and its atexit
// destructor 0x142ba08b0.
SettingT<GameSettingCollection> fFeetUnderwaterThreshold("fFeetUnderwaterThreshold", 0.3f);
}   // namespace f4m_142a2dc30

// @f4 0x142a2dc90
// `dynamic initializer for 'fGameOutofDialogueCameraMenuTimer''   gameplayformulas.cpp:455
namespace f4m_142a2dca0 {
// src: PC_PDB_2019 0x142a2dca0: fGameOutofDialogueCameraMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dca0 and its atexit
// destructor 0x142ba08f0.
SettingT<GameSettingCollection> fGameOutofDialogueCameraMenuTimer("fGameOutofDialogueCameraMenuTimer", 0.1f);
}   // namespace f4m_142a2dca0

// @f4 0x142a2dd00
// `dynamic initializer for 'fGameOutofDialogueMenuTimer''   gameplayformulas.cpp:454
namespace f4m_142a2dd10 {
// src: PC_PDB_2019 0x142a2dd10: fGameOutofDialogueMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dd10 and its atexit
// destructor 0x142ba0930.
SettingT<GameSettingCollection> fGameOutofDialogueMenuTimer("fGameOutofDialogueMenuTimer", 25.0f);
}   // namespace f4m_142a2dd10

// @f4 0x142a2dd70
// `dynamic initializer for 'fGameplayImpulseMinMass''   gameplayformulas.cpp:442
namespace f4m_142a2dd80 {
// src: PC_PDB_2019 0x142a2dd80: fGameplayImpulseMinMass. One definition, two functions: its dynamic initializer 0x142a2dd80 and its atexit
// destructor 0x142ba0970.
SettingT<GameSettingCollection> fGameplayImpulseMinMass("fGameplayImpulseMinMass", 5.0f);
}   // namespace f4m_142a2dd80

// @f4 0x142a2dde0
// `dynamic initializer for 'fGameplayImpulseMultBiped''   gameplayformulas.cpp:439
namespace f4m_142a2ddf0 {
// src: PC_PDB_2019 0x142a2ddf0: fGameplayImpulseMultBiped. One definition, two functions: its dynamic initializer 0x142a2ddf0 and its atexit
// destructor 0x142ba09b0.
SettingT<GameSettingCollection> fGameplayImpulseMultBiped("fGameplayImpulseMultBiped", 0.2f);
}   // namespace f4m_142a2ddf0

// @f4 0x142a2de50
// `dynamic initializer for 'fGameplayImpulseMultClutter''   gameplayformulas.cpp:441
namespace f4m_142a2de60 {
// src: PC_PDB_2019 0x142a2de60: fGameplayImpulseMultClutter. One definition, two functions: its dynamic initializer 0x142a2de60 and its atexit
// destructor 0x142ba09f0.
SettingT<GameSettingCollection> fGameplayImpulseMultClutter("fGameplayImpulseMultClutter", 1.0f);
}   // namespace f4m_142a2de60

// @f4 0x142a2dec0
// `dynamic initializer for 'fGameplayImpulseMultDebrisLarge''   gameplayformulas.cpp:443
namespace f4m_142a2ded0 {
// src: PC_PDB_2019 0x142a2ded0: fGameplayImpulseMultDebrisLarge. One definition, two functions: its dynamic initializer 0x142a2ded0 and its atexit
// destructor 0x142ba0a30.
SettingT<GameSettingCollection> fGameplayImpulseMultDebrisLarge("fGameplayImpulseMultDebrisLarge", 1.0f);
}   // namespace f4m_142a2ded0

// @f4 0x142a2df30
// `dynamic initializer for 'fGameplayImpulseMultProp''   gameplayformulas.cpp:440
namespace f4m_142a2df40 {
// src: PC_PDB_2019 0x142a2df40: fGameplayImpulseMultProp. One definition, two functions: its dynamic initializer 0x142a2df40 and its atexit
// destructor 0x142ba0a70.
SettingT<GameSettingCollection> fGameplayImpulseMultProp("fGameplayImpulseMultProp", 0.1f);
}   // namespace f4m_142a2df40

// @f4 0x142a2dfa0
// `dynamic initializer for 'fGameplayImpulseMultTrap''   gameplayformulas.cpp:438
namespace f4m_142a2dfb0 {
// src: PC_PDB_2019 0x142a2dfb0: fGameplayImpulseMultTrap. One definition, two functions: its dynamic initializer 0x142a2dfb0 and its atexit
// destructor 0x142ba0ab0.
SettingT<GameSettingCollection> fGameplayImpulseMultTrap("fGameplayImpulseMultTrap", 0.15f);
}   // namespace f4m_142a2dfb0

// @f4 0x142a2e010
// `dynamic initializer for 'fGameplayImpulseScale''   gameplayformulas.cpp:437
namespace f4m_142a2e020 {
// src: PC_PDB_2019 0x142a2e020: fGameplayImpulseScale. One definition, two functions: its dynamic initializer 0x142a2e020 and its atexit
// destructor 0x142ba0af0.
SettingT<GameSettingCollection> fGameplayImpulseScale("fGameplayImpulseScale", 150.0f);
}   // namespace f4m_142a2e020

// @f4 0x142a2e080
// `dynamic initializer for 'fGameplaySpeakingEmotionMaxChangeValue''   gameplayformulas.cpp:451
namespace f4m_142a2e090 {
// src: PC_PDB_2019 0x142a2e090: fGameplaySpeakingEmotionMaxChangeValue. One definition, two functions: its dynamic initializer 0x142a2e090 and its atexit
// destructor 0x142ba0b30.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMaxChangeValue("fGameplaySpeakingEmotionMaxChangeValue", 1.5f);
}   // namespace f4m_142a2e090

// @f4 0x142a2e0f0
// `dynamic initializer for 'fGameplaySpeakingEmotionMinChangeValue''   gameplayformulas.cpp:452
namespace f4m_142a2e100 {
// src: PC_PDB_2019 0x142a2e100: fGameplaySpeakingEmotionMinChangeValue. One definition, two functions: its dynamic initializer 0x142a2e100 and its atexit
// destructor 0x142ba0b70.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMinChangeValue("fGameplaySpeakingEmotionMinChangeValue", 0.0f);
}   // namespace f4m_142a2e100

// @f4 0x142a2e160
// `dynamic initializer for 'fGameplayVoiceFilePadding''   gameplayformulas.cpp:457
namespace f4m_142a2e170 {
// src: PC_PDB_2019 0x142a2e170: fGameplayVoiceFilePadding. One definition, two functions: its dynamic initializer 0x142a2e170 and its atexit
// destructor 0x142ba0bb0.
SettingT<GameSettingCollection> fGameplayVoiceFilePadding("fGameplayVoiceFilePadding", 0.0f);
}   // namespace f4m_142a2e170

// @f4 0x142a2e1d0
// `dynamic initializer for 'fGameplayiSpeakingEmotionMaxDeltaChange''   gameplayformulas.cpp:449
namespace f4m_142a2e1e0 {
// src: PC_PDB_2019 0x142a2e1e0: fGameplayiSpeakingEmotionMaxDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e1e0 and its atexit
// destructor 0x142ba0bf0.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMaxDeltaChange("fGameplayiSpeakingEmotionMaxDeltaChange", 30.0f);
}   // namespace f4m_142a2e1e0

// @f4 0x142a2e240
// `dynamic initializer for 'fGameplayiSpeakingEmotionMinDeltaChange''   gameplayformulas.cpp:448
namespace f4m_142a2e250 {
// src: PC_PDB_2019 0x142a2e250: fGameplayiSpeakingEmotionMinDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e250 and its atexit
// destructor 0x142ba0c30.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMinDeltaChange("fGameplayiSpeakingEmotionMinDeltaChange", 30.0f);
}   // namespace f4m_142a2e250

// @f4 0x142a2e2b0
// `dynamic initializer for 'fGrabMaxWeightRunning''   gameplayformulas.cpp:296
namespace f4m_142a2e2c0 {
// src: PC_PDB_2019 0x142a2e2c0: fGrabMaxWeightRunning. One definition, two functions: its dynamic initializer 0x142a2e2c0 and its atexit
// destructor 0x142ba0c70.
SettingT<GameSettingCollection> fGrabMaxWeightRunning("fGrabMaxWeightRunning", 50.0f);
}   // namespace f4m_142a2e2c0

// @f4 0x142a2e320
// `dynamic initializer for 'fGrabMaxWeightWalking''   gameplayformulas.cpp:295
namespace f4m_142a2e330 {
// src: PC_PDB_2019 0x142a2e330: fGrabMaxWeightWalking. One definition, two functions: its dynamic initializer 0x142a2e330 and its atexit
// destructor 0x142ba0cb0.
SettingT<GameSettingCollection> fGrabMaxWeightWalking("fGrabMaxWeightWalking", 100.0f);
}   // namespace f4m_142a2e330

// @f4 0x142a2e390
// `dynamic initializer for 'fHackingExperienceBase''   gameplayformulas.cpp:1071
namespace f4m_142a2e3a0 {
// src: PC_PDB_2019 0x142a2e3a0: fHackingExperienceBase. One definition, two functions: its dynamic initializer 0x142a2e3a0 and its atexit
// destructor 0x142ba0cf0.
SettingT<GameSettingCollection> fHackingExperienceBase("fHackingExperienceBase", 10.0f);
}   // namespace f4m_142a2e3a0

// @f4 0x142a2e400
// `dynamic initializer for 'fHazardDropMaxDistance''   gameplayformulas.cpp:435
namespace f4m_142a2e410 {
// src: PC_PDB_2019 0x142a2e410: fHazardDropMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e410 and its atexit
// destructor 0x142ba0d30.
SettingT<GameSettingCollection> fHazardDropMaxDistance("fHazardDropMaxDistance", 1024.0f);
}   // namespace f4m_142a2e410

// @f4 0x142a2e470
// `dynamic initializer for 'fHorseMountOffsetX''   gameplayformulas.cpp:83
namespace f4m_142a2e480 {
// src: PC_PDB_2019 0x142a2e480: fHorseMountOffsetX. One definition, two functions: its dynamic initializer 0x142a2e480 and its atexit
// destructor 0x142ba0d70.
SettingT<GameSettingCollection> fHorseMountOffsetX("fHorseMountOffsetX", -63.479f);
}   // namespace f4m_142a2e480

// @f4 0x142a2e4e0
// `dynamic initializer for 'fHorseMountOffsetY''   gameplayformulas.cpp:84
namespace f4m_142a2e4f0 {
// src: PC_PDB_2019 0x142a2e4f0: fHorseMountOffsetY. One definition, two functions: its dynamic initializer 0x142a2e4f0 and its atexit
// destructor 0x142ba0db0.
SettingT<GameSettingCollection> fHorseMountOffsetY("fHorseMountOffsetY", 0.0f);
}   // namespace f4m_142a2e4f0

// @f4 0x142a2e550
// `dynamic initializer for 'fHostileActorExteriorDistance''   gameplayformulas.cpp:299
namespace f4m_142a2e560 {
// src: PC_PDB_2019 0x142a2e560: fHostileActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e560 and its atexit
// destructor 0x142ba0df0.
SettingT<GameSettingCollection> fHostileActorExteriorDistance("fHostileActorExteriorDistance", 3000.0f);
}   // namespace f4m_142a2e560

// @f4 0x142a2e5c0
// `dynamic initializer for 'fHostileActorInteriorDistance''   gameplayformulas.cpp:298
namespace f4m_142a2e5d0 {
// src: PC_PDB_2019 0x142a2e5d0: fHostileActorInteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e5d0 and its atexit
// destructor 0x142ba0e30.
SettingT<GameSettingCollection> fHostileActorInteriorDistance("fHostileActorInteriorDistance", 2000.0f);
}   // namespace f4m_142a2e5d0

// @f4 0x142a2e630
// `dynamic initializer for 'fHostileFlyingActorExteriorDistance''   gameplayformulas.cpp:300
namespace f4m_142a2e640 {
// src: PC_PDB_2019 0x142a2e640: fHostileFlyingActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e640 and its atexit
// destructor 0x142ba0e70.
SettingT<GameSettingCollection> fHostileFlyingActorExteriorDistance("fHostileFlyingActorExteriorDistance", 15000.0f);
}   // namespace f4m_142a2e640

// @f4 0x142a2e6a0
// `dynamic initializer for 'fImpactShaderMaxDistance''   gameplayformulas.cpp:1037
namespace f4m_142a2e6b0 {
// src: PC_PDB_2019 0x142a2e6b0: fImpactShaderMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e6b0 and its atexit
// destructor 0x142ba0eb0.
SettingT<GameSettingCollection> fImpactShaderMaxDistance("fImpactShaderMaxDistance", 5000.0f);
}   // namespace f4m_142a2e6b0

// @f4 0x142a2e710
// `dynamic initializer for 'fImpactShaderMaxMagnitude''   gameplayformulas.cpp:1039
namespace f4m_142a2e720 {
// src: PC_PDB_2019 0x142a2e720: fImpactShaderMaxMagnitude. One definition, two functions: its dynamic initializer 0x142a2e720 and its atexit
// destructor 0x142ba0ef0.
SettingT<GameSettingCollection> fImpactShaderMaxMagnitude("fImpactShaderMaxMagnitude", 5.0f);
}   // namespace f4m_142a2e720

// @f4 0x142a2e780
// `dynamic initializer for 'fImpactShaderMinMagnitude''   gameplayformulas.cpp:1038
namespace f4m_142a2e790 {
// src: PC_PDB_2019 0x142a2e790: fImpactShaderMinMagnitude. One definition, two functions: its dynamic initializer 0x142a2e790 and its atexit
// destructor 0x142ba0f30.
SettingT<GameSettingCollection> fImpactShaderMinMagnitude("fImpactShaderMinMagnitude", 0.1f);
}   // namespace f4m_142a2e790

// @f4 0x142a2e7f0
// `dynamic initializer for 'fItemRepairCostMult''   gameplayformulas.cpp:237
namespace f4m_142a2e800 {
// src: PC_PDB_2019 0x142a2e800: fItemRepairCostMult. One definition, two functions: its dynamic initializer 0x142a2e800 and its atexit
// destructor 0x142ba0f70.
SettingT<GameSettingCollection> fItemRepairCostMult("fItemRepairCostMult", 1.0f);
}   // namespace f4m_142a2e800

// @f4 0x142a2e860
// `dynamic initializer for 'fJumpDoubleMult''   gameplayformulas.cpp:67
namespace f4m_142a2e870 {
// src: PC_PDB_2019 0x142a2e870: fJumpDoubleMult. One definition, two functions: its dynamic initializer 0x142a2e870 and its atexit
// destructor 0x142ba0fb0.
SettingT<GameSettingCollection> fJumpDoubleMult("fJumpDoubleMult", 0.5f);
}   // namespace f4m_142a2e870

// @f4 0x142a2e8d0
// `dynamic initializer for 'fJumpFallHeightExponent''   gameplayformulas.cpp:56
namespace f4m_142a2e8e0 {
// src: PC_PDB_2019 0x142a2e8e0: fJumpFallHeightExponent. One definition, two functions: its dynamic initializer 0x142a2e8e0 and its atexit
// destructor 0x142ba0ff0.
SettingT<GameSettingCollection> fJumpFallHeightExponent("fJumpFallHeightExponent", 1.65f);
}   // namespace f4m_142a2e8e0

// @f4 0x142a2e940
// `dynamic initializer for 'fJumpFallHeightExponentNPC''   gameplayformulas.cpp:59
namespace f4m_142a2e950 {
// src: PC_PDB_2019 0x142a2e950: fJumpFallHeightExponentNPC. One definition, two functions: its dynamic initializer 0x142a2e950 and its atexit
// destructor 0x142ba1030.
SettingT<GameSettingCollection> fJumpFallHeightExponentNPC("fJumpFallHeightExponentNPC", 1.65f);
}   // namespace f4m_142a2e950

// @f4 0x142a2e9b0
// `dynamic initializer for 'fJumpFallHeightMin''   gameplayformulas.cpp:55
namespace f4m_142a2e9c0 {
// src: PC_PDB_2019 0x142a2e9c0: fJumpFallHeightMin. One definition, two functions: its dynamic initializer 0x142a2e9c0 and its atexit
// destructor 0x142ba1070.
SettingT<GameSettingCollection> fJumpFallHeightMin("fJumpFallHeightMin", 600.0f);
}   // namespace f4m_142a2e9c0

// @f4 0x142a2ea20
// `dynamic initializer for 'fJumpFallHeightMinNPC''   gameplayformulas.cpp:58
namespace f4m_142a2ea30 {
// src: PC_PDB_2019 0x142a2ea30: fJumpFallHeightMinNPC. One definition, two functions: its dynamic initializer 0x142a2ea30 and its atexit
// destructor 0x142ba10b0.
SettingT<GameSettingCollection> fJumpFallHeightMinNPC("fJumpFallHeightMinNPC", 300.0f);
}   // namespace f4m_142a2ea30

// @f4 0x142a2ea90
// `dynamic initializer for 'fJumpFallHeightMult''   gameplayformulas.cpp:57
namespace f4m_142a2eaa0 {
// src: PC_PDB_2019 0x142a2eaa0: fJumpFallHeightMult. One definition, two functions: its dynamic initializer 0x142a2eaa0 and its atexit
// destructor 0x142ba10f0.
SettingT<GameSettingCollection> fJumpFallHeightMult("fJumpFallHeightMult", 0.1f);
}   // namespace f4m_142a2eaa0

// @f4 0x142a2eb00
// `dynamic initializer for 'fJumpFallHeightMultNPC''   gameplayformulas.cpp:60
namespace f4m_142a2eb10 {
// src: PC_PDB_2019 0x142a2eb10: fJumpFallHeightMultNPC. One definition, two functions: its dynamic initializer 0x142a2eb10 and its atexit
// destructor 0x142ba1130.
SettingT<GameSettingCollection> fJumpFallHeightMultNPC("fJumpFallHeightMultNPC", 0.1f);
}   // namespace f4m_142a2eb10

// @f4 0x142a2eb70
// `dynamic initializer for 'fJumpFallRiderMult''   gameplayformulas.cpp:64
namespace f4m_142a2eb80 {
// src: PC_PDB_2019 0x142a2eb80: fJumpFallRiderMult. One definition, two functions: its dynamic initializer 0x142a2eb80 and its atexit
// destructor 0x142ba1170.
SettingT<GameSettingCollection> fJumpFallRiderMult("fJumpFallRiderMult", 0.0f);
}   // namespace f4m_142a2eb80

// @f4 0x142a2ebe0
// `dynamic initializer for 'fJumpFallSkillBase''   gameplayformulas.cpp:62
namespace f4m_142a2ebf0 {
// src: PC_PDB_2019 0x142a2ebf0: fJumpFallSkillBase. One definition, two functions: its dynamic initializer 0x142a2ebf0 and its atexit
// destructor 0x142ba11b0.
SettingT<GameSettingCollection> fJumpFallSkillBase("fJumpFallSkillBase", 1.25f);
}   // namespace f4m_142a2ebf0

// @f4 0x142a2ec50
// `dynamic initializer for 'fJumpFallSkillMult''   gameplayformulas.cpp:63
namespace f4m_142a2ec60 {
// src: PC_PDB_2019 0x142a2ec60: fJumpFallSkillMult. One definition, two functions: its dynamic initializer 0x142a2ec60 and its atexit
// destructor 0x142ba11f0.
SettingT<GameSettingCollection> fJumpFallSkillMult("fJumpFallSkillMult", -0.01f);
}   // namespace f4m_142a2ec60

// @f4 0x142a2ecc0
// `dynamic initializer for 'fJumpFallVelocityMin''   gameplayformulas.cpp:61
namespace f4m_142a2ecd0 {
// src: PC_PDB_2019 0x142a2ecd0: fJumpFallVelocityMin. One definition, two functions: its dynamic initializer 0x142a2ecd0 and its atexit
// destructor 0x142ba1230.
SettingT<GameSettingCollection> fJumpFallVelocityMin("fJumpFallVelocityMin", 600.0f);
}   // namespace f4m_142a2ecd0

// @f4 0x142a2ed30
// `dynamic initializer for 'fJumpHeightMin''   gameplayformulas.cpp:65
namespace f4m_142a2ed40 {
// src: PC_PDB_2019 0x142a2ed40: fJumpHeightMin. One definition, two functions: its dynamic initializer 0x142a2ed40 and its atexit
// destructor 0x142ba1270.
SettingT<GameSettingCollection> fJumpHeightMin("fJumpHeightMin", 64.0f);
}   // namespace f4m_142a2ed40

// @f4 0x142a2eda0
// `dynamic initializer for 'fJumpMoveBase''   gameplayformulas.cpp:68
namespace f4m_142a2edb0 {
// src: PC_PDB_2019 0x142a2edb0: fJumpMoveBase. One definition, two functions: its dynamic initializer 0x142a2edb0 and its atexit
// destructor 0x142ba12b0.
SettingT<GameSettingCollection> fJumpMoveBase("fJumpMoveBase", 0.0f);
}   // namespace f4m_142a2edb0

// @f4 0x142a2ee10
// `dynamic initializer for 'fJumpMoveMult''   gameplayformulas.cpp:69
namespace f4m_142a2ee20 {
// src: PC_PDB_2019 0x142a2ee20: fJumpMoveMult. One definition, two functions: its dynamic initializer 0x142a2ee20 and its atexit
// destructor 0x142ba12f0.
SettingT<GameSettingCollection> fJumpMoveMult("fJumpMoveMult", 0.3f);
}   // namespace f4m_142a2ee20

// @f4 0x142a2ee80
// `dynamic initializer for 'fJumpSwimmingMult''   gameplayformulas.cpp:66
namespace f4m_142a2ee90 {
// src: PC_PDB_2019 0x142a2ee90: fJumpSwimmingMult. One definition, two functions: its dynamic initializer 0x142a2ee90 and its atexit
// destructor 0x142ba1330.
SettingT<GameSettingCollection> fJumpSwimmingMult("fJumpSwimmingMult", 2.0f);
}   // namespace f4m_142a2ee90

// @f4 0x142a2eef0
// `dynamic initializer for 'fLethalFatigue''   gameplayformulas.cpp:533
namespace f4m_142a2ef00 {
// src: PC_PDB_2019 0x142a2ef00: fLethalFatigue. One definition, two functions: its dynamic initializer 0x142a2ef00 and its atexit
// destructor 0x142ba1370.
SettingT<GameSettingCollection> fLethalFatigue("fLethalFatigue", 1000.0f);
}   // namespace f4m_142a2ef00

// @f4 0x142a2ef60
// `dynamic initializer for 'fLethalRads''   gameplayformulas.cpp:532
namespace f4m_142a2ef70 {
// src: PC_PDB_2019 0x142a2ef70: fLethalRads. One definition, two functions: its dynamic initializer 0x142a2ef70 and its atexit
// destructor 0x142ba13b0.
SettingT<GameSettingCollection> fLethalRads("fLethalRads", 1000.0f);
}   // namespace f4m_142a2ef70

// @f4 0x142a2efd0
// `dynamic initializer for 'fLockMaxChance''   gameplayformulas.cpp:1298
namespace f4m_142a2efe0 {
// src: PC_PDB_2019 0x142a2efe0: fLockMaxChance. One definition, two functions: its dynamic initializer 0x142a2efe0 and its atexit
// destructor 0x142ba13f0.
SettingT<GameSettingCollection> fLockMaxChance("fLockMaxChance", 1.0f);
}   // namespace f4m_142a2efe0

// @f4 0x142a2f040
// `dynamic initializer for 'fLockMinChance''   gameplayformulas.cpp:1299
namespace f4m_142a2f050 {
// src: PC_PDB_2019 0x142a2f050: fLockMinChance. One definition, two functions: its dynamic initializer 0x142a2f050 and its atexit
// destructor 0x142ba1430.
SettingT<GameSettingCollection> fLockMinChance("fLockMinChance", 0.0f);
}   // namespace f4m_142a2f050

// @f4 0x142a2f0b0
// `dynamic initializer for 'fLockSkillBase''   gameplayformulas.cpp:1296
namespace f4m_142a2f0c0 {
// src: PC_PDB_2019 0x142a2f0c0: fLockSkillBase. One definition, two functions: its dynamic initializer 0x142a2f0c0 and its atexit
// destructor 0x142ba1470.
SettingT<GameSettingCollection> fLockSkillBase("fLockSkillBase", 0.0f);
}   // namespace f4m_142a2f0c0

// @f4 0x142a2f120
// `dynamic initializer for 'fLockSkillMult''   gameplayformulas.cpp:1297
namespace f4m_142a2f130 {
// src: PC_PDB_2019 0x142a2f130: fLockSkillMult. One definition, two functions: its dynamic initializer 0x142a2f130 and its atexit
// destructor 0x142ba14b0.
SettingT<GameSettingCollection> fLockSkillMult("fLockSkillMult", 12.0f);
}   // namespace f4m_142a2f130

// @f4 0x142a2f190
// `dynamic initializer for 'fLockpickBreakAdept''   gameplayformulas.cpp:1499
namespace f4m_142a2f1a0 {
// src: PC_PDB_2019 0x142a2f1a0: fLockpickBreakAdept. One definition, two functions: its dynamic initializer 0x142a2f1a0 and its atexit
// destructor 0x142ba14f0.
SettingT<GameSettingCollection> fLockpickBreakAdept("fLockpickBreakAdept", 0.75f);
}   // namespace f4m_142a2f1a0

// @f4 0x142a2f200
// `dynamic initializer for 'fLockpickBreakApprentice''   gameplayformulas.cpp:1498
namespace f4m_142a2f210 {
// src: PC_PDB_2019 0x142a2f210: fLockpickBreakApprentice. One definition, two functions: its dynamic initializer 0x142a2f210 and its atexit
// destructor 0x142ba1530.
SettingT<GameSettingCollection> fLockpickBreakApprentice("fLockpickBreakApprentice", 1.0f);
}   // namespace f4m_142a2f210

// @f4 0x142a2f270
// `dynamic initializer for 'fLockpickBreakExpert''   gameplayformulas.cpp:1500
namespace f4m_142a2f280 {
// src: PC_PDB_2019 0x142a2f280: fLockpickBreakExpert. One definition, two functions: its dynamic initializer 0x142a2f280 and its atexit
// destructor 0x142ba1570.
SettingT<GameSettingCollection> fLockpickBreakExpert("fLockpickBreakExpert", 0.5f);
}   // namespace f4m_142a2f280

// @f4 0x142a2f2e0
// `dynamic initializer for 'fLockpickBreakMaster''   gameplayformulas.cpp:1501
namespace f4m_142a2f2f0 {
// src: PC_PDB_2019 0x142a2f2f0: fLockpickBreakMaster. One definition, two functions: its dynamic initializer 0x142a2f2f0 and its atexit
// destructor 0x142ba15b0.
SettingT<GameSettingCollection> fLockpickBreakMaster("fLockpickBreakMaster", 0.25f);
}   // namespace f4m_142a2f2f0

// @f4 0x142a2f350
// `dynamic initializer for 'fLockpickBreakSkillBase''   gameplayformulas.cpp:1496
namespace f4m_142a2f360 {
// src: PC_PDB_2019 0x142a2f360: fLockpickBreakSkillBase. One definition, two functions: its dynamic initializer 0x142a2f360 and its atexit
// destructor 0x142ba15f0.
SettingT<GameSettingCollection> fLockpickBreakSkillBase("fLockpickBreakSkillBase", 1.0f);
}   // namespace f4m_142a2f360

// @f4 0x142a2f3c0
// `dynamic initializer for 'fLockpickBreakSkillMult''   gameplayformulas.cpp:1497
namespace f4m_142a2f3d0 {
// src: PC_PDB_2019 0x142a2f3d0: fLockpickBreakSkillMult. One definition, two functions: its dynamic initializer 0x142a2f3d0 and its atexit
// destructor 0x142ba1630.
SettingT<GameSettingCollection> fLockpickBreakSkillMult("fLockpickBreakSkillMult", 0.005f);
}   // namespace f4m_142a2f3d0

// @f4 0x142a2f430
// `dynamic initializer for 'fLockpickBrokenPicksMult''   gameplayformulas.cpp:1449
namespace f4m_142a2f440 {
// src: PC_PDB_2019 0x142a2f440: fLockpickBrokenPicksMult. One definition, two functions: its dynamic initializer 0x142a2f440 and its atexit
// destructor 0x142ba1670.
SettingT<GameSettingCollection> fLockpickBrokenPicksMult("fLockpickBrokenPicksMult", 5.0f);
}   // namespace f4m_142a2f440

// @f4 0x142a2f4a0
// `dynamic initializer for 'fLockpickSkillPartialPickBase''   gameplayformulas.cpp:1474
namespace f4m_142a2f4b0 {
// src: PC_PDB_2019 0x142a2f4b0: fLockpickSkillPartialPickBase. One definition, two functions: its dynamic initializer 0x142a2f4b0 and its atexit
// destructor 0x142ba16b0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickBase("fLockpickSkillPartialPickBase", 1.0f);
}   // namespace f4m_142a2f4b0

// @f4 0x142a2f510
// `dynamic initializer for 'fLockpickSkillPartialPickMult''   gameplayformulas.cpp:1475
namespace f4m_142a2f520 {
// src: PC_PDB_2019 0x142a2f520: fLockpickSkillPartialPickMult. One definition, two functions: its dynamic initializer 0x142a2f520 and its atexit
// destructor 0x142ba16f0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickMult("fLockpickSkillPartialPickMult", 0.0f);
}   // namespace f4m_142a2f520

// @f4 0x142a2f580
// `dynamic initializer for 'fLockpickSkillSweetSpotBase''   gameplayformulas.cpp:1451
namespace f4m_142a2f590 {
// src: PC_PDB_2019 0x142a2f590: fLockpickSkillSweetSpotBase. One definition, two functions: its dynamic initializer 0x142a2f590 and its atexit
// destructor 0x142ba1730.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotBase("fLockpickSkillSweetSpotBase", 0.82f);
}   // namespace f4m_142a2f590

// @f4 0x142a2f5f0
// `dynamic initializer for 'fLockpickSkillSweetSpotMult''   gameplayformulas.cpp:1452
namespace f4m_142a2f600 {
// src: PC_PDB_2019 0x142a2f600: fLockpickSkillSweetSpotMult. One definition, two functions: its dynamic initializer 0x142a2f600 and its atexit
// destructor 0x142ba1770.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotMult("fLockpickSkillSweetSpotMult", 0.012f);
}   // namespace f4m_142a2f600

// @f4 0x142a2f660
// `dynamic initializer for 'fLockpickXPRewardAverage''   gameplayformulas.cpp:1375
namespace f4m_142a2f670 {
// src: PC_PDB_2019 0x142a2f670: fLockpickXPRewardAverage. One definition, two functions: its dynamic initializer 0x142a2f670 and its atexit
// destructor 0x142ba17b0.
SettingT<GameSettingCollection> fLockpickXPRewardAverage("fLockpickXPRewardAverage", 40.0f);
}   // namespace f4m_142a2f670

// @f4 0x142a2f6d0
// `dynamic initializer for 'fLockpickXPRewardEasy''   gameplayformulas.cpp:1374
namespace f4m_142a2f6e0 {
// src: PC_PDB_2019 0x142a2f6e0: fLockpickXPRewardEasy. One definition, two functions: its dynamic initializer 0x142a2f6e0 and its atexit
// destructor 0x142ba17f0.
SettingT<GameSettingCollection> fLockpickXPRewardEasy("fLockpickXPRewardEasy", 30.0f);
}   // namespace f4m_142a2f6e0

// @f4 0x142a2f740
// `dynamic initializer for 'fLockpickXPRewardHard''   gameplayformulas.cpp:1376
namespace f4m_142a2f750 {
// src: PC_PDB_2019 0x142a2f750: fLockpickXPRewardHard. One definition, two functions: its dynamic initializer 0x142a2f750 and its atexit
// destructor 0x142ba1830.
SettingT<GameSettingCollection> fLockpickXPRewardHard("fLockpickXPRewardHard", 50.0f);
}   // namespace f4m_142a2f750

// @f4 0x142a2f7b0
// `dynamic initializer for 'fLockpickXPRewardVeryHard''   gameplayformulas.cpp:1377
namespace f4m_142a2f7c0 {
// src: PC_PDB_2019 0x142a2f7c0: fLockpickXPRewardVeryHard. One definition, two functions: its dynamic initializer 0x142a2f7c0 and its atexit
// destructor 0x142ba1870.
SettingT<GameSettingCollection> fLockpickXPRewardVeryHard("fLockpickXPRewardVeryHard", 60.0f);
}   // namespace f4m_142a2f7c0

// @f4 0x142a2f820
// `dynamic initializer for 'fLowHealthTutorialPercentage''   gameplayformulas.cpp:528
namespace f4m_142a2f830 {
// src: PC_PDB_2019 0x142a2f830: fLowHealthTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f830 and its atexit
// destructor 0x142ba18b0.
SettingT<GameSettingCollection> fLowHealthTutorialPercentage("fLowHealthTutorialPercentage", 0.25f);
}   // namespace f4m_142a2f830

// @f4 0x142a2f890
// `dynamic initializer for 'fLowLevelNPCBaseHealthMult''   gameplayformulas.cpp:316
namespace f4m_142a2f8a0 {
// src: PC_PDB_2019 0x142a2f8a0: fLowLevelNPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a2f8a0 and its atexit
// destructor 0x142ba18f0.
SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult("fLowLevelNPCBaseHealthMult", 0.25f);
}   // namespace f4m_142a2f8a0

// @f4 0x142a2f900
// `dynamic initializer for 'fLowMagickaTutorialPercentage''   gameplayformulas.cpp:529
namespace f4m_142a2f910 {
// src: PC_PDB_2019 0x142a2f910: fLowMagickaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f910 and its atexit
// destructor 0x142ba1930.
SettingT<GameSettingCollection> fLowMagickaTutorialPercentage("fLowMagickaTutorialPercentage", 0.25f);
}   // namespace f4m_142a2f910

// @f4 0x142a2f970
// `dynamic initializer for 'fLowStaminaTutorialPercentage''   gameplayformulas.cpp:530
namespace f4m_142a2f980 {
// src: PC_PDB_2019 0x142a2f980: fLowStaminaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f980 and its atexit
// destructor 0x142ba1970.
SettingT<GameSettingCollection> fLowStaminaTutorialPercentage("fLowStaminaTutorialPercentage", 0.25f);
}   // namespace f4m_142a2f980

// @f4 0x142a2f9e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a2f9f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a2f9f0

// @f4 0x142a2fa00
// `dynamic initializer for 'fMinDistanceUseHorse''   gameplayformulas.cpp:82
namespace f4m_142a2fa10 {
// src: PC_PDB_2019 0x142a2fa10: fMinDistanceUseHorse. One definition, two functions: its dynamic initializer 0x142a2fa10 and its atexit
// destructor 0x142ba19b0.
SettingT<GameSettingCollection> fMinDistanceUseHorse("fMinDistanceUseHorse", 10000.0f);
}   // namespace f4m_142a2fa10

// @f4 0x142a2fa70
// `dynamic initializer for 'fMoveCharRunBase''   gameplayformulas.cpp:669
namespace f4m_142a2fa80 {
// src: PC_PDB_2019 0x142a2fa80: fMoveCharRunBase. One definition, two functions: its dynamic initializer 0x142a2fa80 and its atexit
// destructor 0x142ba19f0.
SettingT<GameSettingCollection> fMoveCharRunBase("fMoveCharRunBase", 370.0f);
}   // namespace f4m_142a2fa80

// @f4 0x142a2fae0
// `dynamic initializer for 'fMoveCharWalkBase''   gameplayformulas.cpp:649
namespace f4m_142a2faf0 {
// src: PC_PDB_2019 0x142a2faf0: fMoveCharWalkBase. One definition, two functions: its dynamic initializer 0x142a2faf0 and its atexit
// destructor 0x142ba1a30.
SettingT<GameSettingCollection> fMoveCharWalkBase("fMoveCharWalkBase", 85.0f);
}   // namespace f4m_142a2faf0

// @f4 0x142a2fb50
// `dynamic initializer for 'fMoveEncumEffect''   gameplayformulas.cpp:607
namespace f4m_142a2fb60 {
// src: PC_PDB_2019 0x142a2fb60: fMoveEncumEffect. One definition, two functions: its dynamic initializer 0x142a2fb60 and its atexit
// destructor 0x142ba1a70.
SettingT<GameSettingCollection> fMoveEncumEffect("fMoveEncumEffect", 0.4f);
}   // namespace f4m_142a2fb60

// @f4 0x142a2fbc0
// `dynamic initializer for 'fMoveEncumEffectNoWeapon''   gameplayformulas.cpp:608
namespace f4m_142a2fbd0 {
// src: PC_PDB_2019 0x142a2fbd0: fMoveEncumEffectNoWeapon. One definition, two functions: its dynamic initializer 0x142a2fbd0 and its atexit
// destructor 0x142ba1ab0.
SettingT<GameSettingCollection> fMoveEncumEffectNoWeapon("fMoveEncumEffectNoWeapon", 0.3f);
}   // namespace f4m_142a2fbd0

// @f4 0x142a2fc30
// `dynamic initializer for 'fMoveFlyRunMult''   gameplayformulas.cpp:651
namespace f4m_142a2fc40 {
// src: PC_PDB_2019 0x142a2fc40: fMoveFlyRunMult. One definition, two functions: its dynamic initializer 0x142a2fc40 and its atexit
// destructor 0x142ba1af0.
SettingT<GameSettingCollection> fMoveFlyRunMult("fMoveFlyRunMult", 20.0f);
}   // namespace f4m_142a2fc40

// @f4 0x142a2fca0
// `dynamic initializer for 'fMoveFlyWalkMult''   gameplayformulas.cpp:650
namespace f4m_142a2fcb0 {
// src: PC_PDB_2019 0x142a2fcb0: fMoveFlyWalkMult. One definition, two functions: its dynamic initializer 0x142a2fcb0 and its atexit
// destructor 0x142ba1b30.
SettingT<GameSettingCollection> fMoveFlyWalkMult("fMoveFlyWalkMult", 50.0f);
}   // namespace f4m_142a2fcb0

// @f4 0x142a2fd10
// `dynamic initializer for 'fMoveSprintMult''   gameplayformulas.cpp:670
namespace f4m_142a2fd20 {
// src: PC_PDB_2019 0x142a2fd20: fMoveSprintMult. One definition, two functions: its dynamic initializer 0x142a2fd20 and its atexit
// destructor 0x142ba1b70.
SettingT<GameSettingCollection> fMoveSprintMult("fMoveSprintMult", 1.3f);
}   // namespace f4m_142a2fd20

// @f4 0x142a2fd80
// `dynamic initializer for 'fMoveWeightFactorSpeedPercentageMin''   gameplayformulas.cpp:609
namespace f4m_142a2fd90 {
// src: PC_PDB_2019 0x142a2fd90: fMoveWeightFactorSpeedPercentageMin. One definition, two functions: its dynamic initializer 0x142a2fd90 and its atexit
// destructor 0x142ba1bb0.
SettingT<GameSettingCollection> fMoveWeightFactorSpeedPercentageMin("fMoveWeightFactorSpeedPercentageMin", 0.5f);
}   // namespace f4m_142a2fd90

// @f4 0x142a2fdf0
// `dynamic initializer for 'fMoveWeightMax''   gameplayformulas.cpp:606
namespace f4m_142a2fe00 {
// src: PC_PDB_2019 0x142a2fe00: fMoveWeightMax. One definition, two functions: its dynamic initializer 0x142a2fe00 and its atexit
// destructor 0x142ba1bf0.
SettingT<GameSettingCollection> fMoveWeightMax("fMoveWeightMax", 150.0f);
}   // namespace f4m_142a2fe00

// @f4 0x142a2fe60
// `dynamic initializer for 'fMoveWeightMin''   gameplayformulas.cpp:605
namespace f4m_142a2fe70 {
// src: PC_PDB_2019 0x142a2fe70: fMoveWeightMin. One definition, two functions: its dynamic initializer 0x142a2fe70 and its atexit
// destructor 0x142ba1c30.
SettingT<GameSettingCollection> fMoveWeightMin("fMoveWeightMin", 0.0f);
}   // namespace f4m_142a2fe70

// @f4 0x142a2fed0
// `dynamic initializer for 'fNPCAttributeHealthMult''   gameplayformulas.cpp:319
namespace f4m_142a2fee0 {
// src: PC_PDB_2019 0x142a2fee0: fNPCAttributeHealthMult. One definition, two functions: its dynamic initializer 0x142a2fee0 and its atexit
// destructor 0x142ba1c70.
SettingT<GameSettingCollection> fNPCAttributeHealthMult("fNPCAttributeHealthMult", 0.5f);
}   // namespace f4m_142a2fee0

// @f4 0x142a2ff40
// `dynamic initializer for 'fNPCBaseMagickaMult''   gameplayformulas.cpp:123
namespace f4m_142a2ff50 {
// src: PC_PDB_2019 0x142a2ff50: fNPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a2ff50 and its atexit
// destructor 0x142ba1cb0.
SettingT<GameSettingCollection> fNPCBaseMagickaMult("fNPCBaseMagickaMult", 0.2f);
}   // namespace f4m_142a2ff50

// @f4 0x142a2ffb0
// `dynamic initializer for 'fNPCHealthLevelBonus''   gameplayformulas.cpp:126
namespace f4m_142a2ffc0 {
// src: PC_PDB_2019 0x142a2ffc0: fNPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a2ffc0 and its atexit
// destructor 0x142ba1cf0.
SettingT<GameSettingCollection> fNPCHealthLevelBonus("fNPCHealthLevelBonus", 5.0f);
}   // namespace f4m_142a2ffc0

// @f4 0x142a30020
// `dynamic initializer for 'fNecksUnderwaterThreshold''   gameplayformulas.cpp:53
namespace f4m_142a30030 {
// src: PC_PDB_2019 0x142a30030: fNecksUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a30030 and its atexit
// destructor 0x142ba1d30.
SettingT<GameSettingCollection> fNecksUnderwaterThreshold("fNeckUnderwaterThreshold", 0.875f);
}   // namespace f4m_142a30030

// @f4 0x142a30100
// `dynamic initializer for 'fObjectHitH2HReach''   gameplayformulas.cpp:392
namespace f4m_142a30110 {
// src: PC_PDB_2019 0x142a30110: fObjectHitH2HReach. One definition, two functions: its dynamic initializer 0x142a30110 and its atexit
// destructor 0x142ba1db0.
SettingT<GameSettingCollection> fObjectHitH2HReach("fObjectHitH2HReach", 64.0f);
}   // namespace f4m_142a30110

// @f4 0x142a30170
// `dynamic initializer for 'fObjectHitTwoHandReach''   gameplayformulas.cpp:393
namespace f4m_142a30180 {
// src: PC_PDB_2019 0x142a30180: fObjectHitTwoHandReach. One definition, two functions: its dynamic initializer 0x142a30180 and its atexit
// destructor 0x142ba1df0.
SettingT<GameSettingCollection> fObjectHitTwoHandReach("fObjectHitTwoHandReach", 112.0f);
}   // namespace f4m_142a30180

// @f4 0x142a301e0
// `dynamic initializer for 'fObjectHitWeaponReach''   gameplayformulas.cpp:391
namespace f4m_142a301f0 {
// src: PC_PDB_2019 0x142a301f0: fObjectHitWeaponReach. One definition, two functions: its dynamic initializer 0x142a301f0 and its atexit
// destructor 0x142ba1e30.
SettingT<GameSettingCollection> fObjectHitWeaponReach("fObjectHitWeaponReach", 150.0f);
}   // namespace f4m_142a301f0

// @f4 0x142a30250
// `dynamic initializer for 'fOutOfBreathActionPointsRegenDelay''   gameplayformulas.cpp:90
namespace f4m_142a30260 {
// src: PC_PDB_2019 0x142a30260: fOutOfBreathActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a30260 and its atexit
// destructor 0x142ba1e70.
SettingT<GameSettingCollection> fOutOfBreathActionPointsRegenDelay("fOutOfBreathActionPointsRegenDelay", 2.0f);
}   // namespace f4m_142a30260

// @f4 0x142a302c0
// `dynamic initializer for 'fPCBaseHealthMult''   gameplayformulas.cpp:124
namespace f4m_142a302d0 {
// src: PC_PDB_2019 0x142a302d0: fPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a302d0 and its atexit
// destructor 0x142ba1eb0.
SettingT<GameSettingCollection> fPCBaseHealthMult("fPCBaseHealthMult", 2.0f);
}   // namespace f4m_142a302d0

// @f4 0x142a30330
// `dynamic initializer for 'fPCBaseMagickaMult''   gameplayformulas.cpp:122
namespace f4m_142a30340 {
// src: PC_PDB_2019 0x142a30340: fPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a30340 and its atexit
// destructor 0x142ba1ef0.
SettingT<GameSettingCollection> fPCBaseMagickaMult("fPCBaseMagickaMult", 0.5f);
}   // namespace f4m_142a30340

// @f4 0x142a303a0
// `dynamic initializer for 'fPCHealthLevelBonus''   gameplayformulas.cpp:125
namespace f4m_142a303b0 {
// src: PC_PDB_2019 0x142a303b0: fPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a303b0 and its atexit
// destructor 0x142ba1f30.
SettingT<GameSettingCollection> fPCHealthLevelBonus("fPCHealthLevelBonus", 5.0f);
}   // namespace f4m_142a303b0

// @f4 0x142a30410
// `dynamic initializer for 'fPainDelay''   gameplayformulas.cpp:334
namespace f4m_142a30420 {
// src: PC_PDB_2019 0x142a30420: fPainDelay. One definition, two functions: its dynamic initializer 0x142a30420 and its atexit
// destructor 0x142ba1f70.
SettingT<GameSettingCollection> fPainDelay("fPainDelay", 1.5f);
}   // namespace f4m_142a30420

// @f4 0x142a30480
// `dynamic initializer for 'fPartialPickAverage''   gameplayformulas.cpp:1477
namespace f4m_142a30490 {
// src: PC_PDB_2019 0x142a30490: fPartialPickAverage. One definition, two functions: its dynamic initializer 0x142a30490 and its atexit
// destructor 0x142ba1fb0.
SettingT<GameSettingCollection> fPartialPickAverage("fPartialPickAverage", 26.0f);
}   // namespace f4m_142a30490

// @f4 0x142a304f0
// `dynamic initializer for 'fPartialPickEasy''   gameplayformulas.cpp:1476
namespace f4m_142a30500 {
// src: PC_PDB_2019 0x142a30500: fPartialPickEasy. One definition, two functions: its dynamic initializer 0x142a30500 and its atexit
// destructor 0x142ba1ff0.
SettingT<GameSettingCollection> fPartialPickEasy("fPartialPickEasy", 26.0f);
}   // namespace f4m_142a30500

// @f4 0x142a30560
// `dynamic initializer for 'fPartialPickHard''   gameplayformulas.cpp:1478
namespace f4m_142a30570 {
// src: PC_PDB_2019 0x142a30570: fPartialPickHard. One definition, two functions: its dynamic initializer 0x142a30570 and its atexit
// destructor 0x142ba2030.
SettingT<GameSettingCollection> fPartialPickHard("fPartialPickHard", 26.0f);
}   // namespace f4m_142a30570

// @f4 0x142a305d0
// `dynamic initializer for 'fPartialPickVeryHard''   gameplayformulas.cpp:1479
namespace f4m_142a305e0 {
// src: PC_PDB_2019 0x142a305e0: fPartialPickVeryHard. One definition, two functions: its dynamic initializer 0x142a305e0 and its atexit
// destructor 0x142ba2070.
SettingT<GameSettingCollection> fPartialPickVeryHard("fPartialPickVeryHard", 26.0f);
}   // namespace f4m_142a305e0

// @f4 0x142a30640
// `dynamic initializer for 'fPerkComponentRadarCheckDistance''   gameplayformulas.cpp:564
namespace f4m_142a30650 {
// src: PC_PDB_2019 0x142a30650: fPerkComponentRadarCheckDistance. One definition, two functions: its dynamic initializer 0x142a30650 and its atexit
// destructor 0x142ba20b0.
SettingT<GameSettingCollection> fPerkComponentRadarCheckDistance("fPerkComponentRadarCheckDistance", 192.0f);
}   // namespace f4m_142a30650

// @f4 0x142a306b0
// `dynamic initializer for 'fPerkComponentRadarDeactivateDistance''   gameplayformulas.cpp:565
namespace f4m_142a306c0 {
// src: PC_PDB_2019 0x142a306c0: fPerkComponentRadarDeactivateDistance. One definition, two functions: its dynamic initializer 0x142a306c0 and its atexit
// destructor 0x142ba20f0.
SettingT<GameSettingCollection> fPerkComponentRadarDeactivateDistance("fPerkComponentRadarDeactivateDistance", 96.0f);
}   // namespace f4m_142a306c0

// @f4 0x142a30720
// `dynamic initializer for 'fPerkComponentRadarVATSBrightness''   gameplayformulas.cpp:567
namespace f4m_142a30730 {
// src: PC_PDB_2019 0x142a30730: fPerkComponentRadarVATSBrightness. One definition, two functions: its dynamic initializer 0x142a30730 and its atexit
// destructor 0x142ba2130.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness("fPerkComponentRadarVATSBrightness", 0.33f);
}   // namespace f4m_142a30730

// @f4 0x142a30790
// `dynamic initializer for 'fPerkComponentRadarVATSBurstAmount''   gameplayformulas.cpp:566
namespace f4m_142a307a0 {
// src: PC_PDB_2019 0x142a307a0: fPerkComponentRadarVATSBurstAmount. One definition, two functions: its dynamic initializer 0x142a307a0 and its atexit
// destructor 0x142ba2170.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount("fPerkComponentRadarVATSBurstAmount", -1.5f);
}   // namespace f4m_142a307a0

// @f4 0x142a30800
// `dynamic initializer for 'fPerkHeavyArmorExpertSpeedMult''   gameplayformulas.cpp:73
namespace f4m_142a30810 {
// src: PC_PDB_2019 0x142a30810: fPerkHeavyArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30810 and its atexit
// destructor 0x142ba21b0.
SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult("fPerkHeavyArmorExpertSpeedMult", 0.5f);
}   // namespace f4m_142a30810

// @f4 0x142a30870
// `dynamic initializer for 'fPerkHeavyArmorJourneymanDamageMult''   gameplayformulas.cpp:78
namespace f4m_142a30880 {
// src: PC_PDB_2019 0x142a30880: fPerkHeavyArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30880 and its atexit
// destructor 0x142ba21f0.
SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult("fPerkHeavyArmorJourneymanDamageMult", 0.5f);
}   // namespace f4m_142a30880

// @f4 0x142a308e0
// `dynamic initializer for 'fPerkHeavyArmorMasterSpeedMult''   gameplayformulas.cpp:74
namespace f4m_142a308f0 {
// src: PC_PDB_2019 0x142a308f0: fPerkHeavyArmorMasterSpeedMult. One definition, two functions: its dynamic initializer 0x142a308f0 and its atexit
// destructor 0x142ba2230.
SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult("fPerkHeavyArmorMasterSpeedMult", 0.0f);
}   // namespace f4m_142a308f0

// @f4 0x142a30950
// `dynamic initializer for 'fPerkHeavyArmorNoviceDamageMult''   gameplayformulas.cpp:77
namespace f4m_142a30960 {
// src: PC_PDB_2019 0x142a30960: fPerkHeavyArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30960 and its atexit
// destructor 0x142ba2270.
SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult("fPerkHeavyArmorNoviceDamageMult", 1.5f);
}   // namespace f4m_142a30960

// @f4 0x142a309c0
// `dynamic initializer for 'fPerkHeavyArmorSinkGravityMult''   gameplayformulas.cpp:72
namespace f4m_142a309d0 {
// src: PC_PDB_2019 0x142a309d0: fPerkHeavyArmorSinkGravityMult. One definition, two functions: its dynamic initializer 0x142a309d0 and its atexit
// destructor 0x142ba22b0.
SettingT<GameSettingCollection> fPerkHeavyArmorSinkGravityMult("fPerkHeavyArmorSinkGravityMult", 15.0f);
}   // namespace f4m_142a309d0

// @f4 0x142a30a30
// `dynamic initializer for 'fPerkLightArmorExpertSpeedMult''   gameplayformulas.cpp:75
namespace f4m_142a30a40 {
// src: PC_PDB_2019 0x142a30a40: fPerkLightArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30a40 and its atexit
// destructor 0x142ba22f0.
SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult("fPerkLightArmorExpertSpeedMult", 0.0f);
}   // namespace f4m_142a30a40

// @f4 0x142a30aa0
// `dynamic initializer for 'fPerkLightArmorJourneymanDamageMult''   gameplayformulas.cpp:79
namespace f4m_142a30ab0 {
// src: PC_PDB_2019 0x142a30ab0: fPerkLightArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30ab0 and its atexit
// destructor 0x142ba2330.
SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult("fPerkLightArmorJourneymanDamageMult", 0.5f);
}   // namespace f4m_142a30ab0

// @f4 0x142a30b10
// `dynamic initializer for 'fPerkLightArmorNoviceDamageMult''   gameplayformulas.cpp:76
namespace f4m_142a30b20 {
// src: PC_PDB_2019 0x142a30b20: fPerkLightArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30b20 and its atexit
// destructor 0x142ba2370.
SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult("fPerkLightArmorNoviceDamageMult", 1.5f);
}   // namespace f4m_142a30b20

// @f4 0x142a30b80
// `dynamic initializer for 'fPersAdmireAggr''   gameplayformulas.cpp:132
namespace f4m_142a30b90 {
// src: PC_PDB_2019 0x142a30b90: fPersAdmireAggr. One definition, two functions: its dynamic initializer 0x142a30b90 and its atexit
// destructor 0x142ba23b0.
SettingT<GameSettingCollection> fPersAdmireAggr("fPersAdmireAggr", -5.0f);
}   // namespace f4m_142a30b90

// @f4 0x142a30bf0
// `dynamic initializer for 'fPersAdmireConf''   gameplayformulas.cpp:133
namespace f4m_142a30c00 {
// src: PC_PDB_2019 0x142a30c00: fPersAdmireConf. One definition, two functions: its dynamic initializer 0x142a30c00 and its atexit
// destructor 0x142ba23f0.
SettingT<GameSettingCollection> fPersAdmireConf("fPersAdmireConf", 1.0f);
}   // namespace f4m_142a30c00

// @f4 0x142a30c60
// `dynamic initializer for 'fPersAdmireEner''   gameplayformulas.cpp:134
namespace f4m_142a30c70 {
// src: PC_PDB_2019 0x142a30c70: fPersAdmireEner. One definition, two functions: its dynamic initializer 0x142a30c70 and its atexit
// destructor 0x142ba2430.
SettingT<GameSettingCollection> fPersAdmireEner("fPersAdmireEner", -2.0f);
}   // namespace f4m_142a30c70

// @f4 0x142a30cd0
// `dynamic initializer for 'fPersAdmireIntel''   gameplayformulas.cpp:137
namespace f4m_142a30ce0 {
// src: PC_PDB_2019 0x142a30ce0: fPersAdmireIntel. One definition, two functions: its dynamic initializer 0x142a30ce0 and its atexit
// destructor 0x142ba2470.
SettingT<GameSettingCollection> fPersAdmireIntel("fPersAdmireIntel", -1.0f);
}   // namespace f4m_142a30ce0

// @f4 0x142a30d40
// `dynamic initializer for 'fPersAdmirePers''   gameplayformulas.cpp:139
namespace f4m_142a30d50 {
// src: PC_PDB_2019 0x142a30d50: fPersAdmirePers. One definition, two functions: its dynamic initializer 0x142a30d50 and its atexit
// destructor 0x142ba24b0.
SettingT<GameSettingCollection> fPersAdmirePers("fPersAdmirePers", -1.0f);
}   // namespace f4m_142a30d50

// @f4 0x142a30db0
// `dynamic initializer for 'fPersAdmireResp''   gameplayformulas.cpp:135
namespace f4m_142a30dc0 {
// src: PC_PDB_2019 0x142a30dc0: fPersAdmireResp. One definition, two functions: its dynamic initializer 0x142a30dc0 and its atexit
// destructor 0x142ba24f0.
SettingT<GameSettingCollection> fPersAdmireResp("fPersAdmireResp", 2.0f);
}   // namespace f4m_142a30dc0

// @f4 0x142a30e20
// `dynamic initializer for 'fPersAdmireStre''   gameplayformulas.cpp:136
namespace f4m_142a30e30 {
// src: PC_PDB_2019 0x142a30e30: fPersAdmireStre. One definition, two functions: its dynamic initializer 0x142a30e30 and its atexit
// destructor 0x142ba2530.
SettingT<GameSettingCollection> fPersAdmireStre("fPersAdmireStre", 1.0f);
}   // namespace f4m_142a30e30

// @f4 0x142a30e90
// `dynamic initializer for 'fPersAdmireWillp''   gameplayformulas.cpp:138
namespace f4m_142a30ea0 {
// src: PC_PDB_2019 0x142a30ea0: fPersAdmireWillp. One definition, two functions: its dynamic initializer 0x142a30ea0 and its atexit
// destructor 0x142ba2570.
SettingT<GameSettingCollection> fPersAdmireWillp("fPersAdmireWillp", -2.0f);
}   // namespace f4m_142a30ea0

// @f4 0x142a30f00
// `dynamic initializer for 'fPersBoastAggr''   gameplayformulas.cpp:159
namespace f4m_142a30f10 {
// src: PC_PDB_2019 0x142a30f10: fPersBoastAggr. One definition, two functions: its dynamic initializer 0x142a30f10 and its atexit
// destructor 0x142ba25b0.
SettingT<GameSettingCollection> fPersBoastAggr("fPersBoastAggr", 10.0f);
}   // namespace f4m_142a30f10

// @f4 0x142a30f70
// `dynamic initializer for 'fPersBoastConf''   gameplayformulas.cpp:160
namespace f4m_142a30f80 {
// src: PC_PDB_2019 0x142a30f80: fPersBoastConf. One definition, two functions: its dynamic initializer 0x142a30f80 and its atexit
// destructor 0x142ba25f0.
SettingT<GameSettingCollection> fPersBoastConf("fPersBoastConf", -2.0f);
}   // namespace f4m_142a30f80

// @f4 0x142a30fe0
// `dynamic initializer for 'fPersBoastEner''   gameplayformulas.cpp:161
namespace f4m_142a30ff0 {
// src: PC_PDB_2019 0x142a30ff0: fPersBoastEner. One definition, two functions: its dynamic initializer 0x142a30ff0 and its atexit
// destructor 0x142ba2630.
SettingT<GameSettingCollection> fPersBoastEner("fPersBoastEner", -1.0f);
}   // namespace f4m_142a30ff0

// @f4 0x142a31050
// `dynamic initializer for 'fPersBoastIntel''   gameplayformulas.cpp:164
namespace f4m_142a31060 {
// src: PC_PDB_2019 0x142a31060: fPersBoastIntel. One definition, two functions: its dynamic initializer 0x142a31060 and its atexit
// destructor 0x142ba2670.
SettingT<GameSettingCollection> fPersBoastIntel("fPersBoastIntel", 2.0f);
}   // namespace f4m_142a31060

// @f4 0x142a310c0
// `dynamic initializer for 'fPersBoastPers''   gameplayformulas.cpp:166
namespace f4m_142a310d0 {
// src: PC_PDB_2019 0x142a310d0: fPersBoastPers. One definition, two functions: its dynamic initializer 0x142a310d0 and its atexit
// destructor 0x142ba26b0.
SettingT<GameSettingCollection> fPersBoastPers("fPersBoastPers", -2.0f);
}   // namespace f4m_142a310d0

// @f4 0x142a31130
// `dynamic initializer for 'fPersBoastResp''   gameplayformulas.cpp:162
namespace f4m_142a31140 {
// src: PC_PDB_2019 0x142a31140: fPersBoastResp. One definition, two functions: its dynamic initializer 0x142a31140 and its atexit
// destructor 0x142ba26f0.
SettingT<GameSettingCollection> fPersBoastResp("fPersBoastResp", 1.0f);
}   // namespace f4m_142a31140

// @f4 0x142a311a0
// `dynamic initializer for 'fPersBoastStre''   gameplayformulas.cpp:163
namespace f4m_142a311b0 {
// src: PC_PDB_2019 0x142a311b0: fPersBoastStre. One definition, two functions: its dynamic initializer 0x142a311b0 and its atexit
// destructor 0x142ba2730.
SettingT<GameSettingCollection> fPersBoastStre("fPersBoastStre", 1.0f);
}   // namespace f4m_142a311b0

// @f4 0x142a31210
// `dynamic initializer for 'fPersBoastWillp''   gameplayformulas.cpp:165
namespace f4m_142a31220 {
// src: PC_PDB_2019 0x142a31220: fPersBoastWillp. One definition, two functions: its dynamic initializer 0x142a31220 and its atexit
// destructor 0x142ba2770.
SettingT<GameSettingCollection> fPersBoastWillp("fPersBoastWillp", -1.0f);
}   // namespace f4m_142a31220

// @f4 0x142a31280
// `dynamic initializer for 'fPersBullyAggr''   gameplayformulas.cpp:150
namespace f4m_142a31290 {
// src: PC_PDB_2019 0x142a31290: fPersBullyAggr. One definition, two functions: its dynamic initializer 0x142a31290 and its atexit
// destructor 0x142ba27b0.
SettingT<GameSettingCollection> fPersBullyAggr("fPersBullyAggr", -10.0f);
}   // namespace f4m_142a31290

// @f4 0x142a312f0
// `dynamic initializer for 'fPersBullyConf''   gameplayformulas.cpp:151
namespace f4m_142a31300 {
// src: PC_PDB_2019 0x142a31300: fPersBullyConf. One definition, two functions: its dynamic initializer 0x142a31300 and its atexit
// destructor 0x142ba27f0.
SettingT<GameSettingCollection> fPersBullyConf("fPersBullyConf", 2.0f);
}   // namespace f4m_142a31300

// @f4 0x142a31360
// `dynamic initializer for 'fPersBullyEner''   gameplayformulas.cpp:152
namespace f4m_142a31370 {
// src: PC_PDB_2019 0x142a31370: fPersBullyEner. One definition, two functions: its dynamic initializer 0x142a31370 and its atexit
// destructor 0x142ba2830.
SettingT<GameSettingCollection> fPersBullyEner("fPersBullyEner", 1.0f);
}   // namespace f4m_142a31370

// @f4 0x142a313d0
// `dynamic initializer for 'fPersBullyIntel''   gameplayformulas.cpp:155
namespace f4m_142a313e0 {
// src: PC_PDB_2019 0x142a313e0: fPersBullyIntel. One definition, two functions: its dynamic initializer 0x142a313e0 and its atexit
// destructor 0x142ba2870.
SettingT<GameSettingCollection> fPersBullyIntel("fPersBullyIntel", -1.0f);
}   // namespace f4m_142a313e0

// @f4 0x142a31440
// `dynamic initializer for 'fPersBullyPers''   gameplayformulas.cpp:157
namespace f4m_142a31450 {
// src: PC_PDB_2019 0x142a31450: fPersBullyPers. One definition, two functions: its dynamic initializer 0x142a31450 and its atexit
// destructor 0x142ba28b0.
SettingT<GameSettingCollection> fPersBullyPers("fPersBullyPers", -2.0f);
}   // namespace f4m_142a31450

// @f4 0x142a314b0
// `dynamic initializer for 'fPersBullyResp''   gameplayformulas.cpp:153
namespace f4m_142a314c0 {
// src: PC_PDB_2019 0x142a314c0: fPersBullyResp. One definition, two functions: its dynamic initializer 0x142a314c0 and its atexit
// destructor 0x142ba28f0.
SettingT<GameSettingCollection> fPersBullyResp("fPersBullyResp", -1.0f);
}   // namespace f4m_142a314c0

// @f4 0x142a31520
// `dynamic initializer for 'fPersBullyStre''   gameplayformulas.cpp:154
namespace f4m_142a31530 {
// src: PC_PDB_2019 0x142a31530: fPersBullyStre. One definition, two functions: its dynamic initializer 0x142a31530 and its atexit
// destructor 0x142ba2930.
SettingT<GameSettingCollection> fPersBullyStre("fPersBullyStre", 2.0f);
}   // namespace f4m_142a31530

// @f4 0x142a31590
// `dynamic initializer for 'fPersBullyWillp''   gameplayformulas.cpp:156
namespace f4m_142a315a0 {
// src: PC_PDB_2019 0x142a315a0: fPersBullyWillp. One definition, two functions: its dynamic initializer 0x142a315a0 and its atexit
// destructor 0x142ba2970.
SettingT<GameSettingCollection> fPersBullyWillp("fPersBullyWillp", 1.0f);
}   // namespace f4m_142a315a0

// @f4 0x142a31600
// `dynamic initializer for 'fPersJokeAggr''   gameplayformulas.cpp:141
namespace f4m_142a31610 {
// src: PC_PDB_2019 0x142a31610: fPersJokeAggr. One definition, two functions: its dynamic initializer 0x142a31610 and its atexit
// destructor 0x142ba29b0.
SettingT<GameSettingCollection> fPersJokeAggr("fPersJokeAggr", 5.0f);
}   // namespace f4m_142a31610

// @f4 0x142a31670
// `dynamic initializer for 'fPersJokeConf''   gameplayformulas.cpp:142
namespace f4m_142a31680 {
// src: PC_PDB_2019 0x142a31680: fPersJokeConf. One definition, two functions: its dynamic initializer 0x142a31680 and its atexit
// destructor 0x142ba29f0.
SettingT<GameSettingCollection> fPersJokeConf("fPersJokeConf", -1.0f);
}   // namespace f4m_142a31680

// @f4 0x142a316e0
// `dynamic initializer for 'fPersJokeEner''   gameplayformulas.cpp:143
namespace f4m_142a316f0 {
// src: PC_PDB_2019 0x142a316f0: fPersJokeEner. One definition, two functions: its dynamic initializer 0x142a316f0 and its atexit
// destructor 0x142ba2a30.
SettingT<GameSettingCollection> fPersJokeEner("fPersJokeEner", 2.0f);
}   // namespace f4m_142a316f0

// @f4 0x142a31750
// `dynamic initializer for 'fPersJokeIntel''   gameplayformulas.cpp:146
namespace f4m_142a31760 {
// src: PC_PDB_2019 0x142a31760: fPersJokeIntel. One definition, two functions: its dynamic initializer 0x142a31760 and its atexit
// destructor 0x142ba2a70.
SettingT<GameSettingCollection> fPersJokeIntel("fPersJokeIntel", -2.0f);
}   // namespace f4m_142a31760

// @f4 0x142a317c0
// `dynamic initializer for 'fPersJokePers''   gameplayformulas.cpp:148
namespace f4m_142a317d0 {
// src: PC_PDB_2019 0x142a317d0: fPersJokePers. One definition, two functions: its dynamic initializer 0x142a317d0 and its atexit
// destructor 0x142ba2ab0.
SettingT<GameSettingCollection> fPersJokePers("fPersJokePers", 1.0f);
}   // namespace f4m_142a317d0

// @f4 0x142a31830
// `dynamic initializer for 'fPersJokeResp''   gameplayformulas.cpp:144
namespace f4m_142a31840 {
// src: PC_PDB_2019 0x142a31840: fPersJokeResp. One definition, two functions: its dynamic initializer 0x142a31840 and its atexit
// destructor 0x142ba2af0.
SettingT<GameSettingCollection> fPersJokeResp("fPersJokeResp", -2.0f);
}   // namespace f4m_142a31840

// @f4 0x142a318a0
// `dynamic initializer for 'fPersJokeStre''   gameplayformulas.cpp:145
namespace f4m_142a318b0 {
// src: PC_PDB_2019 0x142a318b0: fPersJokeStre. One definition, two functions: its dynamic initializer 0x142a318b0 and its atexit
// destructor 0x142ba2b30.
SettingT<GameSettingCollection> fPersJokeStre("fPersJokeStre", 1.0f);
}   // namespace f4m_142a318b0

// @f4 0x142a31910
// `dynamic initializer for 'fPersJokeWillp''   gameplayformulas.cpp:147
namespace f4m_142a31920 {
// src: PC_PDB_2019 0x142a31920: fPersJokeWillp. One definition, two functions: its dynamic initializer 0x142a31920 and its atexit
// destructor 0x142ba2b70.
SettingT<GameSettingCollection> fPersJokeWillp("fPersJokeWillp", 2.0f);
}   // namespace f4m_142a31920

// @f4 0x142a31980
// `dynamic initializer for 'fPersuasionAccuracyMaxDisposition''   gameplayformulas.cpp:204
namespace f4m_142a31990 {
// src: PC_PDB_2019 0x142a31990: fPersuasionAccuracyMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31990 and its atexit
// destructor 0x142ba2bb0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxDisposition("fPersuasionAccuracyMaxDisposition", 1.0f);
}   // namespace f4m_142a31990

// @f4 0x142a319f0
// `dynamic initializer for 'fPersuasionAccuracyMaxSelect''   gameplayformulas.cpp:207
namespace f4m_142a31a00 {
// src: PC_PDB_2019 0x142a31a00: fPersuasionAccuracyMaxSelect. One definition, two functions: its dynamic initializer 0x142a31a00 and its atexit
// destructor 0x142ba2bf0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxSelect("fPersuasionAccuracyMaxSelect", 100.0f);
}   // namespace f4m_142a31a00

// @f4 0x142a31a60
// `dynamic initializer for 'fPersuasionAccuracyMinDisposition''   gameplayformulas.cpp:203
namespace f4m_142a31a70 {
// src: PC_PDB_2019 0x142a31a70: fPersuasionAccuracyMinDisposition. One definition, two functions: its dynamic initializer 0x142a31a70 and its atexit
// destructor 0x142ba2c30.
SettingT<GameSettingCollection> fPersuasionAccuracyMinDisposition("fPersuasionAccuracyMinDispostion", 0.05f);
}   // namespace f4m_142a31a70

// @f4 0x142a31ad0
// `dynamic initializer for 'fPersuasionAccuracyMinSelect''   gameplayformulas.cpp:206
namespace f4m_142a31ae0 {
// src: PC_PDB_2019 0x142a31ae0: fPersuasionAccuracyMinSelect. One definition, two functions: its dynamic initializer 0x142a31ae0 and its atexit
// destructor 0x142ba2c70.
SettingT<GameSettingCollection> fPersuasionAccuracyMinSelect("fPersuasionAccuracyMinSelect", 0.0f);
}   // namespace f4m_142a31ae0

// @f4 0x142a31b40
// `dynamic initializer for 'fPersuasionBaseValueMaxDisposition''   gameplayformulas.cpp:201
namespace f4m_142a31b50 {
// src: PC_PDB_2019 0x142a31b50: fPersuasionBaseValueMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31b50 and its atexit
// destructor 0x142ba2cb0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxDisposition("fPersuasionBaseValueMaxDisposition", 5.0f);
}   // namespace f4m_142a31b50

// @f4 0x142a31bb0
// `dynamic initializer for 'fPersuasionBaseValueMaxSelect''   gameplayformulas.cpp:210
namespace f4m_142a31bc0 {
// src: PC_PDB_2019 0x142a31bc0: fPersuasionBaseValueMaxSelect. One definition, two functions: its dynamic initializer 0x142a31bc0 and its atexit
// destructor 0x142ba2cf0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxSelect("fPersuasionBaseValueMaxSelect", 100.0f);
}   // namespace f4m_142a31bc0

// @f4 0x142a31c20
// `dynamic initializer for 'fPersuasionBaseValueMinDisposition''   gameplayformulas.cpp:200
namespace f4m_142a31c30 {
// src: PC_PDB_2019 0x142a31c30: fPersuasionBaseValueMinDisposition. One definition, two functions: its dynamic initializer 0x142a31c30 and its atexit
// destructor 0x142ba2d30.
SettingT<GameSettingCollection> fPersuasionBaseValueMinDisposition("fPersuasionBaseValueMinDispostion", 0.4f);
}   // namespace f4m_142a31c30

// @f4 0x142a31c90
// `dynamic initializer for 'fPersuasionBaseValueMinSelect''   gameplayformulas.cpp:209
namespace f4m_142a31ca0 {
// src: PC_PDB_2019 0x142a31ca0: fPersuasionBaseValueMinSelect. One definition, two functions: its dynamic initializer 0x142a31ca0 and its atexit
// destructor 0x142ba2d70.
SettingT<GameSettingCollection> fPersuasionBaseValueMinSelect("fPersuasionBaseValueMinSelect", 0.0f);
}   // namespace f4m_142a31ca0

// @f4 0x142a31d00
// `dynamic initializer for 'fPersuasionBaseValueShape''   gameplayformulas.cpp:199
namespace f4m_142a31d10 {
// src: PC_PDB_2019 0x142a31d10: fPersuasionBaseValueShape. One definition, two functions: its dynamic initializer 0x142a31d10 and its atexit
// destructor 0x142ba2db0.
SettingT<GameSettingCollection> fPersuasionBaseValueShape("fPersuasionBaseValueShape", 14.5f);
}   // namespace f4m_142a31d10

// @f4 0x142a31d70
// `dynamic initializer for 'fPersuasionMaxDisposition''   gameplayformulas.cpp:196
namespace f4m_142a31d80 {
// src: PC_PDB_2019 0x142a31d80: fPersuasionMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31d80 and its atexit
// destructor 0x142ba2df0.
SettingT<GameSettingCollection> fPersuasionMaxDisposition("fPersuasionMaxDisposition", 50.0f);
}   // namespace f4m_142a31d80

// @f4 0x142a31de0
// `dynamic initializer for 'fPersuasionMaxInput''   gameplayformulas.cpp:225
namespace f4m_142a31df0 {
// src: PC_PDB_2019 0x142a31df0: fPersuasionMaxInput. One definition, two functions: its dynamic initializer 0x142a31df0 and its atexit
// destructor 0x142ba2e30.
SettingT<GameSettingCollection> fPersuasionMaxInput("fPersuasionMaxInput", 100.0f);
}   // namespace f4m_142a31df0

// @f4 0x142a31e50
// `dynamic initializer for 'fPersuasionMaxSelect''   gameplayformulas.cpp:213
namespace f4m_142a31e60 {
// src: PC_PDB_2019 0x142a31e60: fPersuasionMaxSelect. One definition, two functions: its dynamic initializer 0x142a31e60 and its atexit
// destructor 0x142ba2e70.
SettingT<GameSettingCollection> fPersuasionMaxSelect("fPersuasionMaxSelect", 100.0f);
}   // namespace f4m_142a31e60

// @f4 0x142a31ec0
// `dynamic initializer for 'fPersuasionMinDisposition''   gameplayformulas.cpp:195
namespace f4m_142a31ed0 {
// src: PC_PDB_2019 0x142a31ed0: fPersuasionMinDisposition. One definition, two functions: its dynamic initializer 0x142a31ed0 and its atexit
// destructor 0x142ba2eb0.
SettingT<GameSettingCollection> fPersuasionMinDisposition("fPersuasionMinDispostion", 5.0f);
}   // namespace f4m_142a31ed0

// @f4 0x142a31f30
// `dynamic initializer for 'fPersuasionMinInput''   gameplayformulas.cpp:226
namespace f4m_142a31f40 {
// src: PC_PDB_2019 0x142a31f40: fPersuasionMinInput. One definition, two functions: its dynamic initializer 0x142a31f40 and its atexit
// destructor 0x142ba2ef0.
SettingT<GameSettingCollection> fPersuasionMinInput("fPersuasionMinInput", 0.0f);
}   // namespace f4m_142a31f40

// @f4 0x142a31fa0
// `dynamic initializer for 'fPersuasionMinPercentCircle''   gameplayformulas.cpp:228
namespace f4m_142a31fb0 {
// src: PC_PDB_2019 0x142a31fb0: fPersuasionMinPercentCircle. One definition, two functions: its dynamic initializer 0x142a31fb0 and its atexit
// destructor 0x142ba2f30.
SettingT<GameSettingCollection> fPersuasionMinPercentCircle("fPersuasionMinPercentCircle", 25.0f);
}   // namespace f4m_142a31fb0

// @f4 0x142a32010
// `dynamic initializer for 'fPersuasionMinSelect''   gameplayformulas.cpp:212
namespace f4m_142a32020 {
// src: PC_PDB_2019 0x142a32020: fPersuasionMinSelect. One definition, two functions: its dynamic initializer 0x142a32020 and its atexit
// destructor 0x142ba2f70.
SettingT<GameSettingCollection> fPersuasionMinSelect("fPersuasionMinSelect", 0.0f);
}   // namespace f4m_142a32020

// @f4 0x142a32080
// `dynamic initializer for 'fPersuasionShape''   gameplayformulas.cpp:194
namespace f4m_142a32090 {
// src: PC_PDB_2019 0x142a32090: fPersuasionShape. One definition, two functions: its dynamic initializer 0x142a32090 and its atexit
// destructor 0x142ba2fb0.
SettingT<GameSettingCollection> fPersuasionShape("fPersuasionShape", 10.0f);
}   // namespace f4m_142a32090

// @f4 0x142a320f0
// `dynamic initializer for 'fPickpocketSkillUsesCurve''   gameplayformulas.cpp:1714
namespace f4m_142a32100 {
// src: PC_PDB_2019 0x142a32100: fPickpocketSkillUsesCurve. One definition, two functions: its dynamic initializer 0x142a32100 and its atexit
// destructor 0x142ba2ff0.
SettingT<GameSettingCollection> fPickpocketSkillUsesCurve("fPickpocketSkillUsesCurve", 1.0f);
}   // namespace f4m_142a32100

// @f4 0x142a32160
// `dynamic initializer for 'fPlayerDetectActorValue''   gameplayformulas.cpp:507
namespace f4m_142a32170 {
// src: PC_PDB_2019 0x142a32170: fPlayerDetectActorValue. One definition, two functions: its dynamic initializer 0x142a32170 and its atexit
// destructor 0x142ba3030.
SettingT<GameSettingCollection> fPlayerDetectActorValue("fPlayerDetectActorValue", -35.0f);
}   // namespace f4m_142a32170

// @f4 0x142a321d0
// `dynamic initializer for 'fPlayerDropDistance''   gameplayformulas.cpp:389
namespace f4m_142a321e0 {
// src: PC_PDB_2019 0x142a321e0: fPlayerDropDistance. One definition, two functions: its dynamic initializer 0x142a321e0 and its atexit
// destructor 0x142ba3070.
SettingT<GameSettingCollection> fPlayerDropDistance("fPlayerDropDistance", 100.0f);
}   // namespace f4m_142a321e0

// @f4 0x142a32240
// `dynamic initializer for 'fPlayerFireWeaponEvent''   gameplayformulas.cpp:464
namespace f4m_142a32250 {
// src: PC_PDB_2019 0x142a32250: fPlayerFireWeaponEvent. One definition, two functions: its dynamic initializer 0x142a32250 and its atexit
// destructor 0x142ba30b0.
SettingT<GameSettingCollection> fPlayerFireWeaponEvent("fPlayerFireWeaponEvent", 10.0f);
}   // namespace f4m_142a32250

// @f4 0x142a322b0
// `dynamic initializer for 'fPlayerFlyingMountMaxPitch''   gameplayformulas.cpp:397
namespace f4m_142a322c0 {
// src: PC_PDB_2019 0x142a322c0: fPlayerFlyingMountMaxPitch. One definition, two functions: its dynamic initializer 0x142a322c0 and its atexit
// destructor 0x142ba30f0.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxPitch("fPlayerFlyingMountMaxPitch", 30.0f);
}   // namespace f4m_142a322c0

// @f4 0x142a32320
// `dynamic initializer for 'fPlayerFlyingMountMaxRoll''   gameplayformulas.cpp:398
namespace f4m_142a32330 {
// src: PC_PDB_2019 0x142a32330: fPlayerFlyingMountMaxRoll. One definition, two functions: its dynamic initializer 0x142a32330 and its atexit
// destructor 0x142ba3130.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxRoll("fPlayerFlyingMountMaxRoll", 45.0f);
}   // namespace f4m_142a32330

// @f4 0x142a32390
// `dynamic initializer for 'fPlayerHealthHeartbeatFast''   gameplayformulas.cpp:322
namespace f4m_142a323a0 {
// src: PC_PDB_2019 0x142a323a0: fPlayerHealthHeartbeatFast. One definition, two functions: its dynamic initializer 0x142a323a0 and its atexit
// destructor 0x142ba3170.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast("fPlayerHealthHeartbeatFast", 0.1f);
}   // namespace f4m_142a323a0

// @f4 0x142a32400
// `dynamic initializer for 'fPlayerHealthHeartbeatSlow''   gameplayformulas.cpp:321
namespace f4m_142a32410 {
// src: PC_PDB_2019 0x142a32410: fPlayerHealthHeartbeatSlow. One definition, two functions: its dynamic initializer 0x142a32410 and its atexit
// destructor 0x142ba31b0.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow("fPlayerHealthHeartbeatSlow", 0.2f);
}   // namespace f4m_142a32410

// @f4 0x142a32470
// `dynamic initializer for 'fPlayerMaxBlockResistance''   gameplayformulas.cpp:387
namespace f4m_142a32480 {
// src: PC_PDB_2019 0x142a32480: fPlayerMaxBlockResistance. One definition, two functions: its dynamic initializer 0x142a32480 and its atexit
// destructor 0x142ba31f0.
SettingT<GameSettingCollection> fPlayerMaxBlockResistance("fPlayerMaxBlockResistance", 100.0f);
}   // namespace f4m_142a32480

// @f4 0x142a324e0
// `dynamic initializer for 'fPotionGoldValueMult''   gameplayformulas.cpp:259
namespace f4m_142a324f0 {
// src: PC_PDB_2019 0x142a324f0: fPotionGoldValueMult. One definition, two functions: its dynamic initializer 0x142a324f0 and its atexit
// destructor 0x142ba3230.
SettingT<GameSettingCollection> fPotionGoldValueMult("fPotionGoldValueMult", 1.0f);
}   // namespace f4m_142a324f0

// @f4 0x142a32550
// `dynamic initializer for 'fPotionMortPestleMult''   gameplayformulas.cpp:241
namespace f4m_142a32560 {
// src: PC_PDB_2019 0x142a32560: fPotionMortPestleMult. One definition, two functions: its dynamic initializer 0x142a32560 and its atexit
// destructor 0x142ba3270.
SettingT<GameSettingCollection> fPotionMortPestleMult("fPotionMortPestleMult", 0.25f);
}   // namespace f4m_142a32560

// @f4 0x142a325c0
// `dynamic initializer for 'fPotionT1AleDurMult''   gameplayformulas.cpp:250
namespace f4m_142a325d0 {
// src: PC_PDB_2019 0x142a325d0: fPotionT1AleDurMult. One definition, two functions: its dynamic initializer 0x142a325d0 and its atexit
// destructor 0x142ba32b0.
SettingT<GameSettingCollection> fPotionT1AleDurMult("fPotionT1AleDurMult", -0.01f);
}   // namespace f4m_142a325d0

// @f4 0x142a32630
// `dynamic initializer for 'fPotionT1AleMagMult''   gameplayformulas.cpp:249
namespace f4m_142a32640 {
// src: PC_PDB_2019 0x142a32640: fPotionT1AleMagMult. One definition, two functions: its dynamic initializer 0x142a32640 and its atexit
// destructor 0x142ba32f0.
SettingT<GameSettingCollection> fPotionT1AleMagMult("fPotionT1AleMagMult", -0.01f);
}   // namespace f4m_142a32640

// @f4 0x142a326a0
// `dynamic initializer for 'fPotionT1CalDurMult''   gameplayformulas.cpp:247
namespace f4m_142a326b0 {
// src: PC_PDB_2019 0x142a326b0: fPotionT1CalDurMult. One definition, two functions: its dynamic initializer 0x142a326b0 and its atexit
// destructor 0x142ba3330.
SettingT<GameSettingCollection> fPotionT1CalDurMult("fPotionT1CalDurMult", 0.0025f);
}   // namespace f4m_142a326b0

// @f4 0x142a32710
// `dynamic initializer for 'fPotionT1CalMagMult''   gameplayformulas.cpp:246
namespace f4m_142a32720 {
// src: PC_PDB_2019 0x142a32720: fPotionT1CalMagMult. One definition, two functions: its dynamic initializer 0x142a32720 and its atexit
// destructor 0x142ba3370.
SettingT<GameSettingCollection> fPotionT1CalMagMult("fPotionT1CalMagMult", 0.0035f);
}   // namespace f4m_142a32720

// @f4 0x142a32780
// `dynamic initializer for 'fPotionT1MagMult''   gameplayformulas.cpp:242
namespace f4m_142a32790 {
// src: PC_PDB_2019 0x142a32790: fPotionT1MagMult. One definition, two functions: its dynamic initializer 0x142a32790 and its atexit
// destructor 0x142ba33b0.
SettingT<GameSettingCollection> fPotionT1MagMult("fPotionT1MagMult", 2.5f);
}   // namespace f4m_142a32790

// @f4 0x142a327f0
// `dynamic initializer for 'fPotionT1RetDurMult''   gameplayformulas.cpp:244
namespace f4m_142a32800 {
// src: PC_PDB_2019 0x142a32800: fPotionT1RetDurMult. One definition, two functions: its dynamic initializer 0x142a32800 and its atexit
// destructor 0x142ba33f0.
SettingT<GameSettingCollection> fPotionT1RetDurMult("fPotionT1RetDurMult", 0.003f);
}   // namespace f4m_142a32800

// @f4 0x142a32860
// `dynamic initializer for 'fPotionT1RetMagMult''   gameplayformulas.cpp:243
namespace f4m_142a32870 {
// src: PC_PDB_2019 0x142a32870: fPotionT1RetMagMult. One definition, two functions: its dynamic initializer 0x142a32870 and its atexit
// destructor 0x142ba3430.
SettingT<GameSettingCollection> fPotionT1RetMagMult("fPotionT1RetMagMult", 0.005f);
}   // namespace f4m_142a32870

// @f4 0x142a328d0
// `dynamic initializer for 'fPotionT2AleDurMult''   gameplayformulas.cpp:254
namespace f4m_142a328e0 {
// src: PC_PDB_2019 0x142a328e0: fPotionT2AleDurMult. One definition, two functions: its dynamic initializer 0x142a328e0 and its atexit
// destructor 0x142ba3470.
SettingT<GameSettingCollection> fPotionT2AleDurMult("fPotionT2AleDurMult", -0.02f);
}   // namespace f4m_142a328e0

// @f4 0x142a32940
// `dynamic initializer for 'fPotionT2CalDurMult''   gameplayformulas.cpp:253
namespace f4m_142a32950 {
// src: PC_PDB_2019 0x142a32950: fPotionT2CalDurMult. One definition, two functions: its dynamic initializer 0x142a32950 and its atexit
// destructor 0x142ba34b0.
SettingT<GameSettingCollection> fPotionT2CalDurMult("fPotionT2CalDurMult", 0.0025f);
}   // namespace f4m_142a32950

// @f4 0x142a329b0
// `dynamic initializer for 'fPotionT2RetDurMult''   gameplayformulas.cpp:252
namespace f4m_142a329c0 {
// src: PC_PDB_2019 0x142a329c0: fPotionT2RetDurMult. One definition, two functions: its dynamic initializer 0x142a329c0 and its atexit
// destructor 0x142ba34f0.
SettingT<GameSettingCollection> fPotionT2RetDurMult("fPotionT2RetDurMult", 0.0035f);
}   // namespace f4m_142a329c0

// @f4 0x142a32a20
// `dynamic initializer for 'fPotionT3AleMagMult''   gameplayformulas.cpp:258
namespace f4m_142a32a30 {
// src: PC_PDB_2019 0x142a32a30: fPotionT3AleMagMult. One definition, two functions: its dynamic initializer 0x142a32a30 and its atexit
// destructor 0x142ba3530.
SettingT<GameSettingCollection> fPotionT3AleMagMult("fPotionT3AleMagMult", -0.01f);
}   // namespace f4m_142a32a30

// @f4 0x142a32a90
// `dynamic initializer for 'fPotionT3CalMagMult''   gameplayformulas.cpp:257
namespace f4m_142a32aa0 {
// src: PC_PDB_2019 0x142a32aa0: fPotionT3CalMagMult. One definition, two functions: its dynamic initializer 0x142a32aa0 and its atexit
// destructor 0x142ba3570.
SettingT<GameSettingCollection> fPotionT3CalMagMult("fPotionT3CalMagMult", 0.003f);
}   // namespace f4m_142a32aa0

// @f4 0x142a32b00
// `dynamic initializer for 'fPotionT3RetMagMult''   gameplayformulas.cpp:256
namespace f4m_142a32b10 {
// src: PC_PDB_2019 0x142a32b10: fPotionT3RetMagMult. One definition, two functions: its dynamic initializer 0x142a32b10 and its atexit
// destructor 0x142ba35b0.
SettingT<GameSettingCollection> fPotionT3RetMagMult("fPotionT3RetMagMult", 0.005f);
}   // namespace f4m_142a32b10

// @f4 0x142a32cc0
// `dynamic initializer for 'fPowerArmorPowerDrainPerActionPoint''   gameplayformulas.cpp:555
namespace f4m_142a32cd0 {
// src: PC_PDB_2019 0x142a32cd0: fPowerArmorPowerDrainPerActionPoint. One definition, two functions: its dynamic initializer 0x142a32cd0 and its atexit
// destructor 0x142ba36b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerActionPoint("fPowerArmorPowerDrainPerActionPoint", 0.5f);
}   // namespace f4m_142a32cd0

// @f4 0x142a32d30
// `dynamic initializer for 'fPowerArmorPowerDrainPerImpactLand''   gameplayformulas.cpp:559
namespace f4m_142a32d40 {
// src: PC_PDB_2019 0x142a32d40: fPowerArmorPowerDrainPerImpactLand. One definition, two functions: its dynamic initializer 0x142a32d40 and its atexit
// destructor 0x142ba36f0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerImpactLand("fPowerArmorPowerDrainPerImpactLand", 10.0f);
}   // namespace f4m_142a32d40

// @f4 0x142a32da0
// `dynamic initializer for 'fPowerArmorPowerDrainPerJump''   gameplayformulas.cpp:558
namespace f4m_142a32db0 {
// src: PC_PDB_2019 0x142a32db0: fPowerArmorPowerDrainPerJump. One definition, two functions: its dynamic initializer 0x142a32db0 and its atexit
// destructor 0x142ba3730.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerJump("fPowerArmorPowerDrainPerJump", 5.0f);
}   // namespace f4m_142a32db0

// @f4 0x142a32e10
// `dynamic initializer for 'fPowerArmorPowerDrainPerMeleeAttack''   gameplayformulas.cpp:557
namespace f4m_142a32e20 {
// src: PC_PDB_2019 0x142a32e20: fPowerArmorPowerDrainPerMeleeAttack. One definition, two functions: its dynamic initializer 0x142a32e20 and its atexit
// destructor 0x142ba3770.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerMeleeAttack("fPowerArmorPowerDrainPerMeleeAttack", 5.0f);
}   // namespace f4m_142a32e20

// @f4 0x142a32e80
// `dynamic initializer for 'fPowerArmorPowerDrainPerSecondRunning''   gameplayformulas.cpp:556
namespace f4m_142a32e90 {
// src: PC_PDB_2019 0x142a32e90: fPowerArmorPowerDrainPerSecondRunning. One definition, two functions: its dynamic initializer 0x142a32e90 and its atexit
// destructor 0x142ba37b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning("fPowerArmorPowerDrainPerSecondRunning", 0.5f);
}   // namespace f4m_142a32e90

// @f4 0x142a32ef0
// `dynamic initializer for 'fReFocusOnDialogueActor''   gameplayformulas.cpp:463
namespace f4m_142a32f00 {
// src: PC_PDB_2019 0x142a32f00: fReFocusOnDialogueActor. One definition, two functions: its dynamic initializer 0x142a32f00 and its atexit
// destructor 0x142ba37f0.
SettingT<GameSettingCollection> fReFocusOnDialogueActor("fReFocusOnDialogueActor", 1.0f);
}   // namespace f4m_142a32f00

// @f4 0x142a32f60
// `dynamic initializer for 'fRechargeGoldMult''   gameplayformulas.cpp:239
namespace f4m_142a32f70 {
// src: PC_PDB_2019 0x142a32f70: fRechargeGoldMult. One definition, two functions: its dynamic initializer 0x142a32f70 and its atexit
// destructor 0x142ba3830.
SettingT<GameSettingCollection> fRechargeGoldMult("fRechargeGoldMult", 2.0f);
}   // namespace f4m_142a32f70

// @f4 0x142a32fd0
// `dynamic initializer for 'fRemoveExcessDeadComplexTime''   gameplayformulas.cpp:403
namespace f4m_142a32fe0 {
// src: PC_PDB_2019 0x142a32fe0: fRemoveExcessDeadComplexTime. One definition, two functions: its dynamic initializer 0x142a32fe0 and its atexit
// destructor 0x142ba3870.
SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime("fRemoveExcessComplexDeadTime", 2.5f);
}   // namespace f4m_142a32fe0

// @f4 0x142a33040
// `dynamic initializer for 'fRemoveExcessDeadTime''   gameplayformulas.cpp:400
namespace f4m_142a33050 {
// src: PC_PDB_2019 0x142a33050: fRemoveExcessDeadTime. One definition, two functions: its dynamic initializer 0x142a33050 and its atexit
// destructor 0x142ba38b0.
SettingT<GameSettingCollection> fRemoveExcessDeadTime("fRemoveExcessDeadTime", 10.0f);
}   // namespace f4m_142a33050

// @f4 0x142a330b0
// `dynamic initializer for 'fRepairMax''   gameplayformulas.cpp:232
namespace f4m_142a330c0 {
// src: PC_PDB_2019 0x142a330c0: fRepairMax. One definition, two functions: its dynamic initializer 0x142a330c0 and its atexit
// destructor 0x142ba38f0.
SettingT<GameSettingCollection> fRepairMax("fRepairMax", 2.0f);
}   // namespace f4m_142a330c0

// @f4 0x142a33120
// `dynamic initializer for 'fRepairMin''   gameplayformulas.cpp:231
namespace f4m_142a33130 {
// src: PC_PDB_2019 0x142a33130: fRepairMin. One definition, two functions: its dynamic initializer 0x142a33130 and its atexit
// destructor 0x142ba3930.
SettingT<GameSettingCollection> fRepairMin("fRepairMin", 0.5f);
}   // namespace f4m_142a33130

// @f4 0x142a33190
// `dynamic initializer for 'fRepairScavengeMult''   gameplayformulas.cpp:233
namespace f4m_142a331a0 {
// src: PC_PDB_2019 0x142a331a0: fRepairScavengeMult. One definition, two functions: its dynamic initializer 0x142a331a0 and its atexit
// destructor 0x142ba3970.
SettingT<GameSettingCollection> fRepairScavengeMult("fRepairScavengeMult", 0.05f);
}   // namespace f4m_142a331a0

// @f4 0x142a33200
// `dynamic initializer for 'fRepairSkillBase''   gameplayformulas.cpp:234
namespace f4m_142a33210 {
// src: PC_PDB_2019 0x142a33210: fRepairSkillBase. One definition, two functions: its dynamic initializer 0x142a33210 and its atexit
// destructor 0x142ba39b0.
SettingT<GameSettingCollection> fRepairSkillBase("fRepairSkillBase", 4.0f);
}   // namespace f4m_142a33210

// @f4 0x142a33270
// `dynamic initializer for 'fRepairSkillMax''   gameplayformulas.cpp:235
namespace f4m_142a33280 {
// src: PC_PDB_2019 0x142a33280: fRepairSkillMax. One definition, two functions: its dynamic initializer 0x142a33280 and its atexit
// destructor 0x142ba39f0.
SettingT<GameSettingCollection> fRepairSkillMax("fRepairSkillMax", 9.0f);
}   // namespace f4m_142a33280

// @f4 0x142a332e0
// `dynamic initializer for 'fRumbleBlockStrength''   gameplayformulas.cpp:343
namespace f4m_142a332f0 {
// src: PC_PDB_2019 0x142a332f0: fRumbleBlockStrength. One definition, two functions: its dynamic initializer 0x142a332f0 and its atexit
// destructor 0x142ba3a30.
SettingT<GameSettingCollection> fRumbleBlockStrength("fRumbleBlockStrength", 0.5f);
}   // namespace f4m_142a332f0

// @f4 0x142a33350
// `dynamic initializer for 'fRumbleBlockTime''   gameplayformulas.cpp:342
namespace f4m_142a33360 {
// src: PC_PDB_2019 0x142a33360: fRumbleBlockTime. One definition, two functions: its dynamic initializer 0x142a33360 and its atexit
// destructor 0x142ba3a70.
SettingT<GameSettingCollection> fRumbleBlockTime("fRumbleBlockTime", 0.3f);
}   // namespace f4m_142a33360

// @f4 0x142a333c0
// `dynamic initializer for 'fRumbleHitBlockedStrength''   gameplayformulas.cpp:346
namespace f4m_142a333d0 {
// src: PC_PDB_2019 0x142a333d0: fRumbleHitBlockedStrength. One definition, two functions: its dynamic initializer 0x142a333d0 and its atexit
// destructor 0x142ba3ab0.
SettingT<GameSettingCollection> fRumbleHitBlockedStrength("fRumbleHitBlockedStrength", 1.0f);
}   // namespace f4m_142a333d0

// @f4 0x142a33430
// `dynamic initializer for 'fRumbleHitBlockedTime''   gameplayformulas.cpp:345
namespace f4m_142a33440 {
// src: PC_PDB_2019 0x142a33440: fRumbleHitBlockedTime. One definition, two functions: its dynamic initializer 0x142a33440 and its atexit
// destructor 0x142ba3af0.
SettingT<GameSettingCollection> fRumbleHitBlockedTime("fRumbleHitBlockedTime", 0.3f);
}   // namespace f4m_142a33440

// @f4 0x142a334a0
// `dynamic initializer for 'fRumbleHitStrength''   gameplayformulas.cpp:349
namespace f4m_142a334b0 {
// src: PC_PDB_2019 0x142a334b0: fRumbleHitStrength. One definition, two functions: its dynamic initializer 0x142a334b0 and its atexit
// destructor 0x142ba3b30.
SettingT<GameSettingCollection> fRumbleHitStrength("fRumbleHitStrength", 0.5f);
}   // namespace f4m_142a334b0

// @f4 0x142a33510
// `dynamic initializer for 'fRumbleHitTime''   gameplayformulas.cpp:348
namespace f4m_142a33520 {
// src: PC_PDB_2019 0x142a33520: fRumbleHitTime. One definition, two functions: its dynamic initializer 0x142a33520 and its atexit
// destructor 0x142ba3b70.
SettingT<GameSettingCollection> fRumbleHitTime("fRumbleHitTime", 0.3f);
}   // namespace f4m_142a33520

// @f4 0x142a33580
// `dynamic initializer for 'fRumblePainStrength''   gameplayformulas.cpp:337
namespace f4m_142a33590 {
// src: PC_PDB_2019 0x142a33590: fRumblePainStrength. One definition, two functions: its dynamic initializer 0x142a33590 and its atexit
// destructor 0x142ba3bb0.
SettingT<GameSettingCollection> fRumblePainStrength("fRumblePainStrength", 0.75f);
}   // namespace f4m_142a33590

// @f4 0x142a335f0
// `dynamic initializer for 'fRumblePainTime''   gameplayformulas.cpp:336
namespace f4m_142a33600 {
// src: PC_PDB_2019 0x142a33600: fRumblePainTime. One definition, two functions: its dynamic initializer 0x142a33600 and its atexit
// destructor 0x142ba3bf0.
SettingT<GameSettingCollection> fRumblePainTime("fRumblePainTime", 0.5f);
}   // namespace f4m_142a33600

// @f4 0x142a33660
// `dynamic initializer for 'fRumbleShakeRadiusMult''   gameplayformulas.cpp:351
namespace f4m_142a33670 {
// src: PC_PDB_2019 0x142a33670: fRumbleShakeRadiusMult. One definition, two functions: its dynamic initializer 0x142a33670 and its atexit
// destructor 0x142ba3c30.
SettingT<GameSettingCollection> fRumbleShakeRadiusMult("fRumbleShakeRadiusMult", 1.0f);
}   // namespace f4m_142a33670

// @f4 0x142a336d0
// `dynamic initializer for 'fRumbleShakeTimeMult''   gameplayformulas.cpp:352
namespace f4m_142a336e0 {
// src: PC_PDB_2019 0x142a336e0: fRumbleShakeTimeMult. One definition, two functions: its dynamic initializer 0x142a336e0 and its atexit
// destructor 0x142ba3c70.
SettingT<GameSettingCollection> fRumbleShakeTimeMult("fRumbleShakeTimeMult", 1.0f);
}   // namespace f4m_142a336e0

// @f4 0x142a33740
// `dynamic initializer for 'fRumbleStruckStrength''   gameplayformulas.cpp:340
namespace f4m_142a33750 {
// src: PC_PDB_2019 0x142a33750: fRumbleStruckStrength. One definition, two functions: its dynamic initializer 0x142a33750 and its atexit
// destructor 0x142ba3cb0.
SettingT<GameSettingCollection> fRumbleStruckStrength("fRumbleStruckStrength", 0.75f);
}   // namespace f4m_142a33750

// @f4 0x142a337b0
// `dynamic initializer for 'fRumbleStruckTime''   gameplayformulas.cpp:339
namespace f4m_142a337c0 {
// src: PC_PDB_2019 0x142a337c0: fRumbleStruckTime. One definition, two functions: its dynamic initializer 0x142a337c0 and its atexit
// destructor 0x142ba3cf0.
SettingT<GameSettingCollection> fRumbleStruckTime("fRumbleStruckTime", 0.3f);
}   // namespace f4m_142a337c0

// @f4 0x142a33820
// `dynamic initializer for 'fSayOncePerDayInfoTimer''   gameplayformulas.cpp:489
namespace f4m_142a33830 {
// src: PC_PDB_2019 0x142a33830: fSayOncePerDayInfoTimer. One definition, two functions: its dynamic initializer 0x142a33830 and its atexit
// destructor 0x142ba3d30.
SettingT<GameSettingCollection> fSayOncePerDayInfoTimer("fSayOncePerDayInfoTimer", 12.0f);
}   // namespace f4m_142a33830

// @f4 0x142a33890
// `dynamic initializer for 'fShouldersUnderwaterThreshold''   gameplayformulas.cpp:52
namespace f4m_142a338a0 {
// src: PC_PDB_2019 0x142a338a0: fShouldersUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a338a0 and its atexit
// destructor 0x142ba3d70.
SettingT<GameSettingCollection> fShouldersUnderwaterThreshold("fShouldersUnderwaterThreshold", 0.7f);
}   // namespace f4m_142a338a0

// @f4 0x142a33900
// `dynamic initializer for 'fSkillUsageLockPickAverage''   gameplayformulas.cpp:1408
namespace f4m_142a33910 {
// src: PC_PDB_2019 0x142a33910: fSkillUsageLockPickAverage. One definition, two functions: its dynamic initializer 0x142a33910 and its atexit
// destructor 0x142ba3db0.
SettingT<GameSettingCollection> fSkillUsageLockPickAverage("fSkillUsageLockPickAverage", 3.0f);
}   // namespace f4m_142a33910

// @f4 0x142a33970
// `dynamic initializer for 'fSkillUsageLockPickBroken''   gameplayformulas.cpp:1439
namespace f4m_142a33980 {
// src: PC_PDB_2019 0x142a33980: fSkillUsageLockPickBroken. One definition, two functions: its dynamic initializer 0x142a33980 and its atexit
// destructor 0x142ba3df0.
SettingT<GameSettingCollection> fSkillUsageLockPickBroken("fSkillUsageLockPickBroken", 1.0f);
}   // namespace f4m_142a33980

// @f4 0x142a339e0
// `dynamic initializer for 'fSkillUsageLockPickEasy''   gameplayformulas.cpp:1407
namespace f4m_142a339f0 {
// src: PC_PDB_2019 0x142a339f0: fSkillUsageLockPickEasy. One definition, two functions: its dynamic initializer 0x142a339f0 and its atexit
// destructor 0x142ba3e30.
SettingT<GameSettingCollection> fSkillUsageLockPickEasy("fSkillUsageLockPickEasy", 2.0f);
}   // namespace f4m_142a339f0

// @f4 0x142a33a50
// `dynamic initializer for 'fSkillUsageLockPickHard''   gameplayformulas.cpp:1409
namespace f4m_142a33a60 {
// src: PC_PDB_2019 0x142a33a60: fSkillUsageLockPickHard. One definition, two functions: its dynamic initializer 0x142a33a60 and its atexit
// destructor 0x142ba3e70.
SettingT<GameSettingCollection> fSkillUsageLockPickHard("fSkillUsageLockPickHard", 4.0f);
}   // namespace f4m_142a33a60

// @f4 0x142a33ac0
// `dynamic initializer for 'fSkillUsageLockPickVeryHard''   gameplayformulas.cpp:1410
namespace f4m_142a33ad0 {
// src: PC_PDB_2019 0x142a33ad0: fSkillUsageLockPickVeryHard. One definition, two functions: its dynamic initializer 0x142a33ad0 and its atexit
// destructor 0x142ba3eb0.
SettingT<GameSettingCollection> fSkillUsageLockPickVeryHard("fSkillUsageLockPickVeryHard", 5.0f);
}   // namespace f4m_142a33ad0

// @f4 0x142a33b30
// `dynamic initializer for 'fSkillUsageRechargeMult''   gameplayformulas.cpp:1545
namespace f4m_142a33b40 {
// src: PC_PDB_2019 0x142a33b40: fSkillUsageRechargeMult. One definition, two functions: its dynamic initializer 0x142a33b40 and its atexit
// destructor 0x142ba3ef0.
SettingT<GameSettingCollection> fSkillUsageRechargeMult("fSkillUsageRechargeMult", 1.0f);
}   // namespace f4m_142a33b40

// @f4 0x142a33ba0
// `dynamic initializer for 'fSkillUsageSneakHidden''   gameplayformulas.cpp:1524
namespace f4m_142a33bb0 {
// src: PC_PDB_2019 0x142a33bb0: fSkillUsageSneakHidden. One definition, two functions: its dynamic initializer 0x142a33bb0 and its atexit
// destructor 0x142ba3f30.
SettingT<GameSettingCollection> fSkillUsageSneakHidden("fSkillUsageSneakHidden", 2.5f);
}   // namespace f4m_142a33bb0

// @f4 0x142a33c10
// `dynamic initializer for 'fSkillUsageSneakPerSecond''   gameplayformulas.cpp:1523
namespace f4m_142a33c20 {
// src: PC_PDB_2019 0x142a33c20: fSkillUsageSneakPerSecond. One definition, two functions: its dynamic initializer 0x142a33c20 and its atexit
// destructor 0x142ba3f70.
SettingT<GameSettingCollection> fSkillUsageSneakPerSecond("fSkillUsageSneakPerSecond", 0.5f);
}   // namespace f4m_142a33c20

// @f4 0x142a33c80
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a33c90 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a33c90

// @f4 0x142a33ca0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a33cb0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a33cb0

// @f4 0x142a33cc0
// `dynamic initializer for 'fSmithingArmorMax''   gameplayformulas.cpp:1637
namespace f4m_142a33cd0 {
// src: PC_PDB_2019 0x142a33cd0: fSmithingArmorMax. One definition, two functions: its dynamic initializer 0x142a33cd0 and its atexit
// destructor 0x142ba3fb0.
SettingT<GameSettingCollection> fSmithingArmorMax("fSmithingArmorMax", 10.0f);
}   // namespace f4m_142a33cd0

// @f4 0x142a33d30
// `dynamic initializer for 'fSmithingWeaponMax''   gameplayformulas.cpp:1623
namespace f4m_142a33d40 {
// src: PC_PDB_2019 0x142a33d40: fSmithingWeaponMax. One definition, two functions: its dynamic initializer 0x142a33d40 and its atexit
// destructor 0x142ba3ff0.
SettingT<GameSettingCollection> fSmithingWeaponMax("fSmithingWeaponMax", 10.0f);
}   // namespace f4m_142a33d40

// @f4 0x142a33da0
// `dynamic initializer for 'fSpeechCraftBase''   gameplayformulas.cpp:186
namespace f4m_142a33db0 {
// src: PC_PDB_2019 0x142a33db0: fSpeechCraftBase. One definition, two functions: its dynamic initializer 0x142a33db0 and its atexit
// destructor 0x142ba4030.
SettingT<GameSettingCollection> fSpeechCraftBase("fSpeechCraftBase", 100.0f);
}   // namespace f4m_142a33db0

// @f4 0x142a33e10
// `dynamic initializer for 'fSpeechCraftMult''   gameplayformulas.cpp:187
namespace f4m_142a33e20 {
// src: PC_PDB_2019 0x142a33e20: fSpeechCraftMult. One definition, two functions: its dynamic initializer 0x142a33e20 and its atexit
// destructor 0x142ba4070.
SettingT<GameSettingCollection> fSpeechCraftMult("fSpeechCraftMult", 1.0f);
}   // namespace f4m_142a33e20

// @f4 0x142a33e80
// `dynamic initializer for 'fSplashScale1''   gameplayformulas.cpp:289
namespace f4m_142a33e90 {
// src: PC_PDB_2019 0x142a33e90: fSplashScale1. One definition, two functions: its dynamic initializer 0x142a33e90 and its atexit
// destructor 0x142ba40b0.
SettingT<GameSettingCollection> fSplashScale1("fSplashScale1", 1.0f);
}   // namespace f4m_142a33e90

// @f4 0x142a33ef0
// `dynamic initializer for 'fSplashScale2''   gameplayformulas.cpp:290
namespace f4m_142a33f00 {
// src: PC_PDB_2019 0x142a33f00: fSplashScale2. One definition, two functions: its dynamic initializer 0x142a33f00 and its atexit
// destructor 0x142ba40f0.
SettingT<GameSettingCollection> fSplashScale2("fSplashScale2", 0.75f);
}   // namespace f4m_142a33f00

// @f4 0x142a33f60
// `dynamic initializer for 'fSplashScale3''   gameplayformulas.cpp:291
namespace f4m_142a33f70 {
// src: PC_PDB_2019 0x142a33f70: fSplashScale3. One definition, two functions: its dynamic initializer 0x142a33f70 and its atexit
// destructor 0x142ba4130.
SettingT<GameSettingCollection> fSplashScale3("fSplashScale3", 0.4f);
}   // namespace f4m_142a33f70

// @f4 0x142a33fd0
// `dynamic initializer for 'fSplashSoundHeavy''   gameplayformulas.cpp:282
namespace f4m_142a33fe0 {
// src: PC_PDB_2019 0x142a33fe0: fSplashSoundHeavy. One definition, two functions: its dynamic initializer 0x142a33fe0 and its atexit
// destructor 0x142ba4170.
SettingT<GameSettingCollection> fSplashSoundHeavy("fSplashSoundHeavy", 50.0f);
}   // namespace f4m_142a33fe0

// @f4 0x142a34040
// `dynamic initializer for 'fSplashSoundLight''   gameplayformulas.cpp:284
namespace f4m_142a34050 {
// src: PC_PDB_2019 0x142a34050: fSplashSoundLight. One definition, two functions: its dynamic initializer 0x142a34050 and its atexit
// destructor 0x142ba41b0.
SettingT<GameSettingCollection> fSplashSoundLight("fSplashSoundLight", 5.0f);
}   // namespace f4m_142a34050

// @f4 0x142a340b0
// `dynamic initializer for 'fSplashSoundMedium''   gameplayformulas.cpp:283
namespace f4m_142a340c0 {
// src: PC_PDB_2019 0x142a340c0: fSplashSoundMedium. One definition, two functions: its dynamic initializer 0x142a340c0 and its atexit
// destructor 0x142ba41f0.
SettingT<GameSettingCollection> fSplashSoundMedium("fSplashSoundMedium", 25.0f);
}   // namespace f4m_142a340c0

// @f4 0x142a34120
// `dynamic initializer for 'fSplashSoundOutMult''   gameplayformulas.cpp:287
namespace f4m_142a34130 {
// src: PC_PDB_2019 0x142a34130: fSplashSoundOutMult. One definition, two functions: its dynamic initializer 0x142a34130 and its atexit
// destructor 0x142ba4230.
SettingT<GameSettingCollection> fSplashSoundOutMult("fSplashSoundOutMult", 0.5f);
}   // namespace f4m_142a34130

// @f4 0x142a34190
// `dynamic initializer for 'fSplashSoundTimer''   gameplayformulas.cpp:285
namespace f4m_142a341a0 {
// src: PC_PDB_2019 0x142a341a0: fSplashSoundTimer. One definition, two functions: its dynamic initializer 0x142a341a0 and its atexit
// destructor 0x142ba4270.
SettingT<GameSettingCollection> fSplashSoundTimer("fSplashSoundTimer", 0.25f);
}   // namespace f4m_142a341a0

// @f4 0x142a34200
// `dynamic initializer for 'fSplashSoundVelocityMult''   gameplayformulas.cpp:286
namespace f4m_142a34210 {
// src: PC_PDB_2019 0x142a34210: fSplashSoundVelocityMult. One definition, two functions: its dynamic initializer 0x142a34210 and its atexit
// destructor 0x142ba42b0.
SettingT<GameSettingCollection> fSplashSoundVelocityMult("fSplashSoundVelocityMult", 0.05f);
}   // namespace f4m_142a34210

// @f4 0x142a34270
// `dynamic initializer for 'fSprintActionPointsDrainMult''   gameplayformulas.cpp:89
namespace f4m_142a34280 {
// src: PC_PDB_2019 0x142a34280: fSprintActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a34280 and its atexit
// destructor 0x142ba42f0.
SettingT<GameSettingCollection> fSprintActionPointsDrainMult("fSprintActionPointsDrainMult", 15.0f);
}   // namespace f4m_142a34280

// @f4 0x142a342e0
// `dynamic initializer for 'fSprintActionPointsEndBase''   gameplayformulas.cpp:1698
namespace f4m_142a342f0 {
// src: PC_PDB_2019 0x142a342f0: fSprintActionPointsEndBase. One definition, two functions: its dynamic initializer 0x142a342f0 and its atexit
// destructor 0x142ba4330.
SettingT<GameSettingCollection> fSprintActionPointsEndBase("fSprintActionPointsEndBase", 1.0f);
}   // namespace f4m_142a342f0

// @f4 0x142a34350
// `dynamic initializer for 'fSprintActionPointsEndMult''   gameplayformulas.cpp:1699
namespace f4m_142a34360 {
// src: PC_PDB_2019 0x142a34360: fSprintActionPointsEndMult. One definition, two functions: its dynamic initializer 0x142a34360 and its atexit
// destructor 0x142ba4370.
SettingT<GameSettingCollection> fSprintActionPointsEndMult("fSprintActionPointsEndMult", 0.0f);
}   // namespace f4m_142a34360

// @f4 0x142a343c0
// `dynamic initializer for 'fSprintActionPointsWeightBase''   gameplayformulas.cpp:1696
namespace f4m_142a343d0 {
// src: PC_PDB_2019 0x142a343d0: fSprintActionPointsWeightBase. One definition, two functions: its dynamic initializer 0x142a343d0 and its atexit
// destructor 0x142ba43b0.
SettingT<GameSettingCollection> fSprintActionPointsWeightBase("fSprintActionPointsWeightBase", 1.0f);
}   // namespace f4m_142a343d0

// @f4 0x142a34430
// `dynamic initializer for 'fSprintActionPointsWeightMult''   gameplayformulas.cpp:1697
namespace f4m_142a34440 {
// src: PC_PDB_2019 0x142a34440: fSprintActionPointsWeightMult. One definition, two functions: its dynamic initializer 0x142a34440 and its atexit
// destructor 0x142ba43f0.
SettingT<GameSettingCollection> fSprintActionPointsWeightMult("fSprintActionPointsWeightMult", 0.0f);
}   // namespace f4m_142a34440

// @f4 0x142a344a0
// `dynamic initializer for 'fSprintBatteryDrainRate''   gameplayformulas.cpp:535
namespace f4m_142a344b0 {
// src: PC_PDB_2019 0x142a344b0: fSprintBatteryDrainRate. One definition, two functions: its dynamic initializer 0x142a344b0 and its atexit
// destructor 0x142ba4430.
SettingT<GameSettingCollection> fSprintBatteryDrainRate("fSprintBatteryDrainRate", 15.0f);
}   // namespace f4m_142a344b0

// @f4 0x142a34510
// `dynamic initializer for 'fSprintEncumbranceMult''   gameplayformulas.cpp:671
namespace f4m_142a34520 {
// src: PC_PDB_2019 0x142a34520: fSprintEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a34520 and its atexit
// destructor 0x142ba4470.
SettingT<GameSettingCollection> fSprintEncumbranceMult("fSprintEncumbranceMult", 1.0f);
}   // namespace f4m_142a34520

// @f4 0x142a34580
// `dynamic initializer for 'fStatsHealthLevelMult''   gameplayformulas.cpp:121
namespace f4m_142a34590 {
// src: PC_PDB_2019 0x142a34590: fStatsHealthLevelMult. One definition, two functions: its dynamic initializer 0x142a34590 and its atexit
// destructor 0x142ba44b0.
SettingT<GameSettingCollection> fStatsHealthLevelMult("fStatsHealthLevelMult", 0.1f);
}   // namespace f4m_142a34590

// @f4 0x142a345f0
// `dynamic initializer for 'fStatsHealthStartMult''   gameplayformulas.cpp:120
namespace f4m_142a34600 {
// src: PC_PDB_2019 0x142a34600: fStatsHealthStartMult. One definition, two functions: its dynamic initializer 0x142a34600 and its atexit
// destructor 0x142ba44f0.
SettingT<GameSettingCollection> fStatsHealthStartMult("fStatsHealthStartMult", 0.5f);
}   // namespace f4m_142a34600

// @f4 0x142a34660
// `dynamic initializer for 'fSubmergedAngularDamping''   gameplayformulas.cpp:280
namespace f4m_142a34670 {
// src: PC_PDB_2019 0x142a34670: fSubmergedAngularDamping. One definition, two functions: its dynamic initializer 0x142a34670 and its atexit
// destructor 0x142ba4530.
SettingT<GameSettingCollection> fSubmergedAngularDamping("fSubmergedAngularDamping", 0.75f);
}   // namespace f4m_142a34670

// @f4 0x142a346d0
// `dynamic initializer for 'fSubmergedLODDistance''   gameplayformulas.cpp:276
namespace f4m_142a346e0 {
// src: PC_PDB_2019 0x142a346e0: fSubmergedLODDistance. One definition, two functions: its dynamic initializer 0x142a346e0 and its atexit
// destructor 0x142ba4570.
SettingT<GameSettingCollection> fSubmergedLODDistance("fSubmergedLODDistance", 384.0f);
}   // namespace f4m_142a346e0

// @f4 0x142a34740
// `dynamic initializer for 'fSubmergedLinearDampingH''   gameplayformulas.cpp:278
namespace f4m_142a34750 {
// src: PC_PDB_2019 0x142a34750: fSubmergedLinearDampingH. One definition, two functions: its dynamic initializer 0x142a34750 and its atexit
// destructor 0x142ba45b0.
SettingT<GameSettingCollection> fSubmergedLinearDampingH("fSubmergedLinearDampingH", 2.0f);
}   // namespace f4m_142a34750

// @f4 0x142a347b0
// `dynamic initializer for 'fSubmergedLinearDampingV''   gameplayformulas.cpp:279
namespace f4m_142a347c0 {
// src: PC_PDB_2019 0x142a347c0: fSubmergedLinearDampingV. One definition, two functions: its dynamic initializer 0x142a347c0 and its atexit
// destructor 0x142ba45f0.
SettingT<GameSettingCollection> fSubmergedLinearDampingV("fSubmergedLinearDampingV", 4.0f);
}   // namespace f4m_142a347c0

// @f4 0x142a34820
// `dynamic initializer for 'fSubmergedMaxSpeed''   gameplayformulas.cpp:275
namespace f4m_142a34830 {
// src: PC_PDB_2019 0x142a34830: fSubmergedMaxSpeed. One definition, two functions: its dynamic initializer 0x142a34830 and its atexit
// destructor 0x142ba4630.
SettingT<GameSettingCollection> fSubmergedMaxSpeed("fSubmergedMaxSpeed", 2.0f);
}   // namespace f4m_142a34830

// @f4 0x142a34890
// `dynamic initializer for 'fSubmergedMaxWaterDistance''   gameplayformulas.cpp:277
namespace f4m_142a348a0 {
// src: PC_PDB_2019 0x142a348a0: fSubmergedMaxWaterDistance. One definition, two functions: its dynamic initializer 0x142a348a0 and its atexit
// destructor 0x142ba4670.
SettingT<GameSettingCollection> fSubmergedMaxWaterDistance("fSubmergedMaxWaterDistance", 48.0f);
}   // namespace f4m_142a348a0

// @f4 0x142a34900
// `dynamic initializer for 'fSweetSpotAverage''   gameplayformulas.cpp:1454
namespace f4m_142a34910 {
// src: PC_PDB_2019 0x142a34910: fSweetSpotAverage. One definition, two functions: its dynamic initializer 0x142a34910 and its atexit
// destructor 0x142ba46b0.
SettingT<GameSettingCollection> fSweetSpotAverage("fSweetSpotAverage", 8.0f);
}   // namespace f4m_142a34910

// @f4 0x142a34970
// `dynamic initializer for 'fSweetSpotEasy''   gameplayformulas.cpp:1453
namespace f4m_142a34980 {
// src: PC_PDB_2019 0x142a34980: fSweetSpotEasy. One definition, two functions: its dynamic initializer 0x142a34980 and its atexit
// destructor 0x142ba46f0.
SettingT<GameSettingCollection> fSweetSpotEasy("fSweetSpotEasy", 17.0f);
}   // namespace f4m_142a34980

// @f4 0x142a349e0
// `dynamic initializer for 'fSweetSpotHard''   gameplayformulas.cpp:1455
namespace f4m_142a349f0 {
// src: PC_PDB_2019 0x142a349f0: fSweetSpotHard. One definition, two functions: its dynamic initializer 0x142a349f0 and its atexit
// destructor 0x142ba4730.
SettingT<GameSettingCollection> fSweetSpotHard("fSweetSpotHard", 5.0f);
}   // namespace f4m_142a349f0

// @f4 0x142a34a50
// `dynamic initializer for 'fSweetSpotVeryHard''   gameplayformulas.cpp:1456
namespace f4m_142a34a60 {
// src: PC_PDB_2019 0x142a34a60: fSweetSpotVeryHard. One definition, two functions: its dynamic initializer 0x142a34a60 and its atexit
// destructor 0x142ba4770.
SettingT<GameSettingCollection> fSweetSpotVeryHard("fSweetSpotVeryHard", 3.0f);
}   // namespace f4m_142a34a60

// @f4 0x142a34ac0
// `dynamic initializer for 'fTimerForPlayerFurnitureEnter''   gameplayformulas.cpp:526
namespace f4m_142a34ad0 {
// src: PC_PDB_2019 0x142a34ad0: fTimerForPlayerFurnitureEnter. One definition, two functions: its dynamic initializer 0x142a34ad0 and its atexit
// destructor 0x142ba47b0.
SettingT<GameSettingCollection> fTimerForPlayerFurnitureEnter("fTimerForPlayerFurnitureEnter", 3.0f);
}   // namespace f4m_142a34ad0

// @f4 0x142a34b30
// `dynamic initializer for 'fTorchEvaluationTimer''   gameplayformulas.cpp:263
namespace f4m_142a34b40 {
// src: PC_PDB_2019 0x142a34b40: fTorchEvaluationTimer. One definition, two functions: its dynamic initializer 0x142a34b40 and its atexit
// destructor 0x142ba47f0.
SettingT<GameSettingCollection> fTorchEvaluationTimer("fTorchEvaluationTimer", 5.0f);
}   // namespace f4m_142a34b40

// @f4 0x142a34ba0
// `dynamic initializer for 'fTorchLightLevelInterior''   gameplayformulas.cpp:130
namespace f4m_142a34bb0 {
// src: PC_PDB_2019 0x142a34bb0: fTorchLightLevelInterior. One definition, two functions: its dynamic initializer 0x142a34bb0 and its atexit
// destructor 0x142ba4830.
SettingT<GameSettingCollection> fTorchLightLevelInterior("fTorchLightLevelInterior", 40.0f);
}   // namespace f4m_142a34bb0

// @f4 0x142a34c10
// `dynamic initializer for 'fTorchLightLevelMorning''   gameplayformulas.cpp:128
namespace f4m_142a34c20 {
// src: PC_PDB_2019 0x142a34c20: fTorchLightLevelMorning. One definition, two functions: its dynamic initializer 0x142a34c20 and its atexit
// destructor 0x142ba4870.
SettingT<GameSettingCollection> fTorchLightLevelMorning("fTorchLightLevelMorning", 0.6f);
}   // namespace f4m_142a34c20

// @f4 0x142a34c80
// `dynamic initializer for 'fTorchLightLevelNight''   gameplayformulas.cpp:129
namespace f4m_142a34c90 {
// src: PC_PDB_2019 0x142a34c90: fTorchLightLevelNight. One definition, two functions: its dynamic initializer 0x142a34c90 and its atexit
// destructor 0x142ba48b0.
SettingT<GameSettingCollection> fTorchLightLevelNight("fTorchLightLevelNight", 1.2f);
}   // namespace f4m_142a34c90

// @f4 0x142a34cf0
// `dynamic initializer for 'fTrainingBaseCost''   gameplayformulas.cpp:523
namespace f4m_142a34d00 {
// src: PC_PDB_2019 0x142a34d00: fTrainingBaseCost. One definition, two functions: its dynamic initializer 0x142a34d00 and its atexit
// destructor 0x142ba48f0.
SettingT<GameSettingCollection> fTrainingBaseCost("fTrainingBaseCost", 50.0f);
}   // namespace f4m_142a34d00

// @f4 0x142a34d60
// `dynamic initializer for 'fTrainingMultCost''   gameplayformulas.cpp:524
namespace f4m_142a34d70 {
// src: PC_PDB_2019 0x142a34d70: fTrainingMultCost. One definition, two functions: its dynamic initializer 0x142a34d70 and its atexit
// destructor 0x142ba4930.
SettingT<GameSettingCollection> fTrainingMultCost("fTrainingMultCost", 2.0f);
}   // namespace f4m_142a34d70

// @f4 0x142a34dd0
// `dynamic initializer for 'fTryTalkAnimationTimer''   gameplayformulas.cpp:537
namespace f4m_142a34de0 {
// src: PC_PDB_2019 0x142a34de0: fTryTalkAnimationTimer. One definition, two functions: its dynamic initializer 0x142a34de0 and its atexit
// destructor 0x142ba4970.
SettingT<GameSettingCollection> fTryTalkAnimationTimer("fTryTalkAnimationTimer", 3.0f);
}   // namespace f4m_142a34de0

// @f4 0x142a34e40
// `dynamic initializer for 'fVATSCriticalChargeBase''   gameplayformulas.cpp:1723
namespace f4m_142a34e50 {
// src: PC_PDB_2019 0x142a34e50: fVATSCriticalChargeBase. One definition, two functions: its dynamic initializer 0x142a34e50 and its atexit
// destructor 0x142ba49b0.
SettingT<GameSettingCollection> fVATSCriticalChargeBase("fVATSCriticalChargeBase", 5.0f);
}   // namespace f4m_142a34e50

// @f4 0x142a34eb0
// `dynamic initializer for 'fVATSCriticalChargeBonusMult''   gameplayformulas.cpp:1724
namespace f4m_142a34ec0 {
// src: PC_PDB_2019 0x142a34ec0: fVATSCriticalChargeBonusMult. One definition, two functions: its dynamic initializer 0x142a34ec0 and its atexit
// destructor 0x142ba49f0.
SettingT<GameSettingCollection> fVATSCriticalChargeBonusMult("fVATSCriticalChargeBonusMult", 1.0f);
}   // namespace f4m_142a34ec0

// @f4 0x142a34f20
// `dynamic initializer for 'fVATSCriticalChargeMult''   gameplayformulas.cpp:1722
namespace f4m_142a34f30 {
// src: PC_PDB_2019 0x142a34f30: fVATSCriticalChargeMult. One definition, two functions: its dynamic initializer 0x142a34f30 and its atexit
// destructor 0x142ba4a30.
SettingT<GameSettingCollection> fVATSCriticalChargeMult("fVATSCriticalChargeMult", 1.5f);
}   // namespace f4m_142a34f30

// @f4 0x142a34f90
// `dynamic initializer for 'fVATSSmartCameraCheckHeightMin''   gameplayformulas.cpp:504
namespace f4m_142a34fa0 {
// src: PC_PDB_2019 0x142a34fa0: fVATSSmartCameraCheckHeightMin. One definition, two functions: its dynamic initializer 0x142a34fa0 and its atexit
// destructor 0x142ba4a70.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightMin("fVATSSmartCameraCheckHeightMin", 60.0f);
}   // namespace f4m_142a34fa0

// @f4 0x142a35000
// `dynamic initializer for 'fVATSSmartCameraCheckHeightOffset''   gameplayformulas.cpp:503
namespace f4m_142a35010 {
// src: PC_PDB_2019 0x142a35010: fVATSSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a35010 and its atexit
// destructor 0x142ba4ab0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightOffset("fVATSSmartCameraCheckHeightOffset", -30.0f);
}   // namespace f4m_142a35010

// @f4 0x142a35070
// `dynamic initializer for 'fVATSSmartCameraCheckStepCount''   gameplayformulas.cpp:502
namespace f4m_142a35080 {
// src: PC_PDB_2019 0x142a35080: fVATSSmartCameraCheckStepCount. One definition, two functions: its dynamic initializer 0x142a35080 and its atexit
// destructor 0x142ba4af0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepCount("fVATSSmartCameraCheckStepCount", 5.0f);
}   // namespace f4m_142a35080

// @f4 0x142a350e0
// `dynamic initializer for 'fVATSSmartCameraCheckStepDistance''   gameplayformulas.cpp:501
namespace f4m_142a350f0 {
// src: PC_PDB_2019 0x142a350f0: fVATSSmartCameraCheckStepDistance. One definition, two functions: its dynamic initializer 0x142a350f0 and its atexit
// destructor 0x142ba4b30.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepDistance("fVATSSmartCameraCheckStepDistance", 128.0f);
}   // namespace f4m_142a350f0

// @f4 0x142a35150
// `dynamic initializer for 'fValueofItemForNoOwnership''   gameplayformulas.cpp:49
namespace f4m_142a35160 {
// src: PC_PDB_2019 0x142a35160: fValueofItemForNoOwnership. One definition, two functions: its dynamic initializer 0x142a35160 and its atexit
// destructor 0x142ba4b70.
SettingT<GameSettingCollection> fValueofItemForNoOwnership("fValueofItemForNoOwnership", 45.0f);
}   // namespace f4m_142a35160

// @f4 0x142a351c0
// `dynamic initializer for 'fXPDeathRewardHealthThreshold''   gameplayformulas.cpp:1282
namespace f4m_142a351d0 {
// src: PC_PDB_2019 0x142a351d0: fXPDeathRewardHealthThreshold. One definition, two functions: its dynamic initializer 0x142a351d0 and its atexit
// destructor 0x142ba4bb0.
SettingT<GameSettingCollection> fXPDeathRewardHealthThreshold("fXPDeathRewardHealthThreshold", 0.75f);
}   // namespace f4m_142a351d0

// @f4 0x142a35230
// `dynamic initializer for 'fZKeyComplexHelperMinDistance''   gameplayformulas.cpp:483
namespace f4m_142a35240 {
// src: PC_PDB_2019 0x142a35240: fZKeyComplexHelperMinDistance. One definition, two functions: its dynamic initializer 0x142a35240 and its atexit
// destructor 0x142ba4bf0.
SettingT<GameSettingCollection> fZKeyComplexHelperMinDistance("fZKeyComplexHelperMinDistance", 6.0f);
}   // namespace f4m_142a35240

// @f4 0x142a352a0
// `dynamic initializer for 'fZKeyComplexHelperScale''   gameplayformulas.cpp:484
namespace f4m_142a352b0 {
// src: PC_PDB_2019 0x142a352b0: fZKeyComplexHelperScale. One definition, two functions: its dynamic initializer 0x142a352b0 and its atexit
// destructor 0x142ba4c30.
SettingT<GameSettingCollection> fZKeyComplexHelperScale("fZKeyComplexHelperScale", 2.0f);
}   // namespace f4m_142a352b0

// @f4 0x142a35310
// `dynamic initializer for 'fZKeyComplexHelperWeightMax''   gameplayformulas.cpp:485
namespace f4m_142a35320 {
// src: PC_PDB_2019 0x142a35320: fZKeyComplexHelperWeightMax. One definition, two functions: its dynamic initializer 0x142a35320 and its atexit
// destructor 0x142ba4c70.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMax("fZKeyComplexHelperWeightMax", 100.0f);
}   // namespace f4m_142a35320

// @f4 0x142a35380
// `dynamic initializer for 'fZKeyComplexHelperWeightMin''   gameplayformulas.cpp:486
namespace f4m_142a35390 {
// src: PC_PDB_2019 0x142a35390: fZKeyComplexHelperWeightMin. One definition, two functions: its dynamic initializer 0x142a35390 and its atexit
// destructor 0x142ba4cb0.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMin("fZKeyComplexHelperWeightMin", 0.0f);
}   // namespace f4m_142a35390

// @f4 0x142a353f0
// `dynamic initializer for 'fZKeyHeavyWeight''   gameplayformulas.cpp:487
namespace f4m_142a35400 {
// src: PC_PDB_2019 0x142a35400: fZKeyHeavyWeight. One definition, two functions: its dynamic initializer 0x142a35400 and its atexit
// destructor 0x142ba4cf0.
SettingT<GameSettingCollection> fZKeyHeavyWeight("fZKeyHeavyWeight", 75.0f);
}   // namespace f4m_142a35400

// @f4 0x142a35460
// `dynamic initializer for 'fZKeyMaxContactDistance''   gameplayformulas.cpp:482
namespace f4m_142a35470 {
// src: PC_PDB_2019 0x142a35470: fZKeyMaxContactDistance. One definition, two functions: its dynamic initializer 0x142a35470 and its atexit
// destructor 0x142ba4d30.
SettingT<GameSettingCollection> fZKeyMaxContactDistance("fZKeyMaxContactDistance", 10.0f);
}   // namespace f4m_142a35470

// @f4 0x142a354d0
// `dynamic initializer for 'fZKeyMaxContactMassRatio''   gameplayformulas.cpp:481
namespace f4m_142a354e0 {
// src: PC_PDB_2019 0x142a354e0: fZKeyMaxContactMassRatio. One definition, two functions: its dynamic initializer 0x142a354e0 and its atexit
// destructor 0x142ba4d70.
SettingT<GameSettingCollection> fZKeyMaxContactMassRatio("fZKeyMaxContactMassRatio", 4.0f);
}   // namespace f4m_142a354e0

// @f4 0x142a35540
// `dynamic initializer for 'fZKeyMaxForce''   gameplayformulas.cpp:476
namespace f4m_142a35550 {
// src: PC_PDB_2019 0x142a35550: fZKeyMaxForce. One definition, two functions: its dynamic initializer 0x142a35550 and its atexit
// destructor 0x142ba4db0.
SettingT<GameSettingCollection> fZKeyMaxForce("fZKeyMaxForce", 250.0f);
}   // namespace f4m_142a35550

// @f4 0x142a355b0
// `dynamic initializer for 'fZKeyMaxForceScaleHigh''   gameplayformulas.cpp:477
namespace f4m_142a355c0 {
// src: PC_PDB_2019 0x142a355c0: fZKeyMaxForceScaleHigh. One definition, two functions: its dynamic initializer 0x142a355c0 and its atexit
// destructor 0x142ba4df0.
SettingT<GameSettingCollection> fZKeyMaxForceScaleHigh("fZKeyMaxForceScaleHigh", 1.0f);
}   // namespace f4m_142a355c0

// @f4 0x142a35620
// `dynamic initializer for 'fZKeyMaxForceScaleLow''   gameplayformulas.cpp:478
namespace f4m_142a35630 {
// src: PC_PDB_2019 0x142a35630: fZKeyMaxForceScaleLow. One definition, two functions: its dynamic initializer 0x142a35630 and its atexit
// destructor 0x142ba4e30.
SettingT<GameSettingCollection> fZKeyMaxForceScaleLow("fZKeyMaxForceScaleLow", 0.2f);
}   // namespace f4m_142a35630

// @f4 0x142a35690
// `dynamic initializer for 'fZKeyMaxForceWeightHigh''   gameplayformulas.cpp:479
namespace f4m_142a356a0 {
// src: PC_PDB_2019 0x142a356a0: fZKeyMaxForceWeightHigh. One definition, two functions: its dynamic initializer 0x142a356a0 and its atexit
// destructor 0x142ba4e70.
SettingT<GameSettingCollection> fZKeyMaxForceWeightHigh("fZKeyMaxForceWeightHigh", 300.0f);
}   // namespace f4m_142a356a0

// @f4 0x142a35700
// `dynamic initializer for 'fZKeyMaxForceWeightLow''   gameplayformulas.cpp:480
namespace f4m_142a35710 {
// src: PC_PDB_2019 0x142a35710: fZKeyMaxForceWeightLow. One definition, two functions: its dynamic initializer 0x142a35710 and its atexit
// destructor 0x142ba4eb0.
SettingT<GameSettingCollection> fZKeyMaxForceWeightLow("fZKeyMaxForceWeightLow", 0.0f);
}   // namespace f4m_142a35710

// @f4 0x142a35770
// `dynamic initializer for 'fZKeyObjectDamping''   gameplayformulas.cpp:475
namespace f4m_142a35780 {
// src: PC_PDB_2019 0x142a35780: fZKeyObjectDamping. One definition, two functions: its dynamic initializer 0x142a35780 and its atexit
// destructor 0x142ba4ef0.
SettingT<GameSettingCollection> fZKeyObjectDamping("fZKeyObjectDamping", 0.75f);
}   // namespace f4m_142a35780

// @f4 0x142a357e0
// `dynamic initializer for 'fZKeySpringDamping''   gameplayformulas.cpp:473
namespace f4m_142a357f0 {
// src: PC_PDB_2019 0x142a357f0: fZKeySpringDamping. One definition, two functions: its dynamic initializer 0x142a357f0 and its atexit
// destructor 0x142ba4f30.
SettingT<GameSettingCollection> fZKeySpringDamping("fZKeySpringDamping", 0.5f);
}   // namespace f4m_142a357f0

// @f4 0x142a35850
// `dynamic initializer for 'fZKeySpringElasticity''   gameplayformulas.cpp:474
namespace f4m_142a35860 {
// src: PC_PDB_2019 0x142a35860: fZKeySpringElasticity. One definition, two functions: its dynamic initializer 0x142a35860 and its atexit
// destructor 0x142ba4f70.
SettingT<GameSettingCollection> fZKeySpringElasticity("fZKeySpringElasticity", 0.2f);
}   // namespace f4m_142a35860

// @f4 0x142a358c0
// nsCalculateItemValue::`dynamic initializer for 'hBarterRef''   gameplayformulas.cpp:1657
namespace f4m_142a358d0 {
extern int BSUntypedPointerHandle_hNull;
extern int nsCalculateItemValue_hBarterRef;

void nsCalculateItemValue_init_hBarterRef()
{
	nsCalculateItemValue_hBarterRef = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_142a358d0

// @f4 0x142a358d0
// `dynamic initializer for 'iActivatePickLength''   gameplayformulas.cpp:390
namespace f4m_142a358e0 {
// src: PC_PDB_2019 0x142a358e0: iActivatePickLength. One definition, two functions: its dynamic initializer 0x142a358e0 and its atexit
// destructor 0x142ba4fb0.
SettingT<GameSettingCollection> iActivatePickLength("iActivatePickLength", 150);
}   // namespace f4m_142a358e0

// @f4 0x142a35930
// `dynamic initializer for 'iActorLuckSkillBase''   gameplayformulas.cpp:38
namespace f4m_142a35940 {
// src: PC_PDB_2019 0x142a35940: iActorLuckSkillBase. One definition, two functions: its dynamic initializer 0x142a35940 and its atexit
// destructor 0x142ba4ff0.
SettingT<GameSettingCollection> iActorLuckSkillBase("iActorLuckSkillBase", -20);
}   // namespace f4m_142a35940

// @f4 0x142a35990
// `dynamic initializer for 'iArmorBaseSkill''   gameplayformulas.cpp:42
namespace f4m_142a359a0 {
// src: PC_PDB_2019 0x142a359a0: iArmorBaseSkill. One definition, two functions: its dynamic initializer 0x142a359a0 and its atexit
// destructor 0x142ba5030.
SettingT<GameSettingCollection> iArmorBaseSkill("iArmorBaseSkill", 50);
}   // namespace f4m_142a359a0

// @f4 0x142a359f0
// `dynamic initializer for 'iClassAcrobat''   gameplayformulas.cpp:354
namespace f4m_142a35a00 {
// src: PC_PDB_2019 0x142a35a00: iClassAcrobat. One definition, two functions: its dynamic initializer 0x142a35a00 and its atexit
// destructor 0x142ba5070.
SettingT<GameSettingCollection> iClassAcrobat("iClassAcrobat", 145320);
}   // namespace f4m_142a35a00

// @f4 0x142a35a50
// `dynamic initializer for 'iClassAgent''   gameplayformulas.cpp:355
namespace f4m_142a35a60 {
// src: PC_PDB_2019 0x142a35a60: iClassAgent. One definition, two functions: its dynamic initializer 0x142a35a60 and its atexit
// destructor 0x142ba50b0.
SettingT<GameSettingCollection> iClassAgent("iClassAgent", 145298);
}   // namespace f4m_142a35a60

// @f4 0x142a35ab0
// `dynamic initializer for 'iClassArcher''   gameplayformulas.cpp:368
namespace f4m_142a35ac0 {
// src: PC_PDB_2019 0x142a35ac0: iClassArcher. One definition, two functions: its dynamic initializer 0x142a35ac0 and its atexit
// destructor 0x142ba50f0.
SettingT<GameSettingCollection> iClassArcher("iClassArcher", 145291);
}   // namespace f4m_142a35ac0

// @f4 0x142a35b10
// `dynamic initializer for 'iClassAssassin''   gameplayformulas.cpp:356
namespace f4m_142a35b20 {
// src: PC_PDB_2019 0x142a35b20: iClassAssassin. One definition, two functions: its dynamic initializer 0x142a35b20 and its atexit
// destructor 0x142ba5130.
SettingT<GameSettingCollection> iClassAssassin("iClassAssassin", 145299);
}   // namespace f4m_142a35b20

// @f4 0x142a35b70
// `dynamic initializer for 'iClassBarbarian''   gameplayformulas.cpp:365
namespace f4m_142a35b80 {
// src: PC_PDB_2019 0x142a35b80: iClassBarbarian. One definition, two functions: its dynamic initializer 0x142a35b80 and its atexit
// destructor 0x142ba5170.
SettingT<GameSettingCollection> iClassBarbarian("iClassBarbarian", 145288);
}   // namespace f4m_142a35b80

// @f4 0x142a35bd0
// `dynamic initializer for 'iClassBard''   gameplayformulas.cpp:361
namespace f4m_142a35be0 {
// src: PC_PDB_2019 0x142a35be0: iClassBard. One definition, two functions: its dynamic initializer 0x142a35be0 and its atexit
// destructor 0x142ba51b0.
SettingT<GameSettingCollection> iClassBard("iClassBard", 116772);
}   // namespace f4m_142a35be0

// @f4 0x142a35c30
// `dynamic initializer for 'iClassBattlemage''   gameplayformulas.cpp:373
namespace f4m_142a35c40 {
// src: PC_PDB_2019 0x142a35c40: iClassBattlemage. One definition, two functions: its dynamic initializer 0x142a35c40 and its atexit
// destructor 0x142ba51f0.
SettingT<GameSettingCollection> iClassBattlemage("iClassBattlemage", 145815);
}   // namespace f4m_142a35c40

// @f4 0x142a35c90
// `dynamic initializer for 'iClassCharactergenClass''   gameplayformulas.cpp:377
namespace f4m_142a35ca0 {
// src: PC_PDB_2019 0x142a35ca0: iClassCharactergenClass. One definition, two functions: its dynamic initializer 0x142a35ca0 and its atexit
// destructor 0x142ba5230.
SettingT<GameSettingCollection> iClassCharactergenClass("iClassCharactergenClass", 143590);
}   // namespace f4m_142a35ca0

// @f4 0x142a35cf0
// `dynamic initializer for 'iClassCrusader''   gameplayformulas.cpp:366
namespace f4m_142a35d00 {
// src: PC_PDB_2019 0x142a35d00: iClassCrusader. One definition, two functions: its dynamic initializer 0x142a35d00 and its atexit
// destructor 0x142ba5270.
SettingT<GameSettingCollection> iClassCrusader("iClassCrusader", 145289);
}   // namespace f4m_142a35d00

// @f4 0x142a35d50
// `dynamic initializer for 'iClassHealer''   gameplayformulas.cpp:359
namespace f4m_142a35d60 {
// src: PC_PDB_2019 0x142a35d60: iClassHealer. One definition, two functions: its dynamic initializer 0x142a35d60 and its atexit
// destructor 0x142ba52b0.
SettingT<GameSettingCollection> iClassHealer("iClassHealer", 2320);
}   // namespace f4m_142a35d60

// @f4 0x142a35db0
// `dynamic initializer for 'iClassKnight''   gameplayformulas.cpp:358
namespace f4m_142a35dc0 {
// src: PC_PDB_2019 0x142a35dc0: iClassKnight. One definition, two functions: its dynamic initializer 0x142a35dc0 and its atexit
// destructor 0x142ba52f0.
SettingT<GameSettingCollection> iClassKnight("iClassKnight", 2102);
}   // namespace f4m_142a35dc0

// @f4 0x142a35e10
// `dynamic initializer for 'iClassMage''   gameplayformulas.cpp:360
namespace f4m_142a35e20 {
// src: PC_PDB_2019 0x142a35e20: iClassMage. One definition, two functions: its dynamic initializer 0x142a35e20 and its atexit
// destructor 0x142ba5330.
SettingT<GameSettingCollection> iClassMage("iClassMage", 67030);
}   // namespace f4m_142a35e20

// @f4 0x142a35e70
// `dynamic initializer for 'iClassMonk''   gameplayformulas.cpp:371
namespace f4m_142a35e80 {
// src: PC_PDB_2019 0x142a35e80: iClassMonk. One definition, two functions: its dynamic initializer 0x142a35e80 and its atexit
// destructor 0x142ba5370.
SettingT<GameSettingCollection> iClassMonk("iClassMonk", 145321);
}   // namespace f4m_142a35e80

// @f4 0x142a35ed0
// `dynamic initializer for 'iClassNightblade''   gameplayformulas.cpp:376
namespace f4m_142a35ee0 {
// src: PC_PDB_2019 0x142a35ee0: iClassNightblade. One definition, two functions: its dynamic initializer 0x142a35ee0 and its atexit
// destructor 0x142ba53b0.
SettingT<GameSettingCollection> iClassNightblade("iClassNightblade", 146440);
}   // namespace f4m_142a35ee0

// @f4 0x142a35f30
// `dynamic initializer for 'iClassPilgrim''   gameplayformulas.cpp:357
namespace f4m_142a35f40 {
// src: PC_PDB_2019 0x142a35f40: iClassPilgrim. One definition, two functions: its dynamic initializer 0x142a35f40 and its atexit
// destructor 0x142ba53f0.
SettingT<GameSettingCollection> iClassPilgrim("iClassPilgrim", 2098);
}   // namespace f4m_142a35f40

// @f4 0x142a35f90
// `dynamic initializer for 'iClassPriest''   gameplayformulas.cpp:363
namespace f4m_142a35fa0 {
// src: PC_PDB_2019 0x142a35fa0: iClassPriest. One definition, two functions: its dynamic initializer 0x142a35fa0 and its atexit
// destructor 0x142ba5430.
SettingT<GameSettingCollection> iClassPriest("iClassPriest", 145285);
}   // namespace f4m_142a35fa0

// @f4 0x142a35ff0
// `dynamic initializer for 'iClassRogue''   gameplayformulas.cpp:369
namespace f4m_142a36000 {
// src: PC_PDB_2019 0x142a36000: iClassRogue. One definition, two functions: its dynamic initializer 0x142a36000 and its atexit
// destructor 0x142ba5470.
SettingT<GameSettingCollection> iClassRogue("iClassRogue", 145292);
}   // namespace f4m_142a36000

// @f4 0x142a36050
// `dynamic initializer for 'iClassScout''   gameplayformulas.cpp:367
namespace f4m_142a36060 {
// src: PC_PDB_2019 0x142a36060: iClassScout. One definition, two functions: its dynamic initializer 0x142a36060 and its atexit
// destructor 0x142ba54b0.
SettingT<GameSettingCollection> iClassScout("iClassScout", 145290);
}   // namespace f4m_142a36060

// @f4 0x142a360b0
// `dynamic initializer for 'iClassSorcerer''   gameplayformulas.cpp:372
namespace f4m_142a360c0 {
// src: PC_PDB_2019 0x142a360c0: iClassSorcerer. One definition, two functions: its dynamic initializer 0x142a360c0 and its atexit
// destructor 0x142ba54f0.
SettingT<GameSettingCollection> iClassSorcerer("iClassSorcerer", 145324);
}   // namespace f4m_142a360c0

// @f4 0x142a36110
// `dynamic initializer for 'iClassSpellsword''   gameplayformulas.cpp:375
namespace f4m_142a36120 {
// src: PC_PDB_2019 0x142a36120: iClassSpellsword. One definition, two functions: its dynamic initializer 0x142a36120 and its atexit
// destructor 0x142ba5530.
SettingT<GameSettingCollection> iClassSpellsword("iClassSpellsword", 146439);
}   // namespace f4m_142a36120

// @f4 0x142a36170
// `dynamic initializer for 'iClassThief''   gameplayformulas.cpp:370
namespace f4m_142a36180 {
// src: PC_PDB_2019 0x142a36180: iClassThief. One definition, two functions: its dynamic initializer 0x142a36180 and its atexit
// destructor 0x142ba5570.
SettingT<GameSettingCollection> iClassThief("iClassThief", 145295);
}   // namespace f4m_142a36180

// @f4 0x142a361d0
// `dynamic initializer for 'iClassWarrior''   gameplayformulas.cpp:364
namespace f4m_142a361e0 {
// src: PC_PDB_2019 0x142a361e0: iClassWarrior. One definition, two functions: its dynamic initializer 0x142a361e0 and its atexit
// destructor 0x142ba55b0.
SettingT<GameSettingCollection> iClassWarrior("iClassWarrior", 145287);
}   // namespace f4m_142a361e0

// @f4 0x142a36230
// `dynamic initializer for 'iClassWitchhunter''   gameplayformulas.cpp:374
namespace f4m_142a36240 {
// src: PC_PDB_2019 0x142a36240: iClassWitchhunter. One definition, two functions: its dynamic initializer 0x142a36240 and its atexit
// destructor 0x142ba55f0.
SettingT<GameSettingCollection> iClassWitchhunter("iClassWitchhunter", 145816);
}   // namespace f4m_142a36240

// @f4 0x142a36290
// `dynamic initializer for 'iCrimeDaysInPrisonMod''   gameplayformulas.cpp:115
namespace f4m_142a362a0 {
// src: PC_PDB_2019 0x142a362a0: iCrimeDaysInPrisonMod. One definition, two functions: its dynamic initializer 0x142a362a0 and its atexit
// destructor 0x142ba5630.
SettingT<GameSettingCollection> iCrimeDaysInPrisonMod("iCrimeDaysInPrisonMod", 100);
}   // namespace f4m_142a362a0

// @f4 0x142a362f0
// `dynamic initializer for 'iCrimeGoldAttack''   gameplayformulas.cpp:99
namespace f4m_142a36300 {
// src: PC_PDB_2019 0x142a36300: iCrimeGoldAttack. One definition, two functions: its dynamic initializer 0x142a36300 and its atexit
// destructor 0x142ba5670.
SettingT<GameSettingCollection> iCrimeGoldAttack("iCrimeGoldAttack", 40);
}   // namespace f4m_142a36300

// @f4 0x142a36350
// `dynamic initializer for 'iCrimeGoldEscape''   gameplayformulas.cpp:106
namespace f4m_142a36360 {
// src: PC_PDB_2019 0x142a36360: iCrimeGoldEscape. One definition, two functions: its dynamic initializer 0x142a36360 and its atexit
// destructor 0x142ba56b0.
SettingT<GameSettingCollection> iCrimeGoldEscape("iCrimeGoldEscape", 100);
}   // namespace f4m_142a36360

// @f4 0x142a363b0
// `dynamic initializer for 'iCrimeGoldMinValue''   gameplayformulas.cpp:105
namespace f4m_142a363c0 {
// src: PC_PDB_2019 0x142a363c0: iCrimeGoldMinValue. One definition, two functions: its dynamic initializer 0x142a363c0 and its atexit
// destructor 0x142ba56f0.
SettingT<GameSettingCollection> iCrimeGoldMinValue("iCrimeGoldMinValue", 10);
}   // namespace f4m_142a363c0

// @f4 0x142a36410
// `dynamic initializer for 'iCrimeGoldMurder''   gameplayformulas.cpp:100
namespace f4m_142a36420 {
// src: PC_PDB_2019 0x142a36420: iCrimeGoldMurder. One definition, two functions: its dynamic initializer 0x142a36420 and its atexit
// destructor 0x142ba5730.
SettingT<GameSettingCollection> iCrimeGoldMurder("iCrimeGoldMurder", 1000);
}   // namespace f4m_142a36420

// @f4 0x142a36470
// `dynamic initializer for 'iCrimeGoldPickpocket''   gameplayformulas.cpp:102
namespace f4m_142a36480 {
// src: PC_PDB_2019 0x142a36480: iCrimeGoldPickpocket. One definition, two functions: its dynamic initializer 0x142a36480 and its atexit
// destructor 0x142ba5770.
SettingT<GameSettingCollection> iCrimeGoldPickpocket("iCrimeGoldPickpocket", 25);
}   // namespace f4m_142a36480

// @f4 0x142a364d0
// `dynamic initializer for 'iCrimeGoldStealHorse''   gameplayformulas.cpp:104
namespace f4m_142a364e0 {
// src: PC_PDB_2019 0x142a364e0: iCrimeGoldStealHorse. One definition, two functions: its dynamic initializer 0x142a364e0 and its atexit
// destructor 0x142ba57b0.
SettingT<GameSettingCollection> iCrimeGoldStealHorse("iCrimeGoldStealHorse", 25);
}   // namespace f4m_142a364e0

// @f4 0x142a36530
// `dynamic initializer for 'iCrimeGoldTrespass''   gameplayformulas.cpp:103
namespace f4m_142a36540 {
// src: PC_PDB_2019 0x142a36540: iCrimeGoldTrespass. One definition, two functions: its dynamic initializer 0x142a36540 and its atexit
// destructor 0x142ba57f0.
SettingT<GameSettingCollection> iCrimeGoldTrespass("iCrimeGoldTrespass", 5);
}   // namespace f4m_142a36540

// @f4 0x142a36590
// `dynamic initializer for 'iCrimeMaxNumberofDaysinJail''   gameplayformulas.cpp:116
namespace f4m_142a365a0 {
// src: PC_PDB_2019 0x142a365a0: iCrimeMaxNumberofDaysinJail. One definition, two functions: its dynamic initializer 0x142a365a0 and its atexit
// destructor 0x142ba5830.
SettingT<GameSettingCollection> iCrimeMaxNumberofDaysinJail("iCrimeMaxNumberofDaysinJail", 7);
}   // namespace f4m_142a365a0

// @f4 0x142a365f0
// `dynamic initializer for 'iCrimeValueAttackValue''   gameplayformulas.cpp:118
namespace f4m_142a36600 {
// src: PC_PDB_2019 0x142a36600: iCrimeValueAttackValue. One definition, two functions: its dynamic initializer 0x142a36600 and its atexit
// destructor 0x142ba5870.
SettingT<GameSettingCollection> iCrimeValueAttackValue("iCrimeValueAttackValue", 100);
}   // namespace f4m_142a36600

// @f4 0x142a36650
// `dynamic initializer for 'iDeathDropWeaponChance''   gameplayformulas.cpp:184
namespace f4m_142a36660 {
// src: PC_PDB_2019 0x142a36660: iDeathDropWeaponChance. One definition, two functions: its dynamic initializer 0x142a36660 and its atexit
// destructor 0x142ba58b0.
SettingT<GameSettingCollection> iDeathDropWeaponChance("iDeathDropWeaponChance", 0);
}   // namespace f4m_142a36660

// @f4 0x142a366b0
// `dynamic initializer for 'iDialogueDispositionFriendValue''   gameplayformulas.cpp:471
namespace f4m_142a366c0 {
// src: PC_PDB_2019 0x142a366c0: iDialogueDispositionFriendValue. One definition, two functions: its dynamic initializer 0x142a366c0 and its atexit
// destructor 0x142ba58f0.
SettingT<GameSettingCollection> iDialogueDispositionFriendValue("iDialogueDispositionFriendValue", 50);
}   // namespace f4m_142a366c0

// @f4 0x142a36710
// `dynamic initializer for 'iFallLegDamageChance''   gameplayformulas.cpp:87
namespace f4m_142a36720 {
// src: PC_PDB_2019 0x142a36720: iFallLegDamageChance. One definition, two functions: its dynamic initializer 0x142a36720 and its atexit
// destructor 0x142ba5930.
SettingT<GameSettingCollection> iFallLegDamageChance("iFallLegDamageChance", 50);
}   // namespace f4m_142a36720

// @f4 0x142a36770
// `dynamic initializer for 'iFlyLandingPreferredSpeed''   gameplayformulas.cpp:395
namespace f4m_142a36780 {
// src: PC_PDB_2019 0x142a36780: iFlyLandingPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a36780 and its atexit
// destructor 0x142ba5970.
SettingT<GameSettingCollection> iFlyLandingPreferredSpeed("iFlyLandingPreferredSpeed", 2);
}   // namespace f4m_142a36780

// @f4 0x142a367d0
// `dynamic initializer for 'iFlyMountedFastTravelPreferredSpeed''   gameplayformulas.cpp:396
namespace f4m_142a367e0 {
// src: PC_PDB_2019 0x142a367e0: iFlyMountedFastTravelPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a367e0 and its atexit
// destructor 0x142ba59b0.
SettingT<GameSettingCollection> iFlyMountedFastTravelPreferredSpeed("iFlyMountedFastTravelPreferredSpeed", 2);
}   // namespace f4m_142a367e0

// @f4 0x142a36830
// `dynamic initializer for 'iGameplayiSpeakingEmotionDeltaChange''   gameplayformulas.cpp:445
namespace f4m_142a36840 {
// src: PC_PDB_2019 0x142a36840: iGameplayiSpeakingEmotionDeltaChange. One definition, two functions: its dynamic initializer 0x142a36840 and its atexit
// destructor 0x142ba59f0.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionDeltaChange("iGameplayiSpeakingEmotionDeltaChange", 10);
}   // namespace f4m_142a36840

// @f4 0x142a36890
// `dynamic initializer for 'iGameplayiSpeakingEmotionListenValue''   gameplayformulas.cpp:446
namespace f4m_142a368a0 {
// src: PC_PDB_2019 0x142a368a0: iGameplayiSpeakingEmotionListenValue. One definition, two functions: its dynamic initializer 0x142a368a0 and its atexit
// destructor 0x142ba5a30.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionListenValue("iGameplayiSpeakingEmotionListenValue", 50);
}   // namespace f4m_142a368a0

// @f4 0x142a368f0
// `dynamic initializer for 'iHackingMaxWords''   gameplayformulas.cpp:1325
namespace f4m_142a36900 {
// src: PC_PDB_2019 0x142a36900: iHackingMaxWords. One definition, two functions: its dynamic initializer 0x142a36900 and its atexit
// destructor 0x142ba5a70.
SettingT<GameSettingCollection> iHackingMaxWords("iHackingMaxWords", 20);
}   // namespace f4m_142a36900

// @f4 0x142a36950
// `dynamic initializer for 'iHackingMinWords''   gameplayformulas.cpp:1324
namespace f4m_142a36960 {
// src: PC_PDB_2019 0x142a36960: iHackingMinWords. One definition, two functions: its dynamic initializer 0x142a36960 and its atexit
// destructor 0x142ba5ab0.
SettingT<GameSettingCollection> iHackingMinWords("iHackingMinWords", 6);
}   // namespace f4m_142a36960

// @f4 0x142a369b0
// `dynamic initializer for 'iHorseTurnDegreesPerSecond''   gameplayformulas.cpp:80
namespace f4m_142a369c0 {
// src: PC_PDB_2019 0x142a369c0: iHorseTurnDegreesPerSecond. One definition, two functions: its dynamic initializer 0x142a369c0 and its atexit
// destructor 0x142ba5af0.
SettingT<GameSettingCollection> iHorseTurnDegreesPerSecond("iHorseTurnDegreesPerSecond", 45);
}   // namespace f4m_142a369c0

// @f4 0x142a36a10
// `dynamic initializer for 'iHorseTurnDegreesRampUpPerSecond''   gameplayformulas.cpp:81
namespace f4m_142a36a20 {
// src: PC_PDB_2019 0x142a36a20: iHorseTurnDegreesRampUpPerSecond. One definition, two functions: its dynamic initializer 0x142a36a20 and its atexit
// destructor 0x142ba5b30.
SettingT<GameSettingCollection> iHorseTurnDegreesRampUpPerSecond("iHorseTurnDegreesRampUpPerSecond", 80);
}   // namespace f4m_142a36a20

// @f4 0x142a36a70
// `dynamic initializer for 'iLowLevelNPCMaxLevel''   gameplayformulas.cpp:317
namespace f4m_142a36a80 {
// src: PC_PDB_2019 0x142a36a80: iLowLevelNPCMaxLevel. One definition, two functions: its dynamic initializer 0x142a36a80 and its atexit
// destructor 0x142ba5b70.
SettingT<GameSettingCollection> iLowLevelNPCMaxLevel("iLowLevelNPCMaxLevel", 3);
}   // namespace f4m_142a36a80

// @f4 0x142a36ad0
// `dynamic initializer for 'iNPCBasePerLevelHealthMult''   gameplayformulas.cpp:318
namespace f4m_142a36ae0 {
// src: PC_PDB_2019 0x142a36ae0: iNPCBasePerLevelHealthMult. One definition, two functions: its dynamic initializer 0x142a36ae0 and its atexit
// destructor 0x142ba5bb0.
SettingT<GameSettingCollection> iNPCBasePerLevelHealthMult("iNPCBasePerLevelHealthMult", 4);
}   // namespace f4m_142a36ae0

// @f4 0x142a36b30
// `dynamic initializer for 'iNumExplosionDecalCDPoint''   gameplayformulas.cpp:425
namespace f4m_142a36b40 {
// src: PC_PDB_2019 0x142a36b40: iNumExplosionDecalCDPoint. One definition, two functions: its dynamic initializer 0x142a36b40 and its atexit
// destructor 0x142ba5bf0.
SettingT<GameSettingCollection> iNumExplosionDecalCDPoint("iNumExplosionDecalCDPoint", 250);
}   // namespace f4m_142a36b40

// @f4 0x142a36b90
// `dynamic initializer for 'iNumberActorsGoThroughLoadDoorInCombat''   gameplayformulas.cpp:385
namespace f4m_142a36ba0 {
// src: PC_PDB_2019 0x142a36ba0: iNumberActorsGoThroughLoadDoorInCombat. One definition, two functions: its dynamic initializer 0x142a36ba0 and its atexit
// destructor 0x142ba5c30.
SettingT<GameSettingCollection> iNumberActorsGoThroughLoadDoorInCombat("iNumberActorsGoThroughLoadDoorInCombat", 2);
}   // namespace f4m_142a36ba0

// @f4 0x142a36bf0
// `dynamic initializer for 'iPCStartSpellSkillLevel''   gameplayformulas.cpp:270
namespace f4m_142a36c00 {
// src: PC_PDB_2019 0x142a36c00: iPCStartSpellSkillLevel. One definition, two functions: its dynamic initializer 0x142a36c00 and its atexit
// destructor 0x142ba5c70.
SettingT<GameSettingCollection> iPCStartSpellSkillLevel("iPCStartSpellSkillLevel", 30);
}   // namespace f4m_142a36c00

// @f4 0x142a36c50
// `dynamic initializer for 'iPerkHeavyArmorJumpSum''   gameplayformulas.cpp:70
namespace f4m_142a36c60 {
// src: PC_PDB_2019 0x142a36c60: iPerkHeavyArmorJumpSum. One definition, two functions: its dynamic initializer 0x142a36c60 and its atexit
// destructor 0x142ba5cb0.
SettingT<GameSettingCollection> iPerkHeavyArmorJumpSum("iPerkHeavyArmorJumpSum", 35);
}   // namespace f4m_142a36c60

// @f4 0x142a36cb0
// `dynamic initializer for 'iPerkHeavyArmorSinkSum''   gameplayformulas.cpp:71
namespace f4m_142a36cc0 {
// src: PC_PDB_2019 0x142a36cc0: iPerkHeavyArmorSinkSum. One definition, two functions: its dynamic initializer 0x142a36cc0 and its atexit
// destructor 0x142ba5cf0.
SettingT<GameSettingCollection> iPerkHeavyArmorSinkSum("iPerkHeavyArmorSinkSum", 35);
}   // namespace f4m_142a36cc0

// @f4 0x142a36d10
// `dynamic initializer for 'iPersuasionAngleMax''   gameplayformulas.cpp:173
namespace f4m_142a36d20 {
// src: PC_PDB_2019 0x142a36d20: iPersuasionAngleMax. One definition, two functions: its dynamic initializer 0x142a36d20 and its atexit
// destructor 0x142ba5d30.
SettingT<GameSettingCollection> iPersuasionAngleMax("iPersuasionAngleMax", 90);
}   // namespace f4m_142a36d20

// @f4 0x142a36d70
// `dynamic initializer for 'iPersuasionAngleMin''   gameplayformulas.cpp:172
namespace f4m_142a36d80 {
// src: PC_PDB_2019 0x142a36d80: iPersuasionAngleMin. One definition, two functions: its dynamic initializer 0x142a36d80 and its atexit
// destructor 0x142ba5d70.
SettingT<GameSettingCollection> iPersuasionAngleMin("iPersuasionAngleMin", 10);
}   // namespace f4m_142a36d80

// @f4 0x142a36dd0
// `dynamic initializer for 'iPersuasionBribeCrime''   gameplayformulas.cpp:221
namespace f4m_142a36de0 {
// src: PC_PDB_2019 0x142a36de0: iPersuasionBribeCrime. One definition, two functions: its dynamic initializer 0x142a36de0 and its atexit
// destructor 0x142ba5db0.
SettingT<GameSettingCollection> iPersuasionBribeCrime("iPersuasionBribeCrime", 90);
}   // namespace f4m_142a36de0

// @f4 0x142a36e30
// `dynamic initializer for 'iPersuasionBribeGold''   gameplayformulas.cpp:174
namespace f4m_142a36e40 {
// src: PC_PDB_2019 0x142a36e40: iPersuasionBribeGold. One definition, two functions: its dynamic initializer 0x142a36e40 and its atexit
// destructor 0x142ba5df0.
SettingT<GameSettingCollection> iPersuasionBribeGold("iPersuasionBribeGold", 10);
}   // namespace f4m_142a36e40

// @f4 0x142a36e90
// `dynamic initializer for 'iPersuasionBribeRefuse''   gameplayformulas.cpp:220
namespace f4m_142a36ea0 {
// src: PC_PDB_2019 0x142a36ea0: iPersuasionBribeRefuse. One definition, two functions: its dynamic initializer 0x142a36ea0 and its atexit
// destructor 0x142ba5e30.
SettingT<GameSettingCollection> iPersuasionBribeRefuse("iPersuasionBribeRefuse", 60);
}   // namespace f4m_142a36ea0

// @f4 0x142a36ef0
// `dynamic initializer for 'iPersuasionBribeScale''   gameplayformulas.cpp:219
namespace f4m_142a36f00 {
// src: PC_PDB_2019 0x142a36f00: iPersuasionBribeScale. One definition, two functions: its dynamic initializer 0x142a36f00 and its atexit
// destructor 0x142ba5e70.
SettingT<GameSettingCollection> iPersuasionBribeScale("iPersuasionBribeScale", 5);
}   // namespace f4m_142a36f00

// @f4 0x142a36f50
// `dynamic initializer for 'iPersuasionDemandDisposition''   gameplayformulas.cpp:181
namespace f4m_142a36f60 {
// src: PC_PDB_2019 0x142a36f60: iPersuasionDemandDisposition. One definition, two functions: its dynamic initializer 0x142a36f60 and its atexit
// destructor 0x142ba5eb0.
SettingT<GameSettingCollection> iPersuasionDemandDisposition("iPersuasionDemandDisposition", -2);
}   // namespace f4m_142a36f60

// @f4 0x142a36fb0
// `dynamic initializer for 'iPersuasionDemandGold''   gameplayformulas.cpp:175
namespace f4m_142a36fc0 {
// src: PC_PDB_2019 0x142a36fc0: iPersuasionDemandGold. One definition, two functions: its dynamic initializer 0x142a36fc0 and its atexit
// destructor 0x142ba5ef0.
SettingT<GameSettingCollection> iPersuasionDemandGold("iPersuasionDemandGold", 10);
}   // namespace f4m_142a36fc0

// @f4 0x142a37010
// `dynamic initializer for 'iPersuasionDemandRefuse''   gameplayformulas.cpp:223
namespace f4m_142a37020 {
// src: PC_PDB_2019 0x142a37020: iPersuasionDemandRefuse. One definition, two functions: its dynamic initializer 0x142a37020 and its atexit
// destructor 0x142ba5f30.
SettingT<GameSettingCollection> iPersuasionDemandRefuse("iPersuasionDemandRefuse", 75);
}   // namespace f4m_142a37020

// @f4 0x142a37070
// `dynamic initializer for 'iPersuasionDemandScale''   gameplayformulas.cpp:222
namespace f4m_142a37080 {
// src: PC_PDB_2019 0x142a37080: iPersuasionDemandScale. One definition, two functions: its dynamic initializer 0x142a37080 and its atexit
// destructor 0x142ba5f70.
SettingT<GameSettingCollection> iPersuasionDemandScale("iPersuasionDemandScale", 5);
}   // namespace f4m_142a37080

// @f4 0x142a370d0
// `dynamic initializer for 'iPersuasionInner''   gameplayformulas.cpp:179
namespace f4m_142a370e0 {
// src: PC_PDB_2019 0x142a370e0: iPersuasionInner. One definition, two functions: its dynamic initializer 0x142a370e0 and its atexit
// destructor 0x142ba5fb0.
SettingT<GameSettingCollection> iPersuasionInner("iPersuasionInner", 15);
}   // namespace f4m_142a370e0

// @f4 0x142a37130
// `dynamic initializer for 'iPersuasionMiddle''   gameplayformulas.cpp:178
namespace f4m_142a37140 {
// src: PC_PDB_2019 0x142a37140: iPersuasionMiddle. One definition, two functions: its dynamic initializer 0x142a37140 and its atexit
// destructor 0x142ba5ff0.
SettingT<GameSettingCollection> iPersuasionMiddle("iPersuasionMiddle", 25);
}   // namespace f4m_142a37140

// @f4 0x142a37190
// `dynamic initializer for 'iPersuasionOuter''   gameplayformulas.cpp:177
namespace f4m_142a371a0 {
// src: PC_PDB_2019 0x142a371a0: iPersuasionOuter. One definition, two functions: its dynamic initializer 0x142a371a0 and its atexit
// destructor 0x142ba6030.
SettingT<GameSettingCollection> iPersuasionOuter("iPersuasionOuter", 50);
}   // namespace f4m_142a371a0

// @f4 0x142a371f0
// `dynamic initializer for 'iPersuasionPower1''   gameplayformulas.cpp:168
namespace f4m_142a37200 {
// src: PC_PDB_2019 0x142a37200: iPersuasionPower1. One definition, two functions: its dynamic initializer 0x142a37200 and its atexit
// destructor 0x142ba6070.
SettingT<GameSettingCollection> iPersuasionPower1("iPersuasionPower1", 5);
}   // namespace f4m_142a37200

// @f4 0x142a37250
// `dynamic initializer for 'iPersuasionPower2''   gameplayformulas.cpp:169
namespace f4m_142a37260 {
// src: PC_PDB_2019 0x142a37260: iPersuasionPower2. One definition, two functions: its dynamic initializer 0x142a37260 and its atexit
// destructor 0x142ba60b0.
SettingT<GameSettingCollection> iPersuasionPower2("iPersuasionPower2", 20);
}   // namespace f4m_142a37260

// @f4 0x142a372b0
// `dynamic initializer for 'iPersuasionPower3''   gameplayformulas.cpp:170
namespace f4m_142a372c0 {
// src: PC_PDB_2019 0x142a372c0: iPersuasionPower3. One definition, two functions: its dynamic initializer 0x142a372c0 and its atexit
// destructor 0x142ba60f0.
SettingT<GameSettingCollection> iPersuasionPower3("iPersuasionPower3", 40);
}   // namespace f4m_142a372c0

// @f4 0x142a37310
// `dynamic initializer for 'iPlayerCustomClass''   gameplayformulas.cpp:362
namespace f4m_142a37320 {
// src: PC_PDB_2019 0x142a37320: iPlayerCustomClass. One definition, two functions: its dynamic initializer 0x142a37320 and its atexit
// destructor 0x142ba6130.
SettingT<GameSettingCollection> iPlayerCustomClass("iPlayerCustomClass", 141379);
}   // namespace f4m_142a37320

// @f4 0x142a37370
// `dynamic initializer for 'iPlayerHealthHeartbeatFadeMS''   gameplayformulas.cpp:323
namespace f4m_142a37380 {
// src: PC_PDB_2019 0x142a37380: iPlayerHealthHeartbeatFadeMS. One definition, two functions: its dynamic initializer 0x142a37380 and its atexit
// destructor 0x142ba6170.
SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS("iPlayerHealthHeartbeatFadeMS", 1000);
}   // namespace f4m_142a37380

// @f4 0x142a373d0
// `dynamic initializer for 'iRemoveExcessDeadComplexCount''   gameplayformulas.cpp:404
namespace f4m_142a373e0 {
// src: PC_PDB_2019 0x142a373e0: iRemoveExcessDeadComplexCount. One definition, two functions: its dynamic initializer 0x142a373e0 and its atexit
// destructor 0x142ba61b0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount("iRemoveExcessDeadComplexCount", 3);
}   // namespace f4m_142a373e0

// @f4 0x142a37430
// `dynamic initializer for 'iRemoveExcessDeadComplexTotalActorCount''   gameplayformulas.cpp:405
namespace f4m_142a37440 {
// src: PC_PDB_2019 0x142a37440: iRemoveExcessDeadComplexTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37440 and its atexit
// destructor 0x142ba61f0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount("iRemoveExcessDeadComplexTotalActorCount", 20);
}   // namespace f4m_142a37440

// @f4 0x142a37490
// `dynamic initializer for 'iRemoveExcessDeadCount''   gameplayformulas.cpp:401
namespace f4m_142a374a0 {
// src: PC_PDB_2019 0x142a374a0: iRemoveExcessDeadCount. One definition, two functions: its dynamic initializer 0x142a374a0 and its atexit
// destructor 0x142ba6230.
SettingT<GameSettingCollection> iRemoveExcessDeadCount("iRemoveExcessDeadCount", 15);
}   // namespace f4m_142a374a0

// @f4 0x142a374f0
// `dynamic initializer for 'iRemoveExcessDeadTotalActorCount''   gameplayformulas.cpp:402
namespace f4m_142a37500 {
// src: PC_PDB_2019 0x142a37500: iRemoveExcessDeadTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37500 and its atexit
// destructor 0x142ba6270.
SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount("iRemoveExcessDeadTotalActorCount", 20);
}   // namespace f4m_142a37500

// @f4 0x142a37550
// `dynamic initializer for 'iSkillUsageSneakFullDetection''   gameplayformulas.cpp:1522
namespace f4m_142a37560 {
// src: PC_PDB_2019 0x142a37560: iSkillUsageSneakFullDetection. One definition, two functions: its dynamic initializer 0x142a37560 and its atexit
// destructor 0x142ba62b0.
SettingT<GameSettingCollection> iSkillUsageSneakFullDetection("iSkillUsageSneakFullDetection", 100);
}   // namespace f4m_142a37560

// @f4 0x142a375b0
// `dynamic initializer for 'iSkillUsageSneakMinDetection''   gameplayformulas.cpp:1521
namespace f4m_142a375c0 {
// src: PC_PDB_2019 0x142a375c0: iSkillUsageSneakMinDetection. One definition, two functions: its dynamic initializer 0x142a375c0 and its atexit
// destructor 0x142ba62f0.
SettingT<GameSettingCollection> iSkillUsageSneakMinDetection("iSkillUsageSneakMinDetection", -18);
}   // namespace f4m_142a375c0

// @f4 0x142a37610
// `dynamic initializer for 'iTrainingExpertCost''   gameplayformulas.cpp:521
namespace f4m_142a37620 {
// src: PC_PDB_2019 0x142a37620: iTrainingExpertCost. One definition, two functions: its dynamic initializer 0x142a37620 and its atexit
// destructor 0x142ba6330.
SettingT<GameSettingCollection> iTrainingExpertCost("iTrainingExpertCost", 3);
}   // namespace f4m_142a37620

// @f4 0x142a37670
// `dynamic initializer for 'iTrainingExpertSkill''   gameplayformulas.cpp:518
namespace f4m_142a37680 {
// src: PC_PDB_2019 0x142a37680: iTrainingExpertSkill. One definition, two functions: its dynamic initializer 0x142a37680 and its atexit
// destructor 0x142ba6370.
SettingT<GameSettingCollection> iTrainingExpertSkill("iTrainingExpertSkill", 75);
}   // namespace f4m_142a37680

// @f4 0x142a376d0
// `dynamic initializer for 'iTrainingJourneymanCost''   gameplayformulas.cpp:520
namespace f4m_142a376e0 {
// src: PC_PDB_2019 0x142a376e0: iTrainingJourneymanCost. One definition, two functions: its dynamic initializer 0x142a376e0 and its atexit
// destructor 0x142ba63b0.
SettingT<GameSettingCollection> iTrainingJourneymanCost("iTrainingJourneymanCost", 1);
}   // namespace f4m_142a376e0

// @f4 0x142a37730
// `dynamic initializer for 'iTrainingJourneymanSkill''   gameplayformulas.cpp:517
namespace f4m_142a37740 {
// src: PC_PDB_2019 0x142a37740: iTrainingJourneymanSkill. One definition, two functions: its dynamic initializer 0x142a37740 and its atexit
// destructor 0x142ba63f0.
SettingT<GameSettingCollection> iTrainingJourneymanSkill("iTrainingJourneymanSkill", 50);
}   // namespace f4m_142a37740

// @f4 0x142a37790
// `dynamic initializer for 'iTrainingMasterCost''   gameplayformulas.cpp:522
namespace f4m_142a377a0 {
// src: PC_PDB_2019 0x142a377a0: iTrainingMasterCost. One definition, two functions: its dynamic initializer 0x142a377a0 and its atexit
// destructor 0x142ba6430.
SettingT<GameSettingCollection> iTrainingMasterCost("iTrainingMasterCost", 5);
}   // namespace f4m_142a377a0

// @f4 0x142a377f0
// `dynamic initializer for 'iTrainingMasterSkill''   gameplayformulas.cpp:519
namespace f4m_142a37800 {
// src: PC_PDB_2019 0x142a37800: iTrainingMasterSkill. One definition, two functions: its dynamic initializer 0x142a37800 and its atexit
// destructor 0x142ba6470.
SettingT<GameSettingCollection> iTrainingMasterSkill("iTrainingMasterSkill", 90);
}   // namespace f4m_142a37800

// @f4 0x142a37850
// `dynamic initializer for 'iTrainingNumAllowedPerLevel''   gameplayformulas.cpp:516
namespace f4m_142a37860 {
// src: PC_PDB_2019 0x142a37860: iTrainingNumAllowedPerLevel. One definition, two functions: its dynamic initializer 0x142a37860 and its atexit
// destructor 0x142ba64b0.
SettingT<GameSettingCollection> iTrainingNumAllowedPerLevel("iTrainingNumAllowedPerLevel", 5);
}   // namespace f4m_142a37860

// @f4 0x142a378b0
// `dynamic initializer for 'iTryTalkAnimationAmount''   gameplayformulas.cpp:538
namespace f4m_142a378c0 {
// src: PC_PDB_2019 0x142a378c0: iTryTalkAnimationAmount. One definition, two functions: its dynamic initializer 0x142a378c0 and its atexit
// destructor 0x142ba64f0.
SettingT<GameSettingCollection> iTryTalkAnimationAmount("iTryTalkAnimationAmount", 5);
}   // namespace f4m_142a378c0

// @f4 0x142a37910
// `dynamic initializer for 'iXPBase''   gameplayformulas.cpp:1056
namespace f4m_142a37920 {
// src: PC_PDB_2019 0x142a37920: iXPBase. One definition, two functions: its dynamic initializer 0x142a37920 and its atexit
// destructor 0x142ba6530.
SettingT<GameSettingCollection> iXPBase("iXPBase", 1000);
}   // namespace f4m_142a37920

// @f4 0x142a37970
// `dynamic initializer for 'iXPBumpBase''   gameplayformulas.cpp:1057
namespace f4m_142a37980 {
// src: PC_PDB_2019 0x142a37980: iXPBumpBase. One definition, two functions: its dynamic initializer 0x142a37980 and its atexit
// destructor 0x142ba6570.
SettingT<GameSettingCollection> iXPBumpBase("iXPBumpBase", 100);
}   // namespace f4m_142a37980

// @f4 0x142a379d0
// `dynamic initializer for 'iXPRewardDiscoverMapMarker''   gameplayformulas.cpp:467
namespace f4m_142a379e0 {
// src: PC_PDB_2019 0x142a379e0: iXPRewardDiscoverMapMarker. One definition, two functions: its dynamic initializer 0x142a379e0 and its atexit
// destructor 0x142ba65b0.
SettingT<GameSettingCollection> iXPRewardDiscoverMapMarker("iXPRewardDiscoverMapMarker", 10);
}   // namespace f4m_142a379e0

// @f4 0x142a37a30
// `dynamic initializer for 'iXPRewardDiscoverSecretArea''   gameplayformulas.cpp:468
namespace f4m_142a37a40 {
// src: PC_PDB_2019 0x142a37a40: iXPRewardDiscoverSecretArea. One definition, two functions: its dynamic initializer 0x142a37a40 and its atexit
// destructor 0x142ba65f0.
SettingT<GameSettingCollection> iXPRewardDiscoverSecretArea("iXPRewardDiscoverSecretArea", 10);
}   // namespace f4m_142a37a40

// @f4 0x142a37a90
// `dynamic initializer for 'iXPRewardKillOpponent''   gameplayformulas.cpp:466
namespace f4m_142a37aa0 {
// src: PC_PDB_2019 0x142a37aa0: iXPRewardKillOpponent. One definition, two functions: its dynamic initializer 0x142a37aa0 and its atexit
// destructor 0x142ba6630.
SettingT<GameSettingCollection> iXPRewardKillOpponent("iXPRewardKillOpponent", 20);
}   // namespace f4m_142a37aa0

// @f4 0x142a37af0
// `dynamic initializer for 'sExplosionSplashParticles''   gameplayformulas.cpp:417
namespace f4m_142a37b00 {
// src: PC_PDB_2019 0x142a37b00: sExplosionSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b00 and its atexit
// destructor 0x142ba6670.
SettingT<GameSettingCollection> sExplosionSplashParticles("sExplosionSplashParticles", "Effects\\ExplosionSplash.NIF");
}   // namespace f4m_142a37b00

// @f4 0x142a37b50
// `dynamic initializer for 'sSplashParticles''   gameplayformulas.cpp:288
namespace f4m_142a37b60 {
// src: PC_PDB_2019 0x142a37b60: sSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b60 and its atexit
// destructor 0x142ba66b0.
SettingT<GameSettingCollection> sSplashParticles("sSplashParticles", "Effects\\waterSplash.NIF");
}   // namespace f4m_142a37b60

// @f4 0x142a37bb0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a37bc0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459dc324;
extern float DAT_1459dc328;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459dc324 = fBS2HkScaleSC_f;
	DAT_1459dc328 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a37bc0

// @f4 0x142a37be0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a37bf0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459dc314;
extern float DAT_1459dc318;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459dc314 = fHk2BSScaleSC;
	DAT_1459dc318 = fHk2BSScaleSC;
}
}   // namespace f4m_142a37bf0

// @f4 0x142b9e1a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b9e1b0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount; // 0x08
};

// One entry of the handle table.
struct HandleEntry_142b9e1b0
{
    ~HandleEntry_142b9e1b0()
    {
        BSHandleRefObject* released = object;
        if (released && ((_InterlockedExchangeAdd(&released->refCount, -1) - 1) & 0x3FF) == 0)
        {
            released->DeleteThis();
        }
    }

    BSHandleRefObject* object; // 0x00
    uint64_t           unk08;
};

extern HandleEntry_142b9e1b0 DAT_1438cd038[0x200000];

// Static destructor: releases every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x1FFFFF;
    HandleEntry_142b9e1b0* entry = DAT_1438cd038 + 0x200000;
    do
    {
        --entry;
        entry->~HandleEntry_142b9e1b0();
    } while (--i >= 0);
}
}   // namespace f4m_142b9e1b0

// @f4 0x142b9e200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b9e210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b9e210

// @f4 0x142b9e210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b9e220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b9e220

// @f4 0x142b9e220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142b9e230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b9e230

// @f4 0x142b9e230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b9e240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b9e240

// @f4 0x142b9e240
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b9e250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b9e250

// @f4 0x142b9e250
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b9e260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b9e260

// @f4 0x142b9e260
// `dynamic atexit destructor for 'fAPRestoredOnPowerArmorExit''
namespace f4m_142b9e270 {
// src: PC_PDB_2019 0x142a29920: fAPRestoredOnPowerArmorExit. One definition, two functions: its dynamic initializer 0x142a29920 and its atexit
// destructor 0x142b9e270.
SettingT<GameSettingCollection> fAPRestoredOnPowerArmorExit("fAPRestoredOnPowerArmorExit", 30.0f);
}   // namespace f4m_142b9e270

// @f4 0x142b9e2a0
// `dynamic atexit destructor for 'fActorAnimZAdjust''
namespace f4m_142b9e2b0 {
// src: PC_PDB_2019 0x142a29990: fActorAnimZAdjust. One definition, two functions: its dynamic initializer 0x142a29990 and its atexit
// destructor 0x142b9e2b0.
SettingT<GameSettingCollection> fActorAnimZAdjust("fActorAnimZAdjust", 1.8f);
}   // namespace f4m_142b9e2b0

// @f4 0x142b9e2e0
// `dynamic atexit destructor for 'fActorArmorDesirabilityDamageMult''
namespace f4m_142b9e2f0 {
// src: PC_PDB_2019 0x142a29a00: fActorArmorDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29a00 and its atexit
// destructor 0x142b9e2f0.
SettingT<GameSettingCollection> fActorArmorDesirabilityDamageMult("fActorArmorDesirabilityDamageMult", 0.5f);
}   // namespace f4m_142b9e2f0

// @f4 0x142b9e320
// `dynamic atexit destructor for 'fActorArmorDesirabilitySkillMult''
namespace f4m_142b9e330 {
// src: PC_PDB_2019 0x142a29a70: fActorArmorDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29a70 and its atexit
// destructor 0x142b9e330.
SettingT<GameSettingCollection> fActorArmorDesirabilitySkillMult("fActorArmorDesirabilitySkillMult", 10.0f);
}   // namespace f4m_142b9e330

// @f4 0x142b9e360
// `dynamic atexit destructor for 'fActorLeaveWaterBreathTimer''
namespace f4m_142b9e370 {
// src: PC_PDB_2019 0x142a29ae0: fActorLeaveWaterBreathTimer. One definition, two functions: its dynamic initializer 0x142a29ae0 and its atexit
// destructor 0x142b9e370.
SettingT<GameSettingCollection> fActorLeaveWaterBreathTimer("fActorLeaveWaterBreathTimer", 4.0f);
}   // namespace f4m_142b9e370

// @f4 0x142b9e3a0
// `dynamic atexit destructor for 'fActorLuckSkillMult''
namespace f4m_142b9e3b0 {
// src: PC_PDB_2019 0x142a29b50: fActorLuckSkillMult. One definition, two functions: its dynamic initializer 0x142a29b50 and its atexit
// destructor 0x142b9e3b0.
SettingT<GameSettingCollection> fActorLuckSkillMult("fActorLuckSkillMult", 0.4f);
}   // namespace f4m_142b9e3b0

// @f4 0x142b9e3e0
// `dynamic atexit destructor for 'fActorStrengthEncumbranceMult''
namespace f4m_142b9e3f0 {
// src: PC_PDB_2019 0x142a29bc0: fActorStrengthEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a29bc0 and its atexit
// destructor 0x142b9e3f0.
SettingT<GameSettingCollection> fActorStrengthEncumbranceMult("fActorStrengthEncumbranceMult", 5.0f);
}   // namespace f4m_142b9e3f0

// @f4 0x142b9e420
// `dynamic atexit destructor for 'fActorSwimBreathDamage''
namespace f4m_142b9e430 {
// src: PC_PDB_2019 0x142a29c30: fActorSwimBreathDamage. One definition, two functions: its dynamic initializer 0x142a29c30 and its atexit
// destructor 0x142b9e430.
SettingT<GameSettingCollection> fActorSwimBreathDamage("fActorSwimBreathDamage", 0.2f);
}   // namespace f4m_142b9e430

// @f4 0x142b9e460
// `dynamic atexit destructor for 'fActorSwimBreathTime''
namespace f4m_142b9e470 {
// src: PC_PDB_2019 0x142a29ca0: fActorSwimBreathTime. One definition, two functions: its dynamic initializer 0x142a29ca0 and its atexit
// destructor 0x142b9e470.
SettingT<GameSettingCollection> fActorSwimBreathTime("fActorSwimBreathTime", 35.0f);
}   // namespace f4m_142b9e470

// @f4 0x142b9e4a0
// `dynamic atexit destructor for 'fActorWeaponDesirabilityDamageMult''
namespace f4m_142b9e4b0 {
// src: PC_PDB_2019 0x142a29d10: fActorWeaponDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29d10 and its atexit
// destructor 0x142b9e4b0.
SettingT<GameSettingCollection> fActorWeaponDesirabilityDamageMult("fActorWeaponDesirabilityDamageMult", 0.5f);
}   // namespace f4m_142b9e4b0

// @f4 0x142b9e4e0
// `dynamic atexit destructor for 'fActorWeaponDesirabilitySkillMult''
namespace f4m_142b9e4f0 {
// src: PC_PDB_2019 0x142a29d80: fActorWeaponDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29d80 and its atexit
// destructor 0x142b9e4f0.
SettingT<GameSettingCollection> fActorWeaponDesirabilitySkillMult("fActorWeaponDesirabilitySkillMult", 10.0f);
}   // namespace f4m_142b9e4f0

// @f4 0x142b9e520
// `dynamic atexit destructor for 'fAlchemyIngredientInitMult''
namespace f4m_142b9e530 {
// src: PC_PDB_2019 0x142a29df0: fAlchemyIngredientInitMult. One definition, two functions: its dynamic initializer 0x142a29df0 and its atexit
// destructor 0x142b9e530.
SettingT<GameSettingCollection> fAlchemyIngredientInitMult("fAlchemyIngredientInitMult", 4.0f);
}   // namespace f4m_142b9e530

// @f4 0x142b9e560
// `dynamic atexit destructor for 'fAlchemySkillFactor''
namespace f4m_142b9e570 {
// src: PC_PDB_2019 0x142a29e60: fAlchemySkillFactor. One definition, two functions: its dynamic initializer 0x142a29e60 and its atexit
// destructor 0x142b9e570.
SettingT<GameSettingCollection> fAlchemySkillFactor("fAlchemySkillFactor", 2.0f);
}   // namespace f4m_142b9e570

// @f4 0x142b9e5a0
// `dynamic atexit destructor for 'fArmorWeightLightMaxMod''
namespace f4m_142b9e5b0 {
// src: PC_PDB_2019 0x142a29ed0: fArmorWeightLightMaxMod. One definition, two functions: its dynamic initializer 0x142a29ed0 and its atexit
// destructor 0x142b9e5b0.
SettingT<GameSettingCollection> fArmorWeightLightMaxMod("fArmorWeightLightMaxMod", 0.6f);
}   // namespace f4m_142b9e5b0

// @f4 0x142b9e5e0
// `dynamic atexit destructor for 'fBSUnitsPerFoot''
namespace f4m_142b9e5f0 {
// src: PC_PDB_2019 0x142a29f60: fBSUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a29f60 and its atexit
// destructor 0x142b9e5f0.
SettingT<GameSettingCollection> fBSUnitsPerFoot("fBSUnitsPerFoot", 22.0f);
}   // namespace f4m_142b9e5f0

// @f4 0x142b9e620
// `dynamic atexit destructor for 'fBowZoomActionPointsDrainMult''
namespace f4m_142b9e630 {
// src: PC_PDB_2019 0x142a29fd0: fBowZoomActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a29fd0 and its atexit
// destructor 0x142b9e630.
SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult("fBowZoomActionPointsDrainMult", 15.0f);
}   // namespace f4m_142b9e630

// @f4 0x142b9e660
// `dynamic atexit destructor for 'fBowZoomActionPointsRegenDelay''
namespace f4m_142b9e670 {
// src: PC_PDB_2019 0x142a2a040: fBowZoomActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2a040 and its atexit
// destructor 0x142b9e670.
SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay("fBowZoomActionPointsRegenDelay", 0.0f);
}   // namespace f4m_142b9e670

// @f4 0x142b9e6a0
// `dynamic atexit destructor for 'fBribeBase''
namespace f4m_142b9e6b0 {
// src: PC_PDB_2019 0x142a2a0b0: fBribeBase. One definition, two functions: its dynamic initializer 0x142a2a0b0 and its atexit
// destructor 0x142b9e6b0.
SettingT<GameSettingCollection> fBribeBase("fBribeBase", 10.0f);
}   // namespace f4m_142b9e6b0

// @f4 0x142b9e6e0
// `dynamic atexit destructor for 'fBribeMult''
namespace f4m_142b9e6f0 {
// src: PC_PDB_2019 0x142a2a120: fBribeMult. One definition, two functions: its dynamic initializer 0x142a2a120 and its atexit
// destructor 0x142b9e6f0.
SettingT<GameSettingCollection> fBribeMult("fBribeMult", 0.3f);
}   // namespace f4m_142b9e6f0

// @f4 0x142b9e720
// `dynamic atexit destructor for 'fBuildableScrapCountMultBase''
namespace f4m_142b9e730 {
// src: PC_PDB_2019 0x142a2a190: fBuildableScrapCountMultBase. One definition, two functions: its dynamic initializer 0x142a2a190 and its atexit
// destructor 0x142b9e730.
SettingT<GameSettingCollection> fBuildableScrapCountMultBase("fBuildableScrapCountMultBase", 0.5f);
}   // namespace f4m_142b9e730

// @f4 0x142b9e760
// `dynamic atexit destructor for 'fBuoyancyMultBody''
namespace f4m_142b9e770 {
// src: PC_PDB_2019 0x142a2a200: fBuoyancyMultBody. One definition, two functions: its dynamic initializer 0x142a2a200 and its atexit
// destructor 0x142b9e770.
SettingT<GameSettingCollection> fBuoyancyMultBody("fBuoyancyMultBody", 1.0f);
}   // namespace f4m_142b9e770

// @f4 0x142b9e7a0
// `dynamic atexit destructor for 'fBuoyancyMultExtremity''
namespace f4m_142b9e7b0 {
// src: PC_PDB_2019 0x142a2a270: fBuoyancyMultExtremity. One definition, two functions: its dynamic initializer 0x142a2a270 and its atexit
// destructor 0x142b9e7b0.
SettingT<GameSettingCollection> fBuoyancyMultExtremity("fBuoyancyMultExtremity", -0.3f);
}   // namespace f4m_142b9e7b0

// @f4 0x142b9e7e0
// `dynamic atexit destructor for 'fCameraShakeDistFadeDelta''
namespace f4m_142b9e7f0 {
// src: PC_PDB_2019 0x142a2a2e0: fCameraShakeDistFadeDelta. One definition, two functions: its dynamic initializer 0x142a2a2e0 and its atexit
// destructor 0x142b9e7f0.
SettingT<GameSettingCollection> fCameraShakeDistFadeDelta("fCameraShakeDistFadeDelta", 2500.0f);
}   // namespace f4m_142b9e7f0

// @f4 0x142b9e820
// `dynamic atexit destructor for 'fCameraShakeDistFadeStart''
namespace f4m_142b9e830 {
// src: PC_PDB_2019 0x142a2a350: fCameraShakeDistFadeStart. One definition, two functions: its dynamic initializer 0x142a2a350 and its atexit
// destructor 0x142b9e830.
SettingT<GameSettingCollection> fCameraShakeDistFadeStart("fCameraShakeDistFadeStart", 2000.0f);
}   // namespace f4m_142b9e830

// @f4 0x142b9e860
// `dynamic atexit destructor for 'fCameraShakeDistMin''
namespace f4m_142b9e870 {
// src: PC_PDB_2019 0x142a2a3c0: fCameraShakeDistMin. One definition, two functions: its dynamic initializer 0x142a2a3c0 and its atexit
// destructor 0x142b9e870.
SettingT<GameSettingCollection> fCameraShakeDistMin("fCameraShakeDistMin", 300.0f);
}   // namespace f4m_142b9e870

// @f4 0x142b9e8a0
// `dynamic atexit destructor for 'fCameraShakeExplosionDistMult''
namespace f4m_142b9e8b0 {
// src: PC_PDB_2019 0x142a2a430: fCameraShakeExplosionDistMult. One definition, two functions: its dynamic initializer 0x142a2a430 and its atexit
// destructor 0x142b9e8b0.
SettingT<GameSettingCollection> fCameraShakeExplosionDistMult("fCameraShakeExplosionDistMult", 0.001f);
}   // namespace f4m_142b9e8b0

// @f4 0x142b9e8e0
// `dynamic atexit destructor for 'fCameraShakeFadeTime''
namespace f4m_142b9e8f0 {
// src: PC_PDB_2019 0x142a2a4a0: fCameraShakeFadeTime. One definition, two functions: its dynamic initializer 0x142a2a4a0 and its atexit
// destructor 0x142b9e8f0.
SettingT<GameSettingCollection> fCameraShakeFadeTime("fCameraShakeFadeTime", 0.25f);
}   // namespace f4m_142b9e8f0

// @f4 0x142b9e920
// `dynamic atexit destructor for 'fCameraShakeMultMin''
namespace f4m_142b9e930 {
// src: PC_PDB_2019 0x142a2a510: fCameraShakeMultMin. One definition, two functions: its dynamic initializer 0x142a2a510 and its atexit
// destructor 0x142b9e930.
SettingT<GameSettingCollection> fCameraShakeMultMin("fCameraShakeMultMin", 0.0f);
}   // namespace f4m_142b9e930

// @f4 0x142b9e960
// `dynamic atexit destructor for 'fCameraShakeTime''
namespace f4m_142b9e970 {
// src: PC_PDB_2019 0x142a2a580: fCameraShakeTime. One definition, two functions: its dynamic initializer 0x142a2a580 and its atexit
// destructor 0x142b9e970.
SettingT<GameSettingCollection> fCameraShakeTime("fCameraShakeTime", 1.25f);
}   // namespace f4m_142b9e970

// @f4 0x142b9e9a0
// `dynamic atexit destructor for 'fChaseDetectionTimerSetting''
namespace f4m_142b9e9b0 {
// src: PC_PDB_2019 0x142a2a5f0: fChaseDetectionTimerSetting. One definition, two functions: its dynamic initializer 0x142a2a5f0 and its atexit
// destructor 0x142b9e9b0.
SettingT<GameSettingCollection> fChaseDetectionTimerSetting("fChaseDetectionTimerSetting", 3.0f);
}   // namespace f4m_142b9e9b0

// @f4 0x142b9e9e0
// `dynamic atexit destructor for 'fClothingArmorBase''
namespace f4m_142b9e9f0 {
// src: PC_PDB_2019 0x142a2a660: fClothingArmorBase. One definition, two functions: its dynamic initializer 0x142a2a660 and its atexit
// destructor 0x142b9e9f0.
SettingT<GameSettingCollection> fClothingArmorBase("fClothingArmorBase", 0.0f);
}   // namespace f4m_142b9e9f0

// @f4 0x142b9ea20
// `dynamic atexit destructor for 'fClothingArmorScale''
namespace f4m_142b9ea30 {
// src: PC_PDB_2019 0x142a2a6d0: fClothingArmorScale. One definition, two functions: its dynamic initializer 0x142a2a6d0 and its atexit
// destructor 0x142b9ea30.
SettingT<GameSettingCollection> fClothingArmorScale("fClothingArmorScale", 0.25f);
}   // namespace f4m_142b9ea30

// @f4 0x142b9ea60
// `dynamic atexit destructor for 'fClothingBase''
namespace f4m_142b9ea70 {
// src: PC_PDB_2019 0x142a2a740: fClothingBase. One definition, two functions: its dynamic initializer 0x142a2a740 and its atexit
// destructor 0x142b9ea70.
SettingT<GameSettingCollection> fClothingBase("fClothingBase", 0.0f);
}   // namespace f4m_142b9ea70

// @f4 0x142b9eaa0
// `dynamic atexit destructor for 'fClothingClassScale''
namespace f4m_142b9eab0 {
// src: PC_PDB_2019 0x142a2a7b0: fClothingClassScale. One definition, two functions: its dynamic initializer 0x142a2a7b0 and its atexit
// destructor 0x142b9eab0.
SettingT<GameSettingCollection> fClothingClassScale("fClothingClassScale", 2.0f);
}   // namespace f4m_142b9eab0

// @f4 0x142b9eae0
// `dynamic atexit destructor for 'fClothingJewelryBase''
namespace f4m_142b9eaf0 {
// src: PC_PDB_2019 0x142a2a820: fClothingJewelryBase. One definition, two functions: its dynamic initializer 0x142a2a820 and its atexit
// destructor 0x142b9eaf0.
SettingT<GameSettingCollection> fClothingJewelryBase("fClothingJewelryBase", 5.0f);
}   // namespace f4m_142b9eaf0

// @f4 0x142b9eb20
// `dynamic atexit destructor for 'fClothingJewelryScale''
namespace f4m_142b9eb30 {
// src: PC_PDB_2019 0x142a2a890: fClothingJewelryScale. One definition, two functions: its dynamic initializer 0x142a2a890 and its atexit
// destructor 0x142b9eb30.
SettingT<GameSettingCollection> fClothingJewelryScale("fClothingJewelryScale", 0.05f);
}   // namespace f4m_142b9eb30

// @f4 0x142b9eb60
// `dynamic atexit destructor for 'fCommentOnPlayerActionsTimer''
namespace f4m_142b9eb70 {
// src: PC_PDB_2019 0x142a2a900: fCommentOnPlayerActionsTimer. One definition, two functions: its dynamic initializer 0x142a2a900 and its atexit
// destructor 0x142b9eb70.
SettingT<GameSettingCollection> fCommentOnPlayerActionsTimer("fCommentOnPlayerActionsTimer", 10.0f);
}   // namespace f4m_142b9eb70

// @f4 0x142b9eba0
// `dynamic atexit destructor for 'fCommentOnPlayerKnockingThings''
namespace f4m_142b9ebb0 {
// src: PC_PDB_2019 0x142a2a970: fCommentOnPlayerKnockingThings. One definition, two functions: its dynamic initializer 0x142a2a970 and its atexit
// destructor 0x142b9ebb0.
SettingT<GameSettingCollection> fCommentOnPlayerKnockingThings("fCommentOnPlayerKnockingThings", 20.0f);
}   // namespace f4m_142b9ebb0

// @f4 0x142b9ebe0
// `dynamic atexit destructor for 'fConcussionIModInterval''
namespace f4m_142b9ebf0 {
// src: PC_PDB_2019 0x142a2a9e0: fConcussionIModInterval. One definition, two functions: its dynamic initializer 0x142a2a9e0 and its atexit
// destructor 0x142b9ebf0.
SettingT<GameSettingCollection> fConcussionIModInterval("fConcussionIModInterval", 40.0f);
}   // namespace f4m_142b9ebf0

// @f4 0x142b9ec20
// `dynamic atexit destructor for 'fConeProjectileEnvironmentDistance''
namespace f4m_142b9ec30 {
// src: PC_PDB_2019 0x142a2aa50: fConeProjectileEnvironmentDistance. One definition, two functions: its dynamic initializer 0x142a2aa50 and its atexit
// destructor 0x142b9ec30.
SettingT<GameSettingCollection> fConeProjectileEnvironmentDistance("fConeProjectileEnvironmentDistance", 500.0f);
}   // namespace f4m_142b9ec30

// @f4 0x142b9ec60
// `dynamic atexit destructor for 'fConeProjectileEnvironmentTimer''
namespace f4m_142b9ec70 {
// src: PC_PDB_2019 0x142a2aac0: fConeProjectileEnvironmentTimer. One definition, two functions: its dynamic initializer 0x142a2aac0 and its atexit
// destructor 0x142b9ec70.
SettingT<GameSettingCollection> fConeProjectileEnvironmentTimer("fConeProjectileEnvironmentTimer", 0.1f);
}   // namespace f4m_142b9ec70

// @f4 0x142b9eca0
// `dynamic atexit destructor for 'fConeProjectileForceBase''
namespace f4m_142b9ecb0 {
// src: PC_PDB_2019 0x142a2ab30: fConeProjectileForceBase. One definition, two functions: its dynamic initializer 0x142a2ab30 and its atexit
// destructor 0x142b9ecb0.
SettingT<GameSettingCollection> fConeProjectileForceBase("fConeProjectileForceBase", 0.5f);
}   // namespace f4m_142b9ecb0

// @f4 0x142b9ece0
// `dynamic atexit destructor for 'fConeProjectileForceMult''
namespace f4m_142b9ecf0 {
// src: PC_PDB_2019 0x142a2aba0: fConeProjectileForceMult. One definition, two functions: its dynamic initializer 0x142a2aba0 and its atexit
// destructor 0x142b9ecf0.
SettingT<GameSettingCollection> fConeProjectileForceMult("fConeProjectileForceMult", 1.0f);
}   // namespace f4m_142b9ecf0

// @f4 0x142b9ed20
// `dynamic atexit destructor for 'fConeProjectileForceMultAngular''
namespace f4m_142b9ed30 {
// src: PC_PDB_2019 0x142a2ac10: fConeProjectileForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2ac10 and its atexit
// destructor 0x142b9ed30.
SettingT<GameSettingCollection> fConeProjectileForceMultAngular("fConeProjectileForceMultAngular", 0.5f);
}   // namespace f4m_142b9ed30

// @f4 0x142b9ed60
// `dynamic atexit destructor for 'fConeProjectileForceMultLinear''
namespace f4m_142b9ed70 {
// src: PC_PDB_2019 0x142a2ac80: fConeProjectileForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2ac80 and its atexit
// destructor 0x142b9ed70.
SettingT<GameSettingCollection> fConeProjectileForceMultLinear("fConeProjectileForceMultLinear", 1.0f);
}   // namespace f4m_142b9ed70

// @f4 0x142b9eda0
// `dynamic atexit destructor for 'fConeProjectileWaterScaleMult''
namespace f4m_142b9edb0 {
// src: PC_PDB_2019 0x142a2acf0: fConeProjectileWaterScaleMult. One definition, two functions: its dynamic initializer 0x142a2acf0 and its atexit
// destructor 0x142b9edb0.
SettingT<GameSettingCollection> fConeProjectileWaterScaleMult("fConeProjectileWaterScaleMult", 100.0f);
}   // namespace f4m_142b9edb0

// @f4 0x142b9ede0
// `dynamic atexit destructor for 'fCrimeDispAttack''
namespace f4m_142b9edf0 {
// src: PC_PDB_2019 0x142a2ad60: fCrimeDispAttack. One definition, two functions: its dynamic initializer 0x142a2ad60 and its atexit
// destructor 0x142b9edf0.
SettingT<GameSettingCollection> fCrimeDispAttack("fCrimeDispAttack", -10.0f);
}   // namespace f4m_142b9edf0

// @f4 0x142b9ee20
// `dynamic atexit destructor for 'fCrimeDispMurder''
namespace f4m_142b9ee30 {
// src: PC_PDB_2019 0x142a2add0: fCrimeDispMurder. One definition, two functions: its dynamic initializer 0x142a2add0 and its atexit
// destructor 0x142b9ee30.
SettingT<GameSettingCollection> fCrimeDispMurder("fCrimeDispMurder", -50.0f);
}   // namespace f4m_142b9ee30

// @f4 0x142b9ee60
// `dynamic atexit destructor for 'fCrimeDispPersonal''
namespace f4m_142b9ee70 {
// src: PC_PDB_2019 0x142a2ae40: fCrimeDispPersonal. One definition, two functions: its dynamic initializer 0x142a2ae40 and its atexit
// destructor 0x142b9ee70.
SettingT<GameSettingCollection> fCrimeDispPersonal("fCrimeDispPersonal", 2.0f);
}   // namespace f4m_142b9ee70

// @f4 0x142b9eea0
// `dynamic atexit destructor for 'fCrimeDispPickpocket''
namespace f4m_142b9eeb0 {
// src: PC_PDB_2019 0x142a2aeb0: fCrimeDispPickpocket. One definition, two functions: its dynamic initializer 0x142a2aeb0 and its atexit
// destructor 0x142b9eeb0.
SettingT<GameSettingCollection> fCrimeDispPickpocket("fCrimeDispPickpocket", -25.0f);
}   // namespace f4m_142b9eeb0

// @f4 0x142b9eee0
// `dynamic atexit destructor for 'fCrimeDispSteal''
namespace f4m_142b9eef0 {
// src: PC_PDB_2019 0x142a2af20: fCrimeDispSteal. One definition, two functions: its dynamic initializer 0x142a2af20 and its atexit
// destructor 0x142b9eef0.
SettingT<GameSettingCollection> fCrimeDispSteal("fCrimeDispSteal", -0.5f);
}   // namespace f4m_142b9eef0

// @f4 0x142b9ef20
// `dynamic atexit destructor for 'fCrimeDispTresspass''
namespace f4m_142b9ef30 {
// src: PC_PDB_2019 0x142a2af90: fCrimeDispTresspass. One definition, two functions: its dynamic initializer 0x142a2af90 and its atexit
// destructor 0x142b9ef30.
SettingT<GameSettingCollection> fCrimeDispTresspass("fCrimeDispTresspass", -20.0f);
}   // namespace f4m_142b9ef30

// @f4 0x142b9ef60
// `dynamic atexit destructor for 'fCrimeGoldSkillPenaltyMult''
namespace f4m_142b9ef70 {
// src: PC_PDB_2019 0x142a2b000: fCrimeGoldSkillPenaltyMult. One definition, two functions: its dynamic initializer 0x142a2b000 and its atexit
// destructor 0x142b9ef70.
SettingT<GameSettingCollection> fCrimeGoldSkillPenaltyMult("fCrimeGoldSkillPenaltyMult", 0.1f);
}   // namespace f4m_142b9ef70

// @f4 0x142b9efa0
// `dynamic atexit destructor for 'fCrimeGoldSteal''
namespace f4m_142b9efb0 {
// src: PC_PDB_2019 0x142a2b070: fCrimeGoldSteal. One definition, two functions: its dynamic initializer 0x142a2b070 and its atexit
// destructor 0x142b9efb0.
SettingT<GameSettingCollection> fCrimeGoldSteal("fCrimeGoldSteal", 0.5f);
}   // namespace f4m_142b9efb0

// @f4 0x142b9efe0
// `dynamic atexit destructor for 'fDamagedAPRegenDelay''
namespace f4m_142b9eff0 {
// src: PC_PDB_2019 0x142a2b0e0: fDamagedAPRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b0e0 and its atexit
// destructor 0x142b9eff0.
SettingT<GameSettingCollection> fDamagedAPRegenDelay("fDamagedAPRegenDelay", 1.0f);
}   // namespace f4m_142b9eff0

// @f4 0x142b9f020
// `dynamic atexit destructor for 'fDamagedAVRegenDelay''
namespace f4m_142b9f030 {
// src: PC_PDB_2019 0x142a2b150: fDamagedAVRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b150 and its atexit
// destructor 0x142b9f030.
SettingT<GameSettingCollection> fDamagedAVRegenDelay("fDamagedAVRegenDelay", 1.0f);
}   // namespace f4m_142b9f030

// @f4 0x142b9f060
// `dynamic atexit destructor for 'fDamagedConditionRegenDelay''
namespace f4m_142b9f070 {
// src: PC_PDB_2019 0x142a2b1c0: fDamagedConditionRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b1c0 and its atexit
// destructor 0x142b9f070.
SettingT<GameSettingCollection> fDamagedConditionRegenDelay("fDamagedConditionRegenDelay", 5.0f);
}   // namespace f4m_142b9f070

// @f4 0x142b9f0a0
// `dynamic atexit destructor for 'fDamagedHealthRegenDelay''
namespace f4m_142b9f0b0 {
// src: PC_PDB_2019 0x142a2b230: fDamagedHealthRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b230 and its atexit
// destructor 0x142b9f0b0.
SettingT<GameSettingCollection> fDamagedHealthRegenDelay("fDamagedHealthRegenDelay", 1.0f);
}   // namespace f4m_142b9f0b0

// @f4 0x142b9f0e0
// `dynamic atexit destructor for 'fDamagedRadsRegenDelay''
namespace f4m_142b9f0f0 {
// src: PC_PDB_2019 0x142a2b2a0: fDamagedRadsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b2a0 and its atexit
// destructor 0x142b9f0f0.
SettingT<GameSettingCollection> fDamagedRadsRegenDelay("fDamagedRadsRegenDelay", 1.0f);
}   // namespace f4m_142b9f0f0

// @f4 0x142b9f120
// `dynamic atexit destructor for 'fDamagedStaminaRegenDelay''
namespace f4m_142b9f130 {
// src: PC_PDB_2019 0x142a2b310: fDamagedStaminaRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b310 and its atexit
// destructor 0x142b9f130.
SettingT<GameSettingCollection> fDamagedStaminaRegenDelay("fDamagedStaminaRegenDelay", 1.0f);
}   // namespace f4m_142b9f130

// @f4 0x142b9f160
// `dynamic atexit destructor for 'fDeathSoundMaxDistance''
namespace f4m_142b9f170 {
// src: PC_PDB_2019 0x142a2b380: fDeathSoundMaxDistance. One definition, two functions: its dynamic initializer 0x142a2b380 and its atexit
// destructor 0x142b9f170.
SettingT<GameSettingCollection> fDeathSoundMaxDistance("fDeathSoundMaxDistance", 1000.0f);
}   // namespace f4m_142b9f170

// @f4 0x142b9f1a0
// `dynamic atexit destructor for 'fDemandBase''
namespace f4m_142b9f1b0 {
// src: PC_PDB_2019 0x142a2b3f0: fDemandBase. One definition, two functions: its dynamic initializer 0x142a2b3f0 and its atexit
// destructor 0x142b9f1b0.
SettingT<GameSettingCollection> fDemandBase("fDemandBase", 10.0f);
}   // namespace f4m_142b9f1b0

// @f4 0x142b9f1e0
// `dynamic atexit destructor for 'fDemandMult''
namespace f4m_142b9f1f0 {
// src: PC_PDB_2019 0x142a2b460: fDemandMult. One definition, two functions: its dynamic initializer 0x142a2b460 and its atexit
// destructor 0x142b9f1f0.
SettingT<GameSettingCollection> fDemandMult("fDemandMult", 0.3f);
}   // namespace f4m_142b9f1f0

// @f4 0x142b9f220
// `dynamic atexit destructor for 'fDetectionNightEyeBonus''
namespace f4m_142b9f230 {
// src: PC_PDB_2019 0x142a2b4d0: fDetectionNightEyeBonus. One definition, two functions: its dynamic initializer 0x142a2b4d0 and its atexit
// destructor 0x142b9f230.
SettingT<GameSettingCollection> fDetectionNightEyeBonus("fDetectionNightEyeBonus", 3.0f);
}   // namespace f4m_142b9f230

// @f4 0x142b9f260
// `dynamic atexit destructor for 'fDialogueChangeRateFOV''
namespace f4m_142b9f270 {
// src: PC_PDB_2019 0x142a2b540: fDialogueChangeRateFOV. One definition, two functions: its dynamic initializer 0x142a2b540 and its atexit
// destructor 0x142b9f270.
SettingT<GameSettingCollection> fDialogueChangeRateFOV("fDialogueChangeRateFOV", 1.0f);
}   // namespace f4m_142b9f270

// @f4 0x142b9f2a0
// `dynamic atexit destructor for 'fDialogueDefaultInterruptPercent''
namespace f4m_142b9f2b0 {
// src: PC_PDB_2019 0x142a2b5b0: fDialogueDefaultInterruptPercent. One definition, two functions: its dynamic initializer 0x142a2b5b0 and its atexit
// destructor 0x142b9f2b0.
SettingT<GameSettingCollection> fDialogueDefaultInterruptPercent("fDialogueDefaultInterruptPercent", 0.08f);
}   // namespace f4m_142b9f2b0

// @f4 0x142b9f2e0
// `dynamic atexit destructor for 'fDialogueFirstMenuFOV''
namespace f4m_142b9f2f0 {
// src: PC_PDB_2019 0x142a2b620: fDialogueFirstMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b620 and its atexit
// destructor 0x142b9f2f0.
SettingT<GameSettingCollection> fDialogueFirstMenuFOV("fDialogueFirstMenuFOV", 50.0f);
}   // namespace f4m_142b9f2f0

// @f4 0x142b9f320
// `dynamic atexit destructor for 'fDialogueMenuFOV''
namespace f4m_142b9f330 {
// src: PC_PDB_2019 0x142a2b690: fDialogueMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b690 and its atexit
// destructor 0x142b9f330.
SettingT<GameSettingCollection> fDialogueMenuFOV("fDialogueMenuFOV", 50.0f);
}   // namespace f4m_142b9f330

// @f4 0x142b9f360
// `dynamic atexit destructor for 'fDialogueMenuPlayerSlowDownMult''
namespace f4m_142b9f370 {
// src: PC_PDB_2019 0x142a2b700: fDialogueMenuPlayerSlowDownMult. One definition, two functions: its dynamic initializer 0x142a2b700 and its atexit
// destructor 0x142b9f370.
SettingT<GameSettingCollection> fDialogueMenuPlayerSlowDownMult("fDialogueMenuPlayerSlowDownMult", 0.4f);
}   // namespace f4m_142b9f370

// @f4 0x142b9f3a0
// `dynamic atexit destructor for 'fDialoguePaddedAudioLengthMin''
namespace f4m_142b9f3b0 {
// src: PC_PDB_2019 0x142a2b770: fDialoguePaddedAudioLengthMin. One definition, two functions: its dynamic initializer 0x142a2b770 and its atexit
// destructor 0x142b9f3b0.
SettingT<GameSettingCollection> fDialoguePaddedAudioLengthMin("fDialoguePaddedAudioLengthMin", 2.5f);
}   // namespace f4m_142b9f3b0

// @f4 0x142b9f3e0
// `dynamic atexit destructor for 'fDialoguePaddedAudioSubtitlePercent''
namespace f4m_142b9f3f0 {
// src: PC_PDB_2019 0x142a2b7e0: fDialoguePaddedAudioSubtitlePercent. One definition, two functions: its dynamic initializer 0x142a2b7e0 and its atexit
// destructor 0x142b9f3f0.
SettingT<GameSettingCollection> fDialoguePaddedAudioSubtitlePercent("fDialoguePaddedAudioSubtitlePercent", 0.3f);
}   // namespace f4m_142b9f3f0

// @f4 0x142b9f420
// `dynamic atexit destructor for 'fDialogueSmartCameraCheckHeightOffset''
namespace f4m_142b9f430 {
// src: PC_PDB_2019 0x142a2b850: fDialogueSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a2b850 and its atexit
// destructor 0x142b9f430.
SettingT<GameSettingCollection> fDialogueSmartCameraCheckHeightOffset("fDialogueSmartCameraCheckHeightOffset", -10.0f);
}   // namespace f4m_142b9f430

// @f4 0x142b9f460
// `dynamic atexit destructor for 'fDiffMultEffectDuration_E''
namespace f4m_142b9f470 {
// src: PC_PDB_2019 0x142a2b8c0: fDiffMultEffectDuration_E. One definition, two functions: its dynamic initializer 0x142a2b8c0 and its atexit
// destructor 0x142b9f470.
SettingT<GameSettingCollection> fDiffMultEffectDuration_E("fDiffMultEffectDuration_E", 1.0f);
}   // namespace f4m_142b9f470

// @f4 0x142b9f4a0
// `dynamic atexit destructor for 'fDiffMultEffectDuration_H''
namespace f4m_142b9f4b0 {
// src: PC_PDB_2019 0x142a2b930: fDiffMultEffectDuration_H. One definition, two functions: its dynamic initializer 0x142a2b930 and its atexit
// destructor 0x142b9f4b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_H("fDiffMultEffectDuration_H", 1.0f);
}   // namespace f4m_142b9f4b0

// @f4 0x142b9f4e0
// `dynamic atexit destructor for 'fDiffMultEffectDuration_N''
namespace f4m_142b9f4f0 {
// src: PC_PDB_2019 0x142a2b9a0: fDiffMultEffectDuration_N. One definition, two functions: its dynamic initializer 0x142a2b9a0 and its atexit
// destructor 0x142b9f4f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_N("fDiffMultEffectDuration_N", 1.0f);
}   // namespace f4m_142b9f4f0

// @f4 0x142b9f520
// `dynamic atexit destructor for 'fDiffMultEffectDuration_SV''
namespace f4m_142b9f530 {
// src: PC_PDB_2019 0x142a2ba10: fDiffMultEffectDuration_SV. One definition, two functions: its dynamic initializer 0x142a2ba10 and its atexit
// destructor 0x142b9f530.
SettingT<GameSettingCollection> fDiffMultEffectDuration_SV("fDiffMultEffectDuration_SV", 0.1f);
}   // namespace f4m_142b9f530

// @f4 0x142b9f560
// `dynamic atexit destructor for 'fDiffMultEffectDuration_TSV''
namespace f4m_142b9f570 {
// src: PC_PDB_2019 0x142a2ba80: fDiffMultEffectDuration_TSV. One definition, two functions: its dynamic initializer 0x142a2ba80 and its atexit
// destructor 0x142b9f570.
SettingT<GameSettingCollection> fDiffMultEffectDuration_TSV("fDiffMultEffectDuration_TSV", 0.1f);
}   // namespace f4m_142b9f570

// @f4 0x142b9f5a0
// `dynamic atexit destructor for 'fDiffMultEffectDuration_VE''
namespace f4m_142b9f5b0 {
// src: PC_PDB_2019 0x142a2baf0: fDiffMultEffectDuration_VE. One definition, two functions: its dynamic initializer 0x142a2baf0 and its atexit
// destructor 0x142b9f5b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VE("fDiffMultEffectDuration_VE", 1.0f);
}   // namespace f4m_142b9f5b0

// @f4 0x142b9f5e0
// `dynamic atexit destructor for 'fDiffMultEffectDuration_VH''
namespace f4m_142b9f5f0 {
// src: PC_PDB_2019 0x142a2bb60: fDiffMultEffectDuration_VH. One definition, two functions: its dynamic initializer 0x142a2bb60 and its atexit
// destructor 0x142b9f5f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VH("fDiffMultEffectDuration_VH", 1.0f);
}   // namespace f4m_142b9f5f0

// @f4 0x142b9f620
// `dynamic atexit destructor for 'fDiffMultEffectMagnitude_E''
namespace f4m_142b9f630 {
// src: PC_PDB_2019 0x142a2bbd0: fDiffMultEffectMagnitude_E. One definition, two functions: its dynamic initializer 0x142a2bbd0 and its atexit
// destructor 0x142b9f630.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_E("fDiffMultEffectMagnitude_E", 1.0f);
}   // namespace f4m_142b9f630

// @f4 0x142b9f660
// `dynamic atexit destructor for 'fDiffMultEffectMagnitude_H''
namespace f4m_142b9f670 {
// src: PC_PDB_2019 0x142a2bc40: fDiffMultEffectMagnitude_H. One definition, two functions: its dynamic initializer 0x142a2bc40 and its atexit
// destructor 0x142b9f670.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_H("fDiffMultEffectMagnitude_H", 1.0f);
}   // namespace f4m_142b9f670

// @f4 0x142b9f6a0
// `dynamic atexit destructor for 'fDiffMultEffectMagnitude_N''
namespace f4m_142b9f6b0 {
// src: PC_PDB_2019 0x142a2bcb0: fDiffMultEffectMagnitude_N. One definition, two functions: its dynamic initializer 0x142a2bcb0 and its atexit
// destructor 0x142b9f6b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_N("fDiffMultEffectMagnitude_N", 1.0f);
}   // namespace f4m_142b9f6b0

// @f4 0x142b9f6e0
// `dynamic atexit destructor for 'fDiffMultEffectMagnitude_SV''
namespace f4m_142b9f6f0 {
// src: PC_PDB_2019 0x142a2bd20: fDiffMultEffectMagnitude_SV. One definition, two functions: its dynamic initializer 0x142a2bd20 and its atexit
// destructor 0x142b9f6f0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_SV("fDiffMultEffectMagnitude_SV", 0.1f);
}   // namespace f4m_142b9f6f0

// @f4 0x142b9f720
// `dynamic atexit destructor for 'fDiffMultEffectMagnitude_TSV''
namespace f4m_142b9f730 {
// src: PC_PDB_2019 0x142a2bd90: fDiffMultEffectMagnitude_TSV. One definition, two functions: its dynamic initializer 0x142a2bd90 and its atexit
// destructor 0x142b9f730.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_TSV("fDiffMultEffectMagnitude_TSV", 0.1f);
}   // namespace f4m_142b9f730

// @f4 0x142b9f760
// `dynamic atexit destructor for 'fDiffMultEffectMagnitude_VE''
namespace f4m_142b9f770 {
// src: PC_PDB_2019 0x142a2be00: fDiffMultEffectMagnitude_VE. One definition, two functions: its dynamic initializer 0x142a2be00 and its atexit
// destructor 0x142b9f770.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VE("fDiffMultEffectMagnitude_VE", 1.0f);
}   // namespace f4m_142b9f770

// @f4 0x142b9f7a0
// `dynamic atexit destructor for 'fDiffMultEffectMagnitude_VH''
namespace f4m_142b9f7b0 {
// src: PC_PDB_2019 0x142a2be70: fDiffMultEffectMagnitude_VH. One definition, two functions: its dynamic initializer 0x142a2be70 and its atexit
// destructor 0x142b9f7b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VH("fDiffMultEffectMagnitude_VH", 1.0f);
}   // namespace f4m_142b9f7b0

// @f4 0x142b9f7e0
// `dynamic atexit destructor for 'fDiffMultHPByPC_E''
namespace f4m_142b9f7f0 {
// src: PC_PDB_2019 0x142a2bee0: fDiffMultHPByPC_E. One definition, two functions: its dynamic initializer 0x142a2bee0 and its atexit
// destructor 0x142b9f7f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_E("fDiffMultHPByPCE", 1.5f);
}   // namespace f4m_142b9f7f0

// @f4 0x142b9f820
// `dynamic atexit destructor for 'fDiffMultHPByPC_H''
namespace f4m_142b9f830 {
// src: PC_PDB_2019 0x142a2bf50: fDiffMultHPByPC_H. One definition, two functions: its dynamic initializer 0x142a2bf50 and its atexit
// destructor 0x142b9f830.
SettingT<GameSettingCollection> fDiffMultHPByPC_H("fDiffMultHPByPCH", 0.75f);
}   // namespace f4m_142b9f830

// @f4 0x142b9f860
// `dynamic atexit destructor for 'fDiffMultHPByPC_N''
namespace f4m_142b9f870 {
// src: PC_PDB_2019 0x142a2bfc0: fDiffMultHPByPC_N. One definition, two functions: its dynamic initializer 0x142a2bfc0 and its atexit
// destructor 0x142b9f870.
SettingT<GameSettingCollection> fDiffMultHPByPC_N("fDiffMultHPByPCN", 1.0f);
}   // namespace f4m_142b9f870

// @f4 0x142b9f8a0
// `dynamic atexit destructor for 'fDiffMultHPByPC_SV''
namespace f4m_142b9f8b0 {
// src: PC_PDB_2019 0x142a2c030: fDiffMultHPByPC_SV. One definition, two functions: its dynamic initializer 0x142a2c030 and its atexit
// destructor 0x142b9f8b0.
SettingT<GameSettingCollection> fDiffMultHPByPC_SV("fDiffMultHPByPCSV", 0.5f);
}   // namespace f4m_142b9f8b0

// @f4 0x142b9f8e0
// `dynamic atexit destructor for 'fDiffMultHPByPC_TSV''
namespace f4m_142b9f8f0 {
// src: PC_PDB_2019 0x142a2c0a0: fDiffMultHPByPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c0a0 and its atexit
// destructor 0x142b9f8f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_TSV("fDiffMultHPByPCTSV", 0.5f);
}   // namespace f4m_142b9f8f0

// @f4 0x142b9f920
// `dynamic atexit destructor for 'fDiffMultHPByPC_VE''
namespace f4m_142b9f930 {
// src: PC_PDB_2019 0x142a2c110: fDiffMultHPByPC_VE. One definition, two functions: its dynamic initializer 0x142a2c110 and its atexit
// destructor 0x142b9f930.
SettingT<GameSettingCollection> fDiffMultHPByPC_VE("fDiffMultHPByPCVE", 2.0f);
}   // namespace f4m_142b9f930

// @f4 0x142b9f960
// `dynamic atexit destructor for 'fDiffMultHPByPC_VH''
namespace f4m_142b9f970 {
// src: PC_PDB_2019 0x142a2c180: fDiffMultHPByPC_VH. One definition, two functions: its dynamic initializer 0x142a2c180 and its atexit
// destructor 0x142b9f970.
SettingT<GameSettingCollection> fDiffMultHPByPC_VH("fDiffMultHPByPCVH", 0.5f);
}   // namespace f4m_142b9f970

// @f4 0x142b9f9a0
// `dynamic atexit destructor for 'fDiffMultHPToPC_E''
namespace f4m_142b9f9b0 {
// src: PC_PDB_2019 0x142a2c1f0: fDiffMultHPToPC_E. One definition, two functions: its dynamic initializer 0x142a2c1f0 and its atexit
// destructor 0x142b9f9b0.
SettingT<GameSettingCollection> fDiffMultHPToPC_E("fDiffMultHPToPCE", 0.75f);
}   // namespace f4m_142b9f9b0

// @f4 0x142b9f9e0
// `dynamic atexit destructor for 'fDiffMultHPToPC_H''
namespace f4m_142b9f9f0 {
// src: PC_PDB_2019 0x142a2c260: fDiffMultHPToPC_H. One definition, two functions: its dynamic initializer 0x142a2c260 and its atexit
// destructor 0x142b9f9f0.
SettingT<GameSettingCollection> fDiffMultHPToPC_H("fDiffMultHPToPCH", 1.5f);
}   // namespace f4m_142b9f9f0

// @f4 0x142b9fa20
// `dynamic atexit destructor for 'fDiffMultHPToPC_N''
namespace f4m_142b9fa30 {
// src: PC_PDB_2019 0x142a2c2d0: fDiffMultHPToPC_N. One definition, two functions: its dynamic initializer 0x142a2c2d0 and its atexit
// destructor 0x142b9fa30.
SettingT<GameSettingCollection> fDiffMultHPToPC_N("fDiffMultHPToPCN", 1.0f);
}   // namespace f4m_142b9fa30

// @f4 0x142b9fa60
// `dynamic atexit destructor for 'fDiffMultHPToPC_SV''
namespace f4m_142b9fa70 {
// src: PC_PDB_2019 0x142a2c340: fDiffMultHPToPC_SV. One definition, two functions: its dynamic initializer 0x142a2c340 and its atexit
// destructor 0x142b9fa70.
SettingT<GameSettingCollection> fDiffMultHPToPC_SV("fDiffMultHPToPCSV", 2.0f);
}   // namespace f4m_142b9fa70

// @f4 0x142b9faa0
// `dynamic atexit destructor for 'fDiffMultHPToPC_TSV''
namespace f4m_142b9fab0 {
// src: PC_PDB_2019 0x142a2c3b0: fDiffMultHPToPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c3b0 and its atexit
// destructor 0x142b9fab0.
SettingT<GameSettingCollection> fDiffMultHPToPC_TSV("fDiffMultHPToPCTSV", 2.0f);
}   // namespace f4m_142b9fab0

// @f4 0x142b9fae0
// `dynamic atexit destructor for 'fDiffMultHPToPC_VE''
namespace f4m_142b9faf0 {
// src: PC_PDB_2019 0x142a2c420: fDiffMultHPToPC_VE. One definition, two functions: its dynamic initializer 0x142a2c420 and its atexit
// destructor 0x142b9faf0.
SettingT<GameSettingCollection> fDiffMultHPToPC_VE("fDiffMultHPToPCVE", 0.5f);
}   // namespace f4m_142b9faf0

// @f4 0x142b9fb20
// `dynamic atexit destructor for 'fDiffMultHPToPC_VH''
namespace f4m_142b9fb30 {
// src: PC_PDB_2019 0x142a2c490: fDiffMultHPToPC_VH. One definition, two functions: its dynamic initializer 0x142a2c490 and its atexit
// destructor 0x142b9fb30.
SettingT<GameSettingCollection> fDiffMultHPToPC_VH("fDiffMultHPToPCVH", 2.0f);
}   // namespace f4m_142b9fb30

// @f4 0x142b9fb60
// `dynamic atexit destructor for 'fDiffMultLegendaryChance_E''
namespace f4m_142b9fb70 {
// src: PC_PDB_2019 0x142a2c500: fDiffMultLegendaryChance_E. One definition, two functions: its dynamic initializer 0x142a2c500 and its atexit
// destructor 0x142b9fb70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_E("fDiffMultLegendaryChance_E", 1.0f);
}   // namespace f4m_142b9fb70

// @f4 0x142b9fba0
// `dynamic atexit destructor for 'fDiffMultLegendaryChance_H''
namespace f4m_142b9fbb0 {
// src: PC_PDB_2019 0x142a2c570: fDiffMultLegendaryChance_H. One definition, two functions: its dynamic initializer 0x142a2c570 and its atexit
// destructor 0x142b9fbb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_H("fDiffMultLegendaryChance_H", 5.0f);
}   // namespace f4m_142b9fbb0

// @f4 0x142b9fbe0
// `dynamic atexit destructor for 'fDiffMultLegendaryChance_N''
namespace f4m_142b9fbf0 {
// src: PC_PDB_2019 0x142a2c5e0: fDiffMultLegendaryChance_N. One definition, two functions: its dynamic initializer 0x142a2c5e0 and its atexit
// destructor 0x142b9fbf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_N("fDiffMultLegendaryChance_N", 2.0f);
}   // namespace f4m_142b9fbf0

// @f4 0x142b9fc20
// `dynamic atexit destructor for 'fDiffMultLegendaryChance_SV''
namespace f4m_142b9fc30 {
// src: PC_PDB_2019 0x142a2c650: fDiffMultLegendaryChance_SV. One definition, two functions: its dynamic initializer 0x142a2c650 and its atexit
// destructor 0x142b9fc30.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_SV("fDiffMultLegendaryChance_SV", 20.0f);
}   // namespace f4m_142b9fc30

// @f4 0x142b9fc60
// `dynamic atexit destructor for 'fDiffMultLegendaryChance_TSV''
namespace f4m_142b9fc70 {
// src: PC_PDB_2019 0x142a2c6c0: fDiffMultLegendaryChance_TSV. One definition, two functions: its dynamic initializer 0x142a2c6c0 and its atexit
// destructor 0x142b9fc70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_TSV("fDiffMultLegendaryChance_TSV", 20.0f);
}   // namespace f4m_142b9fc70

// @f4 0x142b9fca0
// `dynamic atexit destructor for 'fDiffMultLegendaryChance_VE''
namespace f4m_142b9fcb0 {
// src: PC_PDB_2019 0x142a2c730: fDiffMultLegendaryChance_VE. One definition, two functions: its dynamic initializer 0x142a2c730 and its atexit
// destructor 0x142b9fcb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VE("fDiffMultLegendaryChance_VE", 0.5f);
}   // namespace f4m_142b9fcb0

// @f4 0x142b9fce0
// `dynamic atexit destructor for 'fDiffMultLegendaryChance_VH''
namespace f4m_142b9fcf0 {
// src: PC_PDB_2019 0x142a2c7a0: fDiffMultLegendaryChance_VH. One definition, two functions: its dynamic initializer 0x142a2c7a0 and its atexit
// destructor 0x142b9fcf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VH("fDiffMultLegendaryChance_VH", 10.0f);
}   // namespace f4m_142b9fcf0

// @f4 0x142b9fd20
// `dynamic atexit destructor for 'fDiffMultLegendaryRarity_E''
namespace f4m_142b9fd30 {
// src: PC_PDB_2019 0x142a2c810: fDiffMultLegendaryRarity_E. One definition, two functions: its dynamic initializer 0x142a2c810 and its atexit
// destructor 0x142b9fd30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_E("fDiffMultLegendaryRarity_E", 5.0f);
}   // namespace f4m_142b9fd30

// @f4 0x142b9fd60
// `dynamic atexit destructor for 'fDiffMultLegendaryRarity_H''
namespace f4m_142b9fd70 {
// src: PC_PDB_2019 0x142a2c880: fDiffMultLegendaryRarity_H. One definition, two functions: its dynamic initializer 0x142a2c880 and its atexit
// destructor 0x142b9fd70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_H("fDiffMultLegendaryRarity_H", 1.0f);
}   // namespace f4m_142b9fd70

// @f4 0x142b9fda0
// `dynamic atexit destructor for 'fDiffMultLegendaryRarity_N''
namespace f4m_142b9fdb0 {
// src: PC_PDB_2019 0x142a2c8f0: fDiffMultLegendaryRarity_N. One definition, two functions: its dynamic initializer 0x142a2c8f0 and its atexit
// destructor 0x142b9fdb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_N("fDiffMultLegendaryRarity_N", 2.0f);
}   // namespace f4m_142b9fdb0

// @f4 0x142b9fde0
// `dynamic atexit destructor for 'fDiffMultLegendaryRarity_SV''
namespace f4m_142b9fdf0 {
// src: PC_PDB_2019 0x142a2c960: fDiffMultLegendaryRarity_SV. One definition, two functions: its dynamic initializer 0x142a2c960 and its atexit
// destructor 0x142b9fdf0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_SV("fDiffMultLegendaryRarity_SV", 0.1f);
}   // namespace f4m_142b9fdf0

// @f4 0x142b9fe20
// `dynamic atexit destructor for 'fDiffMultLegendaryRarity_TSV''
namespace f4m_142b9fe30 {
// src: PC_PDB_2019 0x142a2c9d0: fDiffMultLegendaryRarity_TSV. One definition, two functions: its dynamic initializer 0x142a2c9d0 and its atexit
// destructor 0x142b9fe30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_TSV("fDiffMultLegendaryRarity_TSV", 0.1f);
}   // namespace f4m_142b9fe30

// @f4 0x142b9fe60
// `dynamic atexit destructor for 'fDiffMultLegendaryRarity_VE''
namespace f4m_142b9fe70 {
// src: PC_PDB_2019 0x142a2ca40: fDiffMultLegendaryRarity_VE. One definition, two functions: its dynamic initializer 0x142a2ca40 and its atexit
// destructor 0x142b9fe70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VE("fDiffMultLegendaryRarity_VE", 10.0f);
}   // namespace f4m_142b9fe70

// @f4 0x142b9fea0
// `dynamic atexit destructor for 'fDiffMultLegendaryRarity_VH''
namespace f4m_142b9feb0 {
// src: PC_PDB_2019 0x142a2cab0: fDiffMultLegendaryRarity_VH. One definition, two functions: its dynamic initializer 0x142a2cab0 and its atexit
// destructor 0x142b9feb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VH("fDiffMultLegendaryRarity_VH", 0.5f);
}   // namespace f4m_142b9feb0

// @f4 0x142b9fee0
// `dynamic atexit destructor for 'fDiffMultXP_E''
namespace f4m_142b9fef0 {
// src: PC_PDB_2019 0x142a2cb20: fDiffMultXP_E. One definition, two functions: its dynamic initializer 0x142a2cb20 and its atexit
// destructor 0x142b9fef0.
SettingT<GameSettingCollection> fDiffMultXP_E("fDiffMultXPE", 0.75f);
}   // namespace f4m_142b9fef0

// @f4 0x142b9ff20
// `dynamic atexit destructor for 'fDiffMultXP_H''
namespace f4m_142b9ff30 {
// src: PC_PDB_2019 0x142a2cb90: fDiffMultXP_H. One definition, two functions: its dynamic initializer 0x142a2cb90 and its atexit
// destructor 0x142b9ff30.
SettingT<GameSettingCollection> fDiffMultXP_H("fDiffMultXPH", 1.5f);
}   // namespace f4m_142b9ff30

// @f4 0x142b9ff60
// `dynamic atexit destructor for 'fDiffMultXP_N''
namespace f4m_142b9ff70 {
// src: PC_PDB_2019 0x142a2cc00: fDiffMultXP_N. One definition, two functions: its dynamic initializer 0x142a2cc00 and its atexit
// destructor 0x142b9ff70.
SettingT<GameSettingCollection> fDiffMultXP_N("fDiffMultXPN", 1.0f);
}   // namespace f4m_142b9ff70

// @f4 0x142b9ffa0
// `dynamic atexit destructor for 'fDiffMultXP_SV''
namespace f4m_142b9ffb0 {
// src: PC_PDB_2019 0x142a2cc70: fDiffMultXP_SV. One definition, two functions: its dynamic initializer 0x142a2cc70 and its atexit
// destructor 0x142b9ffb0.
SettingT<GameSettingCollection> fDiffMultXP_SV("fDiffMultXPSV", 2.0f);
}   // namespace f4m_142b9ffb0

// @f4 0x142b9ffe0
// `dynamic atexit destructor for 'fDiffMultXP_TSV''
namespace f4m_142b9fff0 {
// src: PC_PDB_2019 0x142a2cce0: fDiffMultXP_TSV. One definition, two functions: its dynamic initializer 0x142a2cce0 and its atexit
// destructor 0x142b9fff0.
SettingT<GameSettingCollection> fDiffMultXP_TSV("fDiffMultXPTSV", 2.0f);
}   // namespace f4m_142b9fff0

// @f4 0x142ba0020
// `dynamic atexit destructor for 'fDiffMultXP_VE''
namespace f4m_142ba0030 {
// src: PC_PDB_2019 0x142a2cd50: fDiffMultXP_VE. One definition, two functions: its dynamic initializer 0x142a2cd50 and its atexit
// destructor 0x142ba0030.
SettingT<GameSettingCollection> fDiffMultXP_VE("fDiffMultXPVE", 0.5f);
}   // namespace f4m_142ba0030

// @f4 0x142ba0060
// `dynamic atexit destructor for 'fDiffMultXP_VH''
namespace f4m_142ba0070 {
// src: PC_PDB_2019 0x142a2cdc0: fDiffMultXP_VH. One definition, two functions: its dynamic initializer 0x142a2cdc0 and its atexit
// destructor 0x142ba0070.
SettingT<GameSettingCollection> fDiffMultXP_VH("fDiffMultXPVH", 2.0f);
}   // namespace f4m_142ba0070

// @f4 0x142ba00a0
// `dynamic atexit destructor for 'fDifficultyDefaultValue''
namespace f4m_142ba00b0 {
// src: PC_PDB_2019 0x142a2ce30: fDifficultyDefaultValue. One definition, two functions: its dynamic initializer 0x142a2ce30 and its atexit
// destructor 0x142ba00b0.
SettingT<GameSettingCollection> fDifficultyDefaultValue("fDifficultyDefaultValue", 0.0f);
}   // namespace f4m_142ba00b0

// @f4 0x142ba00e0
// `dynamic atexit destructor for 'fDifficultyMaxValue''
namespace f4m_142ba00f0 {
// src: PC_PDB_2019 0x142a2cea0: fDifficultyMaxValue. One definition, two functions: its dynamic initializer 0x142a2cea0 and its atexit
// destructor 0x142ba00f0.
SettingT<GameSettingCollection> fDifficultyMaxValue("fDifficultyMaxValue", 2.0f);
}   // namespace f4m_142ba00f0

// @f4 0x142ba0120
// `dynamic atexit destructor for 'fDifficultyMinValue''
namespace f4m_142ba0130 {
// src: PC_PDB_2019 0x142a2cf10: fDifficultyMinValue. One definition, two functions: its dynamic initializer 0x142a2cf10 and its atexit
// destructor 0x142ba0130.
SettingT<GameSettingCollection> fDifficultyMinValue("fDifficultyMinValue", -2.0f);
}   // namespace f4m_142ba0130

// @f4 0x142ba0160
// `dynamic atexit destructor for 'fDisenchantSkillUse''
namespace f4m_142ba0170 {
// src: PC_PDB_2019 0x142a2cf80: fDisenchantSkillUse. One definition, two functions: its dynamic initializer 0x142a2cf80 and its atexit
// destructor 0x142ba0170.
SettingT<GameSettingCollection> fDisenchantSkillUse("fDisenchantSkillUse", 6.0f);
}   // namespace f4m_142ba0170

// @f4 0x142ba01a0
// `dynamic atexit destructor for 'fDistanceAutomaticallyActivateDoor''
namespace f4m_142ba01b0 {
// src: PC_PDB_2019 0x142a2cff0: fDistanceAutomaticallyActivateDoor. One definition, two functions: its dynamic initializer 0x142a2cff0 and its atexit
// destructor 0x142ba01b0.
SettingT<GameSettingCollection> fDistanceAutomaticallyActivateDoor("fDistanceAutomaticallyActivateDoor", 250.0f);
}   // namespace f4m_142ba01b0

// @f4 0x142ba01e0
// `dynamic atexit destructor for 'fDistanceFadeActorAutoLoadDoor''
namespace f4m_142ba01f0 {
// src: PC_PDB_2019 0x142a2d060: fDistanceFadeActorAutoLoadDoor. One definition, two functions: its dynamic initializer 0x142a2d060 and its atexit
// destructor 0x142ba01f0.
SettingT<GameSettingCollection> fDistanceFadeActorAutoLoadDoor("fDistanceFadeActorAutoLoadDoor", 150.0f);
}   // namespace f4m_142ba01f0

// @f4 0x142ba0220
// `dynamic atexit destructor for 'fEnchantingCostExponent''
namespace f4m_142ba0230 {
// src: PC_PDB_2019 0x142a2d0d0: fEnchantingCostExponent. One definition, two functions: its dynamic initializer 0x142a2d0d0 and its atexit
// destructor 0x142ba0230.
SettingT<GameSettingCollection> fEnchantingCostExponent("fEnchantingCostExponent", 1.1f);
}   // namespace f4m_142ba0230

// @f4 0x142ba0260
// `dynamic atexit destructor for 'fEnchantingSkillCostBase''
namespace f4m_142ba0270 {
// src: PC_PDB_2019 0x142a2d140: fEnchantingSkillCostBase. One definition, two functions: its dynamic initializer 0x142a2d140 and its atexit
// destructor 0x142ba0270.
SettingT<GameSettingCollection> fEnchantingSkillCostBase("fEnchantingSkillCostBase", 0.005f);
}   // namespace f4m_142ba0270

// @f4 0x142ba02a0
// `dynamic atexit destructor for 'fEnchantingSkillCostMult''
namespace f4m_142ba02b0 {
// src: PC_PDB_2019 0x142a2d1b0: fEnchantingSkillCostMult. One definition, two functions: its dynamic initializer 0x142a2d1b0 and its atexit
// destructor 0x142ba02b0.
SettingT<GameSettingCollection> fEnchantingSkillCostMult("fEnchantingSkillCostMult", 3.0f);
}   // namespace f4m_142ba02b0

// @f4 0x142ba02e0
// `dynamic atexit destructor for 'fEnchantingSkillCostScale''
namespace f4m_142ba02f0 {
// src: PC_PDB_2019 0x142a2d220: fEnchantingSkillCostScale. One definition, two functions: its dynamic initializer 0x142a2d220 and its atexit
// destructor 0x142ba02f0.
SettingT<GameSettingCollection> fEnchantingSkillCostScale("fEnchantingSkillCostScale", 0.5f);
}   // namespace f4m_142ba02f0

// @f4 0x142ba0320
// `dynamic atexit destructor for 'fEnchantingSkillFactor''
namespace f4m_142ba0330 {
// src: PC_PDB_2019 0x142a2d290: fEnchantingSkillFactor. One definition, two functions: its dynamic initializer 0x142a2d290 and its atexit
// destructor 0x142ba0330.
SettingT<GameSettingCollection> fEnchantingSkillFactor("fEnchantingSkillFactor", 3.0f);
}   // namespace f4m_142ba0330

// @f4 0x142ba0360
// `dynamic atexit destructor for 'fEnchantmentEffectPointsMult''
namespace f4m_142ba0370 {
// src: PC_PDB_2019 0x142a2d300: fEnchantmentEffectPointsMult. One definition, two functions: its dynamic initializer 0x142a2d300 and its atexit
// destructor 0x142ba0370.
SettingT<GameSettingCollection> fEnchantmentEffectPointsMult("fEnchantmentEffectPointsMult", 0.4f);
}   // namespace f4m_142ba0370

// @f4 0x142ba03a0
// `dynamic atexit destructor for 'fEnchantmentPointsMult''
namespace f4m_142ba03b0 {
// src: PC_PDB_2019 0x142a2d370: fEnchantmentPointsMult. One definition, two functions: its dynamic initializer 0x142a2d370 and its atexit
// destructor 0x142ba03b0.
SettingT<GameSettingCollection> fEnchantmentPointsMult("fEnchantmentPointsMult", 0.4f);
}   // namespace f4m_142ba03b0

// @f4 0x142ba03e0
// `dynamic atexit destructor for 'fEssentialCompanionDeathTime''
namespace f4m_142ba03f0 {
// src: PC_PDB_2019 0x142a2d3e0: fEssentialCompanionDeathTime. One definition, two functions: its dynamic initializer 0x142a2d3e0 and its atexit
// destructor 0x142ba03f0.
SettingT<GameSettingCollection> fEssentialCompanionDeathTime("fEssentialCompanionDeathTime", 10.0f);
}   // namespace f4m_142ba03f0

// @f4 0x142ba0420
// `dynamic atexit destructor for 'fEssentialDeathTime''
namespace f4m_142ba0430 {
// src: PC_PDB_2019 0x142a2d450: fEssentialDeathTime. One definition, two functions: its dynamic initializer 0x142a2d450 and its atexit
// destructor 0x142ba0430.
SettingT<GameSettingCollection> fEssentialDeathTime("fEssentialDeathTime", 30.0f);
}   // namespace f4m_142ba0430

// @f4 0x142ba0460
// `dynamic atexit destructor for 'fEssentialHealthPercentReGain''
namespace f4m_142ba0470 {
// src: PC_PDB_2019 0x142a2d4c0: fEssentialHealthPercentReGain. One definition, two functions: its dynamic initializer 0x142a2d4c0 and its atexit
// destructor 0x142ba0470.
SettingT<GameSettingCollection> fEssentialHealthPercentReGain("fEssentialHealthPercentReGain", 0.3f);
}   // namespace f4m_142ba0470

// @f4 0x142ba04a0
// `dynamic atexit destructor for 'fEssentialStimpakTime''
namespace f4m_142ba04b0 {
// src: PC_PDB_2019 0x142a2d530: fEssentialStimpakTime. One definition, two functions: its dynamic initializer 0x142a2d530 and its atexit
// destructor 0x142ba04b0.
SettingT<GameSettingCollection> fEssentialStimpakTime("fEssentialStimpakTime", 2.0f);
}   // namespace f4m_142ba04b0

// @f4 0x142ba04e0
// `dynamic atexit destructor for 'fExplosionDecalMinObjectSize''
namespace f4m_142ba04f0 {
// src: PC_PDB_2019 0x142a2d5a0: fExplosionDecalMinObjectSize. One definition, two functions: its dynamic initializer 0x142a2d5a0 and its atexit
// destructor 0x142ba04f0.
SettingT<GameSettingCollection> fExplosionDecalMinObjectSize("fExplosionDecalMinObjectSize", 64.0f);
}   // namespace f4m_142ba04f0

// @f4 0x142ba0520
// `dynamic atexit destructor for 'fExplosionForceClutterUpBias''
namespace f4m_142ba0530 {
// src: PC_PDB_2019 0x142a2d610: fExplosionForceClutterUpBias. One definition, two functions: its dynamic initializer 0x142a2d610 and its atexit
// destructor 0x142ba0530.
SettingT<GameSettingCollection> fExplosionForceClutterUpBias("fExplosionForceClutterUpBias", 0.5f);
}   // namespace f4m_142ba0530

// @f4 0x142ba0560
// `dynamic atexit destructor for 'fExplosionForceKnockdownMinimum''
namespace f4m_142ba0570 {
// src: PC_PDB_2019 0x142a2d680: fExplosionForceKnockdownMinimum. One definition, two functions: its dynamic initializer 0x142a2d680 and its atexit
// destructor 0x142ba0570.
SettingT<GameSettingCollection> fExplosionForceKnockdownMinimum("fExplosionForceKnockdownMinimum", 0.15f);
}   // namespace f4m_142ba0570

// @f4 0x142ba05a0
// `dynamic atexit destructor for 'fExplosionForceMultAngular''
namespace f4m_142ba05b0 {
// src: PC_PDB_2019 0x142a2d6f0: fExplosionForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2d6f0 and its atexit
// destructor 0x142ba05b0.
SettingT<GameSettingCollection> fExplosionForceMultAngular("fExplosionForceMultAngular", 1.0f);
}   // namespace f4m_142ba05b0

// @f4 0x142ba05e0
// `dynamic atexit destructor for 'fExplosionForceMultLinear''
namespace f4m_142ba05f0 {
// src: PC_PDB_2019 0x142a2d760: fExplosionForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2d760 and its atexit
// destructor 0x142ba05f0.
SettingT<GameSettingCollection> fExplosionForceMultLinear("fExplosionForceMultLinear", 1.0f);
}   // namespace f4m_142ba05f0

// @f4 0x142ba0620
// `dynamic atexit destructor for 'fExplosionImageSpaceSwapPower''
namespace f4m_142ba0630 {
// src: PC_PDB_2019 0x142a2d7d0: fExplosionImageSpaceSwapPower. One definition, two functions: its dynamic initializer 0x142a2d7d0 and its atexit
// destructor 0x142ba0630.
SettingT<GameSettingCollection> fExplosionImageSpaceSwapPower("fExplosionImageSpaceSwapPower", 0.6f);
}   // namespace f4m_142ba0630

// @f4 0x142ba0660
// `dynamic atexit destructor for 'fExplosionKnockStateExplodeDownTime''
namespace f4m_142ba0670 {
// src: PC_PDB_2019 0x142a2d840: fExplosionKnockStateExplodeDownTime. One definition, two functions: its dynamic initializer 0x142a2d840 and its atexit
// destructor 0x142ba0670.
SettingT<GameSettingCollection> fExplosionKnockStateExplodeDownTime("fExplosionKnockStateExplodeDownTime", 15.0f);
}   // namespace f4m_142ba0670

// @f4 0x142ba06a0
// `dynamic atexit destructor for 'fExplosionLOSBuffer''
namespace f4m_142ba06b0 {
// src: PC_PDB_2019 0x142a2d8b0: fExplosionLOSBuffer. One definition, two functions: its dynamic initializer 0x142a2d8b0 and its atexit
// destructor 0x142ba06b0.
SettingT<GameSettingCollection> fExplosionLOSBuffer("fExplosionLOSBuffer", 3.0f);
}   // namespace f4m_142ba06b0

// @f4 0x142ba06e0
// `dynamic atexit destructor for 'fExplosionLOSBufferDistance''
namespace f4m_142ba06f0 {
// src: PC_PDB_2019 0x142a2d920: fExplosionLOSBufferDistance. One definition, two functions: its dynamic initializer 0x142a2d920 and its atexit
// destructor 0x142ba06f0.
SettingT<GameSettingCollection> fExplosionLOSBufferDistance("fExplosionLOSBufferDistance", 24.0f);
}   // namespace f4m_142ba06f0

// @f4 0x142ba0720
// `dynamic atexit destructor for 'fExplosionMaxImpulse''
namespace f4m_142ba0730 {
// src: PC_PDB_2019 0x142a2d990: fExplosionMaxImpulse. One definition, two functions: its dynamic initializer 0x142a2d990 and its atexit
// destructor 0x142ba0730.
SettingT<GameSettingCollection> fExplosionMaxImpulse("fExplosionMaxImpulse", 8000.0f);
}   // namespace f4m_142ba0730

// @f4 0x142ba0760
// `dynamic atexit destructor for 'fExplosionSourceRefMult''
namespace f4m_142ba0770 {
// src: PC_PDB_2019 0x142a2da00: fExplosionSourceRefMult. One definition, two functions: its dynamic initializer 0x142a2da00 and its atexit
// destructor 0x142ba0770.
SettingT<GameSettingCollection> fExplosionSourceRefMult("fExplosionSourceRefMult", 1.0f);
}   // namespace f4m_142ba0770

// @f4 0x142ba07a0
// `dynamic atexit destructor for 'fExplosionSplashRadius''
namespace f4m_142ba07b0 {
// src: PC_PDB_2019 0x142a2da70: fExplosionSplashRadius. One definition, two functions: its dynamic initializer 0x142a2da70 and its atexit
// destructor 0x142ba07b0.
SettingT<GameSettingCollection> fExplosionSplashRadius("fExplosionSplashRadius", 1.0f);
}   // namespace f4m_142ba07b0

// @f4 0x142ba07e0
// `dynamic atexit destructor for 'fExplosionWaterRadiusRatio''
namespace f4m_142ba07f0 {
// src: PC_PDB_2019 0x142a2dae0: fExplosionWaterRadiusRatio. One definition, two functions: its dynamic initializer 0x142a2dae0 and its atexit
// destructor 0x142ba07f0.
SettingT<GameSettingCollection> fExplosionWaterRadiusRatio("fExplosionWaterRadiusRatio", 0.75f);
}   // namespace f4m_142ba07f0

// @f4 0x142ba0820
// `dynamic atexit destructor for 'fFallLegDamageMult''
namespace f4m_142ba0830 {
// src: PC_PDB_2019 0x142a2db50: fFallLegDamageMult. One definition, two functions: its dynamic initializer 0x142a2db50 and its atexit
// destructor 0x142ba0830.
SettingT<GameSettingCollection> fFallLegDamageMult("fFallLegDamageMult", 0.5f);
}   // namespace f4m_142ba0830

// @f4 0x142ba0860
// `dynamic atexit destructor for 'fFastTravelSpeedMult''
namespace f4m_142ba0870 {
// src: PC_PDB_2019 0x142a2dbc0: fFastTravelSpeedMult. One definition, two functions: its dynamic initializer 0x142a2dbc0 and its atexit
// destructor 0x142ba0870.
SettingT<GameSettingCollection> fFastTravelSpeedMult("fFastTravelSpeedMult", 1.0f);
}   // namespace f4m_142ba0870

// @f4 0x142ba08a0
// `dynamic atexit destructor for 'fFeetUnderwaterThreshold''
namespace f4m_142ba08b0 {
// src: PC_PDB_2019 0x142a2dc30: fFeetUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a2dc30 and its atexit
// destructor 0x142ba08b0.
SettingT<GameSettingCollection> fFeetUnderwaterThreshold("fFeetUnderwaterThreshold", 0.3f);
}   // namespace f4m_142ba08b0

// @f4 0x142ba08e0
// `dynamic atexit destructor for 'fGameOutofDialogueCameraMenuTimer''
namespace f4m_142ba08f0 {
// src: PC_PDB_2019 0x142a2dca0: fGameOutofDialogueCameraMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dca0 and its atexit
// destructor 0x142ba08f0.
SettingT<GameSettingCollection> fGameOutofDialogueCameraMenuTimer("fGameOutofDialogueCameraMenuTimer", 0.1f);
}   // namespace f4m_142ba08f0

// @f4 0x142ba0920
// `dynamic atexit destructor for 'fGameOutofDialogueMenuTimer''
namespace f4m_142ba0930 {
// src: PC_PDB_2019 0x142a2dd10: fGameOutofDialogueMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dd10 and its atexit
// destructor 0x142ba0930.
SettingT<GameSettingCollection> fGameOutofDialogueMenuTimer("fGameOutofDialogueMenuTimer", 25.0f);
}   // namespace f4m_142ba0930

// @f4 0x142ba0960
// `dynamic atexit destructor for 'fGameplayImpulseMinMass''
namespace f4m_142ba0970 {
// src: PC_PDB_2019 0x142a2dd80: fGameplayImpulseMinMass. One definition, two functions: its dynamic initializer 0x142a2dd80 and its atexit
// destructor 0x142ba0970.
SettingT<GameSettingCollection> fGameplayImpulseMinMass("fGameplayImpulseMinMass", 5.0f);
}   // namespace f4m_142ba0970

// @f4 0x142ba09a0
// `dynamic atexit destructor for 'fGameplayImpulseMultBiped''
namespace f4m_142ba09b0 {
// src: PC_PDB_2019 0x142a2ddf0: fGameplayImpulseMultBiped. One definition, two functions: its dynamic initializer 0x142a2ddf0 and its atexit
// destructor 0x142ba09b0.
SettingT<GameSettingCollection> fGameplayImpulseMultBiped("fGameplayImpulseMultBiped", 0.2f);
}   // namespace f4m_142ba09b0

// @f4 0x142ba09e0
// `dynamic atexit destructor for 'fGameplayImpulseMultClutter''
namespace f4m_142ba09f0 {
// src: PC_PDB_2019 0x142a2de60: fGameplayImpulseMultClutter. One definition, two functions: its dynamic initializer 0x142a2de60 and its atexit
// destructor 0x142ba09f0.
SettingT<GameSettingCollection> fGameplayImpulseMultClutter("fGameplayImpulseMultClutter", 1.0f);
}   // namespace f4m_142ba09f0

// @f4 0x142ba0a20
// `dynamic atexit destructor for 'fGameplayImpulseMultDebrisLarge''
namespace f4m_142ba0a30 {
// src: PC_PDB_2019 0x142a2ded0: fGameplayImpulseMultDebrisLarge. One definition, two functions: its dynamic initializer 0x142a2ded0 and its atexit
// destructor 0x142ba0a30.
SettingT<GameSettingCollection> fGameplayImpulseMultDebrisLarge("fGameplayImpulseMultDebrisLarge", 1.0f);
}   // namespace f4m_142ba0a30

// @f4 0x142ba0a60
// `dynamic atexit destructor for 'fGameplayImpulseMultProp''
namespace f4m_142ba0a70 {
// src: PC_PDB_2019 0x142a2df40: fGameplayImpulseMultProp. One definition, two functions: its dynamic initializer 0x142a2df40 and its atexit
// destructor 0x142ba0a70.
SettingT<GameSettingCollection> fGameplayImpulseMultProp("fGameplayImpulseMultProp", 0.1f);
}   // namespace f4m_142ba0a70

// @f4 0x142ba0aa0
// `dynamic atexit destructor for 'fGameplayImpulseMultTrap''
namespace f4m_142ba0ab0 {
// src: PC_PDB_2019 0x142a2dfb0: fGameplayImpulseMultTrap. One definition, two functions: its dynamic initializer 0x142a2dfb0 and its atexit
// destructor 0x142ba0ab0.
SettingT<GameSettingCollection> fGameplayImpulseMultTrap("fGameplayImpulseMultTrap", 0.15f);
}   // namespace f4m_142ba0ab0

// @f4 0x142ba0ae0
// `dynamic atexit destructor for 'fGameplayImpulseScale''
namespace f4m_142ba0af0 {
// src: PC_PDB_2019 0x142a2e020: fGameplayImpulseScale. One definition, two functions: its dynamic initializer 0x142a2e020 and its atexit
// destructor 0x142ba0af0.
SettingT<GameSettingCollection> fGameplayImpulseScale("fGameplayImpulseScale", 150.0f);
}   // namespace f4m_142ba0af0

// @f4 0x142ba0b20
// `dynamic atexit destructor for 'fGameplaySpeakingEmotionMaxChangeValue''
namespace f4m_142ba0b30 {
// src: PC_PDB_2019 0x142a2e090: fGameplaySpeakingEmotionMaxChangeValue. One definition, two functions: its dynamic initializer 0x142a2e090 and its atexit
// destructor 0x142ba0b30.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMaxChangeValue("fGameplaySpeakingEmotionMaxChangeValue", 1.5f);
}   // namespace f4m_142ba0b30

// @f4 0x142ba0b60
// `dynamic atexit destructor for 'fGameplaySpeakingEmotionMinChangeValue''
namespace f4m_142ba0b70 {
// src: PC_PDB_2019 0x142a2e100: fGameplaySpeakingEmotionMinChangeValue. One definition, two functions: its dynamic initializer 0x142a2e100 and its atexit
// destructor 0x142ba0b70.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMinChangeValue("fGameplaySpeakingEmotionMinChangeValue", 0.0f);
}   // namespace f4m_142ba0b70

// @f4 0x142ba0ba0
// `dynamic atexit destructor for 'fGameplayVoiceFilePadding''
namespace f4m_142ba0bb0 {
// src: PC_PDB_2019 0x142a2e170: fGameplayVoiceFilePadding. One definition, two functions: its dynamic initializer 0x142a2e170 and its atexit
// destructor 0x142ba0bb0.
SettingT<GameSettingCollection> fGameplayVoiceFilePadding("fGameplayVoiceFilePadding", 0.0f);
}   // namespace f4m_142ba0bb0

// @f4 0x142ba0be0
// `dynamic atexit destructor for 'fGameplayiSpeakingEmotionMaxDeltaChange''
namespace f4m_142ba0bf0 {
// src: PC_PDB_2019 0x142a2e1e0: fGameplayiSpeakingEmotionMaxDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e1e0 and its atexit
// destructor 0x142ba0bf0.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMaxDeltaChange("fGameplayiSpeakingEmotionMaxDeltaChange", 30.0f);
}   // namespace f4m_142ba0bf0

// @f4 0x142ba0c20
// `dynamic atexit destructor for 'fGameplayiSpeakingEmotionMinDeltaChange''
namespace f4m_142ba0c30 {
// src: PC_PDB_2019 0x142a2e250: fGameplayiSpeakingEmotionMinDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e250 and its atexit
// destructor 0x142ba0c30.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMinDeltaChange("fGameplayiSpeakingEmotionMinDeltaChange", 30.0f);
}   // namespace f4m_142ba0c30

// @f4 0x142ba0c60
// `dynamic atexit destructor for 'fGrabMaxWeightRunning''
namespace f4m_142ba0c70 {
// src: PC_PDB_2019 0x142a2e2c0: fGrabMaxWeightRunning. One definition, two functions: its dynamic initializer 0x142a2e2c0 and its atexit
// destructor 0x142ba0c70.
SettingT<GameSettingCollection> fGrabMaxWeightRunning("fGrabMaxWeightRunning", 50.0f);
}   // namespace f4m_142ba0c70

// @f4 0x142ba0ca0
// `dynamic atexit destructor for 'fGrabMaxWeightWalking''
namespace f4m_142ba0cb0 {
// src: PC_PDB_2019 0x142a2e330: fGrabMaxWeightWalking. One definition, two functions: its dynamic initializer 0x142a2e330 and its atexit
// destructor 0x142ba0cb0.
SettingT<GameSettingCollection> fGrabMaxWeightWalking("fGrabMaxWeightWalking", 100.0f);
}   // namespace f4m_142ba0cb0

// @f4 0x142ba0ce0
// `dynamic atexit destructor for 'fHackingExperienceBase''
namespace f4m_142ba0cf0 {
// src: PC_PDB_2019 0x142a2e3a0: fHackingExperienceBase. One definition, two functions: its dynamic initializer 0x142a2e3a0 and its atexit
// destructor 0x142ba0cf0.
SettingT<GameSettingCollection> fHackingExperienceBase("fHackingExperienceBase", 10.0f);
}   // namespace f4m_142ba0cf0

// @f4 0x142ba0d20
// `dynamic atexit destructor for 'fHazardDropMaxDistance''
namespace f4m_142ba0d30 {
// src: PC_PDB_2019 0x142a2e410: fHazardDropMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e410 and its atexit
// destructor 0x142ba0d30.
SettingT<GameSettingCollection> fHazardDropMaxDistance("fHazardDropMaxDistance", 1024.0f);
}   // namespace f4m_142ba0d30

// @f4 0x142ba0d60
// `dynamic atexit destructor for 'fHorseMountOffsetX''
namespace f4m_142ba0d70 {
// src: PC_PDB_2019 0x142a2e480: fHorseMountOffsetX. One definition, two functions: its dynamic initializer 0x142a2e480 and its atexit
// destructor 0x142ba0d70.
SettingT<GameSettingCollection> fHorseMountOffsetX("fHorseMountOffsetX", -63.479f);
}   // namespace f4m_142ba0d70

// @f4 0x142ba0da0
// `dynamic atexit destructor for 'fHorseMountOffsetY''
namespace f4m_142ba0db0 {
// src: PC_PDB_2019 0x142a2e4f0: fHorseMountOffsetY. One definition, two functions: its dynamic initializer 0x142a2e4f0 and its atexit
// destructor 0x142ba0db0.
SettingT<GameSettingCollection> fHorseMountOffsetY("fHorseMountOffsetY", 0.0f);
}   // namespace f4m_142ba0db0

// @f4 0x142ba0de0
// `dynamic atexit destructor for 'fHostileActorExteriorDistance''
namespace f4m_142ba0df0 {
// src: PC_PDB_2019 0x142a2e560: fHostileActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e560 and its atexit
// destructor 0x142ba0df0.
SettingT<GameSettingCollection> fHostileActorExteriorDistance("fHostileActorExteriorDistance", 3000.0f);
}   // namespace f4m_142ba0df0

// @f4 0x142ba0e20
// `dynamic atexit destructor for 'fHostileActorInteriorDistance''
namespace f4m_142ba0e30 {
// src: PC_PDB_2019 0x142a2e5d0: fHostileActorInteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e5d0 and its atexit
// destructor 0x142ba0e30.
SettingT<GameSettingCollection> fHostileActorInteriorDistance("fHostileActorInteriorDistance", 2000.0f);
}   // namespace f4m_142ba0e30

// @f4 0x142ba0e60
// `dynamic atexit destructor for 'fHostileFlyingActorExteriorDistance''
namespace f4m_142ba0e70 {
// src: PC_PDB_2019 0x142a2e640: fHostileFlyingActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e640 and its atexit
// destructor 0x142ba0e70.
SettingT<GameSettingCollection> fHostileFlyingActorExteriorDistance("fHostileFlyingActorExteriorDistance", 15000.0f);
}   // namespace f4m_142ba0e70

// @f4 0x142ba0ea0
// `dynamic atexit destructor for 'fImpactShaderMaxDistance''
namespace f4m_142ba0eb0 {
// src: PC_PDB_2019 0x142a2e6b0: fImpactShaderMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e6b0 and its atexit
// destructor 0x142ba0eb0.
SettingT<GameSettingCollection> fImpactShaderMaxDistance("fImpactShaderMaxDistance", 5000.0f);
}   // namespace f4m_142ba0eb0

// @f4 0x142ba0ee0
// `dynamic atexit destructor for 'fImpactShaderMaxMagnitude''
namespace f4m_142ba0ef0 {
// src: PC_PDB_2019 0x142a2e720: fImpactShaderMaxMagnitude. One definition, two functions: its dynamic initializer 0x142a2e720 and its atexit
// destructor 0x142ba0ef0.
SettingT<GameSettingCollection> fImpactShaderMaxMagnitude("fImpactShaderMaxMagnitude", 5.0f);
}   // namespace f4m_142ba0ef0

// @f4 0x142ba0f20
// `dynamic atexit destructor for 'fImpactShaderMinMagnitude''
namespace f4m_142ba0f30 {
// src: PC_PDB_2019 0x142a2e790: fImpactShaderMinMagnitude. One definition, two functions: its dynamic initializer 0x142a2e790 and its atexit
// destructor 0x142ba0f30.
SettingT<GameSettingCollection> fImpactShaderMinMagnitude("fImpactShaderMinMagnitude", 0.1f);
}   // namespace f4m_142ba0f30

// @f4 0x142ba0f60
// `dynamic atexit destructor for 'fItemRepairCostMult''
namespace f4m_142ba0f70 {
// src: PC_PDB_2019 0x142a2e800: fItemRepairCostMult. One definition, two functions: its dynamic initializer 0x142a2e800 and its atexit
// destructor 0x142ba0f70.
SettingT<GameSettingCollection> fItemRepairCostMult("fItemRepairCostMult", 1.0f);
}   // namespace f4m_142ba0f70

// @f4 0x142ba0fa0
// `dynamic atexit destructor for 'fJumpDoubleMult''
namespace f4m_142ba0fb0 {
// src: PC_PDB_2019 0x142a2e870: fJumpDoubleMult. One definition, two functions: its dynamic initializer 0x142a2e870 and its atexit
// destructor 0x142ba0fb0.
SettingT<GameSettingCollection> fJumpDoubleMult("fJumpDoubleMult", 0.5f);
}   // namespace f4m_142ba0fb0

// @f4 0x142ba0fe0
// `dynamic atexit destructor for 'fJumpFallHeightExponent''
namespace f4m_142ba0ff0 {
// src: PC_PDB_2019 0x142a2e8e0: fJumpFallHeightExponent. One definition, two functions: its dynamic initializer 0x142a2e8e0 and its atexit
// destructor 0x142ba0ff0.
SettingT<GameSettingCollection> fJumpFallHeightExponent("fJumpFallHeightExponent", 1.65f);
}   // namespace f4m_142ba0ff0

// @f4 0x142ba1020
// `dynamic atexit destructor for 'fJumpFallHeightExponentNPC''
namespace f4m_142ba1030 {
// src: PC_PDB_2019 0x142a2e950: fJumpFallHeightExponentNPC. One definition, two functions: its dynamic initializer 0x142a2e950 and its atexit
// destructor 0x142ba1030.
SettingT<GameSettingCollection> fJumpFallHeightExponentNPC("fJumpFallHeightExponentNPC", 1.65f);
}   // namespace f4m_142ba1030

// @f4 0x142ba1060
// `dynamic atexit destructor for 'fJumpFallHeightMin''
namespace f4m_142ba1070 {
// src: PC_PDB_2019 0x142a2e9c0: fJumpFallHeightMin. One definition, two functions: its dynamic initializer 0x142a2e9c0 and its atexit
// destructor 0x142ba1070.
SettingT<GameSettingCollection> fJumpFallHeightMin("fJumpFallHeightMin", 600.0f);
}   // namespace f4m_142ba1070

// @f4 0x142ba10a0
// `dynamic atexit destructor for 'fJumpFallHeightMinNPC''
namespace f4m_142ba10b0 {
// src: PC_PDB_2019 0x142a2ea30: fJumpFallHeightMinNPC. One definition, two functions: its dynamic initializer 0x142a2ea30 and its atexit
// destructor 0x142ba10b0.
SettingT<GameSettingCollection> fJumpFallHeightMinNPC("fJumpFallHeightMinNPC", 300.0f);
}   // namespace f4m_142ba10b0

// @f4 0x142ba10e0
// `dynamic atexit destructor for 'fJumpFallHeightMult''
namespace f4m_142ba10f0 {
// src: PC_PDB_2019 0x142a2eaa0: fJumpFallHeightMult. One definition, two functions: its dynamic initializer 0x142a2eaa0 and its atexit
// destructor 0x142ba10f0.
SettingT<GameSettingCollection> fJumpFallHeightMult("fJumpFallHeightMult", 0.1f);
}   // namespace f4m_142ba10f0

// @f4 0x142ba1120
// `dynamic atexit destructor for 'fJumpFallHeightMultNPC''
namespace f4m_142ba1130 {
// src: PC_PDB_2019 0x142a2eb10: fJumpFallHeightMultNPC. One definition, two functions: its dynamic initializer 0x142a2eb10 and its atexit
// destructor 0x142ba1130.
SettingT<GameSettingCollection> fJumpFallHeightMultNPC("fJumpFallHeightMultNPC", 0.1f);
}   // namespace f4m_142ba1130

// @f4 0x142ba1160
// `dynamic atexit destructor for 'fJumpFallRiderMult''
namespace f4m_142ba1170 {
// src: PC_PDB_2019 0x142a2eb80: fJumpFallRiderMult. One definition, two functions: its dynamic initializer 0x142a2eb80 and its atexit
// destructor 0x142ba1170.
SettingT<GameSettingCollection> fJumpFallRiderMult("fJumpFallRiderMult", 0.0f);
}   // namespace f4m_142ba1170

// @f4 0x142ba11a0
// `dynamic atexit destructor for 'fJumpFallSkillBase''
namespace f4m_142ba11b0 {
// src: PC_PDB_2019 0x142a2ebf0: fJumpFallSkillBase. One definition, two functions: its dynamic initializer 0x142a2ebf0 and its atexit
// destructor 0x142ba11b0.
SettingT<GameSettingCollection> fJumpFallSkillBase("fJumpFallSkillBase", 1.25f);
}   // namespace f4m_142ba11b0

// @f4 0x142ba11e0
// `dynamic atexit destructor for 'fJumpFallSkillMult''
namespace f4m_142ba11f0 {
// src: PC_PDB_2019 0x142a2ec60: fJumpFallSkillMult. One definition, two functions: its dynamic initializer 0x142a2ec60 and its atexit
// destructor 0x142ba11f0.
SettingT<GameSettingCollection> fJumpFallSkillMult("fJumpFallSkillMult", -0.01f);
}   // namespace f4m_142ba11f0

// @f4 0x142ba1220
// `dynamic atexit destructor for 'fJumpFallVelocityMin''
namespace f4m_142ba1230 {
// src: PC_PDB_2019 0x142a2ecd0: fJumpFallVelocityMin. One definition, two functions: its dynamic initializer 0x142a2ecd0 and its atexit
// destructor 0x142ba1230.
SettingT<GameSettingCollection> fJumpFallVelocityMin("fJumpFallVelocityMin", 600.0f);
}   // namespace f4m_142ba1230

// @f4 0x142ba1260
// `dynamic atexit destructor for 'fJumpHeightMin''
namespace f4m_142ba1270 {
// src: PC_PDB_2019 0x142a2ed40: fJumpHeightMin. One definition, two functions: its dynamic initializer 0x142a2ed40 and its atexit
// destructor 0x142ba1270.
SettingT<GameSettingCollection> fJumpHeightMin("fJumpHeightMin", 64.0f);
}   // namespace f4m_142ba1270

// @f4 0x142ba12a0
// `dynamic atexit destructor for 'fJumpMoveBase''
namespace f4m_142ba12b0 {
// src: PC_PDB_2019 0x142a2edb0: fJumpMoveBase. One definition, two functions: its dynamic initializer 0x142a2edb0 and its atexit
// destructor 0x142ba12b0.
SettingT<GameSettingCollection> fJumpMoveBase("fJumpMoveBase", 0.0f);
}   // namespace f4m_142ba12b0

// @f4 0x142ba12e0
// `dynamic atexit destructor for 'fJumpMoveMult''
namespace f4m_142ba12f0 {
// src: PC_PDB_2019 0x142a2ee20: fJumpMoveMult. One definition, two functions: its dynamic initializer 0x142a2ee20 and its atexit
// destructor 0x142ba12f0.
SettingT<GameSettingCollection> fJumpMoveMult("fJumpMoveMult", 0.3f);
}   // namespace f4m_142ba12f0

// @f4 0x142ba1320
// `dynamic atexit destructor for 'fJumpSwimmingMult''
namespace f4m_142ba1330 {
// src: PC_PDB_2019 0x142a2ee90: fJumpSwimmingMult. One definition, two functions: its dynamic initializer 0x142a2ee90 and its atexit
// destructor 0x142ba1330.
SettingT<GameSettingCollection> fJumpSwimmingMult("fJumpSwimmingMult", 2.0f);
}   // namespace f4m_142ba1330

// @f4 0x142ba1360
// `dynamic atexit destructor for 'fLethalFatigue''
namespace f4m_142ba1370 {
// src: PC_PDB_2019 0x142a2ef00: fLethalFatigue. One definition, two functions: its dynamic initializer 0x142a2ef00 and its atexit
// destructor 0x142ba1370.
SettingT<GameSettingCollection> fLethalFatigue("fLethalFatigue", 1000.0f);
}   // namespace f4m_142ba1370

// @f4 0x142ba13a0
// `dynamic atexit destructor for 'fLethalRads''
namespace f4m_142ba13b0 {
// src: PC_PDB_2019 0x142a2ef70: fLethalRads. One definition, two functions: its dynamic initializer 0x142a2ef70 and its atexit
// destructor 0x142ba13b0.
SettingT<GameSettingCollection> fLethalRads("fLethalRads", 1000.0f);
}   // namespace f4m_142ba13b0

// @f4 0x142ba13e0
// `dynamic atexit destructor for 'fLockMaxChance''
namespace f4m_142ba13f0 {
// src: PC_PDB_2019 0x142a2efe0: fLockMaxChance. One definition, two functions: its dynamic initializer 0x142a2efe0 and its atexit
// destructor 0x142ba13f0.
SettingT<GameSettingCollection> fLockMaxChance("fLockMaxChance", 1.0f);
}   // namespace f4m_142ba13f0

// @f4 0x142ba1420
// `dynamic atexit destructor for 'fLockMinChance''
namespace f4m_142ba1430 {
// src: PC_PDB_2019 0x142a2f050: fLockMinChance. One definition, two functions: its dynamic initializer 0x142a2f050 and its atexit
// destructor 0x142ba1430.
SettingT<GameSettingCollection> fLockMinChance("fLockMinChance", 0.0f);
}   // namespace f4m_142ba1430

// @f4 0x142ba1460
// `dynamic atexit destructor for 'fLockSkillBase''
namespace f4m_142ba1470 {
// src: PC_PDB_2019 0x142a2f0c0: fLockSkillBase. One definition, two functions: its dynamic initializer 0x142a2f0c0 and its atexit
// destructor 0x142ba1470.
SettingT<GameSettingCollection> fLockSkillBase("fLockSkillBase", 0.0f);
}   // namespace f4m_142ba1470

// @f4 0x142ba14a0
// `dynamic atexit destructor for 'fLockSkillMult''
namespace f4m_142ba14b0 {
// src: PC_PDB_2019 0x142a2f130: fLockSkillMult. One definition, two functions: its dynamic initializer 0x142a2f130 and its atexit
// destructor 0x142ba14b0.
SettingT<GameSettingCollection> fLockSkillMult("fLockSkillMult", 12.0f);
}   // namespace f4m_142ba14b0

// @f4 0x142ba14e0
// `dynamic atexit destructor for 'fLockpickBreakAdept''
namespace f4m_142ba14f0 {
// src: PC_PDB_2019 0x142a2f1a0: fLockpickBreakAdept. One definition, two functions: its dynamic initializer 0x142a2f1a0 and its atexit
// destructor 0x142ba14f0.
SettingT<GameSettingCollection> fLockpickBreakAdept("fLockpickBreakAdept", 0.75f);
}   // namespace f4m_142ba14f0

// @f4 0x142ba1520
// `dynamic atexit destructor for 'fLockpickBreakApprentice''
namespace f4m_142ba1530 {
// src: PC_PDB_2019 0x142a2f210: fLockpickBreakApprentice. One definition, two functions: its dynamic initializer 0x142a2f210 and its atexit
// destructor 0x142ba1530.
SettingT<GameSettingCollection> fLockpickBreakApprentice("fLockpickBreakApprentice", 1.0f);
}   // namespace f4m_142ba1530

// @f4 0x142ba1560
// `dynamic atexit destructor for 'fLockpickBreakExpert''
namespace f4m_142ba1570 {
// src: PC_PDB_2019 0x142a2f280: fLockpickBreakExpert. One definition, two functions: its dynamic initializer 0x142a2f280 and its atexit
// destructor 0x142ba1570.
SettingT<GameSettingCollection> fLockpickBreakExpert("fLockpickBreakExpert", 0.5f);
}   // namespace f4m_142ba1570

// @f4 0x142ba15a0
// `dynamic atexit destructor for 'fLockpickBreakMaster''
namespace f4m_142ba15b0 {
// src: PC_PDB_2019 0x142a2f2f0: fLockpickBreakMaster. One definition, two functions: its dynamic initializer 0x142a2f2f0 and its atexit
// destructor 0x142ba15b0.
SettingT<GameSettingCollection> fLockpickBreakMaster("fLockpickBreakMaster", 0.25f);
}   // namespace f4m_142ba15b0

// @f4 0x142ba15e0
// `dynamic atexit destructor for 'fLockpickBreakSkillBase''
namespace f4m_142ba15f0 {
// src: PC_PDB_2019 0x142a2f360: fLockpickBreakSkillBase. One definition, two functions: its dynamic initializer 0x142a2f360 and its atexit
// destructor 0x142ba15f0.
SettingT<GameSettingCollection> fLockpickBreakSkillBase("fLockpickBreakSkillBase", 1.0f);
}   // namespace f4m_142ba15f0

// @f4 0x142ba1620
// `dynamic atexit destructor for 'fLockpickBreakSkillMult''
namespace f4m_142ba1630 {
// src: PC_PDB_2019 0x142a2f3d0: fLockpickBreakSkillMult. One definition, two functions: its dynamic initializer 0x142a2f3d0 and its atexit
// destructor 0x142ba1630.
SettingT<GameSettingCollection> fLockpickBreakSkillMult("fLockpickBreakSkillMult", 0.005f);
}   // namespace f4m_142ba1630

// @f4 0x142ba1660
// `dynamic atexit destructor for 'fLockpickBrokenPicksMult''
namespace f4m_142ba1670 {
// src: PC_PDB_2019 0x142a2f440: fLockpickBrokenPicksMult. One definition, two functions: its dynamic initializer 0x142a2f440 and its atexit
// destructor 0x142ba1670.
SettingT<GameSettingCollection> fLockpickBrokenPicksMult("fLockpickBrokenPicksMult", 5.0f);
}   // namespace f4m_142ba1670

// @f4 0x142ba16a0
// `dynamic atexit destructor for 'fLockpickSkillPartialPickBase''
namespace f4m_142ba16b0 {
// src: PC_PDB_2019 0x142a2f4b0: fLockpickSkillPartialPickBase. One definition, two functions: its dynamic initializer 0x142a2f4b0 and its atexit
// destructor 0x142ba16b0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickBase("fLockpickSkillPartialPickBase", 1.0f);
}   // namespace f4m_142ba16b0

// @f4 0x142ba16e0
// `dynamic atexit destructor for 'fLockpickSkillPartialPickMult''
namespace f4m_142ba16f0 {
// src: PC_PDB_2019 0x142a2f520: fLockpickSkillPartialPickMult. One definition, two functions: its dynamic initializer 0x142a2f520 and its atexit
// destructor 0x142ba16f0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickMult("fLockpickSkillPartialPickMult", 0.0f);
}   // namespace f4m_142ba16f0

// @f4 0x142ba1720
// `dynamic atexit destructor for 'fLockpickSkillSweetSpotBase''
namespace f4m_142ba1730 {
// src: PC_PDB_2019 0x142a2f590: fLockpickSkillSweetSpotBase. One definition, two functions: its dynamic initializer 0x142a2f590 and its atexit
// destructor 0x142ba1730.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotBase("fLockpickSkillSweetSpotBase", 0.82f);
}   // namespace f4m_142ba1730

// @f4 0x142ba1760
// `dynamic atexit destructor for 'fLockpickSkillSweetSpotMult''
namespace f4m_142ba1770 {
// src: PC_PDB_2019 0x142a2f600: fLockpickSkillSweetSpotMult. One definition, two functions: its dynamic initializer 0x142a2f600 and its atexit
// destructor 0x142ba1770.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotMult("fLockpickSkillSweetSpotMult", 0.012f);
}   // namespace f4m_142ba1770

// @f4 0x142ba17a0
// `dynamic atexit destructor for 'fLockpickXPRewardAverage''
namespace f4m_142ba17b0 {
// src: PC_PDB_2019 0x142a2f670: fLockpickXPRewardAverage. One definition, two functions: its dynamic initializer 0x142a2f670 and its atexit
// destructor 0x142ba17b0.
SettingT<GameSettingCollection> fLockpickXPRewardAverage("fLockpickXPRewardAverage", 40.0f);
}   // namespace f4m_142ba17b0

// @f4 0x142ba17e0
// `dynamic atexit destructor for 'fLockpickXPRewardEasy''
namespace f4m_142ba17f0 {
// src: PC_PDB_2019 0x142a2f6e0: fLockpickXPRewardEasy. One definition, two functions: its dynamic initializer 0x142a2f6e0 and its atexit
// destructor 0x142ba17f0.
SettingT<GameSettingCollection> fLockpickXPRewardEasy("fLockpickXPRewardEasy", 30.0f);
}   // namespace f4m_142ba17f0

// @f4 0x142ba1820
// `dynamic atexit destructor for 'fLockpickXPRewardHard''
namespace f4m_142ba1830 {
// src: PC_PDB_2019 0x142a2f750: fLockpickXPRewardHard. One definition, two functions: its dynamic initializer 0x142a2f750 and its atexit
// destructor 0x142ba1830.
SettingT<GameSettingCollection> fLockpickXPRewardHard("fLockpickXPRewardHard", 50.0f);
}   // namespace f4m_142ba1830

// @f4 0x142ba1860
// `dynamic atexit destructor for 'fLockpickXPRewardVeryHard''
namespace f4m_142ba1870 {
// src: PC_PDB_2019 0x142a2f7c0: fLockpickXPRewardVeryHard. One definition, two functions: its dynamic initializer 0x142a2f7c0 and its atexit
// destructor 0x142ba1870.
SettingT<GameSettingCollection> fLockpickXPRewardVeryHard("fLockpickXPRewardVeryHard", 60.0f);
}   // namespace f4m_142ba1870

// @f4 0x142ba18a0
// `dynamic atexit destructor for 'fLowHealthTutorialPercentage''
namespace f4m_142ba18b0 {
// src: PC_PDB_2019 0x142a2f830: fLowHealthTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f830 and its atexit
// destructor 0x142ba18b0.
SettingT<GameSettingCollection> fLowHealthTutorialPercentage("fLowHealthTutorialPercentage", 0.25f);
}   // namespace f4m_142ba18b0

// @f4 0x142ba18e0
// `dynamic atexit destructor for 'fLowLevelNPCBaseHealthMult''
namespace f4m_142ba18f0 {
// src: PC_PDB_2019 0x142a2f8a0: fLowLevelNPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a2f8a0 and its atexit
// destructor 0x142ba18f0.
SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult("fLowLevelNPCBaseHealthMult", 0.25f);
}   // namespace f4m_142ba18f0

// @f4 0x142ba1920
// `dynamic atexit destructor for 'fLowMagickaTutorialPercentage''
namespace f4m_142ba1930 {
// src: PC_PDB_2019 0x142a2f910: fLowMagickaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f910 and its atexit
// destructor 0x142ba1930.
SettingT<GameSettingCollection> fLowMagickaTutorialPercentage("fLowMagickaTutorialPercentage", 0.25f);
}   // namespace f4m_142ba1930

// @f4 0x142ba1960
// `dynamic atexit destructor for 'fLowStaminaTutorialPercentage''
namespace f4m_142ba1970 {
// src: PC_PDB_2019 0x142a2f980: fLowStaminaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f980 and its atexit
// destructor 0x142ba1970.
SettingT<GameSettingCollection> fLowStaminaTutorialPercentage("fLowStaminaTutorialPercentage", 0.25f);
}   // namespace f4m_142ba1970

// @f4 0x142ba19a0
// `dynamic atexit destructor for 'fMinDistanceUseHorse''
namespace f4m_142ba19b0 {
// src: PC_PDB_2019 0x142a2fa10: fMinDistanceUseHorse. One definition, two functions: its dynamic initializer 0x142a2fa10 and its atexit
// destructor 0x142ba19b0.
SettingT<GameSettingCollection> fMinDistanceUseHorse("fMinDistanceUseHorse", 10000.0f);
}   // namespace f4m_142ba19b0

// @f4 0x142ba19e0
// `dynamic atexit destructor for 'fMoveCharRunBase''
namespace f4m_142ba19f0 {
// src: PC_PDB_2019 0x142a2fa80: fMoveCharRunBase. One definition, two functions: its dynamic initializer 0x142a2fa80 and its atexit
// destructor 0x142ba19f0.
SettingT<GameSettingCollection> fMoveCharRunBase("fMoveCharRunBase", 370.0f);
}   // namespace f4m_142ba19f0

// @f4 0x142ba1a20
// `dynamic atexit destructor for 'fMoveCharWalkBase''
namespace f4m_142ba1a30 {
// src: PC_PDB_2019 0x142a2faf0: fMoveCharWalkBase. One definition, two functions: its dynamic initializer 0x142a2faf0 and its atexit
// destructor 0x142ba1a30.
SettingT<GameSettingCollection> fMoveCharWalkBase("fMoveCharWalkBase", 85.0f);
}   // namespace f4m_142ba1a30

// @f4 0x142ba1a60
// `dynamic atexit destructor for 'fMoveEncumEffect''
namespace f4m_142ba1a70 {
// src: PC_PDB_2019 0x142a2fb60: fMoveEncumEffect. One definition, two functions: its dynamic initializer 0x142a2fb60 and its atexit
// destructor 0x142ba1a70.
SettingT<GameSettingCollection> fMoveEncumEffect("fMoveEncumEffect", 0.4f);
}   // namespace f4m_142ba1a70

// @f4 0x142ba1aa0
// `dynamic atexit destructor for 'fMoveEncumEffectNoWeapon''
namespace f4m_142ba1ab0 {
// src: PC_PDB_2019 0x142a2fbd0: fMoveEncumEffectNoWeapon. One definition, two functions: its dynamic initializer 0x142a2fbd0 and its atexit
// destructor 0x142ba1ab0.
SettingT<GameSettingCollection> fMoveEncumEffectNoWeapon("fMoveEncumEffectNoWeapon", 0.3f);
}   // namespace f4m_142ba1ab0

// @f4 0x142ba1ae0
// `dynamic atexit destructor for 'fMoveFlyRunMult''
namespace f4m_142ba1af0 {
// src: PC_PDB_2019 0x142a2fc40: fMoveFlyRunMult. One definition, two functions: its dynamic initializer 0x142a2fc40 and its atexit
// destructor 0x142ba1af0.
SettingT<GameSettingCollection> fMoveFlyRunMult("fMoveFlyRunMult", 20.0f);
}   // namespace f4m_142ba1af0

// @f4 0x142ba1b20
// `dynamic atexit destructor for 'fMoveFlyWalkMult''
namespace f4m_142ba1b30 {
// src: PC_PDB_2019 0x142a2fcb0: fMoveFlyWalkMult. One definition, two functions: its dynamic initializer 0x142a2fcb0 and its atexit
// destructor 0x142ba1b30.
SettingT<GameSettingCollection> fMoveFlyWalkMult("fMoveFlyWalkMult", 50.0f);
}   // namespace f4m_142ba1b30

// @f4 0x142ba1b60
// `dynamic atexit destructor for 'fMoveSprintMult''
namespace f4m_142ba1b70 {
// src: PC_PDB_2019 0x142a2fd20: fMoveSprintMult. One definition, two functions: its dynamic initializer 0x142a2fd20 and its atexit
// destructor 0x142ba1b70.
SettingT<GameSettingCollection> fMoveSprintMult("fMoveSprintMult", 1.3f);
}   // namespace f4m_142ba1b70

// @f4 0x142ba1ba0
// `dynamic atexit destructor for 'fMoveWeightFactorSpeedPercentageMin''
namespace f4m_142ba1bb0 {
// src: PC_PDB_2019 0x142a2fd90: fMoveWeightFactorSpeedPercentageMin. One definition, two functions: its dynamic initializer 0x142a2fd90 and its atexit
// destructor 0x142ba1bb0.
SettingT<GameSettingCollection> fMoveWeightFactorSpeedPercentageMin("fMoveWeightFactorSpeedPercentageMin", 0.5f);
}   // namespace f4m_142ba1bb0

// @f4 0x142ba1be0
// `dynamic atexit destructor for 'fMoveWeightMax''
namespace f4m_142ba1bf0 {
// src: PC_PDB_2019 0x142a2fe00: fMoveWeightMax. One definition, two functions: its dynamic initializer 0x142a2fe00 and its atexit
// destructor 0x142ba1bf0.
SettingT<GameSettingCollection> fMoveWeightMax("fMoveWeightMax", 150.0f);
}   // namespace f4m_142ba1bf0

// @f4 0x142ba1c20
// `dynamic atexit destructor for 'fMoveWeightMin''
namespace f4m_142ba1c30 {
// src: PC_PDB_2019 0x142a2fe70: fMoveWeightMin. One definition, two functions: its dynamic initializer 0x142a2fe70 and its atexit
// destructor 0x142ba1c30.
SettingT<GameSettingCollection> fMoveWeightMin("fMoveWeightMin", 0.0f);
}   // namespace f4m_142ba1c30

// @f4 0x142ba1c60
// `dynamic atexit destructor for 'fNPCAttributeHealthMult''
namespace f4m_142ba1c70 {
// src: PC_PDB_2019 0x142a2fee0: fNPCAttributeHealthMult. One definition, two functions: its dynamic initializer 0x142a2fee0 and its atexit
// destructor 0x142ba1c70.
SettingT<GameSettingCollection> fNPCAttributeHealthMult("fNPCAttributeHealthMult", 0.5f);
}   // namespace f4m_142ba1c70

// @f4 0x142ba1ca0
// `dynamic atexit destructor for 'fNPCBaseMagickaMult''
namespace f4m_142ba1cb0 {
// src: PC_PDB_2019 0x142a2ff50: fNPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a2ff50 and its atexit
// destructor 0x142ba1cb0.
SettingT<GameSettingCollection> fNPCBaseMagickaMult("fNPCBaseMagickaMult", 0.2f);
}   // namespace f4m_142ba1cb0

// @f4 0x142ba1ce0
// `dynamic atexit destructor for 'fNPCHealthLevelBonus''
namespace f4m_142ba1cf0 {
// src: PC_PDB_2019 0x142a2ffc0: fNPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a2ffc0 and its atexit
// destructor 0x142ba1cf0.
SettingT<GameSettingCollection> fNPCHealthLevelBonus("fNPCHealthLevelBonus", 5.0f);
}   // namespace f4m_142ba1cf0

// @f4 0x142ba1d20
// `dynamic atexit destructor for 'fNecksUnderwaterThreshold''
namespace f4m_142ba1d30 {
// src: PC_PDB_2019 0x142a30030: fNecksUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a30030 and its atexit
// destructor 0x142ba1d30.
SettingT<GameSettingCollection> fNecksUnderwaterThreshold("fNeckUnderwaterThreshold", 0.875f);
}   // namespace f4m_142ba1d30

// @f4 0x142ba1d60
// PowerArmor::`dynamic atexit destructor for 'fNewBatteryCapacity''
namespace f4m_142ba1d70 {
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

// src: STRING "fNewBatteryCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *PowerArmor_fNewBatteryCapacity;

void SettingDestructor_fNewBatteryCapacity()
{
    PowerArmor_fNewBatteryCapacity = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&PowerArmor_fNewBatteryCapacity);

    Setting_dtor(&PowerArmor_fNewBatteryCapacity);
}
}   // namespace f4m_142ba1d70

// @f4 0x142ba1da0
// `dynamic atexit destructor for 'fObjectHitH2HReach''
namespace f4m_142ba1db0 {
// src: PC_PDB_2019 0x142a30110: fObjectHitH2HReach. One definition, two functions: its dynamic initializer 0x142a30110 and its atexit
// destructor 0x142ba1db0.
SettingT<GameSettingCollection> fObjectHitH2HReach("fObjectHitH2HReach", 64.0f);
}   // namespace f4m_142ba1db0

// @f4 0x142ba1de0
// `dynamic atexit destructor for 'fObjectHitTwoHandReach''
namespace f4m_142ba1df0 {
// src: PC_PDB_2019 0x142a30180: fObjectHitTwoHandReach. One definition, two functions: its dynamic initializer 0x142a30180 and its atexit
// destructor 0x142ba1df0.
SettingT<GameSettingCollection> fObjectHitTwoHandReach("fObjectHitTwoHandReach", 112.0f);
}   // namespace f4m_142ba1df0

// @f4 0x142ba1e20
// `dynamic atexit destructor for 'fObjectHitWeaponReach''
namespace f4m_142ba1e30 {
// src: PC_PDB_2019 0x142a301f0: fObjectHitWeaponReach. One definition, two functions: its dynamic initializer 0x142a301f0 and its atexit
// destructor 0x142ba1e30.
SettingT<GameSettingCollection> fObjectHitWeaponReach("fObjectHitWeaponReach", 150.0f);
}   // namespace f4m_142ba1e30

// @f4 0x142ba1e60
// `dynamic atexit destructor for 'fOutOfBreathActionPointsRegenDelay''
namespace f4m_142ba1e70 {
// src: PC_PDB_2019 0x142a30260: fOutOfBreathActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a30260 and its atexit
// destructor 0x142ba1e70.
SettingT<GameSettingCollection> fOutOfBreathActionPointsRegenDelay("fOutOfBreathActionPointsRegenDelay", 2.0f);
}   // namespace f4m_142ba1e70

// @f4 0x142ba1ea0
// `dynamic atexit destructor for 'fPCBaseHealthMult''
namespace f4m_142ba1eb0 {
// src: PC_PDB_2019 0x142a302d0: fPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a302d0 and its atexit
// destructor 0x142ba1eb0.
SettingT<GameSettingCollection> fPCBaseHealthMult("fPCBaseHealthMult", 2.0f);
}   // namespace f4m_142ba1eb0

// @f4 0x142ba1ee0
// `dynamic atexit destructor for 'fPCBaseMagickaMult''
namespace f4m_142ba1ef0 {
// src: PC_PDB_2019 0x142a30340: fPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a30340 and its atexit
// destructor 0x142ba1ef0.
SettingT<GameSettingCollection> fPCBaseMagickaMult("fPCBaseMagickaMult", 0.5f);
}   // namespace f4m_142ba1ef0

// @f4 0x142ba1f20
// `dynamic atexit destructor for 'fPCHealthLevelBonus''
namespace f4m_142ba1f30 {
// src: PC_PDB_2019 0x142a303b0: fPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a303b0 and its atexit
// destructor 0x142ba1f30.
SettingT<GameSettingCollection> fPCHealthLevelBonus("fPCHealthLevelBonus", 5.0f);
}   // namespace f4m_142ba1f30

// @f4 0x142ba1f60
// `dynamic atexit destructor for 'fPainDelay''
namespace f4m_142ba1f70 {
// src: PC_PDB_2019 0x142a30420: fPainDelay. One definition, two functions: its dynamic initializer 0x142a30420 and its atexit
// destructor 0x142ba1f70.
SettingT<GameSettingCollection> fPainDelay("fPainDelay", 1.5f);
}   // namespace f4m_142ba1f70

// @f4 0x142ba1fa0
// `dynamic atexit destructor for 'fPartialPickAverage''
namespace f4m_142ba1fb0 {
// src: PC_PDB_2019 0x142a30490: fPartialPickAverage. One definition, two functions: its dynamic initializer 0x142a30490 and its atexit
// destructor 0x142ba1fb0.
SettingT<GameSettingCollection> fPartialPickAverage("fPartialPickAverage", 26.0f);
}   // namespace f4m_142ba1fb0

// @f4 0x142ba1fe0
// `dynamic atexit destructor for 'fPartialPickEasy''
namespace f4m_142ba1ff0 {
// src: PC_PDB_2019 0x142a30500: fPartialPickEasy. One definition, two functions: its dynamic initializer 0x142a30500 and its atexit
// destructor 0x142ba1ff0.
SettingT<GameSettingCollection> fPartialPickEasy("fPartialPickEasy", 26.0f);
}   // namespace f4m_142ba1ff0

// @f4 0x142ba2020
// `dynamic atexit destructor for 'fPartialPickHard''
namespace f4m_142ba2030 {
// src: PC_PDB_2019 0x142a30570: fPartialPickHard. One definition, two functions: its dynamic initializer 0x142a30570 and its atexit
// destructor 0x142ba2030.
SettingT<GameSettingCollection> fPartialPickHard("fPartialPickHard", 26.0f);
}   // namespace f4m_142ba2030

// @f4 0x142ba2060
// `dynamic atexit destructor for 'fPartialPickVeryHard''
namespace f4m_142ba2070 {
// src: PC_PDB_2019 0x142a305e0: fPartialPickVeryHard. One definition, two functions: its dynamic initializer 0x142a305e0 and its atexit
// destructor 0x142ba2070.
SettingT<GameSettingCollection> fPartialPickVeryHard("fPartialPickVeryHard", 26.0f);
}   // namespace f4m_142ba2070

// @f4 0x142ba20a0
// `dynamic atexit destructor for 'fPerkComponentRadarCheckDistance''
namespace f4m_142ba20b0 {
// src: PC_PDB_2019 0x142a30650: fPerkComponentRadarCheckDistance. One definition, two functions: its dynamic initializer 0x142a30650 and its atexit
// destructor 0x142ba20b0.
SettingT<GameSettingCollection> fPerkComponentRadarCheckDistance("fPerkComponentRadarCheckDistance", 192.0f);
}   // namespace f4m_142ba20b0

// @f4 0x142ba20e0
// `dynamic atexit destructor for 'fPerkComponentRadarDeactivateDistance''
namespace f4m_142ba20f0 {
// src: PC_PDB_2019 0x142a306c0: fPerkComponentRadarDeactivateDistance. One definition, two functions: its dynamic initializer 0x142a306c0 and its atexit
// destructor 0x142ba20f0.
SettingT<GameSettingCollection> fPerkComponentRadarDeactivateDistance("fPerkComponentRadarDeactivateDistance", 96.0f);
}   // namespace f4m_142ba20f0

// @f4 0x142ba2120
// `dynamic atexit destructor for 'fPerkComponentRadarVATSBrightness''
namespace f4m_142ba2130 {
// src: PC_PDB_2019 0x142a30730: fPerkComponentRadarVATSBrightness. One definition, two functions: its dynamic initializer 0x142a30730 and its atexit
// destructor 0x142ba2130.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness("fPerkComponentRadarVATSBrightness", 0.33f);
}   // namespace f4m_142ba2130

// @f4 0x142ba2160
// `dynamic atexit destructor for 'fPerkComponentRadarVATSBurstAmount''
namespace f4m_142ba2170 {
// src: PC_PDB_2019 0x142a307a0: fPerkComponentRadarVATSBurstAmount. One definition, two functions: its dynamic initializer 0x142a307a0 and its atexit
// destructor 0x142ba2170.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount("fPerkComponentRadarVATSBurstAmount", -1.5f);
}   // namespace f4m_142ba2170

// @f4 0x142ba21a0
// `dynamic atexit destructor for 'fPerkHeavyArmorExpertSpeedMult''
namespace f4m_142ba21b0 {
// src: PC_PDB_2019 0x142a30810: fPerkHeavyArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30810 and its atexit
// destructor 0x142ba21b0.
SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult("fPerkHeavyArmorExpertSpeedMult", 0.5f);
}   // namespace f4m_142ba21b0

// @f4 0x142ba21e0
// `dynamic atexit destructor for 'fPerkHeavyArmorJourneymanDamageMult''
namespace f4m_142ba21f0 {
// src: PC_PDB_2019 0x142a30880: fPerkHeavyArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30880 and its atexit
// destructor 0x142ba21f0.
SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult("fPerkHeavyArmorJourneymanDamageMult", 0.5f);
}   // namespace f4m_142ba21f0

// @f4 0x142ba2220
// `dynamic atexit destructor for 'fPerkHeavyArmorMasterSpeedMult''
namespace f4m_142ba2230 {
// src: PC_PDB_2019 0x142a308f0: fPerkHeavyArmorMasterSpeedMult. One definition, two functions: its dynamic initializer 0x142a308f0 and its atexit
// destructor 0x142ba2230.
SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult("fPerkHeavyArmorMasterSpeedMult", 0.0f);
}   // namespace f4m_142ba2230

// @f4 0x142ba2260
// `dynamic atexit destructor for 'fPerkHeavyArmorNoviceDamageMult''
namespace f4m_142ba2270 {
// src: PC_PDB_2019 0x142a30960: fPerkHeavyArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30960 and its atexit
// destructor 0x142ba2270.
SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult("fPerkHeavyArmorNoviceDamageMult", 1.5f);
}   // namespace f4m_142ba2270

// @f4 0x142ba22a0
// `dynamic atexit destructor for 'fPerkHeavyArmorSinkGravityMult''
namespace f4m_142ba22b0 {
// src: PC_PDB_2019 0x142a309d0: fPerkHeavyArmorSinkGravityMult. One definition, two functions: its dynamic initializer 0x142a309d0 and its atexit
// destructor 0x142ba22b0.
SettingT<GameSettingCollection> fPerkHeavyArmorSinkGravityMult("fPerkHeavyArmorSinkGravityMult", 15.0f);
}   // namespace f4m_142ba22b0

// @f4 0x142ba22e0
// `dynamic atexit destructor for 'fPerkLightArmorExpertSpeedMult''
namespace f4m_142ba22f0 {
// src: PC_PDB_2019 0x142a30a40: fPerkLightArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30a40 and its atexit
// destructor 0x142ba22f0.
SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult("fPerkLightArmorExpertSpeedMult", 0.0f);
}   // namespace f4m_142ba22f0

// @f4 0x142ba2320
// `dynamic atexit destructor for 'fPerkLightArmorJourneymanDamageMult''
namespace f4m_142ba2330 {
// src: PC_PDB_2019 0x142a30ab0: fPerkLightArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30ab0 and its atexit
// destructor 0x142ba2330.
SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult("fPerkLightArmorJourneymanDamageMult", 0.5f);
}   // namespace f4m_142ba2330

// @f4 0x142ba2360
// `dynamic atexit destructor for 'fPerkLightArmorNoviceDamageMult''
namespace f4m_142ba2370 {
// src: PC_PDB_2019 0x142a30b20: fPerkLightArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30b20 and its atexit
// destructor 0x142ba2370.
SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult("fPerkLightArmorNoviceDamageMult", 1.5f);
}   // namespace f4m_142ba2370

// @f4 0x142ba23a0
// `dynamic atexit destructor for 'fPersAdmireAggr''
namespace f4m_142ba23b0 {
// src: PC_PDB_2019 0x142a30b90: fPersAdmireAggr. One definition, two functions: its dynamic initializer 0x142a30b90 and its atexit
// destructor 0x142ba23b0.
SettingT<GameSettingCollection> fPersAdmireAggr("fPersAdmireAggr", -5.0f);
}   // namespace f4m_142ba23b0

// @f4 0x142ba23e0
// `dynamic atexit destructor for 'fPersAdmireConf''
namespace f4m_142ba23f0 {
// src: PC_PDB_2019 0x142a30c00: fPersAdmireConf. One definition, two functions: its dynamic initializer 0x142a30c00 and its atexit
// destructor 0x142ba23f0.
SettingT<GameSettingCollection> fPersAdmireConf("fPersAdmireConf", 1.0f);
}   // namespace f4m_142ba23f0

// @f4 0x142ba2420
// `dynamic atexit destructor for 'fPersAdmireEner''
namespace f4m_142ba2430 {
// src: PC_PDB_2019 0x142a30c70: fPersAdmireEner. One definition, two functions: its dynamic initializer 0x142a30c70 and its atexit
// destructor 0x142ba2430.
SettingT<GameSettingCollection> fPersAdmireEner("fPersAdmireEner", -2.0f);
}   // namespace f4m_142ba2430

// @f4 0x142ba2460
// `dynamic atexit destructor for 'fPersAdmireIntel''
namespace f4m_142ba2470 {
// src: PC_PDB_2019 0x142a30ce0: fPersAdmireIntel. One definition, two functions: its dynamic initializer 0x142a30ce0 and its atexit
// destructor 0x142ba2470.
SettingT<GameSettingCollection> fPersAdmireIntel("fPersAdmireIntel", -1.0f);
}   // namespace f4m_142ba2470

// @f4 0x142ba24a0
// `dynamic atexit destructor for 'fPersAdmirePers''
namespace f4m_142ba24b0 {
// src: PC_PDB_2019 0x142a30d50: fPersAdmirePers. One definition, two functions: its dynamic initializer 0x142a30d50 and its atexit
// destructor 0x142ba24b0.
SettingT<GameSettingCollection> fPersAdmirePers("fPersAdmirePers", -1.0f);
}   // namespace f4m_142ba24b0

// @f4 0x142ba24e0
// `dynamic atexit destructor for 'fPersAdmireResp''
namespace f4m_142ba24f0 {
// src: PC_PDB_2019 0x142a30dc0: fPersAdmireResp. One definition, two functions: its dynamic initializer 0x142a30dc0 and its atexit
// destructor 0x142ba24f0.
SettingT<GameSettingCollection> fPersAdmireResp("fPersAdmireResp", 2.0f);
}   // namespace f4m_142ba24f0

// @f4 0x142ba2520
// `dynamic atexit destructor for 'fPersAdmireStre''
namespace f4m_142ba2530 {
// src: PC_PDB_2019 0x142a30e30: fPersAdmireStre. One definition, two functions: its dynamic initializer 0x142a30e30 and its atexit
// destructor 0x142ba2530.
SettingT<GameSettingCollection> fPersAdmireStre("fPersAdmireStre", 1.0f);
}   // namespace f4m_142ba2530

// @f4 0x142ba2560
// `dynamic atexit destructor for 'fPersAdmireWillp''
namespace f4m_142ba2570 {
// src: PC_PDB_2019 0x142a30ea0: fPersAdmireWillp. One definition, two functions: its dynamic initializer 0x142a30ea0 and its atexit
// destructor 0x142ba2570.
SettingT<GameSettingCollection> fPersAdmireWillp("fPersAdmireWillp", -2.0f);
}   // namespace f4m_142ba2570

// @f4 0x142ba25a0
// `dynamic atexit destructor for 'fPersBoastAggr''
namespace f4m_142ba25b0 {
// src: PC_PDB_2019 0x142a30f10: fPersBoastAggr. One definition, two functions: its dynamic initializer 0x142a30f10 and its atexit
// destructor 0x142ba25b0.
SettingT<GameSettingCollection> fPersBoastAggr("fPersBoastAggr", 10.0f);
}   // namespace f4m_142ba25b0

// @f4 0x142ba25e0
// `dynamic atexit destructor for 'fPersBoastConf''
namespace f4m_142ba25f0 {
// src: PC_PDB_2019 0x142a30f80: fPersBoastConf. One definition, two functions: its dynamic initializer 0x142a30f80 and its atexit
// destructor 0x142ba25f0.
SettingT<GameSettingCollection> fPersBoastConf("fPersBoastConf", -2.0f);
}   // namespace f4m_142ba25f0

// @f4 0x142ba2620
// `dynamic atexit destructor for 'fPersBoastEner''
namespace f4m_142ba2630 {
// src: PC_PDB_2019 0x142a30ff0: fPersBoastEner. One definition, two functions: its dynamic initializer 0x142a30ff0 and its atexit
// destructor 0x142ba2630.
SettingT<GameSettingCollection> fPersBoastEner("fPersBoastEner", -1.0f);
}   // namespace f4m_142ba2630

// @f4 0x142ba2660
// `dynamic atexit destructor for 'fPersBoastIntel''
namespace f4m_142ba2670 {
// src: PC_PDB_2019 0x142a31060: fPersBoastIntel. One definition, two functions: its dynamic initializer 0x142a31060 and its atexit
// destructor 0x142ba2670.
SettingT<GameSettingCollection> fPersBoastIntel("fPersBoastIntel", 2.0f);
}   // namespace f4m_142ba2670

// @f4 0x142ba26a0
// `dynamic atexit destructor for 'fPersBoastPers''
namespace f4m_142ba26b0 {
// src: PC_PDB_2019 0x142a310d0: fPersBoastPers. One definition, two functions: its dynamic initializer 0x142a310d0 and its atexit
// destructor 0x142ba26b0.
SettingT<GameSettingCollection> fPersBoastPers("fPersBoastPers", -2.0f);
}   // namespace f4m_142ba26b0

// @f4 0x142ba26e0
// `dynamic atexit destructor for 'fPersBoastResp''
namespace f4m_142ba26f0 {
// src: PC_PDB_2019 0x142a31140: fPersBoastResp. One definition, two functions: its dynamic initializer 0x142a31140 and its atexit
// destructor 0x142ba26f0.
SettingT<GameSettingCollection> fPersBoastResp("fPersBoastResp", 1.0f);
}   // namespace f4m_142ba26f0

// @f4 0x142ba2720
// `dynamic atexit destructor for 'fPersBoastStre''
namespace f4m_142ba2730 {
// src: PC_PDB_2019 0x142a311b0: fPersBoastStre. One definition, two functions: its dynamic initializer 0x142a311b0 and its atexit
// destructor 0x142ba2730.
SettingT<GameSettingCollection> fPersBoastStre("fPersBoastStre", 1.0f);
}   // namespace f4m_142ba2730

// @f4 0x142ba2760
// `dynamic atexit destructor for 'fPersBoastWillp''
namespace f4m_142ba2770 {
// src: PC_PDB_2019 0x142a31220: fPersBoastWillp. One definition, two functions: its dynamic initializer 0x142a31220 and its atexit
// destructor 0x142ba2770.
SettingT<GameSettingCollection> fPersBoastWillp("fPersBoastWillp", -1.0f);
}   // namespace f4m_142ba2770

// @f4 0x142ba27a0
// `dynamic atexit destructor for 'fPersBullyAggr''
namespace f4m_142ba27b0 {
// src: PC_PDB_2019 0x142a31290: fPersBullyAggr. One definition, two functions: its dynamic initializer 0x142a31290 and its atexit
// destructor 0x142ba27b0.
SettingT<GameSettingCollection> fPersBullyAggr("fPersBullyAggr", -10.0f);
}   // namespace f4m_142ba27b0

// @f4 0x142ba27e0
// `dynamic atexit destructor for 'fPersBullyConf''
namespace f4m_142ba27f0 {
// src: PC_PDB_2019 0x142a31300: fPersBullyConf. One definition, two functions: its dynamic initializer 0x142a31300 and its atexit
// destructor 0x142ba27f0.
SettingT<GameSettingCollection> fPersBullyConf("fPersBullyConf", 2.0f);
}   // namespace f4m_142ba27f0

// @f4 0x142ba2820
// `dynamic atexit destructor for 'fPersBullyEner''
namespace f4m_142ba2830 {
// src: PC_PDB_2019 0x142a31370: fPersBullyEner. One definition, two functions: its dynamic initializer 0x142a31370 and its atexit
// destructor 0x142ba2830.
SettingT<GameSettingCollection> fPersBullyEner("fPersBullyEner", 1.0f);
}   // namespace f4m_142ba2830

// @f4 0x142ba2860
// `dynamic atexit destructor for 'fPersBullyIntel''
namespace f4m_142ba2870 {
// src: PC_PDB_2019 0x142a313e0: fPersBullyIntel. One definition, two functions: its dynamic initializer 0x142a313e0 and its atexit
// destructor 0x142ba2870.
SettingT<GameSettingCollection> fPersBullyIntel("fPersBullyIntel", -1.0f);
}   // namespace f4m_142ba2870

// @f4 0x142ba28a0
// `dynamic atexit destructor for 'fPersBullyPers''
namespace f4m_142ba28b0 {
// src: PC_PDB_2019 0x142a31450: fPersBullyPers. One definition, two functions: its dynamic initializer 0x142a31450 and its atexit
// destructor 0x142ba28b0.
SettingT<GameSettingCollection> fPersBullyPers("fPersBullyPers", -2.0f);
}   // namespace f4m_142ba28b0

// @f4 0x142ba28e0
// `dynamic atexit destructor for 'fPersBullyResp''
namespace f4m_142ba28f0 {
// src: PC_PDB_2019 0x142a314c0: fPersBullyResp. One definition, two functions: its dynamic initializer 0x142a314c0 and its atexit
// destructor 0x142ba28f0.
SettingT<GameSettingCollection> fPersBullyResp("fPersBullyResp", -1.0f);
}   // namespace f4m_142ba28f0

// @f4 0x142ba2920
// `dynamic atexit destructor for 'fPersBullyStre''
namespace f4m_142ba2930 {
// src: PC_PDB_2019 0x142a31530: fPersBullyStre. One definition, two functions: its dynamic initializer 0x142a31530 and its atexit
// destructor 0x142ba2930.
SettingT<GameSettingCollection> fPersBullyStre("fPersBullyStre", 2.0f);
}   // namespace f4m_142ba2930

// @f4 0x142ba2960
// `dynamic atexit destructor for 'fPersBullyWillp''
namespace f4m_142ba2970 {
// src: PC_PDB_2019 0x142a315a0: fPersBullyWillp. One definition, two functions: its dynamic initializer 0x142a315a0 and its atexit
// destructor 0x142ba2970.
SettingT<GameSettingCollection> fPersBullyWillp("fPersBullyWillp", 1.0f);
}   // namespace f4m_142ba2970

// @f4 0x142ba29a0
// `dynamic atexit destructor for 'fPersJokeAggr''
namespace f4m_142ba29b0 {
// src: PC_PDB_2019 0x142a31610: fPersJokeAggr. One definition, two functions: its dynamic initializer 0x142a31610 and its atexit
// destructor 0x142ba29b0.
SettingT<GameSettingCollection> fPersJokeAggr("fPersJokeAggr", 5.0f);
}   // namespace f4m_142ba29b0

// @f4 0x142ba29e0
// `dynamic atexit destructor for 'fPersJokeConf''
namespace f4m_142ba29f0 {
// src: PC_PDB_2019 0x142a31680: fPersJokeConf. One definition, two functions: its dynamic initializer 0x142a31680 and its atexit
// destructor 0x142ba29f0.
SettingT<GameSettingCollection> fPersJokeConf("fPersJokeConf", -1.0f);
}   // namespace f4m_142ba29f0

// @f4 0x142ba2a20
// `dynamic atexit destructor for 'fPersJokeEner''
namespace f4m_142ba2a30 {
// src: PC_PDB_2019 0x142a316f0: fPersJokeEner. One definition, two functions: its dynamic initializer 0x142a316f0 and its atexit
// destructor 0x142ba2a30.
SettingT<GameSettingCollection> fPersJokeEner("fPersJokeEner", 2.0f);
}   // namespace f4m_142ba2a30

// @f4 0x142ba2a60
// `dynamic atexit destructor for 'fPersJokeIntel''
namespace f4m_142ba2a70 {
// src: PC_PDB_2019 0x142a31760: fPersJokeIntel. One definition, two functions: its dynamic initializer 0x142a31760 and its atexit
// destructor 0x142ba2a70.
SettingT<GameSettingCollection> fPersJokeIntel("fPersJokeIntel", -2.0f);
}   // namespace f4m_142ba2a70

// @f4 0x142ba2aa0
// `dynamic atexit destructor for 'fPersJokePers''
namespace f4m_142ba2ab0 {
// src: PC_PDB_2019 0x142a317d0: fPersJokePers. One definition, two functions: its dynamic initializer 0x142a317d0 and its atexit
// destructor 0x142ba2ab0.
SettingT<GameSettingCollection> fPersJokePers("fPersJokePers", 1.0f);
}   // namespace f4m_142ba2ab0

// @f4 0x142ba2ae0
// `dynamic atexit destructor for 'fPersJokeResp''
namespace f4m_142ba2af0 {
// src: PC_PDB_2019 0x142a31840: fPersJokeResp. One definition, two functions: its dynamic initializer 0x142a31840 and its atexit
// destructor 0x142ba2af0.
SettingT<GameSettingCollection> fPersJokeResp("fPersJokeResp", -2.0f);
}   // namespace f4m_142ba2af0

// @f4 0x142ba2b20
// `dynamic atexit destructor for 'fPersJokeStre''
namespace f4m_142ba2b30 {
// src: PC_PDB_2019 0x142a318b0: fPersJokeStre. One definition, two functions: its dynamic initializer 0x142a318b0 and its atexit
// destructor 0x142ba2b30.
SettingT<GameSettingCollection> fPersJokeStre("fPersJokeStre", 1.0f);
}   // namespace f4m_142ba2b30

// @f4 0x142ba2b60
// `dynamic atexit destructor for 'fPersJokeWillp''
namespace f4m_142ba2b70 {
// src: PC_PDB_2019 0x142a31920: fPersJokeWillp. One definition, two functions: its dynamic initializer 0x142a31920 and its atexit
// destructor 0x142ba2b70.
SettingT<GameSettingCollection> fPersJokeWillp("fPersJokeWillp", 2.0f);
}   // namespace f4m_142ba2b70

// @f4 0x142ba2ba0
// `dynamic atexit destructor for 'fPersuasionAccuracyMaxDisposition''
namespace f4m_142ba2bb0 {
// src: PC_PDB_2019 0x142a31990: fPersuasionAccuracyMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31990 and its atexit
// destructor 0x142ba2bb0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxDisposition("fPersuasionAccuracyMaxDisposition", 1.0f);
}   // namespace f4m_142ba2bb0

// @f4 0x142ba2be0
// `dynamic atexit destructor for 'fPersuasionAccuracyMaxSelect''
namespace f4m_142ba2bf0 {
// src: PC_PDB_2019 0x142a31a00: fPersuasionAccuracyMaxSelect. One definition, two functions: its dynamic initializer 0x142a31a00 and its atexit
// destructor 0x142ba2bf0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxSelect("fPersuasionAccuracyMaxSelect", 100.0f);
}   // namespace f4m_142ba2bf0

// @f4 0x142ba2c20
// `dynamic atexit destructor for 'fPersuasionAccuracyMinDisposition''
namespace f4m_142ba2c30 {
// src: PC_PDB_2019 0x142a31a70: fPersuasionAccuracyMinDisposition. One definition, two functions: its dynamic initializer 0x142a31a70 and its atexit
// destructor 0x142ba2c30.
SettingT<GameSettingCollection> fPersuasionAccuracyMinDisposition("fPersuasionAccuracyMinDispostion", 0.05f);
}   // namespace f4m_142ba2c30

// @f4 0x142ba2c60
// `dynamic atexit destructor for 'fPersuasionAccuracyMinSelect''
namespace f4m_142ba2c70 {
// src: PC_PDB_2019 0x142a31ae0: fPersuasionAccuracyMinSelect. One definition, two functions: its dynamic initializer 0x142a31ae0 and its atexit
// destructor 0x142ba2c70.
SettingT<GameSettingCollection> fPersuasionAccuracyMinSelect("fPersuasionAccuracyMinSelect", 0.0f);
}   // namespace f4m_142ba2c70

// @f4 0x142ba2ca0
// `dynamic atexit destructor for 'fPersuasionBaseValueMaxDisposition''
namespace f4m_142ba2cb0 {
// src: PC_PDB_2019 0x142a31b50: fPersuasionBaseValueMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31b50 and its atexit
// destructor 0x142ba2cb0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxDisposition("fPersuasionBaseValueMaxDisposition", 5.0f);
}   // namespace f4m_142ba2cb0

// @f4 0x142ba2ce0
// `dynamic atexit destructor for 'fPersuasionBaseValueMaxSelect''
namespace f4m_142ba2cf0 {
// src: PC_PDB_2019 0x142a31bc0: fPersuasionBaseValueMaxSelect. One definition, two functions: its dynamic initializer 0x142a31bc0 and its atexit
// destructor 0x142ba2cf0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxSelect("fPersuasionBaseValueMaxSelect", 100.0f);
}   // namespace f4m_142ba2cf0

// @f4 0x142ba2d20
// `dynamic atexit destructor for 'fPersuasionBaseValueMinDisposition''
namespace f4m_142ba2d30 {
// src: PC_PDB_2019 0x142a31c30: fPersuasionBaseValueMinDisposition. One definition, two functions: its dynamic initializer 0x142a31c30 and its atexit
// destructor 0x142ba2d30.
SettingT<GameSettingCollection> fPersuasionBaseValueMinDisposition("fPersuasionBaseValueMinDispostion", 0.4f);
}   // namespace f4m_142ba2d30

// @f4 0x142ba2d60
// `dynamic atexit destructor for 'fPersuasionBaseValueMinSelect''
namespace f4m_142ba2d70 {
// src: PC_PDB_2019 0x142a31ca0: fPersuasionBaseValueMinSelect. One definition, two functions: its dynamic initializer 0x142a31ca0 and its atexit
// destructor 0x142ba2d70.
SettingT<GameSettingCollection> fPersuasionBaseValueMinSelect("fPersuasionBaseValueMinSelect", 0.0f);
}   // namespace f4m_142ba2d70

// @f4 0x142ba2da0
// `dynamic atexit destructor for 'fPersuasionBaseValueShape''
namespace f4m_142ba2db0 {
// src: PC_PDB_2019 0x142a31d10: fPersuasionBaseValueShape. One definition, two functions: its dynamic initializer 0x142a31d10 and its atexit
// destructor 0x142ba2db0.
SettingT<GameSettingCollection> fPersuasionBaseValueShape("fPersuasionBaseValueShape", 14.5f);
}   // namespace f4m_142ba2db0

// @f4 0x142ba2de0
// `dynamic atexit destructor for 'fPersuasionMaxDisposition''
namespace f4m_142ba2df0 {
// src: PC_PDB_2019 0x142a31d80: fPersuasionMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31d80 and its atexit
// destructor 0x142ba2df0.
SettingT<GameSettingCollection> fPersuasionMaxDisposition("fPersuasionMaxDisposition", 50.0f);
}   // namespace f4m_142ba2df0

// @f4 0x142ba2e20
// `dynamic atexit destructor for 'fPersuasionMaxInput''
namespace f4m_142ba2e30 {
// src: PC_PDB_2019 0x142a31df0: fPersuasionMaxInput. One definition, two functions: its dynamic initializer 0x142a31df0 and its atexit
// destructor 0x142ba2e30.
SettingT<GameSettingCollection> fPersuasionMaxInput("fPersuasionMaxInput", 100.0f);
}   // namespace f4m_142ba2e30

// @f4 0x142ba2e60
// `dynamic atexit destructor for 'fPersuasionMaxSelect''
namespace f4m_142ba2e70 {
// src: PC_PDB_2019 0x142a31e60: fPersuasionMaxSelect. One definition, two functions: its dynamic initializer 0x142a31e60 and its atexit
// destructor 0x142ba2e70.
SettingT<GameSettingCollection> fPersuasionMaxSelect("fPersuasionMaxSelect", 100.0f);
}   // namespace f4m_142ba2e70

// @f4 0x142ba2ea0
// `dynamic atexit destructor for 'fPersuasionMinDisposition''
namespace f4m_142ba2eb0 {
// src: PC_PDB_2019 0x142a31ed0: fPersuasionMinDisposition. One definition, two functions: its dynamic initializer 0x142a31ed0 and its atexit
// destructor 0x142ba2eb0.
SettingT<GameSettingCollection> fPersuasionMinDisposition("fPersuasionMinDispostion", 5.0f);
}   // namespace f4m_142ba2eb0

// @f4 0x142ba2ee0
// `dynamic atexit destructor for 'fPersuasionMinInput''
namespace f4m_142ba2ef0 {
// src: PC_PDB_2019 0x142a31f40: fPersuasionMinInput. One definition, two functions: its dynamic initializer 0x142a31f40 and its atexit
// destructor 0x142ba2ef0.
SettingT<GameSettingCollection> fPersuasionMinInput("fPersuasionMinInput", 0.0f);
}   // namespace f4m_142ba2ef0

// @f4 0x142ba2f20
// `dynamic atexit destructor for 'fPersuasionMinPercentCircle''
namespace f4m_142ba2f30 {
// src: PC_PDB_2019 0x142a31fb0: fPersuasionMinPercentCircle. One definition, two functions: its dynamic initializer 0x142a31fb0 and its atexit
// destructor 0x142ba2f30.
SettingT<GameSettingCollection> fPersuasionMinPercentCircle("fPersuasionMinPercentCircle", 25.0f);
}   // namespace f4m_142ba2f30

// @f4 0x142ba2f60
// `dynamic atexit destructor for 'fPersuasionMinSelect''
namespace f4m_142ba2f70 {
// src: PC_PDB_2019 0x142a32020: fPersuasionMinSelect. One definition, two functions: its dynamic initializer 0x142a32020 and its atexit
// destructor 0x142ba2f70.
SettingT<GameSettingCollection> fPersuasionMinSelect("fPersuasionMinSelect", 0.0f);
}   // namespace f4m_142ba2f70

// @f4 0x142ba2fa0
// `dynamic atexit destructor for 'fPersuasionShape''
namespace f4m_142ba2fb0 {
// src: PC_PDB_2019 0x142a32090: fPersuasionShape. One definition, two functions: its dynamic initializer 0x142a32090 and its atexit
// destructor 0x142ba2fb0.
SettingT<GameSettingCollection> fPersuasionShape("fPersuasionShape", 10.0f);
}   // namespace f4m_142ba2fb0

// @f4 0x142ba2fe0
// `dynamic atexit destructor for 'fPickpocketSkillUsesCurve''
namespace f4m_142ba2ff0 {
// src: PC_PDB_2019 0x142a32100: fPickpocketSkillUsesCurve. One definition, two functions: its dynamic initializer 0x142a32100 and its atexit
// destructor 0x142ba2ff0.
SettingT<GameSettingCollection> fPickpocketSkillUsesCurve("fPickpocketSkillUsesCurve", 1.0f);
}   // namespace f4m_142ba2ff0

// @f4 0x142ba3020
// `dynamic atexit destructor for 'fPlayerDetectActorValue''
namespace f4m_142ba3030 {
// src: PC_PDB_2019 0x142a32170: fPlayerDetectActorValue. One definition, two functions: its dynamic initializer 0x142a32170 and its atexit
// destructor 0x142ba3030.
SettingT<GameSettingCollection> fPlayerDetectActorValue("fPlayerDetectActorValue", -35.0f);
}   // namespace f4m_142ba3030

// @f4 0x142ba3060
// `dynamic atexit destructor for 'fPlayerDropDistance''
namespace f4m_142ba3070 {
// src: PC_PDB_2019 0x142a321e0: fPlayerDropDistance. One definition, two functions: its dynamic initializer 0x142a321e0 and its atexit
// destructor 0x142ba3070.
SettingT<GameSettingCollection> fPlayerDropDistance("fPlayerDropDistance", 100.0f);
}   // namespace f4m_142ba3070

// @f4 0x142ba30a0
// `dynamic atexit destructor for 'fPlayerFireWeaponEvent''
namespace f4m_142ba30b0 {
// src: PC_PDB_2019 0x142a32250: fPlayerFireWeaponEvent. One definition, two functions: its dynamic initializer 0x142a32250 and its atexit
// destructor 0x142ba30b0.
SettingT<GameSettingCollection> fPlayerFireWeaponEvent("fPlayerFireWeaponEvent", 10.0f);
}   // namespace f4m_142ba30b0

// @f4 0x142ba30e0
// `dynamic atexit destructor for 'fPlayerFlyingMountMaxPitch''
namespace f4m_142ba30f0 {
// src: PC_PDB_2019 0x142a322c0: fPlayerFlyingMountMaxPitch. One definition, two functions: its dynamic initializer 0x142a322c0 and its atexit
// destructor 0x142ba30f0.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxPitch("fPlayerFlyingMountMaxPitch", 30.0f);
}   // namespace f4m_142ba30f0

// @f4 0x142ba3120
// `dynamic atexit destructor for 'fPlayerFlyingMountMaxRoll''
namespace f4m_142ba3130 {
// src: PC_PDB_2019 0x142a32330: fPlayerFlyingMountMaxRoll. One definition, two functions: its dynamic initializer 0x142a32330 and its atexit
// destructor 0x142ba3130.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxRoll("fPlayerFlyingMountMaxRoll", 45.0f);
}   // namespace f4m_142ba3130

// @f4 0x142ba3160
// `dynamic atexit destructor for 'fPlayerHealthHeartbeatFast''
namespace f4m_142ba3170 {
// src: PC_PDB_2019 0x142a323a0: fPlayerHealthHeartbeatFast. One definition, two functions: its dynamic initializer 0x142a323a0 and its atexit
// destructor 0x142ba3170.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast("fPlayerHealthHeartbeatFast", 0.1f);
}   // namespace f4m_142ba3170

// @f4 0x142ba31a0
// `dynamic atexit destructor for 'fPlayerHealthHeartbeatSlow''
namespace f4m_142ba31b0 {
// src: PC_PDB_2019 0x142a32410: fPlayerHealthHeartbeatSlow. One definition, two functions: its dynamic initializer 0x142a32410 and its atexit
// destructor 0x142ba31b0.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow("fPlayerHealthHeartbeatSlow", 0.2f);
}   // namespace f4m_142ba31b0

// @f4 0x142ba31e0
// `dynamic atexit destructor for 'fPlayerMaxBlockResistance''
namespace f4m_142ba31f0 {
// src: PC_PDB_2019 0x142a32480: fPlayerMaxBlockResistance. One definition, two functions: its dynamic initializer 0x142a32480 and its atexit
// destructor 0x142ba31f0.
SettingT<GameSettingCollection> fPlayerMaxBlockResistance("fPlayerMaxBlockResistance", 100.0f);
}   // namespace f4m_142ba31f0

// @f4 0x142ba3220
// `dynamic atexit destructor for 'fPotionGoldValueMult''
namespace f4m_142ba3230 {
// src: PC_PDB_2019 0x142a324f0: fPotionGoldValueMult. One definition, two functions: its dynamic initializer 0x142a324f0 and its atexit
// destructor 0x142ba3230.
SettingT<GameSettingCollection> fPotionGoldValueMult("fPotionGoldValueMult", 1.0f);
}   // namespace f4m_142ba3230

// @f4 0x142ba3260
// `dynamic atexit destructor for 'fPotionMortPestleMult''
namespace f4m_142ba3270 {
// src: PC_PDB_2019 0x142a32560: fPotionMortPestleMult. One definition, two functions: its dynamic initializer 0x142a32560 and its atexit
// destructor 0x142ba3270.
SettingT<GameSettingCollection> fPotionMortPestleMult("fPotionMortPestleMult", 0.25f);
}   // namespace f4m_142ba3270

// @f4 0x142ba32a0
// `dynamic atexit destructor for 'fPotionT1AleDurMult''
namespace f4m_142ba32b0 {
// src: PC_PDB_2019 0x142a325d0: fPotionT1AleDurMult. One definition, two functions: its dynamic initializer 0x142a325d0 and its atexit
// destructor 0x142ba32b0.
SettingT<GameSettingCollection> fPotionT1AleDurMult("fPotionT1AleDurMult", -0.01f);
}   // namespace f4m_142ba32b0

// @f4 0x142ba32e0
// `dynamic atexit destructor for 'fPotionT1AleMagMult''
namespace f4m_142ba32f0 {
// src: PC_PDB_2019 0x142a32640: fPotionT1AleMagMult. One definition, two functions: its dynamic initializer 0x142a32640 and its atexit
// destructor 0x142ba32f0.
SettingT<GameSettingCollection> fPotionT1AleMagMult("fPotionT1AleMagMult", -0.01f);
}   // namespace f4m_142ba32f0

// @f4 0x142ba3320
// `dynamic atexit destructor for 'fPotionT1CalDurMult''
namespace f4m_142ba3330 {
// src: PC_PDB_2019 0x142a326b0: fPotionT1CalDurMult. One definition, two functions: its dynamic initializer 0x142a326b0 and its atexit
// destructor 0x142ba3330.
SettingT<GameSettingCollection> fPotionT1CalDurMult("fPotionT1CalDurMult", 0.0025f);
}   // namespace f4m_142ba3330

// @f4 0x142ba3360
// `dynamic atexit destructor for 'fPotionT1CalMagMult''
namespace f4m_142ba3370 {
// src: PC_PDB_2019 0x142a32720: fPotionT1CalMagMult. One definition, two functions: its dynamic initializer 0x142a32720 and its atexit
// destructor 0x142ba3370.
SettingT<GameSettingCollection> fPotionT1CalMagMult("fPotionT1CalMagMult", 0.0035f);
}   // namespace f4m_142ba3370

// @f4 0x142ba33a0
// `dynamic atexit destructor for 'fPotionT1MagMult''
namespace f4m_142ba33b0 {
// src: PC_PDB_2019 0x142a32790: fPotionT1MagMult. One definition, two functions: its dynamic initializer 0x142a32790 and its atexit
// destructor 0x142ba33b0.
SettingT<GameSettingCollection> fPotionT1MagMult("fPotionT1MagMult", 2.5f);
}   // namespace f4m_142ba33b0

// @f4 0x142ba33e0
// `dynamic atexit destructor for 'fPotionT1RetDurMult''
namespace f4m_142ba33f0 {
// src: PC_PDB_2019 0x142a32800: fPotionT1RetDurMult. One definition, two functions: its dynamic initializer 0x142a32800 and its atexit
// destructor 0x142ba33f0.
SettingT<GameSettingCollection> fPotionT1RetDurMult("fPotionT1RetDurMult", 0.003f);
}   // namespace f4m_142ba33f0

// @f4 0x142ba3420
// `dynamic atexit destructor for 'fPotionT1RetMagMult''
namespace f4m_142ba3430 {
// src: PC_PDB_2019 0x142a32870: fPotionT1RetMagMult. One definition, two functions: its dynamic initializer 0x142a32870 and its atexit
// destructor 0x142ba3430.
SettingT<GameSettingCollection> fPotionT1RetMagMult("fPotionT1RetMagMult", 0.005f);
}   // namespace f4m_142ba3430

// @f4 0x142ba3460
// `dynamic atexit destructor for 'fPotionT2AleDurMult''
namespace f4m_142ba3470 {
// src: PC_PDB_2019 0x142a328e0: fPotionT2AleDurMult. One definition, two functions: its dynamic initializer 0x142a328e0 and its atexit
// destructor 0x142ba3470.
SettingT<GameSettingCollection> fPotionT2AleDurMult("fPotionT2AleDurMult", -0.02f);
}   // namespace f4m_142ba3470

// @f4 0x142ba34a0
// `dynamic atexit destructor for 'fPotionT2CalDurMult''
namespace f4m_142ba34b0 {
// src: PC_PDB_2019 0x142a32950: fPotionT2CalDurMult. One definition, two functions: its dynamic initializer 0x142a32950 and its atexit
// destructor 0x142ba34b0.
SettingT<GameSettingCollection> fPotionT2CalDurMult("fPotionT2CalDurMult", 0.0025f);
}   // namespace f4m_142ba34b0

// @f4 0x142ba34e0
// `dynamic atexit destructor for 'fPotionT2RetDurMult''
namespace f4m_142ba34f0 {
// src: PC_PDB_2019 0x142a329c0: fPotionT2RetDurMult. One definition, two functions: its dynamic initializer 0x142a329c0 and its atexit
// destructor 0x142ba34f0.
SettingT<GameSettingCollection> fPotionT2RetDurMult("fPotionT2RetDurMult", 0.0035f);
}   // namespace f4m_142ba34f0

// @f4 0x142ba3520
// `dynamic atexit destructor for 'fPotionT3AleMagMult''
namespace f4m_142ba3530 {
// src: PC_PDB_2019 0x142a32a30: fPotionT3AleMagMult. One definition, two functions: its dynamic initializer 0x142a32a30 and its atexit
// destructor 0x142ba3530.
SettingT<GameSettingCollection> fPotionT3AleMagMult("fPotionT3AleMagMult", -0.01f);
}   // namespace f4m_142ba3530

// @f4 0x142ba3560
// `dynamic atexit destructor for 'fPotionT3CalMagMult''
namespace f4m_142ba3570 {
// src: PC_PDB_2019 0x142a32aa0: fPotionT3CalMagMult. One definition, two functions: its dynamic initializer 0x142a32aa0 and its atexit
// destructor 0x142ba3570.
SettingT<GameSettingCollection> fPotionT3CalMagMult("fPotionT3CalMagMult", 0.003f);
}   // namespace f4m_142ba3570

// @f4 0x142ba35a0
// `dynamic atexit destructor for 'fPotionT3RetMagMult''
namespace f4m_142ba35b0 {
// src: PC_PDB_2019 0x142a32b10: fPotionT3RetMagMult. One definition, two functions: its dynamic initializer 0x142a32b10 and its atexit
// destructor 0x142ba35b0.
SettingT<GameSettingCollection> fPotionT3RetMagMult("fPotionT3RetMagMult", 0.005f);
}   // namespace f4m_142ba35b0

// @f4 0x142ba35e0
// `dynamic atexit destructor for 'fPowerArmorLowBatterySoundThreshold''
namespace f4m_142ba35f0 {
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

// src: STRING "fPowerArmorLowBatterySoundThreshold" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fPowerArmorLowBatterySoundThreshold_f;

void SettingDestructor_fPowerArmorLowBatterySoundThreshold()
{
    fPowerArmorLowBatterySoundThreshold_f = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&fPowerArmorLowBatterySoundThreshold_f);

    Setting_dtor(&fPowerArmorLowBatterySoundThreshold_f);
}
}   // namespace f4m_142ba35f0

// @f4 0x142ba3620
// PowerArmor::`dynamic atexit destructor for 'fPowerArmorNPCArmorDamageMultiplier''
namespace f4m_142ba3630 {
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

// src: STRING "fPowerArmorNPCArmorDamageMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *PowerArmor_fPowerArmorNPCArmorDamageMultiplier;

void SettingDestructor_fPowerArmorNPCArmorDamageMultiplier()
{
    PowerArmor_fPowerArmorNPCArmorDamageMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&PowerArmor_fPowerArmorNPCArmorDamageMultiplier);

    Setting_dtor(&PowerArmor_fPowerArmorNPCArmorDamageMultiplier);
}
}   // namespace f4m_142ba3630

// @f4 0x142ba3660
// PowerArmor::`dynamic atexit destructor for 'fPowerArmorPCArmorDamageMultiplier''
namespace f4m_142ba3670 {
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

// src: STRING "fPowerArmorPCArmorDamageMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *PowerArmor_fPowerArmorPCArmorDamageMultiplier;

void SettingDestructor_fPowerArmorPCArmorDamageMultiplier()
{
    PowerArmor_fPowerArmorPCArmorDamageMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&PowerArmor_fPowerArmorPCArmorDamageMultiplier);

    Setting_dtor(&PowerArmor_fPowerArmorPCArmorDamageMultiplier);
}
}   // namespace f4m_142ba3670

// @f4 0x142ba36a0
// `dynamic atexit destructor for 'fPowerArmorPowerDrainPerActionPoint''
namespace f4m_142ba36b0 {
// src: PC_PDB_2019 0x142a32cd0: fPowerArmorPowerDrainPerActionPoint. One definition, two functions: its dynamic initializer 0x142a32cd0 and its atexit
// destructor 0x142ba36b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerActionPoint("fPowerArmorPowerDrainPerActionPoint", 0.5f);
}   // namespace f4m_142ba36b0

// @f4 0x142ba36e0
// `dynamic atexit destructor for 'fPowerArmorPowerDrainPerImpactLand''
namespace f4m_142ba36f0 {
// src: PC_PDB_2019 0x142a32d40: fPowerArmorPowerDrainPerImpactLand. One definition, two functions: its dynamic initializer 0x142a32d40 and its atexit
// destructor 0x142ba36f0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerImpactLand("fPowerArmorPowerDrainPerImpactLand", 10.0f);
}   // namespace f4m_142ba36f0

// @f4 0x142ba3720
// `dynamic atexit destructor for 'fPowerArmorPowerDrainPerJump''
namespace f4m_142ba3730 {
// src: PC_PDB_2019 0x142a32db0: fPowerArmorPowerDrainPerJump. One definition, two functions: its dynamic initializer 0x142a32db0 and its atexit
// destructor 0x142ba3730.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerJump("fPowerArmorPowerDrainPerJump", 5.0f);
}   // namespace f4m_142ba3730

// @f4 0x142ba3760
// `dynamic atexit destructor for 'fPowerArmorPowerDrainPerMeleeAttack''
namespace f4m_142ba3770 {
// src: PC_PDB_2019 0x142a32e20: fPowerArmorPowerDrainPerMeleeAttack. One definition, two functions: its dynamic initializer 0x142a32e20 and its atexit
// destructor 0x142ba3770.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerMeleeAttack("fPowerArmorPowerDrainPerMeleeAttack", 5.0f);
}   // namespace f4m_142ba3770

// @f4 0x142ba37a0
// `dynamic atexit destructor for 'fPowerArmorPowerDrainPerSecondRunning''
namespace f4m_142ba37b0 {
// src: PC_PDB_2019 0x142a32e90: fPowerArmorPowerDrainPerSecondRunning. One definition, two functions: its dynamic initializer 0x142a32e90 and its atexit
// destructor 0x142ba37b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning("fPowerArmorPowerDrainPerSecondRunning", 0.5f);
}   // namespace f4m_142ba37b0

// @f4 0x142ba37e0
// `dynamic atexit destructor for 'fReFocusOnDialogueActor''
namespace f4m_142ba37f0 {
// src: PC_PDB_2019 0x142a32f00: fReFocusOnDialogueActor. One definition, two functions: its dynamic initializer 0x142a32f00 and its atexit
// destructor 0x142ba37f0.
SettingT<GameSettingCollection> fReFocusOnDialogueActor("fReFocusOnDialogueActor", 1.0f);
}   // namespace f4m_142ba37f0

// @f4 0x142ba3820
// `dynamic atexit destructor for 'fRechargeGoldMult''
namespace f4m_142ba3830 {
// src: PC_PDB_2019 0x142a32f70: fRechargeGoldMult. One definition, two functions: its dynamic initializer 0x142a32f70 and its atexit
// destructor 0x142ba3830.
SettingT<GameSettingCollection> fRechargeGoldMult("fRechargeGoldMult", 2.0f);
}   // namespace f4m_142ba3830

// @f4 0x142ba3860
// `dynamic atexit destructor for 'fRemoveExcessDeadComplexTime''
namespace f4m_142ba3870 {
// src: PC_PDB_2019 0x142a32fe0: fRemoveExcessDeadComplexTime. One definition, two functions: its dynamic initializer 0x142a32fe0 and its atexit
// destructor 0x142ba3870.
SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime("fRemoveExcessComplexDeadTime", 2.5f);
}   // namespace f4m_142ba3870

// @f4 0x142ba38a0
// `dynamic atexit destructor for 'fRemoveExcessDeadTime''
namespace f4m_142ba38b0 {
// src: PC_PDB_2019 0x142a33050: fRemoveExcessDeadTime. One definition, two functions: its dynamic initializer 0x142a33050 and its atexit
// destructor 0x142ba38b0.
SettingT<GameSettingCollection> fRemoveExcessDeadTime("fRemoveExcessDeadTime", 10.0f);
}   // namespace f4m_142ba38b0

// @f4 0x142ba38e0
// `dynamic atexit destructor for 'fRepairMax''
namespace f4m_142ba38f0 {
// src: PC_PDB_2019 0x142a330c0: fRepairMax. One definition, two functions: its dynamic initializer 0x142a330c0 and its atexit
// destructor 0x142ba38f0.
SettingT<GameSettingCollection> fRepairMax("fRepairMax", 2.0f);
}   // namespace f4m_142ba38f0

// @f4 0x142ba3920
// `dynamic atexit destructor for 'fRepairMin''
namespace f4m_142ba3930 {
// src: PC_PDB_2019 0x142a33130: fRepairMin. One definition, two functions: its dynamic initializer 0x142a33130 and its atexit
// destructor 0x142ba3930.
SettingT<GameSettingCollection> fRepairMin("fRepairMin", 0.5f);
}   // namespace f4m_142ba3930

// @f4 0x142ba3960
// `dynamic atexit destructor for 'fRepairScavengeMult''
namespace f4m_142ba3970 {
// src: PC_PDB_2019 0x142a331a0: fRepairScavengeMult. One definition, two functions: its dynamic initializer 0x142a331a0 and its atexit
// destructor 0x142ba3970.
SettingT<GameSettingCollection> fRepairScavengeMult("fRepairScavengeMult", 0.05f);
}   // namespace f4m_142ba3970

// @f4 0x142ba39a0
// `dynamic atexit destructor for 'fRepairSkillBase''
namespace f4m_142ba39b0 {
// src: PC_PDB_2019 0x142a33210: fRepairSkillBase. One definition, two functions: its dynamic initializer 0x142a33210 and its atexit
// destructor 0x142ba39b0.
SettingT<GameSettingCollection> fRepairSkillBase("fRepairSkillBase", 4.0f);
}   // namespace f4m_142ba39b0

// @f4 0x142ba39e0
// `dynamic atexit destructor for 'fRepairSkillMax''
namespace f4m_142ba39f0 {
// src: PC_PDB_2019 0x142a33280: fRepairSkillMax. One definition, two functions: its dynamic initializer 0x142a33280 and its atexit
// destructor 0x142ba39f0.
SettingT<GameSettingCollection> fRepairSkillMax("fRepairSkillMax", 9.0f);
}   // namespace f4m_142ba39f0

// @f4 0x142ba3a20
// `dynamic atexit destructor for 'fRumbleBlockStrength''
namespace f4m_142ba3a30 {
// src: PC_PDB_2019 0x142a332f0: fRumbleBlockStrength. One definition, two functions: its dynamic initializer 0x142a332f0 and its atexit
// destructor 0x142ba3a30.
SettingT<GameSettingCollection> fRumbleBlockStrength("fRumbleBlockStrength", 0.5f);
}   // namespace f4m_142ba3a30

// @f4 0x142ba3a60
// `dynamic atexit destructor for 'fRumbleBlockTime''
namespace f4m_142ba3a70 {
// src: PC_PDB_2019 0x142a33360: fRumbleBlockTime. One definition, two functions: its dynamic initializer 0x142a33360 and its atexit
// destructor 0x142ba3a70.
SettingT<GameSettingCollection> fRumbleBlockTime("fRumbleBlockTime", 0.3f);
}   // namespace f4m_142ba3a70

// @f4 0x142ba3aa0
// `dynamic atexit destructor for 'fRumbleHitBlockedStrength''
namespace f4m_142ba3ab0 {
// src: PC_PDB_2019 0x142a333d0: fRumbleHitBlockedStrength. One definition, two functions: its dynamic initializer 0x142a333d0 and its atexit
// destructor 0x142ba3ab0.
SettingT<GameSettingCollection> fRumbleHitBlockedStrength("fRumbleHitBlockedStrength", 1.0f);
}   // namespace f4m_142ba3ab0

// @f4 0x142ba3ae0
// `dynamic atexit destructor for 'fRumbleHitBlockedTime''
namespace f4m_142ba3af0 {
// src: PC_PDB_2019 0x142a33440: fRumbleHitBlockedTime. One definition, two functions: its dynamic initializer 0x142a33440 and its atexit
// destructor 0x142ba3af0.
SettingT<GameSettingCollection> fRumbleHitBlockedTime("fRumbleHitBlockedTime", 0.3f);
}   // namespace f4m_142ba3af0

// @f4 0x142ba3b20
// `dynamic atexit destructor for 'fRumbleHitStrength''
namespace f4m_142ba3b30 {
// src: PC_PDB_2019 0x142a334b0: fRumbleHitStrength. One definition, two functions: its dynamic initializer 0x142a334b0 and its atexit
// destructor 0x142ba3b30.
SettingT<GameSettingCollection> fRumbleHitStrength("fRumbleHitStrength", 0.5f);
}   // namespace f4m_142ba3b30

// @f4 0x142ba3b60
// `dynamic atexit destructor for 'fRumbleHitTime''
namespace f4m_142ba3b70 {
// src: PC_PDB_2019 0x142a33520: fRumbleHitTime. One definition, two functions: its dynamic initializer 0x142a33520 and its atexit
// destructor 0x142ba3b70.
SettingT<GameSettingCollection> fRumbleHitTime("fRumbleHitTime", 0.3f);
}   // namespace f4m_142ba3b70

// @f4 0x142ba3ba0
// `dynamic atexit destructor for 'fRumblePainStrength''
namespace f4m_142ba3bb0 {
// src: PC_PDB_2019 0x142a33590: fRumblePainStrength. One definition, two functions: its dynamic initializer 0x142a33590 and its atexit
// destructor 0x142ba3bb0.
SettingT<GameSettingCollection> fRumblePainStrength("fRumblePainStrength", 0.75f);
}   // namespace f4m_142ba3bb0

// @f4 0x142ba3be0
// `dynamic atexit destructor for 'fRumblePainTime''
namespace f4m_142ba3bf0 {
// src: PC_PDB_2019 0x142a33600: fRumblePainTime. One definition, two functions: its dynamic initializer 0x142a33600 and its atexit
// destructor 0x142ba3bf0.
SettingT<GameSettingCollection> fRumblePainTime("fRumblePainTime", 0.5f);
}   // namespace f4m_142ba3bf0

// @f4 0x142ba3c20
// `dynamic atexit destructor for 'fRumbleShakeRadiusMult''
namespace f4m_142ba3c30 {
// src: PC_PDB_2019 0x142a33670: fRumbleShakeRadiusMult. One definition, two functions: its dynamic initializer 0x142a33670 and its atexit
// destructor 0x142ba3c30.
SettingT<GameSettingCollection> fRumbleShakeRadiusMult("fRumbleShakeRadiusMult", 1.0f);
}   // namespace f4m_142ba3c30

// @f4 0x142ba3c60
// `dynamic atexit destructor for 'fRumbleShakeTimeMult''
namespace f4m_142ba3c70 {
// src: PC_PDB_2019 0x142a336e0: fRumbleShakeTimeMult. One definition, two functions: its dynamic initializer 0x142a336e0 and its atexit
// destructor 0x142ba3c70.
SettingT<GameSettingCollection> fRumbleShakeTimeMult("fRumbleShakeTimeMult", 1.0f);
}   // namespace f4m_142ba3c70

// @f4 0x142ba3ca0
// `dynamic atexit destructor for 'fRumbleStruckStrength''
namespace f4m_142ba3cb0 {
// src: PC_PDB_2019 0x142a33750: fRumbleStruckStrength. One definition, two functions: its dynamic initializer 0x142a33750 and its atexit
// destructor 0x142ba3cb0.
SettingT<GameSettingCollection> fRumbleStruckStrength("fRumbleStruckStrength", 0.75f);
}   // namespace f4m_142ba3cb0

// @f4 0x142ba3ce0
// `dynamic atexit destructor for 'fRumbleStruckTime''
namespace f4m_142ba3cf0 {
// src: PC_PDB_2019 0x142a337c0: fRumbleStruckTime. One definition, two functions: its dynamic initializer 0x142a337c0 and its atexit
// destructor 0x142ba3cf0.
SettingT<GameSettingCollection> fRumbleStruckTime("fRumbleStruckTime", 0.3f);
}   // namespace f4m_142ba3cf0

// @f4 0x142ba3d20
// `dynamic atexit destructor for 'fSayOncePerDayInfoTimer''
namespace f4m_142ba3d30 {
// src: PC_PDB_2019 0x142a33830: fSayOncePerDayInfoTimer. One definition, two functions: its dynamic initializer 0x142a33830 and its atexit
// destructor 0x142ba3d30.
SettingT<GameSettingCollection> fSayOncePerDayInfoTimer("fSayOncePerDayInfoTimer", 12.0f);
}   // namespace f4m_142ba3d30

// @f4 0x142ba3d60
// `dynamic atexit destructor for 'fShouldersUnderwaterThreshold''
namespace f4m_142ba3d70 {
// src: PC_PDB_2019 0x142a338a0: fShouldersUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a338a0 and its atexit
// destructor 0x142ba3d70.
SettingT<GameSettingCollection> fShouldersUnderwaterThreshold("fShouldersUnderwaterThreshold", 0.7f);
}   // namespace f4m_142ba3d70

// @f4 0x142ba3da0
// `dynamic atexit destructor for 'fSkillUsageLockPickAverage''
namespace f4m_142ba3db0 {
// src: PC_PDB_2019 0x142a33910: fSkillUsageLockPickAverage. One definition, two functions: its dynamic initializer 0x142a33910 and its atexit
// destructor 0x142ba3db0.
SettingT<GameSettingCollection> fSkillUsageLockPickAverage("fSkillUsageLockPickAverage", 3.0f);
}   // namespace f4m_142ba3db0

// @f4 0x142ba3de0
// `dynamic atexit destructor for 'fSkillUsageLockPickBroken''
namespace f4m_142ba3df0 {
// src: PC_PDB_2019 0x142a33980: fSkillUsageLockPickBroken. One definition, two functions: its dynamic initializer 0x142a33980 and its atexit
// destructor 0x142ba3df0.
SettingT<GameSettingCollection> fSkillUsageLockPickBroken("fSkillUsageLockPickBroken", 1.0f);
}   // namespace f4m_142ba3df0

// @f4 0x142ba3e20
// `dynamic atexit destructor for 'fSkillUsageLockPickEasy''
namespace f4m_142ba3e30 {
// src: PC_PDB_2019 0x142a339f0: fSkillUsageLockPickEasy. One definition, two functions: its dynamic initializer 0x142a339f0 and its atexit
// destructor 0x142ba3e30.
SettingT<GameSettingCollection> fSkillUsageLockPickEasy("fSkillUsageLockPickEasy", 2.0f);
}   // namespace f4m_142ba3e30

// @f4 0x142ba3e60
// `dynamic atexit destructor for 'fSkillUsageLockPickHard''
namespace f4m_142ba3e70 {
// src: PC_PDB_2019 0x142a33a60: fSkillUsageLockPickHard. One definition, two functions: its dynamic initializer 0x142a33a60 and its atexit
// destructor 0x142ba3e70.
SettingT<GameSettingCollection> fSkillUsageLockPickHard("fSkillUsageLockPickHard", 4.0f);
}   // namespace f4m_142ba3e70

// @f4 0x142ba3ea0
// `dynamic atexit destructor for 'fSkillUsageLockPickVeryHard''
namespace f4m_142ba3eb0 {
// src: PC_PDB_2019 0x142a33ad0: fSkillUsageLockPickVeryHard. One definition, two functions: its dynamic initializer 0x142a33ad0 and its atexit
// destructor 0x142ba3eb0.
SettingT<GameSettingCollection> fSkillUsageLockPickVeryHard("fSkillUsageLockPickVeryHard", 5.0f);
}   // namespace f4m_142ba3eb0

// @f4 0x142ba3ee0
// `dynamic atexit destructor for 'fSkillUsageRechargeMult''
namespace f4m_142ba3ef0 {
// src: PC_PDB_2019 0x142a33b40: fSkillUsageRechargeMult. One definition, two functions: its dynamic initializer 0x142a33b40 and its atexit
// destructor 0x142ba3ef0.
SettingT<GameSettingCollection> fSkillUsageRechargeMult("fSkillUsageRechargeMult", 1.0f);
}   // namespace f4m_142ba3ef0

// @f4 0x142ba3f20
// `dynamic atexit destructor for 'fSkillUsageSneakHidden''
namespace f4m_142ba3f30 {
// src: PC_PDB_2019 0x142a33bb0: fSkillUsageSneakHidden. One definition, two functions: its dynamic initializer 0x142a33bb0 and its atexit
// destructor 0x142ba3f30.
SettingT<GameSettingCollection> fSkillUsageSneakHidden("fSkillUsageSneakHidden", 2.5f);
}   // namespace f4m_142ba3f30

// @f4 0x142ba3f60
// `dynamic atexit destructor for 'fSkillUsageSneakPerSecond''
namespace f4m_142ba3f70 {
// src: PC_PDB_2019 0x142a33c20: fSkillUsageSneakPerSecond. One definition, two functions: its dynamic initializer 0x142a33c20 and its atexit
// destructor 0x142ba3f70.
SettingT<GameSettingCollection> fSkillUsageSneakPerSecond("fSkillUsageSneakPerSecond", 0.5f);
}   // namespace f4m_142ba3f70

// @f4 0x142ba3fa0
// `dynamic atexit destructor for 'fSmithingArmorMax''
namespace f4m_142ba3fb0 {
// src: PC_PDB_2019 0x142a33cd0: fSmithingArmorMax. One definition, two functions: its dynamic initializer 0x142a33cd0 and its atexit
// destructor 0x142ba3fb0.
SettingT<GameSettingCollection> fSmithingArmorMax("fSmithingArmorMax", 10.0f);
}   // namespace f4m_142ba3fb0

// @f4 0x142ba3fe0
// `dynamic atexit destructor for 'fSmithingWeaponMax''
namespace f4m_142ba3ff0 {
// src: PC_PDB_2019 0x142a33d40: fSmithingWeaponMax. One definition, two functions: its dynamic initializer 0x142a33d40 and its atexit
// destructor 0x142ba3ff0.
SettingT<GameSettingCollection> fSmithingWeaponMax("fSmithingWeaponMax", 10.0f);
}   // namespace f4m_142ba3ff0

// @f4 0x142ba4020
// `dynamic atexit destructor for 'fSpeechCraftBase''
namespace f4m_142ba4030 {
// src: PC_PDB_2019 0x142a33db0: fSpeechCraftBase. One definition, two functions: its dynamic initializer 0x142a33db0 and its atexit
// destructor 0x142ba4030.
SettingT<GameSettingCollection> fSpeechCraftBase("fSpeechCraftBase", 100.0f);
}   // namespace f4m_142ba4030

// @f4 0x142ba4060
// `dynamic atexit destructor for 'fSpeechCraftMult''
namespace f4m_142ba4070 {
// src: PC_PDB_2019 0x142a33e20: fSpeechCraftMult. One definition, two functions: its dynamic initializer 0x142a33e20 and its atexit
// destructor 0x142ba4070.
SettingT<GameSettingCollection> fSpeechCraftMult("fSpeechCraftMult", 1.0f);
}   // namespace f4m_142ba4070

// @f4 0x142ba40a0
// `dynamic atexit destructor for 'fSplashScale1''
namespace f4m_142ba40b0 {
// src: PC_PDB_2019 0x142a33e90: fSplashScale1. One definition, two functions: its dynamic initializer 0x142a33e90 and its atexit
// destructor 0x142ba40b0.
SettingT<GameSettingCollection> fSplashScale1("fSplashScale1", 1.0f);
}   // namespace f4m_142ba40b0

// @f4 0x142ba40e0
// `dynamic atexit destructor for 'fSplashScale2''
namespace f4m_142ba40f0 {
// src: PC_PDB_2019 0x142a33f00: fSplashScale2. One definition, two functions: its dynamic initializer 0x142a33f00 and its atexit
// destructor 0x142ba40f0.
SettingT<GameSettingCollection> fSplashScale2("fSplashScale2", 0.75f);
}   // namespace f4m_142ba40f0

// @f4 0x142ba4120
// `dynamic atexit destructor for 'fSplashScale3''
namespace f4m_142ba4130 {
// src: PC_PDB_2019 0x142a33f70: fSplashScale3. One definition, two functions: its dynamic initializer 0x142a33f70 and its atexit
// destructor 0x142ba4130.
SettingT<GameSettingCollection> fSplashScale3("fSplashScale3", 0.4f);
}   // namespace f4m_142ba4130

// @f4 0x142ba4160
// `dynamic atexit destructor for 'fSplashSoundHeavy''
namespace f4m_142ba4170 {
// src: PC_PDB_2019 0x142a33fe0: fSplashSoundHeavy. One definition, two functions: its dynamic initializer 0x142a33fe0 and its atexit
// destructor 0x142ba4170.
SettingT<GameSettingCollection> fSplashSoundHeavy("fSplashSoundHeavy", 50.0f);
}   // namespace f4m_142ba4170

// @f4 0x142ba41a0
// `dynamic atexit destructor for 'fSplashSoundLight''
namespace f4m_142ba41b0 {
// src: PC_PDB_2019 0x142a34050: fSplashSoundLight. One definition, two functions: its dynamic initializer 0x142a34050 and its atexit
// destructor 0x142ba41b0.
SettingT<GameSettingCollection> fSplashSoundLight("fSplashSoundLight", 5.0f);
}   // namespace f4m_142ba41b0

// @f4 0x142ba41e0
// `dynamic atexit destructor for 'fSplashSoundMedium''
namespace f4m_142ba41f0 {
// src: PC_PDB_2019 0x142a340c0: fSplashSoundMedium. One definition, two functions: its dynamic initializer 0x142a340c0 and its atexit
// destructor 0x142ba41f0.
SettingT<GameSettingCollection> fSplashSoundMedium("fSplashSoundMedium", 25.0f);
}   // namespace f4m_142ba41f0

// @f4 0x142ba4220
// `dynamic atexit destructor for 'fSplashSoundOutMult''
namespace f4m_142ba4230 {
// src: PC_PDB_2019 0x142a34130: fSplashSoundOutMult. One definition, two functions: its dynamic initializer 0x142a34130 and its atexit
// destructor 0x142ba4230.
SettingT<GameSettingCollection> fSplashSoundOutMult("fSplashSoundOutMult", 0.5f);
}   // namespace f4m_142ba4230

// @f4 0x142ba4260
// `dynamic atexit destructor for 'fSplashSoundTimer''
namespace f4m_142ba4270 {
// src: PC_PDB_2019 0x142a341a0: fSplashSoundTimer. One definition, two functions: its dynamic initializer 0x142a341a0 and its atexit
// destructor 0x142ba4270.
SettingT<GameSettingCollection> fSplashSoundTimer("fSplashSoundTimer", 0.25f);
}   // namespace f4m_142ba4270

// @f4 0x142ba42a0
// `dynamic atexit destructor for 'fSplashSoundVelocityMult''
namespace f4m_142ba42b0 {
// src: PC_PDB_2019 0x142a34210: fSplashSoundVelocityMult. One definition, two functions: its dynamic initializer 0x142a34210 and its atexit
// destructor 0x142ba42b0.
SettingT<GameSettingCollection> fSplashSoundVelocityMult("fSplashSoundVelocityMult", 0.05f);
}   // namespace f4m_142ba42b0

// @f4 0x142ba42e0
// `dynamic atexit destructor for 'fSprintActionPointsDrainMult''
namespace f4m_142ba42f0 {
// src: PC_PDB_2019 0x142a34280: fSprintActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a34280 and its atexit
// destructor 0x142ba42f0.
SettingT<GameSettingCollection> fSprintActionPointsDrainMult("fSprintActionPointsDrainMult", 15.0f);
}   // namespace f4m_142ba42f0

// @f4 0x142ba4320
// `dynamic atexit destructor for 'fSprintActionPointsEndBase''
namespace f4m_142ba4330 {
// src: PC_PDB_2019 0x142a342f0: fSprintActionPointsEndBase. One definition, two functions: its dynamic initializer 0x142a342f0 and its atexit
// destructor 0x142ba4330.
SettingT<GameSettingCollection> fSprintActionPointsEndBase("fSprintActionPointsEndBase", 1.0f);
}   // namespace f4m_142ba4330

// @f4 0x142ba4360
// `dynamic atexit destructor for 'fSprintActionPointsEndMult''
namespace f4m_142ba4370 {
// src: PC_PDB_2019 0x142a34360: fSprintActionPointsEndMult. One definition, two functions: its dynamic initializer 0x142a34360 and its atexit
// destructor 0x142ba4370.
SettingT<GameSettingCollection> fSprintActionPointsEndMult("fSprintActionPointsEndMult", 0.0f);
}   // namespace f4m_142ba4370

// @f4 0x142ba43a0
// `dynamic atexit destructor for 'fSprintActionPointsWeightBase''
namespace f4m_142ba43b0 {
// src: PC_PDB_2019 0x142a343d0: fSprintActionPointsWeightBase. One definition, two functions: its dynamic initializer 0x142a343d0 and its atexit
// destructor 0x142ba43b0.
SettingT<GameSettingCollection> fSprintActionPointsWeightBase("fSprintActionPointsWeightBase", 1.0f);
}   // namespace f4m_142ba43b0

// @f4 0x142ba43e0
// `dynamic atexit destructor for 'fSprintActionPointsWeightMult''
namespace f4m_142ba43f0 {
// src: PC_PDB_2019 0x142a34440: fSprintActionPointsWeightMult. One definition, two functions: its dynamic initializer 0x142a34440 and its atexit
// destructor 0x142ba43f0.
SettingT<GameSettingCollection> fSprintActionPointsWeightMult("fSprintActionPointsWeightMult", 0.0f);
}   // namespace f4m_142ba43f0

// @f4 0x142ba4420
// `dynamic atexit destructor for 'fSprintBatteryDrainRate''
namespace f4m_142ba4430 {
// src: PC_PDB_2019 0x142a344b0: fSprintBatteryDrainRate. One definition, two functions: its dynamic initializer 0x142a344b0 and its atexit
// destructor 0x142ba4430.
SettingT<GameSettingCollection> fSprintBatteryDrainRate("fSprintBatteryDrainRate", 15.0f);
}   // namespace f4m_142ba4430

// @f4 0x142ba4460
// `dynamic atexit destructor for 'fSprintEncumbranceMult''
namespace f4m_142ba4470 {
// src: PC_PDB_2019 0x142a34520: fSprintEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a34520 and its atexit
// destructor 0x142ba4470.
SettingT<GameSettingCollection> fSprintEncumbranceMult("fSprintEncumbranceMult", 1.0f);
}   // namespace f4m_142ba4470

// @f4 0x142ba44a0
// `dynamic atexit destructor for 'fStatsHealthLevelMult''
namespace f4m_142ba44b0 {
// src: PC_PDB_2019 0x142a34590: fStatsHealthLevelMult. One definition, two functions: its dynamic initializer 0x142a34590 and its atexit
// destructor 0x142ba44b0.
SettingT<GameSettingCollection> fStatsHealthLevelMult("fStatsHealthLevelMult", 0.1f);
}   // namespace f4m_142ba44b0

// @f4 0x142ba44e0
// `dynamic atexit destructor for 'fStatsHealthStartMult''
namespace f4m_142ba44f0 {
// src: PC_PDB_2019 0x142a34600: fStatsHealthStartMult. One definition, two functions: its dynamic initializer 0x142a34600 and its atexit
// destructor 0x142ba44f0.
SettingT<GameSettingCollection> fStatsHealthStartMult("fStatsHealthStartMult", 0.5f);
}   // namespace f4m_142ba44f0

// @f4 0x142ba4520
// `dynamic atexit destructor for 'fSubmergedAngularDamping''
namespace f4m_142ba4530 {
// src: PC_PDB_2019 0x142a34670: fSubmergedAngularDamping. One definition, two functions: its dynamic initializer 0x142a34670 and its atexit
// destructor 0x142ba4530.
SettingT<GameSettingCollection> fSubmergedAngularDamping("fSubmergedAngularDamping", 0.75f);
}   // namespace f4m_142ba4530

// @f4 0x142ba4560
// `dynamic atexit destructor for 'fSubmergedLODDistance''
namespace f4m_142ba4570 {
// src: PC_PDB_2019 0x142a346e0: fSubmergedLODDistance. One definition, two functions: its dynamic initializer 0x142a346e0 and its atexit
// destructor 0x142ba4570.
SettingT<GameSettingCollection> fSubmergedLODDistance("fSubmergedLODDistance", 384.0f);
}   // namespace f4m_142ba4570

// @f4 0x142ba45a0
// `dynamic atexit destructor for 'fSubmergedLinearDampingH''
namespace f4m_142ba45b0 {
// src: PC_PDB_2019 0x142a34750: fSubmergedLinearDampingH. One definition, two functions: its dynamic initializer 0x142a34750 and its atexit
// destructor 0x142ba45b0.
SettingT<GameSettingCollection> fSubmergedLinearDampingH("fSubmergedLinearDampingH", 2.0f);
}   // namespace f4m_142ba45b0

// @f4 0x142ba45e0
// `dynamic atexit destructor for 'fSubmergedLinearDampingV''
namespace f4m_142ba45f0 {
// src: PC_PDB_2019 0x142a347c0: fSubmergedLinearDampingV. One definition, two functions: its dynamic initializer 0x142a347c0 and its atexit
// destructor 0x142ba45f0.
SettingT<GameSettingCollection> fSubmergedLinearDampingV("fSubmergedLinearDampingV", 4.0f);
}   // namespace f4m_142ba45f0

// @f4 0x142ba4620
// `dynamic atexit destructor for 'fSubmergedMaxSpeed''
namespace f4m_142ba4630 {
// src: PC_PDB_2019 0x142a34830: fSubmergedMaxSpeed. One definition, two functions: its dynamic initializer 0x142a34830 and its atexit
// destructor 0x142ba4630.
SettingT<GameSettingCollection> fSubmergedMaxSpeed("fSubmergedMaxSpeed", 2.0f);
}   // namespace f4m_142ba4630

// @f4 0x142ba4660
// `dynamic atexit destructor for 'fSubmergedMaxWaterDistance''
namespace f4m_142ba4670 {
// src: PC_PDB_2019 0x142a348a0: fSubmergedMaxWaterDistance. One definition, two functions: its dynamic initializer 0x142a348a0 and its atexit
// destructor 0x142ba4670.
SettingT<GameSettingCollection> fSubmergedMaxWaterDistance("fSubmergedMaxWaterDistance", 48.0f);
}   // namespace f4m_142ba4670

// @f4 0x142ba46a0
// `dynamic atexit destructor for 'fSweetSpotAverage''
namespace f4m_142ba46b0 {
// src: PC_PDB_2019 0x142a34910: fSweetSpotAverage. One definition, two functions: its dynamic initializer 0x142a34910 and its atexit
// destructor 0x142ba46b0.
SettingT<GameSettingCollection> fSweetSpotAverage("fSweetSpotAverage", 8.0f);
}   // namespace f4m_142ba46b0

// @f4 0x142ba46e0
// `dynamic atexit destructor for 'fSweetSpotEasy''
namespace f4m_142ba46f0 {
// src: PC_PDB_2019 0x142a34980: fSweetSpotEasy. One definition, two functions: its dynamic initializer 0x142a34980 and its atexit
// destructor 0x142ba46f0.
SettingT<GameSettingCollection> fSweetSpotEasy("fSweetSpotEasy", 17.0f);
}   // namespace f4m_142ba46f0

// @f4 0x142ba4720
// `dynamic atexit destructor for 'fSweetSpotHard''
namespace f4m_142ba4730 {
// src: PC_PDB_2019 0x142a349f0: fSweetSpotHard. One definition, two functions: its dynamic initializer 0x142a349f0 and its atexit
// destructor 0x142ba4730.
SettingT<GameSettingCollection> fSweetSpotHard("fSweetSpotHard", 5.0f);
}   // namespace f4m_142ba4730

// @f4 0x142ba4760
// `dynamic atexit destructor for 'fSweetSpotVeryHard''
namespace f4m_142ba4770 {
// src: PC_PDB_2019 0x142a34a60: fSweetSpotVeryHard. One definition, two functions: its dynamic initializer 0x142a34a60 and its atexit
// destructor 0x142ba4770.
SettingT<GameSettingCollection> fSweetSpotVeryHard("fSweetSpotVeryHard", 3.0f);
}   // namespace f4m_142ba4770

// @f4 0x142ba47a0
// `dynamic atexit destructor for 'fTimerForPlayerFurnitureEnter''
namespace f4m_142ba47b0 {
// src: PC_PDB_2019 0x142a34ad0: fTimerForPlayerFurnitureEnter. One definition, two functions: its dynamic initializer 0x142a34ad0 and its atexit
// destructor 0x142ba47b0.
SettingT<GameSettingCollection> fTimerForPlayerFurnitureEnter("fTimerForPlayerFurnitureEnter", 3.0f);
}   // namespace f4m_142ba47b0

// @f4 0x142ba47e0
// `dynamic atexit destructor for 'fTorchEvaluationTimer''
namespace f4m_142ba47f0 {
// src: PC_PDB_2019 0x142a34b40: fTorchEvaluationTimer. One definition, two functions: its dynamic initializer 0x142a34b40 and its atexit
// destructor 0x142ba47f0.
SettingT<GameSettingCollection> fTorchEvaluationTimer("fTorchEvaluationTimer", 5.0f);
}   // namespace f4m_142ba47f0

// @f4 0x142ba4820
// `dynamic atexit destructor for 'fTorchLightLevelInterior''
namespace f4m_142ba4830 {
// src: PC_PDB_2019 0x142a34bb0: fTorchLightLevelInterior. One definition, two functions: its dynamic initializer 0x142a34bb0 and its atexit
// destructor 0x142ba4830.
SettingT<GameSettingCollection> fTorchLightLevelInterior("fTorchLightLevelInterior", 40.0f);
}   // namespace f4m_142ba4830

// @f4 0x142ba4860
// `dynamic atexit destructor for 'fTorchLightLevelMorning''
namespace f4m_142ba4870 {
// src: PC_PDB_2019 0x142a34c20: fTorchLightLevelMorning. One definition, two functions: its dynamic initializer 0x142a34c20 and its atexit
// destructor 0x142ba4870.
SettingT<GameSettingCollection> fTorchLightLevelMorning("fTorchLightLevelMorning", 0.6f);
}   // namespace f4m_142ba4870

// @f4 0x142ba48a0
// `dynamic atexit destructor for 'fTorchLightLevelNight''
namespace f4m_142ba48b0 {
// src: PC_PDB_2019 0x142a34c90: fTorchLightLevelNight. One definition, two functions: its dynamic initializer 0x142a34c90 and its atexit
// destructor 0x142ba48b0.
SettingT<GameSettingCollection> fTorchLightLevelNight("fTorchLightLevelNight", 1.2f);
}   // namespace f4m_142ba48b0

// @f4 0x142ba48e0
// `dynamic atexit destructor for 'fTrainingBaseCost''
namespace f4m_142ba48f0 {
// src: PC_PDB_2019 0x142a34d00: fTrainingBaseCost. One definition, two functions: its dynamic initializer 0x142a34d00 and its atexit
// destructor 0x142ba48f0.
SettingT<GameSettingCollection> fTrainingBaseCost("fTrainingBaseCost", 50.0f);
}   // namespace f4m_142ba48f0

// @f4 0x142ba4920
// `dynamic atexit destructor for 'fTrainingMultCost''
namespace f4m_142ba4930 {
// src: PC_PDB_2019 0x142a34d70: fTrainingMultCost. One definition, two functions: its dynamic initializer 0x142a34d70 and its atexit
// destructor 0x142ba4930.
SettingT<GameSettingCollection> fTrainingMultCost("fTrainingMultCost", 2.0f);
}   // namespace f4m_142ba4930

// @f4 0x142ba4960
// `dynamic atexit destructor for 'fTryTalkAnimationTimer''
namespace f4m_142ba4970 {
// src: PC_PDB_2019 0x142a34de0: fTryTalkAnimationTimer. One definition, two functions: its dynamic initializer 0x142a34de0 and its atexit
// destructor 0x142ba4970.
SettingT<GameSettingCollection> fTryTalkAnimationTimer("fTryTalkAnimationTimer", 3.0f);
}   // namespace f4m_142ba4970

// @f4 0x142ba49a0
// `dynamic atexit destructor for 'fVATSCriticalChargeBase''
namespace f4m_142ba49b0 {
// src: PC_PDB_2019 0x142a34e50: fVATSCriticalChargeBase. One definition, two functions: its dynamic initializer 0x142a34e50 and its atexit
// destructor 0x142ba49b0.
SettingT<GameSettingCollection> fVATSCriticalChargeBase("fVATSCriticalChargeBase", 5.0f);
}   // namespace f4m_142ba49b0

// @f4 0x142ba49e0
// `dynamic atexit destructor for 'fVATSCriticalChargeBonusMult''
namespace f4m_142ba49f0 {
// src: PC_PDB_2019 0x142a34ec0: fVATSCriticalChargeBonusMult. One definition, two functions: its dynamic initializer 0x142a34ec0 and its atexit
// destructor 0x142ba49f0.
SettingT<GameSettingCollection> fVATSCriticalChargeBonusMult("fVATSCriticalChargeBonusMult", 1.0f);
}   // namespace f4m_142ba49f0

// @f4 0x142ba4a20
// `dynamic atexit destructor for 'fVATSCriticalChargeMult''
namespace f4m_142ba4a30 {
// src: PC_PDB_2019 0x142a34f30: fVATSCriticalChargeMult. One definition, two functions: its dynamic initializer 0x142a34f30 and its atexit
// destructor 0x142ba4a30.
SettingT<GameSettingCollection> fVATSCriticalChargeMult("fVATSCriticalChargeMult", 1.5f);
}   // namespace f4m_142ba4a30

// @f4 0x142ba4a60
// `dynamic atexit destructor for 'fVATSSmartCameraCheckHeightMin''
namespace f4m_142ba4a70 {
// src: PC_PDB_2019 0x142a34fa0: fVATSSmartCameraCheckHeightMin. One definition, two functions: its dynamic initializer 0x142a34fa0 and its atexit
// destructor 0x142ba4a70.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightMin("fVATSSmartCameraCheckHeightMin", 60.0f);
}   // namespace f4m_142ba4a70

// @f4 0x142ba4aa0
// `dynamic atexit destructor for 'fVATSSmartCameraCheckHeightOffset''
namespace f4m_142ba4ab0 {
// src: PC_PDB_2019 0x142a35010: fVATSSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a35010 and its atexit
// destructor 0x142ba4ab0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightOffset("fVATSSmartCameraCheckHeightOffset", -30.0f);
}   // namespace f4m_142ba4ab0

// @f4 0x142ba4ae0
// `dynamic atexit destructor for 'fVATSSmartCameraCheckStepCount''
namespace f4m_142ba4af0 {
// src: PC_PDB_2019 0x142a35080: fVATSSmartCameraCheckStepCount. One definition, two functions: its dynamic initializer 0x142a35080 and its atexit
// destructor 0x142ba4af0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepCount("fVATSSmartCameraCheckStepCount", 5.0f);
}   // namespace f4m_142ba4af0

// @f4 0x142ba4b20
// `dynamic atexit destructor for 'fVATSSmartCameraCheckStepDistance''
namespace f4m_142ba4b30 {
// src: PC_PDB_2019 0x142a350f0: fVATSSmartCameraCheckStepDistance. One definition, two functions: its dynamic initializer 0x142a350f0 and its atexit
// destructor 0x142ba4b30.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepDistance("fVATSSmartCameraCheckStepDistance", 128.0f);
}   // namespace f4m_142ba4b30

// @f4 0x142ba4b60
// `dynamic atexit destructor for 'fValueofItemForNoOwnership''
namespace f4m_142ba4b70 {
// src: PC_PDB_2019 0x142a35160: fValueofItemForNoOwnership. One definition, two functions: its dynamic initializer 0x142a35160 and its atexit
// destructor 0x142ba4b70.
SettingT<GameSettingCollection> fValueofItemForNoOwnership("fValueofItemForNoOwnership", 45.0f);
}   // namespace f4m_142ba4b70

// @f4 0x142ba4ba0
// `dynamic atexit destructor for 'fXPDeathRewardHealthThreshold''
namespace f4m_142ba4bb0 {
// src: PC_PDB_2019 0x142a351d0: fXPDeathRewardHealthThreshold. One definition, two functions: its dynamic initializer 0x142a351d0 and its atexit
// destructor 0x142ba4bb0.
SettingT<GameSettingCollection> fXPDeathRewardHealthThreshold("fXPDeathRewardHealthThreshold", 0.75f);
}   // namespace f4m_142ba4bb0

// @f4 0x142ba4be0
// `dynamic atexit destructor for 'fZKeyComplexHelperMinDistance''
namespace f4m_142ba4bf0 {
// src: PC_PDB_2019 0x142a35240: fZKeyComplexHelperMinDistance. One definition, two functions: its dynamic initializer 0x142a35240 and its atexit
// destructor 0x142ba4bf0.
SettingT<GameSettingCollection> fZKeyComplexHelperMinDistance("fZKeyComplexHelperMinDistance", 6.0f);
}   // namespace f4m_142ba4bf0

// @f4 0x142ba4c20
// `dynamic atexit destructor for 'fZKeyComplexHelperScale''
namespace f4m_142ba4c30 {
// src: PC_PDB_2019 0x142a352b0: fZKeyComplexHelperScale. One definition, two functions: its dynamic initializer 0x142a352b0 and its atexit
// destructor 0x142ba4c30.
SettingT<GameSettingCollection> fZKeyComplexHelperScale("fZKeyComplexHelperScale", 2.0f);
}   // namespace f4m_142ba4c30

// @f4 0x142ba4c60
// `dynamic atexit destructor for 'fZKeyComplexHelperWeightMax''
namespace f4m_142ba4c70 {
// src: PC_PDB_2019 0x142a35320: fZKeyComplexHelperWeightMax. One definition, two functions: its dynamic initializer 0x142a35320 and its atexit
// destructor 0x142ba4c70.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMax("fZKeyComplexHelperWeightMax", 100.0f);
}   // namespace f4m_142ba4c70

// @f4 0x142ba4ca0
// `dynamic atexit destructor for 'fZKeyComplexHelperWeightMin''
namespace f4m_142ba4cb0 {
// src: PC_PDB_2019 0x142a35390: fZKeyComplexHelperWeightMin. One definition, two functions: its dynamic initializer 0x142a35390 and its atexit
// destructor 0x142ba4cb0.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMin("fZKeyComplexHelperWeightMin", 0.0f);
}   // namespace f4m_142ba4cb0

// @f4 0x142ba4ce0
// `dynamic atexit destructor for 'fZKeyHeavyWeight''
namespace f4m_142ba4cf0 {
// src: PC_PDB_2019 0x142a35400: fZKeyHeavyWeight. One definition, two functions: its dynamic initializer 0x142a35400 and its atexit
// destructor 0x142ba4cf0.
SettingT<GameSettingCollection> fZKeyHeavyWeight("fZKeyHeavyWeight", 75.0f);
}   // namespace f4m_142ba4cf0

// @f4 0x142ba4d20
// `dynamic atexit destructor for 'fZKeyMaxContactDistance''
namespace f4m_142ba4d30 {
// src: PC_PDB_2019 0x142a35470: fZKeyMaxContactDistance. One definition, two functions: its dynamic initializer 0x142a35470 and its atexit
// destructor 0x142ba4d30.
SettingT<GameSettingCollection> fZKeyMaxContactDistance("fZKeyMaxContactDistance", 10.0f);
}   // namespace f4m_142ba4d30

// @f4 0x142ba4d60
// `dynamic atexit destructor for 'fZKeyMaxContactMassRatio''
namespace f4m_142ba4d70 {
// src: PC_PDB_2019 0x142a354e0: fZKeyMaxContactMassRatio. One definition, two functions: its dynamic initializer 0x142a354e0 and its atexit
// destructor 0x142ba4d70.
SettingT<GameSettingCollection> fZKeyMaxContactMassRatio("fZKeyMaxContactMassRatio", 4.0f);
}   // namespace f4m_142ba4d70

// @f4 0x142ba4da0
// `dynamic atexit destructor for 'fZKeyMaxForce''
namespace f4m_142ba4db0 {
// src: PC_PDB_2019 0x142a35550: fZKeyMaxForce. One definition, two functions: its dynamic initializer 0x142a35550 and its atexit
// destructor 0x142ba4db0.
SettingT<GameSettingCollection> fZKeyMaxForce("fZKeyMaxForce", 250.0f);
}   // namespace f4m_142ba4db0

// @f4 0x142ba4de0
// `dynamic atexit destructor for 'fZKeyMaxForceScaleHigh''
namespace f4m_142ba4df0 {
// src: PC_PDB_2019 0x142a355c0: fZKeyMaxForceScaleHigh. One definition, two functions: its dynamic initializer 0x142a355c0 and its atexit
// destructor 0x142ba4df0.
SettingT<GameSettingCollection> fZKeyMaxForceScaleHigh("fZKeyMaxForceScaleHigh", 1.0f);
}   // namespace f4m_142ba4df0

// @f4 0x142ba4e20
// `dynamic atexit destructor for 'fZKeyMaxForceScaleLow''
namespace f4m_142ba4e30 {
// src: PC_PDB_2019 0x142a35630: fZKeyMaxForceScaleLow. One definition, two functions: its dynamic initializer 0x142a35630 and its atexit
// destructor 0x142ba4e30.
SettingT<GameSettingCollection> fZKeyMaxForceScaleLow("fZKeyMaxForceScaleLow", 0.2f);
}   // namespace f4m_142ba4e30

// @f4 0x142ba4e60
// `dynamic atexit destructor for 'fZKeyMaxForceWeightHigh''
namespace f4m_142ba4e70 {
// src: PC_PDB_2019 0x142a356a0: fZKeyMaxForceWeightHigh. One definition, two functions: its dynamic initializer 0x142a356a0 and its atexit
// destructor 0x142ba4e70.
SettingT<GameSettingCollection> fZKeyMaxForceWeightHigh("fZKeyMaxForceWeightHigh", 300.0f);
}   // namespace f4m_142ba4e70

// @f4 0x142ba4ea0
// `dynamic atexit destructor for 'fZKeyMaxForceWeightLow''
namespace f4m_142ba4eb0 {
// src: PC_PDB_2019 0x142a35710: fZKeyMaxForceWeightLow. One definition, two functions: its dynamic initializer 0x142a35710 and its atexit
// destructor 0x142ba4eb0.
SettingT<GameSettingCollection> fZKeyMaxForceWeightLow("fZKeyMaxForceWeightLow", 0.0f);
}   // namespace f4m_142ba4eb0

// @f4 0x142ba4ee0
// `dynamic atexit destructor for 'fZKeyObjectDamping''
namespace f4m_142ba4ef0 {
// src: PC_PDB_2019 0x142a35780: fZKeyObjectDamping. One definition, two functions: its dynamic initializer 0x142a35780 and its atexit
// destructor 0x142ba4ef0.
SettingT<GameSettingCollection> fZKeyObjectDamping("fZKeyObjectDamping", 0.75f);
}   // namespace f4m_142ba4ef0

// @f4 0x142ba4f20
// `dynamic atexit destructor for 'fZKeySpringDamping''
namespace f4m_142ba4f30 {
// src: PC_PDB_2019 0x142a357f0: fZKeySpringDamping. One definition, two functions: its dynamic initializer 0x142a357f0 and its atexit
// destructor 0x142ba4f30.
SettingT<GameSettingCollection> fZKeySpringDamping("fZKeySpringDamping", 0.5f);
}   // namespace f4m_142ba4f30

// @f4 0x142ba4f60
// `dynamic atexit destructor for 'fZKeySpringElasticity''
namespace f4m_142ba4f70 {
// src: PC_PDB_2019 0x142a35860: fZKeySpringElasticity. One definition, two functions: its dynamic initializer 0x142a35860 and its atexit
// destructor 0x142ba4f70.
SettingT<GameSettingCollection> fZKeySpringElasticity("fZKeySpringElasticity", 0.2f);
}   // namespace f4m_142ba4f70

// @f4 0x142ba4fa0
// `dynamic atexit destructor for 'iActivatePickLength''
namespace f4m_142ba4fb0 {
// src: PC_PDB_2019 0x142a358e0: iActivatePickLength. One definition, two functions: its dynamic initializer 0x142a358e0 and its atexit
// destructor 0x142ba4fb0.
SettingT<GameSettingCollection> iActivatePickLength("iActivatePickLength", 150);
}   // namespace f4m_142ba4fb0

// @f4 0x142ba4fe0
// `dynamic atexit destructor for 'iActorLuckSkillBase''
namespace f4m_142ba4ff0 {
// src: PC_PDB_2019 0x142a35940: iActorLuckSkillBase. One definition, two functions: its dynamic initializer 0x142a35940 and its atexit
// destructor 0x142ba4ff0.
SettingT<GameSettingCollection> iActorLuckSkillBase("iActorLuckSkillBase", -20);
}   // namespace f4m_142ba4ff0

// @f4 0x142ba5020
// `dynamic atexit destructor for 'iArmorBaseSkill''
namespace f4m_142ba5030 {
// src: PC_PDB_2019 0x142a359a0: iArmorBaseSkill. One definition, two functions: its dynamic initializer 0x142a359a0 and its atexit
// destructor 0x142ba5030.
SettingT<GameSettingCollection> iArmorBaseSkill("iArmorBaseSkill", 50);
}   // namespace f4m_142ba5030

// @f4 0x142ba5060
// `dynamic atexit destructor for 'iClassAcrobat''
namespace f4m_142ba5070 {
// src: PC_PDB_2019 0x142a35a00: iClassAcrobat. One definition, two functions: its dynamic initializer 0x142a35a00 and its atexit
// destructor 0x142ba5070.
SettingT<GameSettingCollection> iClassAcrobat("iClassAcrobat", 145320);
}   // namespace f4m_142ba5070

// @f4 0x142ba50a0
// `dynamic atexit destructor for 'iClassAgent''
namespace f4m_142ba50b0 {
// src: PC_PDB_2019 0x142a35a60: iClassAgent. One definition, two functions: its dynamic initializer 0x142a35a60 and its atexit
// destructor 0x142ba50b0.
SettingT<GameSettingCollection> iClassAgent("iClassAgent", 145298);
}   // namespace f4m_142ba50b0

// @f4 0x142ba50e0
// `dynamic atexit destructor for 'iClassArcher''
namespace f4m_142ba50f0 {
// src: PC_PDB_2019 0x142a35ac0: iClassArcher. One definition, two functions: its dynamic initializer 0x142a35ac0 and its atexit
// destructor 0x142ba50f0.
SettingT<GameSettingCollection> iClassArcher("iClassArcher", 145291);
}   // namespace f4m_142ba50f0

// @f4 0x142ba5120
// `dynamic atexit destructor for 'iClassAssassin''
namespace f4m_142ba5130 {
// src: PC_PDB_2019 0x142a35b20: iClassAssassin. One definition, two functions: its dynamic initializer 0x142a35b20 and its atexit
// destructor 0x142ba5130.
SettingT<GameSettingCollection> iClassAssassin("iClassAssassin", 145299);
}   // namespace f4m_142ba5130

// @f4 0x142ba5160
// `dynamic atexit destructor for 'iClassBarbarian''
namespace f4m_142ba5170 {
// src: PC_PDB_2019 0x142a35b80: iClassBarbarian. One definition, two functions: its dynamic initializer 0x142a35b80 and its atexit
// destructor 0x142ba5170.
SettingT<GameSettingCollection> iClassBarbarian("iClassBarbarian", 145288);
}   // namespace f4m_142ba5170

// @f4 0x142ba51a0
// `dynamic atexit destructor for 'iClassBard''
namespace f4m_142ba51b0 {
// src: PC_PDB_2019 0x142a35be0: iClassBard. One definition, two functions: its dynamic initializer 0x142a35be0 and its atexit
// destructor 0x142ba51b0.
SettingT<GameSettingCollection> iClassBard("iClassBard", 116772);
}   // namespace f4m_142ba51b0

// @f4 0x142ba51e0
// `dynamic atexit destructor for 'iClassBattlemage''
namespace f4m_142ba51f0 {
// src: PC_PDB_2019 0x142a35c40: iClassBattlemage. One definition, two functions: its dynamic initializer 0x142a35c40 and its atexit
// destructor 0x142ba51f0.
SettingT<GameSettingCollection> iClassBattlemage("iClassBattlemage", 145815);
}   // namespace f4m_142ba51f0

// @f4 0x142ba5220
// `dynamic atexit destructor for 'iClassCharactergenClass''
namespace f4m_142ba5230 {
// src: PC_PDB_2019 0x142a35ca0: iClassCharactergenClass. One definition, two functions: its dynamic initializer 0x142a35ca0 and its atexit
// destructor 0x142ba5230.
SettingT<GameSettingCollection> iClassCharactergenClass("iClassCharactergenClass", 143590);
}   // namespace f4m_142ba5230

// @f4 0x142ba5260
// `dynamic atexit destructor for 'iClassCrusader''
namespace f4m_142ba5270 {
// src: PC_PDB_2019 0x142a35d00: iClassCrusader. One definition, two functions: its dynamic initializer 0x142a35d00 and its atexit
// destructor 0x142ba5270.
SettingT<GameSettingCollection> iClassCrusader("iClassCrusader", 145289);
}   // namespace f4m_142ba5270

// @f4 0x142ba52a0
// `dynamic atexit destructor for 'iClassHealer''
namespace f4m_142ba52b0 {
// src: PC_PDB_2019 0x142a35d60: iClassHealer. One definition, two functions: its dynamic initializer 0x142a35d60 and its atexit
// destructor 0x142ba52b0.
SettingT<GameSettingCollection> iClassHealer("iClassHealer", 2320);
}   // namespace f4m_142ba52b0

// @f4 0x142ba52e0
// `dynamic atexit destructor for 'iClassKnight''
namespace f4m_142ba52f0 {
// src: PC_PDB_2019 0x142a35dc0: iClassKnight. One definition, two functions: its dynamic initializer 0x142a35dc0 and its atexit
// destructor 0x142ba52f0.
SettingT<GameSettingCollection> iClassKnight("iClassKnight", 2102);
}   // namespace f4m_142ba52f0

// @f4 0x142ba5320
// `dynamic atexit destructor for 'iClassMage''
namespace f4m_142ba5330 {
// src: PC_PDB_2019 0x142a35e20: iClassMage. One definition, two functions: its dynamic initializer 0x142a35e20 and its atexit
// destructor 0x142ba5330.
SettingT<GameSettingCollection> iClassMage("iClassMage", 67030);
}   // namespace f4m_142ba5330

// @f4 0x142ba5360
// `dynamic atexit destructor for 'iClassMonk''
namespace f4m_142ba5370 {
// src: PC_PDB_2019 0x142a35e80: iClassMonk. One definition, two functions: its dynamic initializer 0x142a35e80 and its atexit
// destructor 0x142ba5370.
SettingT<GameSettingCollection> iClassMonk("iClassMonk", 145321);
}   // namespace f4m_142ba5370

// @f4 0x142ba53a0
// `dynamic atexit destructor for 'iClassNightblade''
namespace f4m_142ba53b0 {
// src: PC_PDB_2019 0x142a35ee0: iClassNightblade. One definition, two functions: its dynamic initializer 0x142a35ee0 and its atexit
// destructor 0x142ba53b0.
SettingT<GameSettingCollection> iClassNightblade("iClassNightblade", 146440);
}   // namespace f4m_142ba53b0

// @f4 0x142ba53e0
// `dynamic atexit destructor for 'iClassPilgrim''
namespace f4m_142ba53f0 {
// src: PC_PDB_2019 0x142a35f40: iClassPilgrim. One definition, two functions: its dynamic initializer 0x142a35f40 and its atexit
// destructor 0x142ba53f0.
SettingT<GameSettingCollection> iClassPilgrim("iClassPilgrim", 2098);
}   // namespace f4m_142ba53f0

// @f4 0x142ba5420
// `dynamic atexit destructor for 'iClassPriest''
namespace f4m_142ba5430 {
// src: PC_PDB_2019 0x142a35fa0: iClassPriest. One definition, two functions: its dynamic initializer 0x142a35fa0 and its atexit
// destructor 0x142ba5430.
SettingT<GameSettingCollection> iClassPriest("iClassPriest", 145285);
}   // namespace f4m_142ba5430

// @f4 0x142ba5460
// `dynamic atexit destructor for 'iClassRogue''
namespace f4m_142ba5470 {
// src: PC_PDB_2019 0x142a36000: iClassRogue. One definition, two functions: its dynamic initializer 0x142a36000 and its atexit
// destructor 0x142ba5470.
SettingT<GameSettingCollection> iClassRogue("iClassRogue", 145292);
}   // namespace f4m_142ba5470

// @f4 0x142ba54a0
// `dynamic atexit destructor for 'iClassScout''
namespace f4m_142ba54b0 {
// src: PC_PDB_2019 0x142a36060: iClassScout. One definition, two functions: its dynamic initializer 0x142a36060 and its atexit
// destructor 0x142ba54b0.
SettingT<GameSettingCollection> iClassScout("iClassScout", 145290);
}   // namespace f4m_142ba54b0

// @f4 0x142ba54e0
// `dynamic atexit destructor for 'iClassSorcerer''
namespace f4m_142ba54f0 {
// src: PC_PDB_2019 0x142a360c0: iClassSorcerer. One definition, two functions: its dynamic initializer 0x142a360c0 and its atexit
// destructor 0x142ba54f0.
SettingT<GameSettingCollection> iClassSorcerer("iClassSorcerer", 145324);
}   // namespace f4m_142ba54f0

// @f4 0x142ba5520
// `dynamic atexit destructor for 'iClassSpellsword''
namespace f4m_142ba5530 {
// src: PC_PDB_2019 0x142a36120: iClassSpellsword. One definition, two functions: its dynamic initializer 0x142a36120 and its atexit
// destructor 0x142ba5530.
SettingT<GameSettingCollection> iClassSpellsword("iClassSpellsword", 146439);
}   // namespace f4m_142ba5530

// @f4 0x142ba5560
// `dynamic atexit destructor for 'iClassThief''
namespace f4m_142ba5570 {
// src: PC_PDB_2019 0x142a36180: iClassThief. One definition, two functions: its dynamic initializer 0x142a36180 and its atexit
// destructor 0x142ba5570.
SettingT<GameSettingCollection> iClassThief("iClassThief", 145295);
}   // namespace f4m_142ba5570

// @f4 0x142ba55a0
// `dynamic atexit destructor for 'iClassWarrior''
namespace f4m_142ba55b0 {
// src: PC_PDB_2019 0x142a361e0: iClassWarrior. One definition, two functions: its dynamic initializer 0x142a361e0 and its atexit
// destructor 0x142ba55b0.
SettingT<GameSettingCollection> iClassWarrior("iClassWarrior", 145287);
}   // namespace f4m_142ba55b0

// @f4 0x142ba55e0
// `dynamic atexit destructor for 'iClassWitchhunter''
namespace f4m_142ba55f0 {
// src: PC_PDB_2019 0x142a36240: iClassWitchhunter. One definition, two functions: its dynamic initializer 0x142a36240 and its atexit
// destructor 0x142ba55f0.
SettingT<GameSettingCollection> iClassWitchhunter("iClassWitchhunter", 145816);
}   // namespace f4m_142ba55f0

// @f4 0x142ba5620
// `dynamic atexit destructor for 'iCrimeDaysInPrisonMod''
namespace f4m_142ba5630 {
// src: PC_PDB_2019 0x142a362a0: iCrimeDaysInPrisonMod. One definition, two functions: its dynamic initializer 0x142a362a0 and its atexit
// destructor 0x142ba5630.
SettingT<GameSettingCollection> iCrimeDaysInPrisonMod("iCrimeDaysInPrisonMod", 100);
}   // namespace f4m_142ba5630

// @f4 0x142ba5660
// `dynamic atexit destructor for 'iCrimeGoldAttack''
namespace f4m_142ba5670 {
// src: PC_PDB_2019 0x142a36300: iCrimeGoldAttack. One definition, two functions: its dynamic initializer 0x142a36300 and its atexit
// destructor 0x142ba5670.
SettingT<GameSettingCollection> iCrimeGoldAttack("iCrimeGoldAttack", 40);
}   // namespace f4m_142ba5670

// @f4 0x142ba56a0
// `dynamic atexit destructor for 'iCrimeGoldEscape''
namespace f4m_142ba56b0 {
// src: PC_PDB_2019 0x142a36360: iCrimeGoldEscape. One definition, two functions: its dynamic initializer 0x142a36360 and its atexit
// destructor 0x142ba56b0.
SettingT<GameSettingCollection> iCrimeGoldEscape("iCrimeGoldEscape", 100);
}   // namespace f4m_142ba56b0

// @f4 0x142ba56e0
// `dynamic atexit destructor for 'iCrimeGoldMinValue''
namespace f4m_142ba56f0 {
// src: PC_PDB_2019 0x142a363c0: iCrimeGoldMinValue. One definition, two functions: its dynamic initializer 0x142a363c0 and its atexit
// destructor 0x142ba56f0.
SettingT<GameSettingCollection> iCrimeGoldMinValue("iCrimeGoldMinValue", 10);
}   // namespace f4m_142ba56f0

// @f4 0x142ba5720
// `dynamic atexit destructor for 'iCrimeGoldMurder''
namespace f4m_142ba5730 {
// src: PC_PDB_2019 0x142a36420: iCrimeGoldMurder. One definition, two functions: its dynamic initializer 0x142a36420 and its atexit
// destructor 0x142ba5730.
SettingT<GameSettingCollection> iCrimeGoldMurder("iCrimeGoldMurder", 1000);
}   // namespace f4m_142ba5730

// @f4 0x142ba5760
// `dynamic atexit destructor for 'iCrimeGoldPickpocket''
namespace f4m_142ba5770 {
// src: PC_PDB_2019 0x142a36480: iCrimeGoldPickpocket. One definition, two functions: its dynamic initializer 0x142a36480 and its atexit
// destructor 0x142ba5770.
SettingT<GameSettingCollection> iCrimeGoldPickpocket("iCrimeGoldPickpocket", 25);
}   // namespace f4m_142ba5770

// @f4 0x142ba57a0
// `dynamic atexit destructor for 'iCrimeGoldStealHorse''
namespace f4m_142ba57b0 {
// src: PC_PDB_2019 0x142a364e0: iCrimeGoldStealHorse. One definition, two functions: its dynamic initializer 0x142a364e0 and its atexit
// destructor 0x142ba57b0.
SettingT<GameSettingCollection> iCrimeGoldStealHorse("iCrimeGoldStealHorse", 25);
}   // namespace f4m_142ba57b0

// @f4 0x142ba57e0
// `dynamic atexit destructor for 'iCrimeGoldTrespass''
namespace f4m_142ba57f0 {
// src: PC_PDB_2019 0x142a36540: iCrimeGoldTrespass. One definition, two functions: its dynamic initializer 0x142a36540 and its atexit
// destructor 0x142ba57f0.
SettingT<GameSettingCollection> iCrimeGoldTrespass("iCrimeGoldTrespass", 5);
}   // namespace f4m_142ba57f0

// @f4 0x142ba5820
// `dynamic atexit destructor for 'iCrimeMaxNumberofDaysinJail''
namespace f4m_142ba5830 {
// src: PC_PDB_2019 0x142a365a0: iCrimeMaxNumberofDaysinJail. One definition, two functions: its dynamic initializer 0x142a365a0 and its atexit
// destructor 0x142ba5830.
SettingT<GameSettingCollection> iCrimeMaxNumberofDaysinJail("iCrimeMaxNumberofDaysinJail", 7);
}   // namespace f4m_142ba5830

// @f4 0x142ba5860
// `dynamic atexit destructor for 'iCrimeValueAttackValue''
namespace f4m_142ba5870 {
// src: PC_PDB_2019 0x142a36600: iCrimeValueAttackValue. One definition, two functions: its dynamic initializer 0x142a36600 and its atexit
// destructor 0x142ba5870.
SettingT<GameSettingCollection> iCrimeValueAttackValue("iCrimeValueAttackValue", 100);
}   // namespace f4m_142ba5870

// @f4 0x142ba58a0
// `dynamic atexit destructor for 'iDeathDropWeaponChance''
namespace f4m_142ba58b0 {
// src: PC_PDB_2019 0x142a36660: iDeathDropWeaponChance. One definition, two functions: its dynamic initializer 0x142a36660 and its atexit
// destructor 0x142ba58b0.
SettingT<GameSettingCollection> iDeathDropWeaponChance("iDeathDropWeaponChance", 0);
}   // namespace f4m_142ba58b0

// @f4 0x142ba58e0
// `dynamic atexit destructor for 'iDialogueDispositionFriendValue''
namespace f4m_142ba58f0 {
// src: PC_PDB_2019 0x142a366c0: iDialogueDispositionFriendValue. One definition, two functions: its dynamic initializer 0x142a366c0 and its atexit
// destructor 0x142ba58f0.
SettingT<GameSettingCollection> iDialogueDispositionFriendValue("iDialogueDispositionFriendValue", 50);
}   // namespace f4m_142ba58f0

// @f4 0x142ba5920
// `dynamic atexit destructor for 'iFallLegDamageChance''
namespace f4m_142ba5930 {
// src: PC_PDB_2019 0x142a36720: iFallLegDamageChance. One definition, two functions: its dynamic initializer 0x142a36720 and its atexit
// destructor 0x142ba5930.
SettingT<GameSettingCollection> iFallLegDamageChance("iFallLegDamageChance", 50);
}   // namespace f4m_142ba5930

// @f4 0x142ba5960
// `dynamic atexit destructor for 'iFlyLandingPreferredSpeed''
namespace f4m_142ba5970 {
// src: PC_PDB_2019 0x142a36780: iFlyLandingPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a36780 and its atexit
// destructor 0x142ba5970.
SettingT<GameSettingCollection> iFlyLandingPreferredSpeed("iFlyLandingPreferredSpeed", 2);
}   // namespace f4m_142ba5970

// @f4 0x142ba59a0
// `dynamic atexit destructor for 'iFlyMountedFastTravelPreferredSpeed''
namespace f4m_142ba59b0 {
// src: PC_PDB_2019 0x142a367e0: iFlyMountedFastTravelPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a367e0 and its atexit
// destructor 0x142ba59b0.
SettingT<GameSettingCollection> iFlyMountedFastTravelPreferredSpeed("iFlyMountedFastTravelPreferredSpeed", 2);
}   // namespace f4m_142ba59b0

// @f4 0x142ba59e0
// `dynamic atexit destructor for 'iGameplayiSpeakingEmotionDeltaChange''
namespace f4m_142ba59f0 {
// src: PC_PDB_2019 0x142a36840: iGameplayiSpeakingEmotionDeltaChange. One definition, two functions: its dynamic initializer 0x142a36840 and its atexit
// destructor 0x142ba59f0.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionDeltaChange("iGameplayiSpeakingEmotionDeltaChange", 10);
}   // namespace f4m_142ba59f0

// @f4 0x142ba5a20
// `dynamic atexit destructor for 'iGameplayiSpeakingEmotionListenValue''
namespace f4m_142ba5a30 {
// src: PC_PDB_2019 0x142a368a0: iGameplayiSpeakingEmotionListenValue. One definition, two functions: its dynamic initializer 0x142a368a0 and its atexit
// destructor 0x142ba5a30.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionListenValue("iGameplayiSpeakingEmotionListenValue", 50);
}   // namespace f4m_142ba5a30

// @f4 0x142ba5a60
// `dynamic atexit destructor for 'iHackingMaxWords''
namespace f4m_142ba5a70 {
// src: PC_PDB_2019 0x142a36900: iHackingMaxWords. One definition, two functions: its dynamic initializer 0x142a36900 and its atexit
// destructor 0x142ba5a70.
SettingT<GameSettingCollection> iHackingMaxWords("iHackingMaxWords", 20);
}   // namespace f4m_142ba5a70

// @f4 0x142ba5aa0
// `dynamic atexit destructor for 'iHackingMinWords''
namespace f4m_142ba5ab0 {
// src: PC_PDB_2019 0x142a36960: iHackingMinWords. One definition, two functions: its dynamic initializer 0x142a36960 and its atexit
// destructor 0x142ba5ab0.
SettingT<GameSettingCollection> iHackingMinWords("iHackingMinWords", 6);
}   // namespace f4m_142ba5ab0

// @f4 0x142ba5ae0
// `dynamic atexit destructor for 'iHorseTurnDegreesPerSecond''
namespace f4m_142ba5af0 {
// src: PC_PDB_2019 0x142a369c0: iHorseTurnDegreesPerSecond. One definition, two functions: its dynamic initializer 0x142a369c0 and its atexit
// destructor 0x142ba5af0.
SettingT<GameSettingCollection> iHorseTurnDegreesPerSecond("iHorseTurnDegreesPerSecond", 45);
}   // namespace f4m_142ba5af0

// @f4 0x142ba5b20
// `dynamic atexit destructor for 'iHorseTurnDegreesRampUpPerSecond''
namespace f4m_142ba5b30 {
// src: PC_PDB_2019 0x142a36a20: iHorseTurnDegreesRampUpPerSecond. One definition, two functions: its dynamic initializer 0x142a36a20 and its atexit
// destructor 0x142ba5b30.
SettingT<GameSettingCollection> iHorseTurnDegreesRampUpPerSecond("iHorseTurnDegreesRampUpPerSecond", 80);
}   // namespace f4m_142ba5b30

// @f4 0x142ba5b60
// `dynamic atexit destructor for 'iLowLevelNPCMaxLevel''
namespace f4m_142ba5b70 {
// src: PC_PDB_2019 0x142a36a80: iLowLevelNPCMaxLevel. One definition, two functions: its dynamic initializer 0x142a36a80 and its atexit
// destructor 0x142ba5b70.
SettingT<GameSettingCollection> iLowLevelNPCMaxLevel("iLowLevelNPCMaxLevel", 3);
}   // namespace f4m_142ba5b70

// @f4 0x142ba5ba0
// `dynamic atexit destructor for 'iNPCBasePerLevelHealthMult''
namespace f4m_142ba5bb0 {
// src: PC_PDB_2019 0x142a36ae0: iNPCBasePerLevelHealthMult. One definition, two functions: its dynamic initializer 0x142a36ae0 and its atexit
// destructor 0x142ba5bb0.
SettingT<GameSettingCollection> iNPCBasePerLevelHealthMult("iNPCBasePerLevelHealthMult", 4);
}   // namespace f4m_142ba5bb0

// @f4 0x142ba5be0
// `dynamic atexit destructor for 'iNumExplosionDecalCDPoint''
namespace f4m_142ba5bf0 {
// src: PC_PDB_2019 0x142a36b40: iNumExplosionDecalCDPoint. One definition, two functions: its dynamic initializer 0x142a36b40 and its atexit
// destructor 0x142ba5bf0.
SettingT<GameSettingCollection> iNumExplosionDecalCDPoint("iNumExplosionDecalCDPoint", 250);
}   // namespace f4m_142ba5bf0

// @f4 0x142ba5c20
// `dynamic atexit destructor for 'iNumberActorsGoThroughLoadDoorInCombat''
namespace f4m_142ba5c30 {
// src: PC_PDB_2019 0x142a36ba0: iNumberActorsGoThroughLoadDoorInCombat. One definition, two functions: its dynamic initializer 0x142a36ba0 and its atexit
// destructor 0x142ba5c30.
SettingT<GameSettingCollection> iNumberActorsGoThroughLoadDoorInCombat("iNumberActorsGoThroughLoadDoorInCombat", 2);
}   // namespace f4m_142ba5c30

// @f4 0x142ba5c60
// `dynamic atexit destructor for 'iPCStartSpellSkillLevel''
namespace f4m_142ba5c70 {
// src: PC_PDB_2019 0x142a36c00: iPCStartSpellSkillLevel. One definition, two functions: its dynamic initializer 0x142a36c00 and its atexit
// destructor 0x142ba5c70.
SettingT<GameSettingCollection> iPCStartSpellSkillLevel("iPCStartSpellSkillLevel", 30);
}   // namespace f4m_142ba5c70

// @f4 0x142ba5ca0
// `dynamic atexit destructor for 'iPerkHeavyArmorJumpSum''
namespace f4m_142ba5cb0 {
// src: PC_PDB_2019 0x142a36c60: iPerkHeavyArmorJumpSum. One definition, two functions: its dynamic initializer 0x142a36c60 and its atexit
// destructor 0x142ba5cb0.
SettingT<GameSettingCollection> iPerkHeavyArmorJumpSum("iPerkHeavyArmorJumpSum", 35);
}   // namespace f4m_142ba5cb0

// @f4 0x142ba5ce0
// `dynamic atexit destructor for 'iPerkHeavyArmorSinkSum''
namespace f4m_142ba5cf0 {
// src: PC_PDB_2019 0x142a36cc0: iPerkHeavyArmorSinkSum. One definition, two functions: its dynamic initializer 0x142a36cc0 and its atexit
// destructor 0x142ba5cf0.
SettingT<GameSettingCollection> iPerkHeavyArmorSinkSum("iPerkHeavyArmorSinkSum", 35);
}   // namespace f4m_142ba5cf0

// @f4 0x142ba5d20
// `dynamic atexit destructor for 'iPersuasionAngleMax''
namespace f4m_142ba5d30 {
// src: PC_PDB_2019 0x142a36d20: iPersuasionAngleMax. One definition, two functions: its dynamic initializer 0x142a36d20 and its atexit
// destructor 0x142ba5d30.
SettingT<GameSettingCollection> iPersuasionAngleMax("iPersuasionAngleMax", 90);
}   // namespace f4m_142ba5d30

// @f4 0x142ba5d60
// `dynamic atexit destructor for 'iPersuasionAngleMin''
namespace f4m_142ba5d70 {
// src: PC_PDB_2019 0x142a36d80: iPersuasionAngleMin. One definition, two functions: its dynamic initializer 0x142a36d80 and its atexit
// destructor 0x142ba5d70.
SettingT<GameSettingCollection> iPersuasionAngleMin("iPersuasionAngleMin", 10);
}   // namespace f4m_142ba5d70

// @f4 0x142ba5da0
// `dynamic atexit destructor for 'iPersuasionBribeCrime''
namespace f4m_142ba5db0 {
// src: PC_PDB_2019 0x142a36de0: iPersuasionBribeCrime. One definition, two functions: its dynamic initializer 0x142a36de0 and its atexit
// destructor 0x142ba5db0.
SettingT<GameSettingCollection> iPersuasionBribeCrime("iPersuasionBribeCrime", 90);
}   // namespace f4m_142ba5db0

// @f4 0x142ba5de0
// `dynamic atexit destructor for 'iPersuasionBribeGold''
namespace f4m_142ba5df0 {
// src: PC_PDB_2019 0x142a36e40: iPersuasionBribeGold. One definition, two functions: its dynamic initializer 0x142a36e40 and its atexit
// destructor 0x142ba5df0.
SettingT<GameSettingCollection> iPersuasionBribeGold("iPersuasionBribeGold", 10);
}   // namespace f4m_142ba5df0

// @f4 0x142ba5e20
// `dynamic atexit destructor for 'iPersuasionBribeRefuse''
namespace f4m_142ba5e30 {
// src: PC_PDB_2019 0x142a36ea0: iPersuasionBribeRefuse. One definition, two functions: its dynamic initializer 0x142a36ea0 and its atexit
// destructor 0x142ba5e30.
SettingT<GameSettingCollection> iPersuasionBribeRefuse("iPersuasionBribeRefuse", 60);
}   // namespace f4m_142ba5e30

// @f4 0x142ba5e60
// `dynamic atexit destructor for 'iPersuasionBribeScale''
namespace f4m_142ba5e70 {
// src: PC_PDB_2019 0x142a36f00: iPersuasionBribeScale. One definition, two functions: its dynamic initializer 0x142a36f00 and its atexit
// destructor 0x142ba5e70.
SettingT<GameSettingCollection> iPersuasionBribeScale("iPersuasionBribeScale", 5);
}   // namespace f4m_142ba5e70

// @f4 0x142ba5ea0
// `dynamic atexit destructor for 'iPersuasionDemandDisposition''
namespace f4m_142ba5eb0 {
// src: PC_PDB_2019 0x142a36f60: iPersuasionDemandDisposition. One definition, two functions: its dynamic initializer 0x142a36f60 and its atexit
// destructor 0x142ba5eb0.
SettingT<GameSettingCollection> iPersuasionDemandDisposition("iPersuasionDemandDisposition", -2);
}   // namespace f4m_142ba5eb0

// @f4 0x142ba5ee0
// `dynamic atexit destructor for 'iPersuasionDemandGold''
namespace f4m_142ba5ef0 {
// src: PC_PDB_2019 0x142a36fc0: iPersuasionDemandGold. One definition, two functions: its dynamic initializer 0x142a36fc0 and its atexit
// destructor 0x142ba5ef0.
SettingT<GameSettingCollection> iPersuasionDemandGold("iPersuasionDemandGold", 10);
}   // namespace f4m_142ba5ef0

// @f4 0x142ba5f20
// `dynamic atexit destructor for 'iPersuasionDemandRefuse''
namespace f4m_142ba5f30 {
// src: PC_PDB_2019 0x142a37020: iPersuasionDemandRefuse. One definition, two functions: its dynamic initializer 0x142a37020 and its atexit
// destructor 0x142ba5f30.
SettingT<GameSettingCollection> iPersuasionDemandRefuse("iPersuasionDemandRefuse", 75);
}   // namespace f4m_142ba5f30

// @f4 0x142ba5f60
// `dynamic atexit destructor for 'iPersuasionDemandScale''
namespace f4m_142ba5f70 {
// src: PC_PDB_2019 0x142a37080: iPersuasionDemandScale. One definition, two functions: its dynamic initializer 0x142a37080 and its atexit
// destructor 0x142ba5f70.
SettingT<GameSettingCollection> iPersuasionDemandScale("iPersuasionDemandScale", 5);
}   // namespace f4m_142ba5f70

// @f4 0x142ba5fa0
// `dynamic atexit destructor for 'iPersuasionInner''
namespace f4m_142ba5fb0 {
// src: PC_PDB_2019 0x142a370e0: iPersuasionInner. One definition, two functions: its dynamic initializer 0x142a370e0 and its atexit
// destructor 0x142ba5fb0.
SettingT<GameSettingCollection> iPersuasionInner("iPersuasionInner", 15);
}   // namespace f4m_142ba5fb0

// @f4 0x142ba5fe0
// `dynamic atexit destructor for 'iPersuasionMiddle''
namespace f4m_142ba5ff0 {
// src: PC_PDB_2019 0x142a37140: iPersuasionMiddle. One definition, two functions: its dynamic initializer 0x142a37140 and its atexit
// destructor 0x142ba5ff0.
SettingT<GameSettingCollection> iPersuasionMiddle("iPersuasionMiddle", 25);
}   // namespace f4m_142ba5ff0

// @f4 0x142ba6020
// `dynamic atexit destructor for 'iPersuasionOuter''
namespace f4m_142ba6030 {
// src: PC_PDB_2019 0x142a371a0: iPersuasionOuter. One definition, two functions: its dynamic initializer 0x142a371a0 and its atexit
// destructor 0x142ba6030.
SettingT<GameSettingCollection> iPersuasionOuter("iPersuasionOuter", 50);
}   // namespace f4m_142ba6030

// @f4 0x142ba6060
// `dynamic atexit destructor for 'iPersuasionPower1''
namespace f4m_142ba6070 {
// src: PC_PDB_2019 0x142a37200: iPersuasionPower1. One definition, two functions: its dynamic initializer 0x142a37200 and its atexit
// destructor 0x142ba6070.
SettingT<GameSettingCollection> iPersuasionPower1("iPersuasionPower1", 5);
}   // namespace f4m_142ba6070

// @f4 0x142ba60a0
// `dynamic atexit destructor for 'iPersuasionPower2''
namespace f4m_142ba60b0 {
// src: PC_PDB_2019 0x142a37260: iPersuasionPower2. One definition, two functions: its dynamic initializer 0x142a37260 and its atexit
// destructor 0x142ba60b0.
SettingT<GameSettingCollection> iPersuasionPower2("iPersuasionPower2", 20);
}   // namespace f4m_142ba60b0

// @f4 0x142ba60e0
// `dynamic atexit destructor for 'iPersuasionPower3''
namespace f4m_142ba60f0 {
// src: PC_PDB_2019 0x142a372c0: iPersuasionPower3. One definition, two functions: its dynamic initializer 0x142a372c0 and its atexit
// destructor 0x142ba60f0.
SettingT<GameSettingCollection> iPersuasionPower3("iPersuasionPower3", 40);
}   // namespace f4m_142ba60f0

// @f4 0x142ba6120
// `dynamic atexit destructor for 'iPlayerCustomClass''
namespace f4m_142ba6130 {
// src: PC_PDB_2019 0x142a37320: iPlayerCustomClass. One definition, two functions: its dynamic initializer 0x142a37320 and its atexit
// destructor 0x142ba6130.
SettingT<GameSettingCollection> iPlayerCustomClass("iPlayerCustomClass", 141379);
}   // namespace f4m_142ba6130

// @f4 0x142ba6160
// `dynamic atexit destructor for 'iPlayerHealthHeartbeatFadeMS''
namespace f4m_142ba6170 {
// src: PC_PDB_2019 0x142a37380: iPlayerHealthHeartbeatFadeMS. One definition, two functions: its dynamic initializer 0x142a37380 and its atexit
// destructor 0x142ba6170.
SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS("iPlayerHealthHeartbeatFadeMS", 1000);
}   // namespace f4m_142ba6170

// @f4 0x142ba61a0
// `dynamic atexit destructor for 'iRemoveExcessDeadComplexCount''
namespace f4m_142ba61b0 {
// src: PC_PDB_2019 0x142a373e0: iRemoveExcessDeadComplexCount. One definition, two functions: its dynamic initializer 0x142a373e0 and its atexit
// destructor 0x142ba61b0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount("iRemoveExcessDeadComplexCount", 3);
}   // namespace f4m_142ba61b0

// @f4 0x142ba61e0
// `dynamic atexit destructor for 'iRemoveExcessDeadComplexTotalActorCount''
namespace f4m_142ba61f0 {
// src: PC_PDB_2019 0x142a37440: iRemoveExcessDeadComplexTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37440 and its atexit
// destructor 0x142ba61f0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount("iRemoveExcessDeadComplexTotalActorCount", 20);
}   // namespace f4m_142ba61f0

// @f4 0x142ba6220
// `dynamic atexit destructor for 'iRemoveExcessDeadCount''
namespace f4m_142ba6230 {
// src: PC_PDB_2019 0x142a374a0: iRemoveExcessDeadCount. One definition, two functions: its dynamic initializer 0x142a374a0 and its atexit
// destructor 0x142ba6230.
SettingT<GameSettingCollection> iRemoveExcessDeadCount("iRemoveExcessDeadCount", 15);
}   // namespace f4m_142ba6230

// @f4 0x142ba6260
// `dynamic atexit destructor for 'iRemoveExcessDeadTotalActorCount''
namespace f4m_142ba6270 {
// src: PC_PDB_2019 0x142a37500: iRemoveExcessDeadTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37500 and its atexit
// destructor 0x142ba6270.
SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount("iRemoveExcessDeadTotalActorCount", 20);
}   // namespace f4m_142ba6270

// @f4 0x142ba62a0
// `dynamic atexit destructor for 'iSkillUsageSneakFullDetection''
namespace f4m_142ba62b0 {
// src: PC_PDB_2019 0x142a37560: iSkillUsageSneakFullDetection. One definition, two functions: its dynamic initializer 0x142a37560 and its atexit
// destructor 0x142ba62b0.
SettingT<GameSettingCollection> iSkillUsageSneakFullDetection("iSkillUsageSneakFullDetection", 100);
}   // namespace f4m_142ba62b0

// @f4 0x142ba62e0
// `dynamic atexit destructor for 'iSkillUsageSneakMinDetection''
namespace f4m_142ba62f0 {
// src: PC_PDB_2019 0x142a375c0: iSkillUsageSneakMinDetection. One definition, two functions: its dynamic initializer 0x142a375c0 and its atexit
// destructor 0x142ba62f0.
SettingT<GameSettingCollection> iSkillUsageSneakMinDetection("iSkillUsageSneakMinDetection", -18);
}   // namespace f4m_142ba62f0

// @f4 0x142ba6320
// `dynamic atexit destructor for 'iTrainingExpertCost''
namespace f4m_142ba6330 {
// src: PC_PDB_2019 0x142a37620: iTrainingExpertCost. One definition, two functions: its dynamic initializer 0x142a37620 and its atexit
// destructor 0x142ba6330.
SettingT<GameSettingCollection> iTrainingExpertCost("iTrainingExpertCost", 3);
}   // namespace f4m_142ba6330

// @f4 0x142ba6360
// `dynamic atexit destructor for 'iTrainingExpertSkill''
namespace f4m_142ba6370 {
// src: PC_PDB_2019 0x142a37680: iTrainingExpertSkill. One definition, two functions: its dynamic initializer 0x142a37680 and its atexit
// destructor 0x142ba6370.
SettingT<GameSettingCollection> iTrainingExpertSkill("iTrainingExpertSkill", 75);
}   // namespace f4m_142ba6370

// @f4 0x142ba63a0
// `dynamic atexit destructor for 'iTrainingJourneymanCost''
namespace f4m_142ba63b0 {
// src: PC_PDB_2019 0x142a376e0: iTrainingJourneymanCost. One definition, two functions: its dynamic initializer 0x142a376e0 and its atexit
// destructor 0x142ba63b0.
SettingT<GameSettingCollection> iTrainingJourneymanCost("iTrainingJourneymanCost", 1);
}   // namespace f4m_142ba63b0

// @f4 0x142ba63e0
// `dynamic atexit destructor for 'iTrainingJourneymanSkill''
namespace f4m_142ba63f0 {
// src: PC_PDB_2019 0x142a37740: iTrainingJourneymanSkill. One definition, two functions: its dynamic initializer 0x142a37740 and its atexit
// destructor 0x142ba63f0.
SettingT<GameSettingCollection> iTrainingJourneymanSkill("iTrainingJourneymanSkill", 50);
}   // namespace f4m_142ba63f0

// @f4 0x142ba6420
// `dynamic atexit destructor for 'iTrainingMasterCost''
namespace f4m_142ba6430 {
// src: PC_PDB_2019 0x142a377a0: iTrainingMasterCost. One definition, two functions: its dynamic initializer 0x142a377a0 and its atexit
// destructor 0x142ba6430.
SettingT<GameSettingCollection> iTrainingMasterCost("iTrainingMasterCost", 5);
}   // namespace f4m_142ba6430

// @f4 0x142ba6460
// `dynamic atexit destructor for 'iTrainingMasterSkill''
namespace f4m_142ba6470 {
// src: PC_PDB_2019 0x142a37800: iTrainingMasterSkill. One definition, two functions: its dynamic initializer 0x142a37800 and its atexit
// destructor 0x142ba6470.
SettingT<GameSettingCollection> iTrainingMasterSkill("iTrainingMasterSkill", 90);
}   // namespace f4m_142ba6470

// @f4 0x142ba64a0
// `dynamic atexit destructor for 'iTrainingNumAllowedPerLevel''
namespace f4m_142ba64b0 {
// src: PC_PDB_2019 0x142a37860: iTrainingNumAllowedPerLevel. One definition, two functions: its dynamic initializer 0x142a37860 and its atexit
// destructor 0x142ba64b0.
SettingT<GameSettingCollection> iTrainingNumAllowedPerLevel("iTrainingNumAllowedPerLevel", 5);
}   // namespace f4m_142ba64b0

// @f4 0x142ba64e0
// `dynamic atexit destructor for 'iTryTalkAnimationAmount''
namespace f4m_142ba64f0 {
// src: PC_PDB_2019 0x142a378c0: iTryTalkAnimationAmount. One definition, two functions: its dynamic initializer 0x142a378c0 and its atexit
// destructor 0x142ba64f0.
SettingT<GameSettingCollection> iTryTalkAnimationAmount("iTryTalkAnimationAmount", 5);
}   // namespace f4m_142ba64f0

// @f4 0x142ba6520
// `dynamic atexit destructor for 'iXPBase''
namespace f4m_142ba6530 {
// src: PC_PDB_2019 0x142a37920: iXPBase. One definition, two functions: its dynamic initializer 0x142a37920 and its atexit
// destructor 0x142ba6530.
SettingT<GameSettingCollection> iXPBase("iXPBase", 1000);
}   // namespace f4m_142ba6530

// @f4 0x142ba6560
// `dynamic atexit destructor for 'iXPBumpBase''
namespace f4m_142ba6570 {
// src: PC_PDB_2019 0x142a37980: iXPBumpBase. One definition, two functions: its dynamic initializer 0x142a37980 and its atexit
// destructor 0x142ba6570.
SettingT<GameSettingCollection> iXPBumpBase("iXPBumpBase", 100);
}   // namespace f4m_142ba6570

// @f4 0x142ba65a0
// `dynamic atexit destructor for 'iXPRewardDiscoverMapMarker''
namespace f4m_142ba65b0 {
// src: PC_PDB_2019 0x142a379e0: iXPRewardDiscoverMapMarker. One definition, two functions: its dynamic initializer 0x142a379e0 and its atexit
// destructor 0x142ba65b0.
SettingT<GameSettingCollection> iXPRewardDiscoverMapMarker("iXPRewardDiscoverMapMarker", 10);
}   // namespace f4m_142ba65b0

// @f4 0x142ba65e0
// `dynamic atexit destructor for 'iXPRewardDiscoverSecretArea''
namespace f4m_142ba65f0 {
// src: PC_PDB_2019 0x142a37a40: iXPRewardDiscoverSecretArea. One definition, two functions: its dynamic initializer 0x142a37a40 and its atexit
// destructor 0x142ba65f0.
SettingT<GameSettingCollection> iXPRewardDiscoverSecretArea("iXPRewardDiscoverSecretArea", 10);
}   // namespace f4m_142ba65f0

// @f4 0x142ba6620
// `dynamic atexit destructor for 'iXPRewardKillOpponent''
namespace f4m_142ba6630 {
// src: PC_PDB_2019 0x142a37aa0: iXPRewardKillOpponent. One definition, two functions: its dynamic initializer 0x142a37aa0 and its atexit
// destructor 0x142ba6630.
SettingT<GameSettingCollection> iXPRewardKillOpponent("iXPRewardKillOpponent", 20);
}   // namespace f4m_142ba6630

// @f4 0x142ba6660
// `dynamic atexit destructor for 'sExplosionSplashParticles''
namespace f4m_142ba6670 {
// src: PC_PDB_2019 0x142a37b00: sExplosionSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b00 and its atexit
// destructor 0x142ba6670.
SettingT<GameSettingCollection> sExplosionSplashParticles("sExplosionSplashParticles", "Effects\\ExplosionSplash.NIF");
}   // namespace f4m_142ba6670

// @f4 0x142ba66a0
// `dynamic atexit destructor for 'sSplashParticles''
namespace f4m_142ba66b0 {
// src: PC_PDB_2019 0x142a37b60: sSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b60 and its atexit
// destructor 0x142ba66b0.
SettingT<GameSettingCollection> sSplashParticles("sSplashParticles", "Effects\\waterSplash.NIF");
}   // namespace f4m_142ba66b0
