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
