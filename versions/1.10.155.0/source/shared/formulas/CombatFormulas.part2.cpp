#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "Setting.h"

// @f4 0x14065ef80
// CombatFormulas::GetDamageSkillMultiplier   combatformulas.cpp:1176
namespace f4m_14065ef90 {
struct Object_14065ef90;

struct Object_14065ef90
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual unsigned char unk50();
};

extern float DAT_143728478;
extern float DAT_143728490;
extern float DAT_1437284a8;
extern float DAT_1437284c0;

float CombatFormulas_GetDamageSkillMultiplier(Object_14065ef90* apArg1, float apArg2)
{
    if (apArg1 != 0)
    {
        if (apArg1->unk50() != 0)
        {
            return ((DAT_1437284c0 - DAT_1437284a8) * (apArg2 * 0.01f)) + DAT_1437284a8;
        }
    }
    return ((DAT_143728490 - DAT_143728478) * (apArg2 * 0.01f)) + DAT_143728478;
}
}   // namespace f4m_14065ef90

// @f4 0x1406601e0
// CombatFormulas::CalcExplosionStagger   combatformulas.cpp:1837
namespace f4m_1406601f0 {
uint64_t CombatFormulas_CalcStagger(uint32_t, uint64_t, uint32_t, uint64_t);

extern float DAT_143729198;

uint64_t CombatFormulas_CalcExplosionStagger(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x140);
    if (!(value1 == 0)) {
        const float value2 = DAT_143729198;
        if (!(!(arg3 > value2))) {
            return CombatFormulas_CalcStagger(0, arg1, value1, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1406601f0

// @f4 0x140660210
// CombatFormulas::CalcStagger   combatformulas.cpp:1850
namespace f4m_140660220 {
class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESActorBase {
public:
    uint8_t unk00[0x1ac];
    int iLevel;
};

class Actor {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
    virtual void vfunc64();
    virtual void vfunc65();
    virtual void vfunc66();
    virtual void vfunc67();
    virtual void vfunc68();
    virtual void vfunc69();
    virtual void vfunc70();
    virtual void vfunc71();
    virtual void vfunc72();
    virtual void vfunc73();
    virtual void vfunc74();
    virtual void vfunc75();
    virtual void vfunc76();
    virtual void vfunc77();
    virtual void vfunc78();
    virtual void vfunc79();
    virtual void vfunc80();
    virtual void vfunc81();
    virtual void vfunc82();
    virtual void vfunc83();
    virtual void vfunc84();
    virtual void vfunc85();
    virtual void vfunc86();
    virtual void vfunc87();
    virtual void vfunc88();
    virtual void vfunc89();
    virtual void vfunc90();
    virtual void vfunc91();
    virtual void vfunc92();
    virtual void vfunc93();
    virtual void vfunc94();
    virtual void vfunc95();
    virtual void vfunc96();
    virtual void vfunc97();
    virtual void vfunc98();
    virtual void vfunc99();
    virtual void vfunc100();
    virtual void vfunc101();
    virtual void vfunc102();
    virtual void vfunc103();
    virtual void vfunc104();
    virtual void vfunc105();
    virtual void vfunc106();
    virtual void vfunc107();
    virtual void vfunc108();
    virtual void vfunc109();
    virtual void vfunc110();
    virtual void vfunc111();
    virtual void vfunc112();
    virtual void vfunc113();
    virtual void vfunc114();
    virtual void vfunc115();
    virtual void vfunc116();
    virtual void vfunc117();
    virtual void vfunc118();
    virtual void vfunc119();
    virtual void vfunc120();
    virtual void vfunc121();
    virtual void vfunc122();
    virtual void vfunc123();
    virtual void vfunc124();
    virtual void vfunc125();
    virtual void vfunc126();
    virtual void vfunc127();
    virtual void vfunc128();
    virtual void vfunc129();
    virtual void vfunc130();
    virtual void vfunc131();
    virtual void vfunc132();
    virtual void vfunc133();
    virtual void vfunc134();
    virtual void vfunc135();
    virtual void vfunc136();
    virtual void vfunc137();
    virtual void vfunc138();
    virtual void vfunc139();
    virtual void vfunc140();
    virtual void vfunc141();
    virtual void vfunc142();
    virtual void vfunc143();
    virtual void vfunc144();
    virtual TESActorBase* GetActorBase() throw();
};

class ActorValueOwner {
public:
    virtual void vfunc00();
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        kModStaggerTarget = 0x21,
        kModStaggerAttacker = 0x22
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

enum STAGGER_MAGNITUDE {
    kStaggerNone = 0,
    kStaggerLarge = 4
};

class CombatFormulas {
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude);
};

static inline Actor* ActorFromOwner(ActorValueOwner* apOwner)
{
    return apOwner ? (Actor*)((char*)apOwner - 0x58) : 0;
}

// src: PC_PDB_2019 0x140660220
STAGGER_MAGNITUDE CombatFormulas::CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude)
{
    Actor* attacker = ActorFromOwner(apAttacker);
    Actor* target = ActorFromOwner(apTarget);
    int attackerLevel = attacker ? attacker->GetActorBase()->iLevel : 1;
    aiStaggerMagnitude += attackerLevel;
    int targetLevel = target ? target->GetActorBase()->iLevel : 1;
    float ftempMagnitude = (float)(aiStaggerMagnitude - targetLevel);
    BGSObjectInstance attackerInstance((TESForm*)attacker, 0);
    BGSObjectInstance targetInstance((TESForm*)target, 0);
    if (attackerInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerAttacker, (Actor*)attackerInstance.pObject, &targetInstance, &ftempMagnitude);
    if (targetInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerTarget, (Actor*)targetInstance.pObject, &attackerInstance, &ftempMagnitude);
    int result = (int)ftempMagnitude;
    if (result > 4)
        result = 4;
    else if (result < 0)
        result = 0;
    return (STAGGER_MAGNITUDE)result;
}
}   // namespace f4m_140660220

// @f4 0x140660360
// CombatFormulas::CalcAttackActionPointsDrain   combatformulas.cpp:2264
namespace f4m_140660370 {
extern const float DAT_142c48d60;
extern float DAT_143728d60;
extern float DAT_143728d78;
extern float DAT_143729c90;
extern float DAT_143729ca8;
extern float DAT_143729cc0;

class Actor;
class ActorValueOwner;
class BGSEquipSlot;
class BGSKeyword;
class SpellItem;
class TESForm;
class TESObjectWEAP;

// src: PDB 1.10.155
class TBO_InstanceData
{
public:
	virtual void Release(int a_delete);
	long iRefCount;  // 08
};

// src: PDB 1.10.155
template <class T>
class BSTSmartPointer
{
public:
	T* pPtr;  // 00
};

// src: PDB 1.10.155
class BGSObjectInstance
{
public:
	TESForm* pObject;                                  // 00
	BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 08
};

// src: PDB 1.10.155
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PDB 1.10.155
class NiRefObject
{
public:
	virtual void dtr_NiRefObject();
	long iRefCount;  // 08
};

// src: PDB 1.10.155
struct AttackData
{
	float fDamageMult;            // 00
	float fAttackChance;          // 04
	SpellItem* pAttackSpell;      // 08
	unsigned int uiFlags;         // 10
	float fAttackAngle;           // 14
	float fStrikeAngle;           // 18
	int iStaggerOffset;           // 1C
	BGSKeyword* pAttackType;      // 20
	float fKnockdown;             // 28
	float fRecoveryTime;          // 2C
	float fActionPointsMult;      // 30
};

// src: PDB 1.10.155
class BGSAttackData : public NiRefObject
{
public:
	BSFixedString Event;               // 10
	AttackData Data;                   // 18
	BGSEquipSlot* pWeaponEquipSlot;    // 50
	BGSEquipSlot* pRequiredEquipSlot;  // 58
};

extern "C" float TESWeightForm_GetFormWeight(TESForm* apObject, TBO_InstanceData* apInstanceData);
extern "C" const BGSObjectInstanceT<TESObjectWEAP>* Actor_GetUnarmedWeapon(Actor* apActor, BGSObjectInstanceT<TESObjectWEAP>* apResult);
extern "C" void BGSObjectInstance_ctor(BGSObjectInstance* apInstance, const BGSObjectInstanceT<TESObjectWEAP>* apWeapon);
extern "C" void BGSEntryPoint_HandleEntryPoint(int aiEntryPoint, Actor* apActor, const BGSObjectInstance* apInstance, float* apValue);

static inline void ReleaseInstanceData(TBO_InstanceData* apInstanceData)
{
	if (apInstanceData != nullptr && _InterlockedDecrement(&apInstanceData->iRefCount) == 0)
		apInstanceData->Release(1);
}

struct CombatFormulas
{
	// src: PC_PDB_2019 0x140660370
	static float CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatFormulas::CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	float fActionPoints = 0.0f;

	// ActorValueOwner is a base subobject at offset 0x58 inside Actor
	Actor* pActor = apActor != nullptr ? reinterpret_cast<Actor*>(reinterpret_cast<char*>(apActor) - 0x58) : nullptr;

	if (((unsigned char)(apAttackData->Data.uiFlags >> 1) & 1) != 0)
	{
		if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
			fActionPoints = DAT_143728d78;
		else
			fActionPoints = DAT_143728d60;
	}
	else if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
	{
		BGSObjectInstanceT<TESObjectWEAP> weaponInstance;
		BGSObjectInstance unarmedInstance;

		float fFormWeight = TESWeightForm_GetFormWeight(arWeapon.pObject, arWeapon.spInstanceData.pPtr);
		fFormWeight = fFormWeight > 0.0f ? fFormWeight : DAT_142c48d60;
		fActionPoints = (DAT_143729ca8 * fFormWeight + DAT_143729c90) * DAT_143729cc0;

		const BGSObjectInstanceT<TESObjectWEAP>* pUnarmedWeapon = Actor_GetUnarmedWeapon(pActor, &weaponInstance);
		BGSObjectInstance_ctor(&unarmedInstance, pUnarmedWeapon);
		ReleaseInstanceData(weaponInstance.spInstanceData.pPtr);

		const BGSObjectInstance* pInstance = &unarmedInstance;
		if (arWeapon.pObject != nullptr)
			pInstance = &arWeapon;

		BGSEntryPoint_HandleEntryPoint(27, pActor, pInstance, &fActionPoints);

		ReleaseInstanceData(unarmedInstance.spInstanceData.pPtr);
	}

	return fActionPoints * apAttackData->Data.fActionPointsMult;
}
}   // namespace f4m_140660370

// @f4 0x1406604b0
// CombatFormulas::CalcBlockActionPointsDrain   combatformulas.cpp:2296
namespace f4m_1406604c0 {
extern "C" float DAT_143728d30;
extern "C" float DAT_143728d18;
extern "C" float DAT_143728d48;

struct FUN_1406604c0_Struct {
    uint8_t unk00[0x94];
    float unk94;
    uint8_t unk98[0x08];
    float unka0;
    uint8_t unka4[0x08];
    int32_t unkac;
};

extern "C" float CombatFormulas_CalcBlockActionPointsDrain(FUN_1406604c0_Struct* self)
{
    float a = self->unka0 * self->unk94;
    float b = (float)self->unkac * DAT_143728d30 + DAT_143728d48;
    return a * DAT_143728d18 + b;
}
}   // namespace f4m_1406604c0

// @f4 0x1406604f0
// CombatFormulas::CheckKnockdown   combatformulas.cpp:1882
namespace f4m_140660500 {
extern float DAT_142c4b7a8;
extern float DAT_143728b68;
extern float DAT_143728b80;
extern float DAT_143728730;
extern float DAT_143728700;
extern float DAT_143728748;
extern float DAT_142c66c1c;
extern float DAT_143728718;
extern float DAT_1437286e8;
extern float DAT_142c54438;

struct Value_140660500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

Value_140660500* BSTSingletonImplicit_QInstance();

struct Object_140660500 {
    virtual void unk00();
    virtual float unk08(uint64_t id);
    virtual void unk10();
    virtual float unk18(uint64_t id);
};

uint32_t BSRandom_UnsignedInt(uint32_t max);

bool CombatFormulas_CheckKnockdown(Object_140660500* owner, int arg)
{
    bool result = false;
    uint64_t id = BSTSingletonImplicit_QInstance()->unkd8;
    float value = owner->unk08(id);
    if (value > 0.0f && (value - static_cast<float>(arg)) > 0.0f) {
        id = BSTSingletonImplicit_QInstance()->unkd8;
        float max = owner->unk18(id);
        if (static_cast<float>(arg) / max * DAT_142c4b7a8 > DAT_143728b68) {
            result = true;
        } else if (static_cast<float>(arg) / value * DAT_142c4b7a8 > DAT_143728b80) {
            float chance = (static_cast<float>(arg) * DAT_143728730 + DAT_143728718) /
                           (DAT_142c66c1c * DAT_143728700 + DAT_1437286e8);
            if (chance >= DAT_143728748)
                (&chance)[0] = DAT_143728748;
            unsigned int roll = BSRandom_UnsignedInt(0xFFFFFFFFu) % 1000;
            chance *= DAT_142c54438;
            if (static_cast<int>(roll) < static_cast<int>(chance))
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140660500

// @f4 0x140660650
// CombatFormulas::GetKnockbackSpeed   combatformulas.cpp:1945
namespace f4m_140660660 {
extern float DAT_143728778;
extern const float DAT_142c66c1c;
extern float DAT_143728760;
extern float DAT_1437287a8;
extern float DAT_143728790;
// src: reasoned — evaluates an integer-scaled value with shared affine factors.
float EvaluateScaledIntegerValue(void *context, int32_t value) {
  (void)context;
  float factor = DAT_142c66c1c * DAT_143728778 + DAT_143728760;
  float result = static_cast<float>(value) * DAT_1437287a8 + DAT_143728790;
  return result * factor;
}
}   // namespace f4m_140660660

// @f4 0x1406606c0
// CombatFormulas::GetArrowGravity   combatformulas.cpp:1975
namespace f4m_1406606d0 {
extern "C" float DAT_143728880;
extern "C" float DAT_143728868;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143728958;

extern "C" float CombatFormulas_GetArrowGravity(float a, float b)
{
    float t = (DAT_143728868 - DAT_143728880 * b) * a + (DAT_142c48d60 - a) * DAT_143728958;
    return t >= 0.0f ? t : 0.0f;
}
}   // namespace f4m_1406606d0

// @f4 0x140660710
// CombatFormulas::CalcArrowPower   combatformulas.cpp:1994
namespace f4m_140660720 {
extern float DAT_1437288b0;
extern float DAT_142c48d60;
extern float DAT_143728910;
extern float DAT_1437288f8;

float CombatFormulas_CalcArrowPower(float value, float range, float fallbackRange)
{
    float low = DAT_1437288b0;
    float delta = value - low;
    float result = DAT_142c48d60;

    if (!(0.0f < delta))
        return DAT_143728910;

    if (!(0.0f < range))
        range = result;

    float span = (DAT_1437288f8 - low) / range;

    if (!(span <= delta))
    {
        result = (result - DAT_143728910) * (delta / span) + DAT_143728910;
    }

    return result;
}
}   // namespace f4m_140660720

// @f4 0x140660780
// CombatFormulas::GetArrowPowerSpeedMult   combatformulas.cpp:2033
namespace f4m_140660790 {
extern float DAT_143728910;
extern float DAT_142c48d60;
extern float DAT_143728928;

float CombatFormulas_GetArrowPowerSpeedMult(float value)
{
    return (value - DAT_143728910) / (DAT_142c48d60 - DAT_143728910) * (DAT_142c48d60 - DAT_143728928) + DAT_143728928;
}
}   // namespace f4m_140660790

// @f4 0x1406607c0
// CombatFormulas::GetArrowWeaponSpeedMult   combatformulas.cpp:2039
namespace f4m_1406607d0 {
extern uint32_t DAT_1459dc2d4;
extern float fconst;
extern float DAT_1437288c8;
extern float DAT_1437288e0;
extern float DAT_142c48d60;
extern float DAT_143728940;

float CombatFormulas_GetArrowWeaponSpeedMult(float value)
{
    float upper = DAT_1437288c8;
    float lower = DAT_1437288e0;
    float one = DAT_142c48d60;
    float clamped = value;
    float scale;

    if ((DAT_1459dc2d4 & 1) == 0)
    {
        scale = (one - DAT_143728940) / (upper - lower);
        DAT_1459dc2d4 |= 1;
        fconst = scale;
    }
    else
    {
        scale = fconst;
    }

    if (clamped >= upper)
        clamped = upper;
    if (clamped > lower)
        ;
    else
        clamped = lower;

    return one + (lower - clamped) * scale;
}
}   // namespace f4m_1406607d0

// @f4 0x1406608e0
// CombatFormulas::GetInitialTargetValue   combatformulas.cpp:2066
namespace f4m_1406608f0 {
// addr: 0x1406608f0
// src: reasoned from disassembly, names from PC_PDB_2019 0x1406608f0
extern "C" float powf(float, float);
extern "C" float DAT_143728b08;
extern "C" float DAT_143728ad8;
extern "C" float DAT_143728af0;
extern "C" float DAT_142c4b198;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143725800;
float CombatFormulas_GetInitialTargetValue(float afTargetBaseHealth, float afTargetCurrentHealth, float afActorBaseHealth, float afTargetModfiedDamage, float afDistance) {
    float fHealthLost = (afTargetBaseHealth - afTargetCurrentHealth) * DAT_143728ad8;
    float fDamageRatio = (afTargetModfiedDamage / afActorBaseHealth) * DAT_143728af0;
    float fDist = afDistance - DAT_143728b08;
    float fScaled = (fDist > 0.0f ? fDist : 0.0f) * DAT_142c4b198;
    return powf(DAT_142c48d60 / (fScaled + DAT_142c48d60), DAT_143725800) * (fDamageRatio + fHealthLost);
}
}   // namespace f4m_1406608f0

// @f4 0x140660970
// CombatFormulas::GetCriticalChance   combatformulas.cpp:2084
namespace f4m_140660980 {
extern void *BSTSingletonImplicit_QInstance();
// src: reasoned — evaluates an optional object's interface with a shared
// context.
float EvaluateOptionalObjectInterface(void *object) {
  if (object) {
    void *manager = BSTSingletonImplicit_QInstance();
    void *context =
        *reinterpret_cast<void **>(static_cast<uint8_t *>(manager) + 0xA0);
    void *component = static_cast<uint8_t *>(object) + 0x58;
    typedef float (*Evaluate)(void *, void *);
    Evaluate *methods = *static_cast<Evaluate **>(component);
    return methods[1](component, context);
  }
  return 0.0f;
}
}   // namespace f4m_140660980

// @f4 0x140660ae0
// CombatFormulas::CalcExplosionPower   combatformulas.cpp:1091
namespace f4m_140660af0 {
// The unit value.  src: reasoned name
extern "C" float DAT_142c48d60;

// Blends a value between two bounds and returns the falloff weight.
// src: reasoned name
float CombatFormulas_CalcExplosionPower(float value, float upper, float limit)
{
    if (value >= limit)
        return DAT_142c48d60;

    if (upper >= limit) {
        float t = (limit - value) / (upper - value);
        return DAT_142c48d60 - t * t;
    }

    return 0.0f;
}
}   // namespace f4m_140660af0

// @f4 0x140660b90
// CombatFormulas::GetGrenadeBounceTime   combatformulas.cpp:1146
namespace f4m_140660ba0 {
extern float DAT_1437293a8;
extern float DAT_1437293c0;

float CombatFormulas_GetGrenadeBounceTime()
{
    return ((DAT_1437293c0 - DAT_1437293a8) * 0.5f) + DAT_1437293a8;
}
}   // namespace f4m_140660ba0

// @f4 0x140660bc0
// CombatFormulas::GetBaseChanceToHitFromSize   combatformulas.cpp:1078
namespace f4m_140660bd0 {
// Does nothing (an empty override or callback).
void CombatFormulas_GetBaseChanceToHitFromSize()
{
}
}   // namespace f4m_140660bd0

// @f4 0x140660c70
// CombatFormulas::GetScreenSplatterCount   combatformulas.cpp:1157
namespace f4m_140660c80 {
extern float DAT_143728298;
extern float DAT_143728250;
extern float DAT_143728280;
extern float DAT_143728268;

float BSRandom_Float(float lo, float hi);

int CombatFormulas_GetScreenSplatterCount(float level)
{
    float range = DAT_143728298;
    float offset = DAT_143728250;
    float base = DAT_143728280 * level + DAT_143728268;
    float rnd = BSRandom_Float(-range, range);
    int value = (int)((base + offset) + rnd);
    return value < 0 ? 0 : value;
}
}   // namespace f4m_140660c80

// @f4 0x140662010
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140662020 {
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
}   // namespace f4m_140662020

// @f4 0x140662070
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140662080 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140662080;

class Checker_140662080 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140662080* a_item);  // 20
};

struct Callback_140662080 {
    bool*              result;   // 00
    Checker_140662080* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140662080* a_item);
};

uint32_t Callback_140662080::lambda_8070c6ed_op_call(void* a_key, Item_140662080* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140662080

// @f4 0x1406620c0
// <lambda_b9c944ed12adca13f3e08d8c84a6d106>::operator()   aiprocess.h:1380
namespace f4m_1406620d0 {
// BSTArray<EquippedItem, BSScrapArrayAllocator>::Add; adds one item and returns its index.  // src: PDB 1.10.155
extern "C" int BSTArray_Add(void* array, const void* item);

// lambda_b9c944ed_op_call  // src: PDB 1.10.155 (<lambda_b9c944ed12adca13f3e08d8c84a6d106>::operator())
__int64 lambda_b9c944ed_op_call(void** arEquippedItem, const void* item) {
    BSTArray_Add(*arEquippedItem, item);
    return 1;
}
}   // namespace f4m_1406620d0

// @f4 0x1406620f0
// <lambda_30d350e1ec4ffd9ccc667fc280b329ea>::operator()   aiprocess.h:1395
namespace f4m_140662100 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_30d350e1_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140662100

// @f4 0x140662200
// `anonymous namespace'::GetResistanceFactors   combatformulas.cpp:1611
namespace f4m_140662210 {
struct ActorValueInfo {
    enum { Resistance = 4 };
    unsigned char formAndValueData[0x16c];
    unsigned flagBits : 24;
    unsigned percentage : 1;
    unsigned upperFlags : 7;
    unsigned valueType;
};

struct ActorValueRegistry {
    enum Builtin {
        Physical = 21, Poison = 49, Fire = 92, Electrical = 93, Frost = 94,
        RadiationIngestion = 96, RadiationExposure = 97, Energy = 99
    };
    ActorValueInfo* values[132];
};
ActorValueRegistry* BSTSingletonImplicit_QInstance();

struct ResistanceSettings {
    float damageFactor, damageBase;
    float armorFactor, armorBase, reductionExponent;
    float minReduction, maxReduction;
};

// Physical resistance settings.
extern float DAT_1437294b0, DAT_1437294c8, DAT_1437294e0, DAT_1437294f8, DAT_143729510, DAT_143729528, DAT_143729540;

// Fire resistance settings.
extern float DAT_143729558, DAT_143729570, DAT_143729588, DAT_1437295a0, DAT_1437295b8, DAT_1437295d0, DAT_1437295e8;

// Frost resistance settings.
extern float DAT_143729600, DAT_143729618, DAT_143729630, DAT_143729648, DAT_143729660, DAT_143729678, DAT_143729690;

// Energy resistance settings.
extern float DAT_1437296a8, DAT_1437296c0, DAT_1437296d8, DAT_1437296f0, DAT_143729708, DAT_143729720, DAT_143729738;

// Electrical resistance settings.
extern float DAT_143729750, DAT_143729768, DAT_143729780, DAT_143729798, DAT_1437297b0, DAT_1437297c8, DAT_1437297e0;

// Radiation resistance settings.
extern float DAT_1437297f8, DAT_143729810, DAT_143729828, DAT_143729840, DAT_143729858, DAT_143729870, DAT_143729888;

// Poison resistance settings.
extern float DAT_1437298a0, DAT_1437298b8, DAT_1437298d0, DAT_1437298e8, DAT_143729900, DAT_143729918, DAT_143729930;

bool GetResistanceFactors_f(const ActorValueInfo* value, ResistanceSettings* settings)
{
    bool found = false;
    if (!value->percentage && value->valueType == ActorValueInfo::Resistance) {
        found = true;
        if (value == BSTSingletonImplicit_QInstance()->values[ActorValueRegistry::Physical]) {
            settings->damageFactor = DAT_1437294b0;
            settings->damageBase = DAT_1437294c8;
            settings->armorFactor = DAT_1437294e0;
            settings->armorBase = DAT_1437294f8;
            settings->reductionExponent = DAT_143729510;
            settings->minReduction = DAT_143729540;
            settings->maxReduction = DAT_143729528;
        } else if (value == BSTSingletonImplicit_QInstance()->values[ActorValueRegistry::Fire]) {
            settings->damageFactor = DAT_143729558;
            settings->damageBase = DAT_143729570;
            settings->armorFactor = DAT_143729588;
            settings->armorBase = DAT_1437295a0;
            settings->reductionExponent = DAT_1437295b8;
            settings->minReduction = DAT_1437295e8;
            settings->maxReduction = DAT_1437295d0;
        } else if (value == BSTSingletonImplicit_QInstance()->values[ActorValueRegistry::Frost]) {
            settings->damageFactor = DAT_143729600;
            settings->damageBase = DAT_143729618;
            settings->armorFactor = DAT_143729630;
            settings->armorBase = DAT_143729648;
            settings->reductionExponent = DAT_143729660;
            settings->minReduction = DAT_143729690;
            settings->maxReduction = DAT_143729678;
        } else if (value == BSTSingletonImplicit_QInstance()->values[ActorValueRegistry::Energy]) {
            settings->damageFactor = DAT_1437296a8;
            settings->damageBase = DAT_1437296c0;
            settings->armorFactor = DAT_1437296d8;
            settings->armorBase = DAT_1437296f0;
            settings->reductionExponent = DAT_143729708;
            settings->minReduction = DAT_143729738;
            settings->maxReduction = DAT_143729720;
        } else if (value == BSTSingletonImplicit_QInstance()->values[ActorValueRegistry::Electrical]) {
            settings->damageFactor = DAT_143729750;
            settings->damageBase = DAT_143729768;
            settings->armorFactor = DAT_143729780;
            settings->armorBase = DAT_143729798;
            settings->reductionExponent = DAT_1437297b0;
            settings->minReduction = DAT_1437297e0;
            settings->maxReduction = DAT_1437297c8;
        } else if (value == BSTSingletonImplicit_QInstance()->values[ActorValueRegistry::RadiationIngestion] ||
                   value == BSTSingletonImplicit_QInstance()->values[ActorValueRegistry::RadiationExposure]) {
            settings->damageFactor = DAT_1437297f8;
            settings->damageBase = DAT_143729810;
            settings->armorFactor = DAT_143729828;
            settings->armorBase = DAT_143729840;
            settings->reductionExponent = DAT_143729858;
            settings->minReduction = DAT_143729888;
            settings->maxReduction = DAT_143729870;
        } else if (value == BSTSingletonImplicit_QInstance()->values[ActorValueRegistry::Poison]) {
            settings->damageFactor = DAT_1437298a0;
            settings->damageBase = DAT_1437298b8;
            settings->armorFactor = DAT_1437298d0;
            settings->armorBase = DAT_1437298e8;
            settings->reductionExponent = DAT_143729900;
            settings->minReduction = DAT_143729930;
            settings->maxReduction = DAT_143729918;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace f4m_140662210

// @f4 0x140662670
// <lambda_c66724023f9fb91dc610660832cc48c6>::operator()   combatformulas.cpp:2383
namespace f4m_140662680 {
// The float combiner.  src: traced callee
extern "C" float lambda_a0c20160_op_call(void* p0, float value, void* p20);

// The argument object.  src: reasoned name
struct ArgObject {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;   // +0x1a
    uint8_t m_pad01b[5];
    void* m_pField20;     // +0x20
};

// The accumulator object.  src: reasoned name
struct Accumulator {
    void* m_pField0;   // +0x00
    float* m_pField8;  // +0x08
};

// Combines the float into the accumulator.  src: reasoned name
uint32_t lambda_c6672402_op_call(Accumulator* self, ArgObject* arg, float value)
{
    if (arg && arg->m_ucKind1a == 0xc) {
        float result = value;
        if (arg->m_pField20)
            result = lambda_a0c20160_op_call(self->m_pField0, value, arg->m_pField20);

        float* pOut = self->m_pField8;
        *pOut += result;
    }
    return 1;
}
}   // namespace f4m_140662680

// @f4 0x140662730
// <lambda_3309ef2b015e296c35defdfaafb797ca>::operator()   combatformulas.cpp:2534
namespace f4m_140662740 {
uint64_t BSTSingletonImplicit_QInstance();

uint8_t lambda_3309ef2b_op_call(uint64_t argument1,int64_t argument2)



{

  int64_t value1;

  

  value1 = BSTSingletonImplicit_QInstance();

  if (*(int64_t *)(value1 + 0x1f8) != argument2) {

    value1 = BSTSingletonImplicit_QInstance();

    if (*(int64_t *)(value1 + 0x118) != argument2) {

      value1 = BSTSingletonImplicit_QInstance();

      if (*(int64_t *)(value1 + 0x328) != argument2) {

        value1 = BSTSingletonImplicit_QInstance();

        if (*(int64_t *)(value1 + 0x330) != argument2) {

          return 0;

        }

      }

    }

  }

  return 1;

}
}   // namespace f4m_140662740

// @f4 0x140662790
// <lambda_3309ef2b015e296c35defdfaafb797ca>::<helper_func_cdecl>   combatformulas.cpp:2534
namespace f4m_1406627a0 {
uint64_t BSTSingletonImplicit_QInstance();

uint8_t lambda_3309ef2b(int64_t argument1)



{

  int64_t value1;

  

  value1 = BSTSingletonImplicit_QInstance();

  if (*(int64_t *)(value1 + 0x1f8) != argument1) {

    value1 = BSTSingletonImplicit_QInstance();

    if (*(int64_t *)(value1 + 0x118) != argument1) {

      value1 = BSTSingletonImplicit_QInstance();

      if (*(int64_t *)(value1 + 0x328) != argument1) {

        value1 = BSTSingletonImplicit_QInstance();

        if (*(int64_t *)(value1 + 0x330) != argument1) {

          return 0;

        }

      }

    }

  }

  return 1;

}
}   // namespace f4m_1406627a0

// @f4 0x140662820
// <lambda_ccbd8470701ce890397645d506f77a27>::operator()   combatformulas.cpp:2551
namespace f4m_140662830 {
typedef float (*MemberCallback140662830_27)(uint64_t, uint64_t);

uint64_t lambda_ccbd8470_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    if (!(value61 == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value61 != value211)) {
            const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value271 + 0x58);
            const float callResult391 = (*reinterpret_cast<const MemberCallback140662830_27*>(value311 + 0x8))((value271 + 0x58), value61);
            if (!(callResult391 > _mm_cvtss_f32(_mm_setzero_ps()))) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value501) = 1;
            }
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value611 = *reinterpret_cast<const uint8_t*>(value561);
    return static_cast<uint8_t>(value611 == static_cast<uint8_t>(0));
}
}   // namespace f4m_140662830

// @f4 0x140662880
// <lambda_d02714e6fa84c8c2248e8447b52131a5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140662890 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d02714e6_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140662890

// @f4 0x140662900
// <lambda_055bd46b9b12f919247d44f116e0ae11>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140662910 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_055bd46b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140662910

// @f4 0x140662990
// <lambda_2238e3716d02e87db4e31fba93350ece>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406629a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2238e371_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406629a0

// @f4 0x1406629b0
// <lambda_2238e3716d02e87db4e31fba93350ece>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406629c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_2238e371(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406629c0

// @f4 0x140662a20
// <lambda_9505c0fbbe40997278638fd2e5d24e7e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140662a30 {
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

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_9505c0fb_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140662a30

// @f4 0x140662a70
// <lambda_9505c0fbbe40997278638fd2e5d24e7e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140662a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9505c0fb(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140662a80

// @f4 0x140662af0
// <lambda_82c4be2d58dde2e78f63e1634b55d034>::operator()   aiprocess.h:1441
namespace f4m_140662b00 {
class TESForm;
class FormEntryArray;

struct FormEntry140662b00 {
    TESForm* form;
};

struct FormTypeCollector140662b00 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140662b00* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140662b00(FormTypeCollector140662b00* collector, const FormEntry140662b00& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140662b00

// @f4 0x140662b30
// <lambda_c6a13caa4efeeecd9352bbd33be9b88d>::operator()   aiprocess.h:1453
namespace f4m_140662b40 {
void BSTArray_Add_2(void* apArg1);

int lambda_c6a13caa_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140662b40

// @f4 0x140662bc0
// <lambda_8b8b7bb9793f99a7d83f86719c1eff0b>::operator()   combatformulas.cpp:2504
namespace f4m_140662bd0 {
// The object the counter lives on.  src: reasoned name
struct CountHolder
{
    int* m_pCounter;   // +0x00
    void* m_pField8;   // +0x08
    void* m_pField10;  // +0x10
};

// The candidate that is checked.  src: reasoned name
struct CountCandidate
{
    char pad0[0x100];
    void* m_pField100;  // +0x100
};

bool Actor_IsCrippled(void* aField8, void* aCandidate);

// Counts the candidate when it is the current one.  src: reasoned name
bool lambda_8b8b7bb9_op_call(CountHolder* self, CountCandidate* aCandidate)
{
    void* candidate = aCandidate->m_pField100;
    if (candidate)
    {
        if (candidate == *(void**)self->m_pField10)
        {
            if (Actor_IsCrippled(self->m_pField8, candidate))
                ++*self->m_pCounter;
        }
    }
    return true;
}
}   // namespace f4m_140662bd0

// @f4 0x140662c20
// <lambda_057807cb1de61585380160c06cc4c0cd>::operator()   combatformulas.cpp:2504
namespace f4m_140662c30 {
uint64_t BSTSingletonImplicit_QInstance();
uint64_t Actor_IsCrippled(uint64_t, uint64_t);

uint8_t lambda_057807cb_op_call(uint64_t *argument1,int64_t argument2)

{
  int64_t value1;
  char value2;
  int64_t value3;
  
  value1 = *(int64_t *)(argument2 + 0x100);
  if (value1 != 0) {
    value3 = BSTSingletonImplicit_QInstance();
    if ((((*(int64_t *)(value3 + 0x1f8) != value1) &&
         (value3 = BSTSingletonImplicit_QInstance(), *(int64_t *)(value3 + 0x118) != value1)) &&
        (value3 = BSTSingletonImplicit_QInstance(), *(int64_t *)(value3 + 0x328) != value1)) &&
       (value3 = BSTSingletonImplicit_QInstance(), *(int64_t *)(value3 + 0x330) != value1)) {
      return static_cast<uint8_t>(1);
    }
    value2 = (char)(Actor_IsCrippled((uint64_t)(argument1[1]),(uint64_t)(value1)));
    if (value2 != '\0') {
      *(int *)*argument1 = *(int *)*argument1 + 1;
    }
  }
  return static_cast<uint8_t>(1);
}
}   // namespace f4m_140662c30

// @f4 0x140662cc0
// <lambda_1f64d414225d5ada1ea411ed00e2e8be>::operator()   aiprocess.h:1441
namespace f4m_140662cd0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_1f64d414_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140662cd0

// @f4 0x140662e70
// AIProcess::ForEachAimModel<<lambda_db94416c13dea849603ed49c91a981c0> >   aiprocess.h:1457
namespace f4m_140662e80 {
void AIProcess_ForEachEquippedItem(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachAimModel(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem(owner, 0x2b, &pointer);
}
}   // namespace f4m_140662e80

// @f4 0x140662f90
// AIProcess::ForEachEquippedWeapon<<lambda_94251721d517032a1b966c5b83d1e54c> >   aiprocess.h:1452
namespace f4m_140662fa0 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_140662fa0

// @f4 0x140662fb0
// BGSTypedFormValuePair::ForEachPairFloat<<lambda_c66724023f9fb91dc610660832cc48c6> >   tesform.h:1585
namespace f4m_140662fc0 {
struct Form_140662fc0
{
    uint8_t unk00[0x1a];                
    uint8_t formType;                   
    uint8_t unk1b[5];                   
    void* ptr;                          
};

struct ElementPair_140662fc0
{
    Form_140662fc0* object;             
    uint32_t valueBits;                 
};

struct PairArray_140662fc0
{
    ElementPair_140662fc0* data;        
    uint8_t unk08[8];                   
    uint32_t count;                     
};

struct Context_140662fc0
{
    void* unk00;                        
    float* total;                       
};

extern "C" float lambda_a0c20160_op_call(void* target, float value, void* data);

void BGSTypedFormValuePair_ForEachPairFloat(Context_140662fc0* context, PairArray_140662fc0* array)
{
    if (!array)
        return;

    ElementPair_140662fc0* end = 0;
    ElementPair_140662fc0* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }

    for (ElementPair_140662fc0* pair = begin; pair != end; ++pair)
    {
        uint32_t valueBits = pair->valueBits;
        Form_140662fc0* form = pair->object;
        if (form && form->formType == 0xc)
        {
            void* ptr = form->ptr;
            float value;
            if (ptr)
                value = lambda_a0c20160_op_call(context->unk00, *(float*)&valueBits, ptr);
            else
                value = *(float*)&valueBits;
            *context->total = value + *context->total;
        }
    }
}
}   // namespace f4m_140662fc0

// @f4 0x140663050
// BGSBodyPartData::ForEachPart<<lambda_057807cb1de61585380160c06cc4c0cd> >   bgsbodypartdata.h:75
namespace f4m_140663060 {
// An entry in the owner's tracked-reference table.  The interesting handle is kept at +0x100.
struct TrackedRef {
    char beforeHandle[0x100];
    void* handle; // +0x100
};

// The owner of the tracked-reference table.
struct RefOwner {
    char beforeRefs[0x58];
    TrackedRef* refs[26]; // +0x58
};

// The shared reference registry queried by BSTSingletonImplicit_QInstance.
struct RefRegistry {
    char beforeNear[0x118];
    void* nearRef;      // +0x118
    char beforePrimary[0xd8];
    void* primaryRef;   // +0x1f8
    char beforeExtra[0x128];
    void* extraRef;     // +0x328
    void* extraRef2;    // +0x330
};

// State supplied by the caller: a counter to bump and a probe reference.
struct CountState {
    int* count;   // +0x0
    void* probe;  // +0x8
};

extern RefRegistry* BSTSingletonImplicit_QInstance();
extern bool Actor_IsCrippled(void* probe, void* handle);

// BGSBodyPartData_ForEachPart
void BGSBodyPartData_ForEachPart(RefOwner* owner, CountState* state)
{
    for (int i = 0; i < 26; ++i) {
        TrackedRef* ref = owner->refs[i];
        if (!ref)
            continue;
        void* handle = ref->handle;
        if (!handle)
            continue;
        if (BSTSingletonImplicit_QInstance()->primaryRef == handle ||
            BSTSingletonImplicit_QInstance()->nearRef == handle ||
            BSTSingletonImplicit_QInstance()->extraRef == handle ||
            BSTSingletonImplicit_QInstance()->extraRef2 == handle) {
            if (Actor_IsCrippled(state->probe, handle))
                ++*state->count;
        }
    }
}
}   // namespace f4m_140663060

// @f4 0x140663100
// BGSBodyPartData::ForEachPart<<lambda_8b8b7bb9793f99a7d83f86719c1eff0b> >   bgsbodypartdata.h:75
namespace f4m_1406631a0 {
// Forward declarations
struct BGSBodyPart; // src: PDB 1.10.155
struct ActorValueInfo; // src: PDB 1.10.155
struct Actor; // src: PDB 1.10.155

struct BGSBodyPartData // src: PDB 1.10.155
{
    char pad[0x58];
    BGSBodyPart *pPartArray[26];
};

struct BGSBodyPart // src: reasoned
{
    char pad[0x100];
    const ActorValueInfo *pActorValue;
};

// Lambda captured by value for GetCount (offsets from disassembly) // src: reasoned
struct Lambda_8b8b7bb
{
    unsigned int *uiCount;          // +0
    Actor *arActor;                 // +8
    const ActorValueInfo **arActorValue; // +0x10 (pointer to pointer, per disassembly)
};

// Actor::IsCrippled // src: PDB 1.10.155
char __fastcall Actor_IsCrippled(Actor *actor, const ActorValueInfo *pActorValue);

// BGSBodyPartData::ForEachPart<<lambda_8b8b7bb...>> // src: PDB 1.10.155
void __fastcall BGSBodyPartData_ForEachPart_2(BGSBodyPartData *thisPtr, const Lambda_8b8b7bb *arFunctor)
{
    BGSBodyPart **pPartArray = thisPtr->pPartArray;
    for (__int64 i = 26; i != 0; --i)
    {
        if (*pPartArray != nullptr)
        {
            const ActorValueInfo *pActorValue = (*pPartArray)->pActorValue;
            if (pActorValue != nullptr
                && pActorValue == *arFunctor->arActorValue
                && Actor_IsCrippled(arFunctor->arActor, pActorValue))
            {
                ++*arFunctor->uiCount;
            }
        }
        ++pPartArray;
    }
}
}   // namespace f4m_1406631a0

// @f4 0x140663170
// BGSBodyPartData::ForEachPart<<lambda_ccbd8470701ce890397645d506f77a27> >   bgsbodypartdata.h:75
namespace f4m_140663110 {
typedef float (*Callback)(__int64, __int64);
unsigned char BGSBodyPartData_ForEachPart_3(__int64 obj, __int64 obj2)
{
    unsigned char result;
    unsigned int index;
    __int64 cursor;
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    result = 1;
    index = 0;
    cursor = obj + 88;
    again:
    if (result != 0) {
        ptr = *(__int64*)cursor;
        if (ptr != 0) {
            value = *(__int64*)((char*)ptr + 0x100);
            if (value != 0) {
                if (value == *(__int64*)((char*)obj2 + 0x10)) {
                    ptr2 = *(__int64*)((char*)obj2 + 8);
                    if (!(((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr2 + 0x58) + 8))(ptr2 + 88, value) > (float)0)) {
                        *(unsigned char*)*(__int64*)obj2 = 1;
                    }
                }
            }
            result = *(unsigned char*)*(__int64*)obj2 == 0;
        }
        ++index;
        cursor += 8;
        if (index < 26) goto again;
    }
    return result;
}
}   // namespace f4m_140663110

// @f4 0x140663200
// `anonymous namespace'::GetCount<<lambda_3309ef2b015e296c35defdfaafb797ca> >   combatformulas.cpp:2498
namespace f4m_140663210 {
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t BGSBodyPartData_ForEachPart(uint64_t, uint64_t);

uint32_t GetCount_f(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    uint32_t localState2;
    localState2 = 0;
    const uint64_t callResult1 = Actor_GetBodyPartData(arg2);
    if (callResult1 == 0) {
        const uint32_t value3 = localState2;
        return value3;
    }
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1.value3 = arg1;
    BGSBodyPartData_ForEachPart(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    const uint32_t value7 = localState2;
    return value7;
}
}   // namespace f4m_140663210

// @f4 0x140663260
// `anonymous namespace'::GetCount<<lambda_5e3d6897af8231c7d80fb929b7d8afb5> >   combatformulas.cpp:2498
namespace f4m_140663270 {
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t Actor_IsCrippled(uint64_t, uint64_t);

int GetCount_2(int64_t *arg1,uint64_t arg2)
{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;
  int64_t value4;
  int value5;
  
  value5 = 0;
  value1 = Actor_GetBodyPartData((uint64_t)(arg2));
  if (value1 != 0) {
    value4 = 0x1a;
    value3 = (int64_t *)(value1 + 0x58);
    do {
      if ((((*value3 != 0) && (value1 = *(int64_t *)(*value3 + 0x100), value1 != 0)) &&
          (value1 == *arg1)) && (value2 = Actor_IsCrippled((uint64_t)(arg2), (uint64_t)(value1)), (char)value2 != 0)) {
        value5 = value5 + 1;
      }
      value3 = value3 + 1;
      value4 = value4 + -1;
    } while (value4 != 0);
  }
  return value5;
}
}   // namespace f4m_140663270

// @f4 0x1406633f0
// TESObjectWEAP::GetFireTime   tesobjectweap.h:545
namespace f4m_140663400 {
// The default value.  src: reasoned name
extern "C" float TESObjectWEAP_fDefaultFireSeconds;

// The value holder.  src: reasoned name
struct Holder
{
    char pad000[8];
    float m_f8;   // 0x08
};

// The optional source.  src: reasoned name
struct Some
{
    char pad000[0x98];
    Holder* m_p98;   // 0x98
    char pad0a0[0x28];
    float m_fC8;     // 0xc8
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x230];
    Holder* m_p230;   // 0x230
    char pad238[0x28];
    float m_f260;     // 0x260
};

// Picks the value and divides it by the matching scale.
// src: reasoned name
float TESObjectWEAP_GetFireTime(Self* self, Some* a2)
{
    float v = TESObjectWEAP_fDefaultFireSeconds;

    if (a2 != NULL && a2->m_p98 != NULL)
        v = a2->m_p98->m_f8;
    else if (self->m_p230 != NULL)
        v = self->m_p230->m_f8;

    float d = (a2 != NULL) ? a2->m_fC8 : self->m_f260;
    return v / d;
}
}   // namespace f4m_140663400

// @f4 0x140663440
// TESObjectWEAP::GetFullPowerSeconds   tesobjectweap.h:515
namespace f4m_140663450 {
struct Obj_140663450 {
    uint8_t unk00[0x290];
    float value290;
};

struct Sub_140663450 {
    uint8_t unk00[0xf8];
    float valuef8;
};

extern "C" float TESObjectWEAP_GetFullPowerSeconds(Obj_140663450* self, Sub_140663450* sub)
{
    if (sub != nullptr) {
        return sub->valuef8;
    }
    return self->value290;
}
}   // namespace f4m_140663450

// @f4 0x140663460
// BGSBodyPart::GetHealthPercent   bgsbodypart.h:159
namespace f4m_140663470 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x116.
uint8_t BGSBodyPart_GetHealthPercent(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x116);
}
}   // namespace f4m_140663470

// @f4 0x140663470
// TESObjectWEAP::GetHitBehavior   tesobjectweap.h:731
namespace f4m_140663480 {
struct TargetStruct
{
    uint64_t unk00[0x2b0 / 8];
    uint32_t unk2b0;
};

struct SourceStruct
{
    uint64_t unk00[0x118 / 8];
    uint32_t unk118;
};

extern "C" int32_t TESObjectWEAP_GetHitBehavior(TargetStruct* self, SourceStruct* source)
{
    if (source != nullptr)
    {
        return (int32_t)source->unk118;
    }

    return (int32_t)self->unk2b0;
}
}   // namespace f4m_140663480

// @f4 0x140663490
// TESObjectWEAP::GetMaxRange   tesobjectweap.h:691
namespace f4m_1406634a0 {
// src: reasoned name. Returns the effective value held by the optional source
// record, falling back to this object's own value when no source is supplied.
struct ValueSource {
    char pad[0xd4];
    float value;
};

struct ValueHolder {
    char pad[0x26c];
    float value;

    float GetEffectiveValue(const ValueSource* source) const;
};

float ValueHolder::GetEffectiveValue(const ValueSource* source) const {
    return source ? source->value : this->value;
}
}   // namespace f4m_1406634a0

// @f4 0x1406634b0
// TESObjectWEAP::GetMinRange   tesobjectweap.h:686
namespace f4m_1406634c0 {
struct Obj_1406634c0 {
    uint8_t unk00[0x268];
    float value268;
};

struct Sub_1406634c0 {
    uint8_t unk00[0xd0];
    float valued0;
};

extern "C" float TESObjectWEAP_GetMinRange(Obj_1406634c0* self, Sub_1406634c0* sub)
{
    if (sub != nullptr) {
        return sub->valued0;
    }
    return self->value268;
}
}   // namespace f4m_1406634c0

// @f4 0x1406634d0
// BGSObjectInstanceT<TESObjectWEAP>::GetObjectInstanceData   bgsobjectinstance.h:71
namespace f4m_1406634e0 {
class FUN_1406634e0_Source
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
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();    virtual void* GetValue(); // 0x2b8
};

// Reasoned: the cached value (0x08), else the source's value, else none.
struct FUN_1406634e0_Object
{
    void* BGSObjectInstanceT_GetObjectInstanceData() const;

    FUN_1406634e0_Source* source; // 0x00
    void*                 cached; // 0x08
};

void* FUN_1406634e0_Object::BGSObjectInstanceT_GetObjectInstanceData() const
{
    if (cached)
        return cached;
    if (source)
        return source->GetValue();
    return NULL;
}
}   // namespace f4m_1406634e0

// @f4 0x1406634f0
// BGSBodyPart::GetToHitChance   bgsbodypart.h:160
namespace f4m_140663500 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x117.
uint8_t BGSBodyPart_GetToHitChance(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x117);
}
}   // namespace f4m_140663500

// @f4 0x140663500
// ActorState::IsCrouching   actorstate.h:121
namespace f4m_140663510 {
bool ActorState_IsCrouching(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    return (((value1 >> 11) & 7) - 1) <= 3;
}
}   // namespace f4m_140663510

// @f4 0x140663520
// TESObjectWEAP::IsVariablePowerWeapon   tesobjectweap.h:848
namespace f4m_140663530 {
struct UnknownData
{
    uint8_t unknown000[0xf8];
    float unknown0f8;
    uint8_t unknown0fc[0x194];
    float unknown290;
    uint8_t unknown294[0x3b];
    uint8_t unknown2cf;
};

bool TESObjectWEAP_IsVariablePowerWeapon(UnknownData* object, UnknownData* other)
{
    return object->unknown2cf == 7 ||
           (other != nullptr ? other->unknown0f8 : object->unknown290) > 0.0f;
}
}   // namespace f4m_140663530

// @f4 0x140663550
// NiMax   nimath.inl:142
namespace f4m_140663560 {
// Returns the larger of the two values.
int NiMax(int a, int b) {
    return a > b ? a : b;
}
}   // namespace f4m_140663560

// @f4 0x140663560
// ActorValue::QAIM_STABILITY   actorvalue.h:195
namespace f4m_140663570 {
// The engine's process-wide singleton. Only the fields this unit touches are named.
struct UnkSingleton {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

UnkSingleton* BSTSingletonImplicit_QInstance();

// Returns the pointer stored at offset 0x20 of the process-wide singleton.
void* ActorValue_QAIM_STABILITY()
{
    return BSTSingletonImplicit_QInstance()->unk20;
}
}   // namespace f4m_140663570

// @f4 0x140663580
// ActorValue::QATTACK_CONDITION_ALT1   actorvalue.h:293
namespace f4m_140663590 {
// ActorValue_QATTACK_CONDITION_ALT1: the pointer at +0x328 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140663590 {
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
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    void*    value;  // 328
};

Inner_140663590* BSTSingletonImplicit_QInstance();

void* ActorValue_QATTACK_CONDITION_ALT1()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140663590

// @f4 0x1406635a0
// ActorValue::QATTACK_CONDITION_ALT2   actorvalue.h:294
namespace f4m_1406635b0 {
// ActorValue_QATTACK_CONDITION_ALT2: the pointer at +0x330 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1406635b0 {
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
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    void*    value;  // 330
};

Inner_1406635b0* BSTSingletonImplicit_QInstance();

void* ActorValue_QATTACK_CONDITION_ALT2()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1406635b0

// @f4 0x1406635c0
// ActorValue::QATTACK_DAMAGE_MULT   actorvalue.h:200
namespace f4m_1406635d0 {
struct Ret {
    char m_pad_0x0[0x48];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_QInstance();
void* ActorValue_QATTACK_DAMAGE_MULT() { return *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x48); }
}   // namespace f4m_1406635d0

// @f4 0x140663600
// ActorValue::QBLOCK   actorvalue.h:202
namespace f4m_140663610 {
struct Ret {
    char m_pad_0x0[0x58];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_QInstance();
void* ActorValue_QBLOCK() { return *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x58); }
}   // namespace f4m_140663610

// @f4 0x140663620
// ActorValue::QCRITICAL_CHANCE   actorvalue.h:211
namespace f4m_140663630 {
// ActorValue_QCRITICAL_CHANCE: the pointer at +0xA0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140663630 {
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
    void*    value;  // A0
};

Inner_140663630* BSTSingletonImplicit_QInstance();

void* ActorValue_QCRITICAL_CHANCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140663630

// @f4 0x140663680
// ActorValue::QELECTRICAL_RESISTANCE   actorvalue.h:285
namespace f4m_140663690 {
struct ActorValue;

struct ActorValueCatalog {
    enum { ValueIndex = 0x5d };
    ActorValue* entries[ValueIndex + 1];
};

ActorValueCatalog* BSTSingletonImplicit_QInstance();

ActorValue* ActorValue_QELECTRICAL_RESISTANCE()
{
    return BSTSingletonImplicit_QInstance()->entries[ActorValueCatalog::ValueIndex];
}
}   // namespace f4m_140663690

// @f4 0x1406636a0
// ActorValue::QENERGY_RESISTANCE   actorvalue.h:291
namespace f4m_1406636b0 {
// ActorValue_QENERGY_RESISTANCE: the pointer at +0x318 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1406636b0 {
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
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    void*    value;  // 318
};

Inner_1406636b0* BSTSingletonImplicit_QInstance();

void* ActorValue_QENERGY_RESISTANCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1406636b0

// @f4 0x1406636d0
// ActorValue::QFIRE_RESISTANCE   actorvalue.h:284
namespace f4m_1406636e0 {
// ActorValue_QFIRE_RESISTANCE: the pointer at +0x2E0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1406636e0 {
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
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    void*    value;  // 2E0
};

Inner_1406636e0* BSTSingletonImplicit_QInstance();

void* ActorValue_QFIRE_RESISTANCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1406636e0

// @f4 0x1406636f0
// ActorValue::QFROST_RESISTANCE   actorvalue.h:286
namespace f4m_140663700 {
// ActorValue_QFROST_RESISTANCE: the pointer at +0x2F0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140663700 {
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
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    void*    value;  // 2F0
};

Inner_140663700* BSTSingletonImplicit_QInstance();

void* ActorValue_QFROST_RESISTANCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140663700

// @f4 0x140663710
// ActorValue::QLEFT_ATTACK_CONDITION   actorvalue.h:226
namespace f4m_140663720 {
// ActorValue_QLEFT_ATTACK_CONDITION: the pointer at +0x118 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140663720 {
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
    void*    value;  // 118
};

Inner_140663720* BSTSingletonImplicit_QInstance();

void* ActorValue_QLEFT_ATTACK_CONDITION()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140663720

// @f4 0x140663730
// ActorValue::QLEFT_WEAPON_SPEED_MULT   actorvalue.h:229
namespace f4m_140663740 {
// ActorValue_QLEFT_WEAPON_SPEED_MULT: the pointer at +0x130 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140663740 {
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
    void*    value;  // 130
};

Inner_140663740* BSTSingletonImplicit_QInstance();

void* ActorValue_QLEFT_WEAPON_SPEED_MULT()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140663740

// @f4 0x140663760
// ActorValue::QMELEE_DAMAGE   actorvalue.h:233
namespace f4m_140663770 {
struct UnkStruct_14006b1f0 {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk150;
};

extern "C" UnkStruct_14006b1f0* BSTSingletonImplicit_QInstance();

extern "C" uint64_t ActorValue_QMELEE_DAMAGE()
{
    UnkStruct_14006b1f0* ptr = BSTSingletonImplicit_QInstance();
    return ptr->unk150;
}
}   // namespace f4m_140663770

// @f4 0x1406637a0
// ActorValue::QPERCEPTION   actorvalue.h:237
namespace f4m_1406637b0 {
// ActorValue_QPERCEPTION: the pointer at +0x170 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1406637b0 {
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
    void*    value;  // 170
};

Inner_1406637b0* BSTSingletonImplicit_QInstance();

void* ActorValue_QPERCEPTION()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1406637b0

// @f4 0x1406637c0
// ActorValue::QPOISON_RESISTANCE   actorvalue.h:240
namespace f4m_1406637d0 {
// ActorValue_QPOISON_RESISTANCE: the pointer at +0x188 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1406637d0 {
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
    void*    value;  // 188
};

Inner_1406637d0* BSTSingletonImplicit_QInstance();

void* ActorValue_QPOISON_RESISTANCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1406637d0

// @f4 0x1406637f0
// ActorValue::QRAD_EXPOSURE_RESISTANCE   actorvalue.h:289
namespace f4m_140663800 {
// ActorValue_QRAD_EXPOSURE_RESISTANCE: the pointer at +0x308 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140663800 {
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
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    void*    value;  // 308
};

Inner_140663800* BSTSingletonImplicit_QInstance();

void* ActorValue_QRAD_EXPOSURE_RESISTANCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140663800

// @f4 0x140663810
// ActorValue::QRAD_INGESTION_RESISTANCE   actorvalue.h:288
namespace f4m_140663820 {
struct UnkStruct_14006b1f0 {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk300;
};

extern "C" UnkStruct_14006b1f0* BSTSingletonImplicit_QInstance();

extern "C" uint64_t ActorValue_QRAD_INGESTION_RESISTANCE()
{
    UnkStruct_14006b1f0* ptr = BSTSingletonImplicit_QInstance();
    return ptr->unk300;
}
}   // namespace f4m_140663820

// @f4 0x140663830
// ActorValue::QRIGHT_ATTACK_CONDITION   actorvalue.h:255
namespace f4m_140663840 {
// ActorValue_QRIGHT_ATTACK_CONDITION: the pointer at +0x1F8 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140663840 {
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
    void*    value;  // 1F8
};

Inner_140663840* BSTSingletonImplicit_QInstance();

void* ActorValue_QRIGHT_ATTACK_CONDITION()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140663840

// @f4 0x1406638a0
// CombatState::QTargetLost   combatstate.h:100
namespace f4m_1406638b0 {
struct Record_1406638b0
{
    unsigned char unknown[0x21];
    unsigned char value;
};

unsigned char CombatState_QTargetLost(const Record_1406638b0* self)
{
    return self->value;
}
}   // namespace f4m_1406638b0

// @f4 0x1406638c0
// ActorValue::QUNARMED_DAMAGE   actorvalue.h:268
namespace f4m_1406638d0 {
void *BSTSingletonImplicit_QInstance();

void *ActorValue_QUNARMED_DAMAGE() {
  char *result = static_cast<char *>(BSTSingletonImplicit_QInstance());
  return *reinterpret_cast<void **>(result + 0x260);
}
}   // namespace f4m_1406638d0
