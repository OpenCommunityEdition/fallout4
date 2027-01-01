#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>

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

// @f4 0x142a298b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a298c0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a298c0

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

// @f4 0x142b9e250
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b9e260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b9e260
