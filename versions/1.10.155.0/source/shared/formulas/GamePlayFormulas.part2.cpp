#include "f4_common.h"
#include <math.h>
#include "Setting.h"

// @f4 0x140663c20
// GamePlayFormulas::GetActorWalkSpeed   gameplayformulas.cpp:658
namespace f4m_140663c30 {
class ActorValueOwner
{
 public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(void* value) const;
};

class ActorValue
{
 public:
    unsigned char pad00[0x238];
    void* value;
};

ActorValue& BSTSingletonImplicit_QInstance(void);

extern const float DAT_14372c6f0;
extern const float DAT_14372c750;
extern const float DAT_14372c6d8;
extern const float DAT_142c48d60;
extern const float DAT_14372c708;
extern const float DAT_142c4b198;

class GamePlayFormulas
{
 public:
    static float GetActorWalkSpeed(ActorValueOwner* apActor, float afEquippedWeight, bool abSneaking);
};

// src: PC_PDB_2019 0x140663c30
float GamePlayFormulas::GetActorWalkSpeed(ActorValueOwner* apActor, float afEquippedWeight, bool abSneaking)
{
    float maxWeight = DAT_14372c6f0;
    float speed = DAT_14372c750;
    float weight = afEquippedWeight;

    if (weight > maxWeight)
        weight = maxWeight;

    float range = maxWeight - DAT_14372c6d8;
    float ratio = (DAT_14372c6d8 + weight) / range;
    speed *= DAT_142c48d60 - ratio * DAT_14372c708;

    ActorValue& actorValue = BSTSingletonImplicit_QInstance();
    float value = apActor->GetActorValue(actorValue.value);
    value *= DAT_142c4b198;

    if (value > 0.0f)
        speed *= value;

    if (speed < 0.0f)
        return 0.0f;

    return speed;
}
}   // namespace f4m_140663c30

// @f4 0x140663ef0
// GamePlayFormulas::CalculateEnchantmentCost   gameplayformulas.cpp:1029
namespace f4m_140663f00 {
extern float DAT_14372b3b8;
extern float DAT_14372b3d0;

float GamePlayFormulas_CalculateEnchantmentCost(float first, float second, float third)
{
    if (first == 0.0f)
        return 0.0f;
    return DAT_14372b3b8 * second + first + DAT_14372b3d0 * third;
}
}   // namespace f4m_140663f00

// @f4 0x140664830
// GamePlayFormulas::GetHackingWordCount   gameplayformulas.cpp:1330
namespace f4m_140664840 {
// addr: 0x140664840
// src: public symbols, PC_PDB_2019 0x140664840 GamePlayFormulas::GetHackingWordCount
extern uint32_t DAT_14372cd98;   // max hacking words setting
extern uint32_t DAT_14372cd80;   // min hacking words setting

uint32_t GamePlayFormulas_GetHackingWordCount(float afPlayerIntelligence) {
    uint32_t maxWords = DAT_14372cd98;
    uint32_t minWords = DAT_14372cd80;
    if (maxWords > 20) maxWords = 20;
    if (maxWords < minWords) minWords = maxWords;
    float lo = afPlayerIntelligence > 1.0f ? afPlayerIntelligence : 1.0f;
    float intel = lo < 10.0f ? lo : 10.0f;
    float t = (1.0f - (intel - 1.0f) * 0.11111111f) * (float)(maxWords - minWords);
    int whole = (int)t;
    float rounded = (float)(whole + ((t - (float)whole) >= 0.5f));
    return (uint32_t)rounded + minWords;
}
}   // namespace f4m_140664840

// @f4 0x140664b70
// GamePlayFormulas::GetExperienceReward   gameplayformulas.cpp:1077
namespace f4m_140664b80 {
extern "C" void* BSTSingletonImplicit_QInstance();

extern "C" float DAT_142c48d60;
extern "C" uint8_t DAT_140000000[];

struct Cls_140664b80 {
    uint8_t unk00[8];
    float unk08;
};

extern "C" float GamePlayFormulas_GetExperienceReward(int a, int b, float c)
{
    float xmm7 = 0.0f;
    float xmm8 = c;
    if (xmm8 < xmm7) {
        Cls_140664b80* p = *reinterpret_cast<Cls_140664b80**>(
            DAT_140000000 + static_cast<int64_t>(a) * 8 + 0x372d270);
        if (p != nullptr) {
            xmm8 = p->unk08;
        }
    }
    void* r1 = BSTSingletonImplicit_QInstance();
    float xmm6 = DAT_142c48d60;
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r1) + 0xd0);
    void* r2 = BSTSingletonImplicit_QInstance();
    if (rbx == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r2) + 0xd8)) {
        Cls_140664b80* p = *reinterpret_cast<Cls_140664b80**>(
            DAT_140000000 + static_cast<int64_t>(b) * 8 + 0x3729f50);
        xmm6 = p->unk08;
    } else {
        void* r3 = BSTSingletonImplicit_QInstance();
        if (rbx == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r3) + 0xd0)) {
            Cls_140664b80* p = *reinterpret_cast<Cls_140664b80**>(
                DAT_140000000 + static_cast<int64_t>(b) * 8 + 0x3729f88);
            xmm6 = p->unk08;
        }
    }
    xmm6 = xmm6 * xmm8;
    if (xmm6 < xmm7) {
        return xmm7;
    }
    return xmm6;
}
}   // namespace f4m_140664b80

// @f4 0x140664d30
// GamePlayFormulas::GetDifficultyEffectMultipliers   gameplayformulas.cpp:1271
namespace f4m_140664d40 {
struct Item8 {
    uint8_t unk00[8];
    float val8;
};

extern "C" float DAT_142c48d60;
extern "C" Item8* pDiffMultEffectMagnitude[];
extern "C" Item8* pDiffMultEffectDuration[];

// src: PC_PDB_2019 0x140664d40
void target_140664d40(int32_t idx, bool inv, float* out1, float* out2) {
    float one = DAT_142c48d60;
    float v1 = pDiffMultEffectMagnitude[idx]->val8;
    *out1 = (inv && v1 != 0.0f) ? (one / v1) : v1;
    float v2 = pDiffMultEffectDuration[idx]->val8;
    *out2 = (inv && v2 != 0.0f) ? (one / v2) : v2;
}
}   // namespace f4m_140664d40

// @f4 0x1406650d0
// GamePlayFormulas::CalculateItemHealthDamageBonus   gameplayformulas.cpp:1626
namespace f4m_1406650e0 {
extern "C" void* ExtraHealth_HealthPrefixData;
extern "C" void* DAT_1436d2858;
extern "C" float DAT_142c48d60;
extern "C" float DAT_14372d170;

extern "C" float GamePlayFormulas_CalculateItemHealthDamageBonus(float xmm0)
{
    void* rcx = ExtraHealth_HealthPrefixData;
    float xmm2 = DAT_142c48d60;
    float xmm1 = xmm0;
    float xmm3 = 0.0f;
    float xmm4;
    float xmm0out;
    if (rcx != nullptr && DAT_1436d2858 != nullptr) {
        xmm4 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rcx) + 8);
        xmm0out = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(DAT_1436d2858) + 8) - xmm4;
        if (xmm0out == xmm3) {
            xmm0out = xmm2;
        }
    } else {
        xmm4 = xmm2;
        xmm0out = xmm2;
    }
    xmm1 = (xmm1 - xmm4) / xmm0out;
    xmm1 = xmm1 * (DAT_14372d170 - xmm2) + xmm2;
    if (xmm1 > xmm3) {
        return xmm1;
    }
    return xmm3;
}
}   // namespace f4m_1406650e0

// @f4 0x140665140
// GamePlayFormulas::CalculateItemHealthArmorBonus   gameplayformulas.cpp:1640
namespace f4m_140665150 {
struct TESGlobal
{
	uint64_t unk00;  // 00
	float    value;  // 08
};

extern TESGlobal* ExtraHealth_HealthPrefixData;  // minimum
extern TESGlobal* DAT_1436d2858;  // maximum
extern const float DAT_142c48d60;  // 1.0
extern const float DAT_14372d188;  // scale
extern const float DAT_142c49180;  // keyword multiplier

class BGSKeywordForm
{
public:
	virtual void Unk00();
	virtual bool HasKeyword(void* a_keyword, void* a_data);  // 08
};

struct Actor
{
	uint8_t        unk000[0x210];
	BGSKeywordForm keywords;  // 210
};

class BGSDefaultObjectManager  // src: RTTI
{
public:
	uint8_t unk000[0xB28];
	void*   keyword;  // B28
};

template <class T>
class BSTSingletonImplicit  // src: symbol registry
{
public:
	static T& QInstance();
};

float GamePlayFormulas_CalculateItemHealthArmorBonus(float a_value, Actor* a_actor, void* a_data)
{
	float minimum;
	float range;
	if (ExtraHealth_HealthPrefixData && DAT_1436d2858) {
		minimum = ExtraHealth_HealthPrefixData->value;
		range = DAT_1436d2858->value - minimum;
		if (range == 0.0f)
			range = DAT_142c48d60;
	} else {
		minimum = DAT_142c48d60;
		range = DAT_142c48d60;
	}
	float result = (a_value - minimum) / range * (DAT_14372d188 - DAT_142c48d60) + DAT_142c48d60;
	void* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().keyword;
	if (keyword && a_actor && a_actor->keywords.HasKeyword(keyword, a_data))
		result *= DAT_142c49180;
	return result > 0.0f ? result : 0.0f;
}
}   // namespace f4m_140665150

// @f4 0x140665360
// GamePlayFormulas::GetAdjustedScrapCount   gameplayformulas.cpp:1753
namespace f4m_140665370 {
class Actor;
class PlayerCharacter;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    enum { kComponent = 8 };

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSComponent : public TESForm {
public:
    float GetModScrapItemScalar() const;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModScrapReward = 0x31 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

extern PlayerCharacter* pPlayer;

namespace GamePlayFormulas {
// src: PC_PDB_2019 0x140665370
unsigned int GetAdjustedScrapCount(const TESForm& rewardItem, unsigned int originalCount, bool buildable, bool miscItem) {
    float multiplier = buildable ? 0.5f : 1.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModScrapReward, reinterpret_cast<Actor*>(pPlayer), &multiplier);
    originalCount = static_cast<unsigned int>(originalCount * multiplier);
    if (!miscItem) {
        const TESForm* form = &rewardItem;
        if (form && form->cFormType == TESForm::kComponent) {
            const BGSComponent* component = static_cast<const BGSComponent*>(form);
            originalCount = static_cast<unsigned int>(floorf(originalCount * component->GetModScrapItemScalar()));
        }
    }
    return originalCount;
}
}  // namespace GamePlayFormulas
}   // namespace f4m_140665370
