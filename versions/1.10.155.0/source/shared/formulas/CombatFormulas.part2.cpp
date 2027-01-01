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
