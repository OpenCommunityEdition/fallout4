#include "f4_common.h"
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14065f000
// CombatFormulas::CalcWeaponDamage   combatformulas.cpp:1194
namespace f4m_14065f010 {
void CombatFormulas_CalcWeaponDamage(void* a, void* b, void* c, float d, float e);

// Reasoned: CombatFormulas_CalcWeaponDamage without the third argument.
void CombatFormulas_CalcWeaponDamage_2(void* a, void* b, float d, float e)
{
    CombatFormulas_CalcWeaponDamage(a, b, NULL, d, e);
}
}   // namespace f4m_14065f010

// @f4 0x14065f020
// CombatFormulas::CalcWeaponDamage   combatformulas.cpp:1206
namespace f4m_14065f030 {
class TESAmmo;
class ActorValueInfo {
public:
  char definition[0x170];
  int eAVType;
};
class ActorValue {
public:
  char attributes[0x150];
  ActorValueInfo *pMELEE_DAMAGE;
  char damageValues[0xf0];
  ActorValueInfo *pSTRENGTH;
  char specialValues[0x10];
  ActorValueInfo *pUNARMED_DAMAGE;
};
class ActorValueOwner;
struct ActorValueOps {
  void (*destroy)(ActorValueOwner *);
  float (*getValue)(const ActorValueOwner *, const ActorValueInfo &);
  void (*otherValueOperations[8])();
  bool (*isPlayer)(const ActorValueOwner *);
};
class ActorValueOwner {
public:
  ActorValueOps *ops;
  float get(const ActorValueInfo *value) const {
    return ops->getValue(this, *value);
  }
};
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
  const ActorValueOwner *valueOwner() const {
    if (formType == 45)
      return reinterpret_cast<const ActorValueOwner *>(
          reinterpret_cast<const char *>(this) + 0x130);
    return reinterpret_cast<const ActorValueOwner *>(
        reinterpret_cast<const char *>(this) + 0x58);
  }
};
class TESObjectWEAP {
public:
  struct InstanceData {
    char attackData[0x120];
    ActorValueInfo *pSkill;
    char weaponProperties[0xf];
    signed char eType;
  };
};
extern float GamePlayFormulas_CalculateItemHealthDamageBonus(float);
extern float CombatFormulas_GetDamageSkillMultiplier(const ActorValueOwner *, float);
extern float TESObjectWEAP_CalculateAttackDamage(const TESObjectWEAP::InstanceData &,
                           const TESAmmo *);
extern ActorValue &BSTSingletonImplicit_QInstance();
extern float ActorValueOwner_GetClampedActorValue(const ActorValueOwner *, const ActorValueInfo &);
extern float DAT_143728460, DAT_143728550, DAT_143728538;
class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *,
                                const TESObjectWEAP::InstanceData *,
                                const TESAmmo *, float, float);
};
// src: PC_PDB_2019 0x14065f030
float CombatFormulas::CalcWeaponDamage(
    const TESForm *apActorForm, const TESObjectWEAP::InstanceData *apWeapon,
    const TESAmmo *apAmmo, float afCondition, float afDamageMultiplier) {
  const ActorValueInfo *skill = apWeapon ? apWeapon->pSkill : 0;
  const ActorValueOwner *actor = apActorForm ? apActorForm->valueOwner() : 0;
  float bonus = 0, meleeMult = 1, conditionBonus = 0;
  if (apWeapon) {
    switch (apWeapon->eType) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      if (actor)
        meleeMult += actor->get(BSTSingletonImplicit_QInstance().pMELEE_DAMAGE);
      break;
    case -1:
    case 0:
      if (actor)
        bonus = actor->get(BSTSingletonImplicit_QInstance().pUNARMED_DAMAGE);
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      break;
    case 7:
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      break;
    case 9:
      if (actor && !apAmmo)
        meleeMult += actor->get(BSTSingletonImplicit_QInstance().pMELEE_DAMAGE);
      break;
    }
  } else if (actor && !apAmmo) {
    bonus = actor->get(BSTSingletonImplicit_QInstance().pUNARMED_DAMAGE);
  }
  float skillValue = actor && skill && skill->eAVType == 2
                         ? ActorValueOwner_GetClampedActorValue(actor, *skill)
                         : 100.0f;
  float skillMult = actor && skill && skill->eAVType == 2
                        ? CombatFormulas_GetDamageSkillMultiplier(actor, skillValue)
                        : 1.0f;
  float multiplier = skillMult * afDamageMultiplier * meleeMult;
  float damage = 0;
  if (apWeapon) {
    float baseMultiplier = DAT_143728460;
    damage = TESObjectWEAP_CalculateAttackDamage(*apWeapon, apAmmo) * baseMultiplier;
  }
  if (actor && actor->ops->isPlayer(actor) && apWeapon &&
      apWeapon->eType == 0) {
    float strengthMult = DAT_143728550;
    const ActorValueInfo *value = BSTSingletonImplicit_QInstance().pSTRENGTH;
    float strengthBase = DAT_143728538;
    damage *= actor->get(value) * strengthMult + strengthBase;
  }
  return (damage + conditionBonus + bonus) * multiplier;
}
}   // namespace f4m_14065f030

// @f4 0x14065f2e0
// CombatFormulas::CalcWeaponDamagePerSecond   combatformulas.cpp:1327
namespace f4m_14065f2f0 {
extern "C" float HitData_PredictBaseDamage(void* self, void* arg);
extern "C" float CombatFormulas_CalcWeaponAttacksPerSecond(void* self, void* arg);

extern "C" float CombatFormulas_CalcWeaponDamagePerSecond(void* self, void* arg, void* arg2)
{
    float scale = HitData_PredictBaseDamage(self, arg);
    float value = CombatFormulas_CalcWeaponAttacksPerSecond(self, arg2);
    return value * scale;
}
}   // namespace f4m_14065f2f0

// @f4 0x14065f330
// CombatFormulas::CalcWeaponAttacksPerSecond   combatformulas.cpp:1339
namespace f4m_14065f340 {
class ActorValueInfo;
class BGSImpactDataSet;
class BGSAimModel;
class BGSKeyword;
class BGSMaterialSwap;
class BGSSoundDescriptorForm;
class BGSZoomData;
class BGSEquipSlot;
class BGSProjectile;
class DestructibleObjectData;
class EnchantmentItem;
class TESAmmo;
class TESLevItem;
class SpellItem;
namespace BSResource { struct ID; }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class T, class U> struct BSTTuple;
enum STAGGER_MAGNITUDE : int;
enum SOUND_LEVEL : int;
enum WEAPONHITBEHAVIOR : int;

namespace BGSMod {
namespace Template {
class Item;
class Items : public BaseFormComponent {
    BSTArray<Item*, BSTArrayHeapAllocator> uiUnknown08; // meaning unknown
};
}
}

class BGSPreviewTransform : public BaseFormComponent {
    void* uiUnknown08; // meaning unknown
};

class BGSSoundTagComponent : public BaseFormComponent {};
class TESObject : public TESForm {};

// Layout from the PC_PDB_2019 class data for 0x14003cdc0.
class TESBoundObject : public TESObject {
    struct BOUND_DATA {
        int16_t uiUnknown00; // meaning unknown
        int16_t uiUnknown02; // meaning unknown
        int16_t uiUnknown04; // meaning unknown
        int16_t uiUnknown06; // meaning unknown
        int16_t uiUnknown08; // meaning unknown
        int16_t uiUnknown0A; // meaning unknown
    };
    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class BGSLocalizedString {
    BSFixedString uiUnknown00; // meaning unknown
};

class TESFullName : public BaseFormComponent {
    BGSLocalizedString uiUnknown08; // meaning unknown
};

class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* uiUnknown30; // meaning unknown
    float uiUnknown38; // meaning unknown
};

class TESTexture : public BaseFormComponent {
    BSFixedString uiUnknown08; // meaning unknown
};

class TESIcon : public TESTexture {};

class TESEnchantableForm : public BaseFormComponent {
    EnchantmentItem* uiUnknown08; // meaning unknown
    uint32_t uiUnknown10; // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent {
    DestructibleObjectData* pData;
};

class BGSEquipType : public BaseFormComponent {
    BGSEquipSlot* uiUnknown08; // meaning unknown
};

class BGSPreloadable : public BaseFormComponent {};

class BGSMessageIcon : public BaseFormComponent {
    TESIcon uiUnknown08; // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent {
    BGSSoundDescriptorForm* uiUnknown08; // meaning unknown
    BGSSoundDescriptorForm* uiUnknown10; // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent {
    BGSImpactDataSet* uiUnknown08; // meaning unknown
    void* uiUnknown10; // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class BGSLocalizedStringDL {
    unsigned int uiID;
};

class TESDescription : public BaseFormComponent {
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent {
    void* uiUnknown08; // meaning unknown
};

extern const float TESObjectWEAP_fDefaultFireSeconds;
extern const float TESObjectWEAP_fDefaultReloadSeconds;
extern SettingT<GameSettingCollection> fCombatRangedGunShotTime;
extern SettingT<GameSettingCollection> fCombatAttacksPerSecondMin;
extern SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile;
extern SettingT<GameSettingCollection> fDispRoFShotsPerFile;

class TESObjectWEAP;

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template<class T, template<class> class RefManager>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstanceT& arOther) : BGSObjectInstance(arOther) {}
};

// Bases and instance data from the PC_PDB_2019 class data for 0x14034ce10.
class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    struct RangedData {
        BGSProjectile* uiUnknown00; // meaning unknown
        float uiUnknown08; // meaning unknown
        float uiUnknown0C; // meaning unknown
        float uiUnknown10; // meaning unknown
        float uiUnknown14; // meaning unknown
        float uiUnknown18; // meaning unknown
        float uiUnknown1C; // meaning unknown
    };

    struct InstanceData : public TBO_InstanceData {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnEquipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        BGSImpactDataSet* pImpactDataSet;
        TESLevItem* pNPCAddAmmoList;
        TESAmmo* pAmmo;
        BGSEquipSlot* pEquipSlot;
        SpellItem* pEffect;
        BGSKeywordForm* pKeywords;
        BGSAimModel* pAimModel;
        BGSZoomData* pZoomData;
        RangedData* pRangedData;
        BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>* pEnchantments;
        BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>* pMaterialSwapA;
        BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>* pDamageTypesA;
        BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>* pActorValuesA;
        float fAttackSeconds;
        float fReloadSpeed;
        float fSpeed;
        float fReach;
        float fMinRange;
        float fMaxRange;
        float fAttackDelaySec;
        float fDamageToWeaponMult;
        float fOutOfRangeDamageMult;
        float fSecondaryDamage;
        float fCriticalChargeBonus;
        float fWeight;
        float fSoundLevelMult;
        float fAttackActionPointCost;
        float fFullPowerSeconds;
        float fMinPowerPerShot;
        float fColorRemappingIndex;
        float fCriticalDamageMult;
        STAGGER_MAGNITUDE eStaggerValue;
        unsigned int uiValue;
        unsigned int uiFlags;
        SOUND_LEVEL eSoundLevel;
        WEAPONHITBEHAVIOR eHitBehavior;
        ActorValueInfo* pSkill;
        ActorValueInfo* pResistance;
        unsigned short usAmmoCapacity;
        unsigned short usAttackDamage;
        unsigned short usRank;
        unsigned char cAccuracyBonus;
        char eType;
    };

    struct Data : public InstanceData {};
    Data WeaponData;

    float GetBoltChargeTime(const InstanceData* apData) const;
    float GetFireTime(const InstanceData* apData) const;
};

BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon_f(TESForm* apActorForm);

class CombatFormulas {
public:
    static float CalcWeaponAttacksPerSecond(
        TESForm* apActorForm, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// @f4-second-body 0x140359760
float TESObjectWEAP::GetBoltChargeTime(const InstanceData* apData) const
{
    float fBoltCharge;
    if (apData && apData->pRangedData)
        fBoltCharge = apData->pRangedData->uiUnknown1C;
    else if (WeaponData.pRangedData)
        fBoltCharge = WeaponData.pRangedData->uiUnknown1C;
    else
        fBoltCharge = 0.0f;
    return fBoltCharge / (apData ? apData->fSpeed : WeaponData.fSpeed);
}

// @f4-second-body 0x140663400
float TESObjectWEAP::GetFireTime(const InstanceData* apData) const
{
    float fFireSeconds = TESObjectWEAP_fDefaultFireSeconds;
    const RangedData* pRanged =
        apData && apData->pRangedData ? apData->pRangedData : WeaponData.pRangedData;
    if (pRanged)
        fFireSeconds = pRanged->uiUnknown08;
    return fFireSeconds / (apData ? apData->fSpeed : WeaponData.fSpeed);
}

// src: PC_PDB_2019 0x14065f340
float CombatFormulas::CalcWeaponAttacksPerSecond(
    TESForm* apActorForm, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const BGSObjectInstanceT<TESObjectWEAP> weapon(
        arWeapon.pObject ? arWeapon : GetUnarmedWeapon_f(apActorForm));
    const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(weapon.pObject);
    const TESObjectWEAP::InstanceData* pData =
        static_cast<const TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr);
    float fResult;
    const char eType = pWeapon->WeaponData.eType;
    const bool bUsesBurstTiming = eType == 7 || eType == 9;
    if (bUsesBurstTiming) {
        float fTime = (pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds)
            / (pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed);
        uint32_t uiBurst;
        if (pData ? static_cast<bool>((pData->uiFlags >> 3) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 3) & 1))
            uiBurst = 1;
        else
            uiBurst = pData ? pData->usAmmoCapacity : pWeapon->WeaponData.usAmmoCapacity;
        uint32_t uiShots = 1;
        if (uiBurst > 1)
            uiShots = uiBurst;
        if (pData ? static_cast<bool>((pData->uiFlags >> 15) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 15) & 1)) {
            fTime *= static_cast<float>(uiShots) / fDispRoFShotsPerFile.uValue.f;
        } else if (pData ? static_cast<bool>((pData->uiFlags >> 22) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 22) & 1)) {
            const float fAttack = pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds;
            fTime = (pWeapon->GetBoltChargeTime(pData) + fAttack) * static_cast<float>(uiBurst);
        } else {
            const float fAttackDelay = pData ? pData->fAttackDelaySec : pWeapon->WeaponData.fAttackDelaySec;
            const float fSpeed = pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed;
            const float fFireTime = pWeapon->GetFireTime(pData);
            const float fAttackTime = fAttackDelay / fSpeed;
            float fDelay = fAttackTime > fFireTime ? fAttackTime : fFireTime;
            fDelay += fCombatRangedGunShotTime.uValue.f;
            if (fDelay >= fTime)
                fDelay = fTime;
            if (uiBurst != 0)
                fTime += static_cast<float>(uiBurst - 1) * fDelay;
            else
                fTime = fDelay;
        }
        fResult = 0.0f;
        float fReload;
        if (uiBurst != 0) {
            float fReloadSeconds = TESObjectWEAP_fDefaultReloadSeconds;
            const TESObjectWEAP::RangedData* pRanged =
                pData && pData->pRangedData ? pData->pRangedData : pWeapon->WeaponData.pRangedData;
            if (pRanged)
                fReloadSeconds = pRanged->uiUnknown18;
            fReload = fReloadSeconds / (pData ? pData->fReloadSpeed : pWeapon->WeaponData.fReloadSpeed);
        } else {
            fReload = 0.0f;
        }
        fTime += fReload;
        if (fTime > 0.0f)
            fResult = static_cast<float>(uiShots) / fTime;
    } else {
        float fTime = (pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds)
            / (pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed);
        if (static_cast<uint32_t>(eType + 1) <= 7
            && (pData ? static_cast<bool>((pData->uiFlags >> 15) & 1)
                      : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 15) & 1)))
            fTime /= fDispMeleeRoFHitsPerFile.uValue.f;
        fResult = 0.0f;
        if (fTime > 0.0f)
            fResult = 1.0f / fTime;
    }
    return fResult > fCombatAttacksPerSecondMin.uValue.f ? fResult : fCombatAttacksPerSecondMin.uValue.f;
}
}   // namespace f4m_14065f340

// @f4 0x14065f6c0
// CombatFormulas::CalcWeaponAccuracy   combatformulas.cpp:1396
namespace f4m_14065f6d0 {
struct BGSAimModel {
  unsigned char form[0x20];
  float minCone, maxCone;
  float coneIncreasePerShot, coneDecreasePerSecond;
  unsigned coneDecreaseDelay;
  float sneakMultiplier, recoilSpring, recoilSights;
  float maxRecoil, minRecoil, hipMultiplier;
  unsigned shotsForRunaway;
  float recoilArc, recoilRotation, ironSightsMultiplier, stability;
};

struct WeaponData {
  unsigned char handling[0x88];
  BGSAimModel *aimModel;
  unsigned char properties[0xa6];
  unsigned char accuracyBonus;
  signed char type;
};
struct TESObjectWEAP {
  unsigned char form[0x198];
  WeaponData data;
};
struct WeaponInstance {
  TESObjectWEAP *weapon;
  WeaponData *instance;
  BGSAimModel *aimModel() const {
    return instance ? instance->aimModel : weapon->data.aimModel;
  }
  unsigned char bonus() const {
    return instance ? instance->accuracyBonus : weapon->data.accuracyBonus;
  }
};
struct Actor;
extern void BGSEntryPoint_HandleEntryPoint(unsigned, Actor *, const WeaponInstance *, float &);
extern float TESObjectWEAP_GetShotsPerSecond(TESObjectWEAP *, WeaponData *);
extern float TESObjectWEAP_GetIronSightFOV(TESObjectWEAP *, WeaponData *);
extern float DAT_1437293d8, DAT_1437293f0, DAT_143729408, DAT_143729420;
extern float DAT_143729438, DAT_143729450, DAT_143729468, DAT_143729480,
    DAT_143729498;
extern float DAT_143726c78;
inline float normalizedAccuracy(float value, float minimum, float maximum) {
  float fraction = (value - minimum) / (maximum - minimum);
  if (fraction > 0.0f) {
    if (fraction >= 1.0f)
      return 1.0f;
  } else {
    fraction = 0.0f;
  }
  return fraction;
}

// src: weapon accuracy game settings and the public aim model layout
float ComputeWeaponAccuracy(const WeaponInstance *weapon, Actor *actor) {
  float score = 0.0f;
  BGSAimModel *aim = weapon->aimModel();
  if (aim) {
    float modifier = 1.0f;
    if (actor)
      BGSEntryPoint_HandleEntryPoint(0x86, actor, weapon, modifier);
    float cone =
        (aim->minCone + aim->maxCone) * aim->ironSightsMultiplier * modifier;
    float coneScore =
        1.0f - normalizedAccuracy(cone, DAT_1437293d8, DAT_1437293f0);
    float recoilMultiplier = TESObjectWEAP_GetShotsPerSecond(weapon->weapon, weapon->instance);
    float shots = float(aim->shotsForRunaway);
    float recoil = (aim->maxRecoil + aim->minRecoil) * recoilMultiplier /
                   (shots > 0.0f ? shots : 1.0f);
    float recoilScore =
        1.0f - normalizedAccuracy(recoil, DAT_143729408, DAT_143729420);
    float viewScore =
        normalizedAccuracy(TESObjectWEAP_GetIronSightFOV(weapon->weapon, weapon->instance),
                           DAT_143729438, DAT_143729450);
    score = DAT_143729468 * coneScore + DAT_143729480 * recoilScore +
            DAT_143729498 * viewScore;
    score += weapon->bonus() * 0.01f;
  } else {
    int type = weapon->weapon->data.type;
    if (static_cast<unsigned>(type + 1) <= 7)
      score = DAT_143726c78;
  }
  return score;
}
}   // namespace f4m_14065f6d0

// @f4 0x14065f910
// CombatFormulas::CalcCombatWeaponDPS   combatformulas.cpp:1440
namespace f4m_14065f920 {
// Per-weapon noise data: multipliers at +0x2C, +0x34 and +0x3C.
struct N_F920Data {
    char unk00[0x2C];        // 00
    float moving;            // 2C
    char unk30[0x04];        // 30
    float sneaking;          // 34
    char unk38[0x04];        // 38
    float still;             // 3C
};

// The weapon as this code reads it: slot 104 (vtable offset 0x340) gives its noise data, +0x1B8 its mods.
class N_F920Weapon {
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
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual N_F920Data* GetNoiseData();  // 104

    char unk008[0x1B0];      // 008
    void* mods;              // 1B8
};

// The base object a type-0x41 item gives through slot 51 (its weapon at +0xE0).
struct N_F920Base {
    char unk000[0xE0];       // 000
    N_F920Weapon* weapon;    // 0E0
};

// The item: its type at +0x1A; slot 51 (vtable offset 0x198) gives its base.
class N_F920Item {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual N_F920Base* GetBase();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// The actor making the noise: flags at +0x2A8 (bit 6: silent, bit 13: loud) and its stance at +0x2CF.
struct N_F920Actor {
    char unk000[0x2A8];      // 000
    uint32_t flags;          // 2A8
    char unk2AC[0x23];       // 2AC
    int8_t stance;           // 2CF
};

// What the noise is computed for.
struct N_F920Context {
    N_F920Actor* actor;      // 00
};

extern float DAT_143728598;  // the silenced multiplier
extern float DAT_143728d90;  // the loud bonus

float HitData_PredictBaseDamage(N_F920Item* item);                           // the item's base noise
float CombatFormulas_CalcWeaponAttacksPerSecond(N_F920Item* item, N_F920Context* context);   // the context's noise factor
N_F920Data* Actor_GetCombatStyle(N_F920Item* item);                     // a type-0x41 item's noise data
bool TESRace_QCanUseMeleeWeapons(void* mods);                                  // whether the mods silence the weapon

inline bool N_F920Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (the noise an item makes; the real name is not known yet).
// 0 for a silent actor; otherwise the item's noise times the context factor, silenced by the weapon's mods unless the
// actor has a stance, scaled by the noise data for the stance and raised for a loud actor.
float CombatFormulas_CalcCombatWeaponDPS(N_F920Item* item, void* unused1, N_F920Context* context, void* unused2, N_F920Data* data)
{
    if (context->actor && N_F920Bit(context->actor->flags, 6)) {
        return 0.0f;
    }
    const float base = HitData_PredictBaseDamage(item);
    float noise = CombatFormulas_CalcWeaponAttacksPerSecond(item, context) * base;
    N_F920Weapon* weapon;
    if (item->formType == 0x2D) {
        weapon = reinterpret_cast<N_F920Weapon*>(item);
    } else if (item->formType == 0x41) {
        weapon = item->GetBase()->weapon;
    } else {
        weapon = NULL;
    }
    if (!data) {
        if (item->formType == 0x41) {
            data = Actor_GetCombatStyle(item);
        } else if (weapon) {
            data = weapon->GetNoiseData();
        } else {
            goto done;
        }
    }
    if (weapon && !(context->actor && context->actor->stance) && weapon->mods && TESRace_QCanUseMeleeWeapons(weapon->mods)) {
        noise *= DAT_143728598;
    }
    if (data) {
        const int32_t stance = context->actor ? context->actor->stance : 0;
        if (stance) {
            if (static_cast<uint32_t>(stance - 7) <= 3) {
                noise *= data->sneaking;
            } else {
                noise *= data->moving;
            }
        } else {
            noise *= data->still;
        }
    }
done:
    if (context->actor && N_F920Bit(context->actor->flags, 13)) {
        noise += DAT_143728d90;
    }
    return noise;
}
}   // namespace f4m_14065f920

// @f4 0x14065fee0
// CombatFormulas::CalcArmorSkillFactor   combatformulas.cpp:1745
namespace f4m_14065fef0 {
struct Object_14065fef0;

struct Object_14065fef0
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

extern float DAT_1437299c0;
extern float DAT_1437299d8;
extern float DAT_1437299f0;
extern float DAT_143729a08;

float CombatFormulas_CalcArmorSkillFactor(Object_14065fef0* apArg1, float apArg2)
{
    if (apArg1 != 0)
    {
        if (apArg1->unk50() != 0)
        {
            return ((DAT_1437299f0 - DAT_143729a08) * (apArg2 * 0.01f)) + DAT_143729a08;
        }
    }
    return ((DAT_1437299c0 - DAT_1437299d8) * (apArg2 * 0.01f)) + DAT_1437299d8;
}
}   // namespace f4m_14065fef0

// @f4 0x14065ff60
// CombatFormulas::CalcBlock   combatformulas.cpp:1773
namespace f4m_14065ff70 {
extern float DAT_1437299c0;
extern float DAT_1437299d8;
extern float DAT_142c4b198;
extern float DAT_143729a50;
extern float DAT_143729a68;
extern float DAT_143729a98;
extern float DAT_143729a80;
extern float DAT_143729ab0;

float CombatFormulas_CalcBlock(float scale, float factor, float bonus, bool firstFlag, bool secondFlag, bool finalFlag)
{
    float value = (DAT_1437299c0 - DAT_1437299d8) * factor * DAT_142c4b198 + DAT_1437299d8;

    if (!secondFlag && !firstFlag) {
        value = (value + bonus) * scale * DAT_143729a50 + DAT_143729a68;
    }
    else {
        value = value * scale * DAT_143729a98 + DAT_143729a80;
    }

    if (finalFlag)
        value = value * DAT_143729ab0;

    return value;
}
}   // namespace f4m_14065ff70

// @f4 0x14065ffe0
// CombatFormulas::CalcWeaponReach   combatformulas.cpp:1801
namespace f4m_14065fff0 {
extern "C" float DAT_1437286b8;

float CombatFormulas_CalcWeaponReach(float scalar)
{
    float factor = DAT_1437286b8;
    return scalar * factor;
}
}   // namespace f4m_14065fff0

// @f4 0x140660000
// CombatFormulas::CalcAttackStagger   combatformulas.cpp:1811
namespace f4m_140660010 {
struct InstanceData_140660010
{
    virtual void unk00(uint32_t flags) = 0;     
    long refCount;                              
    uint8_t unk0c[0xfc];                        
    int32_t unk108;                             
};

struct Object_140660010
{
    uint8_t unk00[0x1a];                        
    uint8_t formType;                           
    uint8_t unk1b[0x285];                       
    int32_t unk2a0;                             
};

struct Object3_140660010;

void BGSObjectInstance_ctor(Object3_140660010* dest, const Object3_140660010* src);
void BGSObjectInstance_ctor_2(Object3_140660010* dest, Object_140660010* form, InstanceData_140660010* data);

struct Object3_140660010
{
    Object3_140660010(const Object3_140660010& other) { BGSObjectInstance_ctor(this, &other); }
    Object3_140660010(Object_140660010* form, InstanceData_140660010* data) { BGSObjectInstance_ctor_2(this, form, data); }
    ~Object3_140660010()
    {
        InstanceData_140660010* value = data;
        if (value)
        {
            long remaining = _InterlockedDecrement((long*)&value->refCount);
            if (remaining == 0)
                value->unk00(1);
        }
    }

    Object_140660010* form;                    
    InstanceData_140660010* data;               
};

struct AttackData_140660010
{
    virtual void unk00() = 0;                   
    virtual void unk08() = 0;                 
    long refCount;                              
    uint8_t unk0c[0x28];                        
    int32_t unk34;                              
};

struct Object2_140660010
{
    AttackData_140660010* ptr;                  
};

struct AttackDataRef_140660010
{
    AttackDataRef_140660010(const Object2_140660010& other)
    {
        AttackData_140660010* value = other.ptr;
        if (value)
            _InterlockedIncrement((long*)&value->refCount);
        ptr = value;
    }
    AttackDataRef_140660010() : ptr(0) {}
    AttackDataRef_140660010(const AttackDataRef_140660010& other)
    {
        AttackData_140660010* value = other.ptr;
        if (value)
            _InterlockedIncrement((long*)&value->refCount);
        ptr = value;
    }
    ~AttackDataRef_140660010()
    {
        AttackData_140660010* value = ptr;
        if (value)
        {
            long remaining = _InterlockedDecrement((long*)&value->refCount);
            if (remaining == 0)
                value->unk08();
        }
    }

    AttackData_140660010* ptr;                  
};

struct Object4_140660010
{
    uint64_t unk00;                             
};

struct Base_140660010
{
    uint8_t unk00[0x58];                        
};

struct Object5_140660010 : Base_140660010, Object4_140660010
{
};

const Object2_140660010& Actor_GetCurrentAttackData(const Object5_140660010* actor);
int32_t CombatFormulas_CalcStagger(Object4_140660010* victim, Object4_140660010* attacker, int32_t damage);

int32_t CombatFormulas_CalcAttackStagger(Object4_140660010* victim, Object4_140660010* attacker,
                      const Object3_140660010& weapon)
{
    Object_140660010* form = weapon.form;
    int32_t attackDamage = 0;

    Object3_140660010 instance =
        (form != 0 && form->formType == 0x2b)
        ? Object3_140660010(weapon)
        : Object3_140660010(0, 0);

    int32_t weaponDamage = instance.form
        ? (instance.data ? instance.data->unk108 : instance.form->unk2a0)
        : 0;

    AttackDataRef_140660010 attack =
        (static_cast<Object5_140660010*>(victim) != 0)
        ? AttackDataRef_140660010(Actor_GetCurrentAttackData(static_cast<Object5_140660010*>(victim)))
        : AttackDataRef_140660010();

    if (attack.ptr)
        attackDamage = attack.ptr->unk34;

    return CombatFormulas_CalcStagger(victim, attacker, weaponDamage + attackDamage);
}
}   // namespace f4m_140660010

// @f4 0x1406612f0
// CombatFormulas::CalculateActorAccuracyMult   combatformulas.cpp:2414
namespace f4m_140661300 {
struct ValueHolder {
    char pad[0x78];
    float value;
};

struct FlagData {
    char pad[0x21];
    uint8_t flag;
};

struct SubObject {
    char pad[0x48];
    FlagData* flag;
};

struct Owner {
    char pad[0x328];
    SubObject* sub;
};

extern float DAT_1437272a8;
extern float DAT_1437272c0;
extern float DAT_1437272d8;
extern float DAT_1437272f0;

extern ValueHolder* Actor_GetCombatStyle();
extern float CombatAIFormulas_CalcGroupOffensiveMult(Owner* owner);
extern float CombatAIFormulas_Interpolate(float a, float b, float c);
extern bool Actor_IsBlindFiring(Owner* owner);

float CombatFormulas_CalculateActorAccuracyMult(Owner* owner) {
    float result = Actor_GetCombatStyle()->value;
    result *= CombatAIFormulas_Interpolate(CombatAIFormulas_CalcGroupOffensiveMult(owner), DAT_1437272a8, DAT_1437272c0);
    if (Actor_IsBlindFiring(owner))
        result *= DAT_1437272d8;
    SubObject* sub = owner->sub;
    if (sub && sub->flag->flag != 0)
        result *= DAT_1437272f0;
    return result;
}
}   // namespace f4m_140661300

// @f4 0x140661370
// CombatFormulas::CalculateActorAimStability   combatformulas.cpp:2438
namespace f4m_140661380 {
extern SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty;

class ActorValueInfo;
class BGSBodyPartData;

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// The table of the game's actor value forms; this function reads the one at +0x20.
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown00;
    ActorValueInfo* pUnknown08;
    ActorValueInfo* pUnknown10;
    ActorValueInfo* pUnknown18;
    ActorValueInfo* pUnknown20;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// Everything of Actor before its ActorValueOwner base (+0x58).
class ActorBase58 {
public:
    virtual ~ActorBase58();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class Actor : public ActorBase58, public ActorValueOwner {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

// <lambda_057807cb1de61585380160c06cc4c0cd>: counts the actor's crippled arm parts. Its third capture is not read by
// the ForEachPart instance this function calls.
struct CrippledArmCounter {
    uint32_t& ruiCrippledArms;
    const Actor& rActor;
    uint16_t& rusUnused;
};

class BGSBodyPartData {
public:
    // BGSBodyPartData::ForEachPart<<lambda_057807cb1de61585380160c06cc4c0cd> >
    void BGSBodyPartData_ForEachPart(const CrippledArmCounter& arFunctor);
};

class CombatFormulas {
public:
    static float CalculateActorAimStability(const Actor& arActor);
};

// src: PC_PDB_2019 0x140661380
float CombatFormulas::CalculateActorAimStability(const Actor& arActor) {
    const ActorValueInfo& rStabilityInfo = *ActorValue::QInstance().pUnknown20;
    float fBaseStability = arActor.GetBaseActorValue(rStabilityInfo);
    uint32_t uiCrippledArms = 0;
    uint16_t usUnused;
    BGSBodyPartData* pBodyPartData = arActor.GetBodyPartData();
    if (pBodyPartData) {
        CrippledArmCounter counter = { uiCrippledArms, arActor, usUnused };
        pBodyPartData->BGSBodyPartData_ForEachPart(counter);
    }
    float fStability = static_cast<float>(uiCrippledArms) * fAimStabilityCrippledArmPenalty.uValue.f + fBaseStability;
    if (fStability > 1.0f) {
        return 1.0f;
    }
    if (fStability >= 0.0f) {
        return fStability;
    }
    return 0.0f;
}
}   // namespace f4m_140661380

// @f4 0x140661420
// CombatFormulas::CalculateAimModelWobble   combatformulas.cpp:2449
namespace f4m_140661430 {
class ActorValueInfo;
class AIProcess;

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown000;
    ActorValueInfo* pUnknown008;
    ActorValueInfo* pUnknown010;
    ActorValueInfo* pUnknown018;
    ActorValueInfo* pUnknown020;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    unsigned int uiRefCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pUnknown08;
    void* pUnknown10;
};

class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    unsigned int GetFlags2Bits11() const { return (uiFlags2 >> 11) & 7; }

    unsigned int uiFlags1;
    unsigned int uiFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    AIProcess* pCurrentProcess;    // +0x300
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    void* pUnknown408;
    void* pUnknown410;
    void* pUnknown418;
    void* pUnknown420;
    void* pUnknown428;
    void* pUnknown430;
    void* pUnknown438;
    void* pUnknown440;
    void* pUnknown448;
    void* pUnknown450;
    void* pUnknown458;
    void* pUnknown460;
    void* pUnknown468;
    void* pUnknown470;
    void* pUnknown478;
    void* pUnknown480;
    void* pUnknown488;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class PlayerCharacter : public Actor {
public:
    UnknownBlock100 Unknown490[9];
    void* pUnknownD90;
    void* pUnknownD98;
    void* pUnknownDA0;
    void* pUnknownDA8;
    void* pUnknownDB0;
    void* pUnknownDB8;
    void* pUnknownDC0;
    void* pUnknownDC8;
    void* pUnknownDD0;
    void* pUnknownDD8;
    void* pUnknownDE0;
    void* pUnknownDE8;
    void* pUnknownDF0;
    void* pUnknownDF8;
    unsigned char ucUnknownE00;
    unsigned char ucFlagsE01;
};

// Actor pointer in uninitialized data (set at runtime).
extern Actor* TESObjectREFR_pPlayerRefr;

// PlayerCharacter pointer in uninitialized data (set at runtime).
extern PlayerCharacter* pPlayer;

// Multiplier applied to the stability factor in the case below (initialized data; 1.0 in the file).
extern float DAT_143729d68;

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// Capture chain of the per-item callback. AIProcess_ForEachEquippedItem (AIProcess::ForEachEquippedItem<lambda>) visits the
// equipped items whose form type matches (0x2b here) and, through this chain, lowers *pStability to a per-item
// float (item entry +0x20, then +0x20, then +0x3c) when that is smaller.
struct WeaponStabilityCallback {
    float* pStability;
};

struct EquippedWeaponCallback {
    WeaponStabilityCallback* pCallback;
};

struct EquippedItemCallback {
    EquippedWeaponCallback* pCallback;
};

void AIProcess_ForEachEquippedItem(AIProcess* apProcess, unsigned char aeFormType, EquippedItemCallback& arCallback);

class CombatFormulas {
public:
    static float CalculateAimModelWobble(Actor& arActor);
};

// src: PC_PDB_2019 0x140661430
float CombatFormulas::CalculateAimModelWobble(Actor& arActor)
{
    ActorValue& rActorValue = ActorValue::QInstance();
    float factorStability = arActor.GetActorValue(*rActorValue.pUnknown020);
    if (&arActor == TESObjectREFR_pPlayerRefr && arActor.GetFlags2Bits11() - 1 <= 3 && (pPlayer->ucFlagsE01 & 4)) {
        factorStability *= DAT_143729d68;
    }

    float fweaponStability = 1.0f;
    if (arActor.pCurrentProcess) {
        WeaponStabilityCallback kStability = {&fweaponStability};
        EquippedWeaponCallback kWeapon = {&kStability};
        EquippedItemCallback kItem = {&kWeapon};
        AIProcess_ForEachEquippedItem(arActor.pCurrentProcess, 0x2b, kItem);
    }
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x66), &arActor, &factorStability);

    float fWobble = 1.0f - fweaponStability * factorStability;
    if (fWobble > 1.0f) {
        return 1.0f;
    }
    return fWobble >= 0.0f ? fWobble : 0.0f;
}
}   // namespace f4m_140661430

// @f4 0x140661520
// CombatFormulas::CalculateAimCrippleWobble   combatformulas.cpp:2468
namespace f4m_140661530 {
// addr: 0x140661530
// src: reasoned; PC_PDB_2019 0x140661530 (CombatFormulas::CalculateAimCrippleWobble, param arActor, local weapon)

struct BGSBodyPartData_140661530;

// weapon flag word
struct WeaponFlags_140661530 {
    uint32_t uiLow : 21;
    uint32_t bFlag21 : 1;
};

// BSIntrusiveRefCounted with a virtual deleting destructor
struct BSIntrusiveRefCounted_140661530 {
    virtual void DeleteThis(unsigned int aFlags);
    long m_uiRefCount;
};

// TESObjectWEAP::InstanceData
struct WeaponInstanceData_140661530 : BSIntrusiveRefCounted_140661530 {
    char pad10[0x100];
    WeaponFlags_140661530 flags;
};

// TESObjectWEAP
struct TESObjectWEAP_140661530 {
    char pad00[0x2a8];
    WeaponFlags_140661530 flags;
};

// BGSObjectInstanceT<TESObjectWEAP>
struct BGSObjectInstanceT_140661530 {
    TESObjectWEAP_140661530* pObject;
    WeaponInstanceData_140661530* spInstanceData;

    ~BGSObjectInstanceT_140661530() throw() {
        WeaponInstanceData_140661530* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->m_uiRefCount) == 0) {
                data->DeleteThis(1);
            }
        }
    }
};

// BGSEquipIndex
struct BGSEquipIndex_140661530 {
    uint32_t uiIndex;
};

// Actor
struct Actor_140661530 {
    char pad00[0x134];
    uint32_t uiStateFlags;

    // GetBodyPartData
    BGSBodyPartData_140661530* Actor_GetBodyPartData() const;
    // GetCurrentWeapon
    BGSObjectInstanceT_140661530 Actor_GetCurrentWeapon(BGSEquipIndex_140661530 aIndex) const;
};

struct EmptyFunctor_140661530 {
};

// captured lambda state
struct Closure_140661530 {
    uint32_t* pCount;
    Actor_140661530* pActor;
    EmptyFunctor_140661530* pFunctor;
};

void BGSBodyPartData_ForEachPart(BGSBodyPartData_140661530* apData, Closure_140661530& arClosure);

extern float DAT_143729db0;
extern float DAT_143729d98;
extern float DAT_143729df8;
extern float DAT_143729de0;
extern float DAT_143729dc8;
extern BGSEquipIndex_140661530 BGSEquipIndex_DEFAULT;

float CombatFormulas_CalculateAimCrippleWobble(Actor_140661530& arActor) {
    uint32_t count = 0;
    BGSBodyPartData_140661530* data = arActor.Actor_GetBodyPartData();
    if (data) {
        EmptyFunctor_140661530 functor;
        Closure_140661530 closure;
        closure.pCount = &count;
        closure.pActor = &arActor;
        closure.pFunctor = &functor;
        BGSBodyPartData_ForEachPart(data, closure);
    }
    float wobble;
    if (count > 1) {
        wobble = DAT_143729db0;
    } else if (count != 0) {
        wobble = DAT_143729d98;
    } else {
        wobble = 0.0f;
    }
    BGSObjectInstanceT_140661530 weapon = arActor.Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    uint32_t state = (arActor.uiStateFlags >> 14) & 0xf;
    if (((state - 6) & 0xfffffffd) == 0) {
        bool flagSet = false;
        if (weapon.pObject) {
            if (weapon.spInstanceData) {
                flagSet = weapon.spInstanceData->flags.bFlag21;
            } else {
                flagSet = weapon.pObject->flags.bFlag21;
            }
        }
        if (flagSet) {
            wobble *= DAT_143729df8;
        } else {
            wobble *= DAT_143729de0;
        }
    } else {
        wobble *= DAT_143729dc8;
    }
    return wobble;
}
}   // namespace f4m_140661530

// @f4 0x140661630
// CombatFormulas::GetNumCrippledForCondition   combatformulas.cpp:2523
namespace f4m_140661640 {
struct Slot_140661640 {
    char pad[0x100];
    void* link;
};

struct Mgr_140661640 {
    char pad[0x58];
    Slot_140661640* slots[26];
};

Mgr_140661640* Actor_GetBodyPartData();
bool Actor_IsCrippled(void* self, void* link);

int CombatFormulas_GetNumCrippledForCondition(void* self, void* match) {
    int count = 0;
    Mgr_140661640* mgr = Actor_GetBodyPartData();
    if (mgr) {
        for (int i = 0; i < 26; ++i) {
            Slot_140661640* s = mgr->slots[i];
            if (s && s->link && s->link == match) {
                if (Actor_IsCrippled(self, s->link))
                    ++count;
            }
        }
    }
    return count;
}
}   // namespace f4m_140661640

// @f4 0x1406616c0
// CombatFormulas::IsConditionCrippled   combatformulas.cpp:2543
namespace f4m_1406616d0 {
// src: PC_PDB_2019 0x1406616d0

class ActorValueInfo;

class BGSBodyPart {
public:
    uint8_t unk000[0x100];
    const ActorValueInfo* pActorValue;
};

class BGSBodyPartData {
public:
    uint8_t unk00[0x58];
    BGSBodyPart* PartDataA[26];
};

class ActorValueOwner {
public:
    virtual void V00();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class Actor {
public:
    virtual void V00();
    BGSBodyPartData* GetBodyPartData() const;

    uint8_t unk08[0x58 - 0x08];
    ActorValueOwner ValueOwner;
};

class CombatFormulas {
public:
    static bool IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue);
};

// True when a body part tracked by this condition value has the value at or below zero.
bool CombatFormulas::IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue)
{
    bool bCrippled = false;
    BGSBodyPartData* pData = arActor.GetBodyPartData();
    if (pData) {
        bool bContinue = true;
        for (uint32_t i = 0; i < 26 && bContinue; ++i) {
            BGSBodyPart* pPart = pData->PartDataA[i];
            if (pPart) {
                const ActorValueInfo* pValue = pPart->pActorValue;
                if (pValue && pValue == &arActorValue) {
                    if (!(arActor.ValueOwner.GetActorValue(*pValue) > 0.0f))
                        bCrippled = true;
                }
                bContinue = !bCrippled;
            }
        }
    }
    return bCrippled;
}
}   // namespace f4m_1406616d0

// @f4 0x140661780
// CombatFormulas::GetNumCrippledAttackConditions   combatformulas.cpp:2533
namespace f4m_140661790 {
struct Functor_140661790
{
    int* result;
    void* self;
    bool* found;
};

void* Actor_GetBodyPartData();
void BGSBodyPartData_ForEachPart(void* obj, Functor_140661790* f);

int CombatFormulas_GetNumCrippledAttackConditions(void* self)
{
    bool found;
    int result = 0;
    void* obj = Actor_GetBodyPartData();
    if (obj) {
        Functor_140661790 f = { &result, self, &found };
        BGSBodyPartData_ForEachPart(obj, &f);
    }
    return result;
}
}   // namespace f4m_140661790

// @f4 0x1406617e0
// CombatFormulas::CalcWeaponPower   combatformulas.cpp:2571
namespace f4m_1406617f0 {
struct TBO_InstanceData {
    virtual ~TBO_InstanceData();

    int32_t refCount;
    uint8_t pad0C[0xEC];
    float chargeTime;
    uint8_t padFC[0x14];
    uint32_t flags;
};

struct TESObjectWEAP {
    uint8_t pad00[0x290];
    float chargeTime;
    uint8_t pad294[0x14];
    uint32_t flags;
    uint8_t pad2AC[0x23];
    uint8_t weaponType;
};

struct BGSObjectInstance {
    TESObjectWEAP* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* ptr = instanceData;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            delete ptr;
        }
    }

    float GetChargeTime() const {
        return instanceData ? instanceData->chargeTime : object->chargeTime;
    }

    bool HasChargingAttack() const {
        return (instanceData ? static_cast<uint8_t>((instanceData->flags >> 11) & 1)
                             : static_cast<uint8_t>((object->flags >> 11) & 1)) != 0;
    }
};

struct WeaponChargeState {
    uint8_t pad00[0x94];
    float chargeElapsedMs;
};

struct EquippedWeaponData {
    uint8_t pad00[0x20];
    WeaponChargeState* chargeState;
};

struct EquippedItem {
    uint8_t pad00[0x18];
    uint32_t equipIndex;
    uint8_t pad1C[0x04];
    EquippedWeaponData* data;
};

struct Actor;

struct CombatModeState {
    uint8_t pad00[0x40];
    int32_t mode;
};

extern CombatModeState* DAT_1458e2a30;
extern Actor* TESObjectREFR_pPlayerRefr;
extern uint32_t BGSEquipIndex_DEFAULT;
extern void* pPlayer;
extern void* DAT_1459da218;

extern BGSObjectInstance BGSObjectInstance_ctor(const EquippedItem* equippedItem);
extern int32_t Actor_GetCurrentAmmoCount(void* manager, uint32_t actionId);
extern float PlayerControls_GetRightAttackLastHeldSeconds(void* controls);
extern float PlayerControls_GetRightAttackHeldSeconds(void* controls);
extern float CombatFormulas_CalcWeaponAnimationSpeed(void* manager, const BGSObjectInstance* instance, uint32_t equipIndex);
extern float CombatFormulas_CalcArrowPower(float heldTime, float maxTime);

// Computes the normalized weapon charge progress in [0.0, 1.0].  // src: reasoned name
float GetEquippedWeaponChargeProgress(const EquippedItem* equippedItem, const Actor* actor,
                                      bool useAltTimer) {
    float chargeProgress = 1.0f;
    BGSObjectInstance instance = BGSObjectInstance_ctor(equippedItem);

    if (instance.object &&
        (instance.object->weaponType == 7 || instance.GetChargeTime() > 0.0f) &&
        DAT_1458e2a30->mode != 1) {
        float chargeTime = instance.GetChargeTime();
        if (actor == TESObjectREFR_pPlayerRefr && instance.HasChargingAttack()) {
            chargeProgress = 0.0f;
            if (Actor_GetCurrentAmmoCount(pPlayer, BGSEquipIndex_DEFAULT)) {
                float heldTime = useAltTimer ? PlayerControls_GetRightAttackLastHeldSeconds(DAT_1459da218)
                                             : PlayerControls_GetRightAttackHeldSeconds(DAT_1459da218);
                if (instance.object->weaponType == 7) {
                    float maxTime =
                        CombatFormulas_CalcWeaponAnimationSpeed(pPlayer, &instance, equippedItem->equipIndex);
                    chargeProgress = CombatFormulas_CalcArrowPower(heldTime, maxTime);
                } else if (chargeTime > 0.0f) {
                    chargeProgress = heldTime / chargeTime;
                }
            }
        } else {
            WeaponChargeState* chargeState = equippedItem->data->chargeState;
            if (chargeState && chargeTime > 0.0f) {
                chargeProgress = chargeState->chargeElapsedMs / (chargeTime * 1000.0f);
            }
        }
    }

    return (chargeProgress > 1.0f) ? 1.0f : (chargeProgress >= 0.0f ? chargeProgress : 0.0f);
}
}   // namespace f4m_1406617f0

// @f4 0x1406619f0
// CombatFormulas::CalcWeaponRanges   combatformulas.cpp:2604
namespace f4m_140661a00 {
extern "C" void BGSEntryPoint_HandleEntryPoint(int a, void* b, void* c, float* d);
extern "C" float DAT_142c48d60;

struct Cls_140661a00 {
    void* unk00;
    uint8_t* unk08;
};

extern "C" void CombatFormulas_CalcWeaponRanges(void* a, Cls_140661a00* b, float* outX, float* outY)
{
    *outY = 0.0f;
    *outX = 0.0f;
    if (b->unk00 == nullptr) {
        return;
    }
    float scale = DAT_142c48d60;
    if (a != nullptr) {
        BGSEntryPoint_HandleEntryPoint(0x8d, a, b, &scale);
    }
    uint8_t* p = b->unk08;
    float v0;
    if (p != nullptr) {
        v0 = *reinterpret_cast<float*>(p + 0xd0);
    } else {
        v0 = *reinterpret_cast<float*>(static_cast<uint8_t*>(b->unk00) + 0x268);
    }
    *outX = v0 * scale;
    float v1;
    if (p != nullptr) {
        v1 = *reinterpret_cast<float*>(p + 0xd4);
    } else {
        v1 = *reinterpret_cast<float*>(static_cast<uint8_t*>(b->unk00) + 0x26c);
    }
    *outY = v1 * scale;
}
}   // namespace f4m_140661a00

// @f4 0x140661bd0
// CombatFormulas::CalcScopeSteadyActionPointDrain   combatformulas.cpp:2655
namespace f4m_140661be0 {
struct ObjectReference;
extern const float DAT_142c48d60;
extern float DAT_143728610;

bool BGSEntryPoint_HandleEntryPoint(int32_t condition, ObjectReference* subject, float* result, ...);

float CombatFormulas_CalcScopeSteadyActionPointDrain(ObjectReference* subject, float magnitude)
{
    float multiplier = DAT_142c48d60;
    BGSEntryPoint_HandleEntryPoint(0x8e, subject, &multiplier);
    return -(DAT_143728610 * multiplier * magnitude);
}
}   // namespace f4m_140661be0

// @f4 0x140661c30
// CombatFormulas::GetWeaponDisplayDamage   combatformulas.cpp:2670
namespace f4m_140661c40 {
class TESForm;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct TESFormVtbl {
  void *slots[0x57];
  TBO_InstanceData *(*GetBaseInstanceData)(const TESForm *);
};
class TESForm {
public:
  TESFormVtbl *vtbl;
  TBO_InstanceData *GetBaseInstanceData() const {
    return vtbl->GetBaseInstanceData(this);
  }
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  float GetValue(const ActorValueInfo &info) const { return GetActorValue(info); }
};
class TESObjectREFR : public TESForm {
public:
  char refrData[0x58 - 8];
  ActorValueOwner actorValues;
  float GetActorValue(const ActorValueInfo &info) const {
    return actorValues.GetActorValue(info);
  }
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer;
inline PlayerCharacter *GetPlayer() { return pPlayer; }

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char values[0x48];
  ActorValueInfo *pDamageValue;
};

class TESAmmo;
class BGSExplosion {
public:
  char formData[0x120];
  float fDamage;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned int uiFlags;
  char projectileData[0xe8 - 0xc4];
  BGSExplosion *pExplosionType;
  bool IsExplosion() const { return (uiFlags >> 1) & 1; }
  BGSExplosion *GetExplosion() const {
    if (IsExplosion() && pExplosionType)
      return pExplosionType;
    return 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : public TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *apAmmo,
                               const InstanceData *apData) const throw();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && _InterlockedDecrement(&data->refCount) == 0)
      delete data;
  }
  TBO_InstanceData *GetInstanceData() const {
    if (pInstanceData)
      return pInstanceData;
    return pObject ? pObject->GetBaseInstanceData() : 0;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class BGSEntryPoint {
public:
  enum ENTRY_POINT { MOD_WEAPON_DAMAGE = 0x23, MOD_EXPLOSION_DAMAGE = 0x63 };
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner,
                               ...) throw();
};

extern const float DAT_142c48d60;

class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *apActorForm,
                                const TESObjectWEAP::InstanceData *apWeapon,
                                const TESAmmo *apAmmo, float afCondition,
                                float afDamageMultiplier) throw();
  static float
  GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                         const TESAmmo *apAmmo, float aCondition);
};

static inline float ModExplosionDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDamage) {
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_EXPLOSION_DAMAGE, pPlayer, &arWeapon, &afDamage);
  return afDamage;
}
// src: PC_PDB_2019 0x140661c40
float CombatFormulas::GetWeaponDisplayDamage(
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo,
    float aCondition) {
  float fretVal = 0.0f;
  float explosionDmg = 0.0f;
  fretVal = CalcWeaponDamage(
      pPlayer,
      static_cast<const TESObjectWEAP::InstanceData *>(
          arWeapon.GetInstanceData()),
      apAmmo, aCondition, DAT_142c48d60);
  if (arWeapon.pObject) {
    BGSObjectInstance playerInstance(pPlayer, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_WEAPON_DAMAGE,
                                    pPlayer, &arWeapon, 0, &fretVal);
  }
  fretVal *= GetPlayer()->actorValues.GetValue(*ActorValue::QInstance().pDamageValue);
  BGSProjectile *projectile = arWeapon.pObject ? static_cast<TESObjectWEAP *>(arWeapon.pObject)->GetProjectile(apAmmo, static_cast<const TESObjectWEAP::InstanceData *>(arWeapon.pInstanceData)) : 0;
  BGSExplosion *explosion = projectile ? projectile->GetExplosion() : 0;
  if (explosion)
    explosionDmg = explosion->fDamage;
  fretVal += ModExplosionDamage(arWeapon, explosionDmg);
  return fretVal;
}
}   // namespace f4m_140661c40

// @f4 0x140661dc0
// CombatFormulas::GetWeaponDisplayRange   combatformulas.cpp:2710
namespace f4m_140661dd0 {
class Actor;
class TESForm;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};

class TESObjectWEAP {
public:
    class InstanceData {
    public:
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        void* pUnknown28;
        void* pUnknown30;
        void* pUnknown38;
        void* pUnknown40;
        void* pUnknown48;
        void* pUnknown50;
        void* pUnknown58;
        void* pUnknown60;
        void* pUnknown68;
        void* pUnknown70;
        void* pUnknown78;
        void* pUnknown80;
        void* pUnknown88;
        void* pUnknown90;
        void* pUnknown98;
        void* pUnknownA0;
        void* pUnknownA8;
        void* pUnknownB0;
        void* pUnknownB8;
        void* pUnknownC0;
        void* pUnknownC8;
        float fMinRange;
        float fMaxRange;
    };

    static float GetMinRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMinRange : arWeapon.GetObject()->weaponData.fMinRange;
    }
    static float GetMaxRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMaxRange : arWeapon.GetObject()->weaponData.fMaxRange;
    }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    InstanceData weaponData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class CombatFormulas {
public:
    static float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// Actor pointer in uninitialized data (set at runtime), passed as HandleEntryPoint's Actor argument.
extern Actor* pPlayer;
extern SettingT<GameSettingCollection> fDispRangeMinRangeMult;
extern SettingT<GameSettingCollection> fDispRangeMaxRangeMult;

// src: PC_PDB_2019 0x140661dd0
float CombatFormulas::GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
    float fMinRange;
    float fMaxRange;
    fMinRange = fMaxRange = 0.0f;
    if (arWeapon.pObject) {
        float fRangeMult = 1.0f;
        if (pPlayer) {
            BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x8D), pPlayer, &arWeapon, &fRangeMult);
        }
        fMinRange = TESObjectWEAP::GetMinRange(arWeapon) * fRangeMult;
        fMaxRange = TESObjectWEAP::GetMaxRange(arWeapon) * fRangeMult;
    }
    return fDispRangeMaxRangeMult.uValue.f * fMaxRange + fDispRangeMinRangeMult.uValue.f * fMinRange;
}
}   // namespace f4m_140661dd0

// @f4 0x140661e70
// CombatFormulas::GetWeaponDisplayRateOfFire   combatformulas.cpp:2727
namespace f4m_140661e80 {
extern "C" float DAT_143729348;

extern "C" float TESObjectWEAP_GetShotsPerSecond();

float CombatFormulas_GetWeaponDisplayRateOfFire(float scalar)
{
    float val = TESObjectWEAP_GetShotsPerSecond();
    float factor = DAT_143729348;
    return val * factor;
}
}   // namespace f4m_140661e80

// @f4 0x140661ea0
// CombatFormulas::GetWeaponDisplayAccuracy   combatformulas.cpp:2737
namespace f4m_140661eb0 {
extern "C" float CombatFormulas_CalcWeaponAccuracy(void* self);

// The tag word of the shared value object.  src: reasoned name
extern "C" const uint64_t DAT_1459dc258;

// Per-unit conversion factors: -0.01 and 100.  src: reasoned name
extern "C" const float DAT_142c72c90;
extern "C" const float DAT_142c4b7a8;

// The embedded object the node exposes at +0x08.  src: reasoned name
struct NodeInner
{
    virtual void v0();
    virtual bool Check(uint64_t uiTag, void* pOwner);   // slot +0x08
};

// The node returned by the holder's query.  src: reasoned name
struct Node
{
    uint64_t  m_uiUnknown00;
    NodeInner m_inner;      // +0x08
};

// The holder stored at owner+0x08.  src: reasoned name
struct Holder
{
    virtual void v0();
    virtual Node* Query();   // slot +0x08
    uint8_t m_auGap08[0x136 - 8];
    uint8_t m_ucIndex136;    // +0x136
};

// The owner's alternate source of the index.  src: reasoned name
struct Fallback
{
    uint8_t m_auGap00[0x2ce];
    uint8_t m_ucIndex2ce;    // +0x2ce
};

// The object this conversion runs on.  src: reasoned name
struct Unit
{
    Fallback* m_pFallback;   // +0x00
    Holder*   m_pHolder;     // +0x08
};

// Returns the unit's condition offset scaled to a percentage.  src: reasoned name
float CombatFormulas_GetWeaponDisplayAccuracy(Unit* self)
{
    float fValue = CombatFormulas_CalcWeaponAccuracy(self);

    if (self->m_pHolder != 0)
    {
        Node* pNode = self->m_pHolder->Query();
        if (pNode != 0 && pNode->m_inner.Check(DAT_1459dc258, self->m_pHolder))
        {
            uint8_t ucIndex;
            if (self->m_pHolder != 0)
                ucIndex = self->m_pHolder->m_ucIndex136;
            else
                ucIndex = self->m_pFallback->m_ucIndex2ce;

            fValue += (float)ucIndex * DAT_142c72c90;
        }
    }

    float& refValue = fValue;
    refValue *= DAT_142c4b7a8;
    return fValue;
}
}   // namespace f4m_140661eb0

// @f4 0x140661f50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140661f60 {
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
}   // namespace f4m_140661f60

// @f4 0x140661fa0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140661fb0 {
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
}   // namespace f4m_140661fb0

// @f4 0x140662110
// GetUnarmedWeapon   combatformulas.cpp:1288
namespace f4m_140662120 {
struct RefObject_140662120
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Handle_140662120;
void BGSObjectInstance_ctor(Handle_140662120* self, const Handle_140662120* source) throw();
void BGSObjectInstance_ctor_2(Handle_140662120* self, void* key, int flags) throw();

struct Handle_140662120
{
    Handle_140662120() throw() {}
    Handle_140662120(const Handle_140662120& other) throw() { BGSObjectInstance_ctor(this, &other); }
    Handle_140662120(void* key, int flags) throw() { BGSObjectInstance_ctor_2(this, key, flags); }
    ~Handle_140662120() throw()
    {
        RefObject_140662120* p = second;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Delete(1);
    }

    void* first;                    // 0x00
    RefObject_140662120* second;    // 0x08
};

struct Source_140662120;
void Actor_GetUnarmedWeapon(Source_140662120* source, Handle_140662120* out) throw();
extern void* pDefaultUnarmedWeapon;

Handle_140662120 GetUnarmedWeapon_f(Source_140662120* source)
{
    Handle_140662120 local;
    Actor_GetUnarmedWeapon(source, &local);
    return local.first ? Handle_140662120(local) : Handle_140662120(pDefaultUnarmedWeapon, 0);
}
}   // namespace f4m_140662120

// @f4 0x140662ea0
// AIProcess::ForEachEquippedItem<<lambda_54d8df1c3091dbec9231eeb34a9dec21> >   aiprocess.h:1438
namespace f4m_140662eb0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown140662eb0Data {
public:
    uint8_t auiData00[0x3C];
    float fData3C;  // +0x3C
};

class EquippedWeaponData {
public:
    uint8_t auiData00[0x20];
    Unknown140662eb0Data* pData20;  // +0x20
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedWeaponData* pData;  // +0x20
};

struct Unknown140662eb0Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        Unknown140662eb0Data* pData = arItem.pData->pData20;
        if (pData) {
            float& rfValue = ***pppfValue;
            rfValue = !(rfValue >= pData->fData3C) ? rfValue : pData->fData3C;
        }
        return BSContainer::kContinue;
    }

    float*** pppfValue;
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140662eb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140662eb0Lambda>(unsigned char aeFormType, const Unknown140662eb0Lambda& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BSAutoLock<BSSpinLock> kAutoLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = AIProcess_GetEquippedItemArray();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.pObject->ucFormType == aeFormType) {
                eResult = arFunctor(rItem);
                if (eResult != BSContainer::kContinue)
                    break;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140662eb0

// @f4 0x142a14900
// `dynamic initializer for 'ActionAttackMissed''   combatformulas.cpp:989
namespace f4m_142a14910 {
extern unsigned char ActionAttackMissed_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionAttackMissed();

void init_ActionAttackMissed()
{
    BGSDefaultObject_ctor(ActionAttackMissed_f, "ActionAttackMissed_DO", 6, "Action sent when the actor performs an attack, but misses");
    atexit_f(destroy_ActionAttackMissed);
}
}   // namespace f4m_142a14910

// @f4 0x142a14940
// `dynamic initializer for 'ActionLegsCritical''   combatformulas.cpp:986
namespace f4m_142a14950 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition ActionLegsCritical_f;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                   const char* description);
void destroy_ActionLegsCritical();
int atexit_f(void (*cleanup)());

int init_ActionLegsCritical()
{
    BGSDefaultObject_ctor(&ActionLegsCritical_f, "ActionLegsCritical_DO", 6,
                   "Action performed when an actor's legs hit critical condition");
    return atexit_f(destroy_ActionLegsCritical);
}
}   // namespace f4m_142a14950

// @f4 0x142a14980
// `dynamic initializer for 'ActionLegsHeal''   combatformulas.cpp:987
namespace f4m_142a14990 {
extern unsigned char ActionLegsHeal_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionLegsHeal();

void init_ActionLegsHeal()
{
    BGSDefaultObject_ctor(ActionLegsHeal_f, "ActionLegsHeal_DO", 6, "Action performed when an actor's legs recover from critical condition");
    atexit_f(destroy_ActionLegsHeal);
}
}   // namespace f4m_142a14990

// @f4 0x142a149c0
// `dynamic initializer for 'ActorAllowSubsegmentDamage_DO''   combatformulas.cpp:994
namespace f4m_142a149d0 {
extern unsigned char ActorAllowSubsegmentDamage_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActorAllowSubsegmentDamage_DO();

void init_ActorAllowSubsegmentDamage_DO()
{
    BGSDefaultObject_ctor(ActorAllowSubsegmentDamage_DO_f, "ActorAllowSubsegmentDamage_DO", 4, "Actors with this keyword will take subsegment damage even if they are the player's teammate.");
    atexit_f(destroy_ActorAllowSubsegmentDamage_DO);
}
}   // namespace f4m_142a149d0

// @f4 0x142a14a00
// `dynamic initializer for 'ActorPreventSubsegmentDamage_DO''   combatformulas.cpp:993
namespace f4m_142a14a10 {
extern unsigned char ActorPreventSubsegmentDamage_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActorPreventSubsegmentDamage_DO();

void init_ActorPreventSubsegmentDamage_DO()
{
    BGSDefaultObject_ctor(ActorPreventSubsegmentDamage_DO_f, "ActorPreventSubsegmentDamage_DO", 4, "Actors with this keyword will not take subsegment damage.");
    atexit_f(destroy_ActorPreventSubsegmentDamage_DO);
}
}   // namespace f4m_142a14a10

// @f4 0x142a14a40
// `dynamic initializer for 'AttackInjuredAlt1''   combatformulas.cpp:981
namespace f4m_142a14a50 {
struct StringSetting;
extern StringSetting AttackInjuredAlt1_f;
extern const char DAT_142cd8130;

void BGSDefaultObject_ctor(StringSetting* setting, const char* key, uint8_t type, const char* defaultValue);
void destroy_AttackInjuredAlt1();
int atexit_f(void (*cleanup)());

int init_AttackInjuredAlt1()
{
    BGSDefaultObject_ctor(&AttackInjuredAlt1_f, "AttackInjuredAlt1", 4, &DAT_142cd8130);
    return atexit_f(destroy_AttackInjuredAlt1);
}
}   // namespace f4m_142a14a50

// @f4 0x142a14a80
// `dynamic initializer for 'AttackInjuredAlt2''   combatformulas.cpp:982
namespace f4m_142a14a90 {
extern unsigned char AttackInjuredAlt2_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_AttackInjuredAlt2();

void init_AttackInjuredAlt2()
{
    BGSDefaultObject_ctor(AttackInjuredAlt2_f, "AttackInjuredAlt2", 4, "Keyword applied to indicate actor's Alt2 attack condition has been injured");
    atexit_f(destroy_AttackInjuredAlt2);
}
}   // namespace f4m_142a14a90

// @f4 0x142a14ac0
// `dynamic initializer for 'AttackInjuredLeft''   combatformulas.cpp:980
namespace f4m_142a14ad0 {
extern unsigned char AttackInjuredLeft_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_AttackInjuredLeft();

void init_AttackInjuredLeft()
{
    BGSDefaultObject_ctor(AttackInjuredLeft_f, "AttackInjuredLeft", 4, "Keyword applied to indicate actor's left attack condition has been injured");
    atexit_f(destroy_AttackInjuredLeft);
}
}   // namespace f4m_142a14ad0

// @f4 0x142a14b00
// `dynamic initializer for 'AttackInjuredRight''   combatformulas.cpp:979
namespace f4m_142a14b10 {
extern unsigned char AttackInjuredRight_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_AttackInjuredRight();

void init_AttackInjuredRight()
{
    BGSDefaultObject_ctor(AttackInjuredRight_f, "AttackInjuredRight", 4, "Keyword applied to indicate actor's right attack condition has been injured");
    atexit_f(destroy_AttackInjuredRight);
}
}   // namespace f4m_142a14b10

// @f4 0x142a14b40
// `dynamic initializer for 'CombatGunButtImageSpaceModifier_DO''   combatformulas.cpp:1011
namespace f4m_142a14b50 {
extern unsigned char CombatGunButtImageSpaceModifier_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CombatGunButtImageSpaceModifier_DO();

void init_CombatGunButtImageSpaceModifier_DO()
{
    BGSDefaultObject_ctor(CombatGunButtImageSpaceModifier_DO_f, "CombatGunButtImageSpaceModifier_DO", 0x5d, "Imagespace modifier applied when a gun butt attack is used.");
    atexit_f(destroy_CombatGunButtImageSpaceModifier_DO);
}
}   // namespace f4m_142a14b50

// @f4 0x142a14b80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a14b90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a14b90

// @f4 0x142a14ba0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a14bb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a14bb0

// @f4 0x142a14bc0
// `dynamic initializer for 'DeathclawAOEAttackExplosion''   combatformulas.cpp:991
namespace f4m_142a14bd0 {
extern unsigned char DeathclawAOEAttackExplosion_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DeathclawAOEAttackExplosion();

void init_DeathclawAOEAttackExplosion()
{
    BGSDefaultObject_ctor(DeathclawAOEAttackExplosion_f, "DeathclawAOEAttackExplosion_DO", 0x5a, "Explosion effect used by the deathclaw's area-of-effect attack");
    atexit_f(destroy_DeathclawAOEAttackExplosion);
}
}   // namespace f4m_142a14bd0

// @f4 0x142a14c00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a14c10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a14c10

// @f4 0x142a14c10
// `dynamic initializer for 'FailSafeCameraPath_DO''   combatformulas.cpp:233
namespace f4m_142a14c20 {
extern unsigned char FailSafeCameraPath_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FailSafeCameraPath_DO();

void init_FailSafeCameraPath_DO()
{
    BGSDefaultObject_ctor(FailSafeCameraPath_DO_f, "FailSafeCameraPath_DO", 0x64, "Dialogue CameraPath to use if all else fails");
    atexit_f(destroy_FailSafeCameraPath_DO);
}
}   // namespace f4m_142a14c20

// @f4 0x142a14c50
// `dynamic initializer for 'FatManExplosionsFormList_DO''   combatformulas.cpp:1001
namespace f4m_142a14c60 {
extern unsigned char FatManExplosionsFormList_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FatManExplosionsFormList_DO();

void init_FatManExplosionsFormList_DO()
{
    BGSDefaultObject_ctor(FatManExplosionsFormList_DO_f, "FatManExplosionsFormList_DO", 0x5e, "The list of explosions which can spawn from a fatman shell.");
    atexit_f(destroy_FatManExplosionsFormList_DO);
}
}   // namespace f4m_142a14c60

// @f4 0x142a14c90
// `dynamic initializer for 'IgnoreExplosionKnockdownAV_DO''   combatformulas.cpp:999
namespace f4m_142a14ca0 {
extern unsigned char IgnoreExplosionKnockdownAV_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IgnoreExplosionKnockdownAV_DO();

void init_IgnoreExplosionKnockdownAV_DO()
{
    BGSDefaultObject_ctor(IgnoreExplosionKnockdownAV_DO_f, "IgnoreExplosionKnockdownAV_DO", 0x62, "if not zero for an actor, the actor will never be knocked down by explosions");
    atexit_f(destroy_IgnoreExplosionKnockdownAV_DO);
}
}   // namespace f4m_142a14ca0

// @f4 0x142a14cd0
// `dynamic initializer for 'IgnoreWeapAccBonusInUI''   combatformulas.cpp:1009
namespace f4m_142a14ce0 {
// Initialises the global default object named "IgnoreWeapAccBonusInUI" and
// registers its destructor.  src: string in the executable

extern char IgnoreWeapAccBonusInUI_f;              // storage of the global default object
extern const char DAT_142cd8940[];      // description text of that object
extern void destroy_IgnoreWeapAccBonusInUI();            // destructor thunk for the global

void* BGSDefaultObject_ctor(void* storage, const char* name, unsigned char formType, const char* description);
int atexit_f(void (*function)());

void init_IgnoreWeapAccBonusInUI()
{
    BGSDefaultObject_ctor(&IgnoreWeapAccBonusInUI_f, "IgnoreWeapAccBonusInUI", 4, DAT_142cd8940);
    atexit_f(destroy_IgnoreWeapAccBonusInUI);
}
}   // namespace f4m_142a14ce0

// @f4 0x142a14d10
// `dynamic initializer for 'KeywordCanBeThrownDO_SC''   combatformulas.cpp:995
namespace f4m_142a14d20 {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject KeywordCanBeThrownDO_SC_f;
extern const char DAT_142cd8610[];

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_f(void (*function)());
void destroy_KeywordCanBeThrownDO_SC();

// Dynamic initializer: registers the "KeywordCanBeThrown_DO" keyword slot and its release at exit.
void init_KeywordCanBeThrownDO_SC()
{
    BGSDefaultObject_ctor(&KeywordCanBeThrownDO_SC_f, "KeywordCanBeThrown_DO", 4, DAT_142cd8610);
    atexit_f(destroy_KeywordCanBeThrownDO_SC);
}
}   // namespace f4m_142a14d20

// @f4 0x142a14d50
// `dynamic initializer for 'KeywordCanUnarmedBlock_DO''   combatformulas.cpp:1004
namespace f4m_142a14d60 {
extern unsigned char KeywordCanUnarmedBlock_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordCanUnarmedBlock_DO();

void init_KeywordCanUnarmedBlock_DO()
{
    BGSDefaultObject_ctor(KeywordCanUnarmedBlock_DO_f, "KeywordCanUnarmedBlock_DO", 4, "Keyword to indicate an unarmed weapon can be used for blocking");
    atexit_f(destroy_KeywordCanUnarmedBlock_DO);
}
}   // namespace f4m_142a14d60

// @f4 0x142a14d90
// `dynamic initializer for 'KeywordCannotUsePowerArmor_DO''   combatformulas.cpp:1007
namespace f4m_142a14da0 {
extern unsigned char KeywordCannotUsePowerArmor_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordCannotUsePowerArmor_DO();

void init_KeywordCannotUsePowerArmor_DO()
{
    BGSDefaultObject_ctor(KeywordCannotUsePowerArmor_DO_f, "KeywordCannotUsePowerArmor_DO", 4, "Keyword for preventing an actor from being able to use power armor");
    atexit_f(destroy_KeywordCannotUsePowerArmor_DO);
}
}   // namespace f4m_142a14da0

// @f4 0x142a14dd0
// `dynamic initializer for 'KeywordDisableTunneling_DO''   combatformulas.cpp:1003
namespace f4m_142a14de0 {
extern unsigned char KeywordDisableTunneling_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordDisableTunneling_DO();

void init_KeywordDisableTunneling_DO()
{
    BGSDefaultObject_ctor(KeywordDisableTunneling_DO_f, "KeywordDisableTunneling_DO", 4, "Keyword used to disable tunneling for an actor");
    atexit_f(destroy_KeywordDisableTunneling_DO);
}
}   // namespace f4m_142a14de0

// @f4 0x142a14e10
// `dynamic initializer for 'KeywordTeammateDontUseAmmo_DO''   combatformulas.cpp:1005
namespace f4m_142a14e20 {
extern unsigned char KeywordTeammateDontUseAmmo_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordTeammateDontUseAmmo_DO();

void init_KeywordTeammateDontUseAmmo_DO()
{
    BGSDefaultObject_ctor(KeywordTeammateDontUseAmmo_DO_f, "KeywordTeammateDontUseAmmo_DO", 4, "Keyword to indicate a teammate who shouldn't use ammo");
    atexit_f(destroy_KeywordTeammateDontUseAmmo_DO);
}
}   // namespace f4m_142a14e20

// @f4 0x142a14e50
// `dynamic initializer for 'MobilityInjuredLeft''   combatformulas.cpp:984
namespace f4m_142a14e60 {
extern unsigned char MobilityInjuredLeft_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MobilityInjuredLeft();

void init_MobilityInjuredLeft()
{
    BGSDefaultObject_ctor(MobilityInjuredLeft_f, "MobilityInjuredLeft", 4, "Keyword applied to indicate actor's left mobility condition has been injured");
    atexit_f(destroy_MobilityInjuredLeft);
}
}   // namespace f4m_142a14e60

// @f4 0x142a14e90
// `dynamic initializer for 'MobilityInjuredRight''   combatformulas.cpp:983
namespace f4m_142a14ea0 {
extern unsigned char MobilityInjuredRight_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MobilityInjuredRight();

void init_MobilityInjuredRight()
{
    BGSDefaultObject_ctor(MobilityInjuredRight_f, "MobilityInjuredRight", 4, "Keyword applied to indicate actor's right mobility condition has been injured");
    atexit_f(destroy_MobilityInjuredRight);
}
}   // namespace f4m_142a14ea0

// @f4 0x142a14ed0
// `dynamic initializer for 'OneHandBlockEquipSlot''   combatformulas.cpp:997
namespace f4m_142a14ee0 {
extern unsigned char OneHandBlockEquipSlot_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_OneHandBlockEquipSlot();

void init_OneHandBlockEquipSlot()
{
    BGSDefaultObject_ctor(OneHandBlockEquipSlot_f, "OneHandBlockEquipSlot_DO", 0x7c, "Equip slot used for blocking with one-handed weapons");
    atexit_f(destroy_OneHandBlockEquipSlot);
}
}   // namespace f4m_142a14ee0

// @f4 0x142a14f10
// `dynamic initializer for 'PlayerCoverSoundWeaponAIn''   combatformulas.cpp:936
namespace f4m_142a14f20 {
extern unsigned char PlayerCoverSoundWeaponAIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerCoverSoundWeaponAIn();

void init_PlayerCoverSoundWeaponAIn()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAIn_f, "PlayerCoverSoundWeaponAIn", 0x84, "Sound played when entering cover with Weapon A");
    atexit_f(destroy_PlayerCoverSoundWeaponAIn);
}
}   // namespace f4m_142a14f20

// @f4 0x142a14f50
// `dynamic initializer for 'PlayerCoverSoundWeaponAKeyword''   combatformulas.cpp:941
namespace f4m_142a14f60 {
extern unsigned char PlayerCoverSoundWeaponAKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerCoverSoundWeaponAKeyword();

void init_PlayerCoverSoundWeaponAKeyword()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAKeyword_f, "PlayerCoverSoundWeaponAKeyword", 4, "Keyword used to identify weapons that play cover sounds");
    atexit_f(destroy_PlayerCoverSoundWeaponAKeyword);
}
}   // namespace f4m_142a14f60

// @f4 0x142a14f90
// `dynamic initializer for 'PlayerCoverSoundWeaponAOut''   combatformulas.cpp:937
namespace f4m_142a14fa0 {
extern unsigned char PlayerCoverSoundWeaponAOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerCoverSoundWeaponAOut();

void init_PlayerCoverSoundWeaponAOut()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAOut_f, "PlayerCoverSoundWeaponAOut", 0x84, "Sound played when exiting cover with Weapon A");
    atexit_f(destroy_PlayerCoverSoundWeaponAOut);
}
}   // namespace f4m_142a14fa0

// @f4 0x142a14fd0
// `dynamic initializer for 'PlayerCoverSoundWeaponDefaultIn''   combatformulas.cpp:938
namespace f4m_142a14fe0 {
extern unsigned char PlayerCoverSoundWeaponDefaultIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerCoverSoundWeaponDefaultIn();

void init_PlayerCoverSoundWeaponDefaultIn()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponDefaultIn_f, "PlayerCoverSoundWeaponDefaultIn", 0x84, "Sound played when entering cover with default weapon");
    atexit_f(destroy_PlayerCoverSoundWeaponDefaultIn);
}
}   // namespace f4m_142a14fe0

// @f4 0x142a15010
// `dynamic initializer for 'PlayerCoverSoundWeaponDefaultOut''   combatformulas.cpp:939
namespace f4m_142a15020 {
extern unsigned char PlayerCoverSoundWeaponDefaultOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerCoverSoundWeaponDefaultOut();

void init_PlayerCoverSoundWeaponDefaultOut()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponDefaultOut_f, "PlayerCoverSoundWeaponDefaultOut", 0x84, "Sound played when exiting cover with default weapon");
    atexit_f(destroy_PlayerCoverSoundWeaponDefaultOut);
}
}   // namespace f4m_142a15020

// @f4 0x142a15050
// `dynamic initializer for 'PlayerGrenadeMineArmedSound_DO''   combatformulas.cpp:943
namespace f4m_142a15060 {
extern unsigned char PlayerGrenadeMineArmedSound_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerGrenadeMineArmedSound_DO();

void init_PlayerGrenadeMineArmedSound_DO()
{
    BGSDefaultObject_ctor(PlayerGrenadeMineArmedSound_DO_f, "PlayerGrenadeMineArmedSound_DO", 0x84, "Sound played when the player's grenade/mine is armed and ready to throw");
    atexit_f(destroy_PlayerGrenadeMineArmedSound_DO);
}
}   // namespace f4m_142a15060

// @f4 0x142a15090
// `dynamic initializer for 'StumbleStartAction''   combatformulas.cpp:988
namespace f4m_142a150a0 {
extern unsigned char StumbleStartAction_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_StumbleStartAction();

void init_StumbleStartAction()
{
    BGSDefaultObject_ctor(StumbleStartAction_f, "ActionStumbleStart_DO", 6, "Action sent when the actor should attempt to stumble after being hit.");
    atexit_f(destroy_StumbleStartAction);
}
}   // namespace f4m_142a150a0

// @f4 0x142a150d0
// `dynamic initializer for 'SubsegmentDefaultExplosion''   combatformulas.cpp:992
namespace f4m_142a150e0 {
extern unsigned char SubsegmentDefaultExplosion_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_SubsegmentDefaultExplosion();

void init_SubsegmentDefaultExplosion()
{
    BGSDefaultObject_ctor(SubsegmentDefaultExplosion_f, "SubsegmentDefaultExplosion_DO", 0x5a, "Default explosion effect used when we remove a subsegment based on limb damage.");
    atexit_f(destroy_SubsegmentDefaultExplosion);
}
}   // namespace f4m_142a150e0

// @f4 0x142a15110
// `dynamic initializer for 'VATSStrangerChance''   combatformulas.cpp:335
namespace f4m_142a15120 {
extern unsigned char VATSStrangerChance_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSStrangerChance();

void init_VATSStrangerChance()
{
    BGSDefaultObject_ctor(VATSStrangerChance_f, "VATSStrangerChance", 0xb, "Global variable for odds of Mysterious Stranger");
    atexit_f(destroy_VATSStrangerChance);
}
}   // namespace f4m_142a15120

// @f4 0x142a15150
// `dynamic initializer for 'bAutoAimBasedOnDistance''   combatformulas.cpp:276
namespace f4m_142a15160 {
// src: PC_PDB_2019 0x142a15160: bAutoAimBasedOnDistance. One definition, two functions: its dynamic initializer 0x142a15160 and its atexit
// destructor 0x142b92530.
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
}   // namespace f4m_142a15160

// @f4 0x142a151b0
// `dynamic initializer for 'fAICombatFleeScoreThreshold''   combatformulas.cpp:513
namespace f4m_142a151c0 {
// src: PC_PDB_2019 0x142a151c0: fAICombatFleeScoreThreshold. One definition, two functions: its dynamic initializer 0x142a151c0 and its atexit
// destructor 0x142b92570.
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 10.0f);
}   // namespace f4m_142a151c0

// @f4 0x142a15220
// `dynamic initializer for 'fAICombatNoAreaEffectAllyDistance''   combatformulas.cpp:647
namespace f4m_142a15230 {
// src: PC_PDB_2019 0x142a15230: fAICombatNoAreaEffectAllyDistance. One definition, two functions: its dynamic initializer 0x142a15230 and its atexit
// destructor 0x142b925b0.
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
}   // namespace f4m_142a15230

// @f4 0x142a15290
// `dynamic initializer for 'fAICombatNoTargetLOSPriorityMult''   combatformulas.cpp:618
namespace f4m_142a152a0 {
// src: PC_PDB_2019 0x142a152a0: fAICombatNoTargetLOSPriorityMult. One definition, two functions: its dynamic initializer 0x142a152a0 and its atexit
// destructor 0x142b925f0.
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);
}   // namespace f4m_142a152a0

// @f4 0x142a15300
// `dynamic initializer for 'fAICombatSlopeDifference''   combatformulas.cpp:665
namespace f4m_142a15310 {
// src: PC_PDB_2019 0x142a15310: fAICombatSlopeDifference. One definition, two functions: its dynamic initializer 0x142a15310 and its atexit
// destructor 0x142b92630.
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);
}   // namespace f4m_142a15310

// @f4 0x142a15370
// `dynamic initializer for 'fAICombatTargetUnreachablePriorityMult''   combatformulas.cpp:649
namespace f4m_142a15380 {
// src: PC_PDB_2019 0x142a15380: fAICombatTargetUnreachablePriorityMult. One definition, two functions: its dynamic initializer 0x142a15380 and its atexit
// destructor 0x142b92670.
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
}   // namespace f4m_142a15380

// @f4 0x142a153e0
// `dynamic initializer for 'fAICombatUnreachableTargetPriorityMult''   combatformulas.cpp:617
namespace f4m_142a153f0 {
// src: PC_PDB_2019 0x142a153f0: fAICombatUnreachableTargetPriorityMult. One definition, two functions: its dynamic initializer 0x142a153f0 and its atexit
// destructor 0x142b926b0.
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
}   // namespace f4m_142a153f0

// @f4 0x142a15450
// `dynamic initializer for 'fAIDodgeDecisionBase''   combatformulas.cpp:88
namespace f4m_142a15460 {
// src: PC_PDB_2019 0x142a15460: fAIDodgeDecisionBase. One definition, two functions: its dynamic initializer 0x142a15460 and its atexit
// destructor 0x142b926f0.
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
}   // namespace f4m_142a15460

// @f4 0x142a154c0
// `dynamic initializer for 'fAIDodgeFavorLeftRightMult''   combatformulas.cpp:87
namespace f4m_142a154d0 {
// src: PC_PDB_2019 0x142a154d0: fAIDodgeFavorLeftRightMult. One definition, two functions: its dynamic initializer 0x142a154d0 and its atexit
// destructor 0x142b92730.
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
}   // namespace f4m_142a154d0

// @f4 0x142a15530
// `dynamic initializer for 'fAIDodgeVerticalRangedAttackMult''   combatformulas.cpp:90
namespace f4m_142a15540 {
// src: PC_PDB_2019 0x142a15540: fAIDodgeVerticalRangedAttackMult. One definition, two functions: its dynamic initializer 0x142a15540 and its atexit
// destructor 0x142b92770.
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);
}   // namespace f4m_142a15540

// @f4 0x142a155a0
// `dynamic initializer for 'fAIDodgeWalkChance''   combatformulas.cpp:89
namespace f4m_142a155b0 {
// src: PC_PDB_2019 0x142a155b0: fAIDodgeWalkChance. One definition, two functions: its dynamic initializer 0x142a155b0 and its atexit
// destructor 0x142b927b0.
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);
}   // namespace f4m_142a155b0

// @f4 0x142a15610
// `dynamic initializer for 'fAIExplosiveWeaponDamageMult''   combatformulas.cpp:1034
namespace f4m_142a15620 {
// src: PC_PDB_2019 0x142a15620: fAIExplosiveWeaponDamageMult. One definition, two functions: its dynamic initializer 0x142a15620 and its atexit
// destructor 0x142b927f0.
SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult("fAIExplosiveWeaponDamageMult", 1.0f);
}   // namespace f4m_142a15620

// @f4 0x142a15680
// `dynamic initializer for 'fAIExplosiveWeaponRangeMult''   combatformulas.cpp:1035
namespace f4m_142a15690 {
// src: PC_PDB_2019 0x142a15690: fAIExplosiveWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a15690 and its atexit
// destructor 0x142b92830.
SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult("fAIExplosiveWeaponRangeMult", 1.0f);
}   // namespace f4m_142a15690

// @f4 0x142a156f0
// `dynamic initializer for 'fAIFaceTargetAnimationAngle''   combatformulas.cpp:94
namespace f4m_142a15700 {
// src: PC_PDB_2019 0x142a15700: fAIFaceTargetAnimationAngle. One definition, two functions: its dynamic initializer 0x142a15700 and its atexit
// destructor 0x142b92870.
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
}   // namespace f4m_142a15700

// @f4 0x142a15760
// `dynamic initializer for 'fAIFleeConfBase''   combatformulas.cpp:82
namespace f4m_142a15770 {
// src: PC_PDB_2019 0x142a15770: fAIFleeConfBase. One definition, two functions: its dynamic initializer 0x142a15770 and its atexit
// destructor 0x142b928b0.
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
}   // namespace f4m_142a15770

// @f4 0x142a157d0
// `dynamic initializer for 'fAIFleeConfMult''   combatformulas.cpp:83
namespace f4m_142a157e0 {
// src: PC_PDB_2019 0x142a157e0: fAIFleeConfMult. One definition, two functions: its dynamic initializer 0x142a157e0 and its atexit
// destructor 0x142b928f0.
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
}   // namespace f4m_142a157e0

// @f4 0x142a15840
// `dynamic initializer for 'fAIFleeHealthMult''   combatformulas.cpp:81
namespace f4m_142a15850 {
// src: PC_PDB_2019 0x142a15850: fAIFleeHealthMult. One definition, two functions: its dynamic initializer 0x142a15850 and its atexit
// destructor 0x142b92930.
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
}   // namespace f4m_142a15850

// @f4 0x142a158b0
// `dynamic initializer for 'fAIFleeSuccessTimeout''   combatformulas.cpp:85
namespace f4m_142a158c0 {
// src: PC_PDB_2019 0x142a158c0: fAIFleeSuccessTimeout. One definition, two functions: its dynamic initializer 0x142a158c0 and its atexit
// destructor 0x142b92970.
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
}   // namespace f4m_142a158c0

// @f4 0x142a15920
// `dynamic initializer for 'fAIMagicSpellMult''   combatformulas.cpp:79
namespace f4m_142a15930 {
// src: PC_PDB_2019 0x142a15930: fAIMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15930 and its atexit
// destructor 0x142b929b0.
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
}   // namespace f4m_142a15930

// @f4 0x142a15990
// `dynamic initializer for 'fAIMagicTimer''   combatformulas.cpp:655
namespace f4m_142a159a0 {
// src: PC_PDB_2019 0x142a159a0: fAIMagicTimer. One definition, two functions: its dynamic initializer 0x142a159a0 and its atexit
// destructor 0x142b929f0.
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
}   // namespace f4m_142a159a0

// @f4 0x142a15a00
// `dynamic initializer for 'fAIMeleeArmorMult''   combatformulas.cpp:76
namespace f4m_142a15a10 {
// src: PC_PDB_2019 0x142a15a10: fAIMeleeArmorMult. One definition, two functions: its dynamic initializer 0x142a15a10 and its atexit
// destructor 0x142b92a30.
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);
}   // namespace f4m_142a15a10

// @f4 0x142a15a70
// `dynamic initializer for 'fAIMeleeHandMult''   combatformulas.cpp:77
namespace f4m_142a15a80 {
// src: PC_PDB_2019 0x142a15a80: fAIMeleeHandMult. One definition, two functions: its dynamic initializer 0x142a15a80 and its atexit
// destructor 0x142b92a70.
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);
}   // namespace f4m_142a15a80

// @f4 0x142a15ae0
// `dynamic initializer for 'fAIMeleeWeaponMult''   combatformulas.cpp:75
namespace f4m_142a15af0 {
// src: PC_PDB_2019 0x142a15af0: fAIMeleeWeaponMult. One definition, two functions: its dynamic initializer 0x142a15af0 and its atexit
// destructor 0x142b92ab0.
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
}   // namespace f4m_142a15af0

// @f4 0x142a15b50
// `dynamic initializer for 'fAIPowerAttackCreatureChance''   combatformulas.cpp:268
namespace f4m_142a15b60 {
// src: PC_PDB_2019 0x142a15b60: fAIPowerAttackCreatureChance. One definition, two functions: its dynamic initializer 0x142a15b60 and its atexit
// destructor 0x142b92af0.
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
}   // namespace f4m_142a15b60

// @f4 0x142a15bc0
// `dynamic initializer for 'fAIPowerAttackKnockdownBonus''   combatformulas.cpp:271
namespace f4m_142a15bd0 {
// src: PC_PDB_2019 0x142a15bd0: fAIPowerAttackKnockdownBonus. One definition, two functions: its dynamic initializer 0x142a15bd0 and its atexit
// destructor 0x142b92b30.
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
}   // namespace f4m_142a15bd0

// @f4 0x142a15c30
// `dynamic initializer for 'fAIPowerAttackNPCChance''   combatformulas.cpp:269
namespace f4m_142a15c40 {
// src: PC_PDB_2019 0x142a15c40: fAIPowerAttackNPCChance. One definition, two functions: its dynamic initializer 0x142a15c40 and its atexit
// destructor 0x142b92b70.
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
}   // namespace f4m_142a15c40

// @f4 0x142a15ca0
// `dynamic initializer for 'fAIPowerAttackRecoilBonus''   combatformulas.cpp:270
namespace f4m_142a15cb0 {
// src: PC_PDB_2019 0x142a15cb0: fAIPowerAttackRecoilBonus. One definition, two functions: its dynamic initializer 0x142a15cb0 and its atexit
// destructor 0x142b92bb0.
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
}   // namespace f4m_142a15cb0

// @f4 0x142a15d10
// `dynamic initializer for 'fAIRangMagicSpellMult''   combatformulas.cpp:80
namespace f4m_142a15d20 {
// src: PC_PDB_2019 0x142a15d20: fAIRangMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15d20 and its atexit
// destructor 0x142b92bf0.
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);
}   // namespace f4m_142a15d20

// @f4 0x142a15d80
// `dynamic initializer for 'fAIRangedWeaponMult''   combatformulas.cpp:78
namespace f4m_142a15d90 {
// src: PC_PDB_2019 0x142a15d90: fAIRangedWeaponMult. One definition, two functions: its dynamic initializer 0x142a15d90 and its atexit
// destructor 0x142b92c30.
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
}   // namespace f4m_142a15d90

// @f4 0x142a15df0
// `dynamic initializer for 'fAIUpdateMovementRestrictionsDistance''   combatformulas.cpp:650
namespace f4m_142a15e00 {
// src: PC_PDB_2019 0x142a15e00: fAIUpdateMovementRestrictionsDistance. One definition, two functions: its dynamic initializer 0x142a15e00 and its atexit
// destructor 0x142b92c70.
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);
}   // namespace f4m_142a15e00

// @f4 0x142a15e60
// `dynamic initializer for 'fActionPointsAttackWeaponBase''   combatformulas.cpp:2254
namespace f4m_142a15e70 {
// src: PC_PDB_2019 0x142a15e70: fActionPointsAttackWeaponBase. One definition, two functions: its dynamic initializer 0x142a15e70 and its atexit
// destructor 0x142b92cb0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
}   // namespace f4m_142a15e70

// @f4 0x142a15ed0
// `dynamic initializer for 'fActionPointsAttackWeaponMult''   combatformulas.cpp:2255
namespace f4m_142a15ee0 {
// src: PC_PDB_2019 0x142a15ee0: fActionPointsAttackWeaponMult. One definition, two functions: its dynamic initializer 0x142a15ee0 and its atexit
// destructor 0x142b92cf0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
}   // namespace f4m_142a15ee0

// @f4 0x142a15f40
// `dynamic initializer for 'fActionPointsBashBase''   combatformulas.cpp:879
namespace f4m_142a15f50 {
// src: PC_PDB_2019 0x142a15f50: fActionPointsBashBase. One definition, two functions: its dynamic initializer 0x142a15f50 and its atexit
// destructor 0x142b92d30.
SettingT<GameSettingCollection> fActionPointsBashBase("fActionPointsBashBase", 5.0f);
}   // namespace f4m_142a15f50

// @f4 0x142a15fb0
// `dynamic initializer for 'fActionPointsBlockBase''   combatformulas.cpp:877
namespace f4m_142a15fc0 {
// src: PC_PDB_2019 0x142a15fc0: fActionPointsBlockBase. One definition, two functions: its dynamic initializer 0x142a15fc0 and its atexit
// destructor 0x142b92d70.
SettingT<GameSettingCollection> fActionPointsBlockBase("fActionPointsBlockBase", 10.0f);
}   // namespace f4m_142a15fc0

// @f4 0x142a16020
// `dynamic initializer for 'fActionPointsBlockDmgMult''   combatformulas.cpp:875
namespace f4m_142a16030 {
// src: PC_PDB_2019 0x142a16030: fActionPointsBlockDmgMult. One definition, two functions: its dynamic initializer 0x142a16030 and its atexit
// destructor 0x142b92db0.
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);
}   // namespace f4m_142a16030

// @f4 0x142a16090
// `dynamic initializer for 'fActionPointsBlockStaggerMult''   combatformulas.cpp:876
namespace f4m_142a160a0 {
// src: PC_PDB_2019 0x142a160a0: fActionPointsBlockStaggerMult. One definition, two functions: its dynamic initializer 0x142a160a0 and its atexit
// destructor 0x142b92df0.
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);
}   // namespace f4m_142a160a0

// @f4 0x142a16100
// `dynamic initializer for 'fActionPointsPowerBashBase''   combatformulas.cpp:880
namespace f4m_142a16110 {
// src: PC_PDB_2019 0x142a16110: fActionPointsPowerBashBase. One definition, two functions: its dynamic initializer 0x142a16110 and its atexit
// destructor 0x142b92e30.
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);
}   // namespace f4m_142a16110

// @f4 0x142a16170
// `dynamic initializer for 'fAimCrippleWobbleHipMult''   combatformulas.cpp:2340
namespace f4m_142a16180 {
// src: PC_PDB_2019 0x142a16180: fAimCrippleWobbleHipMult. One definition, two functions: its dynamic initializer 0x142a16180 and its atexit
// destructor 0x142b92e70.
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);
}   // namespace f4m_142a16180

// @f4 0x142a161e0
// `dynamic initializer for 'fAimCrippleWobbleIronSightMult''   combatformulas.cpp:2341
namespace f4m_142a161f0 {
// src: PC_PDB_2019 0x142a161f0: fAimCrippleWobbleIronSightMult. One definition, two functions: its dynamic initializer 0x142a161f0 and its atexit
// destructor 0x142b92eb0.
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
}   // namespace f4m_142a161f0

// @f4 0x142a16250
// `dynamic initializer for 'fAimCrippleWobbleMultipleLimbs''   combatformulas.cpp:2339
namespace f4m_142a16260 {
// src: PC_PDB_2019 0x142a16260: fAimCrippleWobbleMultipleLimbs. One definition, two functions: its dynamic initializer 0x142a16260 and its atexit
// destructor 0x142b92ef0.
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
}   // namespace f4m_142a16260

// @f4 0x142a162c0
// `dynamic initializer for 'fAimCrippleWobbleScopeMult''   combatformulas.cpp:2342
namespace f4m_142a162d0 {
// src: PC_PDB_2019 0x142a162d0: fAimCrippleWobbleScopeMult. One definition, two functions: its dynamic initializer 0x142a162d0 and its atexit
// destructor 0x142b92f30.
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);
}   // namespace f4m_142a162d0

// @f4 0x142a16330
// `dynamic initializer for 'fAimCrippleWobbleSingleLimb''   combatformulas.cpp:2338
namespace f4m_142a16340 {
// src: PC_PDB_2019 0x142a16340: fAimCrippleWobbleSingleLimb. One definition, two functions: its dynamic initializer 0x142a16340 and its atexit
// destructor 0x142b92f70.
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
}   // namespace f4m_142a16340

// @f4 0x142a163a0
// `dynamic initializer for 'fAimModelConeIronSightsSingleCrippledLimbMult''   combatformulas.cpp:900
namespace f4m_142a163b0 {
// src: PC_PDB_2019 0x142a163b0: fAimModelConeIronSightsSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a163b0 and its atexit
// destructor 0x142b92fb0.
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a163b0

// @f4 0x142a16410
// `dynamic initializer for 'fAimModelConeIronsightsMultipleCrippledLimbMult''   combatformulas.cpp:901
namespace f4m_142a16420 {
// src: PC_PDB_2019 0x142a16420: fAimModelConeIronsightsMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16420 and its atexit
// destructor 0x142b92ff0.
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a16420

// @f4 0x142a16480
// `dynamic initializer for 'fAimModelConePerceptionCrippledLimbMult''   combatformulas.cpp:908
namespace f4m_142a16490 {
// src: PC_PDB_2019 0x142a16490: fAimModelConePerceptionCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16490 and its atexit
// destructor 0x142b93030.
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);
}   // namespace f4m_142a16490

// @f4 0x142a164f0
// `dynamic initializer for 'fAimModelMaxConeMultipleCrippledLimbMult''   combatformulas.cpp:899
namespace f4m_142a16500 {
// src: PC_PDB_2019 0x142a16500: fAimModelMaxConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16500 and its atexit
// destructor 0x142b93070.
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a16500

// @f4 0x142a16560
// `dynamic initializer for 'fAimModelMaxConeSingleCrippledLimbMult''   combatformulas.cpp:898
namespace f4m_142a16570 {
// src: PC_PDB_2019 0x142a16570: fAimModelMaxConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16570 and its atexit
// destructor 0x142b930b0.
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a16570

// @f4 0x142a165d0
// `dynamic initializer for 'fAimModelMinConeMultipleCrippledLimbMult''   combatformulas.cpp:897
namespace f4m_142a165e0 {
// src: PC_PDB_2019 0x142a165e0: fAimModelMinConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a165e0 and its atexit
// destructor 0x142b930f0.
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a165e0

// @f4 0x142a16640
// `dynamic initializer for 'fAimModelMinConeSingleCrippledLimbMult''   combatformulas.cpp:896
namespace f4m_142a16650 {
// src: PC_PDB_2019 0x142a16650: fAimModelMinConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16650 and its atexit
// destructor 0x142b93130.
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a16650

// @f4 0x142a166b0
// `dynamic initializer for 'fAimModelPlayerMovementIronSightsConeMult''   combatformulas.cpp:894
namespace f4m_142a166c0 {
// src: PC_PDB_2019 0x142a166c0: fAimModelPlayerMovementIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a166c0 and its atexit
// destructor 0x142b93170.
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
}   // namespace f4m_142a166c0

// @f4 0x142a16720
// `dynamic initializer for 'fAimModelRecoilArcDegMultipleCrippledLimbMult''   combatformulas.cpp:903
namespace f4m_142a16730 {
// src: PC_PDB_2019 0x142a16730: fAimModelRecoilArcDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16730 and its atexit
// destructor 0x142b931b0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a16730

// @f4 0x142a16790
// `dynamic initializer for 'fAimModelRecoilArcDegSingleCrippledLimbMult''   combatformulas.cpp:902
namespace f4m_142a167a0 {
// src: PC_PDB_2019 0x142a167a0: fAimModelRecoilArcDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a167a0 and its atexit
// destructor 0x142b931f0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a167a0

// @f4 0x142a16800
// `dynamic initializer for 'fAimModelRecoilMaxDegMultipleCrippledLimbMult''   combatformulas.cpp:907
namespace f4m_142a16810 {
// src: PC_PDB_2019 0x142a16810: fAimModelRecoilMaxDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16810 and its atexit
// destructor 0x142b93230.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a16810

// @f4 0x142a16870
// `dynamic initializer for 'fAimModelRecoilMaxDegSingleCrippledLimbMult''   combatformulas.cpp:906
namespace f4m_142a16880 {
// src: PC_PDB_2019 0x142a16880: fAimModelRecoilMaxDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16880 and its atexit
// destructor 0x142b93270.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a16880

// @f4 0x142a168e0
// `dynamic initializer for 'fAimModelRecoilMinDegMultipleCrippledLimbMult''   combatformulas.cpp:905
namespace f4m_142a168f0 {
// src: PC_PDB_2019 0x142a168f0: fAimModelRecoilMinDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a168f0 and its atexit
// destructor 0x142b932b0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a168f0

// @f4 0x142a16950
// `dynamic initializer for 'fAimModelRecoilMinDegSingleCrippledLimbMult''   combatformulas.cpp:904
namespace f4m_142a16960 {
// src: PC_PDB_2019 0x142a16960: fAimModelRecoilMinDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16960 and its atexit
// destructor 0x142b932f0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a16960

// @f4 0x142a169c0
// `dynamic initializer for 'fAimStabilityCrippledArmPenalty''   combatformulas.cpp:2330
namespace f4m_142a169d0 {
// src: PC_PDB_2019 0x142a169d0: fAimStabilityCrippledArmPenalty. One definition, two functions: its dynamic initializer 0x142a169d0 and its atexit
// destructor 0x142b93330.
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
}   // namespace f4m_142a169d0

// @f4 0x142a16a30
// `dynamic initializer for 'fAimStabilityCrouchedScopeMult''   combatformulas.cpp:2333
namespace f4m_142a16a40 {
// src: PC_PDB_2019 0x142a16a40: fAimStabilityCrouchedScopeMult. One definition, two functions: its dynamic initializer 0x142a16a40 and its atexit
// destructor 0x142b93370.
SettingT<GameSettingCollection> fAimStabilityCrouchedScopeMult("fAimStabilityCrouchedScopeMult", 1.0f);
}   // namespace f4m_142a16a40

// @f4 0x142a16aa0
// `dynamic initializer for 'fAimStabilityHoldBreathSpeed''   combatformulas.cpp:2336
namespace f4m_142a16ab0 {
// src: PC_PDB_2019 0x142a16ab0: fAimStabilityHoldBreathSpeed. One definition, two functions: its dynamic initializer 0x142a16ab0 and its atexit
// destructor 0x142b933b0.
SettingT<GameSettingCollection> fAimStabilityHoldBreathSpeed("fAimStabilityHoldBreathSpeed", 1.33f);
}   // namespace f4m_142a16ab0

// @f4 0x142a16b10
// `dynamic initializer for 'fArmorBaseFactor''   combatformulas.cpp:1734
namespace f4m_142a16b20 {
// src: PC_PDB_2019 0x142a16b20: fArmorBaseFactor. One definition, two functions: its dynamic initializer 0x142a16b20 and its atexit
// destructor 0x142b933f0.
SettingT<GameSettingCollection> fArmorBaseFactor("fArmorBaseFactor", 0.02f);
}   // namespace f4m_142a16b20

// @f4 0x142a16b80
// `dynamic initializer for 'fArmorRatingBase''   combatformulas.cpp:1736
namespace f4m_142a16b90 {
// src: PC_PDB_2019 0x142a16b90: fArmorRatingBase. One definition, two functions: its dynamic initializer 0x142a16b90 and its atexit
// destructor 0x142b93430.
SettingT<GameSettingCollection> fArmorRatingBase("fArmorRatingBase", 1.0f);
}   // namespace f4m_142a16b90

// @f4 0x142a16bf0
// `dynamic initializer for 'fArmorRatingMax''   combatformulas.cpp:1735
namespace f4m_142a16c00 {
// src: PC_PDB_2019 0x142a16c00: fArmorRatingMax. One definition, two functions: its dynamic initializer 0x142a16c00 and its atexit
// destructor 0x142b93470.
SettingT<GameSettingCollection> fArmorRatingMax("fArmorRatingMax", 2.5f);
}   // namespace f4m_142a16c00

// @f4 0x142a16c60
// `dynamic initializer for 'fArmorRatingPCBase''   combatformulas.cpp:1738
namespace f4m_142a16c70 {
// src: PC_PDB_2019 0x142a16c70: fArmorRatingPCBase. One definition, two functions: its dynamic initializer 0x142a16c70 and its atexit
// destructor 0x142b934b0.
SettingT<GameSettingCollection> fArmorRatingPCBase("fArmorRatingPCBase", 1.0f);
}   // namespace f4m_142a16c70

// @f4 0x142a16cd0
// `dynamic initializer for 'fArmorRatingPCMax''   combatformulas.cpp:1737
namespace f4m_142a16ce0 {
// src: PC_PDB_2019 0x142a16ce0: fArmorRatingPCMax. One definition, two functions: its dynamic initializer 0x142a16ce0 and its atexit
// destructor 0x142b934f0.
SettingT<GameSettingCollection> fArmorRatingPCMax("fArmorRatingPCMax", 2.5f);
}   // namespace f4m_142a16ce0

// @f4 0x142a16d40
// `dynamic initializer for 'fArrowBounceBlockPercentage''   combatformulas.cpp:807
namespace f4m_142a16d50 {
// src: PC_PDB_2019 0x142a16d50: fArrowBounceBlockPercentage. One definition, two functions: its dynamic initializer 0x142a16d50 and its atexit
// destructor 0x142b93530.
SettingT<GameSettingCollection> fArrowBounceBlockPercentage("fArrowBounceBlockPercentage", 0.95f);
}   // namespace f4m_142a16d50

// @f4 0x142a16db0
// `dynamic initializer for 'fArrowBounceLinearSpeed''   combatformulas.cpp:806
namespace f4m_142a16dc0 {
// src: PC_PDB_2019 0x142a16dc0: fArrowBounceLinearSpeed. One definition, two functions: its dynamic initializer 0x142a16dc0 and its atexit
// destructor 0x142b93570.
SettingT<GameSettingCollection> fArrowBounceLinearSpeed("fArrowBounceLinearSpeed", 0.1f);
}   // namespace f4m_142a16dc0

// @f4 0x142a16e20
// `dynamic initializer for 'fArrowBounceRotateSpeed''   combatformulas.cpp:805
namespace f4m_142a16e30 {
// src: PC_PDB_2019 0x142a16e30: fArrowBounceRotateSpeed. One definition, two functions: its dynamic initializer 0x142a16e30 and its atexit
// destructor 0x142b935b0.
SettingT<GameSettingCollection> fArrowBounceRotateSpeed("fArrowBounceRotateSpeed", 7.5f);
}   // namespace f4m_142a16e30

// @f4 0x142a16e90
// `dynamic initializer for 'fArrowBowFastMult''   combatformulas.cpp:812
namespace f4m_142a16ea0 {
// src: PC_PDB_2019 0x142a16ea0: fArrowBowFastMult. One definition, two functions: its dynamic initializer 0x142a16ea0 and its atexit
// destructor 0x142b935f0.
SettingT<GameSettingCollection> fArrowBowFastMult("fArrowBowFastMult", 1.0f);
}   // namespace f4m_142a16ea0

// @f4 0x142a16f00
// `dynamic initializer for 'fArrowBowMinTime''   combatformulas.cpp:811
namespace f4m_142a16f10 {
// src: PC_PDB_2019 0x142a16f10: fArrowBowMinTime. One definition, two functions: its dynamic initializer 0x142a16f10 and its atexit
// destructor 0x142b93630.
SettingT<GameSettingCollection> fArrowBowMinTime("fArrowBowMinTime", 0.8f);
}   // namespace f4m_142a16f10

// @f4 0x142a16f70
// `dynamic initializer for 'fArrowBowSlowMult''   combatformulas.cpp:813
namespace f4m_142a16f80 {
// src: PC_PDB_2019 0x142a16f80: fArrowBowSlowMult. One definition, two functions: its dynamic initializer 0x142a16f80 and its atexit
// destructor 0x142b93670.
SettingT<GameSettingCollection> fArrowBowSlowMult("fArrowBowSlowMult", 0.5f);
}   // namespace f4m_142a16f80

// @f4 0x142a16fe0
// `dynamic initializer for 'fArrowFakeMass''   combatformulas.cpp:564
namespace f4m_142a16ff0 {
// src: PC_PDB_2019 0x142a16ff0: fArrowFakeMass. One definition, two functions: its dynamic initializer 0x142a16ff0 and its atexit
// destructor 0x142b936b0.
SettingT<GameSettingCollection> fArrowFakeMass("fArrowFakeMass", 0.25f);
}   // namespace f4m_142a16ff0

// @f4 0x142a17050
// `dynamic initializer for 'fArrowGravityBase''   combatformulas.cpp:808
namespace f4m_142a17060 {
// src: PC_PDB_2019 0x142a17060: fArrowGravityBase. One definition, two functions: its dynamic initializer 0x142a17060 and its atexit
// destructor 0x142b936f0.
SettingT<GameSettingCollection> fArrowGravityBase("fArrowGravityBase", 0.3f);
}   // namespace f4m_142a17060

// @f4 0x142a170c0
// `dynamic initializer for 'fArrowGravityMin''   combatformulas.cpp:810
namespace f4m_142a170d0 {
// src: PC_PDB_2019 0x142a170d0: fArrowGravityMin. One definition, two functions: its dynamic initializer 0x142a170d0 and its atexit
// destructor 0x142b93730.
SettingT<GameSettingCollection> fArrowGravityMin("fArrowGravityMin", 0.05f);
}   // namespace f4m_142a170d0

// @f4 0x142a17130
// `dynamic initializer for 'fArrowGravityMult''   combatformulas.cpp:809
namespace f4m_142a17140 {
// src: PC_PDB_2019 0x142a17140: fArrowGravityMult. One definition, two functions: its dynamic initializer 0x142a17140 and its atexit
// destructor 0x142b93770.
SettingT<GameSettingCollection> fArrowGravityMult("fArrowGravityMult", 0.002f);
}   // namespace f4m_142a17140

// @f4 0x142a171a0
// `dynamic initializer for 'fArrowMaxDistance''   combatformulas.cpp:577
namespace f4m_142a171b0 {
// src: PC_PDB_2019 0x142a171b0: fArrowMaxDistance. One definition, two functions: its dynamic initializer 0x142a171b0 and its atexit
// destructor 0x142b937b0.
SettingT<GameSettingCollection> fArrowMaxDistance("fArrowMaxDistance", 2000.0f);
}   // namespace f4m_142a171b0

// @f4 0x142a17210
// `dynamic initializer for 'fArrowMinBowVelocity''   combatformulas.cpp:817
namespace f4m_142a17220 {
// src: PC_PDB_2019 0x142a17220: fArrowMinBowVelocity. One definition, two functions: its dynamic initializer 0x142a17220 and its atexit
// destructor 0x142b937f0.
SettingT<GameSettingCollection> fArrowMinBowVelocity("fArrowMinBowVelocity", 0.7f);
}   // namespace f4m_142a17220

// @f4 0x142a17280
// `dynamic initializer for 'fArrowMinDistanceForTrails''   combatformulas.cpp:820
namespace f4m_142a17290 {
// src: PC_PDB_2019 0x142a17290: fArrowMinDistanceForTrails. One definition, two functions: its dynamic initializer 0x142a17290 and its atexit
// destructor 0x142b93830.
SettingT<GameSettingCollection> fArrowMinDistanceForTrails("fArrowMinDistanceForTrails", 300.0f);
}   // namespace f4m_142a17290

// @f4 0x142a172f0
// `dynamic initializer for 'fArrowMinPower''   combatformulas.cpp:815
namespace f4m_142a17300 {
// src: PC_PDB_2019 0x142a17300: fArrowMinPower. One definition, two functions: its dynamic initializer 0x142a17300 and its atexit
// destructor 0x142b93870.
SettingT<GameSettingCollection> fArrowMinPower("fArrowMinPower", 0.35f);
}   // namespace f4m_142a17300

// @f4 0x142a17360
// `dynamic initializer for 'fArrowMinSpeedForTrails''   combatformulas.cpp:819
namespace f4m_142a17370 {
// src: PC_PDB_2019 0x142a17370: fArrowMinSpeedForTrails. One definition, two functions: its dynamic initializer 0x142a17370 and its atexit
// destructor 0x142b938b0.
SettingT<GameSettingCollection> fArrowMinSpeedForTrails("fArrowMinSpeedForTrails", 1500.0f);
}   // namespace f4m_142a17370

// @f4 0x142a173d0
// `dynamic initializer for 'fArrowMinVelocity''   combatformulas.cpp:816
namespace f4m_142a173e0 {
// src: PC_PDB_2019 0x142a173e0: fArrowMinVelocity. One definition, two functions: its dynamic initializer 0x142a173e0 and its atexit
// destructor 0x142b938f0.
SettingT<GameSettingCollection> fArrowMinVelocity("fArrowMinVelocity", 0.2f);
}   // namespace f4m_142a173e0

// @f4 0x142a17440
// `dynamic initializer for 'fArrowOptimalDistance''   combatformulas.cpp:576
namespace f4m_142a17450 {
// src: PC_PDB_2019 0x142a17450: fArrowOptimalDistance. One definition, two functions: its dynamic initializer 0x142a17450 and its atexit
// destructor 0x142b93930.
SettingT<GameSettingCollection> fArrowOptimalDistance("fArrowOptimalDistance", 1000.0f);
}   // namespace f4m_142a17450

// @f4 0x142a174b0
// `dynamic initializer for 'fArrowSpeedMult''   combatformulas.cpp:803
namespace f4m_142a174c0 {
// src: PC_PDB_2019 0x142a174c0: fArrowSpeedMult. One definition, two functions: its dynamic initializer 0x142a174c0 and its atexit
// destructor 0x142b93970.
SettingT<GameSettingCollection> fArrowSpeedMult("fArrowSpeedMult", 1500.0f);
}   // namespace f4m_142a174c0

// @f4 0x142a17520
// `dynamic initializer for 'fArrowWeakGravity''   combatformulas.cpp:818
namespace f4m_142a17530 {
// src: PC_PDB_2019 0x142a17530: fArrowWeakGravity. One definition, two functions: its dynamic initializer 0x142a17530 and its atexit
// destructor 0x142b939b0.
SettingT<GameSettingCollection> fArrowWeakGravity("fArrowWeakGravity", 1.75f);
}   // namespace f4m_142a17530

// @f4 0x142a17590
// `dynamic initializer for 'fAutoAimMaxDegrees3rdPerson''   combatformulas.cpp:282
namespace f4m_142a175a0 {
// src: PC_PDB_2019 0x142a175a0: fAutoAimMaxDegrees3rdPerson. One definition, two functions: its dynamic initializer 0x142a175a0 and its atexit
// destructor 0x142b939f0.
SettingT<GameSettingCollection> fAutoAimMaxDegrees3rdPerson("fAutoAimMaxDegrees3rdPerson", 1.5f);
}   // namespace f4m_142a175a0

// @f4 0x142a17600
// `dynamic initializer for 'fAutoAimMaxDegrees''   combatformulas.cpp:281
namespace f4m_142a17610 {
// src: PC_PDB_2019 0x142a17610: fAutoAimMaxDegrees. One definition, two functions: its dynamic initializer 0x142a17610 and its atexit
// destructor 0x142b93a30.
SettingT<GameSettingCollection> fAutoAimMaxDegrees("fAutoAimMaxDegrees", 1.2f);
}   // namespace f4m_142a17610

// @f4 0x142a17670
// `dynamic initializer for 'fAutoAimMaxDegreesMelee''   combatformulas.cpp:284
namespace f4m_142a17680 {
// src: PC_PDB_2019 0x142a17680: fAutoAimMaxDegreesMelee. One definition, two functions: its dynamic initializer 0x142a17680 and its atexit
// destructor 0x142b93a70.
SettingT<GameSettingCollection> fAutoAimMaxDegreesMelee("fAutoAimMaxDegreesMelee", 90.0f);
}   // namespace f4m_142a17680

// @f4 0x142a176e0
// `dynamic initializer for 'fAutoAimMaxDegreesVATS''   combatformulas.cpp:283
namespace f4m_142a176f0 {
// src: PC_PDB_2019 0x142a176f0: fAutoAimMaxDegreesVATS. One definition, two functions: its dynamic initializer 0x142a176f0 and its atexit
// destructor 0x142b93ab0.
SettingT<GameSettingCollection> fAutoAimMaxDegreesVATS("fAutoAimMaxDegreesVATS", 15.0f);
}   // namespace f4m_142a176f0

// @f4 0x142a17750
// `dynamic initializer for 'fAutoAimMaxDistance''   combatformulas.cpp:277
namespace f4m_142a17760 {
// src: PC_PDB_2019 0x142a17760: fAutoAimMaxDistance. One definition, two functions: its dynamic initializer 0x142a17760 and its atexit
// destructor 0x142b93af0.
SettingT<GameSettingCollection> fAutoAimMaxDistance("fAutoAimMaxDistance", 2500.0f);
}   // namespace f4m_142a17760

// @f4 0x142a177c0
// `dynamic initializer for 'fAutoAimScreenPercentage''   combatformulas.cpp:279
namespace f4m_142a177d0 {
// src: PC_PDB_2019 0x142a177d0: fAutoAimScreenPercentage. One definition, two functions: its dynamic initializer 0x142a177d0 and its atexit
// destructor 0x142b93b30.
SettingT<GameSettingCollection> fAutoAimScreenPercentage("fAutoAimScreenPercentage", 7.0f);
}   // namespace f4m_142a177d0

// @f4 0x142a17830
// `dynamic initializer for 'fAutoAimScreenPercentageOverride''   combatformulas.cpp:280
namespace f4m_142a17840 {
// src: PC_PDB_2019 0x142a17840: fAutoAimScreenPercentageOverride. One definition, two functions: its dynamic initializer 0x142a17840 and its atexit
// destructor 0x142b93b70.
SettingT<GameSettingCollection> fAutoAimScreenPercentageOverride("fAutoAimScreenPercentageOverride", 50.0f);
}   // namespace f4m_142a17840

// @f4 0x142a178a0
// `dynamic initializer for 'fAutoAimSightedMaxDistance''   combatformulas.cpp:278
namespace f4m_142a178b0 {
// src: PC_PDB_2019 0x142a178b0: fAutoAimSightedMaxDistance. One definition, two functions: its dynamic initializer 0x142a178b0 and its atexit
// destructor 0x142b93bb0.
SettingT<GameSettingCollection> fAutoAimSightedMaxDistance("fAutoAimSightedMaxDistance", 6000.0f);
}   // namespace f4m_142a178b0

// @f4 0x142a17910
// `dynamic initializer for 'fAutomaticWeaponBurstCooldownTime''   combatformulas.cpp:769
namespace f4m_142a17920 {
// src: PC_PDB_2019 0x142a17920: fAutomaticWeaponBurstCooldownTime. One definition, two functions: its dynamic initializer 0x142a17920 and its atexit
// destructor 0x142b93bf0.
SettingT<GameSettingCollection> fAutomaticWeaponBurstCooldownTime("fAutomaticWeaponBurstCooldownTime", 1.0f);
}   // namespace f4m_142a17920

// @f4 0x142a17980
// `dynamic initializer for 'fAutomaticWeaponBurstFireTime''   combatformulas.cpp:768
namespace f4m_142a17990 {
// src: PC_PDB_2019 0x142a17990: fAutomaticWeaponBurstFireTime. One definition, two functions: its dynamic initializer 0x142a17990 and its atexit
// destructor 0x142b93c30.
SettingT<GameSettingCollection> fAutomaticWeaponBurstFireTime("fAutomaticWeaponBurstFireTime", 1.0f);
}   // namespace f4m_142a17990

// @f4 0x142a179f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a17a00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a17a00

// @f4 0x142a17a10
// `dynamic initializer for 'fBeamWidthDefault''   combatformulas.cpp:680
namespace f4m_142a17a20 {
// src: PC_PDB_2019 0x142a17a20: fBeamWidthDefault. One definition, two functions: its dynamic initializer 0x142a17a20 and its atexit
// destructor 0x142b93c70.
SettingT<GameSettingCollection> fBeamWidthDefault("fBeamWidthDefault", 5.0f);
}   // namespace f4m_142a17a20

// @f4 0x142a17a80
// `dynamic initializer for 'fBlockAmountHandToHandMult''   combatformulas.cpp:781
namespace f4m_142a17a90 {
// src: PC_PDB_2019 0x142a17a90: fBlockAmountHandToHandMult. One definition, two functions: its dynamic initializer 0x142a17a90 and its atexit
// destructor 0x142b93cb0.
SettingT<GameSettingCollection> fBlockAmountHandToHandMult("fBlockAmountHandToHandMult", 0.25f);
}   // namespace f4m_142a17a90

// @f4 0x142a17af0
// `dynamic initializer for 'fBlockAmountWeaponMult''   combatformulas.cpp:780
namespace f4m_142a17b00 {
// src: PC_PDB_2019 0x142a17b00: fBlockAmountWeaponMult. One definition, two functions: its dynamic initializer 0x142a17b00 and its atexit
// destructor 0x142b93cf0.
SettingT<GameSettingCollection> fBlockAmountWeaponMult("fBlockAmountWeaponMult", 0.5f);
}   // namespace f4m_142a17b00

// @f4 0x142a17b60
// `dynamic initializer for 'fBlockMax''   combatformulas.cpp:779
namespace f4m_142a17b70 {
// src: PC_PDB_2019 0x142a17b70: fBlockMax. One definition, two functions: its dynamic initializer 0x142a17b70 and its atexit
// destructor 0x142b93d30.
SettingT<GameSettingCollection> fBlockMax("fBlockMax", 0.75f);
}   // namespace f4m_142a17b70

// @f4 0x142a17bd0
// `dynamic initializer for 'fBlockPowerAttackMult''   combatformulas.cpp:1763
namespace f4m_142a17be0 {
// src: PC_PDB_2019 0x142a17be0: fBlockPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a17be0 and its atexit
// destructor 0x142b93d70.
SettingT<GameSettingCollection> fBlockPowerAttackMult("fBlockPowerAttackMult", 0.75f);
}   // namespace f4m_142a17be0

// @f4 0x142a17c40
// `dynamic initializer for 'fBlockScoreNoShieldMult''   combatformulas.cpp:480
namespace f4m_142a17c50 {
// src: PC_PDB_2019 0x142a17c50: fBlockScoreNoShieldMult. One definition, two functions: its dynamic initializer 0x142a17c50 and its atexit
// destructor 0x142b93db0.
SettingT<GameSettingCollection> fBlockScoreNoShieldMult("fBlockScoreNoShieldMult", 0.5f);
}   // namespace f4m_142a17c50

// @f4 0x142a17cb0
// `dynamic initializer for 'fBlockSkillBase''   combatformulas.cpp:777
namespace f4m_142a17cc0 {
// src: PC_PDB_2019 0x142a17cc0: fBlockSkillBase. One definition, two functions: its dynamic initializer 0x142a17cc0 and its atexit
// destructor 0x142b93df0.
SettingT<GameSettingCollection> fBlockSkillBase("fBlockSkillBase", 0.0f);
}   // namespace f4m_142a17cc0

// @f4 0x142a17d20
// `dynamic initializer for 'fBlockSkillMult''   combatformulas.cpp:778
namespace f4m_142a17d30 {
// src: PC_PDB_2019 0x142a17d30: fBlockSkillMult. One definition, two functions: its dynamic initializer 0x142a17d30 and its atexit
// destructor 0x142b93e30.
SettingT<GameSettingCollection> fBlockSkillMult("fBlockSkillMult", 1.0f);
}   // namespace f4m_142a17d30

// @f4 0x142a17d90
// `dynamic initializer for 'fBlockWeaponBase''   combatformulas.cpp:1761
namespace f4m_142a17da0 {
// src: PC_PDB_2019 0x142a17da0: fBlockWeaponBase. One definition, two functions: its dynamic initializer 0x142a17da0 and its atexit
// destructor 0x142b93e70.
SettingT<GameSettingCollection> fBlockWeaponBase("fBlockWeaponBase", 0.05f);
}   // namespace f4m_142a17da0

// @f4 0x142a17e00
// `dynamic initializer for 'fBlockWeaponScaling''   combatformulas.cpp:1762
namespace f4m_142a17e10 {
// src: PC_PDB_2019 0x142a17e10: fBlockWeaponScaling. One definition, two functions: its dynamic initializer 0x142a17e10 and its atexit
// destructor 0x142b93eb0.
SettingT<GameSettingCollection> fBlockWeaponScaling("fBlockWeaponScaling", 0.05f);
}   // namespace f4m_142a17e10

// @f4 0x142a17e70
// `dynamic initializer for 'fBloodSplatterCountBase''   combatformulas.cpp:717
namespace f4m_142a17e80 {
// src: PC_PDB_2019 0x142a17e80: fBloodSplatterCountBase. One definition, two functions: its dynamic initializer 0x142a17e80 and its atexit
// destructor 0x142b93ef0.
SettingT<GameSettingCollection> fBloodSplatterCountBase("fBloodSplatterCountBase", 2.0f);
}   // namespace f4m_142a17e80

// @f4 0x142a17ee0
// `dynamic initializer for 'fBloodSplatterCountDamageBase''   combatformulas.cpp:718
namespace f4m_142a17ef0 {
// src: PC_PDB_2019 0x142a17ef0: fBloodSplatterCountDamageBase. One definition, two functions: its dynamic initializer 0x142a17ef0 and its atexit
// destructor 0x142b93f30.
SettingT<GameSettingCollection> fBloodSplatterCountDamageBase("fBloodSplatterCountDamageBase", 0.0f);
}   // namespace f4m_142a17ef0

// @f4 0x142a17f50
// `dynamic initializer for 'fBloodSplatterCountDamageMult''   combatformulas.cpp:719
namespace f4m_142a17f60 {
// src: PC_PDB_2019 0x142a17f60: fBloodSplatterCountDamageMult. One definition, two functions: its dynamic initializer 0x142a17f60 and its atexit
// destructor 0x142b93f70.
SettingT<GameSettingCollection> fBloodSplatterCountDamageMult("fBloodSplatterCountDamageMult", 0.1f);
}   // namespace f4m_142a17f60

// @f4 0x142a17fc0
// `dynamic initializer for 'fBloodSplatterCountRandomMargin''   combatformulas.cpp:720
namespace f4m_142a17fd0 {
// src: PC_PDB_2019 0x142a17fd0: fBloodSplatterCountRandomMargin. One definition, two functions: its dynamic initializer 0x142a17fd0 and its atexit
// destructor 0x142b93fb0.
SettingT<GameSettingCollection> fBloodSplatterCountRandomMargin("fBloodSplatterCountRandomMargin", 1.0f);
}   // namespace f4m_142a17fd0

// @f4 0x142a18030
// `dynamic initializer for 'fBloodSplatterDuration''   combatformulas.cpp:693
namespace f4m_142a18040 {
// src: PC_PDB_2019 0x142a18040: fBloodSplatterDuration. One definition, two functions: its dynamic initializer 0x142a18040 and its atexit
// destructor 0x142b93ff0.
SettingT<GameSettingCollection> fBloodSplatterDuration("fBloodSplatterDuration", 5.0f);
}   // namespace f4m_142a18040

// @f4 0x142a180a0
// `dynamic initializer for 'fBloodSplatterFadeStart''   combatformulas.cpp:694
namespace f4m_142a180b0 {
// src: PC_PDB_2019 0x142a180b0: fBloodSplatterFadeStart. One definition, two functions: its dynamic initializer 0x142a180b0 and its atexit
// destructor 0x142b94030.
SettingT<GameSettingCollection> fBloodSplatterFadeStart("fBloodSplatterFadeStart", 0.8f);
}   // namespace f4m_142a180b0

// @f4 0x142a18110
// `dynamic initializer for 'fBloodSplatterFlareMult''   combatformulas.cpp:704
namespace f4m_142a18120 {
// src: PC_PDB_2019 0x142a18120: fBloodSplatterFlareMult. One definition, two functions: its dynamic initializer 0x142a18120 and its atexit
// destructor 0x142b94070.
SettingT<GameSettingCollection> fBloodSplatterFlareMult("fBloodSplatterFlareMult", 1.0f);
}   // namespace f4m_142a18120

// @f4 0x142a18180
// `dynamic initializer for 'fBloodSplatterFlareOffsetScale''   combatformulas.cpp:702
namespace f4m_142a18190 {
// src: PC_PDB_2019 0x142a18190: fBloodSplatterFlareOffsetScale. One definition, two functions: its dynamic initializer 0x142a18190 and its atexit
// destructor 0x142b940b0.
SettingT<GameSettingCollection> fBloodSplatterFlareOffsetScale("fBloodSplatterFlareOffsetScale", 0.43f);
}   // namespace f4m_142a18190

// @f4 0x142a181f0
// `dynamic initializer for 'fBloodSplatterFlareSize''   combatformulas.cpp:703
namespace f4m_142a18200 {
// src: PC_PDB_2019 0x142a18200: fBloodSplatterFlareSize. One definition, two functions: its dynamic initializer 0x142a18200 and its atexit
// destructor 0x142b940f0.
SettingT<GameSettingCollection> fBloodSplatterFlareSize("fBloodSplatterFlareSize", 0.065f);
}   // namespace f4m_142a18200

// @f4 0x142a18260
// `dynamic initializer for 'fBloodSplatterMaxOpacity2''   combatformulas.cpp:700
namespace f4m_142a18270 {
// src: PC_PDB_2019 0x142a18270: fBloodSplatterMaxOpacity2. One definition, two functions: its dynamic initializer 0x142a18270 and its atexit
// destructor 0x142b94130.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity2("fBloodSplatterMaxOpacity2", 1.0f);
}   // namespace f4m_142a18270

// @f4 0x142a182d0
// `dynamic initializer for 'fBloodSplatterMaxOpacity''   combatformulas.cpp:698
namespace f4m_142a182e0 {
// src: PC_PDB_2019 0x142a182e0: fBloodSplatterMaxOpacity. One definition, two functions: its dynamic initializer 0x142a182e0 and its atexit
// destructor 0x142b94170.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity("fBloodSplatterMaxOpacity", 1.0f);
}   // namespace f4m_142a182e0

// @f4 0x142a18340
// `dynamic initializer for 'fBloodSplatterMaxSize''   combatformulas.cpp:696
namespace f4m_142a18350 {
// src: PC_PDB_2019 0x142a18350: fBloodSplatterMaxSize. One definition, two functions: its dynamic initializer 0x142a18350 and its atexit
// destructor 0x142b941b0.
SettingT<GameSettingCollection> fBloodSplatterMaxSize("fBloodSplatterMaxSize", 0.125f);
}   // namespace f4m_142a18350

// @f4 0x142a183b0
// `dynamic initializer for 'fBloodSplatterMinOpacity2''   combatformulas.cpp:699
namespace f4m_142a183c0 {
// src: PC_PDB_2019 0x142a183c0: fBloodSplatterMinOpacity2. One definition, two functions: its dynamic initializer 0x142a183c0 and its atexit
// destructor 0x142b941f0.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity2("fBloodSplatterMinOpacity2", 0.1f);
}   // namespace f4m_142a183c0

// @f4 0x142a18420
// `dynamic initializer for 'fBloodSplatterMinOpacity''   combatformulas.cpp:697
namespace f4m_142a18430 {
// src: PC_PDB_2019 0x142a18430: fBloodSplatterMinOpacity. One definition, two functions: its dynamic initializer 0x142a18430 and its atexit
// destructor 0x142b94230.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity("fBloodSplatterMinOpacity", 0.1f);
}   // namespace f4m_142a18430

// @f4 0x142a18490
// `dynamic initializer for 'fBloodSplatterMinSize''   combatformulas.cpp:695
namespace f4m_142a184a0 {
// src: PC_PDB_2019 0x142a184a0: fBloodSplatterMinSize. One definition, two functions: its dynamic initializer 0x142a184a0 and its atexit
// destructor 0x142b94270.
SettingT<GameSettingCollection> fBloodSplatterMinSize("fBloodSplatterMinSize", 0.025f);
}   // namespace f4m_142a184a0

// @f4 0x142a18500
// `dynamic initializer for 'fBloodSplatterOpacityChance''   combatformulas.cpp:701
namespace f4m_142a18510 {
// src: PC_PDB_2019 0x142a18510: fBloodSplatterOpacityChance. One definition, two functions: its dynamic initializer 0x142a18510 and its atexit
// destructor 0x142b942b0.
SettingT<GameSettingCollection> fBloodSplatterOpacityChance("fBloodSplatterOpacityChance", 0.8f);
}   // namespace f4m_142a18510

// @f4 0x142a18570
// `dynamic initializer for 'fBowDrawTime''   combatformulas.cpp:814
namespace f4m_142a18580 {
// src: PC_PDB_2019 0x142a18580: fBowDrawTime. One definition, two functions: its dynamic initializer 0x142a18580 and its atexit
// destructor 0x142b942f0.
SettingT<GameSettingCollection> fBowDrawTime("fBowDrawTime", 1.6667f);
}   // namespace f4m_142a18580

// @f4 0x142a185e0
// `dynamic initializer for 'fCheckPositionFallDistance''   combatformulas.cpp:663
namespace f4m_142a185f0 {
// src: PC_PDB_2019 0x142a185f0: fCheckPositionFallDistance. One definition, two functions: its dynamic initializer 0x142a185f0 and its atexit
// destructor 0x142b94330.
SettingT<GameSettingCollection> fCheckPositionFallDistance("fCheckPositionFallDistance", 72.0f);
}   // namespace f4m_142a185f0

// @f4 0x142a18650
// `dynamic initializer for 'fCombatAbsoluteMaxRangeMult''   combatformulas.cpp:158
namespace f4m_142a18660 {
// src: PC_PDB_2019 0x142a18660: fCombatAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18660 and its atexit
// destructor 0x142b94370.
SettingT<GameSettingCollection> fCombatAbsoluteMaxRangeMult("fCombatAbsoluteMaxRangeMult", 1.5f);
}   // namespace f4m_142a18660

// @f4 0x142a186c0
// `dynamic initializer for 'fCombatAccuracyBlindFireMult''   combatformulas.cpp:486
namespace f4m_142a186d0 {
// src: PC_PDB_2019 0x142a186d0: fCombatAccuracyBlindFireMult. One definition, two functions: its dynamic initializer 0x142a186d0 and its atexit
// destructor 0x142b943b0.
SettingT<GameSettingCollection> fCombatAccuracyBlindFireMult("fCombatAccuracyBlindFireMult", 0.25f);
}   // namespace f4m_142a186d0

// @f4 0x142a18730
// `dynamic initializer for 'fCombatAccuracyGroupMultMax''   combatformulas.cpp:485
namespace f4m_142a18740 {
// src: PC_PDB_2019 0x142a18740: fCombatAccuracyGroupMultMax. One definition, two functions: its dynamic initializer 0x142a18740 and its atexit
// destructor 0x142b943f0.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMax("fCombatAccuracyGroupMultMax", 1.0f);
}   // namespace f4m_142a18740

// @f4 0x142a187a0
// `dynamic initializer for 'fCombatAccuracyGroupMultMin''   combatformulas.cpp:484
namespace f4m_142a187b0 {
// src: PC_PDB_2019 0x142a187b0: fCombatAccuracyGroupMultMin. One definition, two functions: its dynamic initializer 0x142a187b0 and its atexit
// destructor 0x142b94430.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMin("fCombatAccuracyGroupMultMin", 1.0f);
}   // namespace f4m_142a187b0

// @f4 0x142a18810
// `dynamic initializer for 'fCombatAccuracyTargetLostMult''   combatformulas.cpp:487
namespace f4m_142a18820 {
// src: PC_PDB_2019 0x142a18820: fCombatAccuracyTargetLostMult. One definition, two functions: its dynamic initializer 0x142a18820 and its atexit
// destructor 0x142b94470.
SettingT<GameSettingCollection> fCombatAccuracyTargetLostMult("fCombatAccuracyTargetLostMult", 0.0f);
}   // namespace f4m_142a18820

// @f4 0x142a18880
// `dynamic initializer for 'fCombatActiveCombatantAttackRangeDistance''   combatformulas.cpp:98
namespace f4m_142a18890 {
// src: PC_PDB_2019 0x142a18890: fCombatActiveCombatantAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a18890 and its atexit
// destructor 0x142b944b0.
SettingT<GameSettingCollection> fCombatActiveCombatantAttackRangeDistance("fCombatActiveCombatantAttackRangeDistance", 512.0f);
}   // namespace f4m_142a18890

// @f4 0x142a188f0
// `dynamic initializer for 'fCombatActiveCombatantLastSeenTime''   combatformulas.cpp:97
namespace f4m_142a18900 {
// src: PC_PDB_2019 0x142a18900: fCombatActiveCombatantLastSeenTime. One definition, two functions: its dynamic initializer 0x142a18900 and its atexit
// destructor 0x142b944f0.
SettingT<GameSettingCollection> fCombatActiveCombatantLastSeenTime("fCombatActiveCombatantLastSeenTime", 5.0f);
}   // namespace f4m_142a18900

// @f4 0x142a18960
// `dynamic initializer for 'fCombatAdvanceNormalAttackChance''   combatformulas.cpp:504
namespace f4m_142a18970 {
// src: PC_PDB_2019 0x142a18970: fCombatAdvanceNormalAttackChance. One definition, two functions: its dynamic initializer 0x142a18970 and its atexit
// destructor 0x142b94530.
SettingT<GameSettingCollection> fCombatAdvanceNormalAttackChance("fCombatAdvanceNormalAttackChance", 0.0f);
}   // namespace f4m_142a18970

// @f4 0x142a189d0
// `dynamic initializer for 'fCombatAttacksPerSecondMin''   combatformulas.cpp:884
namespace f4m_142a189e0 {
// src: PC_PDB_2019 0x142a189e0: fCombatAttacksPerSecondMin. One definition, two functions: its dynamic initializer 0x142a189e0 and its atexit
// destructor 0x142b94570.
SettingT<GameSettingCollection> fCombatAttacksPerSecondMin("fCombatAttacksPerSecondMin", 0.001f);
}   // namespace f4m_142a189e0

// @f4 0x142a18a40
// `dynamic initializer for 'fCombatAvoidThreatsChance''   combatformulas.cpp:111
namespace f4m_142a18a50 {
// src: PC_PDB_2019 0x142a18a50: fCombatAvoidThreatsChance. One definition, two functions: its dynamic initializer 0x142a18a50 and its atexit
// destructor 0x142b945b0.
SettingT<GameSettingCollection> fCombatAvoidThreatsChance("fCombatAvoidThreatsChance", 0.5f);
}   // namespace f4m_142a18a50

// @f4 0x142a18ab0
// `dynamic initializer for 'fCombatBashReach''   combatformulas.cpp:357
namespace f4m_142a18ac0 {
// src: PC_PDB_2019 0x142a18ac0: fCombatBashReach. One definition, two functions: its dynamic initializer 0x142a18ac0 and its atexit
// destructor 0x142b945f0.
SettingT<GameSettingCollection> fCombatBashReach("fCombatBashReach", 128.0f);
}   // namespace f4m_142a18ac0

// @f4 0x142a18b20
// `dynamic initializer for 'fCombatBetweenAdvanceTimer''   combatformulas.cpp:506
namespace f4m_142a18b30 {
// src: PC_PDB_2019 0x142a18b30: fCombatBetweenAdvanceTimer. One definition, two functions: its dynamic initializer 0x142a18b30 and its atexit
// destructor 0x142b94630.
SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer("fCombatBetweenAdvanceTimer", 2.0f);
}   // namespace f4m_142a18b30

// @f4 0x142a18b90
// `dynamic initializer for 'fCombatBoundWeaponDPSBonus''   combatformulas.cpp:883
namespace f4m_142a18ba0 {
// src: PC_PDB_2019 0x142a18ba0: fCombatBoundWeaponDPSBonus. One definition, two functions: its dynamic initializer 0x142a18ba0 and its atexit
// destructor 0x142b94670.
SettingT<GameSettingCollection> fCombatBoundWeaponDPSBonus("fCombatBoundWeaponDPSBonus", 100000.0f);
}   // namespace f4m_142a18ba0

// @f4 0x142a18c00
// `dynamic initializer for 'fCombatBuffMaxTimer''   combatformulas.cpp:643
namespace f4m_142a18c10 {
// src: PC_PDB_2019 0x142a18c10: fCombatBuffMaxTimer. One definition, two functions: its dynamic initializer 0x142a18c10 and its atexit
// destructor 0x142b946b0.
SettingT<GameSettingCollection> fCombatBuffMaxTimer("fCombatBuffMaxTimer", 6.0f);
}   // namespace f4m_142a18c10

// @f4 0x142a18c70
// `dynamic initializer for 'fCombatBuffStandoffTimer''   combatformulas.cpp:642
namespace f4m_142a18c80 {
// src: PC_PDB_2019 0x142a18c80: fCombatBuffStandoffTimer. One definition, two functions: its dynamic initializer 0x142a18c80 and its atexit
// destructor 0x142b946f0.
SettingT<GameSettingCollection> fCombatBuffStandoffTimer("fCombatBuffStandoffTimer", 3.0f);
}   // namespace f4m_142a18c80

// @f4 0x142a18ce0
// `dynamic initializer for 'fCombatClusterUpdateTime''   combatformulas.cpp:248
namespace f4m_142a18cf0 {
// src: PC_PDB_2019 0x142a18cf0: fCombatClusterUpdateTime. One definition, two functions: its dynamic initializer 0x142a18cf0 and its atexit
// destructor 0x142b94730.
SettingT<GameSettingCollection> fCombatClusterUpdateTime("fCombatClusterUpdateTime", 1.0f);
}   // namespace f4m_142a18cf0

// @f4 0x142a18d50
// `dynamic initializer for 'fCombatCollectAlliesTimer''   combatformulas.cpp:638
namespace f4m_142a18d60 {
// src: PC_PDB_2019 0x142a18d60: fCombatCollectAlliesTimer. One definition, two functions: its dynamic initializer 0x142a18d60 and its atexit
// destructor 0x142b94770.
SettingT<GameSettingCollection> fCombatCollectAlliesTimer("fCombatCollectAlliesTimer", 1.0f);
}   // namespace f4m_142a18d60

// @f4 0x142a18dc0
// `dynamic initializer for 'fCombatConfidenceModifierMax''   combatformulas.cpp:259
namespace f4m_142a18dd0 {
// src: PC_PDB_2019 0x142a18dd0: fCombatConfidenceModifierMax. One definition, two functions: its dynamic initializer 0x142a18dd0 and its atexit
// destructor 0x142b947b0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMax("fCombatConfidenceModifierMax", 0.5f);
}   // namespace f4m_142a18dd0

// @f4 0x142a18e30
// `dynamic initializer for 'fCombatConfidenceModifierMin''   combatformulas.cpp:258
namespace f4m_142a18e40 {
// src: PC_PDB_2019 0x142a18e40: fCombatConfidenceModifierMin. One definition, two functions: its dynamic initializer 0x142a18e40 and its atexit
// destructor 0x142b947f0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMin("fCombatConfidenceModifierMin", -0.5f);
}   // namespace f4m_142a18e40

// @f4 0x142a18ea0
// `dynamic initializer for 'fCombatCoverMaxRangeMult''   combatformulas.cpp:161
namespace f4m_142a18eb0 {
// src: PC_PDB_2019 0x142a18eb0: fCombatCoverMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18eb0 and its atexit
// destructor 0x142b94830.
SettingT<GameSettingCollection> fCombatCoverMaxRangeMult("fCombatCoverMaxRangeMult", 1.5f);
}   // namespace f4m_142a18eb0

// @f4 0x142a18f10
// `dynamic initializer for 'fCombatCurrentWeaponAbsoluteMaxRangeMult''   combatformulas.cpp:159
namespace f4m_142a18f20 {
// src: PC_PDB_2019 0x142a18f20: fCombatCurrentWeaponAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18f20 and its atexit
// destructor 0x142b94870.
SettingT<GameSettingCollection> fCombatCurrentWeaponAbsoluteMaxRangeMult("fCombatCurrentWeaponAbsoluteMaxRangeMult", 1.5f);
}   // namespace f4m_142a18f20

// @f4 0x142a18f80
// `dynamic initializer for 'fCombatDamageBonusMeleeSneakingMult''   combatformulas.cpp:728
namespace f4m_142a18f90 {
// src: PC_PDB_2019 0x142a18f90: fCombatDamageBonusMeleeSneakingMult. One definition, two functions: its dynamic initializer 0x142a18f90 and its atexit
// destructor 0x142b948b0.
SettingT<GameSettingCollection> fCombatDamageBonusMeleeSneakingMult("fCombatDamageBonusMeleeSneakingMult", 5.0f);
}   // namespace f4m_142a18f90

// @f4 0x142a18ff0
// `dynamic initializer for 'fCombatDamageBonusSneakingMult''   combatformulas.cpp:727
namespace f4m_142a19000 {
// src: PC_PDB_2019 0x142a19000: fCombatDamageBonusSneakingMult. One definition, two functions: its dynamic initializer 0x142a19000 and its atexit
// destructor 0x142b948f0.
SettingT<GameSettingCollection> fCombatDamageBonusSneakingMult("fCombatDamageBonusSneakingMult", 1.0f);
}   // namespace f4m_142a19000

// @f4 0x142a19060
// `dynamic initializer for 'fCombatDamageMeleeCrippledMultipleMult''   combatformulas.cpp:731
namespace f4m_142a19070 {
// src: PC_PDB_2019 0x142a19070: fCombatDamageMeleeCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x142a19070 and its atexit
// destructor 0x142b94930.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledMultipleMult("fCombatDamageMeleeCrippledMultipleMult", 0.33f);
}   // namespace f4m_142a19070

// @f4 0x142a190d0
// `dynamic initializer for 'fCombatDamageMeleeCrippledSingleMult''   combatformulas.cpp:730
namespace f4m_142a190e0 {
// src: PC_PDB_2019 0x142a190e0: fCombatDamageMeleeCrippledSingleMult. One definition, two functions: its dynamic initializer 0x142a190e0 and its atexit
// destructor 0x142b94970.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledSingleMult("fCombatDamageMeleeCrippledSingleMult", 0.67f);
}   // namespace f4m_142a190e0

// @f4 0x142a19140
// `dynamic initializer for 'fCombatDamageScale''   combatformulas.cpp:842
namespace f4m_142a19150 {
// src: PC_PDB_2019 0x142a19150: fCombatDamageScale. One definition, two functions: its dynamic initializer 0x142a19150 and its atexit
// destructor 0x142b949b0.
SettingT<GameSettingCollection> fCombatDamageScale("fCombatDamageScale", 0.5f);
}   // namespace f4m_142a19150

// @f4 0x142a191b0
// `dynamic initializer for 'fCombatDeadActorHitConeMult''   combatformulas.cpp:494
namespace f4m_142a191c0 {
// src: PC_PDB_2019 0x142a191c0: fCombatDeadActorHitConeMult. One definition, two functions: its dynamic initializer 0x142a191c0 and its atexit
// destructor 0x142b949f0.
SettingT<GameSettingCollection> fCombatDeadActorHitConeMult("fCombatDeadActorHitConeMult", 2.0f);
}   // namespace f4m_142a191c0

// @f4 0x142a19220
// `dynamic initializer for 'fCombatDetectionDialogueGlobalElapsedTime''   combatformulas.cpp:217
namespace f4m_142a19230 {
// src: PC_PDB_2019 0x142a19230: fCombatDetectionDialogueGlobalElapsedTime. One definition, two functions: its dynamic initializer 0x142a19230 and its atexit
// destructor 0x142b94a30.
SettingT<GameSettingCollection> fCombatDetectionDialogueGlobalElapsedTime("fCombatDetectionDialogueGlobalElapsedTime", 1.0f);
}   // namespace f4m_142a19230

// @f4 0x142a19290
// `dynamic initializer for 'fCombatDetectionDialogueIdleMaxElapsedTime''   combatformulas.cpp:216
namespace f4m_142a192a0 {
// src: PC_PDB_2019 0x142a192a0: fCombatDetectionDialogueIdleMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a192a0 and its atexit
// destructor 0x142b94a70.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMaxElapsedTime("fCombatDetectionDialogueIdleMaxElapsedTime", 10.0f);
}   // namespace f4m_142a192a0

// @f4 0x142a19300
// `dynamic initializer for 'fCombatDetectionDialogueIdleMinElapsedTime''   combatformulas.cpp:215
namespace f4m_142a19310 {
// src: PC_PDB_2019 0x142a19310: fCombatDetectionDialogueIdleMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19310 and its atexit
// destructor 0x142b94ab0.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMinElapsedTime("fCombatDetectionDialogueIdleMinElapsedTime", 3.0f);
}   // namespace f4m_142a19310

// @f4 0x142a19370
// `dynamic initializer for 'fCombatDetectionDialogueLostAttackMinElapsedTime''   combatformulas.cpp:218
namespace f4m_142a19380 {
// src: PC_PDB_2019 0x142a19380: fCombatDetectionDialogueLostAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19380 and its atexit
// destructor 0x142b94af0.
SettingT<GameSettingCollection> fCombatDetectionDialogueLostAttackMinElapsedTime("fCombatDetectionDialogueLostAttackMinElapsedTime", 5.0f);
}   // namespace f4m_142a19380

// @f4 0x142a193e0
// `dynamic initializer for 'fCombatDetectionDialogueMaxElapsedTime''   combatformulas.cpp:214
namespace f4m_142a193f0 {
// src: PC_PDB_2019 0x142a193f0: fCombatDetectionDialogueMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a193f0 and its atexit
// destructor 0x142b94b30.
SettingT<GameSettingCollection> fCombatDetectionDialogueMaxElapsedTime("fCombatDetectionDialogueMaxElapsedTime", 3.0f);
}   // namespace f4m_142a193f0

// @f4 0x142a19450
// `dynamic initializer for 'fCombatDetectionDialogueMinElapsedTime''   combatformulas.cpp:213
namespace f4m_142a19460 {
// src: PC_PDB_2019 0x142a19460: fCombatDetectionDialogueMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19460 and its atexit
// destructor 0x142b94b70.
SettingT<GameSettingCollection> fCombatDetectionDialogueMinElapsedTime("fCombatDetectionDialogueMinElapsedTime", 1.0f);
}   // namespace f4m_142a19460

// @f4 0x142a194c0
// `dynamic initializer for 'fCombatDialogueAllyKilledDistanceMult''   combatformulas.cpp:230
namespace f4m_142a194d0 {
// src: PC_PDB_2019 0x142a194d0: fCombatDialogueAllyKilledDistanceMult. One definition, two functions: its dynamic initializer 0x142a194d0 and its atexit
// destructor 0x142b94bb0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledDistanceMult("fCombatDialogueAllyKilledDistanceMult", 0.75f);
}   // namespace f4m_142a194d0

// @f4 0x142a19530
// `dynamic initializer for 'fCombatDialogueAllyKilledMaxElapsedTime''   combatformulas.cpp:210
namespace f4m_142a19540 {
// src: PC_PDB_2019 0x142a19540: fCombatDialogueAllyKilledMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19540 and its atexit
// destructor 0x142b94bf0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMaxElapsedTime("fCombatDialogueAllyKilledMaxElapsedTime", 5.0f);
}   // namespace f4m_142a19540

// @f4 0x142a195a0
// `dynamic initializer for 'fCombatDialogueAllyKilledMinElapsedTime''   combatformulas.cpp:209
namespace f4m_142a195b0 {
// src: PC_PDB_2019 0x142a195b0: fCombatDialogueAllyKilledMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a195b0 and its atexit
// destructor 0x142b94c30.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMinElapsedTime("fCombatDialogueAllyKilledMinElapsedTime", 3.0f);
}   // namespace f4m_142a195b0

// @f4 0x142a19610
// `dynamic initializer for 'fCombatDialogueAttackDistanceMult''   combatformulas.cpp:220
namespace f4m_142a19620 {
// src: PC_PDB_2019 0x142a19620: fCombatDialogueAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19620 and its atexit
// destructor 0x142b94c70.
SettingT<GameSettingCollection> fCombatDialogueAttackDistanceMult("fCombatDialogueAttackDistanceMult", 0.33f);
}   // namespace f4m_142a19620

// @f4 0x142a19680
// `dynamic initializer for 'fCombatDialogueAttackMaxElapsedTime''   combatformulas.cpp:198
namespace f4m_142a19690 {
// src: PC_PDB_2019 0x142a19690: fCombatDialogueAttackMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19690 and its atexit
// destructor 0x142b94cb0.
SettingT<GameSettingCollection> fCombatDialogueAttackMaxElapsedTime("fCombatDialogueAttackMaxElapsedTime", 5.0f);
}   // namespace f4m_142a19690

// @f4 0x142a196f0
// `dynamic initializer for 'fCombatDialogueAttackMinElapsedTime''   combatformulas.cpp:197
namespace f4m_142a19700 {
// src: PC_PDB_2019 0x142a19700: fCombatDialogueAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19700 and its atexit
// destructor 0x142b94cf0.
SettingT<GameSettingCollection> fCombatDialogueAttackMinElapsedTime("fCombatDialogueAttackMinElapsedTime", 1.0f);
}   // namespace f4m_142a19700

// @f4 0x142a19760
// `dynamic initializer for 'fCombatDialogueAvoidThreatDistanceMult''   combatformulas.cpp:226
namespace f4m_142a19770 {
// src: PC_PDB_2019 0x142a19770: fCombatDialogueAvoidThreatDistanceMult. One definition, two functions: its dynamic initializer 0x142a19770 and its atexit
// destructor 0x142b94d30.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatDistanceMult("fCombatDialogueAvoidThreatDistanceMult", 1.0f);
}   // namespace f4m_142a19770

// @f4 0x142a197d0
// `dynamic initializer for 'fCombatDialogueAvoidThreatMaxElapsedTime''   combatformulas.cpp:206
namespace f4m_142a197e0 {
// src: PC_PDB_2019 0x142a197e0: fCombatDialogueAvoidThreatMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a197e0 and its atexit
// destructor 0x142b94d70.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMaxElapsedTime("fCombatDialogueAvoidThreatMaxElapsedTime", 5.0f);
}   // namespace f4m_142a197e0

// @f4 0x142a19840
// `dynamic initializer for 'fCombatDialogueAvoidThreatMinElapsedTime''   combatformulas.cpp:205
namespace f4m_142a19850 {
// src: PC_PDB_2019 0x142a19850: fCombatDialogueAvoidThreatMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19850 and its atexit
// destructor 0x142b94db0.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMinElapsedTime("fCombatDialogueAvoidThreatMinElapsedTime", 3.0f);
}   // namespace f4m_142a19850

// @f4 0x142a198b0
// `dynamic initializer for 'fCombatDialogueBashDistanceMult''   combatformulas.cpp:222
namespace f4m_142a198c0 {
// src: PC_PDB_2019 0x142a198c0: fCombatDialogueBashDistanceMult. One definition, two functions: its dynamic initializer 0x142a198c0 and its atexit
// destructor 0x142b94df0.
SettingT<GameSettingCollection> fCombatDialogueBashDistanceMult("fCombatDialogueBashDistanceMult", 0.33f);
}   // namespace f4m_142a198c0

// @f4 0x142a19920
// `dynamic initializer for 'fCombatDialogueBleedOutMaxElapsedTime''   combatformulas.cpp:204
namespace f4m_142a19930 {
// src: PC_PDB_2019 0x142a19930: fCombatDialogueBleedOutMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19930 and its atexit
// destructor 0x142b94e30.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMaxElapsedTime("fCombatDialogueBleedOutMaxElapsedTime", 5.0f);
}   // namespace f4m_142a19930

// @f4 0x142a19990
// `dynamic initializer for 'fCombatDialogueBleedOutMinElapsedTime''   combatformulas.cpp:203
namespace f4m_142a199a0 {
// src: PC_PDB_2019 0x142a199a0: fCombatDialogueBleedOutMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a199a0 and its atexit
// destructor 0x142b94e70.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMinElapsedTime("fCombatDialogueBleedOutMinElapsedTime", 1.0f);
}   // namespace f4m_142a199a0

// @f4 0x142a19a00
// `dynamic initializer for 'fCombatDialogueBleedoutDistanceMult''   combatformulas.cpp:225
namespace f4m_142a19a10 {
// src: PC_PDB_2019 0x142a19a10: fCombatDialogueBleedoutDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a10 and its atexit
// destructor 0x142b94eb0.
SettingT<GameSettingCollection> fCombatDialogueBleedoutDistanceMult("fCombatDialogueBleedoutDistanceMult", 0.75f);
}   // namespace f4m_142a19a10

// @f4 0x142a19a70
// `dynamic initializer for 'fCombatDialogueBlockDistanceMult''   combatformulas.cpp:228
namespace f4m_142a19a80 {
// src: PC_PDB_2019 0x142a19a80: fCombatDialogueBlockDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a80 and its atexit
// destructor 0x142b94ef0.
SettingT<GameSettingCollection> fCombatDialogueBlockDistanceMult("fCombatDialogueBlockDistanceMult", 0.33f);
}   // namespace f4m_142a19a80

// @f4 0x142a19ae0
// `dynamic initializer for 'fCombatDialogueDeathDistanceMult''   combatformulas.cpp:227
namespace f4m_142a19af0 {
// src: PC_PDB_2019 0x142a19af0: fCombatDialogueDeathDistanceMult. One definition, two functions: its dynamic initializer 0x142a19af0 and its atexit
// destructor 0x142b94f30.
SettingT<GameSettingCollection> fCombatDialogueDeathDistanceMult("fCombatDialogueDeathDistanceMult", 1.0f);
}   // namespace f4m_142a19af0

// @f4 0x142a19b50
// `dynamic initializer for 'fCombatDialogueFleeDistanceMult''   combatformulas.cpp:224
namespace f4m_142a19b60 {
// src: PC_PDB_2019 0x142a19b60: fCombatDialogueFleeDistanceMult. One definition, two functions: its dynamic initializer 0x142a19b60 and its atexit
// destructor 0x142b94f70.
SettingT<GameSettingCollection> fCombatDialogueFleeDistanceMult("fCombatDialogueFleeDistanceMult", 1.0f);
}   // namespace f4m_142a19b60

// @f4 0x142a19bc0
// `dynamic initializer for 'fCombatDialogueFleeMaxElapsedTime''   combatformulas.cpp:208
namespace f4m_142a19bd0 {
// src: PC_PDB_2019 0x142a19bd0: fCombatDialogueFleeMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19bd0 and its atexit
// destructor 0x142b94fb0.
SettingT<GameSettingCollection> fCombatDialogueFleeMaxElapsedTime("fCombatDialogueFleeMaxElapsedTime", 5.0f);
}   // namespace f4m_142a19bd0

// @f4 0x142a19c30
// `dynamic initializer for 'fCombatDialogueFleeMinElapsedTime''   combatformulas.cpp:207
namespace f4m_142a19c40 {
// src: PC_PDB_2019 0x142a19c40: fCombatDialogueFleeMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19c40 and its atexit
// destructor 0x142b94ff0.
SettingT<GameSettingCollection> fCombatDialogueFleeMinElapsedTime("fCombatDialogueFleeMinElapsedTime", 3.0f);
}   // namespace f4m_142a19c40

// @f4 0x142a19ca0
// `dynamic initializer for 'fCombatDialogueHitDistanceMult''   combatformulas.cpp:223
namespace f4m_142a19cb0 {
// src: PC_PDB_2019 0x142a19cb0: fCombatDialogueHitDistanceMult. One definition, two functions: its dynamic initializer 0x142a19cb0 and its atexit
// destructor 0x142b95030.
SettingT<GameSettingCollection> fCombatDialogueHitDistanceMult("fCombatDialogueHitDistanceMult", 0.5f);
}   // namespace f4m_142a19cb0

// @f4 0x142a19d10
// `dynamic initializer for 'fCombatDialoguePowerAttackDistanceMult''   combatformulas.cpp:221
namespace f4m_142a19d20 {
// src: PC_PDB_2019 0x142a19d20: fCombatDialoguePowerAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d20 and its atexit
// destructor 0x142b95070.
SettingT<GameSettingCollection> fCombatDialoguePowerAttackDistanceMult("fCombatDialoguePowerAttackDistanceMult", 0.5f);
}   // namespace f4m_142a19d20

// @f4 0x142a19d80
// `dynamic initializer for 'fCombatDialogueStandardDistanceMult''   combatformulas.cpp:231
namespace f4m_142a19d90 {
// src: PC_PDB_2019 0x142a19d90: fCombatDialogueStandardDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d90 and its atexit
// destructor 0x142b950b0.
SettingT<GameSettingCollection> fCombatDialogueStandardDistanceMult("fCombatDialogueStandardDistanceMult", 1.0f);
}   // namespace f4m_142a19d90

// @f4 0x142a19df0
// `dynamic initializer for 'fCombatDialogueStandardMaxElapsedTime''   combatformulas.cpp:212
namespace f4m_142a19e00 {
// src: PC_PDB_2019 0x142a19e00: fCombatDialogueStandardMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e00 and its atexit
// destructor 0x142b950f0.
SettingT<GameSettingCollection> fCombatDialogueStandardMaxElapsedTime("fCombatDialogueStandardMaxElapsedTime", 5.0f);
}   // namespace f4m_142a19e00

// @f4 0x142a19e60
// `dynamic initializer for 'fCombatDialogueStandardMinElapsedTime''   combatformulas.cpp:211
namespace f4m_142a19e70 {
// src: PC_PDB_2019 0x142a19e70: fCombatDialogueStandardMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e70 and its atexit
// destructor 0x142b95130.
SettingT<GameSettingCollection> fCombatDialogueStandardMinElapsedTime("fCombatDialogueStandardMinElapsedTime", 3.0f);
}   // namespace f4m_142a19e70

// @f4 0x142a19ed0
// `dynamic initializer for 'fCombatDialogueTauntDistanceMult''   combatformulas.cpp:229
namespace f4m_142a19ee0 {
// src: PC_PDB_2019 0x142a19ee0: fCombatDialogueTauntDistanceMult. One definition, two functions: its dynamic initializer 0x142a19ee0 and its atexit
// destructor 0x142b95170.
SettingT<GameSettingCollection> fCombatDialogueTauntDistanceMult("fCombatDialogueTauntDistanceMult", 0.75f);
}   // namespace f4m_142a19ee0

// @f4 0x142a19f40
// `dynamic initializer for 'fCombatDialogueTauntMaxElapsedTime''   combatformulas.cpp:200
namespace f4m_142a19f50 {
// src: PC_PDB_2019 0x142a19f50: fCombatDialogueTauntMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19f50 and its atexit
// destructor 0x142b951b0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxElapsedTime("fCombatDialogueTauntMaxElapsedTime", 10.0f);
}   // namespace f4m_142a19f50

// @f4 0x142a19fb0
// `dynamic initializer for 'fCombatDialogueTauntMaxRetryTime''   combatformulas.cpp:202
namespace f4m_142a19fc0 {
// src: PC_PDB_2019 0x142a19fc0: fCombatDialogueTauntMaxRetryTime. One definition, two functions: its dynamic initializer 0x142a19fc0 and its atexit
// destructor 0x142b951f0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxRetryTime("fCombatDialogueTauntMaxRetryTime", 1.0f);
}   // namespace f4m_142a19fc0

// @f4 0x142a1a020
// `dynamic initializer for 'fCombatDialogueTauntMinElapsedTime''   combatformulas.cpp:199
namespace f4m_142a1a030 {
// src: PC_PDB_2019 0x142a1a030: fCombatDialogueTauntMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a1a030 and its atexit
// destructor 0x142b95230.
SettingT<GameSettingCollection> fCombatDialogueTauntMinElapsedTime("fCombatDialogueTauntMinElapsedTime", 3.0f);
}   // namespace f4m_142a1a030

// @f4 0x142a1a090
// `dynamic initializer for 'fCombatDialogueTauntMinRetryTime''   combatformulas.cpp:201
namespace f4m_142a1a0a0 {
// src: PC_PDB_2019 0x142a1a0a0: fCombatDialogueTauntMinRetryTime. One definition, two functions: its dynamic initializer 0x142a1a0a0 and its atexit
// destructor 0x142b95270.
SettingT<GameSettingCollection> fCombatDialogueTauntMinRetryTime("fCombatDialogueTauntMinRetryTime", 0.25f);
}   // namespace f4m_142a1a0a0

// @f4 0x142a1a100
// `dynamic initializer for 'fCombatDisarmedFindBetterWeaponInitialTime''   combatformulas.cpp:116
namespace f4m_142a1a110 {
// src: PC_PDB_2019 0x142a1a110: fCombatDisarmedFindBetterWeaponInitialTime. One definition, two functions: its dynamic initializer 0x142a1a110 and its atexit
// destructor 0x142b952b0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponInitialTime("fCombatDisarmedFindBetterWeaponInitialTime", 1.0f);
}   // namespace f4m_142a1a110

// @f4 0x142a1a170
// `dynamic initializer for 'fCombatDisarmedFindBetterWeaponTime''   combatformulas.cpp:115
namespace f4m_142a1a180 {
// src: PC_PDB_2019 0x142a1a180: fCombatDisarmedFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a180 and its atexit
// destructor 0x142b952f0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponTime("fCombatDisarmedFindBetterWeaponTime", 2.5f);
}   // namespace f4m_142a1a180

// @f4 0x142a1a1e0
// `dynamic initializer for 'fCombatDismemberedHomeRunHeadLift''   combatformulas.cpp:743
namespace f4m_142a1a1f0 {
// src: PC_PDB_2019 0x142a1a1f0: fCombatDismemberedHomeRunHeadLift. One definition, two functions: its dynamic initializer 0x142a1a1f0 and its atexit
// destructor 0x142b95330.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadLift("fCombatDismemberedHomeRunHeadLift", 0.4f);
}   // namespace f4m_142a1a1f0

// @f4 0x142a1a250
// `dynamic initializer for 'fCombatDismemberedHomeRunHeadVelocity''   combatformulas.cpp:742
namespace f4m_142a1a260 {
// src: PC_PDB_2019 0x142a1a260: fCombatDismemberedHomeRunHeadVelocity. One definition, two functions: its dynamic initializer 0x142a1a260 and its atexit
// destructor 0x142b95370.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadVelocity("fCombatDismemberedHomeRunHeadVelocity", 750.0f);
}   // namespace f4m_142a1a260

// @f4 0x142a1a2c0
// `dynamic initializer for 'fCombatDismemberedLimbVelocity''   combatformulas.cpp:741
namespace f4m_142a1a2d0 {
// src: PC_PDB_2019 0x142a1a2d0: fCombatDismemberedLimbVelocity. One definition, two functions: its dynamic initializer 0x142a1a2d0 and its atexit
// destructor 0x142b953b0.
SettingT<GameSettingCollection> fCombatDismemberedLimbVelocity("fCombatDismemberedLimbVelocity", 150.0f);
}   // namespace f4m_142a1a2d0

// @f4 0x142a1a330
// `dynamic initializer for 'fCombatDistance''   combatformulas.cpp:784
namespace f4m_142a1a340 {
// src: PC_PDB_2019 0x142a1a340: fCombatDistance. One definition, two functions: its dynamic initializer 0x142a1a340 and its atexit
// destructor 0x142b953f0.
SettingT<GameSettingCollection> fCombatDistance("fCombatDistance", 128.0f);
}   // namespace f4m_142a1a340

// @f4 0x142a1a3a0
// `dynamic initializer for 'fCombatDistanceMin''   combatformulas.cpp:843
namespace f4m_142a1a3b0 {
// src: PC_PDB_2019 0x142a1a3b0: fCombatDistanceMin. One definition, two functions: its dynamic initializer 0x142a1a3b0 and its atexit
// destructor 0x142b95430.
SettingT<GameSettingCollection> fCombatDistanceMin("fCombatDistanceMin", 400.0f);
}   // namespace f4m_142a1a3b0

// @f4 0x142a1a410
// `dynamic initializer for 'fCombatEnvironmentBloodChance''   combatformulas.cpp:722
namespace f4m_142a1a420 {
// src: PC_PDB_2019 0x142a1a420: fCombatEnvironmentBloodChance. One definition, two functions: its dynamic initializer 0x142a1a420 and its atexit
// destructor 0x142b95470.
SettingT<GameSettingCollection> fCombatEnvironmentBloodChance("fCombatEnvironmentBloodChance", 0.75f);
}   // namespace f4m_142a1a420

// @f4 0x142a1a480
// `dynamic initializer for 'fCombatExplosionStaggerPowerThreshold''   combatformulas.cpp:951
namespace f4m_142a1a490 {
// src: PC_PDB_2019 0x142a1a490: fCombatExplosionStaggerPowerThreshold. One definition, two functions: its dynamic initializer 0x142a1a490 and its atexit
// destructor 0x142b954b0.
SettingT<GameSettingCollection> fCombatExplosionStaggerPowerThreshold("fCombatExplosionStaggerPowerThreshold", 0.25f);
}   // namespace f4m_142a1a490

// @f4 0x142a1a4f0
// `dynamic initializer for 'fCombatFindBetterWeaponTime''   combatformulas.cpp:114
namespace f4m_142a1a500 {
// src: PC_PDB_2019 0x142a1a500: fCombatFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a500 and its atexit
// destructor 0x142b954f0.
SettingT<GameSettingCollection> fCombatFindBetterWeaponTime("fCombatFindBetterWeaponTime", 5.0f);
}   // namespace f4m_142a1a500

// @f4 0x142a1a560
// `dynamic initializer for 'fCombatFiringArcStationaryTurnMult''   combatformulas.cpp:189
namespace f4m_142a1a570 {
// src: PC_PDB_2019 0x142a1a570: fCombatFiringArcStationaryTurnMult. One definition, two functions: its dynamic initializer 0x142a1a570 and its atexit
// destructor 0x142b95530.
SettingT<GameSettingCollection> fCombatFiringArcStationaryTurnMult("fCombatFiringArcStationaryTurnMult", 0.75f);
}   // namespace f4m_142a1a570

// @f4 0x142a1a5d0
// `dynamic initializer for 'fCombatFollowRadiusBase''   combatformulas.cpp:175
namespace f4m_142a1a5e0 {
// src: PC_PDB_2019 0x142a1a5e0: fCombatFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1a5e0 and its atexit
// destructor 0x142b95570.
SettingT<GameSettingCollection> fCombatFollowRadiusBase("fCombatFollowRadiusBase", 512.0f);
}   // namespace f4m_142a1a5e0

// @f4 0x142a1a640
// `dynamic initializer for 'fCombatFollowRadiusMin''   combatformulas.cpp:174
namespace f4m_142a1a650 {
// src: PC_PDB_2019 0x142a1a650: fCombatFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1a650 and its atexit
// destructor 0x142b955b0.
SettingT<GameSettingCollection> fCombatFollowRadiusMin("fCombatFollowRadiusMin", 512.0f);
}   // namespace f4m_142a1a650

// @f4 0x142a1a6b0
// `dynamic initializer for 'fCombatFollowRadiusMult''   combatformulas.cpp:173
namespace f4m_142a1a6c0 {
// src: PC_PDB_2019 0x142a1a6c0: fCombatFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1a6c0 and its atexit
// destructor 0x142b955f0.
SettingT<GameSettingCollection> fCombatFollowRadiusMult("fCombatFollowRadiusMult", 3.0f);
}   // namespace f4m_142a1a6c0

// @f4 0x142a1a720
// `dynamic initializer for 'fCombatFollowSneakFollowRadius''   combatformulas.cpp:172
namespace f4m_142a1a730 {
// src: PC_PDB_2019 0x142a1a730: fCombatFollowSneakFollowRadius. One definition, two functions: its dynamic initializer 0x142a1a730 and its atexit
// destructor 0x142b95630.
SettingT<GameSettingCollection> fCombatFollowSneakFollowRadius("fCombatFollowSneakFollowRadius", 512.0f);
}   // namespace f4m_142a1a730

// @f4 0x142a1a790
// `dynamic initializer for 'fCombatForwardAttackChance''   combatformulas.cpp:503
namespace f4m_142a1a7a0 {
// src: PC_PDB_2019 0x142a1a7a0: fCombatForwardAttackChance. One definition, two functions: its dynamic initializer 0x142a1a7a0 and its atexit
// destructor 0x142b95670.
SettingT<GameSettingCollection> fCombatForwardAttackChance("fCombatForwardAttackChance", 0.25f);
}   // namespace f4m_142a1a7a0

// @f4 0x142a1a800
// `dynamic initializer for 'fCombatGiantCreatureReachMult''   combatformulas.cpp:632
namespace f4m_142a1a810 {
// src: PC_PDB_2019 0x142a1a810: fCombatGiantCreatureReachMult. One definition, two functions: its dynamic initializer 0x142a1a810 and its atexit
// destructor 0x142b956b0.
SettingT<GameSettingCollection> fCombatGiantCreatureReachMult("fCombatGiantCreatureReachMult", 2.0f);
}   // namespace f4m_142a1a810

// @f4 0x142a1a870
// `dynamic initializer for 'fCombatGrenadeBounceTimeMax''   combatformulas.cpp:1140
namespace f4m_142a1a880 {
// src: PC_PDB_2019 0x142a1a880: fCombatGrenadeBounceTimeMax. One definition, two functions: its dynamic initializer 0x142a1a880 and its atexit
// destructor 0x142b956f0.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMax("fCombatGrenadeBounceTimeMax", 5.0f);
}   // namespace f4m_142a1a880

// @f4 0x142a1a8e0
// `dynamic initializer for 'fCombatGrenadeBounceTimeMin''   combatformulas.cpp:1139
namespace f4m_142a1a8f0 {
// src: PC_PDB_2019 0x142a1a8f0: fCombatGrenadeBounceTimeMin. One definition, two functions: its dynamic initializer 0x142a1a8f0 and its atexit
// destructor 0x142b95730.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMin("fCombatGrenadeBounceTimeMin", 0.5f);
}   // namespace f4m_142a1a8f0

// @f4 0x142a1a950
// `dynamic initializer for 'fCombatGroupCombatStrengthUpdateTime''   combatformulas.cpp:256
namespace f4m_142a1a960 {
// src: PC_PDB_2019 0x142a1a960: fCombatGroupCombatStrengthUpdateTime. One definition, two functions: its dynamic initializer 0x142a1a960 and its atexit
// destructor 0x142b95770.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTime("fCombatGroupCombatStrengthUpdateTime", 2.0f);
}   // namespace f4m_142a1a960

// @f4 0x142a1a9c0
// `dynamic initializer for 'fCombatGroupCombatStrengthUpdateTimeLimit''   combatformulas.cpp:257
namespace f4m_142a1a9d0 {
// src: PC_PDB_2019 0x142a1a9d0: fCombatGroupCombatStrengthUpdateTimeLimit. One definition, two functions: its dynamic initializer 0x142a1a9d0 and its atexit
// destructor 0x142b957b0.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTimeLimit("fCombatGroupCombatStrengthUpdateTimeLimit", 0.05f);
}   // namespace f4m_142a1a9d0

// @f4 0x142a1aa30
// `dynamic initializer for 'fCombatGuardFollowBufferDistance''   combatformulas.cpp:182
namespace f4m_142a1aa40 {
// src: PC_PDB_2019 0x142a1aa40: fCombatGuardFollowBufferDistance. One definition, two functions: its dynamic initializer 0x142a1aa40 and its atexit
// destructor 0x142b957f0.
SettingT<GameSettingCollection> fCombatGuardFollowBufferDistance("fCombatGuardFollowBufferDistance", 384.0f);
}   // namespace f4m_142a1aa40

// @f4 0x142a1aaa0
// `dynamic initializer for 'fCombatGuardRadiusMin''   combatformulas.cpp:180
namespace f4m_142a1aab0 {
// src: PC_PDB_2019 0x142a1aab0: fCombatGuardRadiusMin. One definition, two functions: its dynamic initializer 0x142a1aab0 and its atexit
// destructor 0x142b95830.
SettingT<GameSettingCollection> fCombatGuardRadiusMin("fCombatGuardRadiusMin", 384.0f);
}   // namespace f4m_142a1aab0

// @f4 0x142a1ab10
// `dynamic initializer for 'fCombatGuardRadiusMult''   combatformulas.cpp:179
namespace f4m_142a1ab20 {
// src: PC_PDB_2019 0x142a1ab20: fCombatGuardRadiusMult. One definition, two functions: its dynamic initializer 0x142a1ab20 and its atexit
// destructor 0x142b95870.
SettingT<GameSettingCollection> fCombatGuardRadiusMult("fCombatGuardRadiusMult", 1.5f);
}   // namespace f4m_142a1ab20

// @f4 0x142a1ab80
// `dynamic initializer for 'fCombatHitConeAngle''   combatformulas.cpp:493
namespace f4m_142a1ab90 {
// src: PC_PDB_2019 0x142a1ab90: fCombatHitConeAngle. One definition, two functions: its dynamic initializer 0x142a1ab90 and its atexit
// destructor 0x142b958b0.
SettingT<GameSettingCollection> fCombatHitConeAngle("fCombatHitConeAngle", 35.0f);
}   // namespace f4m_142a1ab90

// @f4 0x142a1abf0
// `dynamic initializer for 'fCombatInTheWayTimer''   combatformulas.cpp:640
namespace f4m_142a1ac00 {
// src: PC_PDB_2019 0x142a1ac00: fCombatInTheWayTimer. One definition, two functions: its dynamic initializer 0x142a1ac00 and its atexit
// destructor 0x142b958f0.
SettingT<GameSettingCollection> fCombatInTheWayTimer("fCombatInTheWayTimer", 1.0f);
}   // namespace f4m_142a1ac00

// @f4 0x142a1ac60
// `dynamic initializer for 'fCombatInventoryUpdateTimer''   combatformulas.cpp:187
namespace f4m_142a1ac70 {
// src: PC_PDB_2019 0x142a1ac70: fCombatInventoryUpdateTimer. One definition, two functions: its dynamic initializer 0x142a1ac70 and its atexit
// destructor 0x142b95930.
SettingT<GameSettingCollection> fCombatInventoryUpdateTimer("fCombatInventoryUpdateTimer", 5.0f);
}   // namespace f4m_142a1ac70

// @f4 0x142a1acd0
// `dynamic initializer for 'fCombatIronSightsDistance''   combatformulas.cpp:142
namespace f4m_142a1ace0 {
// src: PC_PDB_2019 0x142a1ace0: fCombatIronSightsDistance. One definition, two functions: its dynamic initializer 0x142a1ace0 and its atexit
// destructor 0x142b95970.
SettingT<GameSettingCollection> fCombatIronSightsDistance("fCombatIronSightsDistance", 512.0f);
}   // namespace f4m_142a1ace0

// @f4 0x142a1ad40
// `dynamic initializer for 'fCombatIronSightsRangeMult''   combatformulas.cpp:143
namespace f4m_142a1ad50 {
// src: PC_PDB_2019 0x142a1ad50: fCombatIronSightsRangeMult. One definition, two functions: its dynamic initializer 0x142a1ad50 and its atexit
// destructor 0x142b959b0.
SettingT<GameSettingCollection> fCombatIronSightsRangeMult("fCombatIronSightsRangeMult", 5.0f);
}   // namespace f4m_142a1ad50

// @f4 0x142a1adb0
// `dynamic initializer for 'fCombatItemBuffTimer''   combatformulas.cpp:185
namespace f4m_142a1adc0 {
// src: PC_PDB_2019 0x142a1adc0: fCombatItemBuffTimer. One definition, two functions: its dynamic initializer 0x142a1adc0 and its atexit
// destructor 0x142b959f0.
SettingT<GameSettingCollection> fCombatItemBuffTimer("fCombatItemBuffTimer", 45.0f);
}   // namespace f4m_142a1adc0

// @f4 0x142a1ae20
// `dynamic initializer for 'fCombatItemRestoreTimer''   combatformulas.cpp:184
namespace f4m_142a1ae30 {
// src: PC_PDB_2019 0x142a1ae30: fCombatItemRestoreTimer. One definition, two functions: its dynamic initializer 0x142a1ae30 and its atexit
// destructor 0x142b95a30.
SettingT<GameSettingCollection> fCombatItemRestoreTimer("fCombatItemRestoreTimer", 30.0f);
}   // namespace f4m_142a1ae30

// @f4 0x142a1ae90
// `dynamic initializer for 'fCombatKillMoveDamageMult''   combatformulas.cpp:745
namespace f4m_142a1aea0 {
// src: PC_PDB_2019 0x142a1aea0: fCombatKillMoveDamageMult. One definition, two functions: its dynamic initializer 0x142a1aea0 and its atexit
// destructor 0x142b95a70.
SettingT<GameSettingCollection> fCombatKillMoveDamageMult("fCombatKillMoveDamageMult", 10.0f);
}   // namespace f4m_142a1aea0

// @f4 0x142a1af00
// `dynamic initializer for 'fCombatLineOfSightTimer''   combatformulas.cpp:637
namespace f4m_142a1af10 {
// src: PC_PDB_2019 0x142a1af10: fCombatLineOfSightTimer. One definition, two functions: its dynamic initializer 0x142a1af10 and its atexit
// destructor 0x142b95ab0.
SettingT<GameSettingCollection> fCombatLineOfSightTimer("fCombatLineOfSightTimer", 0.25f);
}   // namespace f4m_142a1af10

// @f4 0x142a1af70
// `dynamic initializer for 'fCombatLocationTargetRadiusMin''   combatformulas.cpp:181
namespace f4m_142a1af80 {
// src: PC_PDB_2019 0x142a1af80: fCombatLocationTargetRadiusMin. One definition, two functions: its dynamic initializer 0x142a1af80 and its atexit
// destructor 0x142b95af0.
SettingT<GameSettingCollection> fCombatLocationTargetRadiusMin("fCombatLocationTargetRadiusMin", 10.0f);
}   // namespace f4m_142a1af80

// @f4 0x142a1afe0
// `dynamic initializer for 'fCombatLowFleeingTargetHitPercent''   combatformulas.cpp:264
namespace f4m_142a1aff0 {
// src: PC_PDB_2019 0x142a1aff0: fCombatLowFleeingTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1aff0 and its atexit
// destructor 0x142b95b30.
SettingT<GameSettingCollection> fCombatLowFleeingTargetHitPercent("fCombatLowFleeingTargetHitPercent", 0.25f);
}   // namespace f4m_142a1aff0

// @f4 0x142a1b050
// `dynamic initializer for 'fCombatLowMaxAttackDistance''   combatformulas.cpp:265
namespace f4m_142a1b060 {
// src: PC_PDB_2019 0x142a1b060: fCombatLowMaxAttackDistance. One definition, two functions: its dynamic initializer 0x142a1b060 and its atexit
// destructor 0x142b95b70.
SettingT<GameSettingCollection> fCombatLowMaxAttackDistance("fCombatLowMaxAttackDistance", 2048.0f);
}   // namespace f4m_142a1b060

// @f4 0x142a1b0c0
// `dynamic initializer for 'fCombatLowTargetHitPercent''   combatformulas.cpp:263
namespace f4m_142a1b0d0 {
// src: PC_PDB_2019 0x142a1b0d0: fCombatLowTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1b0d0 and its atexit
// destructor 0x142b95bb0.
SettingT<GameSettingCollection> fCombatLowTargetHitPercent("fCombatLowTargetHitPercent", 0.5f);
}   // namespace f4m_142a1b0d0

// @f4 0x142a1b130
// `dynamic initializer for 'fCombatMaxHoldScore''   combatformulas.cpp:594
namespace f4m_142a1b140 {
// src: PC_PDB_2019 0x142a1b140: fCombatMaxHoldScore. One definition, two functions: its dynamic initializer 0x142a1b140 and its atexit
// destructor 0x142b95bf0.
SettingT<GameSettingCollection> fCombatMaxHoldScore("fCombatMaxHoldScore", 30.0f);
}   // namespace f4m_142a1b140

// @f4 0x142a1b1a0
// `dynamic initializer for 'fCombatMeleeStrikeAngleDeadPenalty''   combatformulas.cpp:495
namespace f4m_142a1b1b0 {
// src: PC_PDB_2019 0x142a1b1b0: fCombatMeleeStrikeAngleDeadPenalty. One definition, two functions: its dynamic initializer 0x142a1b1b0 and its atexit
// destructor 0x142b95c30.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty("fCombatMeleeStrikeAngleDeadPenalty", 30.0f);
}   // namespace f4m_142a1b1b0

// @f4 0x142a1b210
// `dynamic initializer for 'fCombatMeleeStrikeAngleNonHostilePenalty''   combatformulas.cpp:496
namespace f4m_142a1b220 {
// src: PC_PDB_2019 0x142a1b220: fCombatMeleeStrikeAngleNonHostilePenalty. One definition, two functions: its dynamic initializer 0x142a1b220 and its atexit
// destructor 0x142b95c70.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty("fCombatMeleeStrikeAngleNonHostilePenalty", 15.0f);
}   // namespace f4m_142a1b220

// @f4 0x142a1b280
// `dynamic initializer for 'fCombatMinEngageDistance''   combatformulas.cpp:492
namespace f4m_142a1b290 {
// src: PC_PDB_2019 0x142a1b290: fCombatMinEngageDistance. One definition, two functions: its dynamic initializer 0x142a1b290 and its atexit
// destructor 0x142b95cb0.
SettingT<GameSettingCollection> fCombatMinEngageDistance("fCombatMinEngageDistance", 64.0f);
}   // namespace f4m_142a1b290

// @f4 0x142a1b2f0
// `dynamic initializer for 'fCombatMissileImpaleDepth''   combatformulas.cpp:163
namespace f4m_142a1b300 {
// src: PC_PDB_2019 0x142a1b300: fCombatMissileImpaleDepth. One definition, two functions: its dynamic initializer 0x142a1b300 and its atexit
// destructor 0x142b95cf0.
SettingT<GameSettingCollection> fCombatMissileImpaleDepth("fCombatMissileImpaleDepth", -4.0f);
}   // namespace f4m_142a1b300

// @f4 0x142a1b360
// `dynamic initializer for 'fCombatMissileLimbOffset''   combatformulas.cpp:164
namespace f4m_142a1b370 {
// src: PC_PDB_2019 0x142a1b370: fCombatMissileLimbOffset. One definition, two functions: its dynamic initializer 0x142a1b370 and its atexit
// destructor 0x142b95d30.
SettingT<GameSettingCollection> fCombatMissileLimbOffset("fCombatMissileLimbOffset", 4.0f);
}   // namespace f4m_142a1b370

// @f4 0x142a1b3d0
// `dynamic initializer for 'fCombatMissileStickDepth''   combatformulas.cpp:162
namespace f4m_142a1b3e0 {
// src: PC_PDB_2019 0x142a1b3e0: fCombatMissileStickDepth. One definition, two functions: its dynamic initializer 0x142a1b3e0 and its atexit
// destructor 0x142b95d70.
SettingT<GameSettingCollection> fCombatMissileStickDepth("fCombatMissileStickDepth", 2.0f);
}   // namespace f4m_142a1b3e0

// @f4 0x142a1b440
// `dynamic initializer for 'fCombatMonitorBuffsTimer''   combatformulas.cpp:639
namespace f4m_142a1b450 {
// src: PC_PDB_2019 0x142a1b450: fCombatMonitorBuffsTimer. One definition, two functions: its dynamic initializer 0x142a1b450 and its atexit
// destructor 0x142b95db0.
SettingT<GameSettingCollection> fCombatMonitorBuffsTimer("fCombatMonitorBuffsTimer", 3.0f);
}   // namespace f4m_142a1b450

// @f4 0x142a1b4b0
// `dynamic initializer for 'fCombatMoveToActorBufferDistance''   combatformulas.cpp:193
namespace f4m_142a1b4c0 {
// src: PC_PDB_2019 0x142a1b4c0: fCombatMoveToActorBufferDistance. One definition, two functions: its dynamic initializer 0x142a1b4c0 and its atexit
// destructor 0x142b95df0.
SettingT<GameSettingCollection> fCombatMoveToActorBufferDistance("fCombatMoveToActorBufferDistance", 64.0f);
}   // namespace f4m_142a1b4c0

// @f4 0x142a1b520
// `dynamic initializer for 'fCombatMusicGroupThreatRatioMax''   combatformulas.cpp:243
namespace f4m_142a1b530 {
// src: PC_PDB_2019 0x142a1b530: fCombatMusicGroupThreatRatioMax. One definition, two functions: its dynamic initializer 0x142a1b530 and its atexit
// destructor 0x142b95e30.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax("fCombatMusicGroupThreatRatioMax", 2.0f);
}   // namespace f4m_142a1b530

// @f4 0x142a1b590
// `dynamic initializer for 'fCombatMusicGroupThreatRatioMin''   combatformulas.cpp:242
namespace f4m_142a1b5a0 {
// src: PC_PDB_2019 0x142a1b5a0: fCombatMusicGroupThreatRatioMin. One definition, two functions: its dynamic initializer 0x142a1b5a0 and its atexit
// destructor 0x142b95e70.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin("fCombatMusicGroupThreatRatioMin", 0.5f);
}   // namespace f4m_142a1b5a0

// @f4 0x142a1b600
// `dynamic initializer for 'fCombatMusicGroupThreatRatioTimer''   combatformulas.cpp:241
namespace f4m_142a1b610 {
// src: PC_PDB_2019 0x142a1b610: fCombatMusicGroupThreatRatioTimer. One definition, two functions: its dynamic initializer 0x142a1b610 and its atexit
// destructor 0x142b95eb0.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer("fCombatMusicGroupThreatRatioTimer", 1.0f);
}   // namespace f4m_142a1b610

// @f4 0x142a1b670
// `dynamic initializer for 'fCombatMusicNearCombatInnerRadius''   combatformulas.cpp:238
namespace f4m_142a1b680 {
// src: PC_PDB_2019 0x142a1b680: fCombatMusicNearCombatInnerRadius. One definition, two functions: its dynamic initializer 0x142a1b680 and its atexit
// destructor 0x142b95ef0.
SettingT<GameSettingCollection> fCombatMusicNearCombatInnerRadius("fCombatMusicNearCombatInnerRadius", 2500.0f);
}   // namespace f4m_142a1b680

// @f4 0x142a1b6e0
// `dynamic initializer for 'fCombatMusicNearCombatOuterRadius''   combatformulas.cpp:239
namespace f4m_142a1b6f0 {
// src: PC_PDB_2019 0x142a1b6f0: fCombatMusicNearCombatOuterRadius. One definition, two functions: its dynamic initializer 0x142a1b6f0 and its atexit
// destructor 0x142b95f30.
SettingT<GameSettingCollection> fCombatMusicNearCombatOuterRadius("fCombatMusicNearCombatOuterRadius", 3500.0f);
}   // namespace f4m_142a1b6f0

// @f4 0x142a1b750
// `dynamic initializer for 'fCombatMusicPlayerCombatStrengthCap''   combatformulas.cpp:245
namespace f4m_142a1b760 {
// src: PC_PDB_2019 0x142a1b760: fCombatMusicPlayerCombatStrengthCap. One definition, two functions: its dynamic initializer 0x142a1b760 and its atexit
// destructor 0x142b95f70.
SettingT<GameSettingCollection> fCombatMusicPlayerCombatStrengthCap("fCombatMusicPlayerCombatStrengthCap", 35000.0f);
}   // namespace f4m_142a1b760

// @f4 0x142a1b7c0
// `dynamic initializer for 'fCombatMusicPlayerNearStrengthMult''   combatformulas.cpp:244
namespace f4m_142a1b7d0 {
// src: PC_PDB_2019 0x142a1b7d0: fCombatMusicPlayerNearStrengthMult. One definition, two functions: its dynamic initializer 0x142a1b7d0 and its atexit
// destructor 0x142b95fb0.
SettingT<GameSettingCollection> fCombatMusicPlayerNearStrengthMult("fCombatMusicPlayerNearStrengthMult", 1.0f);
}   // namespace f4m_142a1b7d0

// @f4 0x142a1b830
// `dynamic initializer for 'fCombatMusicPlayerTargetedThreatRatio''   combatformulas.cpp:240
namespace f4m_142a1b840 {
// src: PC_PDB_2019 0x142a1b840: fCombatMusicPlayerTargetedThreatRatio. One definition, two functions: its dynamic initializer 0x142a1b840 and its atexit
// destructor 0x142b95ff0.
SettingT<GameSettingCollection> fCombatMusicPlayerTargetedThreatRatio("fCombatMusicPlayerTargetedThreatRatio", 2.0f);
}   // namespace f4m_142a1b840

// @f4 0x142a1b8a0
// `dynamic initializer for 'fCombatMusicStopTime''   combatformulas.cpp:237
namespace f4m_142a1b8b0 {
// src: PC_PDB_2019 0x142a1b8b0: fCombatMusicStopTime. One definition, two functions: its dynamic initializer 0x142a1b8b0 and its atexit
// destructor 0x142b96030.
SettingT<GameSettingCollection> fCombatMusicStopTime("fCombatMusicStopTime", 5.0f);
}   // namespace f4m_142a1b8b0

// @f4 0x142a1b910
// `dynamic initializer for 'fCombatMusicUpdateTime''   combatformulas.cpp:236
namespace f4m_142a1b920 {
// src: PC_PDB_2019 0x142a1b920: fCombatMusicUpdateTime. One definition, two functions: its dynamic initializer 0x142a1b920 and its atexit
// destructor 0x142b96070.
SettingT<GameSettingCollection> fCombatMusicUpdateTime("fCombatMusicUpdateTime", 1.0f);
}   // namespace f4m_142a1b920

// @f4 0x142a1b980
// `dynamic initializer for 'fCombatPathingLookAheadDelta''   combatformulas.cpp:166
namespace f4m_142a1b990 {
// src: PC_PDB_2019 0x142a1b990: fCombatPathingLookAheadDelta. One definition, two functions: its dynamic initializer 0x142a1b990 and its atexit
// destructor 0x142b960b0.
SettingT<GameSettingCollection> fCombatPathingLookAheadDelta("fCombatPathingLookAheadDelta", 0.5f);
}   // namespace f4m_142a1b990

// @f4 0x142a1b9f0
// `dynamic initializer for 'fCombatPlayerBleedoutHealthDamageMult''   combatformulas.cpp:888
namespace f4m_142a1ba00 {
// src: PC_PDB_2019 0x142a1ba00: fCombatPlayerBleedoutHealthDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba00 and its atexit
// destructor 0x142b960f0.
SettingT<GameSettingCollection> fCombatPlayerBleedoutHealthDamageMult("fCombatPlayerBleedoutHealthDamageMult", 1.0f);
}   // namespace f4m_142a1ba00

// @f4 0x142a1ba60
// `dynamic initializer for 'fCombatPlayerBodyPartDamageMult''   combatformulas.cpp:739
namespace f4m_142a1ba70 {
// src: PC_PDB_2019 0x142a1ba70: fCombatPlayerBodyPartDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba70 and its atexit
// destructor 0x142b96130.
SettingT<GameSettingCollection> fCombatPlayerBodyPartDamageMult("fCombatPlayerBodyPartDamageMult", 1.0f);
}   // namespace f4m_142a1ba70

// @f4 0x142a1bad0
// `dynamic initializer for 'fCombatPlayerLimbDamageMult''   combatformulas.cpp:738
namespace f4m_142a1bae0 {
// src: PC_PDB_2019 0x142a1bae0: fCombatPlayerLimbDamageMult. One definition, two functions: its dynamic initializer 0x142a1bae0 and its atexit
// destructor 0x142b96170.
SettingT<GameSettingCollection> fCombatPlayerLimbDamageMult("fCombatPlayerLimbDamageMult", 1.0f);
}   // namespace f4m_142a1bae0

// @f4 0x142a1bb40
// `dynamic initializer for 'fCombatPredictDamageExplosionAltDistance''   combatformulas.cpp:954
namespace f4m_142a1bb50 {
// src: PC_PDB_2019 0x142a1bb50: fCombatPredictDamageExplosionAltDistance. One definition, two functions: its dynamic initializer 0x142a1bb50 and its atexit
// destructor 0x142b961b0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionAltDistance("fCombatPredictDamageExplosionAltDistance", 192.0f);
}   // namespace f4m_142a1bb50

// @f4 0x142a1bbb0
// `dynamic initializer for 'fCombatPredictDamageExplosionDistance''   combatformulas.cpp:953
namespace f4m_142a1bbc0 {
// src: PC_PDB_2019 0x142a1bbc0: fCombatPredictDamageExplosionDistance. One definition, two functions: its dynamic initializer 0x142a1bbc0 and its atexit
// destructor 0x142b961f0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionDistance("fCombatPredictDamageExplosionDistance", 64.0f);
}   // namespace f4m_142a1bbc0

// @f4 0x142a1bc20
// `dynamic initializer for 'fCombatProjectileMaxRangeOptimalMult''   combatformulas.cpp:160
namespace f4m_142a1bc30 {
// src: PC_PDB_2019 0x142a1bc30: fCombatProjectileMaxRangeOptimalMult. One definition, two functions: its dynamic initializer 0x142a1bc30 and its atexit
// destructor 0x142b96230.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeOptimalMult("fCombatProjectileMaxRangeOptimalMult", 0.85f);
}   // namespace f4m_142a1bc30

// @f4 0x142a1bc90
// `dynamic initializer for 'fCombatRadiusMinMult''   combatformulas.cpp:191
namespace f4m_142a1bca0 {
// src: PC_PDB_2019 0x142a1bca0: fCombatRadiusMinMult. One definition, two functions: its dynamic initializer 0x142a1bca0 and its atexit
// destructor 0x142b96270.
SettingT<GameSettingCollection> fCombatRadiusMinMult("fCombatRadiusMinMult", 0.9f);
}   // namespace f4m_142a1bca0

// @f4 0x142a1bd00
// `dynamic initializer for 'fCombatRangedStandoffTimer''   combatformulas.cpp:644
namespace f4m_142a1bd10 {
// src: PC_PDB_2019 0x142a1bd10: fCombatRangedStandoffTimer. One definition, two functions: its dynamic initializer 0x142a1bd10 and its atexit
// destructor 0x142b962b0.
SettingT<GameSettingCollection> fCombatRangedStandoffTimer("fCombatRangedStandoffTimer", 6.0f);
}   // namespace f4m_142a1bd10

// @f4 0x142a1bd70
// `dynamic initializer for 'fCombatRelativeDamageMod''   combatformulas.cpp:841
namespace f4m_142a1bd80 {
// src: PC_PDB_2019 0x142a1bd80: fCombatRelativeDamageMod. One definition, two functions: its dynamic initializer 0x142a1bd80 and its atexit
// destructor 0x142b962f0.
SettingT<GameSettingCollection> fCombatRelativeDamageMod("fCombatRelativeDamageMod", 100.0f);
}   // namespace f4m_142a1bd80

// @f4 0x142a1bde0
// `dynamic initializer for 'fCombatSneakAttackBonusMult''   combatformulas.cpp:725
namespace f4m_142a1bdf0 {
// src: PC_PDB_2019 0x142a1bdf0: fCombatSneakAttackBonusMult. One definition, two functions: its dynamic initializer 0x142a1bdf0 and its atexit
// destructor 0x142b96330.
SettingT<GameSettingCollection> fCombatSneakAttackBonusMult("fCombatSneakAttackBonusMult", 3.0f);
}   // namespace f4m_142a1bdf0

// @f4 0x142a1be50
// `dynamic initializer for 'fCombatSneakAttackCombatTimeThreshold''   combatformulas.cpp:726
namespace f4m_142a1be60 {
// src: PC_PDB_2019 0x142a1be60: fCombatSneakAttackCombatTimeThreshold. One definition, two functions: its dynamic initializer 0x142a1be60 and its atexit
// destructor 0x142b96370.
SettingT<GameSettingCollection> fCombatSneakAttackCombatTimeThreshold("fCombatSneakAttackCombatTimeThreshold", 0.25f);
}   // namespace f4m_142a1be60

// @f4 0x142a1bec0
// `dynamic initializer for 'fCombatSpeakAttackChance''   combatformulas.cpp:498
namespace f4m_142a1bed0 {
// src: PC_PDB_2019 0x142a1bed0: fCombatSpeakAttackChance. One definition, two functions: its dynamic initializer 0x142a1bed0 and its atexit
// destructor 0x142b963b0.
SettingT<GameSettingCollection> fCombatSpeakAttackChance("fCombatSpeakAttackChance", 0.1f);
}   // namespace f4m_142a1bed0

// @f4 0x142a1bf30
// `dynamic initializer for 'fCombatSpeakHitChance''   combatformulas.cpp:501
namespace f4m_142a1bf40 {
// src: PC_PDB_2019 0x142a1bf40: fCombatSpeakHitChance. One definition, two functions: its dynamic initializer 0x142a1bf40 and its atexit
// destructor 0x142b963f0.
SettingT<GameSettingCollection> fCombatSpeakHitChance("fCombatSpeakHitChance", 0.35f);
}   // namespace f4m_142a1bf40

// @f4 0x142a1bfa0
// `dynamic initializer for 'fCombatSpeakHitThreshold''   combatformulas.cpp:502
namespace f4m_142a1bfb0 {
// src: PC_PDB_2019 0x142a1bfb0: fCombatSpeakHitThreshold. One definition, two functions: its dynamic initializer 0x142a1bfb0 and its atexit
// destructor 0x142b96430.
SettingT<GameSettingCollection> fCombatSpeakHitThreshold("fCombatSpeakHitThreshold", 0.1f);
}   // namespace f4m_142a1bfb0

// @f4 0x142a1c010
// `dynamic initializer for 'fCombatSpeakPowerAttackChance''   combatformulas.cpp:499
namespace f4m_142a1c020 {
// src: PC_PDB_2019 0x142a1c020: fCombatSpeakPowerAttackChance. One definition, two functions: its dynamic initializer 0x142a1c020 and its atexit
// destructor 0x142b96470.
SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance("fCombatSpeakPowerAttackChance", 0.5f);
}   // namespace f4m_142a1c020

// @f4 0x142a1c080
// `dynamic initializer for 'fCombatSpeakTauntChance''   combatformulas.cpp:500
namespace f4m_142a1c090 {
// src: PC_PDB_2019 0x142a1c090: fCombatSpeakTauntChance. One definition, two functions: its dynamic initializer 0x142a1c090 and its atexit
// destructor 0x142b964b0.
SettingT<GameSettingCollection> fCombatSpeakTauntChance("fCombatSpeakTauntChance", 0.01f);
}   // namespace f4m_142a1c090

// @f4 0x142a1c0f0
// `dynamic initializer for 'fCombatSplashDamageMaxSpeed''   combatformulas.cpp:104
namespace f4m_142a1c100 {
// src: PC_PDB_2019 0x142a1c100: fCombatSplashDamageMaxSpeed. One definition, two functions: its dynamic initializer 0x142a1c100 and its atexit
// destructor 0x142b964f0.
SettingT<GameSettingCollection> fCombatSplashDamageMaxSpeed("fCombatSplashDamageMaxSpeed", 3000.0f);
}   // namespace f4m_142a1c100

// @f4 0x142a1c160
// `dynamic initializer for 'fCombatSplashDamageMinDamage''   combatformulas.cpp:103
namespace f4m_142a1c170 {
// src: PC_PDB_2019 0x142a1c170: fCombatSplashDamageMinDamage. One definition, two functions: its dynamic initializer 0x142a1c170 and its atexit
// destructor 0x142b96530.
SettingT<GameSettingCollection> fCombatSplashDamageMinDamage("fCombatSplashDamageMinDamage", 20.0f);
}   // namespace f4m_142a1c170

// @f4 0x142a1c1d0
// `dynamic initializer for 'fCombatSplashDamageMinRadius''   combatformulas.cpp:102
namespace f4m_142a1c1e0 {
// src: PC_PDB_2019 0x142a1c1e0: fCombatSplashDamageMinRadius. One definition, two functions: its dynamic initializer 0x142a1c1e0 and its atexit
// destructor 0x142b96570.
SettingT<GameSettingCollection> fCombatSplashDamageMinRadius("fCombatSplashDamageMinRadius", 128.0f);
}   // namespace f4m_142a1c1e0

// @f4 0x142a1c240
// `dynamic initializer for 'fCombatStaffTimer''   combatformulas.cpp:507
namespace f4m_142a1c250 {
// src: PC_PDB_2019 0x142a1c250: fCombatStaffTimer. One definition, two functions: its dynamic initializer 0x142a1c250 and its atexit
// destructor 0x142b965b0.
SettingT<GameSettingCollection> fCombatStaffTimer("fCombatStaffTimer", 2.0f);
}   // namespace f4m_142a1c250

// @f4 0x142a1c2b0
// `dynamic initializer for 'fCombatStepAdvanceDistance''   combatformulas.cpp:497
namespace f4m_142a1c2c0 {
// src: PC_PDB_2019 0x142a1c2c0: fCombatStepAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a1c2c0 and its atexit
// destructor 0x142b965f0.
SettingT<GameSettingCollection> fCombatStepAdvanceDistance("fCombatStepAdvanceDistance", 128.0f);
}   // namespace f4m_142a1c2c0

// @f4 0x142a1c320
// `dynamic initializer for 'fCombatTeammateFollowRadiusBase''   combatformulas.cpp:178
namespace f4m_142a1c330 {
// src: PC_PDB_2019 0x142a1c330: fCombatTeammateFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1c330 and its atexit
// destructor 0x142b96630.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusBase("fCombatTeammateFollowRadiusBase", 512.0f);
}   // namespace f4m_142a1c330

// @f4 0x142a1c390
// `dynamic initializer for 'fCombatTeammateFollowRadiusMin''   combatformulas.cpp:177
namespace f4m_142a1c3a0 {
// src: PC_PDB_2019 0x142a1c3a0: fCombatTeammateFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1c3a0 and its atexit
// destructor 0x142b96670.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMin("fCombatTeammateFollowRadiusMin", 512.0f);
}   // namespace f4m_142a1c3a0

// @f4 0x142a1c400
// `dynamic initializer for 'fCombatTeammateFollowRadiusMult''   combatformulas.cpp:176
namespace f4m_142a1c410 {
// src: PC_PDB_2019 0x142a1c410: fCombatTeammateFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1c410 and its atexit
// destructor 0x142b966b0.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMult("fCombatTeammateFollowRadiusMult", 3.0f);
}   // namespace f4m_142a1c410

// @f4 0x142a1c470
// `dynamic initializer for 'fCombatThreatRatioUpdateTime''   combatformulas.cpp:255
namespace f4m_142a1c480 {
// src: PC_PDB_2019 0x142a1c480: fCombatThreatRatioUpdateTime. One definition, two functions: its dynamic initializer 0x142a1c480 and its atexit
// destructor 0x142b966f0.
SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime("fCombatThreatRatioUpdateTime", 5.0f);
}   // namespace f4m_142a1c480

// @f4 0x142a1c4e0
// `dynamic initializer for 'fCombatVulnerabilityMod''   combatformulas.cpp:840
namespace f4m_142a1c4f0 {
// src: PC_PDB_2019 0x142a1c4f0: fCombatVulnerabilityMod. One definition, two functions: its dynamic initializer 0x142a1c4f0 and its atexit
// destructor 0x142b96730.
SettingT<GameSettingCollection> fCombatVulnerabilityMod("fCombatVulnerabilityMod", 0.1f);
}   // namespace f4m_142a1c4f0

// @f4 0x142a1c550
// `dynamic initializer for 'fCombatYieldRetryTime''   combatformulas.cpp:252
namespace f4m_142a1c560 {
// src: PC_PDB_2019 0x142a1c560: fCombatYieldRetryTime. One definition, two functions: its dynamic initializer 0x142a1c560 and its atexit
// destructor 0x142b96770.
SettingT<GameSettingCollection> fCombatYieldRetryTime("fCombatYieldRetryTime", 600.0f);
}   // namespace f4m_142a1c560

// @f4 0x142a1c5c0
// `dynamic initializer for 'fCombatYieldTime''   combatformulas.cpp:251
namespace f4m_142a1c5d0 {
// src: PC_PDB_2019 0x142a1c5d0: fCombatYieldTime. One definition, two functions: its dynamic initializer 0x142a1c5d0 and its atexit
// destructor 0x142b967b0.
SettingT<GameSettingCollection> fCombatYieldTime("fCombatYieldTime", 10.0f);
}   // namespace f4m_142a1c5d0

// @f4 0x142a1c630
// `dynamic initializer for 'fCoverEvaluationLastSeenExpireTime''   combatformulas.cpp:131
namespace f4m_142a1c640 {
// src: PC_PDB_2019 0x142a1c640: fCoverEvaluationLastSeenExpireTime. One definition, two functions: its dynamic initializer 0x142a1c640 and its atexit
// destructor 0x142b967f0.
SettingT<GameSettingCollection> fCoverEvaluationLastSeenExpireTime("fCoverEvaluationLastSeenExpireTime", 5.0f);
}   // namespace f4m_142a1c640

// @f4 0x142a1c6a0
// `dynamic initializer for 'fCoverFiredProjectileExpireTime''   combatformulas.cpp:132
namespace f4m_142a1c6b0 {
// src: PC_PDB_2019 0x142a1c6b0: fCoverFiredProjectileExpireTime. One definition, two functions: its dynamic initializer 0x142a1c6b0 and its atexit
// destructor 0x142b96830.
SettingT<GameSettingCollection> fCoverFiredProjectileExpireTime("fCoverFiredProjectileExpireTime", 5.0f);
}   // namespace f4m_142a1c6b0

// @f4 0x142a1c710
// `dynamic initializer for 'fCoverFiringReloadClipPercent''   combatformulas.cpp:134
namespace f4m_142a1c720 {
// src: PC_PDB_2019 0x142a1c720: fCoverFiringReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c720 and its atexit
// destructor 0x142b96870.
SettingT<GameSettingCollection> fCoverFiringReloadClipPercent("fCoverFiringReloadClipPercent", 0.25f);
}   // namespace f4m_142a1c720

// @f4 0x142a1c780
// `dynamic initializer for 'fCoverWaitReloadClipPercent''   combatformulas.cpp:133
namespace f4m_142a1c790 {
// src: PC_PDB_2019 0x142a1c790: fCoverWaitReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c790 and its atexit
// destructor 0x142b968b0.
SettingT<GameSettingCollection> fCoverWaitReloadClipPercent("fCoverWaitReloadClipPercent", 0.33f);
}   // namespace f4m_142a1c790

// @f4 0x142a1c7f0
// `dynamic initializer for 'fCoveredAdvanceMinAdvanceDistanceMax''   combatformulas.cpp:169
namespace f4m_142a1c800 {
// src: PC_PDB_2019 0x142a1c800: fCoveredAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a1c800 and its atexit
// destructor 0x142b968f0.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMax("fCoveredAdvanceMinAdvanceDistanceMax", 512.0f);
}   // namespace f4m_142a1c800

// @f4 0x142a1c860
// `dynamic initializer for 'fCoveredAdvanceMinAdvanceDistanceMin''   combatformulas.cpp:168
namespace f4m_142a1c870 {
// src: PC_PDB_2019 0x142a1c870: fCoveredAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a1c870 and its atexit
// destructor 0x142b96930.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMin("fCoveredAdvanceMinAdvanceDistanceMin", 256.0f);
}   // namespace f4m_142a1c870

// @f4 0x142a1c8d0
// `dynamic initializer for 'fCreatureDefaultTurningSpeed''   combatformulas.cpp:633
namespace f4m_142a1c8e0 {
// src: PC_PDB_2019 0x142a1c8e0: fCreatureDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x142a1c8e0 and its atexit
// destructor 0x142b96970.
SettingT<GameSettingCollection> fCreatureDefaultTurningSpeed("fCreatureDefaultTurningSpeed", 45.0f);
}   // namespace f4m_142a1c8e0

// @f4 0x142a1c940
// `dynamic initializer for 'fCritEffectOnDeathPercent''   combatformulas.cpp:773
namespace f4m_142a1c950 {
// src: PC_PDB_2019 0x142a1c950: fCritEffectOnDeathPercent. One definition, two functions: its dynamic initializer 0x142a1c950 and its atexit
// destructor 0x142b969b0.
SettingT<GameSettingCollection> fCritEffectOnDeathPercent("fCritEffectOnDeathPercent", 10.0f);
}   // namespace f4m_142a1c950

// @f4 0x142a1c9b0
// `dynamic initializer for 'fDamageArmConditionBase''   combatformulas.cpp:766
namespace f4m_142a1c9c0 {
// src: PC_PDB_2019 0x142a1c9c0: fDamageArmConditionBase. One definition, two functions: its dynamic initializer 0x142a1c9c0 and its atexit
// destructor 0x142b969f0.
SettingT<GameSettingCollection> fDamageArmConditionBase("fDamageArmConditionBase", 0.2f);
}   // namespace f4m_142a1c9c0

// @f4 0x142a1ca20
// `dynamic initializer for 'fDamageArmConditionMult''   combatformulas.cpp:765
namespace f4m_142a1ca30 {
// src: PC_PDB_2019 0x142a1ca30: fDamageArmConditionMult. One definition, two functions: its dynamic initializer 0x142a1ca30 and its atexit
// destructor 0x142b96a30.
SettingT<GameSettingCollection> fDamageArmConditionMult("fDamageArmConditionMult", 0.8f);
}   // namespace f4m_142a1ca30

// @f4 0x142a1ca90
// `dynamic initializer for 'fDamageGunWeapCondBase''   combatformulas.cpp:755
namespace f4m_142a1caa0 {
// src: PC_PDB_2019 0x142a1caa0: fDamageGunWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1caa0 and its atexit
// destructor 0x142b96a70.
SettingT<GameSettingCollection> fDamageGunWeapCondBase("fDamageGunWeapCondBase", 0.0f);
}   // namespace f4m_142a1caa0

// @f4 0x142a1cb00
// `dynamic initializer for 'fDamageGunWeapCondMult''   combatformulas.cpp:756
namespace f4m_142a1cb10 {
// src: PC_PDB_2019 0x142a1cb10: fDamageGunWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cb10 and its atexit
// destructor 0x142b96ab0.
SettingT<GameSettingCollection> fDamageGunWeapCondMult("fDamageGunWeapCondMult", 1.0f);
}   // namespace f4m_142a1cb10

// @f4 0x142a1cb70
// `dynamic initializer for 'fDamageMeleeWeapCondBase''   combatformulas.cpp:757
namespace f4m_142a1cb80 {
// src: PC_PDB_2019 0x142a1cb80: fDamageMeleeWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1cb80 and its atexit
// destructor 0x142b96af0.
SettingT<GameSettingCollection> fDamageMeleeWeapCondBase("fDamageMeleeWeapCondBase", 0.0f);
}   // namespace f4m_142a1cb80

// @f4 0x142a1cbe0
// `dynamic initializer for 'fDamageMeleeWeapCondMult''   combatformulas.cpp:758
namespace f4m_142a1cbf0 {
// src: PC_PDB_2019 0x142a1cbf0: fDamageMeleeWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cbf0 and its atexit
// destructor 0x142b96b30.
SettingT<GameSettingCollection> fDamageMeleeWeapCondMult("fDamageMeleeWeapCondMult", 1.0f);
}   // namespace f4m_142a1cbf0

// @f4 0x142a1cc50
// `dynamic initializer for 'fDamagePCSkillMax''   combatformulas.cpp:754
namespace f4m_142a1cc60 {
// src: PC_PDB_2019 0x142a1cc60: fDamagePCSkillMax. One definition, two functions: its dynamic initializer 0x142a1cc60 and its atexit
// destructor 0x142b96b70.
SettingT<GameSettingCollection> fDamagePCSkillMax("fDamagePCSkillMax", 3.0f);
}   // namespace f4m_142a1cc60

// @f4 0x142a1ccc0
// `dynamic initializer for 'fDamagePCSkillMin''   combatformulas.cpp:753
namespace f4m_142a1ccd0 {
// src: PC_PDB_2019 0x142a1ccd0: fDamagePCSkillMin. One definition, two functions: its dynamic initializer 0x142a1ccd0 and its atexit
// destructor 0x142b96bb0.
SettingT<GameSettingCollection> fDamagePCSkillMin("fDamagePCSkillMin", 1.0f);
}   // namespace f4m_142a1ccd0

// @f4 0x142a1cd30
// `dynamic initializer for 'fDamageSkillMax''   combatformulas.cpp:752
namespace f4m_142a1cd40 {
// src: PC_PDB_2019 0x142a1cd40: fDamageSkillMax. One definition, two functions: its dynamic initializer 0x142a1cd40 and its atexit
// destructor 0x142b96bf0.
SettingT<GameSettingCollection> fDamageSkillMax("fDamageSkillMax", 3.0f);
}   // namespace f4m_142a1cd40

// @f4 0x142a1cda0
// `dynamic initializer for 'fDamageSkillMin''   combatformulas.cpp:751
namespace f4m_142a1cdb0 {
// src: PC_PDB_2019 0x142a1cdb0: fDamageSkillMin. One definition, two functions: its dynamic initializer 0x142a1cdb0 and its atexit
// destructor 0x142b96c30.
SettingT<GameSettingCollection> fDamageSkillMin("fDamageSkillMin", 1.0f);
}   // namespace f4m_142a1cdb0

// @f4 0x142a1ce10
// `dynamic initializer for 'fDamageSneakAttackMult''   combatformulas.cpp:762
namespace f4m_142a1ce20 {
// src: PC_PDB_2019 0x142a1ce20: fDamageSneakAttackMult. One definition, two functions: its dynamic initializer 0x142a1ce20 and its atexit
// destructor 0x142b96c70.
SettingT<GameSettingCollection> fDamageSneakAttackMult("fDamageSneakAttackMult", 4.0f);
}   // namespace f4m_142a1ce20

// @f4 0x142a1ce80
// `dynamic initializer for 'fDamageStrengthBase''   combatformulas.cpp:759
namespace f4m_142a1ce90 {
// src: PC_PDB_2019 0x142a1ce90: fDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1ce90 and its atexit
// destructor 0x142b96cb0.
SettingT<GameSettingCollection> fDamageStrengthBase("fDamageStrengthBase", 1.0f);
}   // namespace f4m_142a1ce90

// @f4 0x142a1cef0
// `dynamic initializer for 'fDamageStrengthMult''   combatformulas.cpp:760
namespace f4m_142a1cf00 {
// src: PC_PDB_2019 0x142a1cf00: fDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1cf00 and its atexit
// destructor 0x142b96cf0.
SettingT<GameSettingCollection> fDamageStrengthMult("fDamageStrengthMult", 1.0f);
}   // namespace f4m_142a1cf00

// @f4 0x142a1cf60
// `dynamic initializer for 'fDamageToArmorPercentage''   combatformulas.cpp:761
namespace f4m_142a1cf70 {
// src: PC_PDB_2019 0x142a1cf70: fDamageToArmorPercentage. One definition, two functions: its dynamic initializer 0x142a1cf70 and its atexit
// destructor 0x142b96d30.
SettingT<GameSettingCollection> fDamageToArmorPercentage("fDamageToArmorPercentage", 0.5f);
}   // namespace f4m_142a1cf70

// @f4 0x142a1cfd0
// `dynamic initializer for 'fDamageUnarmedPenalty''   combatformulas.cpp:763
namespace f4m_142a1cfe0 {
// src: PC_PDB_2019 0x142a1cfe0: fDamageUnarmedPenalty. One definition, two functions: its dynamic initializer 0x142a1cfe0 and its atexit
// destructor 0x142b96d70.
SettingT<GameSettingCollection> fDamageUnarmedPenalty("fDamageUnarmedPenalty", 0.2f);
}   // namespace f4m_142a1cfe0

// @f4 0x142a1d040
// `dynamic initializer for 'fDamageWeaponMult''   combatformulas.cpp:750
namespace f4m_142a1d050 {
// src: PC_PDB_2019 0x142a1d050: fDamageWeaponMult. One definition, two functions: its dynamic initializer 0x142a1d050 and its atexit
// destructor 0x142b96db0.
SettingT<GameSettingCollection> fDamageWeaponMult("fDamageWeaponMult", 1.0f);
}   // namespace f4m_142a1d050

// @f4 0x142a1d0b0
// `dynamic initializer for 'fDangerousObjectExplosionDamage''   combatformulas.cpp:109
namespace f4m_142a1d0c0 {
// src: PC_PDB_2019 0x142a1d0c0: fDangerousObjectExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d0c0 and its atexit
// destructor 0x142b96df0.
SettingT<GameSettingCollection> fDangerousObjectExplosionDamage("fDangerousObjectExplosionDamage", 25.0f);
}   // namespace f4m_142a1d0c0

// @f4 0x142a1d120
// `dynamic initializer for 'fDangerousObjectExplosionRadius''   combatformulas.cpp:110
namespace f4m_142a1d130 {
// src: PC_PDB_2019 0x142a1d130: fDangerousObjectExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d130 and its atexit
// destructor 0x142b96e30.
SettingT<GameSettingCollection> fDangerousObjectExplosionRadius("fDangerousObjectExplosionRadius", 100.0f);
}   // namespace f4m_142a1d130

// @f4 0x142a1d190
// `dynamic initializer for 'fDangerousProjectileExplosionDamage''   combatformulas.cpp:107
namespace f4m_142a1d1a0 {
// src: PC_PDB_2019 0x142a1d1a0: fDangerousProjectileExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d1a0 and its atexit
// destructor 0x142b96e70.
SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage("fDangerousProjectileExplosionDamage", 5.0f);
}   // namespace f4m_142a1d1a0

// @f4 0x142a1d200
// `dynamic initializer for 'fDangerousProjectileExplosionRadius''   combatformulas.cpp:108
namespace f4m_142a1d210 {
// src: PC_PDB_2019 0x142a1d210: fDangerousProjectileExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d210 and its atexit
// destructor 0x142b96eb0.
SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius("fDangerousProjectileExplosionRadius", 30.0f);
}   // namespace f4m_142a1d210

// @f4 0x142a1d270
// `dynamic initializer for 'fDeathForceDamageMax''   combatformulas.cpp:830
namespace f4m_142a1d280 {
// src: PC_PDB_2019 0x142a1d280: fDeathForceDamageMax. One definition, two functions: its dynamic initializer 0x142a1d280 and its atexit
// destructor 0x142b96ef0.
SettingT<GameSettingCollection> fDeathForceDamageMax("fDeathForceDamageMax", 50.0f);
}   // namespace f4m_142a1d280

// @f4 0x142a1d2e0
// `dynamic initializer for 'fDeathForceDamageMin''   combatformulas.cpp:829
namespace f4m_142a1d2f0 {
// src: PC_PDB_2019 0x142a1d2f0: fDeathForceDamageMin. One definition, two functions: its dynamic initializer 0x142a1d2f0 and its atexit
// destructor 0x142b96f30.
SettingT<GameSettingCollection> fDeathForceDamageMin("fDeathForceDamageMin", 0.0f);
}   // namespace f4m_142a1d2f0

// @f4 0x142a1d350
// `dynamic initializer for 'fDeathForceForceMax''   combatformulas.cpp:828
namespace f4m_142a1d360 {
// src: PC_PDB_2019 0x142a1d360: fDeathForceForceMax. One definition, two functions: its dynamic initializer 0x142a1d360 and its atexit
// destructor 0x142b96f70.
SettingT<GameSettingCollection> fDeathForceForceMax("fDeathForceForceMax", 85.0f);
}   // namespace f4m_142a1d360

// @f4 0x142a1d3c0
// `dynamic initializer for 'fDeathForceForceMin''   combatformulas.cpp:827
namespace f4m_142a1d3d0 {
// src: PC_PDB_2019 0x142a1d3d0: fDeathForceForceMin. One definition, two functions: its dynamic initializer 0x142a1d3d0 and its atexit
// destructor 0x142b96fb0.
SettingT<GameSettingCollection> fDeathForceForceMin("fDeathForceForceMin", 35.0f);
}   // namespace f4m_142a1d3d0

// @f4 0x142a1d430
// `dynamic initializer for 'fDeathForceMassBase''   combatformulas.cpp:837
namespace f4m_142a1d440 {
// src: PC_PDB_2019 0x142a1d440: fDeathForceMassBase. One definition, two functions: its dynamic initializer 0x142a1d440 and its atexit
// destructor 0x142b96ff0.
SettingT<GameSettingCollection> fDeathForceMassBase("fDeathForceMassBase", 3.0f);
}   // namespace f4m_142a1d440

// @f4 0x142a1d4a0
// `dynamic initializer for 'fDeathForceMassMult''   combatformulas.cpp:838
namespace f4m_142a1d4b0 {
// src: PC_PDB_2019 0x142a1d4b0: fDeathForceMassMult. One definition, two functions: its dynamic initializer 0x142a1d4b0 and its atexit
// destructor 0x142b97030.
SettingT<GameSettingCollection> fDeathForceMassMult("fDeathForceMassMult", 0.15f);
}   // namespace f4m_142a1d4b0

// @f4 0x142a1d510
// `dynamic initializer for 'fDeathForceRangedDamageMax''   combatformulas.cpp:835
namespace f4m_142a1d520 {
// src: PC_PDB_2019 0x142a1d520: fDeathForceRangedDamageMax. One definition, two functions: its dynamic initializer 0x142a1d520 and its atexit
// destructor 0x142b97070.
SettingT<GameSettingCollection> fDeathForceRangedDamageMax("fDeathForceRangedDamageMax", 10.0f);
}   // namespace f4m_142a1d520

// @f4 0x142a1d580
// `dynamic initializer for 'fDeathForceRangedDamageMin''   combatformulas.cpp:834
namespace f4m_142a1d590 {
// src: PC_PDB_2019 0x142a1d590: fDeathForceRangedDamageMin. One definition, two functions: its dynamic initializer 0x142a1d590 and its atexit
// destructor 0x142b970b0.
SettingT<GameSettingCollection> fDeathForceRangedDamageMin("fDeathForceRangedDamageMin", 0.1f);
}   // namespace f4m_142a1d590

// @f4 0x142a1d5f0
// `dynamic initializer for 'fDeathForceRangedForceMax''   combatformulas.cpp:833
namespace f4m_142a1d600 {
// src: PC_PDB_2019 0x142a1d600: fDeathForceRangedForceMax. One definition, two functions: its dynamic initializer 0x142a1d600 and its atexit
// destructor 0x142b970f0.
SettingT<GameSettingCollection> fDeathForceRangedForceMax("fDeathForceRangedForceMax", 40.0f);
}   // namespace f4m_142a1d600

// @f4 0x142a1d660
// `dynamic initializer for 'fDeathForceRangedForceMin''   combatformulas.cpp:832
namespace f4m_142a1d670 {
// src: PC_PDB_2019 0x142a1d670: fDeathForceRangedForceMin. One definition, two functions: its dynamic initializer 0x142a1d670 and its atexit
// destructor 0x142b97130.
SettingT<GameSettingCollection> fDeathForceRangedForceMin("fDeathForceRangedForceMin", 20.0f);
}   // namespace f4m_142a1d670

// @f4 0x142a1d6d0
// `dynamic initializer for 'fDeathForceSpellImpactMult''   combatformulas.cpp:836
namespace f4m_142a1d6e0 {
// src: PC_PDB_2019 0x142a1d6e0: fDeathForceSpellImpactMult. One definition, two functions: its dynamic initializer 0x142a1d6e0 and its atexit
// destructor 0x142b97170.
SettingT<GameSettingCollection> fDeathForceSpellImpactMult("fDeathForceSpellImpactMult", 2.0f);
}   // namespace f4m_142a1d6e0

// @f4 0x142a1d740
// `dynamic initializer for 'fDebrisFadeTime''   combatformulas.cpp:536
namespace f4m_142a1d750 {
// src: PC_PDB_2019 0x142a1d750: fDebrisFadeTime. One definition, two functions: its dynamic initializer 0x142a1d750 and its atexit
// destructor 0x142b971b0.
SettingT<GameSettingCollection> fDebrisFadeTime("fDebrisFadeTime", 1.0f);
}   // namespace f4m_142a1d750

// @f4 0x142a1d7b0
// `dynamic initializer for 'fDecapitateBloodTime''   combatformulas.cpp:609
namespace f4m_142a1d7c0 {
// src: PC_PDB_2019 0x142a1d7c0: fDecapitateBloodTime. One definition, two functions: its dynamic initializer 0x142a1d7c0 and its atexit
// destructor 0x142b971f0.
SettingT<GameSettingCollection> fDecapitateBloodTime("fDecapitateBloodTime", 5.0f);
}   // namespace f4m_142a1d7c0

// @f4 0x142a1d820
// `dynamic initializer for 'fDetectionEventExpireTime''   combatformulas.cpp:92
namespace f4m_142a1d830 {
// src: PC_PDB_2019 0x142a1d830: fDetectionEventExpireTime. One definition, two functions: its dynamic initializer 0x142a1d830 and its atexit
// destructor 0x142b97230.
SettingT<GameSettingCollection> fDetectionEventExpireTime("fDetectionEventExpireTime", 2.5f);
}   // namespace f4m_142a1d830

// @f4 0x142a1d890
// `dynamic initializer for 'fDispMeleeRoFHitsPerFile''   combatformulas.cpp:971
namespace f4m_142a1d8a0 {
// src: PC_PDB_2019 0x142a1d8a0: fDispMeleeRoFHitsPerFile. One definition, two functions: its dynamic initializer 0x142a1d8a0 and its atexit
// destructor 0x142b97270.
SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile("fDispMeleeRoFHitsPerFile", 5.0f);
}   // namespace f4m_142a1d8a0

// @f4 0x142a1d900
// `dynamic initializer for 'fDispRangeMaxRangeMult''   combatformulas.cpp:2704
namespace f4m_142a1d910 {
// src: PC_PDB_2019 0x142a1d910: fDispRangeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a1d910 and its atexit
// destructor 0x142b972b0.
SettingT<GameSettingCollection> fDispRangeMaxRangeMult("fDispRangeMaxRangeMult", 0.0f);
}   // namespace f4m_142a1d910

// @f4 0x142a1d970
// `dynamic initializer for 'fDispRangeMinRangeMult''   combatformulas.cpp:2703
namespace f4m_142a1d980 {
// src: PC_PDB_2019 0x142a1d980: fDispRangeMinRangeMult. One definition, two functions: its dynamic initializer 0x142a1d980 and its atexit
// destructor 0x142b972f0.
SettingT<GameSettingCollection> fDispRangeMinRangeMult("fDispRangeMinRangeMult", 0.0468f);
}   // namespace f4m_142a1d980

// @f4 0x142a1d9e0
// `dynamic initializer for 'fDispRoFMaxShotsPerSecond''   combatformulas.cpp:974
namespace f4m_142a1d9f0 {
// src: PC_PDB_2019 0x142a1d9f0: fDispRoFMaxShotsPerSecond. One definition, two functions: its dynamic initializer 0x142a1d9f0 and its atexit
// destructor 0x142b97330.
SettingT<GameSettingCollection> fDispRoFMaxShotsPerSecond("fDispRoFMaxShotsPerSecond", 10.0f);
}   // namespace f4m_142a1d9f0

// @f4 0x142a1da50
// `dynamic initializer for 'fDispRoFMult''   combatformulas.cpp:973
namespace f4m_142a1da60 {
// src: PC_PDB_2019 0x142a1da60: fDispRoFMult. One definition, two functions: its dynamic initializer 0x142a1da60 and its atexit
// destructor 0x142b97370.
SettingT<GameSettingCollection> fDispRoFMult("fDispRoFMult", 10.0f);
}   // namespace f4m_142a1da60

// @f4 0x142a1dac0
// `dynamic initializer for 'fDispRoFShotsPerFile''   combatformulas.cpp:972
namespace f4m_142a1dad0 {
// src: PC_PDB_2019 0x142a1dad0: fDispRoFShotsPerFile. One definition, two functions: its dynamic initializer 0x142a1dad0 and its atexit
// destructor 0x142b973b0.
SettingT<GameSettingCollection> fDispRoFShotsPerFile("fDispRoFShotsPerFile", 20.0f);
}   // namespace f4m_142a1dad0

// @f4 0x142a1db30
// `dynamic initializer for 'fEmbeddedWeaponSwitchChance''   combatformulas.cpp:135
namespace f4m_142a1db40 {
// src: PC_PDB_2019 0x142a1db40: fEmbeddedWeaponSwitchChance. One definition, two functions: its dynamic initializer 0x142a1db40 and its atexit
// destructor 0x142b973f0.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchChance("fEmbeddedWeaponSwitchChance", 0.5f);
}   // namespace f4m_142a1db40

// @f4 0x142a1dba0
// `dynamic initializer for 'fEmbeddedWeaponSwitchTime''   combatformulas.cpp:136
namespace f4m_142a1dbb0 {
// src: PC_PDB_2019 0x142a1dbb0: fEmbeddedWeaponSwitchTime. One definition, two functions: its dynamic initializer 0x142a1dbb0 and its atexit
// destructor 0x142b97430.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchTime("fEmbeddedWeaponSwitchTime", 5.0f);
}   // namespace f4m_142a1dbb0

// @f4 0x142a1dc10
// `dynamic initializer for 'fEnemyHealthBarTimer''   combatformulas.cpp:592
namespace f4m_142a1dc20 {
// src: PC_PDB_2019 0x142a1dc20: fEnemyHealthBarTimer. One definition, two functions: its dynamic initializer 0x142a1dc20 and its atexit
// destructor 0x142b97470.
SettingT<GameSettingCollection> fEnemyHealthBarTimer("fEnemyHealthBarTimer", 5.5f);
}   // namespace f4m_142a1dc20

// @f4 0x142a1dc80
// `dynamic initializer for 'fEnergyArmorBase''   combatformulas.cpp:1547
namespace f4m_142a1dc90 {
// src: PC_PDB_2019 0x142a1dc90: fEnergyArmorBase. One definition, two functions: its dynamic initializer 0x142a1dc90 and its atexit
// destructor 0x142b974b0.
SettingT<GameSettingCollection> fEnergyArmorBase("fEnergyArmorBase", 0.0f);
}   // namespace f4m_142a1dc90

// @f4 0x142a1dcf0
// `dynamic initializer for 'fEnergyArmorDmgReductionExp''   combatformulas.cpp:1548
namespace f4m_142a1dd00 {
// src: PC_PDB_2019 0x142a1dd00: fEnergyArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1dd00 and its atexit
// destructor 0x142b974f0.
SettingT<GameSettingCollection> fEnergyArmorDmgReductionExp("fEnergyArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a1dd00

// @f4 0x142a1dd60
// `dynamic initializer for 'fEnergyArmorFactor''   combatformulas.cpp:1546
namespace f4m_142a1dd70 {
// src: PC_PDB_2019 0x142a1dd70: fEnergyArmorFactor. One definition, two functions: its dynamic initializer 0x142a1dd70 and its atexit
// destructor 0x142b97530.
SettingT<GameSettingCollection> fEnergyArmorFactor("fEnergyArmorFactor", 1.0f);
}   // namespace f4m_142a1dd70

// @f4 0x142a1ddd0
// `dynamic initializer for 'fEnergyDamageBase''   combatformulas.cpp:1545
namespace f4m_142a1dde0 {
// src: PC_PDB_2019 0x142a1dde0: fEnergyDamageBase. One definition, two functions: its dynamic initializer 0x142a1dde0 and its atexit
// destructor 0x142b97570.
SettingT<GameSettingCollection> fEnergyDamageBase("fEnergyDamageBase", 0.0f);
}   // namespace f4m_142a1dde0

// @f4 0x142a1de40
// `dynamic initializer for 'fEnergyDamageFactor''   combatformulas.cpp:1544
namespace f4m_142a1de50 {
// src: PC_PDB_2019 0x142a1de50: fEnergyDamageFactor. One definition, two functions: its dynamic initializer 0x142a1de50 and its atexit
// destructor 0x142b975b0.
SettingT<GameSettingCollection> fEnergyDamageFactor("fEnergyDamageFactor", 1.0f);
}   // namespace f4m_142a1de50

// @f4 0x142a1deb0
// `dynamic initializer for 'fEnergyMaxDamageReduction''   combatformulas.cpp:1549
namespace f4m_142a1dec0 {
// src: PC_PDB_2019 0x142a1dec0: fEnergyMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1dec0 and its atexit
// destructor 0x142b975f0.
SettingT<GameSettingCollection> fEnergyMaxDamageReduction("fEnergyMaxDamageReduction", 0.85f);
}   // namespace f4m_142a1dec0

// @f4 0x142a1df20
// `dynamic initializer for 'fEnergyMinDamageReduction''   combatformulas.cpp:1550
namespace f4m_142a1df30 {
// src: PC_PDB_2019 0x142a1df30: fEnergyMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1df30 and its atexit
// destructor 0x142b97630.
SettingT<GameSettingCollection> fEnergyMinDamageReduction("fEnergyMinDamageReduction", 0.01f);
}   // namespace f4m_142a1df30

// @f4 0x142a1df90
// `dynamic initializer for 'fExplodeLimbRemovalDelay''   combatformulas.cpp:690
namespace f4m_142a1dfa0 {
// src: PC_PDB_2019 0x142a1dfa0: fExplodeLimbRemovalDelay. One definition, two functions: its dynamic initializer 0x142a1dfa0 and its atexit
// destructor 0x142b97670.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelay("fExplodeLimbRemovalDelay", 0.25f);
}   // namespace f4m_142a1dfa0

// @f4 0x142a1e000
// `dynamic initializer for 'fExplodeLimbRemovalDelayVATS''   combatformulas.cpp:691
namespace f4m_142a1e010 {
// src: PC_PDB_2019 0x142a1e010: fExplodeLimbRemovalDelayVATS. One definition, two functions: its dynamic initializer 0x142a1e010 and its atexit
// destructor 0x142b976b0.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelayVATS("fExplodeLimbRemovalDelayVATS", 0.25f);
}   // namespace f4m_142a1e010

// @f4 0x142a1e070
// `dynamic initializer for 'fExplosiveProjectileBlockedResetTime''   combatformulas.cpp:113
namespace f4m_142a1e080 {
// src: PC_PDB_2019 0x142a1e080: fExplosiveProjectileBlockedResetTime. One definition, two functions: its dynamic initializer 0x142a1e080 and its atexit
// destructor 0x142b976f0.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedResetTime("fExplosiveProjectileBlockedResetTime", 5.0f);
}   // namespace f4m_142a1e080

// @f4 0x142a1e0e0
// `dynamic initializer for 'fExplosiveProjectileBlockedWaitTime''   combatformulas.cpp:112
namespace f4m_142a1e0f0 {
// src: PC_PDB_2019 0x142a1e0f0: fExplosiveProjectileBlockedWaitTime. One definition, two functions: its dynamic initializer 0x142a1e0f0 and its atexit
// destructor 0x142b97730.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedWaitTime("fExplosiveProjectileBlockedWaitTime", 2.5f);
}   // namespace f4m_142a1e0f0

// @f4 0x142a1e150
// `dynamic initializer for 'fFireArmorBase''   combatformulas.cpp:1531
namespace f4m_142a1e160 {
// src: PC_PDB_2019 0x142a1e160: fFireArmorBase. One definition, two functions: its dynamic initializer 0x142a1e160 and its atexit
// destructor 0x142b97770.
SettingT<GameSettingCollection> fFireArmorBase("fFireArmorBase", 0.0f);
}   // namespace f4m_142a1e160

// @f4 0x142a1e1c0
// `dynamic initializer for 'fFireArmorDmgReductionExp''   combatformulas.cpp:1532
namespace f4m_142a1e1d0 {
// src: PC_PDB_2019 0x142a1e1d0: fFireArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e1d0 and its atexit
// destructor 0x142b977b0.
SettingT<GameSettingCollection> fFireArmorDmgReductionExp("fFireArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a1e1d0

// @f4 0x142a1e230
// `dynamic initializer for 'fFireArmorFactor''   combatformulas.cpp:1530
namespace f4m_142a1e240 {
// src: PC_PDB_2019 0x142a1e240: fFireArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e240 and its atexit
// destructor 0x142b977f0.
SettingT<GameSettingCollection> fFireArmorFactor("fFireArmorFactor", 1.0f);
}   // namespace f4m_142a1e240

// @f4 0x142a1e2a0
// `dynamic initializer for 'fFireDamageBase''   combatformulas.cpp:1529
namespace f4m_142a1e2b0 {
// src: PC_PDB_2019 0x142a1e2b0: fFireDamageBase. One definition, two functions: its dynamic initializer 0x142a1e2b0 and its atexit
// destructor 0x142b97830.
SettingT<GameSettingCollection> fFireDamageBase("fFireDamageBase", 0.0f);
}   // namespace f4m_142a1e2b0

// @f4 0x142a1e310
// `dynamic initializer for 'fFireDamageFactor''   combatformulas.cpp:1528
namespace f4m_142a1e320 {
// src: PC_PDB_2019 0x142a1e320: fFireDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e320 and its atexit
// destructor 0x142b97870.
SettingT<GameSettingCollection> fFireDamageFactor("fFireDamageFactor", 1.0f);
}   // namespace f4m_142a1e320

// @f4 0x142a1e380
// `dynamic initializer for 'fFireMaxDamageReduction''   combatformulas.cpp:1533
namespace f4m_142a1e390 {
// src: PC_PDB_2019 0x142a1e390: fFireMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e390 and its atexit
// destructor 0x142b978b0.
SettingT<GameSettingCollection> fFireMaxDamageReduction("fFireMaxDamageReduction", 0.85f);
}   // namespace f4m_142a1e390

// @f4 0x142a1e3f0
// `dynamic initializer for 'fFireMinDamageReduction''   combatformulas.cpp:1534
namespace f4m_142a1e400 {
// src: PC_PDB_2019 0x142a1e400: fFireMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e400 and its atexit
// destructor 0x142b978f0.
SettingT<GameSettingCollection> fFireMinDamageReduction("fFireMinDamageReduction", 0.01f);
}   // namespace f4m_142a1e400

// @f4 0x142a1e460
// `dynamic initializer for 'fFleeDistanceExterior''   combatformulas.cpp:509
namespace f4m_142a1e470 {
// src: PC_PDB_2019 0x142a1e470: fFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e470 and its atexit
// destructor 0x142b97930.
SettingT<GameSettingCollection> fFleeDistanceExterior("fFleeDistanceExterior", 2000.0f);
}   // namespace f4m_142a1e470

// @f4 0x142a1e4d0
// `dynamic initializer for 'fFleeDistanceInterior''   combatformulas.cpp:510
namespace f4m_142a1e4e0 {
// src: PC_PDB_2019 0x142a1e4e0: fFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e4e0 and its atexit
// destructor 0x142b97970.
SettingT<GameSettingCollection> fFleeDistanceInterior("fFleeDistanceInterior", 300.0f);
}   // namespace f4m_142a1e4e0

// @f4 0x142a1e540
// `dynamic initializer for 'fFleeDoneDistanceExterior''   combatformulas.cpp:511
namespace f4m_142a1e550 {
// src: PC_PDB_2019 0x142a1e550: fFleeDoneDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e550 and its atexit
// destructor 0x142b979b0.
SettingT<GameSettingCollection> fFleeDoneDistanceExterior("fFleeDoneDistanceExterior", 2500.0f);
}   // namespace f4m_142a1e550

// @f4 0x142a1e5b0
// `dynamic initializer for 'fFleeDoneDistanceInterior''   combatformulas.cpp:512
namespace f4m_142a1e5c0 {
// src: PC_PDB_2019 0x142a1e5c0: fFleeDoneDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e5c0 and its atexit
// destructor 0x142b979f0.
SettingT<GameSettingCollection> fFleeDoneDistanceInterior("fFleeDoneDistanceInterior", 600.0f);
}   // namespace f4m_142a1e5c0

// @f4 0x142a1e620
// `dynamic initializer for 'fFrostArmorBase''   combatformulas.cpp:1539
namespace f4m_142a1e630 {
// src: PC_PDB_2019 0x142a1e630: fFrostArmorBase. One definition, two functions: its dynamic initializer 0x142a1e630 and its atexit
// destructor 0x142b97a30.
SettingT<GameSettingCollection> fFrostArmorBase("fFrostArmorBase", 0.0f);
}   // namespace f4m_142a1e630

// @f4 0x142a1e690
// `dynamic initializer for 'fFrostArmorDmgReductionExp''   combatformulas.cpp:1540
namespace f4m_142a1e6a0 {
// src: PC_PDB_2019 0x142a1e6a0: fFrostArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e6a0 and its atexit
// destructor 0x142b97a70.
SettingT<GameSettingCollection> fFrostArmorDmgReductionExp("fFrostArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a1e6a0

// @f4 0x142a1e700
// `dynamic initializer for 'fFrostArmorFactor''   combatformulas.cpp:1538
namespace f4m_142a1e710 {
// src: PC_PDB_2019 0x142a1e710: fFrostArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e710 and its atexit
// destructor 0x142b97ab0.
SettingT<GameSettingCollection> fFrostArmorFactor("fFrostArmorFactor", 1.0f);
}   // namespace f4m_142a1e710

// @f4 0x142a1e770
// `dynamic initializer for 'fFrostDamageBase''   combatformulas.cpp:1537
namespace f4m_142a1e780 {
// src: PC_PDB_2019 0x142a1e780: fFrostDamageBase. One definition, two functions: its dynamic initializer 0x142a1e780 and its atexit
// destructor 0x142b97af0.
SettingT<GameSettingCollection> fFrostDamageBase("fFrostDamageBase", 0.0f);
}   // namespace f4m_142a1e780

// @f4 0x142a1e7e0
// `dynamic initializer for 'fFrostDamageFactor''   combatformulas.cpp:1536
namespace f4m_142a1e7f0 {
// src: PC_PDB_2019 0x142a1e7f0: fFrostDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e7f0 and its atexit
// destructor 0x142b97b30.
SettingT<GameSettingCollection> fFrostDamageFactor("fFrostDamageFactor", 1.0f);
}   // namespace f4m_142a1e7f0

// @f4 0x142a1e850
// `dynamic initializer for 'fFrostMaxDamageReduction''   combatformulas.cpp:1541
namespace f4m_142a1e860 {
// src: PC_PDB_2019 0x142a1e860: fFrostMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e860 and its atexit
// destructor 0x142b97b70.
SettingT<GameSettingCollection> fFrostMaxDamageReduction("fFrostMaxDamageReduction", 0.85f);
}   // namespace f4m_142a1e860

// @f4 0x142a1e8c0
// `dynamic initializer for 'fFrostMinDamageReduction''   combatformulas.cpp:1542
namespace f4m_142a1e8d0 {
// src: PC_PDB_2019 0x142a1e8d0: fFrostMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e8d0 and its atexit
// destructor 0x142b97bb0.
SettingT<GameSettingCollection> fFrostMinDamageReduction("fFrostMinDamageReduction", 0.01f);
}   // namespace f4m_142a1e8d0

// @f4 0x142a1e930
// `dynamic initializer for 'fGetHitPainMult''   combatformulas.cpp:678
namespace f4m_142a1e940 {
// src: PC_PDB_2019 0x142a1e940: fGetHitPainMult. One definition, two functions: its dynamic initializer 0x142a1e940 and its atexit
// destructor 0x142b97bf0.
SettingT<GameSettingCollection> fGetHitPainMult("fGetHitPainMult", 1.5f);
}   // namespace f4m_142a1e940

// @f4 0x142a1e9a0
// `dynamic initializer for 'fGrenadeAgeMax''   combatformulas.cpp:543
namespace f4m_142a1e9b0 {
// src: PC_PDB_2019 0x142a1e9b0: fGrenadeAgeMax. One definition, two functions: its dynamic initializer 0x142a1e9b0 and its atexit
// destructor 0x142b97c30.
SettingT<GameSettingCollection> fGrenadeAgeMax("fGrenadeAgeMax", 90.0f);
}   // namespace f4m_142a1e9b0

// @f4 0x142a1ea10
// `dynamic initializer for 'fGrenadeAngularDamping''   combatformulas.cpp:549
namespace f4m_142a1ea20 {
// src: PC_PDB_2019 0x142a1ea20: fGrenadeAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ea20 and its atexit
// destructor 0x142b97c70.
SettingT<GameSettingCollection> fGrenadeAngularDamping("fGrenadeAngularDamping", 3.0f);
}   // namespace f4m_142a1ea20

// @f4 0x142a1ea80
// `dynamic initializer for 'fGrenadeAngularVelocityMax''   combatformulas.cpp:545
namespace f4m_142a1ea90 {
// src: PC_PDB_2019 0x142a1ea90: fGrenadeAngularVelocityMax. One definition, two functions: its dynamic initializer 0x142a1ea90 and its atexit
// destructor 0x142b97cb0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMax("fGrenadeAngularVelocityMax", 1024.0f);
}   // namespace f4m_142a1ea90

// @f4 0x142a1eaf0
// `dynamic initializer for 'fGrenadeAngularVelocityMin''   combatformulas.cpp:544
namespace f4m_142a1eb00 {
// src: PC_PDB_2019 0x142a1eb00: fGrenadeAngularVelocityMin. One definition, two functions: its dynamic initializer 0x142a1eb00 and its atexit
// destructor 0x142b97cf0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMin("fGrenadeAngularVelocityMin", 256.0f);
}   // namespace f4m_142a1eb00

// @f4 0x142a1eb60
// `dynamic initializer for 'fGrenadeFriction''   combatformulas.cpp:580
namespace f4m_142a1eb70 {
// src: PC_PDB_2019 0x142a1eb70: fGrenadeFriction. One definition, two functions: its dynamic initializer 0x142a1eb70 and its atexit
// destructor 0x142b97d30.
SettingT<GameSettingCollection> fGrenadeFriction("fGrenadeFriction", 0.0f);
}   // namespace f4m_142a1eb70

// @f4 0x142a1ebd0
// `dynamic initializer for 'fGrenadeHighArcSpeedMult''   combatformulas.cpp:130
namespace f4m_142a1ebe0 {
// src: PC_PDB_2019 0x142a1ebe0: fGrenadeHighArcSpeedMult. One definition, two functions: its dynamic initializer 0x142a1ebe0 and its atexit
// destructor 0x142b97d70.
SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult("fGrenadeHighArcSpeedPercentage", 0.67f);
}   // namespace f4m_142a1ebe0

// @f4 0x142a1ec40
// `dynamic initializer for 'fGrenadeInitialAngularDamping''   combatformulas.cpp:547
namespace f4m_142a1ec50 {
// src: PC_PDB_2019 0x142a1ec50: fGrenadeInitialAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ec50 and its atexit
// destructor 0x142b97db0.
SettingT<GameSettingCollection> fGrenadeInitialAngularDamping("fGrenadeInitialAngularDamping", -1.0f);
}   // namespace f4m_142a1ec50

// @f4 0x142a1ecb0
// `dynamic initializer for 'fGrenadeInitialLinearDamping''   combatformulas.cpp:546
namespace f4m_142a1ecc0 {
// src: PC_PDB_2019 0x142a1ecc0: fGrenadeInitialLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ecc0 and its atexit
// destructor 0x142b97df0.
SettingT<GameSettingCollection> fGrenadeInitialLinearDamping("fGrenadeInitialLinearDamping", 0.0f);
}   // namespace f4m_142a1ecc0

// @f4 0x142a1ed20
// `dynamic initializer for 'fGrenadeLinearDamping''   combatformulas.cpp:548
namespace f4m_142a1ed30 {
// src: PC_PDB_2019 0x142a1ed30: fGrenadeLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ed30 and its atexit
// destructor 0x142b97e30.
SettingT<GameSettingCollection> fGrenadeLinearDamping("fGrenadeLinearDamping", 2.0f);
}   // namespace f4m_142a1ed30

// @f4 0x142a1ed90
// `dynamic initializer for 'fGrenadeRestitution''   combatformulas.cpp:579
namespace f4m_142a1eda0 {
// src: PC_PDB_2019 0x142a1eda0: fGrenadeRestitution. One definition, two functions: its dynamic initializer 0x142a1eda0 and its atexit
// destructor 0x142b97e70.
SettingT<GameSettingCollection> fGrenadeRestitution("fGrenadeRestitution", 0.0f);
}   // namespace f4m_142a1eda0

// @f4 0x142a1ee00
// `dynamic initializer for 'fGrenadeThrowHitFractionThreshold''   combatformulas.cpp:154
namespace f4m_142a1ee10 {
// src: PC_PDB_2019 0x142a1ee10: fGrenadeThrowHitFractionThreshold. One definition, two functions: its dynamic initializer 0x142a1ee10 and its atexit
// destructor 0x142b97eb0.
SettingT<GameSettingCollection> fGrenadeThrowHitFractionThreshold("fGrenadeThrowHitFractionThreshold", 0.8f);
}   // namespace f4m_142a1ee10

// @f4 0x142a1ee70
// `dynamic initializer for 'fGunDecalCameraDistance''   combatformulas.cpp:532
namespace f4m_142a1ee80 {
// src: PC_PDB_2019 0x142a1ee80: fGunDecalCameraDistance. One definition, two functions: its dynamic initializer 0x142a1ee80 and its atexit
// destructor 0x142b97ef0.
SettingT<GameSettingCollection> fGunDecalCameraDistance("fGunDecalCameraDistance", 2048.0f);
}   // namespace f4m_142a1ee80

// @f4 0x142a1eee0
// `dynamic initializer for 'fGunDownCollisionRadiusDown''   combatformulas.cpp:916
namespace f4m_142a1eef0 {
// src: PC_PDB_2019 0x142a1eef0: fGunDownCollisionRadiusDown. One definition, two functions: its dynamic initializer 0x142a1eef0 and its atexit
// destructor 0x142b97f30.
SettingT<GameSettingCollection> fGunDownCollisionRadiusDown("fGunDownCollisionRadiusDown", 10.0f);
}   // namespace f4m_142a1eef0

// @f4 0x142a1ef50
// `dynamic initializer for 'fGunDownCollisionRadiusUp''   combatformulas.cpp:915
namespace f4m_142a1ef60 {
// src: PC_PDB_2019 0x142a1ef60: fGunDownCollisionRadiusUp. One definition, two functions: its dynamic initializer 0x142a1ef60 and its atexit
// destructor 0x142b97f70.
SettingT<GameSettingCollection> fGunDownCollisionRadiusUp("fGunDownCollisionRadiusUp", 2.0f);
}   // namespace f4m_142a1ef60

// @f4 0x142a1efc0
// `dynamic initializer for 'fGunDownCollisionVerticalOffset''   combatformulas.cpp:917
namespace f4m_142a1efd0 {
// src: PC_PDB_2019 0x142a1efd0: fGunDownCollisionVerticalOffset. One definition, two functions: its dynamic initializer 0x142a1efd0 and its atexit
// destructor 0x142b97fb0.
SettingT<GameSettingCollection> fGunDownCollisionVerticalOffset("fGunDownCollisionVerticalOffset", 4.0f);
}   // namespace f4m_142a1efd0

// @f4 0x142a1f030
// `dynamic initializer for 'fGunDownCombatUpdateTimeDown''   combatformulas.cpp:912
namespace f4m_142a1f040 {
// src: PC_PDB_2019 0x142a1f040: fGunDownCombatUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f040 and its atexit
// destructor 0x142b97ff0.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeDown("fGunDownCombatUpdateTimeDown", 0.25f);
}   // namespace f4m_142a1f040

// @f4 0x142a1f0a0
// `dynamic initializer for 'fGunDownCombatUpdateTimeUp''   combatformulas.cpp:911
namespace f4m_142a1f0b0 {
// src: PC_PDB_2019 0x142a1f0b0: fGunDownCombatUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f0b0 and its atexit
// destructor 0x142b98030.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeUp("fGunDownCombatUpdateTimeUp", 0.05f);
}   // namespace f4m_142a1f0b0

// @f4 0x142a1f110
// `dynamic initializer for 'fGunDownRetryTime''   combatformulas.cpp:918
namespace f4m_142a1f120 {
// src: PC_PDB_2019 0x142a1f120: fGunDownRetryTime. One definition, two functions: its dynamic initializer 0x142a1f120 and its atexit
// destructor 0x142b98070.
SettingT<GameSettingCollection> fGunDownRetryTime("fGunDownRetryTime", 1.0f);
}   // namespace f4m_142a1f120

// @f4 0x142a1f180
// `dynamic initializer for 'fGunDownUpdateTimeDown''   combatformulas.cpp:914
namespace f4m_142a1f190 {
// src: PC_PDB_2019 0x142a1f190: fGunDownUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f190 and its atexit
// destructor 0x142b980b0.
SettingT<GameSettingCollection> fGunDownUpdateTimeDown("fGunDownUpdateTimeDown", 1.5f);
}   // namespace f4m_142a1f190

// @f4 0x142a1f1f0
// `dynamic initializer for 'fGunDownUpdateTimeUp''   combatformulas.cpp:913
namespace f4m_142a1f200 {
// src: PC_PDB_2019 0x142a1f200: fGunDownUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f200 and its atexit
// destructor 0x142b980f0.
SettingT<GameSettingCollection> fGunDownUpdateTimeUp("fGunDownUpdateTimeUp", 0.1f);
}   // namespace f4m_142a1f200

// @f4 0x142a1f260
// `dynamic initializer for 'fGunParticleCameraDistance''   combatformulas.cpp:533
namespace f4m_142a1f270 {
// src: PC_PDB_2019 0x142a1f270: fGunParticleCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f270 and its atexit
// destructor 0x142b98130.
SettingT<GameSettingCollection> fGunParticleCameraDistance("fGunParticleCameraDistance", 1024.0f);
}   // namespace f4m_142a1f270

// @f4 0x142a1f2d0
// `dynamic initializer for 'fGunPlayerRelaxedWaitTime''   combatformulas.cpp:920
namespace f4m_142a1f2e0 {
// src: PC_PDB_2019 0x142a1f2e0: fGunPlayerRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f2e0 and its atexit
// destructor 0x142b98170.
SettingT<GameSettingCollection> fGunPlayerRelaxedWaitTime("fGunPlayerRelaxedWaitTime", 6.0f);
}   // namespace f4m_142a1f2e0

// @f4 0x142a1f340
// `dynamic initializer for 'fGunReferenceSkill''   combatformulas.cpp:534
namespace f4m_142a1f350 {
// src: PC_PDB_2019 0x142a1f350: fGunReferenceSkill. One definition, two functions: its dynamic initializer 0x142a1f350 and its atexit
// destructor 0x142b981b0.
SettingT<GameSettingCollection> fGunReferenceSkill("fGunReferenceSkill", 0.0f);
}   // namespace f4m_142a1f350

// @f4 0x142a1f3b0
// `dynamic initializer for 'fGunRelaxedWaitTime''   combatformulas.cpp:919
namespace f4m_142a1f3c0 {
// src: PC_PDB_2019 0x142a1f3c0: fGunRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f3c0 and its atexit
// destructor 0x142b981f0.
SettingT<GameSettingCollection> fGunRelaxedWaitTime("fGunRelaxedWaitTime", 2.5f);
}   // namespace f4m_142a1f3c0

// @f4 0x142a1f420
// `dynamic initializer for 'fGunShellCameraDistance''   combatformulas.cpp:531
namespace f4m_142a1f430 {
// src: PC_PDB_2019 0x142a1f430: fGunShellCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f430 and its atexit
// destructor 0x142b98230.
SettingT<GameSettingCollection> fGunShellCameraDistance("fGunShellCameraDistance", 512.0f);
}   // namespace f4m_142a1f430

// @f4 0x142a1f490
// `dynamic initializer for 'fGunShellDirectionRandomize''   combatformulas.cpp:529
namespace f4m_142a1f4a0 {
// src: PC_PDB_2019 0x142a1f4a0: fGunShellDirectionRandomize. One definition, two functions: its dynamic initializer 0x142a1f4a0 and its atexit
// destructor 0x142b98270.
SettingT<GameSettingCollection> fGunShellDirectionRandomize("fGunShellDirectionRandomize", 0.1f);
}   // namespace f4m_142a1f4a0

// @f4 0x142a1f500
// `dynamic initializer for 'fGunShellEjectSpeed''   combatformulas.cpp:527
namespace f4m_142a1f510 {
// src: PC_PDB_2019 0x142a1f510: fGunShellEjectSpeed. One definition, two functions: its dynamic initializer 0x142a1f510 and its atexit
// destructor 0x142b982b0.
SettingT<GameSettingCollection> fGunShellEjectSpeed("fGunShellEjectSpeed", 100.0f);
}   // namespace f4m_142a1f510

// @f4 0x142a1f570
// `dynamic initializer for 'fGunShellLifetime''   combatformulas.cpp:528
namespace f4m_142a1f580 {
// src: PC_PDB_2019 0x142a1f580: fGunShellLifetime. One definition, two functions: its dynamic initializer 0x142a1f580 and its atexit
// destructor 0x142b982f0.
SettingT<GameSettingCollection> fGunShellLifetime("fGunShellLifetime", 5.0f);
}   // namespace f4m_142a1f580

// @f4 0x142a1f5e0
// `dynamic initializer for 'fGunShellRotateRandomize''   combatformulas.cpp:530
namespace f4m_142a1f5f0 {
// src: PC_PDB_2019 0x142a1f5f0: fGunShellRotateRandomize. One definition, two functions: its dynamic initializer 0x142a1f5f0 and its atexit
// destructor 0x142b98330.
SettingT<GameSettingCollection> fGunShellRotateRandomize("fGunShellRotateRandomize", 0.1f);
}   // namespace f4m_142a1f5f0

// @f4 0x142a1f650
// `dynamic initializer for 'fGunShellRotateSpeed''   combatformulas.cpp:526
namespace f4m_142a1f660 {
// src: PC_PDB_2019 0x142a1f660: fGunShellRotateSpeed. One definition, two functions: its dynamic initializer 0x142a1f660 and its atexit
// destructor 0x142b98370.
SettingT<GameSettingCollection> fGunShellRotateSpeed("fGunShellRotateSpeed", 300.0f);
}   // namespace f4m_142a1f660

// @f4 0x142a1f6c0
// `dynamic initializer for 'fHandDamageSkillBase''   combatformulas.cpp:460
namespace f4m_142a1f6d0 {
// src: PC_PDB_2019 0x142a1f6d0: fHandDamageSkillBase. One definition, two functions: its dynamic initializer 0x142a1f6d0 and its atexit
// destructor 0x142b983b0.
SettingT<GameSettingCollection> fHandDamageSkillBase("fHandDamageSkillBase", 0.0f);
}   // namespace f4m_142a1f6d0

// @f4 0x142a1f730
// `dynamic initializer for 'fHandDamageSkillMult''   combatformulas.cpp:461
namespace f4m_142a1f740 {
// src: PC_PDB_2019 0x142a1f740: fHandDamageSkillMult. One definition, two functions: its dynamic initializer 0x142a1f740 and its atexit
// destructor 0x142b983f0.
SettingT<GameSettingCollection> fHandDamageSkillMult("fHandDamageSkillMult", 1.0f);
}   // namespace f4m_142a1f740

// @f4 0x142a1f7a0
// `dynamic initializer for 'fHandDamageStrengthBase''   combatformulas.cpp:462
namespace f4m_142a1f7b0 {
// src: PC_PDB_2019 0x142a1f7b0: fHandDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1f7b0 and its atexit
// destructor 0x142b98430.
SettingT<GameSettingCollection> fHandDamageStrengthBase("fHandDamageStrengthBase", 0.0f);
}   // namespace f4m_142a1f7b0

// @f4 0x142a1f810
// `dynamic initializer for 'fHandDamageStrengthMult''   combatformulas.cpp:463
namespace f4m_142a1f820 {
// src: PC_PDB_2019 0x142a1f820: fHandDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1f820 and its atexit
// destructor 0x142b98470.
SettingT<GameSettingCollection> fHandDamageStrengthMult("fHandDamageStrengthMult", 0.75f);
}   // namespace f4m_142a1f820

// @f4 0x142a1f880
// `dynamic initializer for 'fHandHealthMax''   combatformulas.cpp:465
namespace f4m_142a1f890 {
// src: PC_PDB_2019 0x142a1f890: fHandHealthMax. One definition, two functions: its dynamic initializer 0x142a1f890 and its atexit
// destructor 0x142b984b0.
SettingT<GameSettingCollection> fHandHealthMax("fHandHealthMax", 20.0f);
}   // namespace f4m_142a1f890

// @f4 0x142a1f8f0
// `dynamic initializer for 'fHandHealthMin''   combatformulas.cpp:464
namespace f4m_142a1f900 {
// src: PC_PDB_2019 0x142a1f900: fHandHealthMin. One definition, two functions: its dynamic initializer 0x142a1f900 and its atexit
// destructor 0x142b984f0.
SettingT<GameSettingCollection> fHandHealthMin("fHandHealthMin", 1.0f);
}   // namespace f4m_142a1f900

// @f4 0x142a1f960
// `dynamic initializer for 'fHandReachDefault''   combatformulas.cpp:466
namespace f4m_142a1f970 {
// src: PC_PDB_2019 0x142a1f970: fHandReachDefault. One definition, two functions: its dynamic initializer 0x142a1f970 and its atexit
// destructor 0x142b98530.
SettingT<GameSettingCollection> fHandReachDefault("fHandReachDefault", 64.0f);
}   // namespace f4m_142a1f970

// @f4 0x142a1f9d0
// `dynamic initializer for 'fHitReactionTimer''   combatformulas.cpp:785
namespace f4m_142a1f9e0 {
// src: PC_PDB_2019 0x142a1f9e0: fHitReactionTimer. One definition, two functions: its dynamic initializer 0x142a1f9e0 and its atexit
// destructor 0x142b98570.
SettingT<GameSettingCollection> fHitReactionTimer("fHitReactionTimer", 0.2f);
}   // namespace f4m_142a1f9e0

// @f4 0x142a1fa40
// `dynamic initializer for 'fHomingTargetExpireSec''   combatformulas.cpp:285
namespace f4m_142a1fa50 {
// src: PC_PDB_2019 0x142a1fa50: fHomingTargetExpireSec. One definition, two functions: its dynamic initializer 0x142a1fa50 and its atexit
// destructor 0x142b985b0.
SettingT<GameSettingCollection> fHomingTargetExpireSec("fHomingTargetExpireSec", 5.0f);
}   // namespace f4m_142a1fa50

// @f4 0x142a1fab0
// `dynamic initializer for 'fIronSightsDOFMaxDist''   combatformulas.cpp:288
namespace f4m_142a1fac0 {
// src: PC_PDB_2019 0x142a1fac0: fIronSightsDOFMaxDist. One definition, two functions: its dynamic initializer 0x142a1fac0 and its atexit
// destructor 0x142b985f0.
SettingT<GameSettingCollection> fIronSightsDOFMaxDist("fIronSightsDOFMaxDist", 4000.0f);
}   // namespace f4m_142a1fac0

// @f4 0x142a1fb20
// `dynamic initializer for 'fIronSightsDOFMinMult''   combatformulas.cpp:293
namespace f4m_142a1fb30 {
// src: PC_PDB_2019 0x142a1fb30: fIronSightsDOFMinMult. One definition, two functions: its dynamic initializer 0x142a1fb30 and its atexit
// destructor 0x142b98630.
SettingT<GameSettingCollection> fIronSightsDOFMinMult("fIronSightsDOFMinMult", 0.125f);
}   // namespace f4m_142a1fb30

// @f4 0x142a1fb90
// `dynamic initializer for 'fIronSightsDOFRange''   combatformulas.cpp:290
namespace f4m_142a1fba0 {
// src: PC_PDB_2019 0x142a1fba0: fIronSightsDOFRange. One definition, two functions: its dynamic initializer 0x142a1fba0 and its atexit
// destructor 0x142b98670.
SettingT<GameSettingCollection> fIronSightsDOFRange("fIronSightsDOFRange", 1200.0f);
}   // namespace f4m_142a1fba0

// @f4 0x142a1fc00
// `dynamic initializer for 'fIronSightsDOFRateOfChange''   combatformulas.cpp:291
namespace f4m_142a1fc10 {
// src: PC_PDB_2019 0x142a1fc10: fIronSightsDOFRateOfChange. One definition, two functions: its dynamic initializer 0x142a1fc10 and its atexit
// destructor 0x142b986b0.
SettingT<GameSettingCollection> fIronSightsDOFRateOfChange("fIronSightsDOFRateOfChange", 7000.0f);
}   // namespace f4m_142a1fc10

// @f4 0x142a1fc70
// `dynamic initializer for 'fIronSightsDOFStrength''   combatformulas.cpp:289
namespace f4m_142a1fc80 {
// src: PC_PDB_2019 0x142a1fc80: fIronSightsDOFStrength. One definition, two functions: its dynamic initializer 0x142a1fc80 and its atexit
// destructor 0x142b986f0.
SettingT<GameSettingCollection> fIronSightsDOFStrength("fIronSightsDOFStrength", 0.5f);
}   // namespace f4m_142a1fc80

// @f4 0x142a1fce0
// `dynamic initializer for 'fIronSightsGunMotionBlur''   combatformulas.cpp:298
namespace f4m_142a1fcf0 {
// src: PC_PDB_2019 0x142a1fcf0: fIronSightsGunMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fcf0 and its atexit
// destructor 0x142b98730.
SettingT<GameSettingCollection> fIronSightsGunMotionBlur("fIronSightsGunMotionBlur", 0.1f);
}   // namespace f4m_142a1fcf0

// @f4 0x142a1fd50
// `dynamic initializer for 'fIronSightsMotionBlur''   combatformulas.cpp:297
namespace f4m_142a1fd60 {
// src: PC_PDB_2019 0x142a1fd60: fIronSightsMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fd60 and its atexit
// destructor 0x142b98770.
SettingT<GameSettingCollection> fIronSightsMotionBlur("fIronSightsMotionBlur", 0.15f);
}   // namespace f4m_142a1fd60

// @f4 0x142a1fdc0
// `dynamic initializer for 'fKillCamBaseOdds''   combatformulas.cpp:2306
namespace f4m_142a1fdd0 {
// src: PC_PDB_2019 0x142a1fdd0: fKillCamBaseOdds. One definition, two functions: its dynamic initializer 0x142a1fdd0 and its atexit
// destructor 0x142b987b0.
SettingT<GameSettingCollection> fKillCamBaseOdds("fKillCamBaseOdds", 0.1f);
}   // namespace f4m_142a1fdd0

// @f4 0x142a1fe30
// `dynamic initializer for 'fKillCamLevelBias''   combatformulas.cpp:2307
namespace f4m_142a1fe40 {
// src: PC_PDB_2019 0x142a1fe40: fKillCamLevelBias. One definition, two functions: its dynamic initializer 0x142a1fe40 and its atexit
// destructor 0x142b987f0.
SettingT<GameSettingCollection> fKillCamLevelBias("fKillCamLevelBias", 0.01f);
}   // namespace f4m_142a1fe40

// @f4 0x142a1fea0
// `dynamic initializer for 'fKillCamLevelFactor''   combatformulas.cpp:2310
namespace f4m_142a1feb0 {
// src: PC_PDB_2019 0x142a1feb0: fKillCamLevelFactor. One definition, two functions: its dynamic initializer 0x142a1feb0 and its atexit
// destructor 0x142b98830.
SettingT<GameSettingCollection> fKillCamLevelFactor("fKillCamLevelFactor", 0.5f);
}   // namespace f4m_142a1feb0

// @f4 0x142a1ff10
// `dynamic initializer for 'fKillCamLevelMaxBias''   combatformulas.cpp:2308
namespace f4m_142a1ff20 {
// src: PC_PDB_2019 0x142a1ff20: fKillCamLevelMaxBias. One definition, two functions: its dynamic initializer 0x142a1ff20 and its atexit
// destructor 0x142b98870.
SettingT<GameSettingCollection> fKillCamLevelMaxBias("fKillCamLevelMaxBias", 0.1f);
}   // namespace f4m_142a1ff20

// @f4 0x142a1ff80
// `dynamic initializer for 'fKillMoveMaxDuration''   combatformulas.cpp:746
namespace f4m_142a1ff90 {
// src: PC_PDB_2019 0x142a1ff90: fKillMoveMaxDuration. One definition, two functions: its dynamic initializer 0x142a1ff90 and its atexit
// destructor 0x142b988b0.
SettingT<GameSettingCollection> fKillMoveMaxDuration("fKillMoveMaxDuration", 10.0f);
}   // namespace f4m_142a1ff90

// @f4 0x142a1fff0
// `dynamic initializer for 'fKnockbackAgilBase''   combatformulas.cpp:795
namespace f4m_142a20000 {
// src: PC_PDB_2019 0x142a20000: fKnockbackAgilBase. One definition, two functions: its dynamic initializer 0x142a20000 and its atexit
// destructor 0x142b988f0.
SettingT<GameSettingCollection> fKnockbackAgilBase("fKnockbackAgilBase", 1.0f);
}   // namespace f4m_142a20000

// @f4 0x142a20060
// `dynamic initializer for 'fKnockbackAgilMult''   combatformulas.cpp:796
namespace f4m_142a20070 {
// src: PC_PDB_2019 0x142a20070: fKnockbackAgilMult. One definition, two functions: its dynamic initializer 0x142a20070 and its atexit
// destructor 0x142b98930.
SettingT<GameSettingCollection> fKnockbackAgilMult("fKnockbackAgilMult", -0.008f);
}   // namespace f4m_142a20070

// @f4 0x142a200d0
// `dynamic initializer for 'fKnockbackDamageBase''   combatformulas.cpp:797
namespace f4m_142a200e0 {
// src: PC_PDB_2019 0x142a200e0: fKnockbackDamageBase. One definition, two functions: its dynamic initializer 0x142a200e0 and its atexit
// destructor 0x142b98970.
SettingT<GameSettingCollection> fKnockbackDamageBase("fKnockbackDamageBase", 50.0f);
}   // namespace f4m_142a200e0

// @f4 0x142a20140
// `dynamic initializer for 'fKnockbackDamageMult''   combatformulas.cpp:798
namespace f4m_142a20150 {
// src: PC_PDB_2019 0x142a20150: fKnockbackDamageMult. One definition, two functions: its dynamic initializer 0x142a20150 and its atexit
// destructor 0x142b989b0.
SettingT<GameSettingCollection> fKnockbackDamageMult("fKnockbackDamageMult", 10.0f);
}   // namespace f4m_142a20150

// @f4 0x142a201b0
// `dynamic initializer for 'fKnockbackForceMax''   combatformulas.cpp:799
namespace f4m_142a201c0 {
// src: PC_PDB_2019 0x142a201c0: fKnockbackForceMax. One definition, two functions: its dynamic initializer 0x142a201c0 and its atexit
// destructor 0x142b989f0.
SettingT<GameSettingCollection> fKnockbackForceMax("fKnockbackForceMax", 512.0f);
}   // namespace f4m_142a201c0

// @f4 0x142a20220
// `dynamic initializer for 'fKnockbackTime''   combatformulas.cpp:800
namespace f4m_142a20230 {
// src: PC_PDB_2019 0x142a20230: fKnockbackTime. One definition, two functions: its dynamic initializer 0x142a20230 and its atexit
// destructor 0x142b98a30.
SettingT<GameSettingCollection> fKnockbackTime("fKnockbackTime", 1.0f);
}   // namespace f4m_142a20230

// @f4 0x142a20290
// `dynamic initializer for 'fKnockdownAgilBase''   combatformulas.cpp:788
namespace f4m_142a202a0 {
// src: PC_PDB_2019 0x142a202a0: fKnockdownAgilBase. One definition, two functions: its dynamic initializer 0x142a202a0 and its atexit
// destructor 0x142b98a70.
SettingT<GameSettingCollection> fKnockdownAgilBase("fKnockdownAgilBase", 0.0f);
}   // namespace f4m_142a202a0

// @f4 0x142a20300
// `dynamic initializer for 'fKnockdownAgilMult''   combatformulas.cpp:789
namespace f4m_142a20310 {
// src: PC_PDB_2019 0x142a20310: fKnockdownAgilMult. One definition, two functions: its dynamic initializer 0x142a20310 and its atexit
// destructor 0x142b98ab0.
SettingT<GameSettingCollection> fKnockdownAgilMult("fKnockdownAgilMult", 1.0f);
}   // namespace f4m_142a20310

// @f4 0x142a20370
// `dynamic initializer for 'fKnockdownBaseHealthThreshold''   combatformulas.cpp:851
namespace f4m_142a20380 {
// src: PC_PDB_2019 0x142a20380: fKnockdownBaseHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20380 and its atexit
// destructor 0x142b98af0.
SettingT<GameSettingCollection> fKnockdownBaseHealthThreshold("fKnockdownBaseHealthThreshold", 75.0f);
}   // namespace f4m_142a20380

// @f4 0x142a203e0
// `dynamic initializer for 'fKnockdownChance''   combatformulas.cpp:792
namespace f4m_142a203f0 {
// src: PC_PDB_2019 0x142a203f0: fKnockdownChance. One definition, two functions: its dynamic initializer 0x142a203f0 and its atexit
// destructor 0x142b98b30.
SettingT<GameSettingCollection> fKnockdownChance("fKnockdownChance", 0.25f);
}   // namespace f4m_142a203f0

// @f4 0x142a20450
// `dynamic initializer for 'fKnockdownCurrentHealthThreshold''   combatformulas.cpp:852
namespace f4m_142a20460 {
// src: PC_PDB_2019 0x142a20460: fKnockdownCurrentHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20460 and its atexit
// destructor 0x142b98b70.
SettingT<GameSettingCollection> fKnockdownCurrentHealthThreshold("fKnockdownCurrentHealthThreshold", 25.0f);
}   // namespace f4m_142a20460

// @f4 0x142a204c0
// `dynamic initializer for 'fKnockdownDamageBase''   combatformulas.cpp:790
namespace f4m_142a204d0 {
// src: PC_PDB_2019 0x142a204d0: fKnockdownDamageBase. One definition, two functions: its dynamic initializer 0x142a204d0 and its atexit
// destructor 0x142b98bb0.
SettingT<GameSettingCollection> fKnockdownDamageBase("fKnockdownDamageBase", 0.0f);
}   // namespace f4m_142a204d0

// @f4 0x142a20530
// `dynamic initializer for 'fKnockdownDamageMult''   combatformulas.cpp:791
namespace f4m_142a20540 {
// src: PC_PDB_2019 0x142a20540: fKnockdownDamageMult. One definition, two functions: its dynamic initializer 0x142a20540 and its atexit
// destructor 0x142b98bf0.
SettingT<GameSettingCollection> fKnockdownDamageMult("fKnockdownDamageMult", 0.3f);
}   // namespace f4m_142a20540

// @f4 0x142a205a0
// `dynamic initializer for 'fLargeProjectilePickBufferSize''   combatformulas.cpp:152
namespace f4m_142a205b0 {
// src: PC_PDB_2019 0x142a205b0: fLargeProjectilePickBufferSize. One definition, two functions: its dynamic initializer 0x142a205b0 and its atexit
// destructor 0x142b98c30.
SettingT<GameSettingCollection> fLargeProjectilePickBufferSize("fLargeProjectilePickBufferSize", 4.0f);
}   // namespace f4m_142a205b0

// @f4 0x142a20610
// `dynamic initializer for 'fLargeProjectileSize''   combatformulas.cpp:150
namespace f4m_142a20620 {
// src: PC_PDB_2019 0x142a20620: fLargeProjectileSize. One definition, two functions: its dynamic initializer 0x142a20620 and its atexit
// destructor 0x142b98c70.
SettingT<GameSettingCollection> fLargeProjectileSize("fLargeProjectileSize", 5.0f);
}   // namespace f4m_142a20620

// @f4 0x142a20680
// `dynamic initializer for 'fLimbArmorBase''   combatformulas.cpp:2347
namespace f4m_142a20690 {
// src: PC_PDB_2019 0x142a20690: fLimbArmorBase. One definition, two functions: its dynamic initializer 0x142a20690 and its atexit
// destructor 0x142b98cb0.
SettingT<GameSettingCollection> fLimbArmorBase("fLimbArmorBase", 0.0f);
}   // namespace f4m_142a20690

// @f4 0x142a206f0
// `dynamic initializer for 'fLimbArmorDmgReductionExp''   combatformulas.cpp:2348
namespace f4m_142a20700 {
// src: PC_PDB_2019 0x142a20700: fLimbArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a20700 and its atexit
// destructor 0x142b98cf0.
SettingT<GameSettingCollection> fLimbArmorDmgReductionExp("fLimbArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a20700

// @f4 0x142a20760
// `dynamic initializer for 'fLimbArmorFactor''   combatformulas.cpp:2346
namespace f4m_142a20770 {
// src: PC_PDB_2019 0x142a20770: fLimbArmorFactor. One definition, two functions: its dynamic initializer 0x142a20770 and its atexit
// destructor 0x142b98d30.
SettingT<GameSettingCollection> fLimbArmorFactor("fLimbArmorFactor", 1.0f);
}   // namespace f4m_142a20770

// @f4 0x142a207d0
// `dynamic initializer for 'fLimbDamageBase''   combatformulas.cpp:2345
namespace f4m_142a207e0 {
// src: PC_PDB_2019 0x142a207e0: fLimbDamageBase. One definition, two functions: its dynamic initializer 0x142a207e0 and its atexit
// destructor 0x142b98d70.
SettingT<GameSettingCollection> fLimbDamageBase("fLimbDamageBase", 0.0f);
}   // namespace f4m_142a207e0

// @f4 0x142a20840
// `dynamic initializer for 'fLimbDamageFactor''   combatformulas.cpp:2344
namespace f4m_142a20850 {
// src: PC_PDB_2019 0x142a20850: fLimbDamageFactor. One definition, two functions: its dynamic initializer 0x142a20850 and its atexit
// destructor 0x142b98db0.
SettingT<GameSettingCollection> fLimbDamageFactor("fLimbDamageFactor", 0.25f);
}   // namespace f4m_142a20850

// @f4 0x142a208b0
// `dynamic initializer for 'fLimbMaxDamageReduction''   combatformulas.cpp:2350
namespace f4m_142a208c0 {
// src: PC_PDB_2019 0x142a208c0: fLimbMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a208c0 and its atexit
// destructor 0x142b98df0.
SettingT<GameSettingCollection> fLimbMaxDamageReduction("fLimbMaxDamageReduction", 0.85f);
}   // namespace f4m_142a208c0

// @f4 0x142a20920
// `dynamic initializer for 'fLimbMinDamageReduction''   combatformulas.cpp:2349
namespace f4m_142a20930 {
// src: PC_PDB_2019 0x142a20930: fLimbMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a20930 and its atexit
// destructor 0x142b98e30.
SettingT<GameSettingCollection> fLimbMinDamageReduction("fLimbMinDamageReduction", 0.01f);
}   // namespace f4m_142a20930

// @f4 0x142a20990
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a209a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a209a0

// @f4 0x142a209b0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a209c0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a209c0

// @f4 0x142a209d0
// `dynamic initializer for 'fMeleeMovementRestrictionsUpdateTime''   combatformulas.cpp:155
namespace f4m_142a209e0 {
// src: PC_PDB_2019 0x142a209e0: fMeleeMovementRestrictionsUpdateTime. One definition, two functions: its dynamic initializer 0x142a209e0 and its atexit
// destructor 0x142b98e70.
SettingT<GameSettingCollection> fMeleeMovementRestrictionsUpdateTime("fMeleeMovementRestrictionsUpdateTime", 1.0f);
}   // namespace f4m_142a209e0

// @f4 0x142a20a40
// `dynamic initializer for 'fMeleeSweepViewAngleMult''   combatformulas.cpp:156
namespace f4m_142a20a50 {
// src: PC_PDB_2019 0x142a20a50: fMeleeSweepViewAngleMult. One definition, two functions: its dynamic initializer 0x142a20a50 and its atexit
// destructor 0x142b98eb0.
SettingT<GameSettingCollection> fMeleeSweepViewAngleMult("fMeleeSweepViewAngleMult", 2.0f);
}   // namespace f4m_142a20a50

// @f4 0x142a20ab0
// `dynamic initializer for 'fMineAgeMax''   combatformulas.cpp:551
namespace f4m_142a20ac0 {
// src: PC_PDB_2019 0x142a20ac0: fMineAgeMax. One definition, two functions: its dynamic initializer 0x142a20ac0 and its atexit
// destructor 0x142b98ef0.
SettingT<GameSettingCollection> fMineAgeMax("fMineAgeMax", 0.0f);
}   // namespace f4m_142a20ac0

// @f4 0x142a20b20
// `dynamic initializer for 'fMineAngularDamping''   combatformulas.cpp:553
namespace f4m_142a20b30 {
// src: PC_PDB_2019 0x142a20b30: fMineAngularDamping. One definition, two functions: its dynamic initializer 0x142a20b30 and its atexit
// destructor 0x142b98f30.
SettingT<GameSettingCollection> fMineAngularDamping("fMineAngularDamping", 10.0f);
}   // namespace f4m_142a20b30

// @f4 0x142a20b90
// `dynamic initializer for 'fMineExteriorRadiusMult''   combatformulas.cpp:573
namespace f4m_142a20ba0 {
// src: PC_PDB_2019 0x142a20ba0: fMineExteriorRadiusMult. One definition, two functions: its dynamic initializer 0x142a20ba0 and its atexit
// destructor 0x142b98f70.
SettingT<GameSettingCollection> fMineExteriorRadiusMult("fMineExteriorRadiusMult", 1.0f);
}   // namespace f4m_142a20ba0

// @f4 0x142a20c00
// `dynamic initializer for 'fMineLinearDamping''   combatformulas.cpp:552
namespace f4m_142a20c10 {
// src: PC_PDB_2019 0x142a20c10: fMineLinearDamping. One definition, two functions: its dynamic initializer 0x142a20c10 and its atexit
// destructor 0x142b98fb0.
SettingT<GameSettingCollection> fMineLinearDamping("fMineLinearDamping", 0.75f);
}   // namespace f4m_142a20c10

// @f4 0x142a20c70
// `dynamic initializer for 'fMinesBlinkFast''   combatformulas.cpp:590
namespace f4m_142a20c80 {
// src: PC_PDB_2019 0x142a20c80: fMinesBlinkFast. One definition, two functions: its dynamic initializer 0x142a20c80 and its atexit
// destructor 0x142b98ff0.
SettingT<GameSettingCollection> fMinesBlinkFast("fMinesBlinkFast", 0.1f);
}   // namespace f4m_142a20c80

// @f4 0x142a20ce0
// `dynamic initializer for 'fMinesBlinkMax''   combatformulas.cpp:588
namespace f4m_142a20cf0 {
// src: PC_PDB_2019 0x142a20cf0: fMinesBlinkMax. One definition, two functions: its dynamic initializer 0x142a20cf0 and its atexit
// destructor 0x142b99030.
SettingT<GameSettingCollection> fMinesBlinkMax("fMinesBlinkMax", 2.0f);
}   // namespace f4m_142a20cf0

// @f4 0x142a20d50
// `dynamic initializer for 'fMinesBlinkSlow''   combatformulas.cpp:589
namespace f4m_142a20d60 {
// src: PC_PDB_2019 0x142a20d60: fMinesBlinkSlow. One definition, two functions: its dynamic initializer 0x142a20d60 and its atexit
// destructor 0x142b99070.
SettingT<GameSettingCollection> fMinesBlinkSlow("fMinesBlinkSlow", 0.25f);
}   // namespace f4m_142a20d60

// @f4 0x142a20dc0
// `dynamic initializer for 'fMinesDelayMin''   combatformulas.cpp:587
namespace f4m_142a20dd0 {
// src: PC_PDB_2019 0x142a20dd0: fMinesDelayMin. One definition, two functions: its dynamic initializer 0x142a20dd0 and its atexit
// destructor 0x142b990b0.
SettingT<GameSettingCollection> fMinesDelayMin("fMinesDelayMin", 0.1f);
}   // namespace f4m_142a20dd0

// @f4 0x142a20e30
// `dynamic initializer for 'fMissileIgnoreNearCollisionDist''   combatformulas.cpp:824
namespace f4m_142a20e40 {
// src: PC_PDB_2019 0x142a20e40: fMissileIgnoreNearCollisionDist. One definition, two functions: its dynamic initializer 0x142a20e40 and its atexit
// destructor 0x142b990f0.
SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist("fMissileIgnoreNearCollisionDist", 300.0f);
}   // namespace f4m_142a20e40

// @f4 0x142a20ea0
// `dynamic initializer for 'fMissileSeekStrength''   combatformulas.cpp:823
namespace f4m_142a20eb0 {
// src: PC_PDB_2019 0x142a20eb0: fMissileSeekStrength. One definition, two functions: its dynamic initializer 0x142a20eb0 and its atexit
// destructor 0x142b99130.
SettingT<GameSettingCollection> fMissileSeekStrength("fMissileSeekStrength", 0.00084f);
}   // namespace f4m_142a20eb0

// @f4 0x142a20f10
// `dynamic initializer for 'fMotionBlur''   combatformulas.cpp:299
namespace f4m_142a20f20 {
// src: PC_PDB_2019 0x142a20f20: fMotionBlur. One definition, two functions: its dynamic initializer 0x142a20f20 and its atexit
// destructor 0x142b99170.
SettingT<GameSettingCollection> fMotionBlur("fMotionBlur", 0.0f);
}   // namespace f4m_142a20f20

// @f4 0x142a20f80
// `dynamic initializer for 'fMovementNearTargetAvoidCost''   combatformulas.cpp:141
namespace f4m_142a20f90 {
// src: PC_PDB_2019 0x142a20f90: fMovementNearTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a20f90 and its atexit
// destructor 0x142b991b0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidCost("fMovementNearTargetAvoidCost", 25.0f);
}   // namespace f4m_142a20f90

// @f4 0x142a20ff0
// `dynamic initializer for 'fMovementNearTargetAvoidRadius''   combatformulas.cpp:140
namespace f4m_142a21000 {
// src: PC_PDB_2019 0x142a21000: fMovementNearTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a21000 and its atexit
// destructor 0x142b991f0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidRadius("fMovementNearTargetAvoidRadius", 64.0f);
}   // namespace f4m_142a21000

// @f4 0x142a21060
// `dynamic initializer for 'fMovementTargetAvoidCost''   combatformulas.cpp:139
namespace f4m_142a21070 {
// src: PC_PDB_2019 0x142a21070: fMovementTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a21070 and its atexit
// destructor 0x142b99230.
SettingT<GameSettingCollection> fMovementTargetAvoidCost("fMovementTargetAvoidCost", 25.0f);
}   // namespace f4m_142a21070

// @f4 0x142a210d0
// `dynamic initializer for 'fMovementTargetAvoidRadius''   combatformulas.cpp:138
namespace f4m_142a210e0 {
// src: PC_PDB_2019 0x142a210e0: fMovementTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a210e0 and its atexit
// destructor 0x142b99270.
SettingT<GameSettingCollection> fMovementTargetAvoidRadius("fMovementTargetAvoidRadius", 512.0f);
}   // namespace f4m_142a210e0

// @f4 0x142a21140
// `dynamic initializer for 'fMovementTargetAvoidRadiusMult''   combatformulas.cpp:137
namespace f4m_142a21150 {
// src: PC_PDB_2019 0x142a21150: fMovementTargetAvoidRadiusMult. One definition, two functions: its dynamic initializer 0x142a21150 and its atexit
// destructor 0x142b992b0.
SettingT<GameSettingCollection> fMovementTargetAvoidRadiusMult("fMovementTargetAvoidRadiusMult", 1.25f);
}   // namespace f4m_142a21150

// @f4 0x142a211b0
// `dynamic initializer for 'fObjectMotionBlur''   combatformulas.cpp:300
namespace f4m_142a211c0 {
// src: PC_PDB_2019 0x142a211c0: fObjectMotionBlur. One definition, two functions: its dynamic initializer 0x142a211c0 and its atexit
// destructor 0x142b992f0.
SettingT<GameSettingCollection> fObjectMotionBlur("fObjectMotionBlur", 100.0f);
}   // namespace f4m_142a211c0

// @f4 0x142a21220
// `dynamic initializer for 'fPerkGrenadeTrajectoryAimDistance''   combatformulas.cpp:963
namespace f4m_142a21230 {
// src: PC_PDB_2019 0x142a21230: fPerkGrenadeTrajectoryAimDistance. One definition, two functions: its dynamic initializer 0x142a21230 and its atexit
// destructor 0x142b99330.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryAimDistance("fPerkGrenadeTrajectoryAimDistance", 8192.0f);
}   // namespace f4m_142a21230

// @f4 0x142a21290
// `dynamic initializer for 'fPerkGrenadeTrajectorySplineSegmentLength''   combatformulas.cpp:959
namespace f4m_142a212a0 {
// src: PC_PDB_2019 0x142a212a0: fPerkGrenadeTrajectorySplineSegmentLength. One definition, two functions: its dynamic initializer 0x142a212a0 and its atexit
// destructor 0x142b99370.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLength("fPerkGrenadeTrajectorySplineSegmentLength", 1.0f);
}   // namespace f4m_142a212a0

// @f4 0x142a21300
// `dynamic initializer for 'fPerkGrenadeTrajectorySplineSegmentLengthMult''   combatformulas.cpp:960
namespace f4m_142a21310 {
// src: PC_PDB_2019 0x142a21310: fPerkGrenadeTrajectorySplineSegmentLengthMult. One definition, two functions: its dynamic initializer 0x142a21310 and its atexit
// destructor 0x142b993b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLengthMult("fPerkGrenadeTrajectorySplineSegmentLengthMult", 1.1f);
}   // namespace f4m_142a21310

// @f4 0x142a21370
// `dynamic initializer for 'fPerkGrenadeTrajectorySplineThickness''   combatformulas.cpp:961
namespace f4m_142a21380 {
// src: PC_PDB_2019 0x142a21380: fPerkGrenadeTrajectorySplineThickness. One definition, two functions: its dynamic initializer 0x142a21380 and its atexit
// destructor 0x142b993f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineThickness("fPerkGrenadeTrajectorySplineThickness", 2.0f);
}   // namespace f4m_142a21380

// @f4 0x142a213e0
// `dynamic initializer for 'fPerkGrenadeTrajectoryStartHeightOffset''   combatformulas.cpp:962
namespace f4m_142a213f0 {
// src: PC_PDB_2019 0x142a213f0: fPerkGrenadeTrajectoryStartHeightOffset. One definition, two functions: its dynamic initializer 0x142a213f0 and its atexit
// destructor 0x142b99430.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartHeightOffset("fPerkGrenadeTrajectoryStartHeightOffset", -65536.0f);
}   // namespace f4m_142a213f0

// @f4 0x142a21450
// `dynamic initializer for 'fPerkGrenadeTrajectoryStartOffsetX''   combatformulas.cpp:964
namespace f4m_142a21460 {
// src: PC_PDB_2019 0x142a21460: fPerkGrenadeTrajectoryStartOffsetX. One definition, two functions: its dynamic initializer 0x142a21460 and its atexit
// destructor 0x142b99470.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetX("fPerkGrenadeTrajectoryStartOffsetX", -44.0f);
}   // namespace f4m_142a21460

// @f4 0x142a214c0
// `dynamic initializer for 'fPerkGrenadeTrajectoryStartOffsetY''   combatformulas.cpp:965
namespace f4m_142a214d0 {
// src: PC_PDB_2019 0x142a214d0: fPerkGrenadeTrajectoryStartOffsetY. One definition, two functions: its dynamic initializer 0x142a214d0 and its atexit
// destructor 0x142b994b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetY("fPerkGrenadeTrajectoryStartOffsetY", 12.0f);
}   // namespace f4m_142a214d0

// @f4 0x142a21530
// `dynamic initializer for 'fPerkGrenadeTrajectoryStartOffsetZ''   combatformulas.cpp:966
namespace f4m_142a21540 {
// src: PC_PDB_2019 0x142a21540: fPerkGrenadeTrajectoryStartOffsetZ. One definition, two functions: its dynamic initializer 0x142a21540 and its atexit
// destructor 0x142b994f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetZ("fPerkGrenadeTrajectoryStartOffsetZ", -16.0f);
}   // namespace f4m_142a21540

// @f4 0x142a215a0
// `dynamic initializer for 'fPerkGrenadeTrajectoryStartTangentEndLength''   combatformulas.cpp:969
namespace f4m_142a215b0 {
// src: PC_PDB_2019 0x142a215b0: fPerkGrenadeTrajectoryStartTangentEndLength. One definition, two functions: its dynamic initializer 0x142a215b0 and its atexit
// destructor 0x142b99530.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentEndLength("fPerkGrenadeTrajectoryStartTangentEndLength", 50.0f);
}   // namespace f4m_142a215b0

// @f4 0x142a21610
// `dynamic initializer for 'fPerkGrenadeTrajectoryStartTangentStartLength''   combatformulas.cpp:968
namespace f4m_142a21620 {
// src: PC_PDB_2019 0x142a21620: fPerkGrenadeTrajectoryStartTangentStartLength. One definition, two functions: its dynamic initializer 0x142a21620 and its atexit
// destructor 0x142b99570.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentStartLength("fPerkGrenadeTrajectoryStartTangentStartLength", 30.0f);
}   // namespace f4m_142a21620

// @f4 0x142a21680
// `dynamic initializer for 'fPerkLightArmorMasterRatingMult''   combatformulas.cpp:629
namespace f4m_142a21690 {
// src: PC_PDB_2019 0x142a21690: fPerkLightArmorMasterRatingMult. One definition, two functions: its dynamic initializer 0x142a21690 and its atexit
// destructor 0x142b995b0.
SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult("fPerkLightArmorMasterRatingMult", 1.5f);
}   // namespace f4m_142a21690

// @f4 0x142a216f0
// `dynamic initializer for 'fPhysicalArmorBase''   combatformulas.cpp:1523
namespace f4m_142a21700 {
// src: PC_PDB_2019 0x142a21700: fPhysicalArmorBase. One definition, two functions: its dynamic initializer 0x142a21700 and its atexit
// destructor 0x142b995f0.
SettingT<GameSettingCollection> fPhysicalArmorBase("fPhysicalArmorBase", 0.0f);
}   // namespace f4m_142a21700

// @f4 0x142a21760
// `dynamic initializer for 'fPhysicalArmorDmgReductionExp''   combatformulas.cpp:1524
namespace f4m_142a21770 {
// src: PC_PDB_2019 0x142a21770: fPhysicalArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a21770 and its atexit
// destructor 0x142b99630.
SettingT<GameSettingCollection> fPhysicalArmorDmgReductionExp("fPhysicalArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a21770

// @f4 0x142a217d0
// `dynamic initializer for 'fPhysicalArmorFactor''   combatformulas.cpp:1522
namespace f4m_142a217e0 {
// src: PC_PDB_2019 0x142a217e0: fPhysicalArmorFactor. One definition, two functions: its dynamic initializer 0x142a217e0 and its atexit
// destructor 0x142b99670.
SettingT<GameSettingCollection> fPhysicalArmorFactor("fPhysicalArmorFactor", 1.0f);
}   // namespace f4m_142a217e0

// @f4 0x142a21840
// `dynamic initializer for 'fPhysicalDamageBase''   combatformulas.cpp:1521
namespace f4m_142a21850 {
// src: PC_PDB_2019 0x142a21850: fPhysicalDamageBase. One definition, two functions: its dynamic initializer 0x142a21850 and its atexit
// destructor 0x142b996b0.
SettingT<GameSettingCollection> fPhysicalDamageBase("fPhysicalDamageBase", 0.0f);
}   // namespace f4m_142a21850

// @f4 0x142a218b0
// `dynamic initializer for 'fPhysicalDamageFactor''   combatformulas.cpp:1520
namespace f4m_142a218c0 {
// src: PC_PDB_2019 0x142a218c0: fPhysicalDamageFactor. One definition, two functions: its dynamic initializer 0x142a218c0 and its atexit
// destructor 0x142b996f0.
SettingT<GameSettingCollection> fPhysicalDamageFactor("fPhysicalDamageFactor", 1.0f);
}   // namespace f4m_142a218c0

// @f4 0x142a21920
// `dynamic initializer for 'fPhysicalMaxDamageReduction''   combatformulas.cpp:1525
namespace f4m_142a21930 {
// src: PC_PDB_2019 0x142a21930: fPhysicalMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a21930 and its atexit
// destructor 0x142b99730.
SettingT<GameSettingCollection> fPhysicalMaxDamageReduction("fPhysicalMaxDamageReduction", 0.85f);
}   // namespace f4m_142a21930

// @f4 0x142a21990
// `dynamic initializer for 'fPhysicalMinDamageReduction''   combatformulas.cpp:1526
namespace f4m_142a219a0 {
// src: PC_PDB_2019 0x142a219a0: fPhysicalMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a219a0 and its atexit
// destructor 0x142b99770.
SettingT<GameSettingCollection> fPhysicalMinDamageReduction("fPhysicalMinDamageReduction", 0.01f);
}   // namespace f4m_142a219a0

// @f4 0x142a21a00
// `dynamic initializer for 'fPhysicsDamage1Damage''   combatformulas.cpp:670
namespace f4m_142a21a10 {
// src: PC_PDB_2019 0x142a21a10: fPhysicsDamage1Damage. One definition, two functions: its dynamic initializer 0x142a21a10 and its atexit
// destructor 0x142b997b0.
SettingT<GameSettingCollection> fPhysicsDamage1Damage("fPhysicsDamage1Damage", 1.0f);
}   // namespace f4m_142a21a10

// @f4 0x142a21a70
// `dynamic initializer for 'fPhysicsDamage1Mass''   combatformulas.cpp:667
namespace f4m_142a21a80 {
// src: PC_PDB_2019 0x142a21a80: fPhysicsDamage1Mass. One definition, two functions: its dynamic initializer 0x142a21a80 and its atexit
// destructor 0x142b997f0.
SettingT<GameSettingCollection> fPhysicsDamage1Mass("fPhysicsDamage1Mass", 10.0f);
}   // namespace f4m_142a21a80

// @f4 0x142a21ae0
// `dynamic initializer for 'fPhysicsDamage2Damage''   combatformulas.cpp:671
namespace f4m_142a21af0 {
// src: PC_PDB_2019 0x142a21af0: fPhysicsDamage2Damage. One definition, two functions: its dynamic initializer 0x142a21af0 and its atexit
// destructor 0x142b99830.
SettingT<GameSettingCollection> fPhysicsDamage2Damage("fPhysicsDamage2Damage", 5.0f);
}   // namespace f4m_142a21af0

// @f4 0x142a21b50
// `dynamic initializer for 'fPhysicsDamage2Mass''   combatformulas.cpp:668
namespace f4m_142a21b60 {
// src: PC_PDB_2019 0x142a21b60: fPhysicsDamage2Mass. One definition, two functions: its dynamic initializer 0x142a21b60 and its atexit
// destructor 0x142b99870.
SettingT<GameSettingCollection> fPhysicsDamage2Mass("fPhysicsDamage2Mass", 50.0f);
}   // namespace f4m_142a21b60

// @f4 0x142a21bc0
// `dynamic initializer for 'fPhysicsDamage3Damage''   combatformulas.cpp:672
namespace f4m_142a21bd0 {
// src: PC_PDB_2019 0x142a21bd0: fPhysicsDamage3Damage. One definition, two functions: its dynamic initializer 0x142a21bd0 and its atexit
// destructor 0x142b998b0.
SettingT<GameSettingCollection> fPhysicsDamage3Damage("fPhysicsDamage3Damage", 10.0f);
}   // namespace f4m_142a21bd0

// @f4 0x142a21c30
// `dynamic initializer for 'fPhysicsDamage3Mass''   combatformulas.cpp:669
namespace f4m_142a21c40 {
// src: PC_PDB_2019 0x142a21c40: fPhysicsDamage3Mass. One definition, two functions: its dynamic initializer 0x142a21c40 and its atexit
// destructor 0x142b998f0.
SettingT<GameSettingCollection> fPhysicsDamage3Mass("fPhysicsDamage3Mass", 100.0f);
}   // namespace f4m_142a21c40

// @f4 0x142a21ca0
// `dynamic initializer for 'fPhysicsDamageSpeedBase''   combatformulas.cpp:674
namespace f4m_142a21cb0 {
// src: PC_PDB_2019 0x142a21cb0: fPhysicsDamageSpeedBase. One definition, two functions: its dynamic initializer 0x142a21cb0 and its atexit
// destructor 0x142b99930.
SettingT<GameSettingCollection> fPhysicsDamageSpeedBase("fPhysicsDamageSpeedBase", 1.0f);
}   // namespace f4m_142a21cb0

// @f4 0x142a21d10
// `dynamic initializer for 'fPhysicsDamageSpeedMin''   combatformulas.cpp:676
namespace f4m_142a21d20 {
// src: PC_PDB_2019 0x142a21d20: fPhysicsDamageSpeedMin. One definition, two functions: its dynamic initializer 0x142a21d20 and its atexit
// destructor 0x142b99970.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMin("fPhysicsDamageSpeedMin", 500.0f);
}   // namespace f4m_142a21d20

// @f4 0x142a21d80
// `dynamic initializer for 'fPhysicsDamageSpeedMult''   combatformulas.cpp:675
namespace f4m_142a21d90 {
// src: PC_PDB_2019 0x142a21d90: fPhysicsDamageSpeedMult. One definition, two functions: its dynamic initializer 0x142a21d90 and its atexit
// destructor 0x142b999b0.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMult("fPhysicsDamageSpeedMult", 0.0001f);
}   // namespace f4m_142a21d90

// @f4 0x142a21df0
// `dynamic initializer for 'fPickupItemDistanceFudge''   combatformulas.cpp:129
namespace f4m_142a21e00 {
// src: PC_PDB_2019 0x142a21e00: fPickupItemDistanceFudge. One definition, two functions: its dynamic initializer 0x142a21e00 and its atexit
// destructor 0x142b999f0.
SettingT<GameSettingCollection> fPickupItemDistanceFudge("fPickupItemDistanceFudge", 32.0f);
}   // namespace f4m_142a21e00

// @f4 0x142a21e60
// `dynamic initializer for 'fPickupWeaponDisarmedDistanceMult''   combatformulas.cpp:124
namespace f4m_142a21e70 {
// src: PC_PDB_2019 0x142a21e70: fPickupWeaponDisarmedDistanceMult. One definition, two functions: its dynamic initializer 0x142a21e70 and its atexit
// destructor 0x142b99a30.
SettingT<GameSettingCollection> fPickupWeaponDisarmedDistanceMult("fDisarmedPickupWeaponDistanceMult", 2.0f);
}   // namespace f4m_142a21e70

// @f4 0x142a21ed0
// `dynamic initializer for 'fPickupWeaponDistanceMinMaxDPSMult''   combatformulas.cpp:127
namespace f4m_142a21ee0 {
// src: PC_PDB_2019 0x142a21ee0: fPickupWeaponDistanceMinMaxDPSMult. One definition, two functions: its dynamic initializer 0x142a21ee0 and its atexit
// destructor 0x142b99a70.
SettingT<GameSettingCollection> fPickupWeaponDistanceMinMaxDPSMult("fPickupWeaponDistanceMinMaxDPSMult", 5.0f);
}   // namespace f4m_142a21ee0

// @f4 0x142a21f40
// `dynamic initializer for 'fPickupWeaponMeleeDistanceMax''   combatformulas.cpp:121
namespace f4m_142a21f50 {
// src: PC_PDB_2019 0x142a21f50: fPickupWeaponMeleeDistanceMax. One definition, two functions: its dynamic initializer 0x142a21f50 and its atexit
// destructor 0x142b99ab0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMax("fPickupWeaponMeleeDistanceMax", 1024.0f);
}   // namespace f4m_142a21f50

// @f4 0x142a21fb0
// `dynamic initializer for 'fPickupWeaponMeleeDistanceMin''   combatformulas.cpp:120
namespace f4m_142a21fc0 {
// src: PC_PDB_2019 0x142a21fc0: fPickupWeaponMeleeDistanceMin. One definition, two functions: its dynamic initializer 0x142a21fc0 and its atexit
// destructor 0x142b99af0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMin("fPickupWeaponMeleeDistanceMin", 256.0f);
}   // namespace f4m_142a21fc0

// @f4 0x142a22020
// `dynamic initializer for 'fPickupWeaponMeleeWeaponDPSMult''   combatformulas.cpp:128
namespace f4m_142a22030 {
// src: PC_PDB_2019 0x142a22030: fPickupWeaponMeleeWeaponDPSMult. One definition, two functions: its dynamic initializer 0x142a22030 and its atexit
// destructor 0x142b99b30.
SettingT<GameSettingCollection> fPickupWeaponMeleeWeaponDPSMult("fPickupWeaponMeleeWeaponDPSMult", 0.5f);
}   // namespace f4m_142a22030

// @f4 0x142a22090
// `dynamic initializer for 'fPickupWeaponMinDPSImprovementPercent''   combatformulas.cpp:117
namespace f4m_142a220a0 {
// src: PC_PDB_2019 0x142a220a0: fPickupWeaponMinDPSImprovementPercent. One definition, two functions: its dynamic initializer 0x142a220a0 and its atexit
// destructor 0x142b99b70.
SettingT<GameSettingCollection> fPickupWeaponMinDPSImprovementPercent("fPickupWeaponMinDPSImprovementPercent", 0.5f);
}   // namespace f4m_142a220a0

// @f4 0x142a22100
// `dynamic initializer for 'fPickupWeaponRangedDistanceMax''   combatformulas.cpp:123
namespace f4m_142a22110 {
// src: PC_PDB_2019 0x142a22110: fPickupWeaponRangedDistanceMax. One definition, two functions: its dynamic initializer 0x142a22110 and its atexit
// destructor 0x142b99bb0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMax("fPickupWeaponRangedDistanceMax", 2048.0f);
}   // namespace f4m_142a22110

// @f4 0x142a22170
// `dynamic initializer for 'fPickupWeaponRangedDistanceMin''   combatformulas.cpp:122
namespace f4m_142a22180 {
// src: PC_PDB_2019 0x142a22180: fPickupWeaponRangedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22180 and its atexit
// destructor 0x142b99bf0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMin("fPickupWeaponRangedDistanceMin", 512.0f);
}   // namespace f4m_142a22180

// @f4 0x142a221e0
// `dynamic initializer for 'fPickupWeaponRangedMeleeDPSRatioThreshold''   combatformulas.cpp:126
namespace f4m_142a221f0 {
// src: PC_PDB_2019 0x142a221f0: fPickupWeaponRangedMeleeDPSRatioThreshold. One definition, two functions: its dynamic initializer 0x142a221f0 and its atexit
// destructor 0x142b99c30.
SettingT<GameSettingCollection> fPickupWeaponRangedMeleeDPSRatioThreshold("fPickupWeaponRangedMeleeDPSRatioThreshold", 0.5f);
}   // namespace f4m_142a221f0

// @f4 0x142a22250
// `dynamic initializer for 'fPickupWeaponTargetUnreachableDistanceMult''   combatformulas.cpp:125
namespace f4m_142a22260 {
// src: PC_PDB_2019 0x142a22260: fPickupWeaponTargetUnreachableDistanceMult. One definition, two functions: its dynamic initializer 0x142a22260 and its atexit
// destructor 0x142b99c70.
SettingT<GameSettingCollection> fPickupWeaponTargetUnreachableDistanceMult("fPickupWeaponTargetUnreachableDistanceMult", 4.0f);
}   // namespace f4m_142a22260

// @f4 0x142a222c0
// `dynamic initializer for 'fPickupWeaponUnarmedDistanceMax''   combatformulas.cpp:119
namespace f4m_142a222d0 {
// src: PC_PDB_2019 0x142a222d0: fPickupWeaponUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x142a222d0 and its atexit
// destructor 0x142b99cb0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMax("fPickupWeaponUnarmedDistanceMax", 2048.0f);
}   // namespace f4m_142a222d0

// @f4 0x142a22330
// `dynamic initializer for 'fPickupWeaponUnarmedDistanceMin''   combatformulas.cpp:118
namespace f4m_142a22340 {
// src: PC_PDB_2019 0x142a22340: fPickupWeaponUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22340 and its atexit
// destructor 0x142b99cf0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMin("fPickupWeaponUnarmedDistanceMin", 256.0f);
}   // namespace f4m_142a22340

// @f4 0x142a223a0
// `dynamic initializer for 'fPlayerCoverGunBlockedDistance''   combatformulas.cpp:924
namespace f4m_142a223b0 {
// src: PC_PDB_2019 0x142a223b0: fPlayerCoverGunBlockedDistance. One definition, two functions: its dynamic initializer 0x142a223b0 and its atexit
// destructor 0x142b99d30.
SettingT<GameSettingCollection> fPlayerCoverGunBlockedDistance("fPlayerCoverGunBlockedDistance", 96.0f);
}   // namespace f4m_142a223b0

// @f4 0x142a22410
// `dynamic initializer for 'fPlayerCoverGunDownDelayTime''   combatformulas.cpp:925
namespace f4m_142a22420 {
// src: PC_PDB_2019 0x142a22420: fPlayerCoverGunDownDelayTime. One definition, two functions: its dynamic initializer 0x142a22420 and its atexit
// destructor 0x142b99d70.
SettingT<GameSettingCollection> fPlayerCoverGunDownDelayTime("fPlayerCoverGunDownDelayTime", 0.25f);
}   // namespace f4m_142a22420

// @f4 0x142a22480
// `dynamic initializer for 'fPlayerCoverGunUpDelayTime''   combatformulas.cpp:926
namespace f4m_142a22490 {
// src: PC_PDB_2019 0x142a22490: fPlayerCoverGunUpDelayTime. One definition, two functions: its dynamic initializer 0x142a22490 and its atexit
// destructor 0x142b99db0.
SettingT<GameSettingCollection> fPlayerCoverGunUpDelayTime("fPlayerCoverGunUpDelayTime", 0.1f);
}   // namespace f4m_142a22490

// @f4 0x142a224f0
// `dynamic initializer for 'fPlayerCoverMoveHeightCheck''   combatformulas.cpp:934
namespace f4m_142a22500 {
// src: PC_PDB_2019 0x142a22500: fPlayerCoverMoveHeightCheck. One definition, two functions: its dynamic initializer 0x142a22500 and its atexit
// destructor 0x142b99df0.
SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck("fPlayerCoverMoveHeightCheck", 32.0f);
}   // namespace f4m_142a22500

// @f4 0x142a22560
// `dynamic initializer for 'fPlayerCoverPeekBufferDistance''   combatformulas.cpp:930
namespace f4m_142a22570 {
// src: PC_PDB_2019 0x142a22570: fPlayerCoverPeekBufferDistance. One definition, two functions: its dynamic initializer 0x142a22570 and its atexit
// destructor 0x142b99e30.
SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance("fPlayerCoverPeekBufferDistance", 4.0f);
}   // namespace f4m_142a22570

// @f4 0x142a225d0
// `dynamic initializer for 'fPlayerCoverPeekIntervalDistance''   combatformulas.cpp:929
namespace f4m_142a225e0 {
// src: PC_PDB_2019 0x142a225e0: fPlayerCoverPeekIntervalDistance. One definition, two functions: its dynamic initializer 0x142a225e0 and its atexit
// destructor 0x142b99e70.
SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance("fPlayerCoverPeekIntervalDistance", 8.0f);
}   // namespace f4m_142a225e0

// @f4 0x142a22640
// `dynamic initializer for 'fPlayerCoverPeekLOFDistance''   combatformulas.cpp:928
namespace f4m_142a22650 {
// src: PC_PDB_2019 0x142a22650: fPlayerCoverPeekLOFDistance. One definition, two functions: its dynamic initializer 0x142a22650 and its atexit
// destructor 0x142b99eb0.
SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance("fPlayerCoverPeekLOFDistance", 256.0f);
}   // namespace f4m_142a22650

// @f4 0x142a226b0
// `dynamic initializer for 'fPlayerCoverPeekMaxMovementDistance''   combatformulas.cpp:933
namespace f4m_142a226c0 {
// src: PC_PDB_2019 0x142a226c0: fPlayerCoverPeekMaxMovementDistance. One definition, two functions: its dynamic initializer 0x142a226c0 and its atexit
// destructor 0x142b99ef0.
SettingT<GameSettingCollection> fPlayerCoverPeekMaxMovementDistance("fPlayerCoverPeekMaxMovementDistance", 16.0f);
}   // namespace f4m_142a226c0

// @f4 0x142a22720
// `dynamic initializer for 'fPlayerCoverPeekTime''   combatformulas.cpp:927
namespace f4m_142a22730 {
// src: PC_PDB_2019 0x142a22730: fPlayerCoverPeekTime. One definition, two functions: its dynamic initializer 0x142a22730 and its atexit
// destructor 0x142b99f30.
SettingT<GameSettingCollection> fPlayerCoverPeekTime("fPlayerCoverPeekTime", 0.25f);
}   // namespace f4m_142a22730

// @f4 0x142a22790
// `dynamic initializer for 'fPlayerCoverUpdateGunBlockedTime''   combatformulas.cpp:923
namespace f4m_142a227a0 {
// src: PC_PDB_2019 0x142a227a0: fPlayerCoverUpdateGunBlockedTime. One definition, two functions: its dynamic initializer 0x142a227a0 and its atexit
// destructor 0x142b99f70.
SettingT<GameSettingCollection> fPlayerCoverUpdateGunBlockedTime("fPlayerCoverUpdateGunBlockedTime", 0.1f);
}   // namespace f4m_142a227a0

// @f4 0x142a22800
// `dynamic initializer for 'fPlayerDialogueGunDownAimConeAngle''   combatformulas.cpp:945
namespace f4m_142a22810 {
// src: PC_PDB_2019 0x142a22810: fPlayerDialogueGunDownAimConeAngle. One definition, two functions: its dynamic initializer 0x142a22810 and its atexit
// destructor 0x142b99fb0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownAimConeAngle("fPlayerDialogueGunDownAimConeAngle", 90.0f);
}   // namespace f4m_142a22810

// @f4 0x142a22870
// `dynamic initializer for 'fPlayerDialogueGunDownDistance''   combatformulas.cpp:946
namespace f4m_142a22880 {
// src: PC_PDB_2019 0x142a22880: fPlayerDialogueGunDownDistance. One definition, two functions: its dynamic initializer 0x142a22880 and its atexit
// destructor 0x142b99ff0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownDistance("fPlayerDialogueGunDownDistance", 192.0f);
}   // namespace f4m_142a22880

// @f4 0x142a228e0
// `dynamic initializer for 'fPlayerTargetCombatDistance''   combatformulas.cpp:96
namespace f4m_142a228f0 {
// src: PC_PDB_2019 0x142a228f0: fPlayerTargetCombatDistance. One definition, two functions: its dynamic initializer 0x142a228f0 and its atexit
// destructor 0x142b9a030.
SettingT<GameSettingCollection> fPlayerTargetCombatDistance("fPlayerTargetCombatDistance", 3000.0f);
}   // namespace f4m_142a228f0

// @f4 0x142a22950
// `dynamic initializer for 'fPoisonArmorBase''   combatformulas.cpp:1571
namespace f4m_142a22960 {
// src: PC_PDB_2019 0x142a22960: fPoisonArmorBase. One definition, two functions: its dynamic initializer 0x142a22960 and its atexit
// destructor 0x142b9a070.
SettingT<GameSettingCollection> fPoisonArmorBase("fPoisonArmorBase", 0.0f);
}   // namespace f4m_142a22960

// @f4 0x142a229c0
// `dynamic initializer for 'fPoisonArmorDmgReductionExp''   combatformulas.cpp:1572
namespace f4m_142a229d0 {
// src: PC_PDB_2019 0x142a229d0: fPoisonArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a229d0 and its atexit
// destructor 0x142b9a0b0.
SettingT<GameSettingCollection> fPoisonArmorDmgReductionExp("fPoisonArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a229d0

// @f4 0x142a22a30
// `dynamic initializer for 'fPoisonArmorFactor''   combatformulas.cpp:1570
namespace f4m_142a22a40 {
// src: PC_PDB_2019 0x142a22a40: fPoisonArmorFactor. One definition, two functions: its dynamic initializer 0x142a22a40 and its atexit
// destructor 0x142b9a0f0.
SettingT<GameSettingCollection> fPoisonArmorFactor("fPoisonArmorFactor", 1.0f);
}   // namespace f4m_142a22a40

// @f4 0x142a22aa0
// `dynamic initializer for 'fPoisonDamageBase''   combatformulas.cpp:1569
namespace f4m_142a22ab0 {
// src: PC_PDB_2019 0x142a22ab0: fPoisonDamageBase. One definition, two functions: its dynamic initializer 0x142a22ab0 and its atexit
// destructor 0x142b9a130.
SettingT<GameSettingCollection> fPoisonDamageBase("fPoisonDamageBase", 0.0f);
}   // namespace f4m_142a22ab0

// @f4 0x142a22b10
// `dynamic initializer for 'fPoisonDamageFactor''   combatformulas.cpp:1568
namespace f4m_142a22b20 {
// src: PC_PDB_2019 0x142a22b20: fPoisonDamageFactor. One definition, two functions: its dynamic initializer 0x142a22b20 and its atexit
// destructor 0x142b9a170.
SettingT<GameSettingCollection> fPoisonDamageFactor("fPoisonDamageFactor", 1.0f);
}   // namespace f4m_142a22b20

// @f4 0x142a22b80
// `dynamic initializer for 'fPoisonMaxDamageReduction''   combatformulas.cpp:1573
namespace f4m_142a22b90 {
// src: PC_PDB_2019 0x142a22b90: fPoisonMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a22b90 and its atexit
// destructor 0x142b9a1b0.
SettingT<GameSettingCollection> fPoisonMaxDamageReduction("fPoisonMaxDamageReduction", 0.85f);
}   // namespace f4m_142a22b90

// @f4 0x142a22bf0
// `dynamic initializer for 'fPoisonMinDamageReduction''   combatformulas.cpp:1574
namespace f4m_142a22c00 {
// src: PC_PDB_2019 0x142a22c00: fPoisonMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a22c00 and its atexit
// destructor 0x142b9a1f0.
SettingT<GameSettingCollection> fPoisonMinDamageReduction("fPoisonMinDamageReduction", 0.01f);
}   // namespace f4m_142a22c00

// @f4 0x142a22c60
// `dynamic initializer for 'fPowerAttackActionPointsPenalty''   combatformulas.cpp:2256
namespace f4m_142a22c70 {
// src: PC_PDB_2019 0x142a22c70: fPowerAttackActionPointsPenalty. One definition, two functions: its dynamic initializer 0x142a22c70 and its atexit
// destructor 0x142b9a230.
SettingT<GameSettingCollection> fPowerAttackActionPointsPenalty("fPowerAttackActionPointsPenalty", 5.0f);
}   // namespace f4m_142a22c70

// @f4 0x142a22cd0
// `dynamic initializer for 'fPowerAttackCoolDownTime''   combatformulas.cpp:272
namespace f4m_142a22ce0 {
// src: PC_PDB_2019 0x142a22ce0: fPowerAttackCoolDownTime. One definition, two functions: its dynamic initializer 0x142a22ce0 and its atexit
// destructor 0x142b9a270.
SettingT<GameSettingCollection> fPowerAttackCoolDownTime("fPowerAttackCoolDownTime", 2.0f);
}   // namespace f4m_142a22ce0

// @f4 0x142a22d40
// `dynamic initializer for 'fPowerAttackDefaultBonus''   combatformulas.cpp:355
namespace f4m_142a22d50 {
// src: PC_PDB_2019 0x142a22d50: fPowerAttackDefaultBonus. One definition, two functions: its dynamic initializer 0x142a22d50 and its atexit
// destructor 0x142b9a2b0.
SettingT<GameSettingCollection> fPowerAttackDefaultBonus("fPowerAttackDefaultBonus", 3.0f);
}   // namespace f4m_142a22d50

// @f4 0x142a22db0
// `dynamic initializer for 'fProjectileCollisionImpulseScale''   combatformulas.cpp:566
namespace f4m_142a22dc0 {
// src: PC_PDB_2019 0x142a22dc0: fProjectileCollisionImpulseScale. One definition, two functions: its dynamic initializer 0x142a22dc0 and its atexit
// destructor 0x142b9a2f0.
SettingT<GameSettingCollection> fProjectileCollisionImpulseScale("fProjectileCollisionImpulseScale", 1.0f);
}   // namespace f4m_142a22dc0

// @f4 0x142a22e20
// `dynamic initializer for 'fProjectileDeflectionTime''   combatformulas.cpp:144
namespace f4m_142a22e30 {
// src: PC_PDB_2019 0x142a22e30: fProjectileDeflectionTime. One definition, two functions: its dynamic initializer 0x142a22e30 and its atexit
// destructor 0x142b9a330.
SettingT<GameSettingCollection> fProjectileDeflectionTime("fProjectileDeflectionTime", 1.0f);
}   // namespace f4m_142a22e30

// @f4 0x142a22e90
// `dynamic initializer for 'fProjectileInventoryGrenadeFreakoutTime''   combatformulas.cpp:582
namespace f4m_142a22ea0 {
// src: PC_PDB_2019 0x142a22ea0: fProjectileInventoryGrenadeFreakoutTime. One definition, two functions: its dynamic initializer 0x142a22ea0 and its atexit
// destructor 0x142b9a370.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime("fProjectileInventoryGrenadeFreakoutTime", 0.5f);
}   // namespace f4m_142a22ea0

// @f4 0x142a22f00
// `dynamic initializer for 'fProjectileInventoryGrenadeTimer''   combatformulas.cpp:581
namespace f4m_142a22f10 {
// src: PC_PDB_2019 0x142a22f10: fProjectileInventoryGrenadeTimer. One definition, two functions: its dynamic initializer 0x142a22f10 and its atexit
// destructor 0x142b9a3b0.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeTimer("fProjectileInventoryGrenadeTimer", 2.0f);
}   // namespace f4m_142a22f10

// @f4 0x142a22f70
// `dynamic initializer for 'fProjectileKnockMinMass''   combatformulas.cpp:571
namespace f4m_142a22f80 {
// src: PC_PDB_2019 0x142a22f80: fProjectileKnockMinMass. One definition, two functions: its dynamic initializer 0x142a22f80 and its atexit
// destructor 0x142b9a3f0.
SettingT<GameSettingCollection> fProjectileKnockMinMass("fProjectileKnockMinMass", 5.0f);
}   // namespace f4m_142a22f80

// @f4 0x142a22fe0
// `dynamic initializer for 'fProjectileKnockMultBiped''   combatformulas.cpp:569
namespace f4m_142a22ff0 {
// src: PC_PDB_2019 0x142a22ff0: fProjectileKnockMultBiped. One definition, two functions: its dynamic initializer 0x142a22ff0 and its atexit
// destructor 0x142b9a430.
SettingT<GameSettingCollection> fProjectileKnockMultBiped("fProjectileKnockMultBiped", 1.75f);
}   // namespace f4m_142a22ff0

// @f4 0x142a23050
// `dynamic initializer for 'fProjectileKnockMultClutter''   combatformulas.cpp:567
namespace f4m_142a23060 {
// src: PC_PDB_2019 0x142a23060: fProjectileKnockMultClutter. One definition, two functions: its dynamic initializer 0x142a23060 and its atexit
// destructor 0x142b9a470.
SettingT<GameSettingCollection> fProjectileKnockMultClutter("fProjectileKnockMultClutter", 0.15f);
}   // namespace f4m_142a23060

// @f4 0x142a230c0
// `dynamic initializer for 'fProjectileKnockMultProp''   combatformulas.cpp:568
namespace f4m_142a230d0 {
// src: PC_PDB_2019 0x142a230d0: fProjectileKnockMultProp. One definition, two functions: its dynamic initializer 0x142a230d0 and its atexit
// destructor 0x142b9a4b0.
SettingT<GameSettingCollection> fProjectileKnockMultProp("fProjectileKnockMultProp", 1.0f);
}   // namespace f4m_142a230d0

// @f4 0x142a23130
// `dynamic initializer for 'fProjectileKnockMultTrap''   combatformulas.cpp:570
namespace f4m_142a23140 {
// src: PC_PDB_2019 0x142a23140: fProjectileKnockMultTrap. One definition, two functions: its dynamic initializer 0x142a23140 and its atexit
// destructor 0x142b9a4f0.
SettingT<GameSettingCollection> fProjectileKnockMultTrap("fProjectileKnockMultTrap", 0.05f);
}   // namespace f4m_142a23140

// @f4 0x142a231a0
// `dynamic initializer for 'fProjectileLOSForceMult''   combatformulas.cpp:153
namespace f4m_142a231b0 {
// src: PC_PDB_2019 0x142a231b0: fProjectileLOSForceMult. One definition, two functions: its dynamic initializer 0x142a231b0 and its atexit
// destructor 0x142b9a530.
SettingT<GameSettingCollection> fProjectileLOSForceMult("fProjectileLOSForceMult", 0.75f);
}   // namespace f4m_142a231b0

// @f4 0x142a23210
// `dynamic initializer for 'fProjectileMaxDistance''   combatformulas.cpp:560
namespace f4m_142a23220 {
// src: PC_PDB_2019 0x142a23220: fProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a23220 and its atexit
// destructor 0x142b9a570.
SettingT<GameSettingCollection> fProjectileMaxDistance("fProjectileMaxDistance", 32768.0f);
}   // namespace f4m_142a23220

// @f4 0x142a23280
// `dynamic initializer for 'fRadsArmorBase''   combatformulas.cpp:1563
namespace f4m_142a23290 {
// src: PC_PDB_2019 0x142a23290: fRadsArmorBase. One definition, two functions: its dynamic initializer 0x142a23290 and its atexit
// destructor 0x142b9a5b0.
SettingT<GameSettingCollection> fRadsArmorBase("fRadsArmorBase", 0.0f);
}   // namespace f4m_142a23290

// @f4 0x142a232f0
// `dynamic initializer for 'fRadsArmorDmgReductionExp''   combatformulas.cpp:1564
namespace f4m_142a23300 {
// src: PC_PDB_2019 0x142a23300: fRadsArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23300 and its atexit
// destructor 0x142b9a5f0.
SettingT<GameSettingCollection> fRadsArmorDmgReductionExp("fRadsArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a23300

// @f4 0x142a23360
// `dynamic initializer for 'fRadsArmorFactor''   combatformulas.cpp:1562
namespace f4m_142a23370 {
// src: PC_PDB_2019 0x142a23370: fRadsArmorFactor. One definition, two functions: its dynamic initializer 0x142a23370 and its atexit
// destructor 0x142b9a630.
SettingT<GameSettingCollection> fRadsArmorFactor("fRadsArmorFactor", 1.0f);
}   // namespace f4m_142a23370

// @f4 0x142a233d0
// `dynamic initializer for 'fRadsDamageBase''   combatformulas.cpp:1561
namespace f4m_142a233e0 {
// src: PC_PDB_2019 0x142a233e0: fRadsDamageBase. One definition, two functions: its dynamic initializer 0x142a233e0 and its atexit
// destructor 0x142b9a670.
SettingT<GameSettingCollection> fRadsDamageBase("fRadsDamageBase", 0.0f);
}   // namespace f4m_142a233e0

// @f4 0x142a23440
// `dynamic initializer for 'fRadsDamageFactor''   combatformulas.cpp:1560
namespace f4m_142a23450 {
// src: PC_PDB_2019 0x142a23450: fRadsDamageFactor. One definition, two functions: its dynamic initializer 0x142a23450 and its atexit
// destructor 0x142b9a6b0.
SettingT<GameSettingCollection> fRadsDamageFactor("fRadsDamageFactor", 1.0f);
}   // namespace f4m_142a23450

// @f4 0x142a234b0
// `dynamic initializer for 'fRadsMaxDamageReduction''   combatformulas.cpp:1565
namespace f4m_142a234c0 {
// src: PC_PDB_2019 0x142a234c0: fRadsMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a234c0 and its atexit
// destructor 0x142b9a6f0.
SettingT<GameSettingCollection> fRadsMaxDamageReduction("fRadsMaxDamageReduction", 0.85f);
}   // namespace f4m_142a234c0

// @f4 0x142a23520
// `dynamic initializer for 'fRadsMinDamageReduction''   combatformulas.cpp:1566
namespace f4m_142a23530 {
// src: PC_PDB_2019 0x142a23530: fRadsMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23530 and its atexit
// destructor 0x142b9a730.
SettingT<GameSettingCollection> fRadsMinDamageReduction("fRadsMinDamageReduction", 0.01f);
}   // namespace f4m_142a23530

// @f4 0x142a23590
// `dynamic initializer for 'fRicochetMaxChanceMult''   combatformulas.cpp:539
namespace f4m_142a235a0 {
// src: PC_PDB_2019 0x142a235a0: fRicochetMaxChanceMult. One definition, two functions: its dynamic initializer 0x142a235a0 and its atexit
// destructor 0x142b9a770.
SettingT<GameSettingCollection> fRicochetMaxChanceMult("fRicochetMaxChanceMult", 0.25f);
}   // namespace f4m_142a235a0

// @f4 0x142a23600
// `dynamic initializer for 'fRockitDamageBonusWeightMin''   combatformulas.cpp:585
namespace f4m_142a23610 {
// src: PC_PDB_2019 0x142a23610: fRockitDamageBonusWeightMin. One definition, two functions: its dynamic initializer 0x142a23610 and its atexit
// destructor 0x142b9a7b0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMin("fRockitDamageBonusWeightMin", 0.0f);
}   // namespace f4m_142a23610

// @f4 0x142a23670
// `dynamic initializer for 'fRockitDamageBonusWeightMult''   combatformulas.cpp:584
namespace f4m_142a23680 {
// src: PC_PDB_2019 0x142a23680: fRockitDamageBonusWeightMult. One definition, two functions: its dynamic initializer 0x142a23680 and its atexit
// destructor 0x142b9a7f0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMult("fRockitDamageBonusWeightMult", 0.0f);
}   // namespace f4m_142a23680

// @f4 0x142a236e0
// `dynamic initializer for 'fScopeSteadyAPDrainPerSec''   combatformulas.cpp:771
namespace f4m_142a236f0 {
// src: PC_PDB_2019 0x142a236f0: fScopeSteadyAPDrainPerSec. One definition, two functions: its dynamic initializer 0x142a236f0 and its atexit
// destructor 0x142b9a830.
SettingT<GameSettingCollection> fScopeSteadyAPDrainPerSec("fScopeSteadyAPDrainPerSec", 10.0f);
}   // namespace f4m_142a236f0

// @f4 0x142a23750
// `dynamic initializer for 'fShieldBaseFactor''   combatformulas.cpp:1760
namespace f4m_142a23760 {
// src: PC_PDB_2019 0x142a23760: fShieldBaseFactor. One definition, two functions: its dynamic initializer 0x142a23760 and its atexit
// destructor 0x142b9a870.
SettingT<GameSettingCollection> fShieldBaseFactor("fShieldBaseFactor", 0.08f);
}   // namespace f4m_142a23760

// @f4 0x142a237c0
// `dynamic initializer for 'fShieldBashMax''   combatformulas.cpp:516
namespace f4m_142a237d0 {
// src: PC_PDB_2019 0x142a237d0: fShieldBashMax. One definition, two functions: its dynamic initializer 0x142a237d0 and its atexit
// destructor 0x142b9a8b0.
SettingT<GameSettingCollection> fShieldBashMax("fShieldBashMax", 0.5f);
}   // namespace f4m_142a237d0

// @f4 0x142a23830
// `dynamic initializer for 'fShieldBashMin''   combatformulas.cpp:515
namespace f4m_142a23840 {
// src: PC_PDB_2019 0x142a23840: fShieldBashMin. One definition, two functions: its dynamic initializer 0x142a23840 and its atexit
// destructor 0x142b9a8f0.
SettingT<GameSettingCollection> fShieldBashMin("fShieldBashMin", 0.1f);
}   // namespace f4m_142a23840

// @f4 0x142a238a0
// `dynamic initializer for 'fShieldBashPCMax''   combatformulas.cpp:518
namespace f4m_142a238b0 {
// src: PC_PDB_2019 0x142a238b0: fShieldBashPCMax. One definition, two functions: its dynamic initializer 0x142a238b0 and its atexit
// destructor 0x142b9a930.
SettingT<GameSettingCollection> fShieldBashPCMax("fShieldBashPCMax", 0.5f);
}   // namespace f4m_142a238b0

// @f4 0x142a23910
// `dynamic initializer for 'fShieldBashPCMin''   combatformulas.cpp:517
namespace f4m_142a23920 {
// src: PC_PDB_2019 0x142a23920: fShieldBashPCMin. One definition, two functions: its dynamic initializer 0x142a23920 and its atexit
// destructor 0x142b9a970.
SettingT<GameSettingCollection> fShieldBashPCMin("fShieldBashPCMin", 0.1f);
}   // namespace f4m_142a23920

// @f4 0x142a23980
// `dynamic initializer for 'fShieldBashSkillUseBase''   combatformulas.cpp:1718
namespace f4m_142a23990 {
// src: PC_PDB_2019 0x142a23990: fShieldBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a23990 and its atexit
// destructor 0x142b9a9b0.
SettingT<GameSettingCollection> fShieldBashSkillUseBase("fShieldBashSkillUseBase", 5.0f);
}   // namespace f4m_142a23990

// @f4 0x142a239f0
// `dynamic initializer for 'fShieldBashSkillUseMult''   combatformulas.cpp:1719
namespace f4m_142a23a00 {
// src: PC_PDB_2019 0x142a23a00: fShieldBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a23a00 and its atexit
// destructor 0x142b9a9f0.
SettingT<GameSettingCollection> fShieldBashSkillUseMult("fShieldBashSkillUseMult", 0.0f);
}   // namespace f4m_142a23a00

// @f4 0x142a23a60
// `dynamic initializer for 'fShieldScalingFactor''   combatformulas.cpp:1759
namespace f4m_142a23a70 {
// src: PC_PDB_2019 0x142a23a70: fShieldScalingFactor. One definition, two functions: its dynamic initializer 0x142a23a70 and its atexit
// destructor 0x142b9aa30.
SettingT<GameSettingCollection> fShieldScalingFactor("fShieldScalingFactor", 0.25f);
}   // namespace f4m_142a23a70

// @f4 0x142a23ad0
// `dynamic initializer for 'fShockArmorBase''   combatformulas.cpp:1555
namespace f4m_142a23ae0 {
// src: PC_PDB_2019 0x142a23ae0: fShockArmorBase. One definition, two functions: its dynamic initializer 0x142a23ae0 and its atexit
// destructor 0x142b9aa70.
SettingT<GameSettingCollection> fShockArmorBase("fShockArmorBase", 0.0f);
}   // namespace f4m_142a23ae0

// @f4 0x142a23b40
// `dynamic initializer for 'fShockArmorDmgReductionExp''   combatformulas.cpp:1556
namespace f4m_142a23b50 {
// src: PC_PDB_2019 0x142a23b50: fShockArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23b50 and its atexit
// destructor 0x142b9aab0.
SettingT<GameSettingCollection> fShockArmorDmgReductionExp("fShockArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a23b50

// @f4 0x142a23bb0
// `dynamic initializer for 'fShockArmorFactor''   combatformulas.cpp:1554
namespace f4m_142a23bc0 {
// src: PC_PDB_2019 0x142a23bc0: fShockArmorFactor. One definition, two functions: its dynamic initializer 0x142a23bc0 and its atexit
// destructor 0x142b9aaf0.
SettingT<GameSettingCollection> fShockArmorFactor("fShockArmorFactor", 1.0f);
}   // namespace f4m_142a23bc0

// @f4 0x142a23c20
// `dynamic initializer for 'fShockDamageBase''   combatformulas.cpp:1553
namespace f4m_142a23c30 {
// src: PC_PDB_2019 0x142a23c30: fShockDamageBase. One definition, two functions: its dynamic initializer 0x142a23c30 and its atexit
// destructor 0x142b9ab30.
SettingT<GameSettingCollection> fShockDamageBase("fShockDamageBase", 0.0f);
}   // namespace f4m_142a23c30

// @f4 0x142a23c90
// `dynamic initializer for 'fShockDamageFactor''   combatformulas.cpp:1552
namespace f4m_142a23ca0 {
// src: PC_PDB_2019 0x142a23ca0: fShockDamageFactor. One definition, two functions: its dynamic initializer 0x142a23ca0 and its atexit
// destructor 0x142b9ab70.
SettingT<GameSettingCollection> fShockDamageFactor("fShockDamageFactor", 1.0f);
}   // namespace f4m_142a23ca0

// @f4 0x142a23d00
// `dynamic initializer for 'fShockMaxDamageReduction''   combatformulas.cpp:1557
namespace f4m_142a23d10 {
// src: PC_PDB_2019 0x142a23d10: fShockMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d10 and its atexit
// destructor 0x142b9abb0.
SettingT<GameSettingCollection> fShockMaxDamageReduction("fShockMaxDamageReduction", 0.85f);
}   // namespace f4m_142a23d10

// @f4 0x142a23d70
// `dynamic initializer for 'fShockMinDamageReduction''   combatformulas.cpp:1558
namespace f4m_142a23d80 {
// src: PC_PDB_2019 0x142a23d80: fShockMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d80 and its atexit
// destructor 0x142b9abf0.
SettingT<GameSettingCollection> fShockMinDamageReduction("fShockMinDamageReduction", 0.01f);
}   // namespace f4m_142a23d80

// @f4 0x142a23de0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a23df0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a23df0

// @f4 0x142a23e00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a23e10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a23e10

// @f4 0x142a23e20
// `dynamic initializer for 'fSneakAttackSkillUsageMelee''   combatformulas.cpp:734
namespace f4m_142a23e30 {
// src: PC_PDB_2019 0x142a23e30: fSneakAttackSkillUsageMelee. One definition, two functions: its dynamic initializer 0x142a23e30 and its atexit
// destructor 0x142b9ac30.
SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee("fSneakAttackSkillUsageMelee", 20.0f);
}   // namespace f4m_142a23e30

// @f4 0x142a23e90
// `dynamic initializer for 'fSneakAttackSkillUsageRanged''   combatformulas.cpp:733
namespace f4m_142a23ea0 {
// src: PC_PDB_2019 0x142a23ea0: fSneakAttackSkillUsageRanged. One definition, two functions: its dynamic initializer 0x142a23ea0 and its atexit
// destructor 0x142b9ac70.
SettingT<GameSettingCollection> fSneakAttackSkillUsageRanged("fSneakAttackSkillUsageRanged", 2.5f);
}   // namespace f4m_142a23ea0

// @f4 0x142a23f00
// `dynamic initializer for 'fStaggerMaxDuration''   combatformulas.cpp:747
namespace f4m_142a23f10 {
// src: PC_PDB_2019 0x142a23f10: fStaggerMaxDuration. One definition, two functions: its dynamic initializer 0x142a23f10 and its atexit
// destructor 0x142b9acb0.
SettingT<GameSettingCollection> fStaggerMaxDuration("fStaggerMaxDuration", 3.0f);
}   // namespace f4m_142a23f10

// @f4 0x142a23f70
// `dynamic initializer for 'fTargetMovedCoveredMoveRepathLength''   combatformulas.cpp:146
namespace f4m_142a23f80 {
// src: PC_PDB_2019 0x142a23f80: fTargetMovedCoveredMoveRepathLength. One definition, two functions: its dynamic initializer 0x142a23f80 and its atexit
// destructor 0x142b9acf0.
SettingT<GameSettingCollection> fTargetMovedCoveredMoveRepathLength("fTargetMovedCoveredMoveRepathLength", 256.0f);
}   // namespace f4m_142a23f80

// @f4 0x142a23fe0
// `dynamic initializer for 'fTargetMovedRepathLength''   combatformulas.cpp:145
namespace f4m_142a23ff0 {
// src: PC_PDB_2019 0x142a23ff0: fTargetMovedRepathLength. One definition, two functions: its dynamic initializer 0x142a23ff0 and its atexit
// destructor 0x142b9ad30.
SettingT<GameSettingCollection> fTargetMovedRepathLength("fTargetMovedRepathLength", 64.0f);
}   // namespace f4m_142a23ff0

// @f4 0x142a24050
// `dynamic initializer for 'fTargetMovedRepathLengthLow''   combatformulas.cpp:147
namespace f4m_142a24060 {
// src: PC_PDB_2019 0x142a24060: fTargetMovedRepathLengthLow. One definition, two functions: its dynamic initializer 0x142a24060 and its atexit
// destructor 0x142b9ad70.
SettingT<GameSettingCollection> fTargetMovedRepathLengthLow("fTargetMovedRepathLengthLow", 2048.0f);
}   // namespace f4m_142a24060

// @f4 0x142a240c0
// `dynamic initializer for 'fVATSAutomaticMeleeDamageMult''   combatformulas.cpp:348
namespace f4m_142a240d0 {
// src: PC_PDB_2019 0x142a240d0: fVATSAutomaticMeleeDamageMult. One definition, two functions: its dynamic initializer 0x142a240d0 and its atexit
// destructor 0x142b9adb0.
SettingT<GameSettingCollection> fVATSAutomaticMeleeDamageMult("fVATSAutomaticMeleeDamageMult", 2.0f);
}   // namespace f4m_142a240d0

// @f4 0x142a24130
// `dynamic initializer for 'fVATSBoltActionAnimSpeedMult''   combatformulas.cpp:353
namespace f4m_142a24140 {
// src: PC_PDB_2019 0x142a24140: fVATSBoltActionAnimSpeedMult. One definition, two functions: its dynamic initializer 0x142a24140 and its atexit
// destructor 0x142b9adf0.
SettingT<GameSettingCollection> fVATSBoltActionAnimSpeedMult("fVATSBoltActionAnimSpeedMult", 1.3f);
}   // namespace f4m_142a24140

// @f4 0x142a241a0
// `dynamic initializer for 'fVATSCamTransRBDownStart''   combatformulas.cpp:326
namespace f4m_142a241b0 {
// src: PC_PDB_2019 0x142a241b0: fVATSCamTransRBDownStart. One definition, two functions: its dynamic initializer 0x142a241b0 and its atexit
// destructor 0x142b9ae30.
SettingT<GameSettingCollection> fVATSCamTransRBDownStart("fVATSCamTransRBDownStart", 0.0f);
}   // namespace f4m_142a241b0

// @f4 0x142a24210
// `dynamic initializer for 'fVATSCamTransRBRampDown''   combatformulas.cpp:325
namespace f4m_142a24220 {
// src: PC_PDB_2019 0x142a24220: fVATSCamTransRBRampDown. One definition, two functions: its dynamic initializer 0x142a24220 and its atexit
// destructor 0x142b9ae70.
SettingT<GameSettingCollection> fVATSCamTransRBRampDown("fVATSCamTransRBRampDown", 0.0f);
}   // namespace f4m_142a24220

// @f4 0x142a24280
// `dynamic initializer for 'fVATSCamTransRBRampup''   combatformulas.cpp:323
namespace f4m_142a24290 {
// src: PC_PDB_2019 0x142a24290: fVATSCamTransRBRampup. One definition, two functions: its dynamic initializer 0x142a24290 and its atexit
// destructor 0x142b9aeb0.
SettingT<GameSettingCollection> fVATSCamTransRBRampup("fVATSCamTransRBRampup", 2.0f);
}   // namespace f4m_142a24290

// @f4 0x142a242f0
// `dynamic initializer for 'fVATSCamTransRBStart''   combatformulas.cpp:324
namespace f4m_142a24300 {
// src: PC_PDB_2019 0x142a24300: fVATSCamTransRBStart. One definition, two functions: its dynamic initializer 0x142a24300 and its atexit
// destructor 0x142b9aef0.
SettingT<GameSettingCollection> fVATSCamTransRBStart("fVATSCamTransRBStart", 0.0f);
}   // namespace f4m_142a24300

// @f4 0x142a24360
// `dynamic initializer for 'fVATSCamTransRBStrengthCap''   combatformulas.cpp:322
namespace f4m_142a24370 {
// src: PC_PDB_2019 0x142a24370: fVATSCamTransRBStrengthCap. One definition, two functions: its dynamic initializer 0x142a24370 and its atexit
// destructor 0x142b9af30.
SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap("fVATSCamTransRBStrengthCap", 0.5f);
}   // namespace f4m_142a24370

// @f4 0x142a243d0
// `dynamic initializer for 'fVATSCameraAutoMeleeHitTimeSec''   combatformulas.cpp:320
namespace f4m_142a243e0 {
// src: PC_PDB_2019 0x142a243e0: fVATSCameraAutoMeleeHitTimeSec. One definition, two functions: its dynamic initializer 0x142a243e0 and its atexit
// destructor 0x142b9af70.
SettingT<GameSettingCollection> fVATSCameraAutoMeleeHitTimeSec("fVATSCameraAutoMeleeHitTimeSec", 1.0f);
}   // namespace f4m_142a243e0

// @f4 0x142a24440
// `dynamic initializer for 'fVATSCameraCutAwayDistance''   combatformulas.cpp:330
namespace f4m_142a24450 {
// src: PC_PDB_2019 0x142a24450: fVATSCameraCutAwayDistance. One definition, two functions: its dynamic initializer 0x142a24450 and its atexit
// destructor 0x142b9afb0.
SettingT<GameSettingCollection> fVATSCameraCutAwayDistance("fVATSCameraCutAwayDistance", 30.0f);
}   // namespace f4m_142a24450

// @f4 0x142a244b0
// `dynamic initializer for 'fVATSCameraDollyMin''   combatformulas.cpp:329
namespace f4m_142a244c0 {
// src: PC_PDB_2019 0x142a244c0: fVATSCameraDollyMin. One definition, two functions: its dynamic initializer 0x142a244c0 and its atexit
// destructor 0x142b9aff0.
SettingT<GameSettingCollection> fVATSCameraDollyMin("fVATSCameraDollyMin", 256.0f);
}   // namespace f4m_142a244c0

// @f4 0x142a24520
// `dynamic initializer for 'fVATSCameraDollyTime''   combatformulas.cpp:328
namespace f4m_142a24530 {
// src: PC_PDB_2019 0x142a24530: fVATSCameraDollyTime. One definition, two functions: its dynamic initializer 0x142a24530 and its atexit
// destructor 0x142b9b030.
SettingT<GameSettingCollection> fVATSCameraDollyTime("fVATSCameraDollyTime", 1.0f);
}   // namespace f4m_142a24530

// @f4 0x142a24590
// `dynamic initializer for 'fVATSCameraHitSec''   combatformulas.cpp:319
namespace f4m_142a245a0 {
// src: PC_PDB_2019 0x142a245a0: fVATSCameraHitSec. One definition, two functions: its dynamic initializer 0x142a245a0 and its atexit
// destructor 0x142b9b070.
SettingT<GameSettingCollection> fVATSCameraHitSec("fVATSCameraHitSec", 2.0f);
}   // namespace f4m_142a245a0

// @f4 0x142a24600
// `dynamic initializer for 'fVATSCameraIntroBoltModMaxSec''   combatformulas.cpp:315
namespace f4m_142a24610 {
// src: PC_PDB_2019 0x142a24610: fVATSCameraIntroBoltModMaxSec. One definition, two functions: its dynamic initializer 0x142a24610 and its atexit
// destructor 0x142b9b0b0.
SettingT<GameSettingCollection> fVATSCameraIntroBoltModMaxSec("fVATSCameraIntroBoltModMaxSec", 3.0f);
}   // namespace f4m_142a24610

// @f4 0x142a24670
// `dynamic initializer for 'fVATSCameraIntroMeleeSec''   combatformulas.cpp:316
namespace f4m_142a24680 {
// src: PC_PDB_2019 0x142a24680: fVATSCameraIntroMeleeSec. One definition, two functions: its dynamic initializer 0x142a24680 and its atexit
// destructor 0x142b9b0f0.
SettingT<GameSettingCollection> fVATSCameraIntroMeleeSec("fVATSCameraIntroMeleeSec", 0.0f);
}   // namespace f4m_142a24680

// @f4 0x142a246e0
// `dynamic initializer for 'fVATSCameraIntroShootHitSec''   combatformulas.cpp:317
namespace f4m_142a246f0 {
// src: PC_PDB_2019 0x142a246f0: fVATSCameraIntroShootHitSec. One definition, two functions: its dynamic initializer 0x142a246f0 and its atexit
// destructor 0x142b9b130.
SettingT<GameSettingCollection> fVATSCameraIntroShootHitSec("fVATSCameraIntroShootHitSec", 1.5f);
}   // namespace f4m_142a246f0

// @f4 0x142a24750
// `dynamic initializer for 'fVATSCameraIntroShootMissSec''   combatformulas.cpp:318
namespace f4m_142a24760 {
// src: PC_PDB_2019 0x142a24760: fVATSCameraIntroShootMissSec. One definition, two functions: its dynamic initializer 0x142a24760 and its atexit
// destructor 0x142b9b170.
SettingT<GameSettingCollection> fVATSCameraIntroShootMissSec("fVATSCameraIntroShootMissSec", 1.0f);
}   // namespace f4m_142a24760

// @f4 0x142a247c0
// `dynamic initializer for 'fVATSCameraMinTime''   combatformulas.cpp:311
namespace f4m_142a247d0 {
// src: PC_PDB_2019 0x142a247d0: fVATSCameraMinTime. One definition, two functions: its dynamic initializer 0x142a247d0 and its atexit
// destructor 0x142b9b1b0.
SettingT<GameSettingCollection> fVATSCameraMinTime("fVATSCameraMinTime", 0.1f);
}   // namespace f4m_142a247d0

// @f4 0x142a24830
// `dynamic initializer for 'fVATSCameraMissDist''   combatformulas.cpp:305
namespace f4m_142a24840 {
// src: PC_PDB_2019 0x142a24840: fVATSCameraMissDist. One definition, two functions: its dynamic initializer 0x142a24840 and its atexit
// destructor 0x142b9b1f0.
SettingT<GameSettingCollection> fVATSCameraMissDist("fVATSCameraMissDist", 300.0f);
}   // namespace f4m_142a24840

// @f4 0x142a248a0
// `dynamic initializer for 'fVATSChanceArmConditionBase''   combatformulas.cpp:2168
namespace f4m_142a248b0 {
// src: PC_PDB_2019 0x142a248b0: fVATSChanceArmConditionBase. One definition, two functions: its dynamic initializer 0x142a248b0 and its atexit
// destructor 0x142b9b230.
SettingT<GameSettingCollection> fVATSChanceArmConditionBase("fVATSChanceArmConditionBase", 0.2f);
}   // namespace f4m_142a248b0

// @f4 0x142a24910
// `dynamic initializer for 'fVATSChanceArmConditionMult''   combatformulas.cpp:2169
namespace f4m_142a24920 {
// src: PC_PDB_2019 0x142a24920: fVATSChanceArmConditionMult. One definition, two functions: its dynamic initializer 0x142a24920 and its atexit
// destructor 0x142b9b270.
SettingT<GameSettingCollection> fVATSChanceArmConditionMult("fVATSChanceArmConditionMult", 0.8f);
}   // namespace f4m_142a24920

// @f4 0x142a24980
// `dynamic initializer for 'fVATSChanceBodyPartMultiplier''   combatformulas.cpp:2152
namespace f4m_142a24990 {
// src: PC_PDB_2019 0x142a24990: fVATSChanceBodyPartMultiplier. One definition, two functions: its dynamic initializer 0x142a24990 and its atexit
// destructor 0x142b9b2b0.
SettingT<GameSettingCollection> fVATSChanceBodyPartMultiplier("fVATSChanceBodyPartMultiplier", 0.031f);
}   // namespace f4m_142a24990

// @f4 0x142a249f0
// `dynamic initializer for 'fVATSChanceBodyPartOffset''   combatformulas.cpp:2158
namespace f4m_142a24a00 {
// src: PC_PDB_2019 0x142a24a00: fVATSChanceBodyPartOffset. One definition, two functions: its dynamic initializer 0x142a24a00 and its atexit
// destructor 0x142b9b2f0.
SettingT<GameSettingCollection> fVATSChanceBodyPartOffset("fVATSChanceBodyPartOffset", 0.0f);
}   // namespace f4m_142a24a00

// @f4 0x142a24a60
// `dynamic initializer for 'fVATSChanceConeDistanceBonus''   combatformulas.cpp:2163
namespace f4m_142a24a70 {
// src: PC_PDB_2019 0x142a24a70: fVATSChanceConeDistanceBonus. One definition, two functions: its dynamic initializer 0x142a24a70 and its atexit
// destructor 0x142b9b330.
SettingT<GameSettingCollection> fVATSChanceConeDistanceBonus("fVATSChanceConeDistanceBonus", 0.8f);
}   // namespace f4m_142a24a70

// @f4 0x142a24ad0
// `dynamic initializer for 'fVATSChanceConeDistanceMaxDegrees''   combatformulas.cpp:2166
namespace f4m_142a24ae0 {
// src: PC_PDB_2019 0x142a24ae0: fVATSChanceConeDistanceMaxDegrees. One definition, two functions: its dynamic initializer 0x142a24ae0 and its atexit
// destructor 0x142b9b370.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMaxDegrees("fVATSChanceConeDistanceMaxDegrees", 20.0f);
}   // namespace f4m_142a24ae0

// @f4 0x142a24b40
// `dynamic initializer for 'fVATSChanceConeDistanceMult''   combatformulas.cpp:2165
namespace f4m_142a24b50 {
// src: PC_PDB_2019 0x142a24b50: fVATSChanceConeDistanceMult. One definition, two functions: its dynamic initializer 0x142a24b50 and its atexit
// destructor 0x142b9b3b0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMult("fVATSChanceConeDistanceMult", 400.0f);
}   // namespace f4m_142a24b50

// @f4 0x142a24bb0
// `dynamic initializer for 'fVATSChanceConeDistanceOffset''   combatformulas.cpp:2164
namespace f4m_142a24bc0 {
// src: PC_PDB_2019 0x142a24bc0: fVATSChanceConeDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24bc0 and its atexit
// destructor 0x142b9b3f0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceOffset("fVATSChanceConeDistanceOffset", 300.0f);
}   // namespace f4m_142a24bc0

// @f4 0x142a24c20
// `dynamic initializer for 'fVATSChanceDistanceMultiplier''   combatformulas.cpp:2154
namespace f4m_142a24c30 {
// src: PC_PDB_2019 0x142a24c30: fVATSChanceDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a24c30 and its atexit
// destructor 0x142b9b430.
SettingT<GameSettingCollection> fVATSChanceDistanceMultiplier("fVATSChanceDistanceMultiplier", 1.0f);
}   // namespace f4m_142a24c30

// @f4 0x142a24c90
// `dynamic initializer for 'fVATSChanceDistanceOffset''   combatformulas.cpp:2159
namespace f4m_142a24ca0 {
// src: PC_PDB_2019 0x142a24ca0: fVATSChanceDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24ca0 and its atexit
// destructor 0x142b9b470.
SettingT<GameSettingCollection> fVATSChanceDistanceOffset("fVATSChanceDistanceOffset", 0.001f);
}   // namespace f4m_142a24ca0

// @f4 0x142a24d00
// `dynamic initializer for 'fVATSChanceDistanceTermMin''   combatformulas.cpp:2161
namespace f4m_142a24d10 {
// src: PC_PDB_2019 0x142a24d10: fVATSChanceDistanceTermMin. One definition, two functions: its dynamic initializer 0x142a24d10 and its atexit
// destructor 0x142b9b4b0.
SettingT<GameSettingCollection> fVATSChanceDistanceTermMin("fVATSChanceDistanceTermMin", 0.01f);
}   // namespace f4m_142a24d10

// @f4 0x142a24d70
// `dynamic initializer for 'fVATSChanceNonActorBodyTerm''   combatformulas.cpp:2173
namespace f4m_142a24d80 {
// src: PC_PDB_2019 0x142a24d80: fVATSChanceNonActorBodyTerm. One definition, two functions: its dynamic initializer 0x142a24d80 and its atexit
// destructor 0x142b9b4f0.
SettingT<GameSettingCollection> fVATSChanceNonActorBodyTerm("fVATSChanceNonActorBodyTerm", 100.0f);
}   // namespace f4m_142a24d80

// @f4 0x142a24de0
// `dynamic initializer for 'fVATSChanceOffset''   combatformulas.cpp:2171
namespace f4m_142a24df0 {
// src: PC_PDB_2019 0x142a24df0: fVATSChanceOffset. One definition, two functions: its dynamic initializer 0x142a24df0 and its atexit
// destructor 0x142b9b530.
SettingT<GameSettingCollection> fVATSChanceOffset("fVATSChanceOffset", 0.0f);
}   // namespace f4m_142a24df0

// @f4 0x142a24e50
// `dynamic initializer for 'fVATSChancePartVisibilityMax''   combatformulas.cpp:2155
namespace f4m_142a24e60 {
// src: PC_PDB_2019 0x142a24e60: fVATSChancePartVisibilityMax. One definition, two functions: its dynamic initializer 0x142a24e60 and its atexit
// destructor 0x142b9b570.
SettingT<GameSettingCollection> fVATSChancePartVisibilityMax("fVATSChancePartVisibilityMax", 0.8f);
}   // namespace f4m_142a24e60

// @f4 0x142a24ec0
// `dynamic initializer for 'fVATSChancePerceptionMultiplier''   combatformulas.cpp:2153
namespace f4m_142a24ed0 {
// src: PC_PDB_2019 0x142a24ed0: fVATSChancePerceptionMultiplier. One definition, two functions: its dynamic initializer 0x142a24ed0 and its atexit
// destructor 0x142b9b5b0.
SettingT<GameSettingCollection> fVATSChancePerceptionMultiplier("fVATSChancePerceptionMultiplier", 0.035f);
}   // namespace f4m_142a24ed0

// @f4 0x142a24f30
// `dynamic initializer for 'fVATSChanceVisibilityMultiplier''   combatformulas.cpp:2150
namespace f4m_142a24f40 {
// src: PC_PDB_2019 0x142a24f40: fVATSChanceVisibilityMultiplier. One definition, two functions: its dynamic initializer 0x142a24f40 and its atexit
// destructor 0x142b9b5f0.
SettingT<GameSettingCollection> fVATSChanceVisibilityMultiplier("fVATSChanceVisibilityMultiplier", 1.0f);
}   // namespace f4m_142a24f40

// @f4 0x142a24fa0
// `dynamic initializer for 'fVATSChanceWeaponBaseMultiplier''   combatformulas.cpp:2151
namespace f4m_142a24fb0 {
// src: PC_PDB_2019 0x142a24fb0: fVATSChanceWeaponBaseMultiplier. One definition, two functions: its dynamic initializer 0x142a24fb0 and its atexit
// destructor 0x142b9b630.
SettingT<GameSettingCollection> fVATSChanceWeaponBaseMultiplier("fVATSChanceWeaponBaseMultiplier", 0.007f);
}   // namespace f4m_142a24fb0

// @f4 0x142a25010
// `dynamic initializer for 'fVATSChanceWeaponDistanceMultiplier''   combatformulas.cpp:2160
namespace f4m_142a25020 {
// src: PC_PDB_2019 0x142a25020: fVATSChanceWeaponDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a25020 and its atexit
// destructor 0x142b9b670.
SettingT<GameSettingCollection> fVATSChanceWeaponDistanceMultiplier("fVATSChanceWeaponDistanceMultiplier", 1.0f);
}   // namespace f4m_142a25020

// @f4 0x142a25080
// `dynamic initializer for 'fVATSChanceWeaponPerceptionOffset''   combatformulas.cpp:2157
namespace f4m_142a25090 {
// src: PC_PDB_2019 0x142a25090: fVATSChanceWeaponPerceptionOffset. One definition, two functions: its dynamic initializer 0x142a25090 and its atexit
// destructor 0x142b9b6b0.
SettingT<GameSettingCollection> fVATSChanceWeaponPerceptionOffset("fVATSChanceWeaponPerceptionOffset", 0.0f);
}   // namespace f4m_142a25090

// @f4 0x142a250f0
// `dynamic initializer for 'fVATSCommandIntroTime''   combatformulas.cpp:313
namespace f4m_142a25100 {
// src: PC_PDB_2019 0x142a25100: fVATSCommandIntroTime. One definition, two functions: its dynamic initializer 0x142a25100 and its atexit
// destructor 0x142b9b6f0.
SettingT<GameSettingCollection> fVATSCommandIntroTime("fVATSCommandIntroTime", 0.1f);
}   // namespace f4m_142a25100

// @f4 0x142a25160
// `dynamic initializer for 'fVATSConeOfFireMult''   combatformulas.cpp:350
namespace f4m_142a25170 {
// src: PC_PDB_2019 0x142a25170: fVATSConeOfFireMult. One definition, two functions: its dynamic initializer 0x142a25170 and its atexit
// destructor 0x142b9b730.
SettingT<GameSettingCollection> fVATSConeOfFireMult("fVATSConeOfFireMult", 0.2f);
}   // namespace f4m_142a25170

// @f4 0x142a251d0
// `dynamic initializer for 'fVATSConeOfFireMultShotgun''   combatformulas.cpp:351
namespace f4m_142a251e0 {
// src: PC_PDB_2019 0x142a251e0: fVATSConeOfFireMultShotgun. One definition, two functions: its dynamic initializer 0x142a251e0 and its atexit
// destructor 0x142b9b770.
SettingT<GameSettingCollection> fVATSConeOfFireMultShotgun("fVATSConeOfFireMultShotgun", 0.8f);
}   // namespace f4m_142a251e0

// @f4 0x142a25240
// `dynamic initializer for 'fVATSDOFRange''   combatformulas.cpp:294
namespace f4m_142a25250 {
// src: PC_PDB_2019 0x142a25250: fVATSDOFRange. One definition, two functions: its dynamic initializer 0x142a25250 and its atexit
// destructor 0x142b9b7b0.
SettingT<GameSettingCollection> fVATSDOFRange("fVATSDOFRange", 300.0f);
}   // namespace f4m_142a25250

// @f4 0x142a252b0
// `dynamic initializer for 'fVATSDestructibleMult''   combatformulas.cpp:869
namespace f4m_142a252c0 {
// src: PC_PDB_2019 0x142a252c0: fVATSDestructibleMult. One definition, two functions: its dynamic initializer 0x142a252c0 and its atexit
// destructor 0x142b9b7f0.
SettingT<GameSettingCollection> fVATSDestructibleMult("fVATSDestructibleMult", 1.25f);
}   // namespace f4m_142a252c0

// @f4 0x142a25320
// `dynamic initializer for 'fVATSDistanceFactor''   combatformulas.cpp:861
namespace f4m_142a25330 {
// src: PC_PDB_2019 0x142a25330: fVATSDistanceFactor. One definition, two functions: its dynamic initializer 0x142a25330 and its atexit
// destructor 0x142b9b830.
SettingT<GameSettingCollection> fVATSDistanceFactor("fVATSDistanceFactor", 2.0f);
}   // namespace f4m_142a25330

// @f4 0x142a25390
// `dynamic initializer for 'fVATSH2HWarpDistanceMult''   combatformulas.cpp:343
namespace f4m_142a253a0 {
// src: PC_PDB_2019 0x142a253a0: fVATSH2HWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a253a0 and its atexit
// destructor 0x142b9b870.
SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult("fVATSH2HWarpDistanceMult", 0.5f);
}   // namespace f4m_142a253a0

// @f4 0x142a25400
// `dynamic initializer for 'fVATSHitChanceMult''   combatformulas.cpp:860
namespace f4m_142a25410 {
// src: PC_PDB_2019 0x142a25410: fVATSHitChanceMult. One definition, two functions: its dynamic initializer 0x142a25410 and its atexit
// destructor 0x142b9b8b0.
SettingT<GameSettingCollection> fVATSHitChanceMult("fVATSHitChanceMult", 1.0f);
}   // namespace f4m_142a25410

// @f4 0x142a25470
// `dynamic initializer for 'fVATSImageSpaceTransitionTime''   combatformulas.cpp:312
namespace f4m_142a25480 {
// src: PC_PDB_2019 0x142a25480: fVATSImageSpaceTransitionTime. One definition, two functions: its dynamic initializer 0x142a25480 and its atexit
// destructor 0x142b9b8f0.
SettingT<GameSettingCollection> fVATSImageSpaceTransitionTime("fVATSImageSpaceTransitionTime", 0.15f);
}   // namespace f4m_142a25480

// @f4 0x142a254e0
// `dynamic initializer for 'fVATSMaxChance''   combatformulas.cpp:858
namespace f4m_142a254f0 {
// src: PC_PDB_2019 0x142a254f0: fVATSMaxChance. One definition, two functions: its dynamic initializer 0x142a254f0 and its atexit
// destructor 0x142b9b930.
SettingT<GameSettingCollection> fVATSMaxChance("fVATSMaxChance", 95.0f);
}   // namespace f4m_142a254f0

// @f4 0x142a25550
// `dynamic initializer for 'fVATSMeleeArmConditionBase''   combatformulas.cpp:867
namespace f4m_142a25560 {
// src: PC_PDB_2019 0x142a25560: fVATSMeleeArmConditionBase. One definition, two functions: its dynamic initializer 0x142a25560 and its atexit
// destructor 0x142b9b970.
SettingT<GameSettingCollection> fVATSMeleeArmConditionBase("fVATSMeleeArmConditionBase", 0.2f);
}   // namespace f4m_142a25560

// @f4 0x142a255c0
// `dynamic initializer for 'fVATSMeleeArmConditionMult''   combatformulas.cpp:866
namespace f4m_142a255d0 {
// src: PC_PDB_2019 0x142a255d0: fVATSMeleeArmConditionMult. One definition, two functions: its dynamic initializer 0x142a255d0 and its atexit
// destructor 0x142b9b9b0.
SettingT<GameSettingCollection> fVATSMeleeArmConditionMult("fVATSMeleeArmConditionMult", 0.8f);
}   // namespace f4m_142a255d0

// @f4 0x142a25630
// `dynamic initializer for 'fVATSMeleeChanceMult''   combatformulas.cpp:864
namespace f4m_142a25640 {
// src: PC_PDB_2019 0x142a25640: fVATSMeleeChanceMult. One definition, two functions: its dynamic initializer 0x142a25640 and its atexit
// destructor 0x142b9b9f0.
SettingT<GameSettingCollection> fVATSMeleeChanceMult("fVATSMeleeChanceMult", 1.0f);
}   // namespace f4m_142a25640

// @f4 0x142a256a0
// `dynamic initializer for 'fVATSMeleeChanceToHit''   combatformulas.cpp:340
namespace f4m_142a256b0 {
// src: PC_PDB_2019 0x142a256b0: fVATSMeleeChanceToHit. One definition, two functions: its dynamic initializer 0x142a256b0 and its atexit
// destructor 0x142b9ba30.
SettingT<GameSettingCollection> fVATSMeleeChanceToHit("fVATSMeleeChanceToHit", 1.0f);
}   // namespace f4m_142a256b0

// @f4 0x142a25710
// `dynamic initializer for 'fVATSMeleeChanceToSyncKill''   combatformulas.cpp:341
namespace f4m_142a25720 {
// src: PC_PDB_2019 0x142a25720: fVATSMeleeChanceToSyncKill. One definition, two functions: its dynamic initializer 0x142a25720 and its atexit
// destructor 0x142b9ba70.
SettingT<GameSettingCollection> fVATSMeleeChanceToSyncKill("fVATSMeleeChanceToSyncKill", 0.2f);
}   // namespace f4m_142a25720

// @f4 0x142a25780
// `dynamic initializer for 'fVATSMeleeMaxDistance''   combatformulas.cpp:847
namespace f4m_142a25790 {
// src: PC_PDB_2019 0x142a25790: fVATSMeleeMaxDistance. One definition, two functions: its dynamic initializer 0x142a25790 and its atexit
// destructor 0x142b9bab0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistance("fVATSMeleeMaxDistance", 400.0f);
}   // namespace f4m_142a25790

// @f4 0x142a257f0
// `dynamic initializer for 'fVATSMeleeMaxDistancePathMult''   combatformulas.cpp:849
namespace f4m_142a25800 {
// src: PC_PDB_2019 0x142a25800: fVATSMeleeMaxDistancePathMult. One definition, two functions: its dynamic initializer 0x142a25800 and its atexit
// destructor 0x142b9baf0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistancePathMult("fVATSMeleeMaxDistancePathMult", 1.5f);
}   // namespace f4m_142a25800

// @f4 0x142a25860
// `dynamic initializer for 'fVATSMeleeReachMult''   combatformulas.cpp:334
namespace f4m_142a25870 {
// src: PC_PDB_2019 0x142a25870: fVATSMeleeReachMult. One definition, two functions: its dynamic initializer 0x142a25870 and its atexit
// destructor 0x142b9bb30.
SettingT<GameSettingCollection> fVATSMeleeReachMult("fVATSMeleeReachMult", 2.0f);
}   // namespace f4m_142a25870

// @f4 0x142a258d0
// `dynamic initializer for 'fVATSMeleeValidDistExtension''   combatformulas.cpp:848
namespace f4m_142a258e0 {
// src: PC_PDB_2019 0x142a258e0: fVATSMeleeValidDistExtension. One definition, two functions: its dynamic initializer 0x142a258e0 and its atexit
// destructor 0x142b9bb70.
SettingT<GameSettingCollection> fVATSMeleeValidDistExtension("fVATSMeleeValidDistExtension", 200.0f);
}   // namespace f4m_142a258e0

// @f4 0x142a25940
// `dynamic initializer for 'fVATSMeleeWarpDistanceMult''   combatformulas.cpp:344
namespace f4m_142a25950 {
// src: PC_PDB_2019 0x142a25950: fVATSMeleeWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a25950 and its atexit
// destructor 0x142b9bbb0.
SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult("fVATSMeleeWarpDistanceMult", 0.5f);
}   // namespace f4m_142a25950

// @f4 0x142a259b0
// `dynamic initializer for 'fVATSPlayerDamageMult''   combatformulas.cpp:332
namespace f4m_142a259c0 {
// src: PC_PDB_2019 0x142a259c0: fVATSPlayerDamageMult. One definition, two functions: its dynamic initializer 0x142a259c0 and its atexit
// destructor 0x142b9bbf0.
SettingT<GameSettingCollection> fVATSPlayerDamageMult("fVATSPlayerDamageMult", 0.1f);
}   // namespace f4m_142a259c0

// @f4 0x142a25a20
// `dynamic initializer for 'fVATSPlayerMagicTimeSlowdownMult''   combatformulas.cpp:303
namespace f4m_142a25a30 {
// src: PC_PDB_2019 0x142a25a30: fVATSPlayerMagicTimeSlowdownMult. One definition, two functions: its dynamic initializer 0x142a25a30 and its atexit
// destructor 0x142b9bc30.
SettingT<GameSettingCollection> fVATSPlayerMagicTimeSlowdownMult("fVATSPlayerMagicTimeSlowdownMult", 0.8f);
}   // namespace f4m_142a25a30

// @f4 0x142a25a90
// `dynamic initializer for 'fVATSPlayerMenuDamageMult''   combatformulas.cpp:333
namespace f4m_142a25aa0 {
// src: PC_PDB_2019 0x142a25aa0: fVATSPlayerMenuDamageMult. One definition, two functions: its dynamic initializer 0x142a25aa0 and its atexit
// destructor 0x142b9bc70.
SettingT<GameSettingCollection> fVATSPlayerMenuDamageMult("fVATSPlayerMenuDamageMult", 1.0f);
}   // namespace f4m_142a25aa0

// @f4 0x142a25b00
// `dynamic initializer for 'fVATSRangeSpreadMax''   combatformulas.cpp:859
namespace f4m_142a25b10 {
// src: PC_PDB_2019 0x142a25b10: fVATSRangeSpreadMax. One definition, two functions: its dynamic initializer 0x142a25b10 and its atexit
// destructor 0x142b9bcb0.
SettingT<GameSettingCollection> fVATSRangeSpreadMax("fVATSRangeSpreadMax", 2.0f);
}   // namespace f4m_142a25b10

// @f4 0x142a25b70
// `dynamic initializer for 'fVATSRangeSpreadUncertainty''   combatformulas.cpp:872
namespace f4m_142a25b80 {
// src: PC_PDB_2019 0x142a25b80: fVATSRangeSpreadUncertainty. One definition, two functions: its dynamic initializer 0x142a25b80 and its atexit
// destructor 0x142b9bcf0.
SettingT<GameSettingCollection> fVATSRangeSpreadUncertainty("fVATSRangeSpreadUncertainty", 0.2f);
}   // namespace f4m_142a25b80

// @f4 0x142a25be0
// `dynamic initializer for 'fVATSSafetyMaxAttackTime''   combatformulas.cpp:308
namespace f4m_142a25bf0 {
// src: PC_PDB_2019 0x142a25bf0: fVATSSafetyMaxAttackTime. One definition, two functions: its dynamic initializer 0x142a25bf0 and its atexit
// destructor 0x142b9bd30.
SettingT<GameSettingCollection> fVATSSafetyMaxAttackTime("fVATSSafetyMaxAttackTime", 8.0f);
}   // namespace f4m_142a25bf0

// @f4 0x142a25c50
// `dynamic initializer for 'fVATSSafetyMaxReloadTime''   combatformulas.cpp:310
namespace f4m_142a25c60 {
// src: PC_PDB_2019 0x142a25c60: fVATSSafetyMaxReloadTime. One definition, two functions: its dynamic initializer 0x142a25c60 and its atexit
// destructor 0x142b9bd70.
SettingT<GameSettingCollection> fVATSSafetyMaxReloadTime("fVATSSafetyMaxReloadTime", 4.0f);
}   // namespace f4m_142a25c60

// @f4 0x142a25cc0
// `dynamic initializer for 'fVATSSafetyMaxSyncAttackTime''   combatformulas.cpp:309
namespace f4m_142a25cd0 {
// src: PC_PDB_2019 0x142a25cd0: fVATSSafetyMaxSyncAttackTime. One definition, two functions: its dynamic initializer 0x142a25cd0 and its atexit
// destructor 0x142b9bdb0.
SettingT<GameSettingCollection> fVATSSafetyMaxSyncAttackTime("fVATSSafetyMaxSyncAttackTime", 20.0f);
}   // namespace f4m_142a25cd0

// @f4 0x142a25d30
// `dynamic initializer for 'fVATSSafetyMaxTime''   combatformulas.cpp:306
namespace f4m_142a25d40 {
// src: PC_PDB_2019 0x142a25d40: fVATSSafetyMaxTime. One definition, two functions: its dynamic initializer 0x142a25d40 and its atexit
// destructor 0x142b9bdf0.
SettingT<GameSettingCollection> fVATSSafetyMaxTime("fVATSSafetyMaxTime", 20.0f);
}   // namespace f4m_142a25d40

// @f4 0x142a25da0
// `dynamic initializer for 'fVATSSafetyMaxTimeRanged''   combatformulas.cpp:307
namespace f4m_142a25db0 {
// src: PC_PDB_2019 0x142a25db0: fVATSSafetyMaxTimeRanged. One definition, two functions: its dynamic initializer 0x142a25db0 and its atexit
// destructor 0x142b9be30.
SettingT<GameSettingCollection> fVATSSafetyMaxTimeRanged("fVATSSafetyMaxTimeRanged", 6.0f);
}   // namespace f4m_142a25db0

// @f4 0x142a25e10
// `dynamic initializer for 'fVATSScreenPercentFactor''   combatformulas.cpp:863
namespace f4m_142a25e20 {
// src: PC_PDB_2019 0x142a25e20: fVATSScreenPercentFactor. One definition, two functions: its dynamic initializer 0x142a25e20 and its atexit
// destructor 0x142b9be70.
SettingT<GameSettingCollection> fVATSScreenPercentFactor("fVATSScreenPercentFactor", 1.0f);
}   // namespace f4m_142a25e20

// @f4 0x142a25e80
// `dynamic initializer for 'fVATSSkillFactor''   combatformulas.cpp:865
namespace f4m_142a25e90 {
// src: PC_PDB_2019 0x142a25e90: fVATSSkillFactor. One definition, two functions: its dynamic initializer 0x142a25e90 and its atexit
// destructor 0x142b9beb0.
SettingT<GameSettingCollection> fVATSSkillFactor("fVATSSkillFactor", 1.0f);
}   // namespace f4m_142a25e90

// @f4 0x142a25ef0
// `dynamic initializer for 'fVATSSpreadMult''   combatformulas.cpp:862
namespace f4m_142a25f00 {
// src: PC_PDB_2019 0x142a25f00: fVATSSpreadMult. One definition, two functions: its dynamic initializer 0x142a25f00 and its atexit
// destructor 0x142b9bef0.
SettingT<GameSettingCollection> fVATSSpreadMult("fVATSSpreadMult", 1.0f);
}   // namespace f4m_142a25f00

// @f4 0x142a25f60
// `dynamic initializer for 'fVATSStealthMult''   combatformulas.cpp:868
namespace f4m_142a25f70 {
// src: PC_PDB_2019 0x142a25f70: fVATSStealthMult. One definition, two functions: its dynamic initializer 0x142a25f70 and its atexit
// destructor 0x142b9bf30.
SettingT<GameSettingCollection> fVATSStealthMult("fVATSStealthMult", 0.5f);
}   // namespace f4m_142a25f70

// @f4 0x142a25fd0
// `dynamic initializer for 'fVATSStrangerDistance''   combatformulas.cpp:336
namespace f4m_142a25fe0 {
// src: PC_PDB_2019 0x142a25fe0: fVATSStrangerDistance. One definition, two functions: its dynamic initializer 0x142a25fe0 and its atexit
// destructor 0x142b9bf70.
SettingT<GameSettingCollection> fVATSStrangerDistance("fVATSStrangerDistance", 256.0f);
}   // namespace f4m_142a25fe0

// @f4 0x142a26040
// `dynamic initializer for 'fVATSStrangerMaxDistance''   combatformulas.cpp:337
namespace f4m_142a26050 {
// src: PC_PDB_2019 0x142a26050: fVATSStrangerMaxDistance. One definition, two functions: its dynamic initializer 0x142a26050 and its atexit
// destructor 0x142b9bfb0.
SettingT<GameSettingCollection> fVATSStrangerMaxDistance("fVATSStrangerMaxDistance", 1000.0f);
}   // namespace f4m_142a26050

// @f4 0x142a260b0
// `dynamic initializer for 'fVATSStrangerMaxHPPerc''   combatformulas.cpp:339
namespace f4m_142a260c0 {
// src: PC_PDB_2019 0x142a260c0: fVATSStrangerMaxHPPerc. One definition, two functions: its dynamic initializer 0x142a260c0 and its atexit
// destructor 0x142b9bff0.
SettingT<GameSettingCollection> fVATSStrangerMaxHPPerc("fVATSStrangerMaxHPPerc", 0.0f);
}   // namespace f4m_142a260c0

// @f4 0x142a26120
// `dynamic initializer for 'fVATSTargetMaxNavmeshZOffsetAbove''   combatformulas.cpp:345
namespace f4m_142a26130 {
// src: PC_PDB_2019 0x142a26130: fVATSTargetMaxNavmeshZOffsetAbove. One definition, two functions: its dynamic initializer 0x142a26130 and its atexit
// destructor 0x142b9c030.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetAbove("fVATSTargetMaxNavmeshZOffsetAbove", 200.0f);
}   // namespace f4m_142a26130

// @f4 0x142a26190
// `dynamic initializer for 'fVATSTargetMaxNavmeshZOffsetBelow''   combatformulas.cpp:346
namespace f4m_142a261a0 {
// src: PC_PDB_2019 0x142a261a0: fVATSTargetMaxNavmeshZOffsetBelow. One definition, two functions: its dynamic initializer 0x142a261a0 and its atexit
// destructor 0x142b9c070.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetBelow("fVATSTargetMaxNavmeshZOffsetBelow", 30.0f);
}   // namespace f4m_142a261a0

// @f4 0x142a26200
// `dynamic initializer for 'fVATSThrownWeaponRangeMult''   combatformulas.cpp:857
namespace f4m_142a26210 {
// src: PC_PDB_2019 0x142a26210: fVATSThrownWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a26210 and its atexit
// destructor 0x142b9c0b0.
SettingT<GameSettingCollection> fVATSThrownWeaponRangeMult("fVATSThrownWeaponRangeMult", 2.0f);
}   // namespace f4m_142a26210

// @f4 0x142a26270
// `dynamic initializer for 'fWeaponAccuracyConeOfFireNormalizationMax''   combatformulas.cpp:1383
namespace f4m_142a26280 {
// src: PC_PDB_2019 0x142a26280: fWeaponAccuracyConeOfFireNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26280 and its atexit
// destructor 0x142b9c0f0.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMax("fWeaponAccuracyConeOfFireNormalizationMax", 20.0f);
}   // namespace f4m_142a26280

// @f4 0x142a262e0
// `dynamic initializer for 'fWeaponAccuracyConeOfFireNormalizationMin''   combatformulas.cpp:1382
namespace f4m_142a262f0 {
// src: PC_PDB_2019 0x142a262f0: fWeaponAccuracyConeOfFireNormalizationMin. One definition, two functions: its dynamic initializer 0x142a262f0 and its atexit
// destructor 0x142b9c130.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMin("fWeaponAccuracyConeOfFireNormalizationMin", 0.0f);
}   // namespace f4m_142a262f0

// @f4 0x142a26350
// `dynamic initializer for 'fWeaponAccuracyConeOfFireWeight''   combatformulas.cpp:1389
namespace f4m_142a26360 {
// src: PC_PDB_2019 0x142a26360: fWeaponAccuracyConeOfFireWeight. One definition, two functions: its dynamic initializer 0x142a26360 and its atexit
// destructor 0x142b9c170.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireWeight("fWeaponAccuracyConeOfFireWeight", 0.6f);
}   // namespace f4m_142a26360

// @f4 0x142a263c0
// `dynamic initializer for 'fWeaponAccuracyFOVNormalizationMax''   combatformulas.cpp:1387
namespace f4m_142a263d0 {
// src: PC_PDB_2019 0x142a263d0: fWeaponAccuracyFOVNormalizationMax. One definition, two functions: its dynamic initializer 0x142a263d0 and its atexit
// destructor 0x142b9c1b0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMax("fWeaponAccuracyFOVNormalizationMax", 12.0f);
}   // namespace f4m_142a263d0

// @f4 0x142a26430
// `dynamic initializer for 'fWeaponAccuracyFOVNormalizationMin''   combatformulas.cpp:1386
namespace f4m_142a26440 {
// src: PC_PDB_2019 0x142a26440: fWeaponAccuracyFOVNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26440 and its atexit
// destructor 0x142b9c1f0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMin("fWeaponAccuracyFOVNormalizationMin", 0.0f);
}   // namespace f4m_142a26440

// @f4 0x142a264a0
// `dynamic initializer for 'fWeaponAccuracyFOVWeight''   combatformulas.cpp:1391
namespace f4m_142a264b0 {
// src: PC_PDB_2019 0x142a264b0: fWeaponAccuracyFOVWeight. One definition, two functions: its dynamic initializer 0x142a264b0 and its atexit
// destructor 0x142b9c230.
SettingT<GameSettingCollection> fWeaponAccuracyFOVWeight("fWeaponAccuracyFOVWeight", 0.4f);
}   // namespace f4m_142a264b0

// @f4 0x142a26510
// `dynamic initializer for 'fWeaponAccuracyRecoilNormalizationMax''   combatformulas.cpp:1385
namespace f4m_142a26520 {
// src: PC_PDB_2019 0x142a26520: fWeaponAccuracyRecoilNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26520 and its atexit
// destructor 0x142b9c270.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMax("fWeaponAccuracyRecoilNormalizationMax", 30.0f);
}   // namespace f4m_142a26520

// @f4 0x142a26580
// `dynamic initializer for 'fWeaponAccuracyRecoilNormalizationMin''   combatformulas.cpp:1384
namespace f4m_142a26590 {
// src: PC_PDB_2019 0x142a26590: fWeaponAccuracyRecoilNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26590 and its atexit
// destructor 0x142b9c2b0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMin("fWeaponAccuracyRecoilNormalizationMin", 0.0f);
}   // namespace f4m_142a26590

// @f4 0x142a265f0
// `dynamic initializer for 'fWeaponAccuracyRecoilWeight''   combatformulas.cpp:1390
namespace f4m_142a26600 {
// src: PC_PDB_2019 0x142a26600: fWeaponAccuracyRecoilWeight. One definition, two functions: its dynamic initializer 0x142a26600 and its atexit
// destructor 0x142b9c2f0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilWeight("fWeaponAccuracyRecoilWeight", 0.2f);
}   // namespace f4m_142a26600

// @f4 0x142a26660
// `dynamic initializer for 'fWeaponBashMax''   combatformulas.cpp:520
namespace f4m_142a26670 {
// src: PC_PDB_2019 0x142a26670: fWeaponBashMax. One definition, two functions: its dynamic initializer 0x142a26670 and its atexit
// destructor 0x142b9c330.
SettingT<GameSettingCollection> fWeaponBashMax("fWeaponBashMax", 0.5f);
}   // namespace f4m_142a26670

// @f4 0x142a266d0
// `dynamic initializer for 'fWeaponBashMin''   combatformulas.cpp:519
namespace f4m_142a266e0 {
// src: PC_PDB_2019 0x142a266e0: fWeaponBashMin. One definition, two functions: its dynamic initializer 0x142a266e0 and its atexit
// destructor 0x142b9c370.
SettingT<GameSettingCollection> fWeaponBashMin("fWeaponBashMin", 0.1f);
}   // namespace f4m_142a266e0

// @f4 0x142a26740
// `dynamic initializer for 'fWeaponBashPCMax''   combatformulas.cpp:522
namespace f4m_142a26750 {
// src: PC_PDB_2019 0x142a26750: fWeaponBashPCMax. One definition, two functions: its dynamic initializer 0x142a26750 and its atexit
// destructor 0x142b9c3b0.
SettingT<GameSettingCollection> fWeaponBashPCMax("fWeaponBashPCMax", 0.5f);
}   // namespace f4m_142a26750

// @f4 0x142a267b0
// `dynamic initializer for 'fWeaponBashPCMin''   combatformulas.cpp:521
namespace f4m_142a267c0 {
// src: PC_PDB_2019 0x142a267c0: fWeaponBashPCMin. One definition, two functions: its dynamic initializer 0x142a267c0 and its atexit
// destructor 0x142b9c3f0.
SettingT<GameSettingCollection> fWeaponBashPCMin("fWeaponBashPCMin", 0.1f);
}   // namespace f4m_142a267c0

// @f4 0x142a26820
// `dynamic initializer for 'fWeaponBashSkillUseBase''   combatformulas.cpp:1720
namespace f4m_142a26830 {
// src: PC_PDB_2019 0x142a26830: fWeaponBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26830 and its atexit
// destructor 0x142b9c430.
SettingT<GameSettingCollection> fWeaponBashSkillUseBase("fWeaponBashSkillUseBase", 1.0f);
}   // namespace f4m_142a26830

// @f4 0x142a26890
// `dynamic initializer for 'fWeaponBashSkillUseMult''   combatformulas.cpp:1721
namespace f4m_142a268a0 {
// src: PC_PDB_2019 0x142a268a0: fWeaponBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a268a0 and its atexit
// destructor 0x142b9c470.
SettingT<GameSettingCollection> fWeaponBashSkillUseMult("fWeaponBashSkillUseMult", 0.0f);
}   // namespace f4m_142a268a0

// @f4 0x142a26900
// `dynamic initializer for 'fWeaponBlockSkillUseBase''   combatformulas.cpp:1756
namespace f4m_142a26910 {
// src: PC_PDB_2019 0x142a26910: fWeaponBlockSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26910 and its atexit
// destructor 0x142b9c4b0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseBase("fWeaponBlockSkillUseBase", 0.0f);
}   // namespace f4m_142a26910

// @f4 0x142a26970
// `dynamic initializer for 'fWeaponBlockSkillUseMult''   combatformulas.cpp:1757
namespace f4m_142a26980 {
// src: PC_PDB_2019 0x142a26980: fWeaponBlockSkillUseMult. One definition, two functions: its dynamic initializer 0x142a26980 and its atexit
// destructor 0x142b9c4f0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseMult("fWeaponBlockSkillUseMult", 1.0f);
}   // namespace f4m_142a26980

// @f4 0x142a269e0
// `dynamic initializer for 'fWeaponClutterKnockBipedScale''   combatformulas.cpp:599
namespace f4m_142a269f0 {
// src: PC_PDB_2019 0x142a269f0: fWeaponClutterKnockBipedScale. One definition, two functions: its dynamic initializer 0x142a269f0 and its atexit
// destructor 0x142b9c530.
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);
}   // namespace f4m_142a269f0

// @f4 0x142a26a50
// `dynamic initializer for 'fWeaponClutterKnockMaxWeaponMass''   combatformulas.cpp:597
namespace f4m_142a26a60 {
// src: PC_PDB_2019 0x142a26a60: fWeaponClutterKnockMaxWeaponMass. One definition, two functions: its dynamic initializer 0x142a26a60 and its atexit
// destructor 0x142b9c570.
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 5.0f);
}   // namespace f4m_142a26a60

// @f4 0x142a26ac0
// `dynamic initializer for 'fWeaponClutterKnockMinClutterMass''   combatformulas.cpp:598
namespace f4m_142a26ad0 {
// src: PC_PDB_2019 0x142a26ad0: fWeaponClutterKnockMinClutterMass. One definition, two functions: its dynamic initializer 0x142a26ad0 and its atexit
// destructor 0x142b9c5b0.
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 15.0f);
}   // namespace f4m_142a26ad0

// @f4 0x142a26b30
// `dynamic initializer for 'fWeaponClutterKnockMult''   combatformulas.cpp:596
namespace f4m_142a26b40 {
// src: PC_PDB_2019 0x142a26b40: fWeaponClutterKnockMult. One definition, two functions: its dynamic initializer 0x142a26b40 and its atexit
// destructor 0x142b9c5f0.
SettingT<GameSettingCollection> fWeaponClutterKnockMult("fWeaponClutterKnockMult", 750.0f);
}   // namespace f4m_142a26b40

// @f4 0x142a26ba0
// `dynamic initializer for 'fWeaponConditionJam10''   combatformulas.cpp:369
namespace f4m_142a26bb0 {
// src: PC_PDB_2019 0x142a26bb0: fWeaponConditionJam10. One definition, two functions: its dynamic initializer 0x142a26bb0 and its atexit
// destructor 0x142b9c630.
SettingT<GameSettingCollection> fWeaponConditionJam10("fWeaponConditionJam10", 0.0f);
}   // namespace f4m_142a26bb0

// @f4 0x142a26c10
// `dynamic initializer for 'fWeaponConditionJam1''   combatformulas.cpp:360
namespace f4m_142a26c20 {
// src: PC_PDB_2019 0x142a26c20: fWeaponConditionJam1. One definition, two functions: its dynamic initializer 0x142a26c20 and its atexit
// destructor 0x142b9c670.
SettingT<GameSettingCollection> fWeaponConditionJam1("fWeaponConditionJam1", 0.4f);
}   // namespace f4m_142a26c20

// @f4 0x142a26c80
// `dynamic initializer for 'fWeaponConditionJam2''   combatformulas.cpp:361
namespace f4m_142a26c90 {
// src: PC_PDB_2019 0x142a26c90: fWeaponConditionJam2. One definition, two functions: its dynamic initializer 0x142a26c90 and its atexit
// destructor 0x142b9c6b0.
SettingT<GameSettingCollection> fWeaponConditionJam2("fWeaponConditionJam2", 0.2f);
}   // namespace f4m_142a26c90

// @f4 0x142a26cf0
// `dynamic initializer for 'fWeaponConditionJam3''   combatformulas.cpp:362
namespace f4m_142a26d00 {
// src: PC_PDB_2019 0x142a26d00: fWeaponConditionJam3. One definition, two functions: its dynamic initializer 0x142a26d00 and its atexit
// destructor 0x142b9c6f0.
SettingT<GameSettingCollection> fWeaponConditionJam3("fWeaponConditionJam3", 0.1f);
}   // namespace f4m_142a26d00

// @f4 0x142a26d60
// `dynamic initializer for 'fWeaponConditionJam4''   combatformulas.cpp:363
namespace f4m_142a26d70 {
// src: PC_PDB_2019 0x142a26d70: fWeaponConditionJam4. One definition, two functions: its dynamic initializer 0x142a26d70 and its atexit
// destructor 0x142b9c730.
SettingT<GameSettingCollection> fWeaponConditionJam4("fWeaponConditionJam4", 0.05f);
}   // namespace f4m_142a26d70

// @f4 0x142a26dd0
// `dynamic initializer for 'fWeaponConditionJam5''   combatformulas.cpp:364
namespace f4m_142a26de0 {
// src: PC_PDB_2019 0x142a26de0: fWeaponConditionJam5. One definition, two functions: its dynamic initializer 0x142a26de0 and its atexit
// destructor 0x142b9c770.
SettingT<GameSettingCollection> fWeaponConditionJam5("fWeaponConditionJam5", 0.0f);
}   // namespace f4m_142a26de0

// @f4 0x142a26e40
// `dynamic initializer for 'fWeaponConditionJam6''   combatformulas.cpp:365
namespace f4m_142a26e50 {
// src: PC_PDB_2019 0x142a26e50: fWeaponConditionJam6. One definition, two functions: its dynamic initializer 0x142a26e50 and its atexit
// destructor 0x142b9c7b0.
SettingT<GameSettingCollection> fWeaponConditionJam6("fWeaponConditionJam6", 0.0f);
}   // namespace f4m_142a26e50

// @f4 0x142a26eb0
// `dynamic initializer for 'fWeaponConditionJam7''   combatformulas.cpp:366
namespace f4m_142a26ec0 {
// src: PC_PDB_2019 0x142a26ec0: fWeaponConditionJam7. One definition, two functions: its dynamic initializer 0x142a26ec0 and its atexit
// destructor 0x142b9c7f0.
SettingT<GameSettingCollection> fWeaponConditionJam7("fWeaponConditionJam7", 0.0f);
}   // namespace f4m_142a26ec0

// @f4 0x142a26f20
// `dynamic initializer for 'fWeaponConditionJam8''   combatformulas.cpp:367
namespace f4m_142a26f30 {
// src: PC_PDB_2019 0x142a26f30: fWeaponConditionJam8. One definition, two functions: its dynamic initializer 0x142a26f30 and its atexit
// destructor 0x142b9c830.
SettingT<GameSettingCollection> fWeaponConditionJam8("fWeaponConditionJam8", 0.0f);
}   // namespace f4m_142a26f30

// @f4 0x142a26f90
// `dynamic initializer for 'fWeaponConditionJam9''   combatformulas.cpp:368
namespace f4m_142a26fa0 {
// src: PC_PDB_2019 0x142a26fa0: fWeaponConditionJam9. One definition, two functions: its dynamic initializer 0x142a26fa0 and its atexit
// destructor 0x142b9c870.
SettingT<GameSettingCollection> fWeaponConditionJam9("fWeaponConditionJam9", 0.0f);
}   // namespace f4m_142a26fa0

// @f4 0x142a27000
// `dynamic initializer for 'fWeaponConditionRateOfFire10''   combatformulas.cpp:393
namespace f4m_142a27010 {
// src: PC_PDB_2019 0x142a27010: fWeaponConditionRateOfFire10. One definition, two functions: its dynamic initializer 0x142a27010 and its atexit
// destructor 0x142b9c8b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire10("fWeaponConditionRateOfFire10", 1.0f);
}   // namespace f4m_142a27010

// @f4 0x142a27070
// `dynamic initializer for 'fWeaponConditionRateOfFire1''   combatformulas.cpp:384
namespace f4m_142a27080 {
// src: PC_PDB_2019 0x142a27080: fWeaponConditionRateOfFire1. One definition, two functions: its dynamic initializer 0x142a27080 and its atexit
// destructor 0x142b9c8f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire1("fWeaponConditionRateOfFire1", 0.5f);
}   // namespace f4m_142a27080

// @f4 0x142a270e0
// `dynamic initializer for 'fWeaponConditionRateOfFire2''   combatformulas.cpp:385
namespace f4m_142a270f0 {
// src: PC_PDB_2019 0x142a270f0: fWeaponConditionRateOfFire2. One definition, two functions: its dynamic initializer 0x142a270f0 and its atexit
// destructor 0x142b9c930.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire2("fWeaponConditionRateOfFire2", 0.55f);
}   // namespace f4m_142a270f0

// @f4 0x142a27150
// `dynamic initializer for 'fWeaponConditionRateOfFire3''   combatformulas.cpp:386
namespace f4m_142a27160 {
// src: PC_PDB_2019 0x142a27160: fWeaponConditionRateOfFire3. One definition, two functions: its dynamic initializer 0x142a27160 and its atexit
// destructor 0x142b9c970.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire3("fWeaponConditionRateOfFire3", 0.6f);
}   // namespace f4m_142a27160

// @f4 0x142a271c0
// `dynamic initializer for 'fWeaponConditionRateOfFire4''   combatformulas.cpp:387
namespace f4m_142a271d0 {
// src: PC_PDB_2019 0x142a271d0: fWeaponConditionRateOfFire4. One definition, two functions: its dynamic initializer 0x142a271d0 and its atexit
// destructor 0x142b9c9b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire4("fWeaponConditionRateOfFire4", 0.65f);
}   // namespace f4m_142a271d0

// @f4 0x142a27230
// `dynamic initializer for 'fWeaponConditionRateOfFire5''   combatformulas.cpp:388
namespace f4m_142a27240 {
// src: PC_PDB_2019 0x142a27240: fWeaponConditionRateOfFire5. One definition, two functions: its dynamic initializer 0x142a27240 and its atexit
// destructor 0x142b9c9f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire5("fWeaponConditionRateOfFire5", 0.7f);
}   // namespace f4m_142a27240

// @f4 0x142a272a0
// `dynamic initializer for 'fWeaponConditionRateOfFire6''   combatformulas.cpp:389
namespace f4m_142a272b0 {
// src: PC_PDB_2019 0x142a272b0: fWeaponConditionRateOfFire6. One definition, two functions: its dynamic initializer 0x142a272b0 and its atexit
// destructor 0x142b9ca30.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire6("fWeaponConditionRateOfFire6", 0.75f);
}   // namespace f4m_142a272b0

// @f4 0x142a27310
// `dynamic initializer for 'fWeaponConditionRateOfFire7''   combatformulas.cpp:390
namespace f4m_142a27320 {
// src: PC_PDB_2019 0x142a27320: fWeaponConditionRateOfFire7. One definition, two functions: its dynamic initializer 0x142a27320 and its atexit
// destructor 0x142b9ca70.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire7("fWeaponConditionRateOfFire7", 0.8f);
}   // namespace f4m_142a27320

// @f4 0x142a27380
// `dynamic initializer for 'fWeaponConditionRateOfFire8''   combatformulas.cpp:391
namespace f4m_142a27390 {
// src: PC_PDB_2019 0x142a27390: fWeaponConditionRateOfFire8. One definition, two functions: its dynamic initializer 0x142a27390 and its atexit
// destructor 0x142b9cab0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire8("fWeaponConditionRateOfFire8", 0.85f);
}   // namespace f4m_142a27390

// @f4 0x142a273f0
// `dynamic initializer for 'fWeaponConditionRateOfFire9''   combatformulas.cpp:392
namespace f4m_142a27400 {
// src: PC_PDB_2019 0x142a27400: fWeaponConditionRateOfFire9. One definition, two functions: its dynamic initializer 0x142a27400 and its atexit
// destructor 0x142b9caf0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire9("fWeaponConditionRateOfFire9", 0.9f);
}   // namespace f4m_142a27400

// @f4 0x142a27460
// `dynamic initializer for 'fWeaponConditionReloadJam10''   combatformulas.cpp:417
namespace f4m_142a27470 {
// src: PC_PDB_2019 0x142a27470: fWeaponConditionReloadJam10. One definition, two functions: its dynamic initializer 0x142a27470 and its atexit
// destructor 0x142b9cb30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam10("fWeaponConditionReloadJam10", 0.0f);
}   // namespace f4m_142a27470

// @f4 0x142a274d0
// `dynamic initializer for 'fWeaponConditionReloadJam1''   combatformulas.cpp:408
namespace f4m_142a274e0 {
// src: PC_PDB_2019 0x142a274e0: fWeaponConditionReloadJam1. One definition, two functions: its dynamic initializer 0x142a274e0 and its atexit
// destructor 0x142b9cb70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam1("fWeaponConditionReloadJam1", 1.0f);
}   // namespace f4m_142a274e0

// @f4 0x142a27540
// `dynamic initializer for 'fWeaponConditionReloadJam2''   combatformulas.cpp:409
namespace f4m_142a27550 {
// src: PC_PDB_2019 0x142a27550: fWeaponConditionReloadJam2. One definition, two functions: its dynamic initializer 0x142a27550 and its atexit
// destructor 0x142b9cbb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam2("fWeaponConditionReloadJam2", 0.75f);
}   // namespace f4m_142a27550

// @f4 0x142a275b0
// `dynamic initializer for 'fWeaponConditionReloadJam3''   combatformulas.cpp:410
namespace f4m_142a275c0 {
// src: PC_PDB_2019 0x142a275c0: fWeaponConditionReloadJam3. One definition, two functions: its dynamic initializer 0x142a275c0 and its atexit
// destructor 0x142b9cbf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam3("fWeaponConditionReloadJam3", 0.5f);
}   // namespace f4m_142a275c0

// @f4 0x142a27620
// `dynamic initializer for 'fWeaponConditionReloadJam4''   combatformulas.cpp:411
namespace f4m_142a27630 {
// src: PC_PDB_2019 0x142a27630: fWeaponConditionReloadJam4. One definition, two functions: its dynamic initializer 0x142a27630 and its atexit
// destructor 0x142b9cc30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam4("fWeaponConditionReloadJam4", 0.25f);
}   // namespace f4m_142a27630

// @f4 0x142a27690
// `dynamic initializer for 'fWeaponConditionReloadJam5''   combatformulas.cpp:412
namespace f4m_142a276a0 {
// src: PC_PDB_2019 0x142a276a0: fWeaponConditionReloadJam5. One definition, two functions: its dynamic initializer 0x142a276a0 and its atexit
// destructor 0x142b9cc70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam5("fWeaponConditionReloadJam5", 0.1f);
}   // namespace f4m_142a276a0

// @f4 0x142a27700
// `dynamic initializer for 'fWeaponConditionReloadJam6''   combatformulas.cpp:413
namespace f4m_142a27710 {
// src: PC_PDB_2019 0x142a27710: fWeaponConditionReloadJam6. One definition, two functions: its dynamic initializer 0x142a27710 and its atexit
// destructor 0x142b9ccb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam6("fWeaponConditionReloadJam6", 0.0f);
}   // namespace f4m_142a27710

// @f4 0x142a27770
// `dynamic initializer for 'fWeaponConditionReloadJam7''   combatformulas.cpp:414
namespace f4m_142a27780 {
// src: PC_PDB_2019 0x142a27780: fWeaponConditionReloadJam7. One definition, two functions: its dynamic initializer 0x142a27780 and its atexit
// destructor 0x142b9ccf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam7("fWeaponConditionReloadJam7", 0.0f);
}   // namespace f4m_142a27780

// @f4 0x142a277e0
// `dynamic initializer for 'fWeaponConditionReloadJam8''   combatformulas.cpp:415
namespace f4m_142a277f0 {
// src: PC_PDB_2019 0x142a277f0: fWeaponConditionReloadJam8. One definition, two functions: its dynamic initializer 0x142a277f0 and its atexit
// destructor 0x142b9cd30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam8("fWeaponConditionReloadJam8", 0.0f);
}   // namespace f4m_142a277f0

// @f4 0x142a27850
// `dynamic initializer for 'fWeaponConditionReloadJam9''   combatformulas.cpp:416
namespace f4m_142a27860 {
// src: PC_PDB_2019 0x142a27860: fWeaponConditionReloadJam9. One definition, two functions: its dynamic initializer 0x142a27860 and its atexit
// destructor 0x142b9cd70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam9("fWeaponConditionReloadJam9", 0.0f);
}   // namespace f4m_142a27860

// @f4 0x142a278c0
// `dynamic initializer for 'fWeaponConditionSpread10''   combatformulas.cpp:442
namespace f4m_142a278d0 {
// src: PC_PDB_2019 0x142a278d0: fWeaponConditionSpread10. One definition, two functions: its dynamic initializer 0x142a278d0 and its atexit
// destructor 0x142b9cdb0.
SettingT<GameSettingCollection> fWeaponConditionSpread10("fWeaponConditionSpread10", 0.0f);
}   // namespace f4m_142a278d0

// @f4 0x142a27930
// `dynamic initializer for 'fWeaponConditionSpread1''   combatformulas.cpp:433
namespace f4m_142a27940 {
// src: PC_PDB_2019 0x142a27940: fWeaponConditionSpread1. One definition, two functions: its dynamic initializer 0x142a27940 and its atexit
// destructor 0x142b9cdf0.
SettingT<GameSettingCollection> fWeaponConditionSpread1("fWeaponConditionSpread1", 1.0f);
}   // namespace f4m_142a27940

// @f4 0x142a279a0
// `dynamic initializer for 'fWeaponConditionSpread2''   combatformulas.cpp:434
namespace f4m_142a279b0 {
// src: PC_PDB_2019 0x142a279b0: fWeaponConditionSpread2. One definition, two functions: its dynamic initializer 0x142a279b0 and its atexit
// destructor 0x142b9ce30.
SettingT<GameSettingCollection> fWeaponConditionSpread2("fWeaponConditionSpread2", 0.8f);
}   // namespace f4m_142a279b0

// @f4 0x142a27a10
// `dynamic initializer for 'fWeaponConditionSpread3''   combatformulas.cpp:435
namespace f4m_142a27a20 {
// src: PC_PDB_2019 0x142a27a20: fWeaponConditionSpread3. One definition, two functions: its dynamic initializer 0x142a27a20 and its atexit
// destructor 0x142b9ce70.
SettingT<GameSettingCollection> fWeaponConditionSpread3("fWeaponConditionSpread3", 0.7f);
}   // namespace f4m_142a27a20

// @f4 0x142a27a80
// `dynamic initializer for 'fWeaponConditionSpread4''   combatformulas.cpp:436
namespace f4m_142a27a90 {
// src: PC_PDB_2019 0x142a27a90: fWeaponConditionSpread4. One definition, two functions: its dynamic initializer 0x142a27a90 and its atexit
// destructor 0x142b9ceb0.
SettingT<GameSettingCollection> fWeaponConditionSpread4("fWeaponConditionSpread4", 0.6f);
}   // namespace f4m_142a27a90

// @f4 0x142a27af0
// `dynamic initializer for 'fWeaponConditionSpread5''   combatformulas.cpp:437
namespace f4m_142a27b00 {
// src: PC_PDB_2019 0x142a27b00: fWeaponConditionSpread5. One definition, two functions: its dynamic initializer 0x142a27b00 and its atexit
// destructor 0x142b9cef0.
SettingT<GameSettingCollection> fWeaponConditionSpread5("fWeaponConditionSpread5", 0.5f);
}   // namespace f4m_142a27b00

// @f4 0x142a27b60
// `dynamic initializer for 'fWeaponConditionSpread6''   combatformulas.cpp:438
namespace f4m_142a27b70 {
// src: PC_PDB_2019 0x142a27b70: fWeaponConditionSpread6. One definition, two functions: its dynamic initializer 0x142a27b70 and its atexit
// destructor 0x142b9cf30.
SettingT<GameSettingCollection> fWeaponConditionSpread6("fWeaponConditionSpread6", 0.4f);
}   // namespace f4m_142a27b70

// @f4 0x142a27bd0
// `dynamic initializer for 'fWeaponConditionSpread7''   combatformulas.cpp:439
namespace f4m_142a27be0 {
// src: PC_PDB_2019 0x142a27be0: fWeaponConditionSpread7. One definition, two functions: its dynamic initializer 0x142a27be0 and its atexit
// destructor 0x142b9cf70.
SettingT<GameSettingCollection> fWeaponConditionSpread7("fWeaponConditionSpread7", 0.3f);
}   // namespace f4m_142a27be0

// @f4 0x142a27c40
// `dynamic initializer for 'fWeaponConditionSpread8''   combatformulas.cpp:440
namespace f4m_142a27c50 {
// src: PC_PDB_2019 0x142a27c50: fWeaponConditionSpread8. One definition, two functions: its dynamic initializer 0x142a27c50 and its atexit
// destructor 0x142b9cfb0.
SettingT<GameSettingCollection> fWeaponConditionSpread8("fWeaponConditionSpread8", 0.2f);
}   // namespace f4m_142a27c50

// @f4 0x142a27cb0
// `dynamic initializer for 'fWeaponConditionSpread9''   combatformulas.cpp:441
namespace f4m_142a27cc0 {
// src: PC_PDB_2019 0x142a27cc0: fWeaponConditionSpread9. One definition, two functions: its dynamic initializer 0x142a27cc0 and its atexit
// destructor 0x142b9cff0.
SettingT<GameSettingCollection> fWeaponConditionSpread9("fWeaponConditionSpread9", 0.1f);
}   // namespace f4m_142a27cc0

// @f4 0x142a27d20
// `dynamic initializer for 'fWeaponTwoHandedAnimationSpeedMult''   combatformulas.cpp:886
namespace f4m_142a27d30 {
// src: PC_PDB_2019 0x142a27d30: fWeaponTwoHandedAnimationSpeedMult. One definition, two functions: its dynamic initializer 0x142a27d30 and its atexit
// destructor 0x142b9d030.
SettingT<GameSettingCollection> fWeaponTwoHandedAnimationSpeedMult("fWeaponTwoHandedAnimationSpeedMult", 1.5f);
}   // namespace f4m_142a27d30

// @f4 0x142a27d90
// `dynamic initializer for 'iAICombatMaxAllySummonCount''   combatformulas.cpp:646
namespace f4m_142a27da0 {
// src: PC_PDB_2019 0x142a27da0: iAICombatMaxAllySummonCount. One definition, two functions: its dynamic initializer 0x142a27da0 and its atexit
// destructor 0x142b9d070.
SettingT<GameSettingCollection> iAICombatMaxAllySummonCount("iAICombatMaxAllySummonCount", 3);
}   // namespace f4m_142a27da0

// @f4 0x142a27df0
// `dynamic initializer for 'iAICombatMinDetection''   combatformulas.cpp:657
namespace f4m_142a27e00 {
// src: PC_PDB_2019 0x142a27e00: iAICombatMinDetection. One definition, two functions: its dynamic initializer 0x142a27e00 and its atexit
// destructor 0x142b9d0b0.
SettingT<GameSettingCollection> iAICombatMinDetection("iAICombatMinDetection", -50);
}   // namespace f4m_142a27e00

// @f4 0x142a27e50
// `dynamic initializer for 'iAICombatRestoreHealthPercentage''   combatformulas.cpp:652
namespace f4m_142a27e60 {
// src: PC_PDB_2019 0x142a27e60: iAICombatRestoreHealthPercentage. One definition, two functions: its dynamic initializer 0x142a27e60 and its atexit
// destructor 0x142b9d0f0.
SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage("iAICombatRestoreHealthPercentage", 30);
}   // namespace f4m_142a27e60

// @f4 0x142a27eb0
// `dynamic initializer for 'iAICombatRestoreMagickaPercentage''   combatformulas.cpp:653
namespace f4m_142a27ec0 {
// src: PC_PDB_2019 0x142a27ec0: iAICombatRestoreMagickaPercentage. One definition, two functions: its dynamic initializer 0x142a27ec0 and its atexit
// destructor 0x142b9d130.
SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage("iAICombatRestoreMagickaPercentage", 30);
}   // namespace f4m_142a27ec0

// @f4 0x142a27f10
// `dynamic initializer for 'iAIFleeMaxHitCount''   combatformulas.cpp:84
namespace f4m_142a27f20 {
// src: PC_PDB_2019 0x142a27f20: iAIFleeMaxHitCount. One definition, two functions: its dynamic initializer 0x142a27f20 and its atexit
// destructor 0x142b9d170.
SettingT<GameSettingCollection> iAIFleeMaxHitCount("iAIFleeMaxHitCount", 3);
}   // namespace f4m_142a27f20

// @f4 0x142a27f70
// `dynamic initializer for 'iAINPCRacePowerChance''   combatformulas.cpp:612
namespace f4m_142a27f80 {
// src: PC_PDB_2019 0x142a27f80: iAINPCRacePowerChance. One definition, two functions: its dynamic initializer 0x142a27f80 and its atexit
// destructor 0x142b9d1b0.
SettingT<GameSettingCollection> iAINPCRacePowerChance("iAINPCRacePowerChance", 5);
}   // namespace f4m_142a27f80

// @f4 0x142a27fd0
// `dynamic initializer for 'iAimingNumIterations''   combatformulas.cpp:561
namespace f4m_142a27fe0 {
// src: PC_PDB_2019 0x142a27fe0: iAimingNumIterations. One definition, two functions: its dynamic initializer 0x142a27fe0 and its atexit
// destructor 0x142b9d1f0.
SettingT<GameSettingCollection> iAimingNumIterations("iAimingNumIterations", 10);
}   // namespace f4m_142a27fe0

// @f4 0x142a28030
// `dynamic initializer for 'iArmorDamageBootsChance''   combatformulas.cpp:474
namespace f4m_142a28040 {
// src: PC_PDB_2019 0x142a28040: iArmorDamageBootsChance. One definition, two functions: its dynamic initializer 0x142a28040 and its atexit
// destructor 0x142b9d230.
SettingT<GameSettingCollection> iArmorDamageBootsChance("iArmorDamageBootsChance", 10);
}   // namespace f4m_142a28040

// @f4 0x142a28090
// `dynamic initializer for 'iArmorDamageCuirassChance''   combatformulas.cpp:470
namespace f4m_142a280a0 {
// src: PC_PDB_2019 0x142a280a0: iArmorDamageCuirassChance. One definition, two functions: its dynamic initializer 0x142a280a0 and its atexit
// destructor 0x142b9d270.
SettingT<GameSettingCollection> iArmorDamageCuirassChance("iArmorDamageCuirassChance", 25);
}   // namespace f4m_142a280a0

// @f4 0x142a280f0
// `dynamic initializer for 'iArmorDamageGauntletsChance''   combatformulas.cpp:473
namespace f4m_142a28100 {
// src: PC_PDB_2019 0x142a28100: iArmorDamageGauntletsChance. One definition, two functions: its dynamic initializer 0x142a28100 and its atexit
// destructor 0x142b9d2b0.
SettingT<GameSettingCollection> iArmorDamageGauntletsChance("iArmorDamageGauntletsChance", 10);
}   // namespace f4m_142a28100

// @f4 0x142a28150
// `dynamic initializer for 'iArmorDamageGreavesChance''   combatformulas.cpp:471
namespace f4m_142a28160 {
// src: PC_PDB_2019 0x142a28160: iArmorDamageGreavesChance. One definition, two functions: its dynamic initializer 0x142a28160 and its atexit
// destructor 0x142b9d2f0.
SettingT<GameSettingCollection> iArmorDamageGreavesChance("iArmorDamageGreavesChance", 15);
}   // namespace f4m_142a28160

// @f4 0x142a281b0
// `dynamic initializer for 'iArmorDamageHelmChance''   combatformulas.cpp:472
namespace f4m_142a281c0 {
// src: PC_PDB_2019 0x142a281c0: iArmorDamageHelmChance. One definition, two functions: its dynamic initializer 0x142a281c0 and its atexit
// destructor 0x142b9d330.
SettingT<GameSettingCollection> iArmorDamageHelmChance("iArmorDamageHelmChance", 10);
}   // namespace f4m_142a281c0

// @f4 0x142a28210
// `dynamic initializer for 'iArmorDamageShieldChance''   combatformulas.cpp:475
namespace f4m_142a28220 {
// src: PC_PDB_2019 0x142a28220: iArmorDamageShieldChance. One definition, two functions: its dynamic initializer 0x142a28220 and its atexit
// destructor 0x142b9d370.
SettingT<GameSettingCollection> iArmorDamageShieldChance("iArmorDamageShieldChance", 30);
}   // namespace f4m_142a28220

// @f4 0x142a28270
// `dynamic initializer for 'iArrowInventoryChance''   combatformulas.cpp:562
namespace f4m_142a28280 {
// src: PC_PDB_2019 0x142a28280: iArrowInventoryChance. One definition, two functions: its dynamic initializer 0x142a28280 and its atexit
// destructor 0x142b9d3b0.
SettingT<GameSettingCollection> iArrowInventoryChance("iArrowInventoryChance", 50);
}   // namespace f4m_142a28280

// @f4 0x142a282d0
// `dynamic initializer for 'iArrowMaxCount''   combatformulas.cpp:804
namespace f4m_142a282e0 {
// src: PC_PDB_2019 0x142a282e0: iArrowMaxCount. One definition, two functions: its dynamic initializer 0x142a282e0 and its atexit
// destructor 0x142b9d3f0.
SettingT<GameSettingCollection> iArrowMaxCount("iArrowMaxCount", 32);
}   // namespace f4m_142a282e0

// @f4 0x142a28330
// `dynamic initializer for 'iAvoidHurtingNonTargetsResponsibility''   combatformulas.cpp:106
namespace f4m_142a28340 {
// src: PC_PDB_2019 0x142a28340: iAvoidHurtingNonTargetsResponsibility. One definition, two functions: its dynamic initializer 0x142a28340 and its atexit
// destructor 0x142b9d430.
SettingT<GameSettingCollection> iAvoidHurtingNonTargetsResponsibility("iAvoidHurtingNonTargetsResponsibility", 50);
}   // namespace f4m_142a28340

// @f4 0x142a28390
// `dynamic initializer for 'iBallisticProjectilePathPickSegments''   combatformulas.cpp:148
namespace f4m_142a283a0 {
// src: PC_PDB_2019 0x142a283a0: iBallisticProjectilePathPickSegments. One definition, two functions: its dynamic initializer 0x142a283a0 and its atexit
// destructor 0x142b9d470.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments("iBallisticProjectilePathPickSegments", 4);
}   // namespace f4m_142a283a0

// @f4 0x142a283f0
// `dynamic initializer for 'iBallisticProjectilePathPickSegmentsPlayer''   combatformulas.cpp:149
namespace f4m_142a28400 {
// src: PC_PDB_2019 0x142a28400: iBallisticProjectilePathPickSegmentsPlayer. One definition, two functions: its dynamic initializer 0x142a28400 and its atexit
// destructor 0x142b9d4b0.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer("iBallisticProjectilePathPickSegmentsPlayer", 32);
}   // namespace f4m_142a28400

// @f4 0x142a28450
// `dynamic initializer for 'iBloodSplatterMaxCount''   combatformulas.cpp:705
namespace f4m_142a28460 {
// src: PC_PDB_2019 0x142a28460: iBloodSplatterMaxCount. One definition, two functions: its dynamic initializer 0x142a28460 and its atexit
// destructor 0x142b9d4f0.
SettingT<GameSettingCollection> iBloodSplatterMaxCount("iBloodSplatterMaxCount", 10);
}   // namespace f4m_142a28460

// @f4 0x142a284b0
// `dynamic initializer for 'iCombatCastDrainMinimumValue''   combatformulas.cpp:635
namespace f4m_142a284c0 {
// src: PC_PDB_2019 0x142a284c0: iCombatCastDrainMinimumValue. One definition, two functions: its dynamic initializer 0x142a284c0 and its atexit
// destructor 0x142b9d530.
SettingT<GameSettingCollection> iCombatCastDrainMinimumValue("iCombatCastDrainMinimumValue", 1);
}   // namespace f4m_142a284c0

// @f4 0x142a28510
// `dynamic initializer for 'iCombatDismemberPartChance''   combatformulas.cpp:854
namespace f4m_142a28520 {
// src: PC_PDB_2019 0x142a28520: iCombatDismemberPartChance. One definition, two functions: its dynamic initializer 0x142a28520 and its atexit
// destructor 0x142b9d570.
SettingT<GameSettingCollection> iCombatDismemberPartChance("iCombatDismemberPartChance", 25);
}   // namespace f4m_142a28520

// @f4 0x142a28570
// `dynamic initializer for 'iCombatExplodePartChance''   combatformulas.cpp:855
namespace f4m_142a28580 {
// src: PC_PDB_2019 0x142a28580: iCombatExplodePartChance. One definition, two functions: its dynamic initializer 0x142a28580 and its atexit
// destructor 0x142b9d5b0.
SettingT<GameSettingCollection> iCombatExplodePartChance("iCombatExplodePartChance", 5);
}   // namespace f4m_142a28580

// @f4 0x142a285d0
// `dynamic initializer for 'iCombatHighPriorityModifier''   combatformulas.cpp:616
namespace f4m_142a285e0 {
// src: PC_PDB_2019 0x142a285e0: iCombatHighPriorityModifier. One definition, two functions: its dynamic initializer 0x142a285e0 and its atexit
// destructor 0x142b9d5f0.
SettingT<GameSettingCollection> iCombatHighPriorityModifier("iCombatHighPriorityModifier", 100);
}   // namespace f4m_142a285e0

// @f4 0x142a28630
// `dynamic initializer for 'iCombatTargetPlayerSoftCap''   combatformulas.cpp:100
namespace f4m_142a28640 {
// src: PC_PDB_2019 0x142a28640: iCombatTargetPlayerSoftCap. One definition, two functions: its dynamic initializer 0x142a28640 and its atexit
// destructor 0x142b9d630.
SettingT<GameSettingCollection> iCombatTargetPlayerSoftCap("iCombatTargetPlayerSoftCap", 15);
}   // namespace f4m_142a28640

// @f4 0x142a28690
// `dynamic initializer for 'iDebrisMaxCount''   combatformulas.cpp:537
namespace f4m_142a286a0 {
// src: PC_PDB_2019 0x142a286a0: iDebrisMaxCount. One definition, two functions: its dynamic initializer 0x142a286a0 and its atexit
// destructor 0x142b9d670.
SettingT<GameSettingCollection> iDebrisMaxCount("iDebrisMaxCount", 25);
}   // namespace f4m_142a286a0

// @f4 0x142a286f0
// `dynamic initializer for 'iDismemberBloodDecalCount''   combatformulas.cpp:689
namespace f4m_142a28700 {
// src: PC_PDB_2019 0x142a28700: iDismemberBloodDecalCount. One definition, two functions: its dynamic initializer 0x142a28700 and its atexit
// destructor 0x142b9d6b0.
SettingT<GameSettingCollection> iDismemberBloodDecalCount("iDismemberBloodDecalCount", 10);
}   // namespace f4m_142a28700

// @f4 0x142a28750
// `dynamic initializer for 'iIronSightsDOFMode''   combatformulas.cpp:292
namespace f4m_142a28760 {
// src: PC_PDB_2019 0x142a28760: iIronSightsDOFMode. One definition, two functions: its dynamic initializer 0x142a28760 and its atexit
// destructor 0x142b9d6f0.
SettingT<GameSettingCollection> iIronSightsDOFMode("iIronSightsDOFMode", 1);
}   // namespace f4m_142a28760

// @f4 0x142a287b0
// `dynamic initializer for 'iKillCamLevelOffset''   combatformulas.cpp:2309
namespace f4m_142a287c0 {
// src: PC_PDB_2019 0x142a287c0: iKillCamLevelOffset. One definition, two functions: its dynamic initializer 0x142a287c0 and its atexit
// destructor 0x142b9d730.
SettingT<GameSettingCollection> iKillCamLevelOffset("iKillCamLevelOffset", 4);
}   // namespace f4m_142a287c0

// @f4 0x142a28810
// `dynamic initializer for 'iLargeProjectilePickCount''   combatformulas.cpp:151
namespace f4m_142a28820 {
// src: PC_PDB_2019 0x142a28820: iLargeProjectilePickCount. One definition, two functions: its dynamic initializer 0x142a28820 and its atexit
// destructor 0x142b9d770.
SettingT<GameSettingCollection> iLargeProjectilePickCount("iLargeProjectilePickCount", 4);
}   // namespace f4m_142a28820

// @f4 0x142a28870
// `dynamic initializer for 'iMessCrippledLimbExplodeBonus''   combatformulas.cpp:684
namespace f4m_142a28880 {
// src: PC_PDB_2019 0x142a28880: iMessCrippledLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28880 and its atexit
// destructor 0x142b9d7b0.
SettingT<GameSettingCollection> iMessCrippledLimbExplodeBonus("iMessCrippledLimbExplodeBonus", 50);
}   // namespace f4m_142a28880

// @f4 0x142a288d0
// `dynamic initializer for 'iMessIntactLimbDismemberChance''   combatformulas.cpp:682
namespace f4m_142a288e0 {
// src: PC_PDB_2019 0x142a288e0: iMessIntactLimbDismemberChance. One definition, two functions: its dynamic initializer 0x142a288e0 and its atexit
// destructor 0x142b9d7f0.
SettingT<GameSettingCollection> iMessIntactLimbDismemberChance("iMessIntactLimbDismemberChance", 75);
}   // namespace f4m_142a288e0

// @f4 0x142a28930
// `dynamic initializer for 'iMessIntactLimbExplodeBonus''   combatformulas.cpp:683
namespace f4m_142a28940 {
// src: PC_PDB_2019 0x142a28940: iMessIntactLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28940 and its atexit
// destructor 0x142b9d830.
SettingT<GameSettingCollection> iMessIntactLimbExplodeBonus("iMessIntactLimbExplodeBonus", 50);
}   // namespace f4m_142a28940

// @f4 0x142a28990
// `dynamic initializer for 'iMessTargetedLimbExplodeBonus''   combatformulas.cpp:685
namespace f4m_142a289a0 {
// src: PC_PDB_2019 0x142a289a0: iMessTargetedLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a289a0 and its atexit
// destructor 0x142b9d870.
SettingT<GameSettingCollection> iMessTargetedLimbExplodeBonus("iMessTargetedLimbExplodeBonus", 50);
}   // namespace f4m_142a289a0

// @f4 0x142a289f0
// `dynamic initializer for 'iMessTorsoExplodeChance''   combatformulas.cpp:686
namespace f4m_142a28a00 {
// src: PC_PDB_2019 0x142a28a00: iMessTorsoExplodeChance. One definition, two functions: its dynamic initializer 0x142a28a00 and its atexit
// destructor 0x142b9d8b0.
SettingT<GameSettingCollection> iMessTorsoExplodeChance("iMessTorsoExplodeChance", 50);
}   // namespace f4m_142a28a00

// @f4 0x142a28a50
// `dynamic initializer for 'iMineDisarmExperience''   combatformulas.cpp:574
namespace f4m_142a28a60 {
// src: PC_PDB_2019 0x142a28a60: iMineDisarmExperience. One definition, two functions: its dynamic initializer 0x142a28a60 and its atexit
// destructor 0x142b9d8f0.
SettingT<GameSettingCollection> iMineDisarmExperience("iMineDisarmExperience", 0);
}   // namespace f4m_142a28a60

// @f4 0x142a28ab0
// `dynamic initializer for 'iPartialCrippleAV''   combatformulas.cpp:949
namespace f4m_142a28ac0 {
// src: PC_PDB_2019 0x142a28ac0: iPartialCrippleAV. One definition, two functions: its dynamic initializer 0x142a28ac0 and its atexit
// destructor 0x142b9d930.
SettingT<GameSettingCollection> iPartialCrippleAV("iPartialCrippleAV", 30);
}   // namespace f4m_142a28ac0

// @f4 0x142a28b10
// `dynamic initializer for 'iPerkAttackDisarmChance''   combatformulas.cpp:620
namespace f4m_142a28b20 {
// src: PC_PDB_2019 0x142a28b20: iPerkAttackDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b20 and its atexit
// destructor 0x142b9d970.
SettingT<GameSettingCollection> iPerkAttackDisarmChance("iPerkAttackDisarmChance", 5);
}   // namespace f4m_142a28b20

// @f4 0x142a28b70
// `dynamic initializer for 'iPerkBlockDisarmChance''   combatformulas.cpp:621
namespace f4m_142a28b80 {
// src: PC_PDB_2019 0x142a28b80: iPerkBlockDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b80 and its atexit
// destructor 0x142b9d9b0.
SettingT<GameSettingCollection> iPerkBlockDisarmChance("iPerkBlockDisarmChance", 5);
}   // namespace f4m_142a28b80

// @f4 0x142a28bd0
// `dynamic initializer for 'iPerkBlockStaggerChance''   combatformulas.cpp:622
namespace f4m_142a28be0 {
// src: PC_PDB_2019 0x142a28be0: iPerkBlockStaggerChance. One definition, two functions: its dynamic initializer 0x142a28be0 and its atexit
// destructor 0x142b9d9f0.
SettingT<GameSettingCollection> iPerkBlockStaggerChance("iPerkBlockStaggerChance", 5);
}   // namespace f4m_142a28be0

// @f4 0x142a28c30
// `dynamic initializer for 'iPerkGrenadeTrajectorySplineColor''   combatformulas.cpp:957
namespace f4m_142a28c40 {
// src: PC_PDB_2019 0x142a28c40: iPerkGrenadeTrajectorySplineColor. One definition, two functions: its dynamic initializer 0x142a28c40 and its atexit
// destructor 0x142b9da30.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineColor("iPerkGrenadeTrajectorySplineColor", 7076989);
}   // namespace f4m_142a28c40

// @f4 0x142a28c90
// `dynamic initializer for 'iPerkGrenadeTrajectorySplineSliceCount''   combatformulas.cpp:958
namespace f4m_142a28ca0 {
// src: PC_PDB_2019 0x142a28ca0: iPerkGrenadeTrajectorySplineSliceCount. One definition, two functions: its dynamic initializer 0x142a28ca0 and its atexit
// destructor 0x142b9da70.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineSliceCount("iPerkGrenadeTrajectorySplineSliceCount", 12);
}   // namespace f4m_142a28ca0

// @f4 0x142a28cf0
// `dynamic initializer for 'iPerkGrenadeTrajectoryStartSegmentCount''   combatformulas.cpp:967
namespace f4m_142a28d00 {
// src: PC_PDB_2019 0x142a28d00: iPerkGrenadeTrajectoryStartSegmentCount. One definition, two functions: its dynamic initializer 0x142a28d00 and its atexit
// destructor 0x142b9dab0.
SettingT<GameSettingCollection> iPerkGrenadeTrajectoryStartSegmentCount("iPerkGrenadeTrajectoryStartSegmentCount", 10);
}   // namespace f4m_142a28d00

// @f4 0x142a28d50
// `dynamic initializer for 'iPerkHandToHandBlockRecoilChance''   combatformulas.cpp:627
namespace f4m_142a28d60 {
// src: PC_PDB_2019 0x142a28d60: iPerkHandToHandBlockRecoilChance. One definition, two functions: its dynamic initializer 0x142a28d60 and its atexit
// destructor 0x142b9daf0.
SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance("iPerkHandToHandBlockRecoilChance", 25);
}   // namespace f4m_142a28d60

// @f4 0x142a28db0
// `dynamic initializer for 'iPerkLightArmorMasterMinSum''   combatformulas.cpp:630
namespace f4m_142a28dc0 {
// src: PC_PDB_2019 0x142a28dc0: iPerkLightArmorMasterMinSum. One definition, two functions: its dynamic initializer 0x142a28dc0 and its atexit
// destructor 0x142b9db30.
SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum("iPerkLightArmorMasterMinSum", 5);
}   // namespace f4m_142a28dc0

// @f4 0x142a28e10
// `dynamic initializer for 'iPerkMarksmanKnockdownChance''   combatformulas.cpp:624
namespace f4m_142a28e20 {
// src: PC_PDB_2019 0x142a28e20: iPerkMarksmanKnockdownChance. One definition, two functions: its dynamic initializer 0x142a28e20 and its atexit
// destructor 0x142b9db70.
SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance("iPerkMarksmanKnockdownChance", 5);
}   // namespace f4m_142a28e20

// @f4 0x142a28e70
// `dynamic initializer for 'iPerkMarksmanParalyzeChance''   combatformulas.cpp:625
namespace f4m_142a28e80 {
// src: PC_PDB_2019 0x142a28e80: iPerkMarksmanParalyzeChance. One definition, two functions: its dynamic initializer 0x142a28e80 and its atexit
// destructor 0x142b9dbb0.
SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance("iPerkMarksmanParalyzeChance", 5);
}   // namespace f4m_142a28e80

// @f4 0x142a28ed0
// `dynamic initializer for 'iPlayerCoverPeekIntervalCount''   combatformulas.cpp:931
namespace f4m_142a28ee0 {
// src: PC_PDB_2019 0x142a28ee0: iPlayerCoverPeekIntervalCount. One definition, two functions: its dynamic initializer 0x142a28ee0 and its atexit
// destructor 0x142b9dbf0.
SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount("iPlayerCoverPeekIntervalCount", 8);
}   // namespace f4m_142a28ee0

// @f4 0x142a28f30
// `dynamic initializer for 'iPlayerCoverPeekOverIntervalCount''   combatformulas.cpp:932
namespace f4m_142a28f40 {
// src: PC_PDB_2019 0x142a28f40: iPlayerCoverPeekOverIntervalCount. One definition, two functions: its dynamic initializer 0x142a28f40 and its atexit
// destructor 0x142b9dc30.
SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount("iPlayerCoverPeekOverIntervalCount", 2);
}   // namespace f4m_142a28f40

// @f4 0x142a28f90
// `dynamic initializer for 'iProjectileMaxRefCount''   combatformulas.cpp:563
namespace f4m_142a28fa0 {
// src: PC_PDB_2019 0x142a28fa0: iProjectileMaxRefCount. One definition, two functions: its dynamic initializer 0x142a28fa0 and its atexit
// destructor 0x142b9dc70.
SettingT<GameSettingCollection> iProjectileMaxRefCount("iProjectileMaxRefCount", 15);
}   // namespace f4m_142a28fa0

// @f4 0x142a28ff0
// `dynamic initializer for 'iProjectileMineShooterCanTrigger''   combatformulas.cpp:583
namespace f4m_142a29000 {
// src: PC_PDB_2019 0x142a29000: iProjectileMineShooterCanTrigger. One definition, two functions: its dynamic initializer 0x142a29000 and its atexit
// destructor 0x142b9dcb0.
SettingT<GameSettingCollection> iProjectileMineShooterCanTrigger("iProjectileMineShooterCanTrigger", 0);
}   // namespace f4m_142a29000

// @f4 0x142a29050
// `dynamic initializer for 'iStaggerAttackChance''   combatformulas.cpp:557
namespace f4m_142a29060 {
// src: PC_PDB_2019 0x142a29060: iStaggerAttackChance. One definition, two functions: its dynamic initializer 0x142a29060 and its atexit
// destructor 0x142b9dcf0.
SettingT<GameSettingCollection> iStaggerAttackChance("iStaggerAttackChance", 100);
}   // namespace f4m_142a29060

// @f4 0x142a290b0
// `dynamic initializer for 'iStaggerBlockOffset''   combatformulas.cpp:558
namespace f4m_142a290c0 {
// src: PC_PDB_2019 0x142a290c0: iStaggerBlockOffset. One definition, two functions: its dynamic initializer 0x142a290c0 and its atexit
// destructor 0x142b9dd30.
SettingT<GameSettingCollection> iStaggerBlockOffset("iStaggerBlockOffset", 1);
}   // namespace f4m_142a290c0

// @f4 0x142a29110
// `dynamic initializer for 'iVATSCameraHitDist''   combatformulas.cpp:304
namespace f4m_142a29120 {
// src: PC_PDB_2019 0x142a29120: iVATSCameraHitDist. One definition, two functions: its dynamic initializer 0x142a29120 and its atexit
// destructor 0x142b9dd70.
SettingT<GameSettingCollection> iVATSCameraHitDist("iVATSCameraHitDist", 100);
}   // namespace f4m_142a29120

// @f4 0x142a29170
// `dynamic initializer for 'iVATSStrangerMaxHP''   combatformulas.cpp:338
namespace f4m_142a29180 {
// src: PC_PDB_2019 0x142a29180: iVATSStrangerMaxHP. One definition, two functions: its dynamic initializer 0x142a29180 and its atexit
// destructor 0x142b9ddb0.
SettingT<GameSettingCollection> iVATSStrangerMaxHP("iVATSStrangerMaxHP", 50);
}   // namespace f4m_142a29180

// @f4 0x142a291d0
// `dynamic initializer for 'iWeaponCriticalHitDropChance''   combatformulas.cpp:736
namespace f4m_142a291e0 {
// src: PC_PDB_2019 0x142a291e0: iWeaponCriticalHitDropChance. One definition, two functions: its dynamic initializer 0x142a291e0 and its atexit
// destructor 0x142b9ddf0.
SettingT<GameSettingCollection> iWeaponCriticalHitDropChance("iWeaponCriticalHitDropChance", 100);
}   // namespace f4m_142a291e0

// @f4 0x142a29230
// `dynamic initializer for 'sActivateCreatureCalmed''   combatformulas.cpp:660
namespace f4m_142a29240 {
// src: PC_PDB_2019 0x142a29240: sActivateCreatureCalmed. One definition, two functions: its dynamic initializer 0x142a29240 and its atexit
// destructor 0x142b9de30.
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");
}   // namespace f4m_142a29240

// @f4 0x142a29290
// `dynamic initializer for 'sActivateNPCCalmed''   combatformulas.cpp:659
namespace f4m_142a292a0 {
// src: PC_PDB_2019 0x142a292a0: sActivateNPCCalmed. One definition, two functions: its dynamic initializer 0x142a292a0 and its atexit
// destructor 0x142b9de70.
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");
}   // namespace f4m_142a292a0

// @f4 0x142a292f0
// `dynamic initializer for 'sBloodParticleDefault''   combatformulas.cpp:601
namespace f4m_142a29300 {
// src: PC_PDB_2019 0x142a29300: sBloodParticleDefault. One definition, two functions: its dynamic initializer 0x142a29300 and its atexit
// destructor 0x142b9deb0.
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");
}   // namespace f4m_142a29300

// @f4 0x142a29350
// `dynamic initializer for 'sBloodParticleMeleeDefault''   combatformulas.cpp:605
namespace f4m_142a29360 {
// src: PC_PDB_2019 0x142a29360: sBloodParticleMeleeDefault. One definition, two functions: its dynamic initializer 0x142a29360 and its atexit
// destructor 0x142b9def0.
SettingT<GameSettingCollection> sBloodParticleMeleeDefault("sBloodParticleMeleeDefault", "Effects\\ImpactMeleeBloodSpray01.nif");
}   // namespace f4m_142a29360

// @f4 0x142a293b0
// `dynamic initializer for 'sBloodSplatterAlpha01OPTFilename''   combatformulas.cpp:713
namespace f4m_142a293c0 {
// src: PC_PDB_2019 0x142a293c0: sBloodSplatterAlpha01OPTFilename. One definition, two functions: its dynamic initializer 0x142a293c0 and its atexit
// destructor 0x142b9df30.
SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename("sBloodSplatterAlpha01OPTFilename", "Textures\\Gore\\ScreenBloodAlpha01OPT.dds");
}   // namespace f4m_142a293c0

// @f4 0x142a29410
// `dynamic initializer for 'sBloodSplatterColor01OPTFilename''   combatformulas.cpp:714
namespace f4m_142a29420 {
// src: PC_PDB_2019 0x142a29420: sBloodSplatterColor01OPTFilename. One definition, two functions: its dynamic initializer 0x142a29420 and its atexit
// destructor 0x142b9df70.
SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename("sBloodSplatterColor01OPTFilename", "Textures\\Gore\\ScreenBloodColor01OPT.dds");
}   // namespace f4m_142a29420

// @f4 0x142a29470
// `dynamic initializer for 'sBloodSplatterFlare01Filename''   combatformulas.cpp:715
namespace f4m_142a29480 {
// src: PC_PDB_2019 0x142a29480: sBloodSplatterFlare01Filename. One definition, two functions: its dynamic initializer 0x142a29480 and its atexit
// destructor 0x142b9dfb0.
SettingT<GameSettingCollection> sBloodSplatterFlare01Filename("sBloodSplatterFlare01Filename", "Textures\\Effects\\FXBloodFlare.dds");
}   // namespace f4m_142a29480

// @f4 0x142a294d0
// `dynamic initializer for 'sBloodTextureDefault''   combatformulas.cpp:604
namespace f4m_142a294e0 {
// src: PC_PDB_2019 0x142a294e0: sBloodTextureDefault. One definition, two functions: its dynamic initializer 0x142a294e0 and its atexit
// destructor 0x142b9dff0.
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");
}   // namespace f4m_142a294e0

// @f4 0x142a29530
// `dynamic initializer for 'sDismemberParticleDefault''   combatformulas.cpp:602
namespace f4m_142a29540 {
// src: PC_PDB_2019 0x142a29540: sDismemberParticleDefault. One definition, two functions: its dynamic initializer 0x142a29540 and its atexit
// destructor 0x142b9e030.
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");
}   // namespace f4m_142a29540

// @f4 0x142a29590
// `dynamic initializer for 'sDismemberRobotParticleDefault''   combatformulas.cpp:603
namespace f4m_142a295a0 {
// src: PC_PDB_2019 0x142a295a0: sDismemberRobotParticleDefault. One definition, two functions: its dynamic initializer 0x142a295a0 and its atexit
// destructor 0x142b9e070.
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");
}   // namespace f4m_142a295a0

// @f4 0x142a295f0
// `dynamic initializer for 'sImpactParticleConcreteDefault''   combatformulas.cpp:607
namespace f4m_142a29600 {
// src: PC_PDB_2019 0x142a29600: sImpactParticleConcreteDefault. One definition, two functions: its dynamic initializer 0x142a29600 and its atexit
// destructor 0x142b9e0b0.
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");
}   // namespace f4m_142a29600

// @f4 0x142a29650
// `dynamic initializer for 'sImpactParticleMetalDefault''   combatformulas.cpp:606
namespace f4m_142a29660 {
// src: PC_PDB_2019 0x142a29660: sImpactParticleMetalDefault. One definition, two functions: its dynamic initializer 0x142a29660 and its atexit
// destructor 0x142b9e0f0.
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");
}   // namespace f4m_142a29660

// @f4 0x142a296b0
// `dynamic initializer for 'sImpactParticleWoodDefault''   combatformulas.cpp:608
namespace f4m_142a296c0 {
// src: PC_PDB_2019 0x142a296c0: sImpactParticleWoodDefault. One definition, two functions: its dynamic initializer 0x142a296c0 and its atexit
// destructor 0x142b9e130.
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");
}   // namespace f4m_142a296c0

// @f4 0x142a29710
// `dynamic initializer for 'sNormalWeaponsResisted''   combatformulas.cpp:614
namespace f4m_142a29720 {
// src: PC_PDB_2019 0x142a29720: sNormalWeaponsResisted. One definition, two functions: its dynamic initializer 0x142a29720 and its atexit
// destructor 0x142b9e170.
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
}   // namespace f4m_142a29720

// @f4 0x142a29770
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a29780 {
// A point or scale vector.
struct Point3
{
    float x;
    float y;
    float z;
};

extern float fBS2HkScaleSC_f;
extern Point3 vBS2HkScaleSC_f;

// Static initializer: a uniform vector built from the base value.
void bhkConvert_init_vBS2HkScaleSC()
{
    float value = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f.x = value;
    vBS2HkScaleSC_f.y = value;
    vBS2HkScaleSC_f.z = value;
}
}   // namespace f4m_142a29780

// @f4 0x142a297a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a297b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459dc2b4;
extern float DAT_1459dc2b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459dc2b4 = fHk2BSScaleSC;
	DAT_1459dc2b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a297b0

// @f4 0x142b92280
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b92290 {
struct HandleObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[HandleSlotCount];

void destroy_HandleEntries() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038 + HandleSlotCount;
    do {
        HandleObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}
}   // namespace f4m_142b92290

// @f4 0x142b92320
// `dynamic atexit destructor for 'ActionAttackMissed''
namespace f4m_142b92330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionAttackMissed_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionAttackMissed() { BGSDefaultObject_dtor(&ActionAttackMissed_f); }
}   // namespace f4m_142b92330

// @f4 0x142b92330
// `dynamic atexit destructor for 'ActionLegsCritical''
namespace f4m_142b92340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionLegsCritical_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionLegsCritical() { BGSDefaultObject_dtor(&ActionLegsCritical_f); }
}   // namespace f4m_142b92340

// @f4 0x142b92340
// `dynamic atexit destructor for 'ActionLegsHeal''
namespace f4m_142b92350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionLegsHeal_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionLegsHeal() { BGSDefaultObject_dtor(&ActionLegsHeal_f); }
}   // namespace f4m_142b92350

// @f4 0x142b92350
// `dynamic atexit destructor for 'ActorAllowSubsegmentDamage_DO''
namespace f4m_142b92360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorAllowSubsegmentDamage_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActorAllowSubsegmentDamage_DO() { BGSDefaultObject_dtor(&ActorAllowSubsegmentDamage_DO_f); }
}   // namespace f4m_142b92360

// @f4 0x142b92360
// `dynamic atexit destructor for 'ActorPreventSubsegmentDamage_DO''
namespace f4m_142b92370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorPreventSubsegmentDamage_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ActorPreventSubsegmentDamage_DO() { BGSDefaultObject_dtor(&ActorPreventSubsegmentDamage_DO_f); }
}   // namespace f4m_142b92370

// @f4 0x142b92370
// `dynamic atexit destructor for 'AttackInjuredAlt1''
namespace f4m_142b92380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredAlt1_f;
void BGSDefaultObject_dtor(void *object);

void destroy_AttackInjuredAlt1() { BGSDefaultObject_dtor(&AttackInjuredAlt1_f); }
}   // namespace f4m_142b92380

// @f4 0x142b92380
// `dynamic atexit destructor for 'AttackInjuredAlt2''
namespace f4m_142b92390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredAlt2_f;
void BGSDefaultObject_dtor(void *object);

void destroy_AttackInjuredAlt2() { BGSDefaultObject_dtor(&AttackInjuredAlt2_f); }
}   // namespace f4m_142b92390

// @f4 0x142b92390
// `dynamic atexit destructor for 'AttackInjuredLeft''
namespace f4m_142b923a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredLeft_f;
void BGSDefaultObject_dtor(void *object);

void destroy_AttackInjuredLeft() { BGSDefaultObject_dtor(&AttackInjuredLeft_f); }
}   // namespace f4m_142b923a0

// @f4 0x142b923a0
// `dynamic atexit destructor for 'AttackInjuredRight''
namespace f4m_142b923b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredRight_f;
void BGSDefaultObject_dtor(void *object);

void destroy_AttackInjuredRight() { BGSDefaultObject_dtor(&AttackInjuredRight_f); }
}   // namespace f4m_142b923b0

// @f4 0x142b923b0
// `dynamic atexit destructor for 'CombatGunButtImageSpaceModifier_DO''
namespace f4m_142b923c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatGunButtImageSpaceModifier_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CombatGunButtImageSpaceModifier_DO() { BGSDefaultObject_dtor(&CombatGunButtImageSpaceModifier_DO_f); }
}   // namespace f4m_142b923c0

// @f4 0x142b923c0
// `dynamic atexit destructor for 'DeathclawAOEAttackExplosion''
namespace f4m_142b923d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DeathclawAOEAttackExplosion_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DeathclawAOEAttackExplosion() { BGSDefaultObject_dtor(&DeathclawAOEAttackExplosion_f); }
}   // namespace f4m_142b923d0

// @f4 0x142b923d0
// `dynamic atexit destructor for 'FailSafeCameraPath_DO''
namespace f4m_142b923e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FailSafeCameraPath_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FailSafeCameraPath_DO() { BGSDefaultObject_dtor(&FailSafeCameraPath_DO_f); }
}   // namespace f4m_142b923e0

// @f4 0x142b923e0
// `dynamic atexit destructor for 'FatManExplosionsFormList_DO''
namespace f4m_142b923f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FatManExplosionsFormList_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FatManExplosionsFormList_DO() { BGSDefaultObject_dtor(&FatManExplosionsFormList_DO_f); }
}   // namespace f4m_142b923f0

// @f4 0x142b923f0
// `dynamic atexit destructor for 'IgnoreExplosionKnockdownAV_DO''
namespace f4m_142b92400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IgnoreExplosionKnockdownAV_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IgnoreExplosionKnockdownAV_DO() { BGSDefaultObject_dtor(&IgnoreExplosionKnockdownAV_DO_f); }
}   // namespace f4m_142b92400

// @f4 0x142b92400
// `dynamic atexit destructor for 'IgnoreWeapAccBonusInUI''
namespace f4m_142b92410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IgnoreWeapAccBonusInUI_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IgnoreWeapAccBonusInUI_2() { BGSDefaultObject_dtor(&IgnoreWeapAccBonusInUI_f); }
}   // namespace f4m_142b92410

// @f4 0x142b92410
// `dynamic atexit destructor for 'KeywordCanBeThrownDO_SC''
namespace f4m_142b92420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCanBeThrownDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordCanBeThrownDO_SC_2() { BGSDefaultObject_dtor(&KeywordCanBeThrownDO_SC_f); }
}   // namespace f4m_142b92420

// @f4 0x142b92420
// `dynamic atexit destructor for 'KeywordCanUnarmedBlock_DO''
namespace f4m_142b92430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCanUnarmedBlock_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordCanUnarmedBlock_DO() { BGSDefaultObject_dtor(&KeywordCanUnarmedBlock_DO_f); }
}   // namespace f4m_142b92430

// @f4 0x142b92430
// `dynamic atexit destructor for 'KeywordCannotUsePowerArmor_DO''
namespace f4m_142b92440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCannotUsePowerArmor_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordCannotUsePowerArmor_DO() { BGSDefaultObject_dtor(&KeywordCannotUsePowerArmor_DO_f); }
}   // namespace f4m_142b92440

// @f4 0x142b92440
// `dynamic atexit destructor for 'KeywordDisableTunneling_DO''
namespace f4m_142b92450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordDisableTunneling_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordDisableTunneling_DO() { BGSDefaultObject_dtor(&KeywordDisableTunneling_DO_f); }
}   // namespace f4m_142b92450

// @f4 0x142b92450
// `dynamic atexit destructor for 'KeywordTeammateDontUseAmmo_DO''
namespace f4m_142b92460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordTeammateDontUseAmmo_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordTeammateDontUseAmmo_DO() { BGSDefaultObject_dtor(&KeywordTeammateDontUseAmmo_DO_f); }
}   // namespace f4m_142b92460

// @f4 0x142b92460
// `dynamic atexit destructor for 'MobilityInjuredLeft''
namespace f4m_142b92470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MobilityInjuredLeft_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MobilityInjuredLeft() { BGSDefaultObject_dtor(&MobilityInjuredLeft_f); }
}   // namespace f4m_142b92470

// @f4 0x142b92470
// `dynamic atexit destructor for 'MobilityInjuredRight''
namespace f4m_142b92480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MobilityInjuredRight_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MobilityInjuredRight() { BGSDefaultObject_dtor(&MobilityInjuredRight_f); }
}   // namespace f4m_142b92480

// @f4 0x142b92480
// `dynamic atexit destructor for 'OneHandBlockEquipSlot''
namespace f4m_142b92490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OneHandBlockEquipSlot_f;
void BGSDefaultObject_dtor(void *object);

void destroy_OneHandBlockEquipSlot() { BGSDefaultObject_dtor(&OneHandBlockEquipSlot_f); }
}   // namespace f4m_142b92490

// @f4 0x142b92490
// `dynamic atexit destructor for 'PlayerCoverSoundWeaponAIn''
namespace f4m_142b924a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerCoverSoundWeaponAIn() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAIn_f); }
}   // namespace f4m_142b924a0

// @f4 0x142b924a0
// `dynamic atexit destructor for 'PlayerCoverSoundWeaponAKeyword''
namespace f4m_142b924b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerCoverSoundWeaponAKeyword() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAKeyword_f); }
}   // namespace f4m_142b924b0

// @f4 0x142b924b0
// `dynamic atexit destructor for 'PlayerCoverSoundWeaponAOut''
namespace f4m_142b924c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerCoverSoundWeaponAOut() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAOut_f); }
}   // namespace f4m_142b924c0

// @f4 0x142b924c0
// `dynamic atexit destructor for 'PlayerCoverSoundWeaponDefaultIn''
namespace f4m_142b924d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponDefaultIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerCoverSoundWeaponDefaultIn() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponDefaultIn_f); }
}   // namespace f4m_142b924d0

// @f4 0x142b924d0
// `dynamic atexit destructor for 'PlayerCoverSoundWeaponDefaultOut''
namespace f4m_142b924e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponDefaultOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerCoverSoundWeaponDefaultOut() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponDefaultOut_f); }
}   // namespace f4m_142b924e0

// @f4 0x142b924e0
// `dynamic atexit destructor for 'PlayerGrenadeMineArmedSound_DO''
namespace f4m_142b924f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerGrenadeMineArmedSound_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerGrenadeMineArmedSound_DO() { BGSDefaultObject_dtor(&PlayerGrenadeMineArmedSound_DO_f); }
}   // namespace f4m_142b924f0

// @f4 0x142b924f0
// `dynamic atexit destructor for 'StumbleStartAction''
namespace f4m_142b92500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StumbleStartAction_f;
void BGSDefaultObject_dtor(void *object);

void destroy_StumbleStartAction() { BGSDefaultObject_dtor(&StumbleStartAction_f); }
}   // namespace f4m_142b92500

// @f4 0x142b92500
// `dynamic atexit destructor for 'SubsegmentDefaultExplosion''
namespace f4m_142b92510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubsegmentDefaultExplosion_f;
void BGSDefaultObject_dtor(void *object);

void destroy_SubsegmentDefaultExplosion() { BGSDefaultObject_dtor(&SubsegmentDefaultExplosion_f); }
}   // namespace f4m_142b92510

// @f4 0x142b92510
// `dynamic atexit destructor for 'VATSStrangerChance''
namespace f4m_142b92520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSStrangerChance_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSStrangerChance() { BGSDefaultObject_dtor(&VATSStrangerChance_f); }
}   // namespace f4m_142b92520

// @f4 0x142b92520
// `dynamic atexit destructor for 'bAutoAimBasedOnDistance''
namespace f4m_142b92530 {
// src: PC_PDB_2019 0x142a15160: bAutoAimBasedOnDistance. One definition, two functions: its dynamic initializer 0x142a15160 and its atexit
// destructor 0x142b92530.
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
}   // namespace f4m_142b92530

// @f4 0x142b92560
// `dynamic atexit destructor for 'fAICombatFleeScoreThreshold''
namespace f4m_142b92570 {
// src: PC_PDB_2019 0x142a151c0: fAICombatFleeScoreThreshold. One definition, two functions: its dynamic initializer 0x142a151c0 and its atexit
// destructor 0x142b92570.
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 10.0f);
}   // namespace f4m_142b92570

// @f4 0x142b925a0
// `dynamic atexit destructor for 'fAICombatNoAreaEffectAllyDistance''
namespace f4m_142b925b0 {
// src: PC_PDB_2019 0x142a15230: fAICombatNoAreaEffectAllyDistance. One definition, two functions: its dynamic initializer 0x142a15230 and its atexit
// destructor 0x142b925b0.
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
}   // namespace f4m_142b925b0

// @f4 0x142b925e0
// `dynamic atexit destructor for 'fAICombatNoTargetLOSPriorityMult''
namespace f4m_142b925f0 {
// src: PC_PDB_2019 0x142a152a0: fAICombatNoTargetLOSPriorityMult. One definition, two functions: its dynamic initializer 0x142a152a0 and its atexit
// destructor 0x142b925f0.
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);
}   // namespace f4m_142b925f0

// @f4 0x142b92620
// `dynamic atexit destructor for 'fAICombatSlopeDifference''
namespace f4m_142b92630 {
// src: PC_PDB_2019 0x142a15310: fAICombatSlopeDifference. One definition, two functions: its dynamic initializer 0x142a15310 and its atexit
// destructor 0x142b92630.
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);
}   // namespace f4m_142b92630

// @f4 0x142b92660
// `dynamic atexit destructor for 'fAICombatTargetUnreachablePriorityMult''
namespace f4m_142b92670 {
// src: PC_PDB_2019 0x142a15380: fAICombatTargetUnreachablePriorityMult. One definition, two functions: its dynamic initializer 0x142a15380 and its atexit
// destructor 0x142b92670.
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
}   // namespace f4m_142b92670

// @f4 0x142b926a0
// `dynamic atexit destructor for 'fAICombatUnreachableTargetPriorityMult''
namespace f4m_142b926b0 {
// src: PC_PDB_2019 0x142a153f0: fAICombatUnreachableTargetPriorityMult. One definition, two functions: its dynamic initializer 0x142a153f0 and its atexit
// destructor 0x142b926b0.
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
}   // namespace f4m_142b926b0

// @f4 0x142b926e0
// `dynamic atexit destructor for 'fAIDodgeDecisionBase''
namespace f4m_142b926f0 {
// src: PC_PDB_2019 0x142a15460: fAIDodgeDecisionBase. One definition, two functions: its dynamic initializer 0x142a15460 and its atexit
// destructor 0x142b926f0.
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
}   // namespace f4m_142b926f0

// @f4 0x142b92720
// `dynamic atexit destructor for 'fAIDodgeFavorLeftRightMult''
namespace f4m_142b92730 {
// src: PC_PDB_2019 0x142a154d0: fAIDodgeFavorLeftRightMult. One definition, two functions: its dynamic initializer 0x142a154d0 and its atexit
// destructor 0x142b92730.
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
}   // namespace f4m_142b92730

// @f4 0x142b92760
// `dynamic atexit destructor for 'fAIDodgeVerticalRangedAttackMult''
namespace f4m_142b92770 {
// src: PC_PDB_2019 0x142a15540: fAIDodgeVerticalRangedAttackMult. One definition, two functions: its dynamic initializer 0x142a15540 and its atexit
// destructor 0x142b92770.
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);
}   // namespace f4m_142b92770

// @f4 0x142b927a0
// `dynamic atexit destructor for 'fAIDodgeWalkChance''
namespace f4m_142b927b0 {
// src: PC_PDB_2019 0x142a155b0: fAIDodgeWalkChance. One definition, two functions: its dynamic initializer 0x142a155b0 and its atexit
// destructor 0x142b927b0.
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);
}   // namespace f4m_142b927b0

// @f4 0x142b927e0
// `dynamic atexit destructor for 'fAIExplosiveWeaponDamageMult''
namespace f4m_142b927f0 {
// src: PC_PDB_2019 0x142a15620: fAIExplosiveWeaponDamageMult. One definition, two functions: its dynamic initializer 0x142a15620 and its atexit
// destructor 0x142b927f0.
SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult("fAIExplosiveWeaponDamageMult", 1.0f);
}   // namespace f4m_142b927f0

// @f4 0x142b92820
// `dynamic atexit destructor for 'fAIExplosiveWeaponRangeMult''
namespace f4m_142b92830 {
// src: PC_PDB_2019 0x142a15690: fAIExplosiveWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a15690 and its atexit
// destructor 0x142b92830.
SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult("fAIExplosiveWeaponRangeMult", 1.0f);
}   // namespace f4m_142b92830

// @f4 0x142b92860
// `dynamic atexit destructor for 'fAIFaceTargetAnimationAngle''
namespace f4m_142b92870 {
// src: PC_PDB_2019 0x142a15700: fAIFaceTargetAnimationAngle. One definition, two functions: its dynamic initializer 0x142a15700 and its atexit
// destructor 0x142b92870.
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
}   // namespace f4m_142b92870

// @f4 0x142b928a0
// `dynamic atexit destructor for 'fAIFleeConfBase''
namespace f4m_142b928b0 {
// src: PC_PDB_2019 0x142a15770: fAIFleeConfBase. One definition, two functions: its dynamic initializer 0x142a15770 and its atexit
// destructor 0x142b928b0.
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
}   // namespace f4m_142b928b0

// @f4 0x142b928e0
// `dynamic atexit destructor for 'fAIFleeConfMult''
namespace f4m_142b928f0 {
// src: PC_PDB_2019 0x142a157e0: fAIFleeConfMult. One definition, two functions: its dynamic initializer 0x142a157e0 and its atexit
// destructor 0x142b928f0.
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
}   // namespace f4m_142b928f0

// @f4 0x142b92920
// `dynamic atexit destructor for 'fAIFleeHealthMult''
namespace f4m_142b92930 {
// src: PC_PDB_2019 0x142a15850: fAIFleeHealthMult. One definition, two functions: its dynamic initializer 0x142a15850 and its atexit
// destructor 0x142b92930.
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
}   // namespace f4m_142b92930

// @f4 0x142b92960
// `dynamic atexit destructor for 'fAIFleeSuccessTimeout''
namespace f4m_142b92970 {
// src: PC_PDB_2019 0x142a158c0: fAIFleeSuccessTimeout. One definition, two functions: its dynamic initializer 0x142a158c0 and its atexit
// destructor 0x142b92970.
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
}   // namespace f4m_142b92970

// @f4 0x142b929a0
// `dynamic atexit destructor for 'fAIMagicSpellMult''
namespace f4m_142b929b0 {
// src: PC_PDB_2019 0x142a15930: fAIMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15930 and its atexit
// destructor 0x142b929b0.
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
}   // namespace f4m_142b929b0

// @f4 0x142b929e0
// `dynamic atexit destructor for 'fAIMagicTimer''
namespace f4m_142b929f0 {
// src: PC_PDB_2019 0x142a159a0: fAIMagicTimer. One definition, two functions: its dynamic initializer 0x142a159a0 and its atexit
// destructor 0x142b929f0.
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
}   // namespace f4m_142b929f0

// @f4 0x142b92a20
// `dynamic atexit destructor for 'fAIMeleeArmorMult''
namespace f4m_142b92a30 {
// src: PC_PDB_2019 0x142a15a10: fAIMeleeArmorMult. One definition, two functions: its dynamic initializer 0x142a15a10 and its atexit
// destructor 0x142b92a30.
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);
}   // namespace f4m_142b92a30

// @f4 0x142b92a60
// `dynamic atexit destructor for 'fAIMeleeHandMult''
namespace f4m_142b92a70 {
// src: PC_PDB_2019 0x142a15a80: fAIMeleeHandMult. One definition, two functions: its dynamic initializer 0x142a15a80 and its atexit
// destructor 0x142b92a70.
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);
}   // namespace f4m_142b92a70

// @f4 0x142b92aa0
// `dynamic atexit destructor for 'fAIMeleeWeaponMult''
namespace f4m_142b92ab0 {
// src: PC_PDB_2019 0x142a15af0: fAIMeleeWeaponMult. One definition, two functions: its dynamic initializer 0x142a15af0 and its atexit
// destructor 0x142b92ab0.
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
}   // namespace f4m_142b92ab0

// @f4 0x142b92ae0
// `dynamic atexit destructor for 'fAIPowerAttackCreatureChance''
namespace f4m_142b92af0 {
// src: PC_PDB_2019 0x142a15b60: fAIPowerAttackCreatureChance. One definition, two functions: its dynamic initializer 0x142a15b60 and its atexit
// destructor 0x142b92af0.
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
}   // namespace f4m_142b92af0

// @f4 0x142b92b20
// `dynamic atexit destructor for 'fAIPowerAttackKnockdownBonus''
namespace f4m_142b92b30 {
// src: PC_PDB_2019 0x142a15bd0: fAIPowerAttackKnockdownBonus. One definition, two functions: its dynamic initializer 0x142a15bd0 and its atexit
// destructor 0x142b92b30.
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
}   // namespace f4m_142b92b30

// @f4 0x142b92b60
// `dynamic atexit destructor for 'fAIPowerAttackNPCChance''
namespace f4m_142b92b70 {
// src: PC_PDB_2019 0x142a15c40: fAIPowerAttackNPCChance. One definition, two functions: its dynamic initializer 0x142a15c40 and its atexit
// destructor 0x142b92b70.
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
}   // namespace f4m_142b92b70

// @f4 0x142b92ba0
// `dynamic atexit destructor for 'fAIPowerAttackRecoilBonus''
namespace f4m_142b92bb0 {
// src: PC_PDB_2019 0x142a15cb0: fAIPowerAttackRecoilBonus. One definition, two functions: its dynamic initializer 0x142a15cb0 and its atexit
// destructor 0x142b92bb0.
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
}   // namespace f4m_142b92bb0

// @f4 0x142b92be0
// `dynamic atexit destructor for 'fAIRangMagicSpellMult''
namespace f4m_142b92bf0 {
// src: PC_PDB_2019 0x142a15d20: fAIRangMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15d20 and its atexit
// destructor 0x142b92bf0.
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);
}   // namespace f4m_142b92bf0

// @f4 0x142b92c20
// `dynamic atexit destructor for 'fAIRangedWeaponMult''
namespace f4m_142b92c30 {
// src: PC_PDB_2019 0x142a15d90: fAIRangedWeaponMult. One definition, two functions: its dynamic initializer 0x142a15d90 and its atexit
// destructor 0x142b92c30.
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
}   // namespace f4m_142b92c30

// @f4 0x142b92c60
// `dynamic atexit destructor for 'fAIUpdateMovementRestrictionsDistance''
namespace f4m_142b92c70 {
// src: PC_PDB_2019 0x142a15e00: fAIUpdateMovementRestrictionsDistance. One definition, two functions: its dynamic initializer 0x142a15e00 and its atexit
// destructor 0x142b92c70.
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);
}   // namespace f4m_142b92c70

// @f4 0x142b92ca0
// `dynamic atexit destructor for 'fActionPointsAttackWeaponBase''
namespace f4m_142b92cb0 {
// src: PC_PDB_2019 0x142a15e70: fActionPointsAttackWeaponBase. One definition, two functions: its dynamic initializer 0x142a15e70 and its atexit
// destructor 0x142b92cb0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
}   // namespace f4m_142b92cb0

// @f4 0x142b92ce0
// `dynamic atexit destructor for 'fActionPointsAttackWeaponMult''
namespace f4m_142b92cf0 {
// src: PC_PDB_2019 0x142a15ee0: fActionPointsAttackWeaponMult. One definition, two functions: its dynamic initializer 0x142a15ee0 and its atexit
// destructor 0x142b92cf0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
}   // namespace f4m_142b92cf0

// @f4 0x142b92d20
// `dynamic atexit destructor for 'fActionPointsBashBase''
namespace f4m_142b92d30 {
// src: PC_PDB_2019 0x142a15f50: fActionPointsBashBase. One definition, two functions: its dynamic initializer 0x142a15f50 and its atexit
// destructor 0x142b92d30.
SettingT<GameSettingCollection> fActionPointsBashBase("fActionPointsBashBase", 5.0f);
}   // namespace f4m_142b92d30

// @f4 0x142b92d60
// `dynamic atexit destructor for 'fActionPointsBlockBase''
namespace f4m_142b92d70 {
// src: PC_PDB_2019 0x142a15fc0: fActionPointsBlockBase. One definition, two functions: its dynamic initializer 0x142a15fc0 and its atexit
// destructor 0x142b92d70.
SettingT<GameSettingCollection> fActionPointsBlockBase("fActionPointsBlockBase", 10.0f);
}   // namespace f4m_142b92d70

// @f4 0x142b92da0
// `dynamic atexit destructor for 'fActionPointsBlockDmgMult''
namespace f4m_142b92db0 {
// src: PC_PDB_2019 0x142a16030: fActionPointsBlockDmgMult. One definition, two functions: its dynamic initializer 0x142a16030 and its atexit
// destructor 0x142b92db0.
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);
}   // namespace f4m_142b92db0

// @f4 0x142b92de0
// `dynamic atexit destructor for 'fActionPointsBlockStaggerMult''
namespace f4m_142b92df0 {
// src: PC_PDB_2019 0x142a160a0: fActionPointsBlockStaggerMult. One definition, two functions: its dynamic initializer 0x142a160a0 and its atexit
// destructor 0x142b92df0.
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);
}   // namespace f4m_142b92df0

// @f4 0x142b92e20
// `dynamic atexit destructor for 'fActionPointsPowerBashBase''
namespace f4m_142b92e30 {
// src: PC_PDB_2019 0x142a16110: fActionPointsPowerBashBase. One definition, two functions: its dynamic initializer 0x142a16110 and its atexit
// destructor 0x142b92e30.
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);
}   // namespace f4m_142b92e30

// @f4 0x142b92e60
// `dynamic atexit destructor for 'fAimCrippleWobbleHipMult''
namespace f4m_142b92e70 {
// src: PC_PDB_2019 0x142a16180: fAimCrippleWobbleHipMult. One definition, two functions: its dynamic initializer 0x142a16180 and its atexit
// destructor 0x142b92e70.
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);
}   // namespace f4m_142b92e70

// @f4 0x142b92ea0
// `dynamic atexit destructor for 'fAimCrippleWobbleIronSightMult''
namespace f4m_142b92eb0 {
// src: PC_PDB_2019 0x142a161f0: fAimCrippleWobbleIronSightMult. One definition, two functions: its dynamic initializer 0x142a161f0 and its atexit
// destructor 0x142b92eb0.
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
}   // namespace f4m_142b92eb0

// @f4 0x142b92ee0
// `dynamic atexit destructor for 'fAimCrippleWobbleMultipleLimbs''
namespace f4m_142b92ef0 {
// src: PC_PDB_2019 0x142a16260: fAimCrippleWobbleMultipleLimbs. One definition, two functions: its dynamic initializer 0x142a16260 and its atexit
// destructor 0x142b92ef0.
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
}   // namespace f4m_142b92ef0

// @f4 0x142b92f20
// `dynamic atexit destructor for 'fAimCrippleWobbleScopeMult''
namespace f4m_142b92f30 {
// src: PC_PDB_2019 0x142a162d0: fAimCrippleWobbleScopeMult. One definition, two functions: its dynamic initializer 0x142a162d0 and its atexit
// destructor 0x142b92f30.
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);
}   // namespace f4m_142b92f30

// @f4 0x142b92f60
// `dynamic atexit destructor for 'fAimCrippleWobbleSingleLimb''
namespace f4m_142b92f70 {
// src: PC_PDB_2019 0x142a16340: fAimCrippleWobbleSingleLimb. One definition, two functions: its dynamic initializer 0x142a16340 and its atexit
// destructor 0x142b92f70.
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
}   // namespace f4m_142b92f70

// @f4 0x142b92fa0
// `dynamic atexit destructor for 'fAimModelConeIronSightsSingleCrippledLimbMult''
namespace f4m_142b92fb0 {
// src: PC_PDB_2019 0x142a163b0: fAimModelConeIronSightsSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a163b0 and its atexit
// destructor 0x142b92fb0.
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b92fb0

// @f4 0x142b92fe0
// `dynamic atexit destructor for 'fAimModelConeIronsightsMultipleCrippledLimbMult''
namespace f4m_142b92ff0 {
// src: PC_PDB_2019 0x142a16420: fAimModelConeIronsightsMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16420 and its atexit
// destructor 0x142b92ff0.
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b92ff0

// @f4 0x142b93020
// `dynamic atexit destructor for 'fAimModelConePerceptionCrippledLimbMult''
namespace f4m_142b93030 {
// src: PC_PDB_2019 0x142a16490: fAimModelConePerceptionCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16490 and its atexit
// destructor 0x142b93030.
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);
}   // namespace f4m_142b93030

// @f4 0x142b93060
// `dynamic atexit destructor for 'fAimModelMaxConeMultipleCrippledLimbMult''
namespace f4m_142b93070 {
// src: PC_PDB_2019 0x142a16500: fAimModelMaxConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16500 and its atexit
// destructor 0x142b93070.
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b93070

// @f4 0x142b930a0
// `dynamic atexit destructor for 'fAimModelMaxConeSingleCrippledLimbMult''
namespace f4m_142b930b0 {
// src: PC_PDB_2019 0x142a16570: fAimModelMaxConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16570 and its atexit
// destructor 0x142b930b0.
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b930b0

// @f4 0x142b930e0
// `dynamic atexit destructor for 'fAimModelMinConeMultipleCrippledLimbMult''
namespace f4m_142b930f0 {
// src: PC_PDB_2019 0x142a165e0: fAimModelMinConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a165e0 and its atexit
// destructor 0x142b930f0.
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b930f0

// @f4 0x142b93120
// `dynamic atexit destructor for 'fAimModelMinConeSingleCrippledLimbMult''
namespace f4m_142b93130 {
// src: PC_PDB_2019 0x142a16650: fAimModelMinConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16650 and its atexit
// destructor 0x142b93130.
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b93130

// @f4 0x142b93160
// `dynamic atexit destructor for 'fAimModelPlayerMovementIronSightsConeMult''
namespace f4m_142b93170 {
// src: PC_PDB_2019 0x142a166c0: fAimModelPlayerMovementIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a166c0 and its atexit
// destructor 0x142b93170.
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
}   // namespace f4m_142b93170

// @f4 0x142b931a0
// `dynamic atexit destructor for 'fAimModelRecoilArcDegMultipleCrippledLimbMult''
namespace f4m_142b931b0 {
// src: PC_PDB_2019 0x142a16730: fAimModelRecoilArcDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16730 and its atexit
// destructor 0x142b931b0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b931b0

// @f4 0x142b931e0
// `dynamic atexit destructor for 'fAimModelRecoilArcDegSingleCrippledLimbMult''
namespace f4m_142b931f0 {
// src: PC_PDB_2019 0x142a167a0: fAimModelRecoilArcDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a167a0 and its atexit
// destructor 0x142b931f0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b931f0

// @f4 0x142b93220
// `dynamic atexit destructor for 'fAimModelRecoilMaxDegMultipleCrippledLimbMult''
namespace f4m_142b93230 {
// src: PC_PDB_2019 0x142a16810: fAimModelRecoilMaxDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16810 and its atexit
// destructor 0x142b93230.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b93230

// @f4 0x142b93260
// `dynamic atexit destructor for 'fAimModelRecoilMaxDegSingleCrippledLimbMult''
namespace f4m_142b93270 {
// src: PC_PDB_2019 0x142a16880: fAimModelRecoilMaxDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16880 and its atexit
// destructor 0x142b93270.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b93270

// @f4 0x142b932a0
// `dynamic atexit destructor for 'fAimModelRecoilMinDegMultipleCrippledLimbMult''
namespace f4m_142b932b0 {
// src: PC_PDB_2019 0x142a168f0: fAimModelRecoilMinDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a168f0 and its atexit
// destructor 0x142b932b0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b932b0

// @f4 0x142b932e0
// `dynamic atexit destructor for 'fAimModelRecoilMinDegSingleCrippledLimbMult''
namespace f4m_142b932f0 {
// src: PC_PDB_2019 0x142a16960: fAimModelRecoilMinDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16960 and its atexit
// destructor 0x142b932f0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b932f0

// @f4 0x142b93320
// `dynamic atexit destructor for 'fAimStabilityCrippledArmPenalty''
namespace f4m_142b93330 {
// src: PC_PDB_2019 0x142a169d0: fAimStabilityCrippledArmPenalty. One definition, two functions: its dynamic initializer 0x142a169d0 and its atexit
// destructor 0x142b93330.
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
}   // namespace f4m_142b93330

// @f4 0x142b93360
// `dynamic atexit destructor for 'fAimStabilityCrouchedScopeMult''
namespace f4m_142b93370 {
// src: PC_PDB_2019 0x142a16a40: fAimStabilityCrouchedScopeMult. One definition, two functions: its dynamic initializer 0x142a16a40 and its atexit
// destructor 0x142b93370.
SettingT<GameSettingCollection> fAimStabilityCrouchedScopeMult("fAimStabilityCrouchedScopeMult", 1.0f);
}   // namespace f4m_142b93370

// @f4 0x142b933a0
// `dynamic atexit destructor for 'fAimStabilityHoldBreathSpeed''
namespace f4m_142b933b0 {
// src: PC_PDB_2019 0x142a16ab0: fAimStabilityHoldBreathSpeed. One definition, two functions: its dynamic initializer 0x142a16ab0 and its atexit
// destructor 0x142b933b0.
SettingT<GameSettingCollection> fAimStabilityHoldBreathSpeed("fAimStabilityHoldBreathSpeed", 1.33f);
}   // namespace f4m_142b933b0

// @f4 0x142b933e0
// `dynamic atexit destructor for 'fArmorBaseFactor''
namespace f4m_142b933f0 {
// src: PC_PDB_2019 0x142a16b20: fArmorBaseFactor. One definition, two functions: its dynamic initializer 0x142a16b20 and its atexit
// destructor 0x142b933f0.
SettingT<GameSettingCollection> fArmorBaseFactor("fArmorBaseFactor", 0.02f);
}   // namespace f4m_142b933f0

// @f4 0x142b93420
// `dynamic atexit destructor for 'fArmorRatingBase''
namespace f4m_142b93430 {
// src: PC_PDB_2019 0x142a16b90: fArmorRatingBase. One definition, two functions: its dynamic initializer 0x142a16b90 and its atexit
// destructor 0x142b93430.
SettingT<GameSettingCollection> fArmorRatingBase("fArmorRatingBase", 1.0f);
}   // namespace f4m_142b93430

// @f4 0x142b93460
// `dynamic atexit destructor for 'fArmorRatingMax''
namespace f4m_142b93470 {
// src: PC_PDB_2019 0x142a16c00: fArmorRatingMax. One definition, two functions: its dynamic initializer 0x142a16c00 and its atexit
// destructor 0x142b93470.
SettingT<GameSettingCollection> fArmorRatingMax("fArmorRatingMax", 2.5f);
}   // namespace f4m_142b93470

// @f4 0x142b934a0
// `dynamic atexit destructor for 'fArmorRatingPCBase''
namespace f4m_142b934b0 {
// src: PC_PDB_2019 0x142a16c70: fArmorRatingPCBase. One definition, two functions: its dynamic initializer 0x142a16c70 and its atexit
// destructor 0x142b934b0.
SettingT<GameSettingCollection> fArmorRatingPCBase("fArmorRatingPCBase", 1.0f);
}   // namespace f4m_142b934b0

// @f4 0x142b934e0
// `dynamic atexit destructor for 'fArmorRatingPCMax''
namespace f4m_142b934f0 {
// src: PC_PDB_2019 0x142a16ce0: fArmorRatingPCMax. One definition, two functions: its dynamic initializer 0x142a16ce0 and its atexit
// destructor 0x142b934f0.
SettingT<GameSettingCollection> fArmorRatingPCMax("fArmorRatingPCMax", 2.5f);
}   // namespace f4m_142b934f0

// @f4 0x142b93520
// `dynamic atexit destructor for 'fArrowBounceBlockPercentage''
namespace f4m_142b93530 {
// src: PC_PDB_2019 0x142a16d50: fArrowBounceBlockPercentage. One definition, two functions: its dynamic initializer 0x142a16d50 and its atexit
// destructor 0x142b93530.
SettingT<GameSettingCollection> fArrowBounceBlockPercentage("fArrowBounceBlockPercentage", 0.95f);
}   // namespace f4m_142b93530

// @f4 0x142b93560
// `dynamic atexit destructor for 'fArrowBounceLinearSpeed''
namespace f4m_142b93570 {
// src: PC_PDB_2019 0x142a16dc0: fArrowBounceLinearSpeed. One definition, two functions: its dynamic initializer 0x142a16dc0 and its atexit
// destructor 0x142b93570.
SettingT<GameSettingCollection> fArrowBounceLinearSpeed("fArrowBounceLinearSpeed", 0.1f);
}   // namespace f4m_142b93570

// @f4 0x142b935a0
// `dynamic atexit destructor for 'fArrowBounceRotateSpeed''
namespace f4m_142b935b0 {
// src: PC_PDB_2019 0x142a16e30: fArrowBounceRotateSpeed. One definition, two functions: its dynamic initializer 0x142a16e30 and its atexit
// destructor 0x142b935b0.
SettingT<GameSettingCollection> fArrowBounceRotateSpeed("fArrowBounceRotateSpeed", 7.5f);
}   // namespace f4m_142b935b0

// @f4 0x142b935e0
// `dynamic atexit destructor for 'fArrowBowFastMult''
namespace f4m_142b935f0 {
// src: PC_PDB_2019 0x142a16ea0: fArrowBowFastMult. One definition, two functions: its dynamic initializer 0x142a16ea0 and its atexit
// destructor 0x142b935f0.
SettingT<GameSettingCollection> fArrowBowFastMult("fArrowBowFastMult", 1.0f);
}   // namespace f4m_142b935f0

// @f4 0x142b93620
// `dynamic atexit destructor for 'fArrowBowMinTime''
namespace f4m_142b93630 {
// src: PC_PDB_2019 0x142a16f10: fArrowBowMinTime. One definition, two functions: its dynamic initializer 0x142a16f10 and its atexit
// destructor 0x142b93630.
SettingT<GameSettingCollection> fArrowBowMinTime("fArrowBowMinTime", 0.8f);
}   // namespace f4m_142b93630

// @f4 0x142b93660
// `dynamic atexit destructor for 'fArrowBowSlowMult''
namespace f4m_142b93670 {
// src: PC_PDB_2019 0x142a16f80: fArrowBowSlowMult. One definition, two functions: its dynamic initializer 0x142a16f80 and its atexit
// destructor 0x142b93670.
SettingT<GameSettingCollection> fArrowBowSlowMult("fArrowBowSlowMult", 0.5f);
}   // namespace f4m_142b93670

// @f4 0x142b936a0
// `dynamic atexit destructor for 'fArrowFakeMass''
namespace f4m_142b936b0 {
// src: PC_PDB_2019 0x142a16ff0: fArrowFakeMass. One definition, two functions: its dynamic initializer 0x142a16ff0 and its atexit
// destructor 0x142b936b0.
SettingT<GameSettingCollection> fArrowFakeMass("fArrowFakeMass", 0.25f);
}   // namespace f4m_142b936b0

// @f4 0x142b936e0
// `dynamic atexit destructor for 'fArrowGravityBase''
namespace f4m_142b936f0 {
// src: PC_PDB_2019 0x142a17060: fArrowGravityBase. One definition, two functions: its dynamic initializer 0x142a17060 and its atexit
// destructor 0x142b936f0.
SettingT<GameSettingCollection> fArrowGravityBase("fArrowGravityBase", 0.3f);
}   // namespace f4m_142b936f0

// @f4 0x142b93720
// `dynamic atexit destructor for 'fArrowGravityMin''
namespace f4m_142b93730 {
// src: PC_PDB_2019 0x142a170d0: fArrowGravityMin. One definition, two functions: its dynamic initializer 0x142a170d0 and its atexit
// destructor 0x142b93730.
SettingT<GameSettingCollection> fArrowGravityMin("fArrowGravityMin", 0.05f);
}   // namespace f4m_142b93730

// @f4 0x142b93760
// `dynamic atexit destructor for 'fArrowGravityMult''
namespace f4m_142b93770 {
// src: PC_PDB_2019 0x142a17140: fArrowGravityMult. One definition, two functions: its dynamic initializer 0x142a17140 and its atexit
// destructor 0x142b93770.
SettingT<GameSettingCollection> fArrowGravityMult("fArrowGravityMult", 0.002f);
}   // namespace f4m_142b93770

// @f4 0x142b937a0
// `dynamic atexit destructor for 'fArrowMaxDistance''
namespace f4m_142b937b0 {
// src: PC_PDB_2019 0x142a171b0: fArrowMaxDistance. One definition, two functions: its dynamic initializer 0x142a171b0 and its atexit
// destructor 0x142b937b0.
SettingT<GameSettingCollection> fArrowMaxDistance("fArrowMaxDistance", 2000.0f);
}   // namespace f4m_142b937b0

// @f4 0x142b937e0
// `dynamic atexit destructor for 'fArrowMinBowVelocity''
namespace f4m_142b937f0 {
// src: PC_PDB_2019 0x142a17220: fArrowMinBowVelocity. One definition, two functions: its dynamic initializer 0x142a17220 and its atexit
// destructor 0x142b937f0.
SettingT<GameSettingCollection> fArrowMinBowVelocity("fArrowMinBowVelocity", 0.7f);
}   // namespace f4m_142b937f0

// @f4 0x142b93820
// `dynamic atexit destructor for 'fArrowMinDistanceForTrails''
namespace f4m_142b93830 {
// src: PC_PDB_2019 0x142a17290: fArrowMinDistanceForTrails. One definition, two functions: its dynamic initializer 0x142a17290 and its atexit
// destructor 0x142b93830.
SettingT<GameSettingCollection> fArrowMinDistanceForTrails("fArrowMinDistanceForTrails", 300.0f);
}   // namespace f4m_142b93830

// @f4 0x142b93860
// `dynamic atexit destructor for 'fArrowMinPower''
namespace f4m_142b93870 {
// src: PC_PDB_2019 0x142a17300: fArrowMinPower. One definition, two functions: its dynamic initializer 0x142a17300 and its atexit
// destructor 0x142b93870.
SettingT<GameSettingCollection> fArrowMinPower("fArrowMinPower", 0.35f);
}   // namespace f4m_142b93870

// @f4 0x142b938a0
// `dynamic atexit destructor for 'fArrowMinSpeedForTrails''
namespace f4m_142b938b0 {
// src: PC_PDB_2019 0x142a17370: fArrowMinSpeedForTrails. One definition, two functions: its dynamic initializer 0x142a17370 and its atexit
// destructor 0x142b938b0.
SettingT<GameSettingCollection> fArrowMinSpeedForTrails("fArrowMinSpeedForTrails", 1500.0f);
}   // namespace f4m_142b938b0

// @f4 0x142b938e0
// `dynamic atexit destructor for 'fArrowMinVelocity''
namespace f4m_142b938f0 {
// src: PC_PDB_2019 0x142a173e0: fArrowMinVelocity. One definition, two functions: its dynamic initializer 0x142a173e0 and its atexit
// destructor 0x142b938f0.
SettingT<GameSettingCollection> fArrowMinVelocity("fArrowMinVelocity", 0.2f);
}   // namespace f4m_142b938f0

// @f4 0x142b93920
// `dynamic atexit destructor for 'fArrowOptimalDistance''
namespace f4m_142b93930 {
// src: PC_PDB_2019 0x142a17450: fArrowOptimalDistance. One definition, two functions: its dynamic initializer 0x142a17450 and its atexit
// destructor 0x142b93930.
SettingT<GameSettingCollection> fArrowOptimalDistance("fArrowOptimalDistance", 1000.0f);
}   // namespace f4m_142b93930

// @f4 0x142b93960
// `dynamic atexit destructor for 'fArrowSpeedMult''
namespace f4m_142b93970 {
// src: PC_PDB_2019 0x142a174c0: fArrowSpeedMult. One definition, two functions: its dynamic initializer 0x142a174c0 and its atexit
// destructor 0x142b93970.
SettingT<GameSettingCollection> fArrowSpeedMult("fArrowSpeedMult", 1500.0f);
}   // namespace f4m_142b93970

// @f4 0x142b939a0
// `dynamic atexit destructor for 'fArrowWeakGravity''
namespace f4m_142b939b0 {
// src: PC_PDB_2019 0x142a17530: fArrowWeakGravity. One definition, two functions: its dynamic initializer 0x142a17530 and its atexit
// destructor 0x142b939b0.
SettingT<GameSettingCollection> fArrowWeakGravity("fArrowWeakGravity", 1.75f);
}   // namespace f4m_142b939b0

// @f4 0x142b939e0
// `dynamic atexit destructor for 'fAutoAimMaxDegrees3rdPerson''
namespace f4m_142b939f0 {
// src: PC_PDB_2019 0x142a175a0: fAutoAimMaxDegrees3rdPerson. One definition, two functions: its dynamic initializer 0x142a175a0 and its atexit
// destructor 0x142b939f0.
SettingT<GameSettingCollection> fAutoAimMaxDegrees3rdPerson("fAutoAimMaxDegrees3rdPerson", 1.5f);
}   // namespace f4m_142b939f0

// @f4 0x142b93a20
// `dynamic atexit destructor for 'fAutoAimMaxDegrees''
namespace f4m_142b93a30 {
// src: PC_PDB_2019 0x142a17610: fAutoAimMaxDegrees. One definition, two functions: its dynamic initializer 0x142a17610 and its atexit
// destructor 0x142b93a30.
SettingT<GameSettingCollection> fAutoAimMaxDegrees("fAutoAimMaxDegrees", 1.2f);
}   // namespace f4m_142b93a30

// @f4 0x142b93a60
// `dynamic atexit destructor for 'fAutoAimMaxDegreesMelee''
namespace f4m_142b93a70 {
// src: PC_PDB_2019 0x142a17680: fAutoAimMaxDegreesMelee. One definition, two functions: its dynamic initializer 0x142a17680 and its atexit
// destructor 0x142b93a70.
SettingT<GameSettingCollection> fAutoAimMaxDegreesMelee("fAutoAimMaxDegreesMelee", 90.0f);
}   // namespace f4m_142b93a70

// @f4 0x142b93aa0
// `dynamic atexit destructor for 'fAutoAimMaxDegreesVATS''
namespace f4m_142b93ab0 {
// src: PC_PDB_2019 0x142a176f0: fAutoAimMaxDegreesVATS. One definition, two functions: its dynamic initializer 0x142a176f0 and its atexit
// destructor 0x142b93ab0.
SettingT<GameSettingCollection> fAutoAimMaxDegreesVATS("fAutoAimMaxDegreesVATS", 15.0f);
}   // namespace f4m_142b93ab0

// @f4 0x142b93ae0
// `dynamic atexit destructor for 'fAutoAimMaxDistance''
namespace f4m_142b93af0 {
// src: PC_PDB_2019 0x142a17760: fAutoAimMaxDistance. One definition, two functions: its dynamic initializer 0x142a17760 and its atexit
// destructor 0x142b93af0.
SettingT<GameSettingCollection> fAutoAimMaxDistance("fAutoAimMaxDistance", 2500.0f);
}   // namespace f4m_142b93af0

// @f4 0x142b93b20
// `dynamic atexit destructor for 'fAutoAimScreenPercentage''
namespace f4m_142b93b30 {
// src: PC_PDB_2019 0x142a177d0: fAutoAimScreenPercentage. One definition, two functions: its dynamic initializer 0x142a177d0 and its atexit
// destructor 0x142b93b30.
SettingT<GameSettingCollection> fAutoAimScreenPercentage("fAutoAimScreenPercentage", 7.0f);
}   // namespace f4m_142b93b30

// @f4 0x142b93b60
// `dynamic atexit destructor for 'fAutoAimScreenPercentageOverride''
namespace f4m_142b93b70 {
// src: PC_PDB_2019 0x142a17840: fAutoAimScreenPercentageOverride. One definition, two functions: its dynamic initializer 0x142a17840 and its atexit
// destructor 0x142b93b70.
SettingT<GameSettingCollection> fAutoAimScreenPercentageOverride("fAutoAimScreenPercentageOverride", 50.0f);
}   // namespace f4m_142b93b70

// @f4 0x142b93ba0
// `dynamic atexit destructor for 'fAutoAimSightedMaxDistance''
namespace f4m_142b93bb0 {
// src: PC_PDB_2019 0x142a178b0: fAutoAimSightedMaxDistance. One definition, two functions: its dynamic initializer 0x142a178b0 and its atexit
// destructor 0x142b93bb0.
SettingT<GameSettingCollection> fAutoAimSightedMaxDistance("fAutoAimSightedMaxDistance", 6000.0f);
}   // namespace f4m_142b93bb0

// @f4 0x142b93be0
// `dynamic atexit destructor for 'fAutomaticWeaponBurstCooldownTime''
namespace f4m_142b93bf0 {
// src: PC_PDB_2019 0x142a17920: fAutomaticWeaponBurstCooldownTime. One definition, two functions: its dynamic initializer 0x142a17920 and its atexit
// destructor 0x142b93bf0.
SettingT<GameSettingCollection> fAutomaticWeaponBurstCooldownTime("fAutomaticWeaponBurstCooldownTime", 1.0f);
}   // namespace f4m_142b93bf0

// @f4 0x142b93c20
// `dynamic atexit destructor for 'fAutomaticWeaponBurstFireTime''
namespace f4m_142b93c30 {
// src: PC_PDB_2019 0x142a17990: fAutomaticWeaponBurstFireTime. One definition, two functions: its dynamic initializer 0x142a17990 and its atexit
// destructor 0x142b93c30.
SettingT<GameSettingCollection> fAutomaticWeaponBurstFireTime("fAutomaticWeaponBurstFireTime", 1.0f);
}   // namespace f4m_142b93c30

// @f4 0x142b93c60
// `dynamic atexit destructor for 'fBeamWidthDefault''
namespace f4m_142b93c70 {
// src: PC_PDB_2019 0x142a17a20: fBeamWidthDefault. One definition, two functions: its dynamic initializer 0x142a17a20 and its atexit
// destructor 0x142b93c70.
SettingT<GameSettingCollection> fBeamWidthDefault("fBeamWidthDefault", 5.0f);
}   // namespace f4m_142b93c70

// @f4 0x142b93ca0
// `dynamic atexit destructor for 'fBlockAmountHandToHandMult''
namespace f4m_142b93cb0 {
// src: PC_PDB_2019 0x142a17a90: fBlockAmountHandToHandMult. One definition, two functions: its dynamic initializer 0x142a17a90 and its atexit
// destructor 0x142b93cb0.
SettingT<GameSettingCollection> fBlockAmountHandToHandMult("fBlockAmountHandToHandMult", 0.25f);
}   // namespace f4m_142b93cb0

// @f4 0x142b93ce0
// `dynamic atexit destructor for 'fBlockAmountWeaponMult''
namespace f4m_142b93cf0 {
// src: PC_PDB_2019 0x142a17b00: fBlockAmountWeaponMult. One definition, two functions: its dynamic initializer 0x142a17b00 and its atexit
// destructor 0x142b93cf0.
SettingT<GameSettingCollection> fBlockAmountWeaponMult("fBlockAmountWeaponMult", 0.5f);
}   // namespace f4m_142b93cf0

// @f4 0x142b93d20
// `dynamic atexit destructor for 'fBlockMax''
namespace f4m_142b93d30 {
// src: PC_PDB_2019 0x142a17b70: fBlockMax. One definition, two functions: its dynamic initializer 0x142a17b70 and its atexit
// destructor 0x142b93d30.
SettingT<GameSettingCollection> fBlockMax("fBlockMax", 0.75f);
}   // namespace f4m_142b93d30

// @f4 0x142b93d60
// `dynamic atexit destructor for 'fBlockPowerAttackMult''
namespace f4m_142b93d70 {
// src: PC_PDB_2019 0x142a17be0: fBlockPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a17be0 and its atexit
// destructor 0x142b93d70.
SettingT<GameSettingCollection> fBlockPowerAttackMult("fBlockPowerAttackMult", 0.75f);
}   // namespace f4m_142b93d70

// @f4 0x142b93da0
// `dynamic atexit destructor for 'fBlockScoreNoShieldMult''
namespace f4m_142b93db0 {
// src: PC_PDB_2019 0x142a17c50: fBlockScoreNoShieldMult. One definition, two functions: its dynamic initializer 0x142a17c50 and its atexit
// destructor 0x142b93db0.
SettingT<GameSettingCollection> fBlockScoreNoShieldMult("fBlockScoreNoShieldMult", 0.5f);
}   // namespace f4m_142b93db0

// @f4 0x142b93de0
// `dynamic atexit destructor for 'fBlockSkillBase''
namespace f4m_142b93df0 {
// src: PC_PDB_2019 0x142a17cc0: fBlockSkillBase. One definition, two functions: its dynamic initializer 0x142a17cc0 and its atexit
// destructor 0x142b93df0.
SettingT<GameSettingCollection> fBlockSkillBase("fBlockSkillBase", 0.0f);
}   // namespace f4m_142b93df0

// @f4 0x142b93e20
// `dynamic atexit destructor for 'fBlockSkillMult''
namespace f4m_142b93e30 {
// src: PC_PDB_2019 0x142a17d30: fBlockSkillMult. One definition, two functions: its dynamic initializer 0x142a17d30 and its atexit
// destructor 0x142b93e30.
SettingT<GameSettingCollection> fBlockSkillMult("fBlockSkillMult", 1.0f);
}   // namespace f4m_142b93e30

// @f4 0x142b93e60
// `dynamic atexit destructor for 'fBlockWeaponBase''
namespace f4m_142b93e70 {
// src: PC_PDB_2019 0x142a17da0: fBlockWeaponBase. One definition, two functions: its dynamic initializer 0x142a17da0 and its atexit
// destructor 0x142b93e70.
SettingT<GameSettingCollection> fBlockWeaponBase("fBlockWeaponBase", 0.05f);
}   // namespace f4m_142b93e70

// @f4 0x142b93ea0
// `dynamic atexit destructor for 'fBlockWeaponScaling''
namespace f4m_142b93eb0 {
// src: PC_PDB_2019 0x142a17e10: fBlockWeaponScaling. One definition, two functions: its dynamic initializer 0x142a17e10 and its atexit
// destructor 0x142b93eb0.
SettingT<GameSettingCollection> fBlockWeaponScaling("fBlockWeaponScaling", 0.05f);
}   // namespace f4m_142b93eb0

// @f4 0x142b93ee0
// `dynamic atexit destructor for 'fBloodSplatterCountBase''
namespace f4m_142b93ef0 {
// src: PC_PDB_2019 0x142a17e80: fBloodSplatterCountBase. One definition, two functions: its dynamic initializer 0x142a17e80 and its atexit
// destructor 0x142b93ef0.
SettingT<GameSettingCollection> fBloodSplatterCountBase("fBloodSplatterCountBase", 2.0f);
}   // namespace f4m_142b93ef0

// @f4 0x142b93f20
// `dynamic atexit destructor for 'fBloodSplatterCountDamageBase''
namespace f4m_142b93f30 {
// src: PC_PDB_2019 0x142a17ef0: fBloodSplatterCountDamageBase. One definition, two functions: its dynamic initializer 0x142a17ef0 and its atexit
// destructor 0x142b93f30.
SettingT<GameSettingCollection> fBloodSplatterCountDamageBase("fBloodSplatterCountDamageBase", 0.0f);
}   // namespace f4m_142b93f30

// @f4 0x142b93f60
// `dynamic atexit destructor for 'fBloodSplatterCountDamageMult''
namespace f4m_142b93f70 {
// src: PC_PDB_2019 0x142a17f60: fBloodSplatterCountDamageMult. One definition, two functions: its dynamic initializer 0x142a17f60 and its atexit
// destructor 0x142b93f70.
SettingT<GameSettingCollection> fBloodSplatterCountDamageMult("fBloodSplatterCountDamageMult", 0.1f);
}   // namespace f4m_142b93f70

// @f4 0x142b93fa0
// `dynamic atexit destructor for 'fBloodSplatterCountRandomMargin''
namespace f4m_142b93fb0 {
// src: PC_PDB_2019 0x142a17fd0: fBloodSplatterCountRandomMargin. One definition, two functions: its dynamic initializer 0x142a17fd0 and its atexit
// destructor 0x142b93fb0.
SettingT<GameSettingCollection> fBloodSplatterCountRandomMargin("fBloodSplatterCountRandomMargin", 1.0f);
}   // namespace f4m_142b93fb0

// @f4 0x142b93fe0
// `dynamic atexit destructor for 'fBloodSplatterDuration''
namespace f4m_142b93ff0 {
// src: PC_PDB_2019 0x142a18040: fBloodSplatterDuration. One definition, two functions: its dynamic initializer 0x142a18040 and its atexit
// destructor 0x142b93ff0.
SettingT<GameSettingCollection> fBloodSplatterDuration("fBloodSplatterDuration", 5.0f);
}   // namespace f4m_142b93ff0

// @f4 0x142b94020
// `dynamic atexit destructor for 'fBloodSplatterFadeStart''
namespace f4m_142b94030 {
// src: PC_PDB_2019 0x142a180b0: fBloodSplatterFadeStart. One definition, two functions: its dynamic initializer 0x142a180b0 and its atexit
// destructor 0x142b94030.
SettingT<GameSettingCollection> fBloodSplatterFadeStart("fBloodSplatterFadeStart", 0.8f);
}   // namespace f4m_142b94030

// @f4 0x142b94060
// `dynamic atexit destructor for 'fBloodSplatterFlareMult''
namespace f4m_142b94070 {
// src: PC_PDB_2019 0x142a18120: fBloodSplatterFlareMult. One definition, two functions: its dynamic initializer 0x142a18120 and its atexit
// destructor 0x142b94070.
SettingT<GameSettingCollection> fBloodSplatterFlareMult("fBloodSplatterFlareMult", 1.0f);
}   // namespace f4m_142b94070

// @f4 0x142b940a0
// `dynamic atexit destructor for 'fBloodSplatterFlareOffsetScale''
namespace f4m_142b940b0 {
// src: PC_PDB_2019 0x142a18190: fBloodSplatterFlareOffsetScale. One definition, two functions: its dynamic initializer 0x142a18190 and its atexit
// destructor 0x142b940b0.
SettingT<GameSettingCollection> fBloodSplatterFlareOffsetScale("fBloodSplatterFlareOffsetScale", 0.43f);
}   // namespace f4m_142b940b0

// @f4 0x142b940e0
// `dynamic atexit destructor for 'fBloodSplatterFlareSize''
namespace f4m_142b940f0 {
// src: PC_PDB_2019 0x142a18200: fBloodSplatterFlareSize. One definition, two functions: its dynamic initializer 0x142a18200 and its atexit
// destructor 0x142b940f0.
SettingT<GameSettingCollection> fBloodSplatterFlareSize("fBloodSplatterFlareSize", 0.065f);
}   // namespace f4m_142b940f0

// @f4 0x142b94120
// `dynamic atexit destructor for 'fBloodSplatterMaxOpacity2''
namespace f4m_142b94130 {
// src: PC_PDB_2019 0x142a18270: fBloodSplatterMaxOpacity2. One definition, two functions: its dynamic initializer 0x142a18270 and its atexit
// destructor 0x142b94130.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity2("fBloodSplatterMaxOpacity2", 1.0f);
}   // namespace f4m_142b94130

// @f4 0x142b94160
// `dynamic atexit destructor for 'fBloodSplatterMaxOpacity''
namespace f4m_142b94170 {
// src: PC_PDB_2019 0x142a182e0: fBloodSplatterMaxOpacity. One definition, two functions: its dynamic initializer 0x142a182e0 and its atexit
// destructor 0x142b94170.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity("fBloodSplatterMaxOpacity", 1.0f);
}   // namespace f4m_142b94170

// @f4 0x142b941a0
// `dynamic atexit destructor for 'fBloodSplatterMaxSize''
namespace f4m_142b941b0 {
// src: PC_PDB_2019 0x142a18350: fBloodSplatterMaxSize. One definition, two functions: its dynamic initializer 0x142a18350 and its atexit
// destructor 0x142b941b0.
SettingT<GameSettingCollection> fBloodSplatterMaxSize("fBloodSplatterMaxSize", 0.125f);
}   // namespace f4m_142b941b0

// @f4 0x142b941e0
// `dynamic atexit destructor for 'fBloodSplatterMinOpacity2''
namespace f4m_142b941f0 {
// src: PC_PDB_2019 0x142a183c0: fBloodSplatterMinOpacity2. One definition, two functions: its dynamic initializer 0x142a183c0 and its atexit
// destructor 0x142b941f0.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity2("fBloodSplatterMinOpacity2", 0.1f);
}   // namespace f4m_142b941f0

// @f4 0x142b94220
// `dynamic atexit destructor for 'fBloodSplatterMinOpacity''
namespace f4m_142b94230 {
// src: PC_PDB_2019 0x142a18430: fBloodSplatterMinOpacity. One definition, two functions: its dynamic initializer 0x142a18430 and its atexit
// destructor 0x142b94230.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity("fBloodSplatterMinOpacity", 0.1f);
}   // namespace f4m_142b94230

// @f4 0x142b94260
// `dynamic atexit destructor for 'fBloodSplatterMinSize''
namespace f4m_142b94270 {
// src: PC_PDB_2019 0x142a184a0: fBloodSplatterMinSize. One definition, two functions: its dynamic initializer 0x142a184a0 and its atexit
// destructor 0x142b94270.
SettingT<GameSettingCollection> fBloodSplatterMinSize("fBloodSplatterMinSize", 0.025f);
}   // namespace f4m_142b94270

// @f4 0x142b942a0
// `dynamic atexit destructor for 'fBloodSplatterOpacityChance''
namespace f4m_142b942b0 {
// src: PC_PDB_2019 0x142a18510: fBloodSplatterOpacityChance. One definition, two functions: its dynamic initializer 0x142a18510 and its atexit
// destructor 0x142b942b0.
SettingT<GameSettingCollection> fBloodSplatterOpacityChance("fBloodSplatterOpacityChance", 0.8f);
}   // namespace f4m_142b942b0

// @f4 0x142b942e0
// `dynamic atexit destructor for 'fBowDrawTime''
namespace f4m_142b942f0 {
// src: PC_PDB_2019 0x142a18580: fBowDrawTime. One definition, two functions: its dynamic initializer 0x142a18580 and its atexit
// destructor 0x142b942f0.
SettingT<GameSettingCollection> fBowDrawTime("fBowDrawTime", 1.6667f);
}   // namespace f4m_142b942f0

// @f4 0x142b94320
// `dynamic atexit destructor for 'fCheckPositionFallDistance''
namespace f4m_142b94330 {
// src: PC_PDB_2019 0x142a185f0: fCheckPositionFallDistance. One definition, two functions: its dynamic initializer 0x142a185f0 and its atexit
// destructor 0x142b94330.
SettingT<GameSettingCollection> fCheckPositionFallDistance("fCheckPositionFallDistance", 72.0f);
}   // namespace f4m_142b94330

// @f4 0x142b94360
// `dynamic atexit destructor for 'fCombatAbsoluteMaxRangeMult''
namespace f4m_142b94370 {
// src: PC_PDB_2019 0x142a18660: fCombatAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18660 and its atexit
// destructor 0x142b94370.
SettingT<GameSettingCollection> fCombatAbsoluteMaxRangeMult("fCombatAbsoluteMaxRangeMult", 1.5f);
}   // namespace f4m_142b94370

// @f4 0x142b943a0
// `dynamic atexit destructor for 'fCombatAccuracyBlindFireMult''
namespace f4m_142b943b0 {
// src: PC_PDB_2019 0x142a186d0: fCombatAccuracyBlindFireMult. One definition, two functions: its dynamic initializer 0x142a186d0 and its atexit
// destructor 0x142b943b0.
SettingT<GameSettingCollection> fCombatAccuracyBlindFireMult("fCombatAccuracyBlindFireMult", 0.25f);
}   // namespace f4m_142b943b0

// @f4 0x142b943e0
// `dynamic atexit destructor for 'fCombatAccuracyGroupMultMax''
namespace f4m_142b943f0 {
// src: PC_PDB_2019 0x142a18740: fCombatAccuracyGroupMultMax. One definition, two functions: its dynamic initializer 0x142a18740 and its atexit
// destructor 0x142b943f0.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMax("fCombatAccuracyGroupMultMax", 1.0f);
}   // namespace f4m_142b943f0

// @f4 0x142b94420
// `dynamic atexit destructor for 'fCombatAccuracyGroupMultMin''
namespace f4m_142b94430 {
// src: PC_PDB_2019 0x142a187b0: fCombatAccuracyGroupMultMin. One definition, two functions: its dynamic initializer 0x142a187b0 and its atexit
// destructor 0x142b94430.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMin("fCombatAccuracyGroupMultMin", 1.0f);
}   // namespace f4m_142b94430

// @f4 0x142b94460
// `dynamic atexit destructor for 'fCombatAccuracyTargetLostMult''
namespace f4m_142b94470 {
// src: PC_PDB_2019 0x142a18820: fCombatAccuracyTargetLostMult. One definition, two functions: its dynamic initializer 0x142a18820 and its atexit
// destructor 0x142b94470.
SettingT<GameSettingCollection> fCombatAccuracyTargetLostMult("fCombatAccuracyTargetLostMult", 0.0f);
}   // namespace f4m_142b94470

// @f4 0x142b944a0
// `dynamic atexit destructor for 'fCombatActiveCombatantAttackRangeDistance''
namespace f4m_142b944b0 {
// src: PC_PDB_2019 0x142a18890: fCombatActiveCombatantAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a18890 and its atexit
// destructor 0x142b944b0.
SettingT<GameSettingCollection> fCombatActiveCombatantAttackRangeDistance("fCombatActiveCombatantAttackRangeDistance", 512.0f);
}   // namespace f4m_142b944b0

// @f4 0x142b944e0
// `dynamic atexit destructor for 'fCombatActiveCombatantLastSeenTime''
namespace f4m_142b944f0 {
// src: PC_PDB_2019 0x142a18900: fCombatActiveCombatantLastSeenTime. One definition, two functions: its dynamic initializer 0x142a18900 and its atexit
// destructor 0x142b944f0.
SettingT<GameSettingCollection> fCombatActiveCombatantLastSeenTime("fCombatActiveCombatantLastSeenTime", 5.0f);
}   // namespace f4m_142b944f0

// @f4 0x142b94520
// `dynamic atexit destructor for 'fCombatAdvanceNormalAttackChance''
namespace f4m_142b94530 {
// src: PC_PDB_2019 0x142a18970: fCombatAdvanceNormalAttackChance. One definition, two functions: its dynamic initializer 0x142a18970 and its atexit
// destructor 0x142b94530.
SettingT<GameSettingCollection> fCombatAdvanceNormalAttackChance("fCombatAdvanceNormalAttackChance", 0.0f);
}   // namespace f4m_142b94530

// @f4 0x142b94560
// `dynamic atexit destructor for 'fCombatAttacksPerSecondMin''
namespace f4m_142b94570 {
// src: PC_PDB_2019 0x142a189e0: fCombatAttacksPerSecondMin. One definition, two functions: its dynamic initializer 0x142a189e0 and its atexit
// destructor 0x142b94570.
SettingT<GameSettingCollection> fCombatAttacksPerSecondMin("fCombatAttacksPerSecondMin", 0.001f);
}   // namespace f4m_142b94570

// @f4 0x142b945a0
// `dynamic atexit destructor for 'fCombatAvoidThreatsChance''
namespace f4m_142b945b0 {
// src: PC_PDB_2019 0x142a18a50: fCombatAvoidThreatsChance. One definition, two functions: its dynamic initializer 0x142a18a50 and its atexit
// destructor 0x142b945b0.
SettingT<GameSettingCollection> fCombatAvoidThreatsChance("fCombatAvoidThreatsChance", 0.5f);
}   // namespace f4m_142b945b0

// @f4 0x142b945e0
// `dynamic atexit destructor for 'fCombatBashReach''
namespace f4m_142b945f0 {
// src: PC_PDB_2019 0x142a18ac0: fCombatBashReach. One definition, two functions: its dynamic initializer 0x142a18ac0 and its atexit
// destructor 0x142b945f0.
SettingT<GameSettingCollection> fCombatBashReach("fCombatBashReach", 128.0f);
}   // namespace f4m_142b945f0

// @f4 0x142b94620
// `dynamic atexit destructor for 'fCombatBetweenAdvanceTimer''
namespace f4m_142b94630 {
// src: PC_PDB_2019 0x142a18b30: fCombatBetweenAdvanceTimer. One definition, two functions: its dynamic initializer 0x142a18b30 and its atexit
// destructor 0x142b94630.
SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer("fCombatBetweenAdvanceTimer", 2.0f);
}   // namespace f4m_142b94630

// @f4 0x142b94660
// `dynamic atexit destructor for 'fCombatBoundWeaponDPSBonus''
namespace f4m_142b94670 {
// src: PC_PDB_2019 0x142a18ba0: fCombatBoundWeaponDPSBonus. One definition, two functions: its dynamic initializer 0x142a18ba0 and its atexit
// destructor 0x142b94670.
SettingT<GameSettingCollection> fCombatBoundWeaponDPSBonus("fCombatBoundWeaponDPSBonus", 100000.0f);
}   // namespace f4m_142b94670

// @f4 0x142b946a0
// `dynamic atexit destructor for 'fCombatBuffMaxTimer''
namespace f4m_142b946b0 {
// src: PC_PDB_2019 0x142a18c10: fCombatBuffMaxTimer. One definition, two functions: its dynamic initializer 0x142a18c10 and its atexit
// destructor 0x142b946b0.
SettingT<GameSettingCollection> fCombatBuffMaxTimer("fCombatBuffMaxTimer", 6.0f);
}   // namespace f4m_142b946b0

// @f4 0x142b946e0
// `dynamic atexit destructor for 'fCombatBuffStandoffTimer''
namespace f4m_142b946f0 {
// src: PC_PDB_2019 0x142a18c80: fCombatBuffStandoffTimer. One definition, two functions: its dynamic initializer 0x142a18c80 and its atexit
// destructor 0x142b946f0.
SettingT<GameSettingCollection> fCombatBuffStandoffTimer("fCombatBuffStandoffTimer", 3.0f);
}   // namespace f4m_142b946f0

// @f4 0x142b94720
// `dynamic atexit destructor for 'fCombatClusterUpdateTime''
namespace f4m_142b94730 {
// src: PC_PDB_2019 0x142a18cf0: fCombatClusterUpdateTime. One definition, two functions: its dynamic initializer 0x142a18cf0 and its atexit
// destructor 0x142b94730.
SettingT<GameSettingCollection> fCombatClusterUpdateTime("fCombatClusterUpdateTime", 1.0f);
}   // namespace f4m_142b94730

// @f4 0x142b94760
// `dynamic atexit destructor for 'fCombatCollectAlliesTimer''
namespace f4m_142b94770 {
// src: PC_PDB_2019 0x142a18d60: fCombatCollectAlliesTimer. One definition, two functions: its dynamic initializer 0x142a18d60 and its atexit
// destructor 0x142b94770.
SettingT<GameSettingCollection> fCombatCollectAlliesTimer("fCombatCollectAlliesTimer", 1.0f);
}   // namespace f4m_142b94770

// @f4 0x142b947a0
// `dynamic atexit destructor for 'fCombatConfidenceModifierMax''
namespace f4m_142b947b0 {
// src: PC_PDB_2019 0x142a18dd0: fCombatConfidenceModifierMax. One definition, two functions: its dynamic initializer 0x142a18dd0 and its atexit
// destructor 0x142b947b0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMax("fCombatConfidenceModifierMax", 0.5f);
}   // namespace f4m_142b947b0

// @f4 0x142b947e0
// `dynamic atexit destructor for 'fCombatConfidenceModifierMin''
namespace f4m_142b947f0 {
// src: PC_PDB_2019 0x142a18e40: fCombatConfidenceModifierMin. One definition, two functions: its dynamic initializer 0x142a18e40 and its atexit
// destructor 0x142b947f0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMin("fCombatConfidenceModifierMin", -0.5f);
}   // namespace f4m_142b947f0

// @f4 0x142b94820
// `dynamic atexit destructor for 'fCombatCoverMaxRangeMult''
namespace f4m_142b94830 {
// src: PC_PDB_2019 0x142a18eb0: fCombatCoverMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18eb0 and its atexit
// destructor 0x142b94830.
SettingT<GameSettingCollection> fCombatCoverMaxRangeMult("fCombatCoverMaxRangeMult", 1.5f);
}   // namespace f4m_142b94830

// @f4 0x142b94860
// `dynamic atexit destructor for 'fCombatCurrentWeaponAbsoluteMaxRangeMult''
namespace f4m_142b94870 {
// src: PC_PDB_2019 0x142a18f20: fCombatCurrentWeaponAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18f20 and its atexit
// destructor 0x142b94870.
SettingT<GameSettingCollection> fCombatCurrentWeaponAbsoluteMaxRangeMult("fCombatCurrentWeaponAbsoluteMaxRangeMult", 1.5f);
}   // namespace f4m_142b94870

// @f4 0x142b948a0
// `dynamic atexit destructor for 'fCombatDamageBonusMeleeSneakingMult''
namespace f4m_142b948b0 {
// src: PC_PDB_2019 0x142a18f90: fCombatDamageBonusMeleeSneakingMult. One definition, two functions: its dynamic initializer 0x142a18f90 and its atexit
// destructor 0x142b948b0.
SettingT<GameSettingCollection> fCombatDamageBonusMeleeSneakingMult("fCombatDamageBonusMeleeSneakingMult", 5.0f);
}   // namespace f4m_142b948b0

// @f4 0x142b948e0
// `dynamic atexit destructor for 'fCombatDamageBonusSneakingMult''
namespace f4m_142b948f0 {
// src: PC_PDB_2019 0x142a19000: fCombatDamageBonusSneakingMult. One definition, two functions: its dynamic initializer 0x142a19000 and its atexit
// destructor 0x142b948f0.
SettingT<GameSettingCollection> fCombatDamageBonusSneakingMult("fCombatDamageBonusSneakingMult", 1.0f);
}   // namespace f4m_142b948f0

// @f4 0x142b94920
// `dynamic atexit destructor for 'fCombatDamageMeleeCrippledMultipleMult''
namespace f4m_142b94930 {
// src: PC_PDB_2019 0x142a19070: fCombatDamageMeleeCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x142a19070 and its atexit
// destructor 0x142b94930.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledMultipleMult("fCombatDamageMeleeCrippledMultipleMult", 0.33f);
}   // namespace f4m_142b94930

// @f4 0x142b94960
// `dynamic atexit destructor for 'fCombatDamageMeleeCrippledSingleMult''
namespace f4m_142b94970 {
// src: PC_PDB_2019 0x142a190e0: fCombatDamageMeleeCrippledSingleMult. One definition, two functions: its dynamic initializer 0x142a190e0 and its atexit
// destructor 0x142b94970.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledSingleMult("fCombatDamageMeleeCrippledSingleMult", 0.67f);
}   // namespace f4m_142b94970

// @f4 0x142b949a0
// `dynamic atexit destructor for 'fCombatDamageScale''
namespace f4m_142b949b0 {
// src: PC_PDB_2019 0x142a19150: fCombatDamageScale. One definition, two functions: its dynamic initializer 0x142a19150 and its atexit
// destructor 0x142b949b0.
SettingT<GameSettingCollection> fCombatDamageScale("fCombatDamageScale", 0.5f);
}   // namespace f4m_142b949b0

// @f4 0x142b949e0
// `dynamic atexit destructor for 'fCombatDeadActorHitConeMult''
namespace f4m_142b949f0 {
// src: PC_PDB_2019 0x142a191c0: fCombatDeadActorHitConeMult. One definition, two functions: its dynamic initializer 0x142a191c0 and its atexit
// destructor 0x142b949f0.
SettingT<GameSettingCollection> fCombatDeadActorHitConeMult("fCombatDeadActorHitConeMult", 2.0f);
}   // namespace f4m_142b949f0

// @f4 0x142b94a20
// `dynamic atexit destructor for 'fCombatDetectionDialogueGlobalElapsedTime''
namespace f4m_142b94a30 {
// src: PC_PDB_2019 0x142a19230: fCombatDetectionDialogueGlobalElapsedTime. One definition, two functions: its dynamic initializer 0x142a19230 and its atexit
// destructor 0x142b94a30.
SettingT<GameSettingCollection> fCombatDetectionDialogueGlobalElapsedTime("fCombatDetectionDialogueGlobalElapsedTime", 1.0f);
}   // namespace f4m_142b94a30

// @f4 0x142b94a60
// `dynamic atexit destructor for 'fCombatDetectionDialogueIdleMaxElapsedTime''
namespace f4m_142b94a70 {
// src: PC_PDB_2019 0x142a192a0: fCombatDetectionDialogueIdleMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a192a0 and its atexit
// destructor 0x142b94a70.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMaxElapsedTime("fCombatDetectionDialogueIdleMaxElapsedTime", 10.0f);
}   // namespace f4m_142b94a70

// @f4 0x142b94aa0
// `dynamic atexit destructor for 'fCombatDetectionDialogueIdleMinElapsedTime''
namespace f4m_142b94ab0 {
// src: PC_PDB_2019 0x142a19310: fCombatDetectionDialogueIdleMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19310 and its atexit
// destructor 0x142b94ab0.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMinElapsedTime("fCombatDetectionDialogueIdleMinElapsedTime", 3.0f);
}   // namespace f4m_142b94ab0

// @f4 0x142b94ae0
// `dynamic atexit destructor for 'fCombatDetectionDialogueLostAttackMinElapsedTime''
namespace f4m_142b94af0 {
// src: PC_PDB_2019 0x142a19380: fCombatDetectionDialogueLostAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19380 and its atexit
// destructor 0x142b94af0.
SettingT<GameSettingCollection> fCombatDetectionDialogueLostAttackMinElapsedTime("fCombatDetectionDialogueLostAttackMinElapsedTime", 5.0f);
}   // namespace f4m_142b94af0

// @f4 0x142b94b20
// `dynamic atexit destructor for 'fCombatDetectionDialogueMaxElapsedTime''
namespace f4m_142b94b30 {
// src: PC_PDB_2019 0x142a193f0: fCombatDetectionDialogueMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a193f0 and its atexit
// destructor 0x142b94b30.
SettingT<GameSettingCollection> fCombatDetectionDialogueMaxElapsedTime("fCombatDetectionDialogueMaxElapsedTime", 3.0f);
}   // namespace f4m_142b94b30

// @f4 0x142b94b60
// `dynamic atexit destructor for 'fCombatDetectionDialogueMinElapsedTime''
namespace f4m_142b94b70 {
// src: PC_PDB_2019 0x142a19460: fCombatDetectionDialogueMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19460 and its atexit
// destructor 0x142b94b70.
SettingT<GameSettingCollection> fCombatDetectionDialogueMinElapsedTime("fCombatDetectionDialogueMinElapsedTime", 1.0f);
}   // namespace f4m_142b94b70

// @f4 0x142b94ba0
// `dynamic atexit destructor for 'fCombatDialogueAllyKilledDistanceMult''
namespace f4m_142b94bb0 {
// src: PC_PDB_2019 0x142a194d0: fCombatDialogueAllyKilledDistanceMult. One definition, two functions: its dynamic initializer 0x142a194d0 and its atexit
// destructor 0x142b94bb0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledDistanceMult("fCombatDialogueAllyKilledDistanceMult", 0.75f);
}   // namespace f4m_142b94bb0

// @f4 0x142b94be0
// `dynamic atexit destructor for 'fCombatDialogueAllyKilledMaxElapsedTime''
namespace f4m_142b94bf0 {
// src: PC_PDB_2019 0x142a19540: fCombatDialogueAllyKilledMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19540 and its atexit
// destructor 0x142b94bf0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMaxElapsedTime("fCombatDialogueAllyKilledMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94bf0

// @f4 0x142b94c20
// `dynamic atexit destructor for 'fCombatDialogueAllyKilledMinElapsedTime''
namespace f4m_142b94c30 {
// src: PC_PDB_2019 0x142a195b0: fCombatDialogueAllyKilledMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a195b0 and its atexit
// destructor 0x142b94c30.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMinElapsedTime("fCombatDialogueAllyKilledMinElapsedTime", 3.0f);
}   // namespace f4m_142b94c30

// @f4 0x142b94c60
// `dynamic atexit destructor for 'fCombatDialogueAttackDistanceMult''
namespace f4m_142b94c70 {
// src: PC_PDB_2019 0x142a19620: fCombatDialogueAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19620 and its atexit
// destructor 0x142b94c70.
SettingT<GameSettingCollection> fCombatDialogueAttackDistanceMult("fCombatDialogueAttackDistanceMult", 0.33f);
}   // namespace f4m_142b94c70

// @f4 0x142b94ca0
// `dynamic atexit destructor for 'fCombatDialogueAttackMaxElapsedTime''
namespace f4m_142b94cb0 {
// src: PC_PDB_2019 0x142a19690: fCombatDialogueAttackMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19690 and its atexit
// destructor 0x142b94cb0.
SettingT<GameSettingCollection> fCombatDialogueAttackMaxElapsedTime("fCombatDialogueAttackMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94cb0

// @f4 0x142b94ce0
// `dynamic atexit destructor for 'fCombatDialogueAttackMinElapsedTime''
namespace f4m_142b94cf0 {
// src: PC_PDB_2019 0x142a19700: fCombatDialogueAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19700 and its atexit
// destructor 0x142b94cf0.
SettingT<GameSettingCollection> fCombatDialogueAttackMinElapsedTime("fCombatDialogueAttackMinElapsedTime", 1.0f);
}   // namespace f4m_142b94cf0

// @f4 0x142b94d20
// `dynamic atexit destructor for 'fCombatDialogueAvoidThreatDistanceMult''
namespace f4m_142b94d30 {
// src: PC_PDB_2019 0x142a19770: fCombatDialogueAvoidThreatDistanceMult. One definition, two functions: its dynamic initializer 0x142a19770 and its atexit
// destructor 0x142b94d30.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatDistanceMult("fCombatDialogueAvoidThreatDistanceMult", 1.0f);
}   // namespace f4m_142b94d30

// @f4 0x142b94d60
// `dynamic atexit destructor for 'fCombatDialogueAvoidThreatMaxElapsedTime''
namespace f4m_142b94d70 {
// src: PC_PDB_2019 0x142a197e0: fCombatDialogueAvoidThreatMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a197e0 and its atexit
// destructor 0x142b94d70.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMaxElapsedTime("fCombatDialogueAvoidThreatMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94d70

// @f4 0x142b94da0
// `dynamic atexit destructor for 'fCombatDialogueAvoidThreatMinElapsedTime''
namespace f4m_142b94db0 {
// src: PC_PDB_2019 0x142a19850: fCombatDialogueAvoidThreatMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19850 and its atexit
// destructor 0x142b94db0.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMinElapsedTime("fCombatDialogueAvoidThreatMinElapsedTime", 3.0f);
}   // namespace f4m_142b94db0

// @f4 0x142b94de0
// `dynamic atexit destructor for 'fCombatDialogueBashDistanceMult''
namespace f4m_142b94df0 {
// src: PC_PDB_2019 0x142a198c0: fCombatDialogueBashDistanceMult. One definition, two functions: its dynamic initializer 0x142a198c0 and its atexit
// destructor 0x142b94df0.
SettingT<GameSettingCollection> fCombatDialogueBashDistanceMult("fCombatDialogueBashDistanceMult", 0.33f);
}   // namespace f4m_142b94df0

// @f4 0x142b94e20
// `dynamic atexit destructor for 'fCombatDialogueBleedOutMaxElapsedTime''
namespace f4m_142b94e30 {
// src: PC_PDB_2019 0x142a19930: fCombatDialogueBleedOutMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19930 and its atexit
// destructor 0x142b94e30.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMaxElapsedTime("fCombatDialogueBleedOutMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94e30

// @f4 0x142b94e60
// `dynamic atexit destructor for 'fCombatDialogueBleedOutMinElapsedTime''
namespace f4m_142b94e70 {
// src: PC_PDB_2019 0x142a199a0: fCombatDialogueBleedOutMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a199a0 and its atexit
// destructor 0x142b94e70.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMinElapsedTime("fCombatDialogueBleedOutMinElapsedTime", 1.0f);
}   // namespace f4m_142b94e70

// @f4 0x142b94ea0
// `dynamic atexit destructor for 'fCombatDialogueBleedoutDistanceMult''
namespace f4m_142b94eb0 {
// src: PC_PDB_2019 0x142a19a10: fCombatDialogueBleedoutDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a10 and its atexit
// destructor 0x142b94eb0.
SettingT<GameSettingCollection> fCombatDialogueBleedoutDistanceMult("fCombatDialogueBleedoutDistanceMult", 0.75f);
}   // namespace f4m_142b94eb0

// @f4 0x142b94ee0
// `dynamic atexit destructor for 'fCombatDialogueBlockDistanceMult''
namespace f4m_142b94ef0 {
// src: PC_PDB_2019 0x142a19a80: fCombatDialogueBlockDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a80 and its atexit
// destructor 0x142b94ef0.
SettingT<GameSettingCollection> fCombatDialogueBlockDistanceMult("fCombatDialogueBlockDistanceMult", 0.33f);
}   // namespace f4m_142b94ef0

// @f4 0x142b94f20
// `dynamic atexit destructor for 'fCombatDialogueDeathDistanceMult''
namespace f4m_142b94f30 {
// src: PC_PDB_2019 0x142a19af0: fCombatDialogueDeathDistanceMult. One definition, two functions: its dynamic initializer 0x142a19af0 and its atexit
// destructor 0x142b94f30.
SettingT<GameSettingCollection> fCombatDialogueDeathDistanceMult("fCombatDialogueDeathDistanceMult", 1.0f);
}   // namespace f4m_142b94f30

// @f4 0x142b94f60
// `dynamic atexit destructor for 'fCombatDialogueFleeDistanceMult''
namespace f4m_142b94f70 {
// src: PC_PDB_2019 0x142a19b60: fCombatDialogueFleeDistanceMult. One definition, two functions: its dynamic initializer 0x142a19b60 and its atexit
// destructor 0x142b94f70.
SettingT<GameSettingCollection> fCombatDialogueFleeDistanceMult("fCombatDialogueFleeDistanceMult", 1.0f);
}   // namespace f4m_142b94f70

// @f4 0x142b94fa0
// `dynamic atexit destructor for 'fCombatDialogueFleeMaxElapsedTime''
namespace f4m_142b94fb0 {
// src: PC_PDB_2019 0x142a19bd0: fCombatDialogueFleeMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19bd0 and its atexit
// destructor 0x142b94fb0.
SettingT<GameSettingCollection> fCombatDialogueFleeMaxElapsedTime("fCombatDialogueFleeMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94fb0

// @f4 0x142b94fe0
// `dynamic atexit destructor for 'fCombatDialogueFleeMinElapsedTime''
namespace f4m_142b94ff0 {
// src: PC_PDB_2019 0x142a19c40: fCombatDialogueFleeMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19c40 and its atexit
// destructor 0x142b94ff0.
SettingT<GameSettingCollection> fCombatDialogueFleeMinElapsedTime("fCombatDialogueFleeMinElapsedTime", 3.0f);
}   // namespace f4m_142b94ff0

// @f4 0x142b95020
// `dynamic atexit destructor for 'fCombatDialogueHitDistanceMult''
namespace f4m_142b95030 {
// src: PC_PDB_2019 0x142a19cb0: fCombatDialogueHitDistanceMult. One definition, two functions: its dynamic initializer 0x142a19cb0 and its atexit
// destructor 0x142b95030.
SettingT<GameSettingCollection> fCombatDialogueHitDistanceMult("fCombatDialogueHitDistanceMult", 0.5f);
}   // namespace f4m_142b95030

// @f4 0x142b95060
// `dynamic atexit destructor for 'fCombatDialoguePowerAttackDistanceMult''
namespace f4m_142b95070 {
// src: PC_PDB_2019 0x142a19d20: fCombatDialoguePowerAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d20 and its atexit
// destructor 0x142b95070.
SettingT<GameSettingCollection> fCombatDialoguePowerAttackDistanceMult("fCombatDialoguePowerAttackDistanceMult", 0.5f);
}   // namespace f4m_142b95070

// @f4 0x142b950a0
// `dynamic atexit destructor for 'fCombatDialogueStandardDistanceMult''
namespace f4m_142b950b0 {
// src: PC_PDB_2019 0x142a19d90: fCombatDialogueStandardDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d90 and its atexit
// destructor 0x142b950b0.
SettingT<GameSettingCollection> fCombatDialogueStandardDistanceMult("fCombatDialogueStandardDistanceMult", 1.0f);
}   // namespace f4m_142b950b0

// @f4 0x142b950e0
// `dynamic atexit destructor for 'fCombatDialogueStandardMaxElapsedTime''
namespace f4m_142b950f0 {
// src: PC_PDB_2019 0x142a19e00: fCombatDialogueStandardMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e00 and its atexit
// destructor 0x142b950f0.
SettingT<GameSettingCollection> fCombatDialogueStandardMaxElapsedTime("fCombatDialogueStandardMaxElapsedTime", 5.0f);
}   // namespace f4m_142b950f0

// @f4 0x142b95120
// `dynamic atexit destructor for 'fCombatDialogueStandardMinElapsedTime''
namespace f4m_142b95130 {
// src: PC_PDB_2019 0x142a19e70: fCombatDialogueStandardMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e70 and its atexit
// destructor 0x142b95130.
SettingT<GameSettingCollection> fCombatDialogueStandardMinElapsedTime("fCombatDialogueStandardMinElapsedTime", 3.0f);
}   // namespace f4m_142b95130

// @f4 0x142b95160
// `dynamic atexit destructor for 'fCombatDialogueTauntDistanceMult''
namespace f4m_142b95170 {
// src: PC_PDB_2019 0x142a19ee0: fCombatDialogueTauntDistanceMult. One definition, two functions: its dynamic initializer 0x142a19ee0 and its atexit
// destructor 0x142b95170.
SettingT<GameSettingCollection> fCombatDialogueTauntDistanceMult("fCombatDialogueTauntDistanceMult", 0.75f);
}   // namespace f4m_142b95170

// @f4 0x142b951a0
// `dynamic atexit destructor for 'fCombatDialogueTauntMaxElapsedTime''
namespace f4m_142b951b0 {
// src: PC_PDB_2019 0x142a19f50: fCombatDialogueTauntMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19f50 and its atexit
// destructor 0x142b951b0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxElapsedTime("fCombatDialogueTauntMaxElapsedTime", 10.0f);
}   // namespace f4m_142b951b0

// @f4 0x142b951e0
// `dynamic atexit destructor for 'fCombatDialogueTauntMaxRetryTime''
namespace f4m_142b951f0 {
// src: PC_PDB_2019 0x142a19fc0: fCombatDialogueTauntMaxRetryTime. One definition, two functions: its dynamic initializer 0x142a19fc0 and its atexit
// destructor 0x142b951f0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxRetryTime("fCombatDialogueTauntMaxRetryTime", 1.0f);
}   // namespace f4m_142b951f0

// @f4 0x142b95220
// `dynamic atexit destructor for 'fCombatDialogueTauntMinElapsedTime''
namespace f4m_142b95230 {
// src: PC_PDB_2019 0x142a1a030: fCombatDialogueTauntMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a1a030 and its atexit
// destructor 0x142b95230.
SettingT<GameSettingCollection> fCombatDialogueTauntMinElapsedTime("fCombatDialogueTauntMinElapsedTime", 3.0f);
}   // namespace f4m_142b95230

// @f4 0x142b95260
// `dynamic atexit destructor for 'fCombatDialogueTauntMinRetryTime''
namespace f4m_142b95270 {
// src: PC_PDB_2019 0x142a1a0a0: fCombatDialogueTauntMinRetryTime. One definition, two functions: its dynamic initializer 0x142a1a0a0 and its atexit
// destructor 0x142b95270.
SettingT<GameSettingCollection> fCombatDialogueTauntMinRetryTime("fCombatDialogueTauntMinRetryTime", 0.25f);
}   // namespace f4m_142b95270

// @f4 0x142b952a0
// `dynamic atexit destructor for 'fCombatDisarmedFindBetterWeaponInitialTime''
namespace f4m_142b952b0 {
// src: PC_PDB_2019 0x142a1a110: fCombatDisarmedFindBetterWeaponInitialTime. One definition, two functions: its dynamic initializer 0x142a1a110 and its atexit
// destructor 0x142b952b0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponInitialTime("fCombatDisarmedFindBetterWeaponInitialTime", 1.0f);
}   // namespace f4m_142b952b0

// @f4 0x142b952e0
// `dynamic atexit destructor for 'fCombatDisarmedFindBetterWeaponTime''
namespace f4m_142b952f0 {
// src: PC_PDB_2019 0x142a1a180: fCombatDisarmedFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a180 and its atexit
// destructor 0x142b952f0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponTime("fCombatDisarmedFindBetterWeaponTime", 2.5f);
}   // namespace f4m_142b952f0

// @f4 0x142b95320
// `dynamic atexit destructor for 'fCombatDismemberedHomeRunHeadLift''
namespace f4m_142b95330 {
// src: PC_PDB_2019 0x142a1a1f0: fCombatDismemberedHomeRunHeadLift. One definition, two functions: its dynamic initializer 0x142a1a1f0 and its atexit
// destructor 0x142b95330.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadLift("fCombatDismemberedHomeRunHeadLift", 0.4f);
}   // namespace f4m_142b95330

// @f4 0x142b95360
// `dynamic atexit destructor for 'fCombatDismemberedHomeRunHeadVelocity''
namespace f4m_142b95370 {
// src: PC_PDB_2019 0x142a1a260: fCombatDismemberedHomeRunHeadVelocity. One definition, two functions: its dynamic initializer 0x142a1a260 and its atexit
// destructor 0x142b95370.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadVelocity("fCombatDismemberedHomeRunHeadVelocity", 750.0f);
}   // namespace f4m_142b95370

// @f4 0x142b953a0
// `dynamic atexit destructor for 'fCombatDismemberedLimbVelocity''
namespace f4m_142b953b0 {
// src: PC_PDB_2019 0x142a1a2d0: fCombatDismemberedLimbVelocity. One definition, two functions: its dynamic initializer 0x142a1a2d0 and its atexit
// destructor 0x142b953b0.
SettingT<GameSettingCollection> fCombatDismemberedLimbVelocity("fCombatDismemberedLimbVelocity", 150.0f);
}   // namespace f4m_142b953b0

// @f4 0x142b953e0
// `dynamic atexit destructor for 'fCombatDistance''
namespace f4m_142b953f0 {
// src: PC_PDB_2019 0x142a1a340: fCombatDistance. One definition, two functions: its dynamic initializer 0x142a1a340 and its atexit
// destructor 0x142b953f0.
SettingT<GameSettingCollection> fCombatDistance("fCombatDistance", 128.0f);
}   // namespace f4m_142b953f0

// @f4 0x142b95420
// `dynamic atexit destructor for 'fCombatDistanceMin''
namespace f4m_142b95430 {
// src: PC_PDB_2019 0x142a1a3b0: fCombatDistanceMin. One definition, two functions: its dynamic initializer 0x142a1a3b0 and its atexit
// destructor 0x142b95430.
SettingT<GameSettingCollection> fCombatDistanceMin("fCombatDistanceMin", 400.0f);
}   // namespace f4m_142b95430

// @f4 0x142b95460
// `dynamic atexit destructor for 'fCombatEnvironmentBloodChance''
namespace f4m_142b95470 {
// src: PC_PDB_2019 0x142a1a420: fCombatEnvironmentBloodChance. One definition, two functions: its dynamic initializer 0x142a1a420 and its atexit
// destructor 0x142b95470.
SettingT<GameSettingCollection> fCombatEnvironmentBloodChance("fCombatEnvironmentBloodChance", 0.75f);
}   // namespace f4m_142b95470

// @f4 0x142b954a0
// `dynamic atexit destructor for 'fCombatExplosionStaggerPowerThreshold''
namespace f4m_142b954b0 {
// src: PC_PDB_2019 0x142a1a490: fCombatExplosionStaggerPowerThreshold. One definition, two functions: its dynamic initializer 0x142a1a490 and its atexit
// destructor 0x142b954b0.
SettingT<GameSettingCollection> fCombatExplosionStaggerPowerThreshold("fCombatExplosionStaggerPowerThreshold", 0.25f);
}   // namespace f4m_142b954b0

// @f4 0x142b954e0
// `dynamic atexit destructor for 'fCombatFindBetterWeaponTime''
namespace f4m_142b954f0 {
// src: PC_PDB_2019 0x142a1a500: fCombatFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a500 and its atexit
// destructor 0x142b954f0.
SettingT<GameSettingCollection> fCombatFindBetterWeaponTime("fCombatFindBetterWeaponTime", 5.0f);
}   // namespace f4m_142b954f0

// @f4 0x142b95520
// `dynamic atexit destructor for 'fCombatFiringArcStationaryTurnMult''
namespace f4m_142b95530 {
// src: PC_PDB_2019 0x142a1a570: fCombatFiringArcStationaryTurnMult. One definition, two functions: its dynamic initializer 0x142a1a570 and its atexit
// destructor 0x142b95530.
SettingT<GameSettingCollection> fCombatFiringArcStationaryTurnMult("fCombatFiringArcStationaryTurnMult", 0.75f);
}   // namespace f4m_142b95530

// @f4 0x142b95560
// `dynamic atexit destructor for 'fCombatFollowRadiusBase''
namespace f4m_142b95570 {
// src: PC_PDB_2019 0x142a1a5e0: fCombatFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1a5e0 and its atexit
// destructor 0x142b95570.
SettingT<GameSettingCollection> fCombatFollowRadiusBase("fCombatFollowRadiusBase", 512.0f);
}   // namespace f4m_142b95570

// @f4 0x142b955a0
// `dynamic atexit destructor for 'fCombatFollowRadiusMin''
namespace f4m_142b955b0 {
// src: PC_PDB_2019 0x142a1a650: fCombatFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1a650 and its atexit
// destructor 0x142b955b0.
SettingT<GameSettingCollection> fCombatFollowRadiusMin("fCombatFollowRadiusMin", 512.0f);
}   // namespace f4m_142b955b0

// @f4 0x142b955e0
// `dynamic atexit destructor for 'fCombatFollowRadiusMult''
namespace f4m_142b955f0 {
// src: PC_PDB_2019 0x142a1a6c0: fCombatFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1a6c0 and its atexit
// destructor 0x142b955f0.
SettingT<GameSettingCollection> fCombatFollowRadiusMult("fCombatFollowRadiusMult", 3.0f);
}   // namespace f4m_142b955f0

// @f4 0x142b95620
// `dynamic atexit destructor for 'fCombatFollowSneakFollowRadius''
namespace f4m_142b95630 {
// src: PC_PDB_2019 0x142a1a730: fCombatFollowSneakFollowRadius. One definition, two functions: its dynamic initializer 0x142a1a730 and its atexit
// destructor 0x142b95630.
SettingT<GameSettingCollection> fCombatFollowSneakFollowRadius("fCombatFollowSneakFollowRadius", 512.0f);
}   // namespace f4m_142b95630

// @f4 0x142b95660
// `dynamic atexit destructor for 'fCombatForwardAttackChance''
namespace f4m_142b95670 {
// src: PC_PDB_2019 0x142a1a7a0: fCombatForwardAttackChance. One definition, two functions: its dynamic initializer 0x142a1a7a0 and its atexit
// destructor 0x142b95670.
SettingT<GameSettingCollection> fCombatForwardAttackChance("fCombatForwardAttackChance", 0.25f);
}   // namespace f4m_142b95670

// @f4 0x142b956a0
// `dynamic atexit destructor for 'fCombatGiantCreatureReachMult''
namespace f4m_142b956b0 {
// src: PC_PDB_2019 0x142a1a810: fCombatGiantCreatureReachMult. One definition, two functions: its dynamic initializer 0x142a1a810 and its atexit
// destructor 0x142b956b0.
SettingT<GameSettingCollection> fCombatGiantCreatureReachMult("fCombatGiantCreatureReachMult", 2.0f);
}   // namespace f4m_142b956b0

// @f4 0x142b956e0
// `dynamic atexit destructor for 'fCombatGrenadeBounceTimeMax''
namespace f4m_142b956f0 {
// src: PC_PDB_2019 0x142a1a880: fCombatGrenadeBounceTimeMax. One definition, two functions: its dynamic initializer 0x142a1a880 and its atexit
// destructor 0x142b956f0.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMax("fCombatGrenadeBounceTimeMax", 5.0f);
}   // namespace f4m_142b956f0

// @f4 0x142b95720
// `dynamic atexit destructor for 'fCombatGrenadeBounceTimeMin''
namespace f4m_142b95730 {
// src: PC_PDB_2019 0x142a1a8f0: fCombatGrenadeBounceTimeMin. One definition, two functions: its dynamic initializer 0x142a1a8f0 and its atexit
// destructor 0x142b95730.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMin("fCombatGrenadeBounceTimeMin", 0.5f);
}   // namespace f4m_142b95730

// @f4 0x142b95760
// `dynamic atexit destructor for 'fCombatGroupCombatStrengthUpdateTime''
namespace f4m_142b95770 {
// src: PC_PDB_2019 0x142a1a960: fCombatGroupCombatStrengthUpdateTime. One definition, two functions: its dynamic initializer 0x142a1a960 and its atexit
// destructor 0x142b95770.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTime("fCombatGroupCombatStrengthUpdateTime", 2.0f);
}   // namespace f4m_142b95770

// @f4 0x142b957a0
// `dynamic atexit destructor for 'fCombatGroupCombatStrengthUpdateTimeLimit''
namespace f4m_142b957b0 {
// src: PC_PDB_2019 0x142a1a9d0: fCombatGroupCombatStrengthUpdateTimeLimit. One definition, two functions: its dynamic initializer 0x142a1a9d0 and its atexit
// destructor 0x142b957b0.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTimeLimit("fCombatGroupCombatStrengthUpdateTimeLimit", 0.05f);
}   // namespace f4m_142b957b0

// @f4 0x142b957e0
// `dynamic atexit destructor for 'fCombatGuardFollowBufferDistance''
namespace f4m_142b957f0 {
// src: PC_PDB_2019 0x142a1aa40: fCombatGuardFollowBufferDistance. One definition, two functions: its dynamic initializer 0x142a1aa40 and its atexit
// destructor 0x142b957f0.
SettingT<GameSettingCollection> fCombatGuardFollowBufferDistance("fCombatGuardFollowBufferDistance", 384.0f);
}   // namespace f4m_142b957f0

// @f4 0x142b95820
// `dynamic atexit destructor for 'fCombatGuardRadiusMin''
namespace f4m_142b95830 {
// src: PC_PDB_2019 0x142a1aab0: fCombatGuardRadiusMin. One definition, two functions: its dynamic initializer 0x142a1aab0 and its atexit
// destructor 0x142b95830.
SettingT<GameSettingCollection> fCombatGuardRadiusMin("fCombatGuardRadiusMin", 384.0f);
}   // namespace f4m_142b95830

// @f4 0x142b95860
// `dynamic atexit destructor for 'fCombatGuardRadiusMult''
namespace f4m_142b95870 {
// src: PC_PDB_2019 0x142a1ab20: fCombatGuardRadiusMult. One definition, two functions: its dynamic initializer 0x142a1ab20 and its atexit
// destructor 0x142b95870.
SettingT<GameSettingCollection> fCombatGuardRadiusMult("fCombatGuardRadiusMult", 1.5f);
}   // namespace f4m_142b95870

// @f4 0x142b958a0
// `dynamic atexit destructor for 'fCombatHitConeAngle''
namespace f4m_142b958b0 {
// src: PC_PDB_2019 0x142a1ab90: fCombatHitConeAngle. One definition, two functions: its dynamic initializer 0x142a1ab90 and its atexit
// destructor 0x142b958b0.
SettingT<GameSettingCollection> fCombatHitConeAngle("fCombatHitConeAngle", 35.0f);
}   // namespace f4m_142b958b0

// @f4 0x142b958e0
// `dynamic atexit destructor for 'fCombatInTheWayTimer''
namespace f4m_142b958f0 {
// src: PC_PDB_2019 0x142a1ac00: fCombatInTheWayTimer. One definition, two functions: its dynamic initializer 0x142a1ac00 and its atexit
// destructor 0x142b958f0.
SettingT<GameSettingCollection> fCombatInTheWayTimer("fCombatInTheWayTimer", 1.0f);
}   // namespace f4m_142b958f0

// @f4 0x142b95920
// `dynamic atexit destructor for 'fCombatInventoryUpdateTimer''
namespace f4m_142b95930 {
// src: PC_PDB_2019 0x142a1ac70: fCombatInventoryUpdateTimer. One definition, two functions: its dynamic initializer 0x142a1ac70 and its atexit
// destructor 0x142b95930.
SettingT<GameSettingCollection> fCombatInventoryUpdateTimer("fCombatInventoryUpdateTimer", 5.0f);
}   // namespace f4m_142b95930

// @f4 0x142b95960
// `dynamic atexit destructor for 'fCombatIronSightsDistance''
namespace f4m_142b95970 {
// src: PC_PDB_2019 0x142a1ace0: fCombatIronSightsDistance. One definition, two functions: its dynamic initializer 0x142a1ace0 and its atexit
// destructor 0x142b95970.
SettingT<GameSettingCollection> fCombatIronSightsDistance("fCombatIronSightsDistance", 512.0f);
}   // namespace f4m_142b95970

// @f4 0x142b959a0
// `dynamic atexit destructor for 'fCombatIronSightsRangeMult''
namespace f4m_142b959b0 {
// src: PC_PDB_2019 0x142a1ad50: fCombatIronSightsRangeMult. One definition, two functions: its dynamic initializer 0x142a1ad50 and its atexit
// destructor 0x142b959b0.
SettingT<GameSettingCollection> fCombatIronSightsRangeMult("fCombatIronSightsRangeMult", 5.0f);
}   // namespace f4m_142b959b0

// @f4 0x142b959e0
// `dynamic atexit destructor for 'fCombatItemBuffTimer''
namespace f4m_142b959f0 {
// src: PC_PDB_2019 0x142a1adc0: fCombatItemBuffTimer. One definition, two functions: its dynamic initializer 0x142a1adc0 and its atexit
// destructor 0x142b959f0.
SettingT<GameSettingCollection> fCombatItemBuffTimer("fCombatItemBuffTimer", 45.0f);
}   // namespace f4m_142b959f0

// @f4 0x142b95a20
// `dynamic atexit destructor for 'fCombatItemRestoreTimer''
namespace f4m_142b95a30 {
// src: PC_PDB_2019 0x142a1ae30: fCombatItemRestoreTimer. One definition, two functions: its dynamic initializer 0x142a1ae30 and its atexit
// destructor 0x142b95a30.
SettingT<GameSettingCollection> fCombatItemRestoreTimer("fCombatItemRestoreTimer", 30.0f);
}   // namespace f4m_142b95a30

// @f4 0x142b95a60
// `dynamic atexit destructor for 'fCombatKillMoveDamageMult''
namespace f4m_142b95a70 {
// src: PC_PDB_2019 0x142a1aea0: fCombatKillMoveDamageMult. One definition, two functions: its dynamic initializer 0x142a1aea0 and its atexit
// destructor 0x142b95a70.
SettingT<GameSettingCollection> fCombatKillMoveDamageMult("fCombatKillMoveDamageMult", 10.0f);
}   // namespace f4m_142b95a70

// @f4 0x142b95aa0
// `dynamic atexit destructor for 'fCombatLineOfSightTimer''
namespace f4m_142b95ab0 {
// src: PC_PDB_2019 0x142a1af10: fCombatLineOfSightTimer. One definition, two functions: its dynamic initializer 0x142a1af10 and its atexit
// destructor 0x142b95ab0.
SettingT<GameSettingCollection> fCombatLineOfSightTimer("fCombatLineOfSightTimer", 0.25f);
}   // namespace f4m_142b95ab0

// @f4 0x142b95ae0
// `dynamic atexit destructor for 'fCombatLocationTargetRadiusMin''
namespace f4m_142b95af0 {
// src: PC_PDB_2019 0x142a1af80: fCombatLocationTargetRadiusMin. One definition, two functions: its dynamic initializer 0x142a1af80 and its atexit
// destructor 0x142b95af0.
SettingT<GameSettingCollection> fCombatLocationTargetRadiusMin("fCombatLocationTargetRadiusMin", 10.0f);
}   // namespace f4m_142b95af0

// @f4 0x142b95b20
// `dynamic atexit destructor for 'fCombatLowFleeingTargetHitPercent''
namespace f4m_142b95b30 {
// src: PC_PDB_2019 0x142a1aff0: fCombatLowFleeingTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1aff0 and its atexit
// destructor 0x142b95b30.
SettingT<GameSettingCollection> fCombatLowFleeingTargetHitPercent("fCombatLowFleeingTargetHitPercent", 0.25f);
}   // namespace f4m_142b95b30

// @f4 0x142b95b60
// `dynamic atexit destructor for 'fCombatLowMaxAttackDistance''
namespace f4m_142b95b70 {
// src: PC_PDB_2019 0x142a1b060: fCombatLowMaxAttackDistance. One definition, two functions: its dynamic initializer 0x142a1b060 and its atexit
// destructor 0x142b95b70.
SettingT<GameSettingCollection> fCombatLowMaxAttackDistance("fCombatLowMaxAttackDistance", 2048.0f);
}   // namespace f4m_142b95b70

// @f4 0x142b95ba0
// `dynamic atexit destructor for 'fCombatLowTargetHitPercent''
namespace f4m_142b95bb0 {
// src: PC_PDB_2019 0x142a1b0d0: fCombatLowTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1b0d0 and its atexit
// destructor 0x142b95bb0.
SettingT<GameSettingCollection> fCombatLowTargetHitPercent("fCombatLowTargetHitPercent", 0.5f);
}   // namespace f4m_142b95bb0

// @f4 0x142b95be0
// `dynamic atexit destructor for 'fCombatMaxHoldScore''
namespace f4m_142b95bf0 {
// src: PC_PDB_2019 0x142a1b140: fCombatMaxHoldScore. One definition, two functions: its dynamic initializer 0x142a1b140 and its atexit
// destructor 0x142b95bf0.
SettingT<GameSettingCollection> fCombatMaxHoldScore("fCombatMaxHoldScore", 30.0f);
}   // namespace f4m_142b95bf0

// @f4 0x142b95c20
// `dynamic atexit destructor for 'fCombatMeleeStrikeAngleDeadPenalty''
namespace f4m_142b95c30 {
// src: PC_PDB_2019 0x142a1b1b0: fCombatMeleeStrikeAngleDeadPenalty. One definition, two functions: its dynamic initializer 0x142a1b1b0 and its atexit
// destructor 0x142b95c30.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty("fCombatMeleeStrikeAngleDeadPenalty", 30.0f);
}   // namespace f4m_142b95c30

// @f4 0x142b95c60
// `dynamic atexit destructor for 'fCombatMeleeStrikeAngleNonHostilePenalty''
namespace f4m_142b95c70 {
// src: PC_PDB_2019 0x142a1b220: fCombatMeleeStrikeAngleNonHostilePenalty. One definition, two functions: its dynamic initializer 0x142a1b220 and its atexit
// destructor 0x142b95c70.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty("fCombatMeleeStrikeAngleNonHostilePenalty", 15.0f);
}   // namespace f4m_142b95c70

// @f4 0x142b95ca0
// `dynamic atexit destructor for 'fCombatMinEngageDistance''
namespace f4m_142b95cb0 {
// src: PC_PDB_2019 0x142a1b290: fCombatMinEngageDistance. One definition, two functions: its dynamic initializer 0x142a1b290 and its atexit
// destructor 0x142b95cb0.
SettingT<GameSettingCollection> fCombatMinEngageDistance("fCombatMinEngageDistance", 64.0f);
}   // namespace f4m_142b95cb0

// @f4 0x142b95ce0
// `dynamic atexit destructor for 'fCombatMissileImpaleDepth''
namespace f4m_142b95cf0 {
// src: PC_PDB_2019 0x142a1b300: fCombatMissileImpaleDepth. One definition, two functions: its dynamic initializer 0x142a1b300 and its atexit
// destructor 0x142b95cf0.
SettingT<GameSettingCollection> fCombatMissileImpaleDepth("fCombatMissileImpaleDepth", -4.0f);
}   // namespace f4m_142b95cf0

// @f4 0x142b95d20
// `dynamic atexit destructor for 'fCombatMissileLimbOffset''
namespace f4m_142b95d30 {
// src: PC_PDB_2019 0x142a1b370: fCombatMissileLimbOffset. One definition, two functions: its dynamic initializer 0x142a1b370 and its atexit
// destructor 0x142b95d30.
SettingT<GameSettingCollection> fCombatMissileLimbOffset("fCombatMissileLimbOffset", 4.0f);
}   // namespace f4m_142b95d30

// @f4 0x142b95d60
// `dynamic atexit destructor for 'fCombatMissileStickDepth''
namespace f4m_142b95d70 {
// src: PC_PDB_2019 0x142a1b3e0: fCombatMissileStickDepth. One definition, two functions: its dynamic initializer 0x142a1b3e0 and its atexit
// destructor 0x142b95d70.
SettingT<GameSettingCollection> fCombatMissileStickDepth("fCombatMissileStickDepth", 2.0f);
}   // namespace f4m_142b95d70

// @f4 0x142b95da0
// `dynamic atexit destructor for 'fCombatMonitorBuffsTimer''
namespace f4m_142b95db0 {
// src: PC_PDB_2019 0x142a1b450: fCombatMonitorBuffsTimer. One definition, two functions: its dynamic initializer 0x142a1b450 and its atexit
// destructor 0x142b95db0.
SettingT<GameSettingCollection> fCombatMonitorBuffsTimer("fCombatMonitorBuffsTimer", 3.0f);
}   // namespace f4m_142b95db0

// @f4 0x142b95de0
// `dynamic atexit destructor for 'fCombatMoveToActorBufferDistance''
namespace f4m_142b95df0 {
// src: PC_PDB_2019 0x142a1b4c0: fCombatMoveToActorBufferDistance. One definition, two functions: its dynamic initializer 0x142a1b4c0 and its atexit
// destructor 0x142b95df0.
SettingT<GameSettingCollection> fCombatMoveToActorBufferDistance("fCombatMoveToActorBufferDistance", 64.0f);
}   // namespace f4m_142b95df0

// @f4 0x142b95e20
// `dynamic atexit destructor for 'fCombatMusicGroupThreatRatioMax''
namespace f4m_142b95e30 {
// src: PC_PDB_2019 0x142a1b530: fCombatMusicGroupThreatRatioMax. One definition, two functions: its dynamic initializer 0x142a1b530 and its atexit
// destructor 0x142b95e30.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax("fCombatMusicGroupThreatRatioMax", 2.0f);
}   // namespace f4m_142b95e30

// @f4 0x142b95e60
// `dynamic atexit destructor for 'fCombatMusicGroupThreatRatioMin''
namespace f4m_142b95e70 {
// src: PC_PDB_2019 0x142a1b5a0: fCombatMusicGroupThreatRatioMin. One definition, two functions: its dynamic initializer 0x142a1b5a0 and its atexit
// destructor 0x142b95e70.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin("fCombatMusicGroupThreatRatioMin", 0.5f);
}   // namespace f4m_142b95e70

// @f4 0x142b95ea0
// `dynamic atexit destructor for 'fCombatMusicGroupThreatRatioTimer''
namespace f4m_142b95eb0 {
// src: PC_PDB_2019 0x142a1b610: fCombatMusicGroupThreatRatioTimer. One definition, two functions: its dynamic initializer 0x142a1b610 and its atexit
// destructor 0x142b95eb0.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer("fCombatMusicGroupThreatRatioTimer", 1.0f);
}   // namespace f4m_142b95eb0

// @f4 0x142b95ee0
// `dynamic atexit destructor for 'fCombatMusicNearCombatInnerRadius''
namespace f4m_142b95ef0 {
// src: PC_PDB_2019 0x142a1b680: fCombatMusicNearCombatInnerRadius. One definition, two functions: its dynamic initializer 0x142a1b680 and its atexit
// destructor 0x142b95ef0.
SettingT<GameSettingCollection> fCombatMusicNearCombatInnerRadius("fCombatMusicNearCombatInnerRadius", 2500.0f);
}   // namespace f4m_142b95ef0

// @f4 0x142b95f20
// `dynamic atexit destructor for 'fCombatMusicNearCombatOuterRadius''
namespace f4m_142b95f30 {
// src: PC_PDB_2019 0x142a1b6f0: fCombatMusicNearCombatOuterRadius. One definition, two functions: its dynamic initializer 0x142a1b6f0 and its atexit
// destructor 0x142b95f30.
SettingT<GameSettingCollection> fCombatMusicNearCombatOuterRadius("fCombatMusicNearCombatOuterRadius", 3500.0f);
}   // namespace f4m_142b95f30

// @f4 0x142b95f60
// `dynamic atexit destructor for 'fCombatMusicPlayerCombatStrengthCap''
namespace f4m_142b95f70 {
// src: PC_PDB_2019 0x142a1b760: fCombatMusicPlayerCombatStrengthCap. One definition, two functions: its dynamic initializer 0x142a1b760 and its atexit
// destructor 0x142b95f70.
SettingT<GameSettingCollection> fCombatMusicPlayerCombatStrengthCap("fCombatMusicPlayerCombatStrengthCap", 35000.0f);
}   // namespace f4m_142b95f70

// @f4 0x142b95fa0
// `dynamic atexit destructor for 'fCombatMusicPlayerNearStrengthMult''
namespace f4m_142b95fb0 {
// src: PC_PDB_2019 0x142a1b7d0: fCombatMusicPlayerNearStrengthMult. One definition, two functions: its dynamic initializer 0x142a1b7d0 and its atexit
// destructor 0x142b95fb0.
SettingT<GameSettingCollection> fCombatMusicPlayerNearStrengthMult("fCombatMusicPlayerNearStrengthMult", 1.0f);
}   // namespace f4m_142b95fb0

// @f4 0x142b95fe0
// `dynamic atexit destructor for 'fCombatMusicPlayerTargetedThreatRatio''
namespace f4m_142b95ff0 {
// src: PC_PDB_2019 0x142a1b840: fCombatMusicPlayerTargetedThreatRatio. One definition, two functions: its dynamic initializer 0x142a1b840 and its atexit
// destructor 0x142b95ff0.
SettingT<GameSettingCollection> fCombatMusicPlayerTargetedThreatRatio("fCombatMusicPlayerTargetedThreatRatio", 2.0f);
}   // namespace f4m_142b95ff0

// @f4 0x142b96020
// `dynamic atexit destructor for 'fCombatMusicStopTime''
namespace f4m_142b96030 {
// src: PC_PDB_2019 0x142a1b8b0: fCombatMusicStopTime. One definition, two functions: its dynamic initializer 0x142a1b8b0 and its atexit
// destructor 0x142b96030.
SettingT<GameSettingCollection> fCombatMusicStopTime("fCombatMusicStopTime", 5.0f);
}   // namespace f4m_142b96030

// @f4 0x142b96060
// `dynamic atexit destructor for 'fCombatMusicUpdateTime''
namespace f4m_142b96070 {
// src: PC_PDB_2019 0x142a1b920: fCombatMusicUpdateTime. One definition, two functions: its dynamic initializer 0x142a1b920 and its atexit
// destructor 0x142b96070.
SettingT<GameSettingCollection> fCombatMusicUpdateTime("fCombatMusicUpdateTime", 1.0f);
}   // namespace f4m_142b96070

// @f4 0x142b960a0
// `dynamic atexit destructor for 'fCombatPathingLookAheadDelta''
namespace f4m_142b960b0 {
// src: PC_PDB_2019 0x142a1b990: fCombatPathingLookAheadDelta. One definition, two functions: its dynamic initializer 0x142a1b990 and its atexit
// destructor 0x142b960b0.
SettingT<GameSettingCollection> fCombatPathingLookAheadDelta("fCombatPathingLookAheadDelta", 0.5f);
}   // namespace f4m_142b960b0

// @f4 0x142b960e0
// `dynamic atexit destructor for 'fCombatPlayerBleedoutHealthDamageMult''
namespace f4m_142b960f0 {
// src: PC_PDB_2019 0x142a1ba00: fCombatPlayerBleedoutHealthDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba00 and its atexit
// destructor 0x142b960f0.
SettingT<GameSettingCollection> fCombatPlayerBleedoutHealthDamageMult("fCombatPlayerBleedoutHealthDamageMult", 1.0f);
}   // namespace f4m_142b960f0

// @f4 0x142b96120
// `dynamic atexit destructor for 'fCombatPlayerBodyPartDamageMult''
namespace f4m_142b96130 {
// src: PC_PDB_2019 0x142a1ba70: fCombatPlayerBodyPartDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba70 and its atexit
// destructor 0x142b96130.
SettingT<GameSettingCollection> fCombatPlayerBodyPartDamageMult("fCombatPlayerBodyPartDamageMult", 1.0f);
}   // namespace f4m_142b96130

// @f4 0x142b96160
// `dynamic atexit destructor for 'fCombatPlayerLimbDamageMult''
namespace f4m_142b96170 {
// src: PC_PDB_2019 0x142a1bae0: fCombatPlayerLimbDamageMult. One definition, two functions: its dynamic initializer 0x142a1bae0 and its atexit
// destructor 0x142b96170.
SettingT<GameSettingCollection> fCombatPlayerLimbDamageMult("fCombatPlayerLimbDamageMult", 1.0f);
}   // namespace f4m_142b96170

// @f4 0x142b961a0
// `dynamic atexit destructor for 'fCombatPredictDamageExplosionAltDistance''
namespace f4m_142b961b0 {
// src: PC_PDB_2019 0x142a1bb50: fCombatPredictDamageExplosionAltDistance. One definition, two functions: its dynamic initializer 0x142a1bb50 and its atexit
// destructor 0x142b961b0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionAltDistance("fCombatPredictDamageExplosionAltDistance", 192.0f);
}   // namespace f4m_142b961b0

// @f4 0x142b961e0
// `dynamic atexit destructor for 'fCombatPredictDamageExplosionDistance''
namespace f4m_142b961f0 {
// src: PC_PDB_2019 0x142a1bbc0: fCombatPredictDamageExplosionDistance. One definition, two functions: its dynamic initializer 0x142a1bbc0 and its atexit
// destructor 0x142b961f0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionDistance("fCombatPredictDamageExplosionDistance", 64.0f);
}   // namespace f4m_142b961f0

// @f4 0x142b96220
// `dynamic atexit destructor for 'fCombatProjectileMaxRangeOptimalMult''
namespace f4m_142b96230 {
// src: PC_PDB_2019 0x142a1bc30: fCombatProjectileMaxRangeOptimalMult. One definition, two functions: its dynamic initializer 0x142a1bc30 and its atexit
// destructor 0x142b96230.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeOptimalMult("fCombatProjectileMaxRangeOptimalMult", 0.85f);
}   // namespace f4m_142b96230

// @f4 0x142b96260
// `dynamic atexit destructor for 'fCombatRadiusMinMult''
namespace f4m_142b96270 {
// src: PC_PDB_2019 0x142a1bca0: fCombatRadiusMinMult. One definition, two functions: its dynamic initializer 0x142a1bca0 and its atexit
// destructor 0x142b96270.
SettingT<GameSettingCollection> fCombatRadiusMinMult("fCombatRadiusMinMult", 0.9f);
}   // namespace f4m_142b96270

// @f4 0x142b962a0
// `dynamic atexit destructor for 'fCombatRangedStandoffTimer''
namespace f4m_142b962b0 {
// src: PC_PDB_2019 0x142a1bd10: fCombatRangedStandoffTimer. One definition, two functions: its dynamic initializer 0x142a1bd10 and its atexit
// destructor 0x142b962b0.
SettingT<GameSettingCollection> fCombatRangedStandoffTimer("fCombatRangedStandoffTimer", 6.0f);
}   // namespace f4m_142b962b0

// @f4 0x142b962e0
// `dynamic atexit destructor for 'fCombatRelativeDamageMod''
namespace f4m_142b962f0 {
// src: PC_PDB_2019 0x142a1bd80: fCombatRelativeDamageMod. One definition, two functions: its dynamic initializer 0x142a1bd80 and its atexit
// destructor 0x142b962f0.
SettingT<GameSettingCollection> fCombatRelativeDamageMod("fCombatRelativeDamageMod", 100.0f);
}   // namespace f4m_142b962f0

// @f4 0x142b96320
// `dynamic atexit destructor for 'fCombatSneakAttackBonusMult''
namespace f4m_142b96330 {
// src: PC_PDB_2019 0x142a1bdf0: fCombatSneakAttackBonusMult. One definition, two functions: its dynamic initializer 0x142a1bdf0 and its atexit
// destructor 0x142b96330.
SettingT<GameSettingCollection> fCombatSneakAttackBonusMult("fCombatSneakAttackBonusMult", 3.0f);
}   // namespace f4m_142b96330

// @f4 0x142b96360
// `dynamic atexit destructor for 'fCombatSneakAttackCombatTimeThreshold''
namespace f4m_142b96370 {
// src: PC_PDB_2019 0x142a1be60: fCombatSneakAttackCombatTimeThreshold. One definition, two functions: its dynamic initializer 0x142a1be60 and its atexit
// destructor 0x142b96370.
SettingT<GameSettingCollection> fCombatSneakAttackCombatTimeThreshold("fCombatSneakAttackCombatTimeThreshold", 0.25f);
}   // namespace f4m_142b96370

// @f4 0x142b963a0
// `dynamic atexit destructor for 'fCombatSpeakAttackChance''
namespace f4m_142b963b0 {
// src: PC_PDB_2019 0x142a1bed0: fCombatSpeakAttackChance. One definition, two functions: its dynamic initializer 0x142a1bed0 and its atexit
// destructor 0x142b963b0.
SettingT<GameSettingCollection> fCombatSpeakAttackChance("fCombatSpeakAttackChance", 0.1f);
}   // namespace f4m_142b963b0

// @f4 0x142b963e0
// `dynamic atexit destructor for 'fCombatSpeakHitChance''
namespace f4m_142b963f0 {
// src: PC_PDB_2019 0x142a1bf40: fCombatSpeakHitChance. One definition, two functions: its dynamic initializer 0x142a1bf40 and its atexit
// destructor 0x142b963f0.
SettingT<GameSettingCollection> fCombatSpeakHitChance("fCombatSpeakHitChance", 0.35f);
}   // namespace f4m_142b963f0

// @f4 0x142b96420
// `dynamic atexit destructor for 'fCombatSpeakHitThreshold''
namespace f4m_142b96430 {
// src: PC_PDB_2019 0x142a1bfb0: fCombatSpeakHitThreshold. One definition, two functions: its dynamic initializer 0x142a1bfb0 and its atexit
// destructor 0x142b96430.
SettingT<GameSettingCollection> fCombatSpeakHitThreshold("fCombatSpeakHitThreshold", 0.1f);
}   // namespace f4m_142b96430

// @f4 0x142b96460
// `dynamic atexit destructor for 'fCombatSpeakPowerAttackChance''
namespace f4m_142b96470 {
// src: PC_PDB_2019 0x142a1c020: fCombatSpeakPowerAttackChance. One definition, two functions: its dynamic initializer 0x142a1c020 and its atexit
// destructor 0x142b96470.
SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance("fCombatSpeakPowerAttackChance", 0.5f);
}   // namespace f4m_142b96470

// @f4 0x142b964a0
// `dynamic atexit destructor for 'fCombatSpeakTauntChance''
namespace f4m_142b964b0 {
// src: PC_PDB_2019 0x142a1c090: fCombatSpeakTauntChance. One definition, two functions: its dynamic initializer 0x142a1c090 and its atexit
// destructor 0x142b964b0.
SettingT<GameSettingCollection> fCombatSpeakTauntChance("fCombatSpeakTauntChance", 0.01f);
}   // namespace f4m_142b964b0

// @f4 0x142b964e0
// `dynamic atexit destructor for 'fCombatSplashDamageMaxSpeed''
namespace f4m_142b964f0 {
// src: PC_PDB_2019 0x142a1c100: fCombatSplashDamageMaxSpeed. One definition, two functions: its dynamic initializer 0x142a1c100 and its atexit
// destructor 0x142b964f0.
SettingT<GameSettingCollection> fCombatSplashDamageMaxSpeed("fCombatSplashDamageMaxSpeed", 3000.0f);
}   // namespace f4m_142b964f0

// @f4 0x142b96520
// `dynamic atexit destructor for 'fCombatSplashDamageMinDamage''
namespace f4m_142b96530 {
// src: PC_PDB_2019 0x142a1c170: fCombatSplashDamageMinDamage. One definition, two functions: its dynamic initializer 0x142a1c170 and its atexit
// destructor 0x142b96530.
SettingT<GameSettingCollection> fCombatSplashDamageMinDamage("fCombatSplashDamageMinDamage", 20.0f);
}   // namespace f4m_142b96530

// @f4 0x142b96560
// `dynamic atexit destructor for 'fCombatSplashDamageMinRadius''
namespace f4m_142b96570 {
// src: PC_PDB_2019 0x142a1c1e0: fCombatSplashDamageMinRadius. One definition, two functions: its dynamic initializer 0x142a1c1e0 and its atexit
// destructor 0x142b96570.
SettingT<GameSettingCollection> fCombatSplashDamageMinRadius("fCombatSplashDamageMinRadius", 128.0f);
}   // namespace f4m_142b96570

// @f4 0x142b965a0
// `dynamic atexit destructor for 'fCombatStaffTimer''
namespace f4m_142b965b0 {
// src: PC_PDB_2019 0x142a1c250: fCombatStaffTimer. One definition, two functions: its dynamic initializer 0x142a1c250 and its atexit
// destructor 0x142b965b0.
SettingT<GameSettingCollection> fCombatStaffTimer("fCombatStaffTimer", 2.0f);
}   // namespace f4m_142b965b0

// @f4 0x142b965e0
// `dynamic atexit destructor for 'fCombatStepAdvanceDistance''
namespace f4m_142b965f0 {
// src: PC_PDB_2019 0x142a1c2c0: fCombatStepAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a1c2c0 and its atexit
// destructor 0x142b965f0.
SettingT<GameSettingCollection> fCombatStepAdvanceDistance("fCombatStepAdvanceDistance", 128.0f);
}   // namespace f4m_142b965f0

// @f4 0x142b96620
// `dynamic atexit destructor for 'fCombatTeammateFollowRadiusBase''
namespace f4m_142b96630 {
// src: PC_PDB_2019 0x142a1c330: fCombatTeammateFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1c330 and its atexit
// destructor 0x142b96630.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusBase("fCombatTeammateFollowRadiusBase", 512.0f);
}   // namespace f4m_142b96630

// @f4 0x142b96660
// `dynamic atexit destructor for 'fCombatTeammateFollowRadiusMin''
namespace f4m_142b96670 {
// src: PC_PDB_2019 0x142a1c3a0: fCombatTeammateFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1c3a0 and its atexit
// destructor 0x142b96670.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMin("fCombatTeammateFollowRadiusMin", 512.0f);
}   // namespace f4m_142b96670

// @f4 0x142b966a0
// `dynamic atexit destructor for 'fCombatTeammateFollowRadiusMult''
namespace f4m_142b966b0 {
// src: PC_PDB_2019 0x142a1c410: fCombatTeammateFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1c410 and its atexit
// destructor 0x142b966b0.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMult("fCombatTeammateFollowRadiusMult", 3.0f);
}   // namespace f4m_142b966b0

// @f4 0x142b966e0
// `dynamic atexit destructor for 'fCombatThreatRatioUpdateTime''
namespace f4m_142b966f0 {
// src: PC_PDB_2019 0x142a1c480: fCombatThreatRatioUpdateTime. One definition, two functions: its dynamic initializer 0x142a1c480 and its atexit
// destructor 0x142b966f0.
SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime("fCombatThreatRatioUpdateTime", 5.0f);
}   // namespace f4m_142b966f0

// @f4 0x142b96720
// `dynamic atexit destructor for 'fCombatVulnerabilityMod''
namespace f4m_142b96730 {
// src: PC_PDB_2019 0x142a1c4f0: fCombatVulnerabilityMod. One definition, two functions: its dynamic initializer 0x142a1c4f0 and its atexit
// destructor 0x142b96730.
SettingT<GameSettingCollection> fCombatVulnerabilityMod("fCombatVulnerabilityMod", 0.1f);
}   // namespace f4m_142b96730

// @f4 0x142b96760
// `dynamic atexit destructor for 'fCombatYieldRetryTime''
namespace f4m_142b96770 {
// src: PC_PDB_2019 0x142a1c560: fCombatYieldRetryTime. One definition, two functions: its dynamic initializer 0x142a1c560 and its atexit
// destructor 0x142b96770.
SettingT<GameSettingCollection> fCombatYieldRetryTime("fCombatYieldRetryTime", 600.0f);
}   // namespace f4m_142b96770

// @f4 0x142b967a0
// `dynamic atexit destructor for 'fCombatYieldTime''
namespace f4m_142b967b0 {
// src: PC_PDB_2019 0x142a1c5d0: fCombatYieldTime. One definition, two functions: its dynamic initializer 0x142a1c5d0 and its atexit
// destructor 0x142b967b0.
SettingT<GameSettingCollection> fCombatYieldTime("fCombatYieldTime", 10.0f);
}   // namespace f4m_142b967b0

// @f4 0x142b967e0
// `dynamic atexit destructor for 'fCoverEvaluationLastSeenExpireTime''
namespace f4m_142b967f0 {
// src: PC_PDB_2019 0x142a1c640: fCoverEvaluationLastSeenExpireTime. One definition, two functions: its dynamic initializer 0x142a1c640 and its atexit
// destructor 0x142b967f0.
SettingT<GameSettingCollection> fCoverEvaluationLastSeenExpireTime("fCoverEvaluationLastSeenExpireTime", 5.0f);
}   // namespace f4m_142b967f0

// @f4 0x142b96820
// `dynamic atexit destructor for 'fCoverFiredProjectileExpireTime''
namespace f4m_142b96830 {
// src: PC_PDB_2019 0x142a1c6b0: fCoverFiredProjectileExpireTime. One definition, two functions: its dynamic initializer 0x142a1c6b0 and its atexit
// destructor 0x142b96830.
SettingT<GameSettingCollection> fCoverFiredProjectileExpireTime("fCoverFiredProjectileExpireTime", 5.0f);
}   // namespace f4m_142b96830

// @f4 0x142b96860
// `dynamic atexit destructor for 'fCoverFiringReloadClipPercent''
namespace f4m_142b96870 {
// src: PC_PDB_2019 0x142a1c720: fCoverFiringReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c720 and its atexit
// destructor 0x142b96870.
SettingT<GameSettingCollection> fCoverFiringReloadClipPercent("fCoverFiringReloadClipPercent", 0.25f);
}   // namespace f4m_142b96870

// @f4 0x142b968a0
// `dynamic atexit destructor for 'fCoverWaitReloadClipPercent''
namespace f4m_142b968b0 {
// src: PC_PDB_2019 0x142a1c790: fCoverWaitReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c790 and its atexit
// destructor 0x142b968b0.
SettingT<GameSettingCollection> fCoverWaitReloadClipPercent("fCoverWaitReloadClipPercent", 0.33f);
}   // namespace f4m_142b968b0

// @f4 0x142b968e0
// `dynamic atexit destructor for 'fCoveredAdvanceMinAdvanceDistanceMax''
namespace f4m_142b968f0 {
// src: PC_PDB_2019 0x142a1c800: fCoveredAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a1c800 and its atexit
// destructor 0x142b968f0.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMax("fCoveredAdvanceMinAdvanceDistanceMax", 512.0f);
}   // namespace f4m_142b968f0

// @f4 0x142b96920
// `dynamic atexit destructor for 'fCoveredAdvanceMinAdvanceDistanceMin''
namespace f4m_142b96930 {
// src: PC_PDB_2019 0x142a1c870: fCoveredAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a1c870 and its atexit
// destructor 0x142b96930.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMin("fCoveredAdvanceMinAdvanceDistanceMin", 256.0f);
}   // namespace f4m_142b96930

// @f4 0x142b96960
// `dynamic atexit destructor for 'fCreatureDefaultTurningSpeed''
namespace f4m_142b96970 {
// src: PC_PDB_2019 0x142a1c8e0: fCreatureDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x142a1c8e0 and its atexit
// destructor 0x142b96970.
SettingT<GameSettingCollection> fCreatureDefaultTurningSpeed("fCreatureDefaultTurningSpeed", 45.0f);
}   // namespace f4m_142b96970

// @f4 0x142b969a0
// `dynamic atexit destructor for 'fCritEffectOnDeathPercent''
namespace f4m_142b969b0 {
// src: PC_PDB_2019 0x142a1c950: fCritEffectOnDeathPercent. One definition, two functions: its dynamic initializer 0x142a1c950 and its atexit
// destructor 0x142b969b0.
SettingT<GameSettingCollection> fCritEffectOnDeathPercent("fCritEffectOnDeathPercent", 10.0f);
}   // namespace f4m_142b969b0

// @f4 0x142b969e0
// `dynamic atexit destructor for 'fDamageArmConditionBase''
namespace f4m_142b969f0 {
// src: PC_PDB_2019 0x142a1c9c0: fDamageArmConditionBase. One definition, two functions: its dynamic initializer 0x142a1c9c0 and its atexit
// destructor 0x142b969f0.
SettingT<GameSettingCollection> fDamageArmConditionBase("fDamageArmConditionBase", 0.2f);
}   // namespace f4m_142b969f0

// @f4 0x142b96a20
// `dynamic atexit destructor for 'fDamageArmConditionMult''
namespace f4m_142b96a30 {
// src: PC_PDB_2019 0x142a1ca30: fDamageArmConditionMult. One definition, two functions: its dynamic initializer 0x142a1ca30 and its atexit
// destructor 0x142b96a30.
SettingT<GameSettingCollection> fDamageArmConditionMult("fDamageArmConditionMult", 0.8f);
}   // namespace f4m_142b96a30

// @f4 0x142b96a60
// `dynamic atexit destructor for 'fDamageGunWeapCondBase''
namespace f4m_142b96a70 {
// src: PC_PDB_2019 0x142a1caa0: fDamageGunWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1caa0 and its atexit
// destructor 0x142b96a70.
SettingT<GameSettingCollection> fDamageGunWeapCondBase("fDamageGunWeapCondBase", 0.0f);
}   // namespace f4m_142b96a70

// @f4 0x142b96aa0
// `dynamic atexit destructor for 'fDamageGunWeapCondMult''
namespace f4m_142b96ab0 {
// src: PC_PDB_2019 0x142a1cb10: fDamageGunWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cb10 and its atexit
// destructor 0x142b96ab0.
SettingT<GameSettingCollection> fDamageGunWeapCondMult("fDamageGunWeapCondMult", 1.0f);
}   // namespace f4m_142b96ab0

// @f4 0x142b96ae0
// `dynamic atexit destructor for 'fDamageMeleeWeapCondBase''
namespace f4m_142b96af0 {
// src: PC_PDB_2019 0x142a1cb80: fDamageMeleeWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1cb80 and its atexit
// destructor 0x142b96af0.
SettingT<GameSettingCollection> fDamageMeleeWeapCondBase("fDamageMeleeWeapCondBase", 0.0f);
}   // namespace f4m_142b96af0

// @f4 0x142b96b20
// `dynamic atexit destructor for 'fDamageMeleeWeapCondMult''
namespace f4m_142b96b30 {
// src: PC_PDB_2019 0x142a1cbf0: fDamageMeleeWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cbf0 and its atexit
// destructor 0x142b96b30.
SettingT<GameSettingCollection> fDamageMeleeWeapCondMult("fDamageMeleeWeapCondMult", 1.0f);
}   // namespace f4m_142b96b30

// @f4 0x142b96b60
// `dynamic atexit destructor for 'fDamagePCSkillMax''
namespace f4m_142b96b70 {
// src: PC_PDB_2019 0x142a1cc60: fDamagePCSkillMax. One definition, two functions: its dynamic initializer 0x142a1cc60 and its atexit
// destructor 0x142b96b70.
SettingT<GameSettingCollection> fDamagePCSkillMax("fDamagePCSkillMax", 3.0f);
}   // namespace f4m_142b96b70

// @f4 0x142b96ba0
// `dynamic atexit destructor for 'fDamagePCSkillMin''
namespace f4m_142b96bb0 {
// src: PC_PDB_2019 0x142a1ccd0: fDamagePCSkillMin. One definition, two functions: its dynamic initializer 0x142a1ccd0 and its atexit
// destructor 0x142b96bb0.
SettingT<GameSettingCollection> fDamagePCSkillMin("fDamagePCSkillMin", 1.0f);
}   // namespace f4m_142b96bb0

// @f4 0x142b96be0
// `dynamic atexit destructor for 'fDamageSkillMax''
namespace f4m_142b96bf0 {
// src: PC_PDB_2019 0x142a1cd40: fDamageSkillMax. One definition, two functions: its dynamic initializer 0x142a1cd40 and its atexit
// destructor 0x142b96bf0.
SettingT<GameSettingCollection> fDamageSkillMax("fDamageSkillMax", 3.0f);
}   // namespace f4m_142b96bf0

// @f4 0x142b96c20
// `dynamic atexit destructor for 'fDamageSkillMin''
namespace f4m_142b96c30 {
// src: PC_PDB_2019 0x142a1cdb0: fDamageSkillMin. One definition, two functions: its dynamic initializer 0x142a1cdb0 and its atexit
// destructor 0x142b96c30.
SettingT<GameSettingCollection> fDamageSkillMin("fDamageSkillMin", 1.0f);
}   // namespace f4m_142b96c30

// @f4 0x142b96c60
// `dynamic atexit destructor for 'fDamageSneakAttackMult''
namespace f4m_142b96c70 {
// src: PC_PDB_2019 0x142a1ce20: fDamageSneakAttackMult. One definition, two functions: its dynamic initializer 0x142a1ce20 and its atexit
// destructor 0x142b96c70.
SettingT<GameSettingCollection> fDamageSneakAttackMult("fDamageSneakAttackMult", 4.0f);
}   // namespace f4m_142b96c70

// @f4 0x142b96ca0
// `dynamic atexit destructor for 'fDamageStrengthBase''
namespace f4m_142b96cb0 {
// src: PC_PDB_2019 0x142a1ce90: fDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1ce90 and its atexit
// destructor 0x142b96cb0.
SettingT<GameSettingCollection> fDamageStrengthBase("fDamageStrengthBase", 1.0f);
}   // namespace f4m_142b96cb0

// @f4 0x142b96ce0
// `dynamic atexit destructor for 'fDamageStrengthMult''
namespace f4m_142b96cf0 {
// src: PC_PDB_2019 0x142a1cf00: fDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1cf00 and its atexit
// destructor 0x142b96cf0.
SettingT<GameSettingCollection> fDamageStrengthMult("fDamageStrengthMult", 1.0f);
}   // namespace f4m_142b96cf0

// @f4 0x142b96d20
// `dynamic atexit destructor for 'fDamageToArmorPercentage''
namespace f4m_142b96d30 {
// src: PC_PDB_2019 0x142a1cf70: fDamageToArmorPercentage. One definition, two functions: its dynamic initializer 0x142a1cf70 and its atexit
// destructor 0x142b96d30.
SettingT<GameSettingCollection> fDamageToArmorPercentage("fDamageToArmorPercentage", 0.5f);
}   // namespace f4m_142b96d30

// @f4 0x142b96d60
// `dynamic atexit destructor for 'fDamageUnarmedPenalty''
namespace f4m_142b96d70 {
// src: PC_PDB_2019 0x142a1cfe0: fDamageUnarmedPenalty. One definition, two functions: its dynamic initializer 0x142a1cfe0 and its atexit
// destructor 0x142b96d70.
SettingT<GameSettingCollection> fDamageUnarmedPenalty("fDamageUnarmedPenalty", 0.2f);
}   // namespace f4m_142b96d70

// @f4 0x142b96da0
// `dynamic atexit destructor for 'fDamageWeaponMult''
namespace f4m_142b96db0 {
// src: PC_PDB_2019 0x142a1d050: fDamageWeaponMult. One definition, two functions: its dynamic initializer 0x142a1d050 and its atexit
// destructor 0x142b96db0.
SettingT<GameSettingCollection> fDamageWeaponMult("fDamageWeaponMult", 1.0f);
}   // namespace f4m_142b96db0

// @f4 0x142b96de0
// `dynamic atexit destructor for 'fDangerousObjectExplosionDamage''
namespace f4m_142b96df0 {
// src: PC_PDB_2019 0x142a1d0c0: fDangerousObjectExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d0c0 and its atexit
// destructor 0x142b96df0.
SettingT<GameSettingCollection> fDangerousObjectExplosionDamage("fDangerousObjectExplosionDamage", 25.0f);
}   // namespace f4m_142b96df0

// @f4 0x142b96e20
// `dynamic atexit destructor for 'fDangerousObjectExplosionRadius''
namespace f4m_142b96e30 {
// src: PC_PDB_2019 0x142a1d130: fDangerousObjectExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d130 and its atexit
// destructor 0x142b96e30.
SettingT<GameSettingCollection> fDangerousObjectExplosionRadius("fDangerousObjectExplosionRadius", 100.0f);
}   // namespace f4m_142b96e30

// @f4 0x142b96e60
// `dynamic atexit destructor for 'fDangerousProjectileExplosionDamage''
namespace f4m_142b96e70 {
// src: PC_PDB_2019 0x142a1d1a0: fDangerousProjectileExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d1a0 and its atexit
// destructor 0x142b96e70.
SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage("fDangerousProjectileExplosionDamage", 5.0f);
}   // namespace f4m_142b96e70

// @f4 0x142b96ea0
// `dynamic atexit destructor for 'fDangerousProjectileExplosionRadius''
namespace f4m_142b96eb0 {
// src: PC_PDB_2019 0x142a1d210: fDangerousProjectileExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d210 and its atexit
// destructor 0x142b96eb0.
SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius("fDangerousProjectileExplosionRadius", 30.0f);
}   // namespace f4m_142b96eb0

// @f4 0x142b96ee0
// `dynamic atexit destructor for 'fDeathForceDamageMax''
namespace f4m_142b96ef0 {
// src: PC_PDB_2019 0x142a1d280: fDeathForceDamageMax. One definition, two functions: its dynamic initializer 0x142a1d280 and its atexit
// destructor 0x142b96ef0.
SettingT<GameSettingCollection> fDeathForceDamageMax("fDeathForceDamageMax", 50.0f);
}   // namespace f4m_142b96ef0

// @f4 0x142b96f20
// `dynamic atexit destructor for 'fDeathForceDamageMin''
namespace f4m_142b96f30 {
// src: PC_PDB_2019 0x142a1d2f0: fDeathForceDamageMin. One definition, two functions: its dynamic initializer 0x142a1d2f0 and its atexit
// destructor 0x142b96f30.
SettingT<GameSettingCollection> fDeathForceDamageMin("fDeathForceDamageMin", 0.0f);
}   // namespace f4m_142b96f30

// @f4 0x142b96f60
// `dynamic atexit destructor for 'fDeathForceForceMax''
namespace f4m_142b96f70 {
// src: PC_PDB_2019 0x142a1d360: fDeathForceForceMax. One definition, two functions: its dynamic initializer 0x142a1d360 and its atexit
// destructor 0x142b96f70.
SettingT<GameSettingCollection> fDeathForceForceMax("fDeathForceForceMax", 85.0f);
}   // namespace f4m_142b96f70

// @f4 0x142b96fa0
// `dynamic atexit destructor for 'fDeathForceForceMin''
namespace f4m_142b96fb0 {
// src: PC_PDB_2019 0x142a1d3d0: fDeathForceForceMin. One definition, two functions: its dynamic initializer 0x142a1d3d0 and its atexit
// destructor 0x142b96fb0.
SettingT<GameSettingCollection> fDeathForceForceMin("fDeathForceForceMin", 35.0f);
}   // namespace f4m_142b96fb0

// @f4 0x142b96fe0
// `dynamic atexit destructor for 'fDeathForceMassBase''
namespace f4m_142b96ff0 {
// src: PC_PDB_2019 0x142a1d440: fDeathForceMassBase. One definition, two functions: its dynamic initializer 0x142a1d440 and its atexit
// destructor 0x142b96ff0.
SettingT<GameSettingCollection> fDeathForceMassBase("fDeathForceMassBase", 3.0f);
}   // namespace f4m_142b96ff0

// @f4 0x142b97020
// `dynamic atexit destructor for 'fDeathForceMassMult''
namespace f4m_142b97030 {
// src: PC_PDB_2019 0x142a1d4b0: fDeathForceMassMult. One definition, two functions: its dynamic initializer 0x142a1d4b0 and its atexit
// destructor 0x142b97030.
SettingT<GameSettingCollection> fDeathForceMassMult("fDeathForceMassMult", 0.15f);
}   // namespace f4m_142b97030

// @f4 0x142b97060
// `dynamic atexit destructor for 'fDeathForceRangedDamageMax''
namespace f4m_142b97070 {
// src: PC_PDB_2019 0x142a1d520: fDeathForceRangedDamageMax. One definition, two functions: its dynamic initializer 0x142a1d520 and its atexit
// destructor 0x142b97070.
SettingT<GameSettingCollection> fDeathForceRangedDamageMax("fDeathForceRangedDamageMax", 10.0f);
}   // namespace f4m_142b97070

// @f4 0x142b970a0
// `dynamic atexit destructor for 'fDeathForceRangedDamageMin''
namespace f4m_142b970b0 {
// src: PC_PDB_2019 0x142a1d590: fDeathForceRangedDamageMin. One definition, two functions: its dynamic initializer 0x142a1d590 and its atexit
// destructor 0x142b970b0.
SettingT<GameSettingCollection> fDeathForceRangedDamageMin("fDeathForceRangedDamageMin", 0.1f);
}   // namespace f4m_142b970b0

// @f4 0x142b970e0
// `dynamic atexit destructor for 'fDeathForceRangedForceMax''
namespace f4m_142b970f0 {
// src: PC_PDB_2019 0x142a1d600: fDeathForceRangedForceMax. One definition, two functions: its dynamic initializer 0x142a1d600 and its atexit
// destructor 0x142b970f0.
SettingT<GameSettingCollection> fDeathForceRangedForceMax("fDeathForceRangedForceMax", 40.0f);
}   // namespace f4m_142b970f0

// @f4 0x142b97120
// `dynamic atexit destructor for 'fDeathForceRangedForceMin''
namespace f4m_142b97130 {
// src: PC_PDB_2019 0x142a1d670: fDeathForceRangedForceMin. One definition, two functions: its dynamic initializer 0x142a1d670 and its atexit
// destructor 0x142b97130.
SettingT<GameSettingCollection> fDeathForceRangedForceMin("fDeathForceRangedForceMin", 20.0f);
}   // namespace f4m_142b97130

// @f4 0x142b97160
// `dynamic atexit destructor for 'fDeathForceSpellImpactMult''
namespace f4m_142b97170 {
// src: PC_PDB_2019 0x142a1d6e0: fDeathForceSpellImpactMult. One definition, two functions: its dynamic initializer 0x142a1d6e0 and its atexit
// destructor 0x142b97170.
SettingT<GameSettingCollection> fDeathForceSpellImpactMult("fDeathForceSpellImpactMult", 2.0f);
}   // namespace f4m_142b97170

// @f4 0x142b971a0
// `dynamic atexit destructor for 'fDebrisFadeTime''
namespace f4m_142b971b0 {
// src: PC_PDB_2019 0x142a1d750: fDebrisFadeTime. One definition, two functions: its dynamic initializer 0x142a1d750 and its atexit
// destructor 0x142b971b0.
SettingT<GameSettingCollection> fDebrisFadeTime("fDebrisFadeTime", 1.0f);
}   // namespace f4m_142b971b0

// @f4 0x142b971e0
// `dynamic atexit destructor for 'fDecapitateBloodTime''
namespace f4m_142b971f0 {
// src: PC_PDB_2019 0x142a1d7c0: fDecapitateBloodTime. One definition, two functions: its dynamic initializer 0x142a1d7c0 and its atexit
// destructor 0x142b971f0.
SettingT<GameSettingCollection> fDecapitateBloodTime("fDecapitateBloodTime", 5.0f);
}   // namespace f4m_142b971f0

// @f4 0x142b97220
// `dynamic atexit destructor for 'fDetectionEventExpireTime''
namespace f4m_142b97230 {
// src: PC_PDB_2019 0x142a1d830: fDetectionEventExpireTime. One definition, two functions: its dynamic initializer 0x142a1d830 and its atexit
// destructor 0x142b97230.
SettingT<GameSettingCollection> fDetectionEventExpireTime("fDetectionEventExpireTime", 2.5f);
}   // namespace f4m_142b97230

// @f4 0x142b97260
// `dynamic atexit destructor for 'fDispMeleeRoFHitsPerFile''
namespace f4m_142b97270 {
// src: PC_PDB_2019 0x142a1d8a0: fDispMeleeRoFHitsPerFile. One definition, two functions: its dynamic initializer 0x142a1d8a0 and its atexit
// destructor 0x142b97270.
SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile("fDispMeleeRoFHitsPerFile", 5.0f);
}   // namespace f4m_142b97270

// @f4 0x142b972a0
// `dynamic atexit destructor for 'fDispRangeMaxRangeMult''
namespace f4m_142b972b0 {
// src: PC_PDB_2019 0x142a1d910: fDispRangeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a1d910 and its atexit
// destructor 0x142b972b0.
SettingT<GameSettingCollection> fDispRangeMaxRangeMult("fDispRangeMaxRangeMult", 0.0f);
}   // namespace f4m_142b972b0

// @f4 0x142b972e0
// `dynamic atexit destructor for 'fDispRangeMinRangeMult''
namespace f4m_142b972f0 {
// src: PC_PDB_2019 0x142a1d980: fDispRangeMinRangeMult. One definition, two functions: its dynamic initializer 0x142a1d980 and its atexit
// destructor 0x142b972f0.
SettingT<GameSettingCollection> fDispRangeMinRangeMult("fDispRangeMinRangeMult", 0.0468f);
}   // namespace f4m_142b972f0

// @f4 0x142b97320
// `dynamic atexit destructor for 'fDispRoFMaxShotsPerSecond''
namespace f4m_142b97330 {
// src: PC_PDB_2019 0x142a1d9f0: fDispRoFMaxShotsPerSecond. One definition, two functions: its dynamic initializer 0x142a1d9f0 and its atexit
// destructor 0x142b97330.
SettingT<GameSettingCollection> fDispRoFMaxShotsPerSecond("fDispRoFMaxShotsPerSecond", 10.0f);
}   // namespace f4m_142b97330

// @f4 0x142b97360
// `dynamic atexit destructor for 'fDispRoFMult''
namespace f4m_142b97370 {
// src: PC_PDB_2019 0x142a1da60: fDispRoFMult. One definition, two functions: its dynamic initializer 0x142a1da60 and its atexit
// destructor 0x142b97370.
SettingT<GameSettingCollection> fDispRoFMult("fDispRoFMult", 10.0f);
}   // namespace f4m_142b97370

// @f4 0x142b973a0
// `dynamic atexit destructor for 'fDispRoFShotsPerFile''
namespace f4m_142b973b0 {
// src: PC_PDB_2019 0x142a1dad0: fDispRoFShotsPerFile. One definition, two functions: its dynamic initializer 0x142a1dad0 and its atexit
// destructor 0x142b973b0.
SettingT<GameSettingCollection> fDispRoFShotsPerFile("fDispRoFShotsPerFile", 20.0f);
}   // namespace f4m_142b973b0

// @f4 0x142b973e0
// `dynamic atexit destructor for 'fEmbeddedWeaponSwitchChance''
namespace f4m_142b973f0 {
// src: PC_PDB_2019 0x142a1db40: fEmbeddedWeaponSwitchChance. One definition, two functions: its dynamic initializer 0x142a1db40 and its atexit
// destructor 0x142b973f0.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchChance("fEmbeddedWeaponSwitchChance", 0.5f);
}   // namespace f4m_142b973f0

// @f4 0x142b97420
// `dynamic atexit destructor for 'fEmbeddedWeaponSwitchTime''
namespace f4m_142b97430 {
// src: PC_PDB_2019 0x142a1dbb0: fEmbeddedWeaponSwitchTime. One definition, two functions: its dynamic initializer 0x142a1dbb0 and its atexit
// destructor 0x142b97430.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchTime("fEmbeddedWeaponSwitchTime", 5.0f);
}   // namespace f4m_142b97430

// @f4 0x142b97460
// `dynamic atexit destructor for 'fEnemyHealthBarTimer''
namespace f4m_142b97470 {
// src: PC_PDB_2019 0x142a1dc20: fEnemyHealthBarTimer. One definition, two functions: its dynamic initializer 0x142a1dc20 and its atexit
// destructor 0x142b97470.
SettingT<GameSettingCollection> fEnemyHealthBarTimer("fEnemyHealthBarTimer", 5.5f);
}   // namespace f4m_142b97470

// @f4 0x142b974a0
// `dynamic atexit destructor for 'fEnergyArmorBase''
namespace f4m_142b974b0 {
// src: PC_PDB_2019 0x142a1dc90: fEnergyArmorBase. One definition, two functions: its dynamic initializer 0x142a1dc90 and its atexit
// destructor 0x142b974b0.
SettingT<GameSettingCollection> fEnergyArmorBase("fEnergyArmorBase", 0.0f);
}   // namespace f4m_142b974b0

// @f4 0x142b974e0
// `dynamic atexit destructor for 'fEnergyArmorDmgReductionExp''
namespace f4m_142b974f0 {
// src: PC_PDB_2019 0x142a1dd00: fEnergyArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1dd00 and its atexit
// destructor 0x142b974f0.
SettingT<GameSettingCollection> fEnergyArmorDmgReductionExp("fEnergyArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b974f0

// @f4 0x142b97520
// `dynamic atexit destructor for 'fEnergyArmorFactor''
namespace f4m_142b97530 {
// src: PC_PDB_2019 0x142a1dd70: fEnergyArmorFactor. One definition, two functions: its dynamic initializer 0x142a1dd70 and its atexit
// destructor 0x142b97530.
SettingT<GameSettingCollection> fEnergyArmorFactor("fEnergyArmorFactor", 1.0f);
}   // namespace f4m_142b97530

// @f4 0x142b97560
// `dynamic atexit destructor for 'fEnergyDamageBase''
namespace f4m_142b97570 {
// src: PC_PDB_2019 0x142a1dde0: fEnergyDamageBase. One definition, two functions: its dynamic initializer 0x142a1dde0 and its atexit
// destructor 0x142b97570.
SettingT<GameSettingCollection> fEnergyDamageBase("fEnergyDamageBase", 0.0f);
}   // namespace f4m_142b97570

// @f4 0x142b975a0
// `dynamic atexit destructor for 'fEnergyDamageFactor''
namespace f4m_142b975b0 {
// src: PC_PDB_2019 0x142a1de50: fEnergyDamageFactor. One definition, two functions: its dynamic initializer 0x142a1de50 and its atexit
// destructor 0x142b975b0.
SettingT<GameSettingCollection> fEnergyDamageFactor("fEnergyDamageFactor", 1.0f);
}   // namespace f4m_142b975b0

// @f4 0x142b975e0
// `dynamic atexit destructor for 'fEnergyMaxDamageReduction''
namespace f4m_142b975f0 {
// src: PC_PDB_2019 0x142a1dec0: fEnergyMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1dec0 and its atexit
// destructor 0x142b975f0.
SettingT<GameSettingCollection> fEnergyMaxDamageReduction("fEnergyMaxDamageReduction", 0.85f);
}   // namespace f4m_142b975f0

// @f4 0x142b97620
// `dynamic atexit destructor for 'fEnergyMinDamageReduction''
namespace f4m_142b97630 {
// src: PC_PDB_2019 0x142a1df30: fEnergyMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1df30 and its atexit
// destructor 0x142b97630.
SettingT<GameSettingCollection> fEnergyMinDamageReduction("fEnergyMinDamageReduction", 0.01f);
}   // namespace f4m_142b97630

// @f4 0x142b97660
// `dynamic atexit destructor for 'fExplodeLimbRemovalDelay''
namespace f4m_142b97670 {
// src: PC_PDB_2019 0x142a1dfa0: fExplodeLimbRemovalDelay. One definition, two functions: its dynamic initializer 0x142a1dfa0 and its atexit
// destructor 0x142b97670.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelay("fExplodeLimbRemovalDelay", 0.25f);
}   // namespace f4m_142b97670

// @f4 0x142b976a0
// `dynamic atexit destructor for 'fExplodeLimbRemovalDelayVATS''
namespace f4m_142b976b0 {
// src: PC_PDB_2019 0x142a1e010: fExplodeLimbRemovalDelayVATS. One definition, two functions: its dynamic initializer 0x142a1e010 and its atexit
// destructor 0x142b976b0.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelayVATS("fExplodeLimbRemovalDelayVATS", 0.25f);
}   // namespace f4m_142b976b0

// @f4 0x142b976e0
// `dynamic atexit destructor for 'fExplosiveProjectileBlockedResetTime''
namespace f4m_142b976f0 {
// src: PC_PDB_2019 0x142a1e080: fExplosiveProjectileBlockedResetTime. One definition, two functions: its dynamic initializer 0x142a1e080 and its atexit
// destructor 0x142b976f0.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedResetTime("fExplosiveProjectileBlockedResetTime", 5.0f);
}   // namespace f4m_142b976f0

// @f4 0x142b97720
// `dynamic atexit destructor for 'fExplosiveProjectileBlockedWaitTime''
namespace f4m_142b97730 {
// src: PC_PDB_2019 0x142a1e0f0: fExplosiveProjectileBlockedWaitTime. One definition, two functions: its dynamic initializer 0x142a1e0f0 and its atexit
// destructor 0x142b97730.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedWaitTime("fExplosiveProjectileBlockedWaitTime", 2.5f);
}   // namespace f4m_142b97730

// @f4 0x142b97760
// `dynamic atexit destructor for 'fFireArmorBase''
namespace f4m_142b97770 {
// src: PC_PDB_2019 0x142a1e160: fFireArmorBase. One definition, two functions: its dynamic initializer 0x142a1e160 and its atexit
// destructor 0x142b97770.
SettingT<GameSettingCollection> fFireArmorBase("fFireArmorBase", 0.0f);
}   // namespace f4m_142b97770

// @f4 0x142b977a0
// `dynamic atexit destructor for 'fFireArmorDmgReductionExp''
namespace f4m_142b977b0 {
// src: PC_PDB_2019 0x142a1e1d0: fFireArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e1d0 and its atexit
// destructor 0x142b977b0.
SettingT<GameSettingCollection> fFireArmorDmgReductionExp("fFireArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b977b0

// @f4 0x142b977e0
// `dynamic atexit destructor for 'fFireArmorFactor''
namespace f4m_142b977f0 {
// src: PC_PDB_2019 0x142a1e240: fFireArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e240 and its atexit
// destructor 0x142b977f0.
SettingT<GameSettingCollection> fFireArmorFactor("fFireArmorFactor", 1.0f);
}   // namespace f4m_142b977f0

// @f4 0x142b97820
// `dynamic atexit destructor for 'fFireDamageBase''
namespace f4m_142b97830 {
// src: PC_PDB_2019 0x142a1e2b0: fFireDamageBase. One definition, two functions: its dynamic initializer 0x142a1e2b0 and its atexit
// destructor 0x142b97830.
SettingT<GameSettingCollection> fFireDamageBase("fFireDamageBase", 0.0f);
}   // namespace f4m_142b97830

// @f4 0x142b97860
// `dynamic atexit destructor for 'fFireDamageFactor''
namespace f4m_142b97870 {
// src: PC_PDB_2019 0x142a1e320: fFireDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e320 and its atexit
// destructor 0x142b97870.
SettingT<GameSettingCollection> fFireDamageFactor("fFireDamageFactor", 1.0f);
}   // namespace f4m_142b97870

// @f4 0x142b978a0
// `dynamic atexit destructor for 'fFireMaxDamageReduction''
namespace f4m_142b978b0 {
// src: PC_PDB_2019 0x142a1e390: fFireMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e390 and its atexit
// destructor 0x142b978b0.
SettingT<GameSettingCollection> fFireMaxDamageReduction("fFireMaxDamageReduction", 0.85f);
}   // namespace f4m_142b978b0

// @f4 0x142b978e0
// `dynamic atexit destructor for 'fFireMinDamageReduction''
namespace f4m_142b978f0 {
// src: PC_PDB_2019 0x142a1e400: fFireMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e400 and its atexit
// destructor 0x142b978f0.
SettingT<GameSettingCollection> fFireMinDamageReduction("fFireMinDamageReduction", 0.01f);
}   // namespace f4m_142b978f0

// @f4 0x142b97920
// `dynamic atexit destructor for 'fFleeDistanceExterior''
namespace f4m_142b97930 {
// src: PC_PDB_2019 0x142a1e470: fFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e470 and its atexit
// destructor 0x142b97930.
SettingT<GameSettingCollection> fFleeDistanceExterior("fFleeDistanceExterior", 2000.0f);
}   // namespace f4m_142b97930

// @f4 0x142b97960
// `dynamic atexit destructor for 'fFleeDistanceInterior''
namespace f4m_142b97970 {
// src: PC_PDB_2019 0x142a1e4e0: fFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e4e0 and its atexit
// destructor 0x142b97970.
SettingT<GameSettingCollection> fFleeDistanceInterior("fFleeDistanceInterior", 300.0f);
}   // namespace f4m_142b97970

// @f4 0x142b979a0
// `dynamic atexit destructor for 'fFleeDoneDistanceExterior''
namespace f4m_142b979b0 {
// src: PC_PDB_2019 0x142a1e550: fFleeDoneDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e550 and its atexit
// destructor 0x142b979b0.
SettingT<GameSettingCollection> fFleeDoneDistanceExterior("fFleeDoneDistanceExterior", 2500.0f);
}   // namespace f4m_142b979b0

// @f4 0x142b979e0
// `dynamic atexit destructor for 'fFleeDoneDistanceInterior''
namespace f4m_142b979f0 {
// src: PC_PDB_2019 0x142a1e5c0: fFleeDoneDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e5c0 and its atexit
// destructor 0x142b979f0.
SettingT<GameSettingCollection> fFleeDoneDistanceInterior("fFleeDoneDistanceInterior", 600.0f);
}   // namespace f4m_142b979f0

// @f4 0x142b97a20
// `dynamic atexit destructor for 'fFrostArmorBase''
namespace f4m_142b97a30 {
// src: PC_PDB_2019 0x142a1e630: fFrostArmorBase. One definition, two functions: its dynamic initializer 0x142a1e630 and its atexit
// destructor 0x142b97a30.
SettingT<GameSettingCollection> fFrostArmorBase("fFrostArmorBase", 0.0f);
}   // namespace f4m_142b97a30

// @f4 0x142b97a60
// `dynamic atexit destructor for 'fFrostArmorDmgReductionExp''
namespace f4m_142b97a70 {
// src: PC_PDB_2019 0x142a1e6a0: fFrostArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e6a0 and its atexit
// destructor 0x142b97a70.
SettingT<GameSettingCollection> fFrostArmorDmgReductionExp("fFrostArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b97a70

// @f4 0x142b97aa0
// `dynamic atexit destructor for 'fFrostArmorFactor''
namespace f4m_142b97ab0 {
// src: PC_PDB_2019 0x142a1e710: fFrostArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e710 and its atexit
// destructor 0x142b97ab0.
SettingT<GameSettingCollection> fFrostArmorFactor("fFrostArmorFactor", 1.0f);
}   // namespace f4m_142b97ab0

// @f4 0x142b97ae0
// `dynamic atexit destructor for 'fFrostDamageBase''
namespace f4m_142b97af0 {
// src: PC_PDB_2019 0x142a1e780: fFrostDamageBase. One definition, two functions: its dynamic initializer 0x142a1e780 and its atexit
// destructor 0x142b97af0.
SettingT<GameSettingCollection> fFrostDamageBase("fFrostDamageBase", 0.0f);
}   // namespace f4m_142b97af0

// @f4 0x142b97b20
// `dynamic atexit destructor for 'fFrostDamageFactor''
namespace f4m_142b97b30 {
// src: PC_PDB_2019 0x142a1e7f0: fFrostDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e7f0 and its atexit
// destructor 0x142b97b30.
SettingT<GameSettingCollection> fFrostDamageFactor("fFrostDamageFactor", 1.0f);
}   // namespace f4m_142b97b30

// @f4 0x142b97b60
// `dynamic atexit destructor for 'fFrostMaxDamageReduction''
namespace f4m_142b97b70 {
// src: PC_PDB_2019 0x142a1e860: fFrostMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e860 and its atexit
// destructor 0x142b97b70.
SettingT<GameSettingCollection> fFrostMaxDamageReduction("fFrostMaxDamageReduction", 0.85f);
}   // namespace f4m_142b97b70

// @f4 0x142b97ba0
// `dynamic atexit destructor for 'fFrostMinDamageReduction''
namespace f4m_142b97bb0 {
// src: PC_PDB_2019 0x142a1e8d0: fFrostMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e8d0 and its atexit
// destructor 0x142b97bb0.
SettingT<GameSettingCollection> fFrostMinDamageReduction("fFrostMinDamageReduction", 0.01f);
}   // namespace f4m_142b97bb0

// @f4 0x142b97be0
// `dynamic atexit destructor for 'fGetHitPainMult''
namespace f4m_142b97bf0 {
// src: PC_PDB_2019 0x142a1e940: fGetHitPainMult. One definition, two functions: its dynamic initializer 0x142a1e940 and its atexit
// destructor 0x142b97bf0.
SettingT<GameSettingCollection> fGetHitPainMult("fGetHitPainMult", 1.5f);
}   // namespace f4m_142b97bf0

// @f4 0x142b97c20
// `dynamic atexit destructor for 'fGrenadeAgeMax''
namespace f4m_142b97c30 {
// src: PC_PDB_2019 0x142a1e9b0: fGrenadeAgeMax. One definition, two functions: its dynamic initializer 0x142a1e9b0 and its atexit
// destructor 0x142b97c30.
SettingT<GameSettingCollection> fGrenadeAgeMax("fGrenadeAgeMax", 90.0f);
}   // namespace f4m_142b97c30

// @f4 0x142b97c60
// `dynamic atexit destructor for 'fGrenadeAngularDamping''
namespace f4m_142b97c70 {
// src: PC_PDB_2019 0x142a1ea20: fGrenadeAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ea20 and its atexit
// destructor 0x142b97c70.
SettingT<GameSettingCollection> fGrenadeAngularDamping("fGrenadeAngularDamping", 3.0f);
}   // namespace f4m_142b97c70

// @f4 0x142b97ca0
// `dynamic atexit destructor for 'fGrenadeAngularVelocityMax''
namespace f4m_142b97cb0 {
// src: PC_PDB_2019 0x142a1ea90: fGrenadeAngularVelocityMax. One definition, two functions: its dynamic initializer 0x142a1ea90 and its atexit
// destructor 0x142b97cb0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMax("fGrenadeAngularVelocityMax", 1024.0f);
}   // namespace f4m_142b97cb0

// @f4 0x142b97ce0
// `dynamic atexit destructor for 'fGrenadeAngularVelocityMin''
namespace f4m_142b97cf0 {
// src: PC_PDB_2019 0x142a1eb00: fGrenadeAngularVelocityMin. One definition, two functions: its dynamic initializer 0x142a1eb00 and its atexit
// destructor 0x142b97cf0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMin("fGrenadeAngularVelocityMin", 256.0f);
}   // namespace f4m_142b97cf0

// @f4 0x142b97d20
// `dynamic atexit destructor for 'fGrenadeFriction''
namespace f4m_142b97d30 {
// src: PC_PDB_2019 0x142a1eb70: fGrenadeFriction. One definition, two functions: its dynamic initializer 0x142a1eb70 and its atexit
// destructor 0x142b97d30.
SettingT<GameSettingCollection> fGrenadeFriction("fGrenadeFriction", 0.0f);
}   // namespace f4m_142b97d30

// @f4 0x142b97d60
// `dynamic atexit destructor for 'fGrenadeHighArcSpeedMult''
namespace f4m_142b97d70 {
// src: PC_PDB_2019 0x142a1ebe0: fGrenadeHighArcSpeedMult. One definition, two functions: its dynamic initializer 0x142a1ebe0 and its atexit
// destructor 0x142b97d70.
SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult("fGrenadeHighArcSpeedPercentage", 0.67f);
}   // namespace f4m_142b97d70

// @f4 0x142b97da0
// `dynamic atexit destructor for 'fGrenadeInitialAngularDamping''
namespace f4m_142b97db0 {
// src: PC_PDB_2019 0x142a1ec50: fGrenadeInitialAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ec50 and its atexit
// destructor 0x142b97db0.
SettingT<GameSettingCollection> fGrenadeInitialAngularDamping("fGrenadeInitialAngularDamping", -1.0f);
}   // namespace f4m_142b97db0

// @f4 0x142b97de0
// `dynamic atexit destructor for 'fGrenadeInitialLinearDamping''
namespace f4m_142b97df0 {
// src: PC_PDB_2019 0x142a1ecc0: fGrenadeInitialLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ecc0 and its atexit
// destructor 0x142b97df0.
SettingT<GameSettingCollection> fGrenadeInitialLinearDamping("fGrenadeInitialLinearDamping", 0.0f);
}   // namespace f4m_142b97df0

// @f4 0x142b97e20
// `dynamic atexit destructor for 'fGrenadeLinearDamping''
namespace f4m_142b97e30 {
// src: PC_PDB_2019 0x142a1ed30: fGrenadeLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ed30 and its atexit
// destructor 0x142b97e30.
SettingT<GameSettingCollection> fGrenadeLinearDamping("fGrenadeLinearDamping", 2.0f);
}   // namespace f4m_142b97e30

// @f4 0x142b97e60
// `dynamic atexit destructor for 'fGrenadeRestitution''
namespace f4m_142b97e70 {
// src: PC_PDB_2019 0x142a1eda0: fGrenadeRestitution. One definition, two functions: its dynamic initializer 0x142a1eda0 and its atexit
// destructor 0x142b97e70.
SettingT<GameSettingCollection> fGrenadeRestitution("fGrenadeRestitution", 0.0f);
}   // namespace f4m_142b97e70

// @f4 0x142b97ea0
// `dynamic atexit destructor for 'fGrenadeThrowHitFractionThreshold''
namespace f4m_142b97eb0 {
// src: PC_PDB_2019 0x142a1ee10: fGrenadeThrowHitFractionThreshold. One definition, two functions: its dynamic initializer 0x142a1ee10 and its atexit
// destructor 0x142b97eb0.
SettingT<GameSettingCollection> fGrenadeThrowHitFractionThreshold("fGrenadeThrowHitFractionThreshold", 0.8f);
}   // namespace f4m_142b97eb0

// @f4 0x142b97ee0
// `dynamic atexit destructor for 'fGunDecalCameraDistance''
namespace f4m_142b97ef0 {
// src: PC_PDB_2019 0x142a1ee80: fGunDecalCameraDistance. One definition, two functions: its dynamic initializer 0x142a1ee80 and its atexit
// destructor 0x142b97ef0.
SettingT<GameSettingCollection> fGunDecalCameraDistance("fGunDecalCameraDistance", 2048.0f);
}   // namespace f4m_142b97ef0

// @f4 0x142b97f20
// `dynamic atexit destructor for 'fGunDownCollisionRadiusDown''
namespace f4m_142b97f30 {
// src: PC_PDB_2019 0x142a1eef0: fGunDownCollisionRadiusDown. One definition, two functions: its dynamic initializer 0x142a1eef0 and its atexit
// destructor 0x142b97f30.
SettingT<GameSettingCollection> fGunDownCollisionRadiusDown("fGunDownCollisionRadiusDown", 10.0f);
}   // namespace f4m_142b97f30

// @f4 0x142b97f60
// `dynamic atexit destructor for 'fGunDownCollisionRadiusUp''
namespace f4m_142b97f70 {
// src: PC_PDB_2019 0x142a1ef60: fGunDownCollisionRadiusUp. One definition, two functions: its dynamic initializer 0x142a1ef60 and its atexit
// destructor 0x142b97f70.
SettingT<GameSettingCollection> fGunDownCollisionRadiusUp("fGunDownCollisionRadiusUp", 2.0f);
}   // namespace f4m_142b97f70

// @f4 0x142b97fa0
// `dynamic atexit destructor for 'fGunDownCollisionVerticalOffset''
namespace f4m_142b97fb0 {
// src: PC_PDB_2019 0x142a1efd0: fGunDownCollisionVerticalOffset. One definition, two functions: its dynamic initializer 0x142a1efd0 and its atexit
// destructor 0x142b97fb0.
SettingT<GameSettingCollection> fGunDownCollisionVerticalOffset("fGunDownCollisionVerticalOffset", 4.0f);
}   // namespace f4m_142b97fb0

// @f4 0x142b97fe0
// `dynamic atexit destructor for 'fGunDownCombatUpdateTimeDown''
namespace f4m_142b97ff0 {
// src: PC_PDB_2019 0x142a1f040: fGunDownCombatUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f040 and its atexit
// destructor 0x142b97ff0.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeDown("fGunDownCombatUpdateTimeDown", 0.25f);
}   // namespace f4m_142b97ff0

// @f4 0x142b98020
// `dynamic atexit destructor for 'fGunDownCombatUpdateTimeUp''
namespace f4m_142b98030 {
// src: PC_PDB_2019 0x142a1f0b0: fGunDownCombatUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f0b0 and its atexit
// destructor 0x142b98030.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeUp("fGunDownCombatUpdateTimeUp", 0.05f);
}   // namespace f4m_142b98030

// @f4 0x142b98060
// `dynamic atexit destructor for 'fGunDownRetryTime''
namespace f4m_142b98070 {
// src: PC_PDB_2019 0x142a1f120: fGunDownRetryTime. One definition, two functions: its dynamic initializer 0x142a1f120 and its atexit
// destructor 0x142b98070.
SettingT<GameSettingCollection> fGunDownRetryTime("fGunDownRetryTime", 1.0f);
}   // namespace f4m_142b98070

// @f4 0x142b980a0
// `dynamic atexit destructor for 'fGunDownUpdateTimeDown''
namespace f4m_142b980b0 {
// src: PC_PDB_2019 0x142a1f190: fGunDownUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f190 and its atexit
// destructor 0x142b980b0.
SettingT<GameSettingCollection> fGunDownUpdateTimeDown("fGunDownUpdateTimeDown", 1.5f);
}   // namespace f4m_142b980b0

// @f4 0x142b980e0
// `dynamic atexit destructor for 'fGunDownUpdateTimeUp''
namespace f4m_142b980f0 {
// src: PC_PDB_2019 0x142a1f200: fGunDownUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f200 and its atexit
// destructor 0x142b980f0.
SettingT<GameSettingCollection> fGunDownUpdateTimeUp("fGunDownUpdateTimeUp", 0.1f);
}   // namespace f4m_142b980f0

// @f4 0x142b98120
// `dynamic atexit destructor for 'fGunParticleCameraDistance''
namespace f4m_142b98130 {
// src: PC_PDB_2019 0x142a1f270: fGunParticleCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f270 and its atexit
// destructor 0x142b98130.
SettingT<GameSettingCollection> fGunParticleCameraDistance("fGunParticleCameraDistance", 1024.0f);
}   // namespace f4m_142b98130

// @f4 0x142b98160
// `dynamic atexit destructor for 'fGunPlayerRelaxedWaitTime''
namespace f4m_142b98170 {
// src: PC_PDB_2019 0x142a1f2e0: fGunPlayerRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f2e0 and its atexit
// destructor 0x142b98170.
SettingT<GameSettingCollection> fGunPlayerRelaxedWaitTime("fGunPlayerRelaxedWaitTime", 6.0f);
}   // namespace f4m_142b98170

// @f4 0x142b981a0
// `dynamic atexit destructor for 'fGunReferenceSkill''
namespace f4m_142b981b0 {
// src: PC_PDB_2019 0x142a1f350: fGunReferenceSkill. One definition, two functions: its dynamic initializer 0x142a1f350 and its atexit
// destructor 0x142b981b0.
SettingT<GameSettingCollection> fGunReferenceSkill("fGunReferenceSkill", 0.0f);
}   // namespace f4m_142b981b0

// @f4 0x142b981e0
// `dynamic atexit destructor for 'fGunRelaxedWaitTime''
namespace f4m_142b981f0 {
// src: PC_PDB_2019 0x142a1f3c0: fGunRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f3c0 and its atexit
// destructor 0x142b981f0.
SettingT<GameSettingCollection> fGunRelaxedWaitTime("fGunRelaxedWaitTime", 2.5f);
}   // namespace f4m_142b981f0

// @f4 0x142b98220
// `dynamic atexit destructor for 'fGunShellCameraDistance''
namespace f4m_142b98230 {
// src: PC_PDB_2019 0x142a1f430: fGunShellCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f430 and its atexit
// destructor 0x142b98230.
SettingT<GameSettingCollection> fGunShellCameraDistance("fGunShellCameraDistance", 512.0f);
}   // namespace f4m_142b98230

// @f4 0x142b98260
// `dynamic atexit destructor for 'fGunShellDirectionRandomize''
namespace f4m_142b98270 {
// src: PC_PDB_2019 0x142a1f4a0: fGunShellDirectionRandomize. One definition, two functions: its dynamic initializer 0x142a1f4a0 and its atexit
// destructor 0x142b98270.
SettingT<GameSettingCollection> fGunShellDirectionRandomize("fGunShellDirectionRandomize", 0.1f);
}   // namespace f4m_142b98270

// @f4 0x142b982a0
// `dynamic atexit destructor for 'fGunShellEjectSpeed''
namespace f4m_142b982b0 {
// src: PC_PDB_2019 0x142a1f510: fGunShellEjectSpeed. One definition, two functions: its dynamic initializer 0x142a1f510 and its atexit
// destructor 0x142b982b0.
SettingT<GameSettingCollection> fGunShellEjectSpeed("fGunShellEjectSpeed", 100.0f);
}   // namespace f4m_142b982b0

// @f4 0x142b982e0
// `dynamic atexit destructor for 'fGunShellLifetime''
namespace f4m_142b982f0 {
// src: PC_PDB_2019 0x142a1f580: fGunShellLifetime. One definition, two functions: its dynamic initializer 0x142a1f580 and its atexit
// destructor 0x142b982f0.
SettingT<GameSettingCollection> fGunShellLifetime("fGunShellLifetime", 5.0f);
}   // namespace f4m_142b982f0

// @f4 0x142b98320
// `dynamic atexit destructor for 'fGunShellRotateRandomize''
namespace f4m_142b98330 {
// src: PC_PDB_2019 0x142a1f5f0: fGunShellRotateRandomize. One definition, two functions: its dynamic initializer 0x142a1f5f0 and its atexit
// destructor 0x142b98330.
SettingT<GameSettingCollection> fGunShellRotateRandomize("fGunShellRotateRandomize", 0.1f);
}   // namespace f4m_142b98330

// @f4 0x142b98360
// `dynamic atexit destructor for 'fGunShellRotateSpeed''
namespace f4m_142b98370 {
// src: PC_PDB_2019 0x142a1f660: fGunShellRotateSpeed. One definition, two functions: its dynamic initializer 0x142a1f660 and its atexit
// destructor 0x142b98370.
SettingT<GameSettingCollection> fGunShellRotateSpeed("fGunShellRotateSpeed", 300.0f);
}   // namespace f4m_142b98370

// @f4 0x142b983a0
// `dynamic atexit destructor for 'fHandDamageSkillBase''
namespace f4m_142b983b0 {
// src: PC_PDB_2019 0x142a1f6d0: fHandDamageSkillBase. One definition, two functions: its dynamic initializer 0x142a1f6d0 and its atexit
// destructor 0x142b983b0.
SettingT<GameSettingCollection> fHandDamageSkillBase("fHandDamageSkillBase", 0.0f);
}   // namespace f4m_142b983b0

// @f4 0x142b983e0
// `dynamic atexit destructor for 'fHandDamageSkillMult''
namespace f4m_142b983f0 {
// src: PC_PDB_2019 0x142a1f740: fHandDamageSkillMult. One definition, two functions: its dynamic initializer 0x142a1f740 and its atexit
// destructor 0x142b983f0.
SettingT<GameSettingCollection> fHandDamageSkillMult("fHandDamageSkillMult", 1.0f);
}   // namespace f4m_142b983f0

// @f4 0x142b98420
// `dynamic atexit destructor for 'fHandDamageStrengthBase''
namespace f4m_142b98430 {
// src: PC_PDB_2019 0x142a1f7b0: fHandDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1f7b0 and its atexit
// destructor 0x142b98430.
SettingT<GameSettingCollection> fHandDamageStrengthBase("fHandDamageStrengthBase", 0.0f);
}   // namespace f4m_142b98430

// @f4 0x142b98460
// `dynamic atexit destructor for 'fHandDamageStrengthMult''
namespace f4m_142b98470 {
// src: PC_PDB_2019 0x142a1f820: fHandDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1f820 and its atexit
// destructor 0x142b98470.
SettingT<GameSettingCollection> fHandDamageStrengthMult("fHandDamageStrengthMult", 0.75f);
}   // namespace f4m_142b98470

// @f4 0x142b984a0
// `dynamic atexit destructor for 'fHandHealthMax''
namespace f4m_142b984b0 {
// src: PC_PDB_2019 0x142a1f890: fHandHealthMax. One definition, two functions: its dynamic initializer 0x142a1f890 and its atexit
// destructor 0x142b984b0.
SettingT<GameSettingCollection> fHandHealthMax("fHandHealthMax", 20.0f);
}   // namespace f4m_142b984b0

// @f4 0x142b984e0
// `dynamic atexit destructor for 'fHandHealthMin''
namespace f4m_142b984f0 {
// src: PC_PDB_2019 0x142a1f900: fHandHealthMin. One definition, two functions: its dynamic initializer 0x142a1f900 and its atexit
// destructor 0x142b984f0.
SettingT<GameSettingCollection> fHandHealthMin("fHandHealthMin", 1.0f);
}   // namespace f4m_142b984f0

// @f4 0x142b98520
// `dynamic atexit destructor for 'fHandReachDefault''
namespace f4m_142b98530 {
// src: PC_PDB_2019 0x142a1f970: fHandReachDefault. One definition, two functions: its dynamic initializer 0x142a1f970 and its atexit
// destructor 0x142b98530.
SettingT<GameSettingCollection> fHandReachDefault("fHandReachDefault", 64.0f);
}   // namespace f4m_142b98530

// @f4 0x142b98560
// `dynamic atexit destructor for 'fHitReactionTimer''
namespace f4m_142b98570 {
// src: PC_PDB_2019 0x142a1f9e0: fHitReactionTimer. One definition, two functions: its dynamic initializer 0x142a1f9e0 and its atexit
// destructor 0x142b98570.
SettingT<GameSettingCollection> fHitReactionTimer("fHitReactionTimer", 0.2f);
}   // namespace f4m_142b98570

// @f4 0x142b985a0
// `dynamic atexit destructor for 'fHomingTargetExpireSec''
namespace f4m_142b985b0 {
// src: PC_PDB_2019 0x142a1fa50: fHomingTargetExpireSec. One definition, two functions: its dynamic initializer 0x142a1fa50 and its atexit
// destructor 0x142b985b0.
SettingT<GameSettingCollection> fHomingTargetExpireSec("fHomingTargetExpireSec", 5.0f);
}   // namespace f4m_142b985b0

// @f4 0x142b985e0
// `dynamic atexit destructor for 'fIronSightsDOFMaxDist''
namespace f4m_142b985f0 {
// src: PC_PDB_2019 0x142a1fac0: fIronSightsDOFMaxDist. One definition, two functions: its dynamic initializer 0x142a1fac0 and its atexit
// destructor 0x142b985f0.
SettingT<GameSettingCollection> fIronSightsDOFMaxDist("fIronSightsDOFMaxDist", 4000.0f);
}   // namespace f4m_142b985f0

// @f4 0x142b98620
// `dynamic atexit destructor for 'fIronSightsDOFMinMult''
namespace f4m_142b98630 {
// src: PC_PDB_2019 0x142a1fb30: fIronSightsDOFMinMult. One definition, two functions: its dynamic initializer 0x142a1fb30 and its atexit
// destructor 0x142b98630.
SettingT<GameSettingCollection> fIronSightsDOFMinMult("fIronSightsDOFMinMult", 0.125f);
}   // namespace f4m_142b98630

// @f4 0x142b98660
// `dynamic atexit destructor for 'fIronSightsDOFRange''
namespace f4m_142b98670 {
// src: PC_PDB_2019 0x142a1fba0: fIronSightsDOFRange. One definition, two functions: its dynamic initializer 0x142a1fba0 and its atexit
// destructor 0x142b98670.
SettingT<GameSettingCollection> fIronSightsDOFRange("fIronSightsDOFRange", 1200.0f);
}   // namespace f4m_142b98670

// @f4 0x142b986a0
// `dynamic atexit destructor for 'fIronSightsDOFRateOfChange''
namespace f4m_142b986b0 {
// src: PC_PDB_2019 0x142a1fc10: fIronSightsDOFRateOfChange. One definition, two functions: its dynamic initializer 0x142a1fc10 and its atexit
// destructor 0x142b986b0.
SettingT<GameSettingCollection> fIronSightsDOFRateOfChange("fIronSightsDOFRateOfChange", 7000.0f);
}   // namespace f4m_142b986b0

// @f4 0x142b986e0
// `dynamic atexit destructor for 'fIronSightsDOFStrength''
namespace f4m_142b986f0 {
// src: PC_PDB_2019 0x142a1fc80: fIronSightsDOFStrength. One definition, two functions: its dynamic initializer 0x142a1fc80 and its atexit
// destructor 0x142b986f0.
SettingT<GameSettingCollection> fIronSightsDOFStrength("fIronSightsDOFStrength", 0.5f);
}   // namespace f4m_142b986f0

// @f4 0x142b98720
// `dynamic atexit destructor for 'fIronSightsGunMotionBlur''
namespace f4m_142b98730 {
// src: PC_PDB_2019 0x142a1fcf0: fIronSightsGunMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fcf0 and its atexit
// destructor 0x142b98730.
SettingT<GameSettingCollection> fIronSightsGunMotionBlur("fIronSightsGunMotionBlur", 0.1f);
}   // namespace f4m_142b98730

// @f4 0x142b98760
// `dynamic atexit destructor for 'fIronSightsMotionBlur''
namespace f4m_142b98770 {
// src: PC_PDB_2019 0x142a1fd60: fIronSightsMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fd60 and its atexit
// destructor 0x142b98770.
SettingT<GameSettingCollection> fIronSightsMotionBlur("fIronSightsMotionBlur", 0.15f);
}   // namespace f4m_142b98770

// @f4 0x142b987a0
// `dynamic atexit destructor for 'fKillCamBaseOdds''
namespace f4m_142b987b0 {
// src: PC_PDB_2019 0x142a1fdd0: fKillCamBaseOdds. One definition, two functions: its dynamic initializer 0x142a1fdd0 and its atexit
// destructor 0x142b987b0.
SettingT<GameSettingCollection> fKillCamBaseOdds("fKillCamBaseOdds", 0.1f);
}   // namespace f4m_142b987b0

// @f4 0x142b987e0
// `dynamic atexit destructor for 'fKillCamLevelBias''
namespace f4m_142b987f0 {
// src: PC_PDB_2019 0x142a1fe40: fKillCamLevelBias. One definition, two functions: its dynamic initializer 0x142a1fe40 and its atexit
// destructor 0x142b987f0.
SettingT<GameSettingCollection> fKillCamLevelBias("fKillCamLevelBias", 0.01f);
}   // namespace f4m_142b987f0

// @f4 0x142b98820
// `dynamic atexit destructor for 'fKillCamLevelFactor''
namespace f4m_142b98830 {
// src: PC_PDB_2019 0x142a1feb0: fKillCamLevelFactor. One definition, two functions: its dynamic initializer 0x142a1feb0 and its atexit
// destructor 0x142b98830.
SettingT<GameSettingCollection> fKillCamLevelFactor("fKillCamLevelFactor", 0.5f);
}   // namespace f4m_142b98830

// @f4 0x142b98860
// `dynamic atexit destructor for 'fKillCamLevelMaxBias''
namespace f4m_142b98870 {
// src: PC_PDB_2019 0x142a1ff20: fKillCamLevelMaxBias. One definition, two functions: its dynamic initializer 0x142a1ff20 and its atexit
// destructor 0x142b98870.
SettingT<GameSettingCollection> fKillCamLevelMaxBias("fKillCamLevelMaxBias", 0.1f);
}   // namespace f4m_142b98870

// @f4 0x142b988a0
// `dynamic atexit destructor for 'fKillMoveMaxDuration''
namespace f4m_142b988b0 {
// src: PC_PDB_2019 0x142a1ff90: fKillMoveMaxDuration. One definition, two functions: its dynamic initializer 0x142a1ff90 and its atexit
// destructor 0x142b988b0.
SettingT<GameSettingCollection> fKillMoveMaxDuration("fKillMoveMaxDuration", 10.0f);
}   // namespace f4m_142b988b0

// @f4 0x142b988e0
// `dynamic atexit destructor for 'fKnockbackAgilBase''
namespace f4m_142b988f0 {
// src: PC_PDB_2019 0x142a20000: fKnockbackAgilBase. One definition, two functions: its dynamic initializer 0x142a20000 and its atexit
// destructor 0x142b988f0.
SettingT<GameSettingCollection> fKnockbackAgilBase("fKnockbackAgilBase", 1.0f);
}   // namespace f4m_142b988f0

// @f4 0x142b98920
// `dynamic atexit destructor for 'fKnockbackAgilMult''
namespace f4m_142b98930 {
// src: PC_PDB_2019 0x142a20070: fKnockbackAgilMult. One definition, two functions: its dynamic initializer 0x142a20070 and its atexit
// destructor 0x142b98930.
SettingT<GameSettingCollection> fKnockbackAgilMult("fKnockbackAgilMult", -0.008f);
}   // namespace f4m_142b98930

// @f4 0x142b98960
// `dynamic atexit destructor for 'fKnockbackDamageBase''
namespace f4m_142b98970 {
// src: PC_PDB_2019 0x142a200e0: fKnockbackDamageBase. One definition, two functions: its dynamic initializer 0x142a200e0 and its atexit
// destructor 0x142b98970.
SettingT<GameSettingCollection> fKnockbackDamageBase("fKnockbackDamageBase", 50.0f);
}   // namespace f4m_142b98970

// @f4 0x142b989a0
// `dynamic atexit destructor for 'fKnockbackDamageMult''
namespace f4m_142b989b0 {
// src: PC_PDB_2019 0x142a20150: fKnockbackDamageMult. One definition, two functions: its dynamic initializer 0x142a20150 and its atexit
// destructor 0x142b989b0.
SettingT<GameSettingCollection> fKnockbackDamageMult("fKnockbackDamageMult", 10.0f);
}   // namespace f4m_142b989b0

// @f4 0x142b989e0
// `dynamic atexit destructor for 'fKnockbackForceMax''
namespace f4m_142b989f0 {
// src: PC_PDB_2019 0x142a201c0: fKnockbackForceMax. One definition, two functions: its dynamic initializer 0x142a201c0 and its atexit
// destructor 0x142b989f0.
SettingT<GameSettingCollection> fKnockbackForceMax("fKnockbackForceMax", 512.0f);
}   // namespace f4m_142b989f0

// @f4 0x142b98a20
// `dynamic atexit destructor for 'fKnockbackTime''
namespace f4m_142b98a30 {
// src: PC_PDB_2019 0x142a20230: fKnockbackTime. One definition, two functions: its dynamic initializer 0x142a20230 and its atexit
// destructor 0x142b98a30.
SettingT<GameSettingCollection> fKnockbackTime("fKnockbackTime", 1.0f);
}   // namespace f4m_142b98a30

// @f4 0x142b98a60
// `dynamic atexit destructor for 'fKnockdownAgilBase''
namespace f4m_142b98a70 {
// src: PC_PDB_2019 0x142a202a0: fKnockdownAgilBase. One definition, two functions: its dynamic initializer 0x142a202a0 and its atexit
// destructor 0x142b98a70.
SettingT<GameSettingCollection> fKnockdownAgilBase("fKnockdownAgilBase", 0.0f);
}   // namespace f4m_142b98a70

// @f4 0x142b98aa0
// `dynamic atexit destructor for 'fKnockdownAgilMult''
namespace f4m_142b98ab0 {
// src: PC_PDB_2019 0x142a20310: fKnockdownAgilMult. One definition, two functions: its dynamic initializer 0x142a20310 and its atexit
// destructor 0x142b98ab0.
SettingT<GameSettingCollection> fKnockdownAgilMult("fKnockdownAgilMult", 1.0f);
}   // namespace f4m_142b98ab0

// @f4 0x142b98ae0
// `dynamic atexit destructor for 'fKnockdownBaseHealthThreshold''
namespace f4m_142b98af0 {
// src: PC_PDB_2019 0x142a20380: fKnockdownBaseHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20380 and its atexit
// destructor 0x142b98af0.
SettingT<GameSettingCollection> fKnockdownBaseHealthThreshold("fKnockdownBaseHealthThreshold", 75.0f);
}   // namespace f4m_142b98af0

// @f4 0x142b98b20
// `dynamic atexit destructor for 'fKnockdownChance''
namespace f4m_142b98b30 {
// src: PC_PDB_2019 0x142a203f0: fKnockdownChance. One definition, two functions: its dynamic initializer 0x142a203f0 and its atexit
// destructor 0x142b98b30.
SettingT<GameSettingCollection> fKnockdownChance("fKnockdownChance", 0.25f);
}   // namespace f4m_142b98b30

// @f4 0x142b98b60
// `dynamic atexit destructor for 'fKnockdownCurrentHealthThreshold''
namespace f4m_142b98b70 {
// src: PC_PDB_2019 0x142a20460: fKnockdownCurrentHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20460 and its atexit
// destructor 0x142b98b70.
SettingT<GameSettingCollection> fKnockdownCurrentHealthThreshold("fKnockdownCurrentHealthThreshold", 25.0f);
}   // namespace f4m_142b98b70

// @f4 0x142b98ba0
// `dynamic atexit destructor for 'fKnockdownDamageBase''
namespace f4m_142b98bb0 {
// src: PC_PDB_2019 0x142a204d0: fKnockdownDamageBase. One definition, two functions: its dynamic initializer 0x142a204d0 and its atexit
// destructor 0x142b98bb0.
SettingT<GameSettingCollection> fKnockdownDamageBase("fKnockdownDamageBase", 0.0f);
}   // namespace f4m_142b98bb0

// @f4 0x142b98be0
// `dynamic atexit destructor for 'fKnockdownDamageMult''
namespace f4m_142b98bf0 {
// src: PC_PDB_2019 0x142a20540: fKnockdownDamageMult. One definition, two functions: its dynamic initializer 0x142a20540 and its atexit
// destructor 0x142b98bf0.
SettingT<GameSettingCollection> fKnockdownDamageMult("fKnockdownDamageMult", 0.3f);
}   // namespace f4m_142b98bf0

// @f4 0x142b98c20
// `dynamic atexit destructor for 'fLargeProjectilePickBufferSize''
namespace f4m_142b98c30 {
// src: PC_PDB_2019 0x142a205b0: fLargeProjectilePickBufferSize. One definition, two functions: its dynamic initializer 0x142a205b0 and its atexit
// destructor 0x142b98c30.
SettingT<GameSettingCollection> fLargeProjectilePickBufferSize("fLargeProjectilePickBufferSize", 4.0f);
}   // namespace f4m_142b98c30

// @f4 0x142b98c60
// `dynamic atexit destructor for 'fLargeProjectileSize''
namespace f4m_142b98c70 {
// src: PC_PDB_2019 0x142a20620: fLargeProjectileSize. One definition, two functions: its dynamic initializer 0x142a20620 and its atexit
// destructor 0x142b98c70.
SettingT<GameSettingCollection> fLargeProjectileSize("fLargeProjectileSize", 5.0f);
}   // namespace f4m_142b98c70

// @f4 0x142b98ca0
// `dynamic atexit destructor for 'fLimbArmorBase''
namespace f4m_142b98cb0 {
// src: PC_PDB_2019 0x142a20690: fLimbArmorBase. One definition, two functions: its dynamic initializer 0x142a20690 and its atexit
// destructor 0x142b98cb0.
SettingT<GameSettingCollection> fLimbArmorBase("fLimbArmorBase", 0.0f);
}   // namespace f4m_142b98cb0

// @f4 0x142b98ce0
// `dynamic atexit destructor for 'fLimbArmorDmgReductionExp''
namespace f4m_142b98cf0 {
// src: PC_PDB_2019 0x142a20700: fLimbArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a20700 and its atexit
// destructor 0x142b98cf0.
SettingT<GameSettingCollection> fLimbArmorDmgReductionExp("fLimbArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b98cf0

// @f4 0x142b98d20
// `dynamic atexit destructor for 'fLimbArmorFactor''
namespace f4m_142b98d30 {
// src: PC_PDB_2019 0x142a20770: fLimbArmorFactor. One definition, two functions: its dynamic initializer 0x142a20770 and its atexit
// destructor 0x142b98d30.
SettingT<GameSettingCollection> fLimbArmorFactor("fLimbArmorFactor", 1.0f);
}   // namespace f4m_142b98d30

// @f4 0x142b98d60
// `dynamic atexit destructor for 'fLimbDamageBase''
namespace f4m_142b98d70 {
// src: PC_PDB_2019 0x142a207e0: fLimbDamageBase. One definition, two functions: its dynamic initializer 0x142a207e0 and its atexit
// destructor 0x142b98d70.
SettingT<GameSettingCollection> fLimbDamageBase("fLimbDamageBase", 0.0f);
}   // namespace f4m_142b98d70

// @f4 0x142b98da0
// `dynamic atexit destructor for 'fLimbDamageFactor''
namespace f4m_142b98db0 {
// src: PC_PDB_2019 0x142a20850: fLimbDamageFactor. One definition, two functions: its dynamic initializer 0x142a20850 and its atexit
// destructor 0x142b98db0.
SettingT<GameSettingCollection> fLimbDamageFactor("fLimbDamageFactor", 0.25f);
}   // namespace f4m_142b98db0

// @f4 0x142b98de0
// `dynamic atexit destructor for 'fLimbMaxDamageReduction''
namespace f4m_142b98df0 {
// src: PC_PDB_2019 0x142a208c0: fLimbMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a208c0 and its atexit
// destructor 0x142b98df0.
SettingT<GameSettingCollection> fLimbMaxDamageReduction("fLimbMaxDamageReduction", 0.85f);
}   // namespace f4m_142b98df0

// @f4 0x142b98e20
// `dynamic atexit destructor for 'fLimbMinDamageReduction''
namespace f4m_142b98e30 {
// src: PC_PDB_2019 0x142a20930: fLimbMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a20930 and its atexit
// destructor 0x142b98e30.
SettingT<GameSettingCollection> fLimbMinDamageReduction("fLimbMinDamageReduction", 0.01f);
}   // namespace f4m_142b98e30

// @f4 0x142b98e60
// `dynamic atexit destructor for 'fMeleeMovementRestrictionsUpdateTime''
namespace f4m_142b98e70 {
// src: PC_PDB_2019 0x142a209e0: fMeleeMovementRestrictionsUpdateTime. One definition, two functions: its dynamic initializer 0x142a209e0 and its atexit
// destructor 0x142b98e70.
SettingT<GameSettingCollection> fMeleeMovementRestrictionsUpdateTime("fMeleeMovementRestrictionsUpdateTime", 1.0f);
}   // namespace f4m_142b98e70

// @f4 0x142b98ea0
// `dynamic atexit destructor for 'fMeleeSweepViewAngleMult''
namespace f4m_142b98eb0 {
// src: PC_PDB_2019 0x142a20a50: fMeleeSweepViewAngleMult. One definition, two functions: its dynamic initializer 0x142a20a50 and its atexit
// destructor 0x142b98eb0.
SettingT<GameSettingCollection> fMeleeSweepViewAngleMult("fMeleeSweepViewAngleMult", 2.0f);
}   // namespace f4m_142b98eb0

// @f4 0x142b98ee0
// `dynamic atexit destructor for 'fMineAgeMax''
namespace f4m_142b98ef0 {
// src: PC_PDB_2019 0x142a20ac0: fMineAgeMax. One definition, two functions: its dynamic initializer 0x142a20ac0 and its atexit
// destructor 0x142b98ef0.
SettingT<GameSettingCollection> fMineAgeMax("fMineAgeMax", 0.0f);
}   // namespace f4m_142b98ef0

// @f4 0x142b98f20
// `dynamic atexit destructor for 'fMineAngularDamping''
namespace f4m_142b98f30 {
// src: PC_PDB_2019 0x142a20b30: fMineAngularDamping. One definition, two functions: its dynamic initializer 0x142a20b30 and its atexit
// destructor 0x142b98f30.
SettingT<GameSettingCollection> fMineAngularDamping("fMineAngularDamping", 10.0f);
}   // namespace f4m_142b98f30

// @f4 0x142b98f60
// `dynamic atexit destructor for 'fMineExteriorRadiusMult''
namespace f4m_142b98f70 {
// src: PC_PDB_2019 0x142a20ba0: fMineExteriorRadiusMult. One definition, two functions: its dynamic initializer 0x142a20ba0 and its atexit
// destructor 0x142b98f70.
SettingT<GameSettingCollection> fMineExteriorRadiusMult("fMineExteriorRadiusMult", 1.0f);
}   // namespace f4m_142b98f70

// @f4 0x142b98fa0
// `dynamic atexit destructor for 'fMineLinearDamping''
namespace f4m_142b98fb0 {
// src: PC_PDB_2019 0x142a20c10: fMineLinearDamping. One definition, two functions: its dynamic initializer 0x142a20c10 and its atexit
// destructor 0x142b98fb0.
SettingT<GameSettingCollection> fMineLinearDamping("fMineLinearDamping", 0.75f);
}   // namespace f4m_142b98fb0

// @f4 0x142b98fe0
// `dynamic atexit destructor for 'fMinesBlinkFast''
namespace f4m_142b98ff0 {
// src: PC_PDB_2019 0x142a20c80: fMinesBlinkFast. One definition, two functions: its dynamic initializer 0x142a20c80 and its atexit
// destructor 0x142b98ff0.
SettingT<GameSettingCollection> fMinesBlinkFast("fMinesBlinkFast", 0.1f);
}   // namespace f4m_142b98ff0

// @f4 0x142b99020
// `dynamic atexit destructor for 'fMinesBlinkMax''
namespace f4m_142b99030 {
// src: PC_PDB_2019 0x142a20cf0: fMinesBlinkMax. One definition, two functions: its dynamic initializer 0x142a20cf0 and its atexit
// destructor 0x142b99030.
SettingT<GameSettingCollection> fMinesBlinkMax("fMinesBlinkMax", 2.0f);
}   // namespace f4m_142b99030

// @f4 0x142b99060
// `dynamic atexit destructor for 'fMinesBlinkSlow''
namespace f4m_142b99070 {
// src: PC_PDB_2019 0x142a20d60: fMinesBlinkSlow. One definition, two functions: its dynamic initializer 0x142a20d60 and its atexit
// destructor 0x142b99070.
SettingT<GameSettingCollection> fMinesBlinkSlow("fMinesBlinkSlow", 0.25f);
}   // namespace f4m_142b99070

// @f4 0x142b990a0
// `dynamic atexit destructor for 'fMinesDelayMin''
namespace f4m_142b990b0 {
// src: PC_PDB_2019 0x142a20dd0: fMinesDelayMin. One definition, two functions: its dynamic initializer 0x142a20dd0 and its atexit
// destructor 0x142b990b0.
SettingT<GameSettingCollection> fMinesDelayMin("fMinesDelayMin", 0.1f);
}   // namespace f4m_142b990b0

// @f4 0x142b990e0
// `dynamic atexit destructor for 'fMissileIgnoreNearCollisionDist''
namespace f4m_142b990f0 {
// src: PC_PDB_2019 0x142a20e40: fMissileIgnoreNearCollisionDist. One definition, two functions: its dynamic initializer 0x142a20e40 and its atexit
// destructor 0x142b990f0.
SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist("fMissileIgnoreNearCollisionDist", 300.0f);
}   // namespace f4m_142b990f0

// @f4 0x142b99120
// `dynamic atexit destructor for 'fMissileSeekStrength''
namespace f4m_142b99130 {
// src: PC_PDB_2019 0x142a20eb0: fMissileSeekStrength. One definition, two functions: its dynamic initializer 0x142a20eb0 and its atexit
// destructor 0x142b99130.
SettingT<GameSettingCollection> fMissileSeekStrength("fMissileSeekStrength", 0.00084f);
}   // namespace f4m_142b99130

// @f4 0x142b99160
// `dynamic atexit destructor for 'fMotionBlur''
namespace f4m_142b99170 {
// src: PC_PDB_2019 0x142a20f20: fMotionBlur. One definition, two functions: its dynamic initializer 0x142a20f20 and its atexit
// destructor 0x142b99170.
SettingT<GameSettingCollection> fMotionBlur("fMotionBlur", 0.0f);
}   // namespace f4m_142b99170

// @f4 0x142b991a0
// `dynamic atexit destructor for 'fMovementNearTargetAvoidCost''
namespace f4m_142b991b0 {
// src: PC_PDB_2019 0x142a20f90: fMovementNearTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a20f90 and its atexit
// destructor 0x142b991b0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidCost("fMovementNearTargetAvoidCost", 25.0f);
}   // namespace f4m_142b991b0

// @f4 0x142b991e0
// `dynamic atexit destructor for 'fMovementNearTargetAvoidRadius''
namespace f4m_142b991f0 {
// src: PC_PDB_2019 0x142a21000: fMovementNearTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a21000 and its atexit
// destructor 0x142b991f0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidRadius("fMovementNearTargetAvoidRadius", 64.0f);
}   // namespace f4m_142b991f0

// @f4 0x142b99220
// `dynamic atexit destructor for 'fMovementTargetAvoidCost''
namespace f4m_142b99230 {
// src: PC_PDB_2019 0x142a21070: fMovementTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a21070 and its atexit
// destructor 0x142b99230.
SettingT<GameSettingCollection> fMovementTargetAvoidCost("fMovementTargetAvoidCost", 25.0f);
}   // namespace f4m_142b99230

// @f4 0x142b99260
// `dynamic atexit destructor for 'fMovementTargetAvoidRadius''
namespace f4m_142b99270 {
// src: PC_PDB_2019 0x142a210e0: fMovementTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a210e0 and its atexit
// destructor 0x142b99270.
SettingT<GameSettingCollection> fMovementTargetAvoidRadius("fMovementTargetAvoidRadius", 512.0f);
}   // namespace f4m_142b99270

// @f4 0x142b992a0
// `dynamic atexit destructor for 'fMovementTargetAvoidRadiusMult''
namespace f4m_142b992b0 {
// src: PC_PDB_2019 0x142a21150: fMovementTargetAvoidRadiusMult. One definition, two functions: its dynamic initializer 0x142a21150 and its atexit
// destructor 0x142b992b0.
SettingT<GameSettingCollection> fMovementTargetAvoidRadiusMult("fMovementTargetAvoidRadiusMult", 1.25f);
}   // namespace f4m_142b992b0

// @f4 0x142b992e0
// `dynamic atexit destructor for 'fObjectMotionBlur''
namespace f4m_142b992f0 {
// src: PC_PDB_2019 0x142a211c0: fObjectMotionBlur. One definition, two functions: its dynamic initializer 0x142a211c0 and its atexit
// destructor 0x142b992f0.
SettingT<GameSettingCollection> fObjectMotionBlur("fObjectMotionBlur", 100.0f);
}   // namespace f4m_142b992f0

// @f4 0x142b99320
// `dynamic atexit destructor for 'fPerkGrenadeTrajectoryAimDistance''
namespace f4m_142b99330 {
// src: PC_PDB_2019 0x142a21230: fPerkGrenadeTrajectoryAimDistance. One definition, two functions: its dynamic initializer 0x142a21230 and its atexit
// destructor 0x142b99330.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryAimDistance("fPerkGrenadeTrajectoryAimDistance", 8192.0f);
}   // namespace f4m_142b99330

// @f4 0x142b99360
// `dynamic atexit destructor for 'fPerkGrenadeTrajectorySplineSegmentLength''
namespace f4m_142b99370 {
// src: PC_PDB_2019 0x142a212a0: fPerkGrenadeTrajectorySplineSegmentLength. One definition, two functions: its dynamic initializer 0x142a212a0 and its atexit
// destructor 0x142b99370.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLength("fPerkGrenadeTrajectorySplineSegmentLength", 1.0f);
}   // namespace f4m_142b99370

// @f4 0x142b993a0
// `dynamic atexit destructor for 'fPerkGrenadeTrajectorySplineSegmentLengthMult''
namespace f4m_142b993b0 {
// src: PC_PDB_2019 0x142a21310: fPerkGrenadeTrajectorySplineSegmentLengthMult. One definition, two functions: its dynamic initializer 0x142a21310 and its atexit
// destructor 0x142b993b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLengthMult("fPerkGrenadeTrajectorySplineSegmentLengthMult", 1.1f);
}   // namespace f4m_142b993b0

// @f4 0x142b993e0
// `dynamic atexit destructor for 'fPerkGrenadeTrajectorySplineThickness''
namespace f4m_142b993f0 {
// src: PC_PDB_2019 0x142a21380: fPerkGrenadeTrajectorySplineThickness. One definition, two functions: its dynamic initializer 0x142a21380 and its atexit
// destructor 0x142b993f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineThickness("fPerkGrenadeTrajectorySplineThickness", 2.0f);
}   // namespace f4m_142b993f0

// @f4 0x142b99420
// `dynamic atexit destructor for 'fPerkGrenadeTrajectoryStartHeightOffset''
namespace f4m_142b99430 {
// src: PC_PDB_2019 0x142a213f0: fPerkGrenadeTrajectoryStartHeightOffset. One definition, two functions: its dynamic initializer 0x142a213f0 and its atexit
// destructor 0x142b99430.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartHeightOffset("fPerkGrenadeTrajectoryStartHeightOffset", -65536.0f);
}   // namespace f4m_142b99430

// @f4 0x142b99460
// `dynamic atexit destructor for 'fPerkGrenadeTrajectoryStartOffsetX''
namespace f4m_142b99470 {
// src: PC_PDB_2019 0x142a21460: fPerkGrenadeTrajectoryStartOffsetX. One definition, two functions: its dynamic initializer 0x142a21460 and its atexit
// destructor 0x142b99470.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetX("fPerkGrenadeTrajectoryStartOffsetX", -44.0f);
}   // namespace f4m_142b99470

// @f4 0x142b994a0
// `dynamic atexit destructor for 'fPerkGrenadeTrajectoryStartOffsetY''
namespace f4m_142b994b0 {
// src: PC_PDB_2019 0x142a214d0: fPerkGrenadeTrajectoryStartOffsetY. One definition, two functions: its dynamic initializer 0x142a214d0 and its atexit
// destructor 0x142b994b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetY("fPerkGrenadeTrajectoryStartOffsetY", 12.0f);
}   // namespace f4m_142b994b0

// @f4 0x142b994e0
// `dynamic atexit destructor for 'fPerkGrenadeTrajectoryStartOffsetZ''
namespace f4m_142b994f0 {
// src: PC_PDB_2019 0x142a21540: fPerkGrenadeTrajectoryStartOffsetZ. One definition, two functions: its dynamic initializer 0x142a21540 and its atexit
// destructor 0x142b994f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetZ("fPerkGrenadeTrajectoryStartOffsetZ", -16.0f);
}   // namespace f4m_142b994f0

// @f4 0x142b99520
// `dynamic atexit destructor for 'fPerkGrenadeTrajectoryStartTangentEndLength''
namespace f4m_142b99530 {
// src: PC_PDB_2019 0x142a215b0: fPerkGrenadeTrajectoryStartTangentEndLength. One definition, two functions: its dynamic initializer 0x142a215b0 and its atexit
// destructor 0x142b99530.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentEndLength("fPerkGrenadeTrajectoryStartTangentEndLength", 50.0f);
}   // namespace f4m_142b99530

// @f4 0x142b99560
// `dynamic atexit destructor for 'fPerkGrenadeTrajectoryStartTangentStartLength''
namespace f4m_142b99570 {
// src: PC_PDB_2019 0x142a21620: fPerkGrenadeTrajectoryStartTangentStartLength. One definition, two functions: its dynamic initializer 0x142a21620 and its atexit
// destructor 0x142b99570.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentStartLength("fPerkGrenadeTrajectoryStartTangentStartLength", 30.0f);
}   // namespace f4m_142b99570

// @f4 0x142b995a0
// `dynamic atexit destructor for 'fPerkLightArmorMasterRatingMult''
namespace f4m_142b995b0 {
// src: PC_PDB_2019 0x142a21690: fPerkLightArmorMasterRatingMult. One definition, two functions: its dynamic initializer 0x142a21690 and its atexit
// destructor 0x142b995b0.
SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult("fPerkLightArmorMasterRatingMult", 1.5f);
}   // namespace f4m_142b995b0

// @f4 0x142b995e0
// `dynamic atexit destructor for 'fPhysicalArmorBase''
namespace f4m_142b995f0 {
// src: PC_PDB_2019 0x142a21700: fPhysicalArmorBase. One definition, two functions: its dynamic initializer 0x142a21700 and its atexit
// destructor 0x142b995f0.
SettingT<GameSettingCollection> fPhysicalArmorBase("fPhysicalArmorBase", 0.0f);
}   // namespace f4m_142b995f0

// @f4 0x142b99620
// `dynamic atexit destructor for 'fPhysicalArmorDmgReductionExp''
namespace f4m_142b99630 {
// src: PC_PDB_2019 0x142a21770: fPhysicalArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a21770 and its atexit
// destructor 0x142b99630.
SettingT<GameSettingCollection> fPhysicalArmorDmgReductionExp("fPhysicalArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b99630

// @f4 0x142b99660
// `dynamic atexit destructor for 'fPhysicalArmorFactor''
namespace f4m_142b99670 {
// src: PC_PDB_2019 0x142a217e0: fPhysicalArmorFactor. One definition, two functions: its dynamic initializer 0x142a217e0 and its atexit
// destructor 0x142b99670.
SettingT<GameSettingCollection> fPhysicalArmorFactor("fPhysicalArmorFactor", 1.0f);
}   // namespace f4m_142b99670

// @f4 0x142b996a0
// `dynamic atexit destructor for 'fPhysicalDamageBase''
namespace f4m_142b996b0 {
// src: PC_PDB_2019 0x142a21850: fPhysicalDamageBase. One definition, two functions: its dynamic initializer 0x142a21850 and its atexit
// destructor 0x142b996b0.
SettingT<GameSettingCollection> fPhysicalDamageBase("fPhysicalDamageBase", 0.0f);
}   // namespace f4m_142b996b0

// @f4 0x142b996e0
// `dynamic atexit destructor for 'fPhysicalDamageFactor''
namespace f4m_142b996f0 {
// src: PC_PDB_2019 0x142a218c0: fPhysicalDamageFactor. One definition, two functions: its dynamic initializer 0x142a218c0 and its atexit
// destructor 0x142b996f0.
SettingT<GameSettingCollection> fPhysicalDamageFactor("fPhysicalDamageFactor", 1.0f);
}   // namespace f4m_142b996f0

// @f4 0x142b99720
// `dynamic atexit destructor for 'fPhysicalMaxDamageReduction''
namespace f4m_142b99730 {
// src: PC_PDB_2019 0x142a21930: fPhysicalMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a21930 and its atexit
// destructor 0x142b99730.
SettingT<GameSettingCollection> fPhysicalMaxDamageReduction("fPhysicalMaxDamageReduction", 0.85f);
}   // namespace f4m_142b99730

// @f4 0x142b99760
// `dynamic atexit destructor for 'fPhysicalMinDamageReduction''
namespace f4m_142b99770 {
// src: PC_PDB_2019 0x142a219a0: fPhysicalMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a219a0 and its atexit
// destructor 0x142b99770.
SettingT<GameSettingCollection> fPhysicalMinDamageReduction("fPhysicalMinDamageReduction", 0.01f);
}   // namespace f4m_142b99770

// @f4 0x142b997a0
// `dynamic atexit destructor for 'fPhysicsDamage1Damage''
namespace f4m_142b997b0 {
// src: PC_PDB_2019 0x142a21a10: fPhysicsDamage1Damage. One definition, two functions: its dynamic initializer 0x142a21a10 and its atexit
// destructor 0x142b997b0.
SettingT<GameSettingCollection> fPhysicsDamage1Damage("fPhysicsDamage1Damage", 1.0f);
}   // namespace f4m_142b997b0

// @f4 0x142b997e0
// `dynamic atexit destructor for 'fPhysicsDamage1Mass''
namespace f4m_142b997f0 {
// src: PC_PDB_2019 0x142a21a80: fPhysicsDamage1Mass. One definition, two functions: its dynamic initializer 0x142a21a80 and its atexit
// destructor 0x142b997f0.
SettingT<GameSettingCollection> fPhysicsDamage1Mass("fPhysicsDamage1Mass", 10.0f);
}   // namespace f4m_142b997f0

// @f4 0x142b99820
// `dynamic atexit destructor for 'fPhysicsDamage2Damage''
namespace f4m_142b99830 {
// src: PC_PDB_2019 0x142a21af0: fPhysicsDamage2Damage. One definition, two functions: its dynamic initializer 0x142a21af0 and its atexit
// destructor 0x142b99830.
SettingT<GameSettingCollection> fPhysicsDamage2Damage("fPhysicsDamage2Damage", 5.0f);
}   // namespace f4m_142b99830

// @f4 0x142b99860
// `dynamic atexit destructor for 'fPhysicsDamage2Mass''
namespace f4m_142b99870 {
// src: PC_PDB_2019 0x142a21b60: fPhysicsDamage2Mass. One definition, two functions: its dynamic initializer 0x142a21b60 and its atexit
// destructor 0x142b99870.
SettingT<GameSettingCollection> fPhysicsDamage2Mass("fPhysicsDamage2Mass", 50.0f);
}   // namespace f4m_142b99870

// @f4 0x142b998a0
// `dynamic atexit destructor for 'fPhysicsDamage3Damage''
namespace f4m_142b998b0 {
// src: PC_PDB_2019 0x142a21bd0: fPhysicsDamage3Damage. One definition, two functions: its dynamic initializer 0x142a21bd0 and its atexit
// destructor 0x142b998b0.
SettingT<GameSettingCollection> fPhysicsDamage3Damage("fPhysicsDamage3Damage", 10.0f);
}   // namespace f4m_142b998b0

// @f4 0x142b998e0
// `dynamic atexit destructor for 'fPhysicsDamage3Mass''
namespace f4m_142b998f0 {
// src: PC_PDB_2019 0x142a21c40: fPhysicsDamage3Mass. One definition, two functions: its dynamic initializer 0x142a21c40 and its atexit
// destructor 0x142b998f0.
SettingT<GameSettingCollection> fPhysicsDamage3Mass("fPhysicsDamage3Mass", 100.0f);
}   // namespace f4m_142b998f0

// @f4 0x142b99920
// `dynamic atexit destructor for 'fPhysicsDamageSpeedBase''
namespace f4m_142b99930 {
// src: PC_PDB_2019 0x142a21cb0: fPhysicsDamageSpeedBase. One definition, two functions: its dynamic initializer 0x142a21cb0 and its atexit
// destructor 0x142b99930.
SettingT<GameSettingCollection> fPhysicsDamageSpeedBase("fPhysicsDamageSpeedBase", 1.0f);
}   // namespace f4m_142b99930

// @f4 0x142b99960
// `dynamic atexit destructor for 'fPhysicsDamageSpeedMin''
namespace f4m_142b99970 {
// src: PC_PDB_2019 0x142a21d20: fPhysicsDamageSpeedMin. One definition, two functions: its dynamic initializer 0x142a21d20 and its atexit
// destructor 0x142b99970.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMin("fPhysicsDamageSpeedMin", 500.0f);
}   // namespace f4m_142b99970

// @f4 0x142b999a0
// `dynamic atexit destructor for 'fPhysicsDamageSpeedMult''
namespace f4m_142b999b0 {
// src: PC_PDB_2019 0x142a21d90: fPhysicsDamageSpeedMult. One definition, two functions: its dynamic initializer 0x142a21d90 and its atexit
// destructor 0x142b999b0.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMult("fPhysicsDamageSpeedMult", 0.0001f);
}   // namespace f4m_142b999b0

// @f4 0x142b999e0
// `dynamic atexit destructor for 'fPickupItemDistanceFudge''
namespace f4m_142b999f0 {
// src: PC_PDB_2019 0x142a21e00: fPickupItemDistanceFudge. One definition, two functions: its dynamic initializer 0x142a21e00 and its atexit
// destructor 0x142b999f0.
SettingT<GameSettingCollection> fPickupItemDistanceFudge("fPickupItemDistanceFudge", 32.0f);
}   // namespace f4m_142b999f0

// @f4 0x142b99a20
// `dynamic atexit destructor for 'fPickupWeaponDisarmedDistanceMult''
namespace f4m_142b99a30 {
// src: PC_PDB_2019 0x142a21e70: fPickupWeaponDisarmedDistanceMult. One definition, two functions: its dynamic initializer 0x142a21e70 and its atexit
// destructor 0x142b99a30.
SettingT<GameSettingCollection> fPickupWeaponDisarmedDistanceMult("fDisarmedPickupWeaponDistanceMult", 2.0f);
}   // namespace f4m_142b99a30

// @f4 0x142b99a60
// `dynamic atexit destructor for 'fPickupWeaponDistanceMinMaxDPSMult''
namespace f4m_142b99a70 {
// src: PC_PDB_2019 0x142a21ee0: fPickupWeaponDistanceMinMaxDPSMult. One definition, two functions: its dynamic initializer 0x142a21ee0 and its atexit
// destructor 0x142b99a70.
SettingT<GameSettingCollection> fPickupWeaponDistanceMinMaxDPSMult("fPickupWeaponDistanceMinMaxDPSMult", 5.0f);
}   // namespace f4m_142b99a70

// @f4 0x142b99aa0
// `dynamic atexit destructor for 'fPickupWeaponMeleeDistanceMax''
namespace f4m_142b99ab0 {
// src: PC_PDB_2019 0x142a21f50: fPickupWeaponMeleeDistanceMax. One definition, two functions: its dynamic initializer 0x142a21f50 and its atexit
// destructor 0x142b99ab0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMax("fPickupWeaponMeleeDistanceMax", 1024.0f);
}   // namespace f4m_142b99ab0

// @f4 0x142b99ae0
// `dynamic atexit destructor for 'fPickupWeaponMeleeDistanceMin''
namespace f4m_142b99af0 {
// src: PC_PDB_2019 0x142a21fc0: fPickupWeaponMeleeDistanceMin. One definition, two functions: its dynamic initializer 0x142a21fc0 and its atexit
// destructor 0x142b99af0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMin("fPickupWeaponMeleeDistanceMin", 256.0f);
}   // namespace f4m_142b99af0

// @f4 0x142b99b20
// `dynamic atexit destructor for 'fPickupWeaponMeleeWeaponDPSMult''
namespace f4m_142b99b30 {
// src: PC_PDB_2019 0x142a22030: fPickupWeaponMeleeWeaponDPSMult. One definition, two functions: its dynamic initializer 0x142a22030 and its atexit
// destructor 0x142b99b30.
SettingT<GameSettingCollection> fPickupWeaponMeleeWeaponDPSMult("fPickupWeaponMeleeWeaponDPSMult", 0.5f);
}   // namespace f4m_142b99b30

// @f4 0x142b99b60
// `dynamic atexit destructor for 'fPickupWeaponMinDPSImprovementPercent''
namespace f4m_142b99b70 {
// src: PC_PDB_2019 0x142a220a0: fPickupWeaponMinDPSImprovementPercent. One definition, two functions: its dynamic initializer 0x142a220a0 and its atexit
// destructor 0x142b99b70.
SettingT<GameSettingCollection> fPickupWeaponMinDPSImprovementPercent("fPickupWeaponMinDPSImprovementPercent", 0.5f);
}   // namespace f4m_142b99b70

// @f4 0x142b99ba0
// `dynamic atexit destructor for 'fPickupWeaponRangedDistanceMax''
namespace f4m_142b99bb0 {
// src: PC_PDB_2019 0x142a22110: fPickupWeaponRangedDistanceMax. One definition, two functions: its dynamic initializer 0x142a22110 and its atexit
// destructor 0x142b99bb0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMax("fPickupWeaponRangedDistanceMax", 2048.0f);
}   // namespace f4m_142b99bb0

// @f4 0x142b99be0
// `dynamic atexit destructor for 'fPickupWeaponRangedDistanceMin''
namespace f4m_142b99bf0 {
// src: PC_PDB_2019 0x142a22180: fPickupWeaponRangedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22180 and its atexit
// destructor 0x142b99bf0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMin("fPickupWeaponRangedDistanceMin", 512.0f);
}   // namespace f4m_142b99bf0

// @f4 0x142b99c20
// `dynamic atexit destructor for 'fPickupWeaponRangedMeleeDPSRatioThreshold''
namespace f4m_142b99c30 {
// src: PC_PDB_2019 0x142a221f0: fPickupWeaponRangedMeleeDPSRatioThreshold. One definition, two functions: its dynamic initializer 0x142a221f0 and its atexit
// destructor 0x142b99c30.
SettingT<GameSettingCollection> fPickupWeaponRangedMeleeDPSRatioThreshold("fPickupWeaponRangedMeleeDPSRatioThreshold", 0.5f);
}   // namespace f4m_142b99c30

// @f4 0x142b99c60
// `dynamic atexit destructor for 'fPickupWeaponTargetUnreachableDistanceMult''
namespace f4m_142b99c70 {
// src: PC_PDB_2019 0x142a22260: fPickupWeaponTargetUnreachableDistanceMult. One definition, two functions: its dynamic initializer 0x142a22260 and its atexit
// destructor 0x142b99c70.
SettingT<GameSettingCollection> fPickupWeaponTargetUnreachableDistanceMult("fPickupWeaponTargetUnreachableDistanceMult", 4.0f);
}   // namespace f4m_142b99c70

// @f4 0x142b99ca0
// `dynamic atexit destructor for 'fPickupWeaponUnarmedDistanceMax''
namespace f4m_142b99cb0 {
// src: PC_PDB_2019 0x142a222d0: fPickupWeaponUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x142a222d0 and its atexit
// destructor 0x142b99cb0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMax("fPickupWeaponUnarmedDistanceMax", 2048.0f);
}   // namespace f4m_142b99cb0

// @f4 0x142b99ce0
// `dynamic atexit destructor for 'fPickupWeaponUnarmedDistanceMin''
namespace f4m_142b99cf0 {
// src: PC_PDB_2019 0x142a22340: fPickupWeaponUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22340 and its atexit
// destructor 0x142b99cf0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMin("fPickupWeaponUnarmedDistanceMin", 256.0f);
}   // namespace f4m_142b99cf0

// @f4 0x142b99d20
// `dynamic atexit destructor for 'fPlayerCoverGunBlockedDistance''
namespace f4m_142b99d30 {
// src: PC_PDB_2019 0x142a223b0: fPlayerCoverGunBlockedDistance. One definition, two functions: its dynamic initializer 0x142a223b0 and its atexit
// destructor 0x142b99d30.
SettingT<GameSettingCollection> fPlayerCoverGunBlockedDistance("fPlayerCoverGunBlockedDistance", 96.0f);
}   // namespace f4m_142b99d30

// @f4 0x142b99d60
// `dynamic atexit destructor for 'fPlayerCoverGunDownDelayTime''
namespace f4m_142b99d70 {
// src: PC_PDB_2019 0x142a22420: fPlayerCoverGunDownDelayTime. One definition, two functions: its dynamic initializer 0x142a22420 and its atexit
// destructor 0x142b99d70.
SettingT<GameSettingCollection> fPlayerCoverGunDownDelayTime("fPlayerCoverGunDownDelayTime", 0.25f);
}   // namespace f4m_142b99d70

// @f4 0x142b99da0
// `dynamic atexit destructor for 'fPlayerCoverGunUpDelayTime''
namespace f4m_142b99db0 {
// src: PC_PDB_2019 0x142a22490: fPlayerCoverGunUpDelayTime. One definition, two functions: its dynamic initializer 0x142a22490 and its atexit
// destructor 0x142b99db0.
SettingT<GameSettingCollection> fPlayerCoverGunUpDelayTime("fPlayerCoverGunUpDelayTime", 0.1f);
}   // namespace f4m_142b99db0

// @f4 0x142b99de0
// `dynamic atexit destructor for 'fPlayerCoverMoveHeightCheck''
namespace f4m_142b99df0 {
// src: PC_PDB_2019 0x142a22500: fPlayerCoverMoveHeightCheck. One definition, two functions: its dynamic initializer 0x142a22500 and its atexit
// destructor 0x142b99df0.
SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck("fPlayerCoverMoveHeightCheck", 32.0f);
}   // namespace f4m_142b99df0

// @f4 0x142b99e20
// `dynamic atexit destructor for 'fPlayerCoverPeekBufferDistance''
namespace f4m_142b99e30 {
// src: PC_PDB_2019 0x142a22570: fPlayerCoverPeekBufferDistance. One definition, two functions: its dynamic initializer 0x142a22570 and its atexit
// destructor 0x142b99e30.
SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance("fPlayerCoverPeekBufferDistance", 4.0f);
}   // namespace f4m_142b99e30

// @f4 0x142b99e60
// `dynamic atexit destructor for 'fPlayerCoverPeekIntervalDistance''
namespace f4m_142b99e70 {
// src: PC_PDB_2019 0x142a225e0: fPlayerCoverPeekIntervalDistance. One definition, two functions: its dynamic initializer 0x142a225e0 and its atexit
// destructor 0x142b99e70.
SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance("fPlayerCoverPeekIntervalDistance", 8.0f);
}   // namespace f4m_142b99e70

// @f4 0x142b99ea0
// `dynamic atexit destructor for 'fPlayerCoverPeekLOFDistance''
namespace f4m_142b99eb0 {
// src: PC_PDB_2019 0x142a22650: fPlayerCoverPeekLOFDistance. One definition, two functions: its dynamic initializer 0x142a22650 and its atexit
// destructor 0x142b99eb0.
SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance("fPlayerCoverPeekLOFDistance", 256.0f);
}   // namespace f4m_142b99eb0

// @f4 0x142b99ee0
// `dynamic atexit destructor for 'fPlayerCoverPeekMaxMovementDistance''
namespace f4m_142b99ef0 {
// src: PC_PDB_2019 0x142a226c0: fPlayerCoverPeekMaxMovementDistance. One definition, two functions: its dynamic initializer 0x142a226c0 and its atexit
// destructor 0x142b99ef0.
SettingT<GameSettingCollection> fPlayerCoverPeekMaxMovementDistance("fPlayerCoverPeekMaxMovementDistance", 16.0f);
}   // namespace f4m_142b99ef0

// @f4 0x142b99f20
// `dynamic atexit destructor for 'fPlayerCoverPeekTime''
namespace f4m_142b99f30 {
// src: PC_PDB_2019 0x142a22730: fPlayerCoverPeekTime. One definition, two functions: its dynamic initializer 0x142a22730 and its atexit
// destructor 0x142b99f30.
SettingT<GameSettingCollection> fPlayerCoverPeekTime("fPlayerCoverPeekTime", 0.25f);
}   // namespace f4m_142b99f30

// @f4 0x142b99f60
// `dynamic atexit destructor for 'fPlayerCoverUpdateGunBlockedTime''
namespace f4m_142b99f70 {
// src: PC_PDB_2019 0x142a227a0: fPlayerCoverUpdateGunBlockedTime. One definition, two functions: its dynamic initializer 0x142a227a0 and its atexit
// destructor 0x142b99f70.
SettingT<GameSettingCollection> fPlayerCoverUpdateGunBlockedTime("fPlayerCoverUpdateGunBlockedTime", 0.1f);
}   // namespace f4m_142b99f70

// @f4 0x142b99fa0
// `dynamic atexit destructor for 'fPlayerDialogueGunDownAimConeAngle''
namespace f4m_142b99fb0 {
// src: PC_PDB_2019 0x142a22810: fPlayerDialogueGunDownAimConeAngle. One definition, two functions: its dynamic initializer 0x142a22810 and its atexit
// destructor 0x142b99fb0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownAimConeAngle("fPlayerDialogueGunDownAimConeAngle", 90.0f);
}   // namespace f4m_142b99fb0

// @f4 0x142b99fe0
// `dynamic atexit destructor for 'fPlayerDialogueGunDownDistance''
namespace f4m_142b99ff0 {
// src: PC_PDB_2019 0x142a22880: fPlayerDialogueGunDownDistance. One definition, two functions: its dynamic initializer 0x142a22880 and its atexit
// destructor 0x142b99ff0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownDistance("fPlayerDialogueGunDownDistance", 192.0f);
}   // namespace f4m_142b99ff0

// @f4 0x142b9a020
// `dynamic atexit destructor for 'fPlayerTargetCombatDistance''
namespace f4m_142b9a030 {
// src: PC_PDB_2019 0x142a228f0: fPlayerTargetCombatDistance. One definition, two functions: its dynamic initializer 0x142a228f0 and its atexit
// destructor 0x142b9a030.
SettingT<GameSettingCollection> fPlayerTargetCombatDistance("fPlayerTargetCombatDistance", 3000.0f);
}   // namespace f4m_142b9a030

// @f4 0x142b9a060
// `dynamic atexit destructor for 'fPoisonArmorBase''
namespace f4m_142b9a070 {
// src: PC_PDB_2019 0x142a22960: fPoisonArmorBase. One definition, two functions: its dynamic initializer 0x142a22960 and its atexit
// destructor 0x142b9a070.
SettingT<GameSettingCollection> fPoisonArmorBase("fPoisonArmorBase", 0.0f);
}   // namespace f4m_142b9a070

// @f4 0x142b9a0a0
// `dynamic atexit destructor for 'fPoisonArmorDmgReductionExp''
namespace f4m_142b9a0b0 {
// src: PC_PDB_2019 0x142a229d0: fPoisonArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a229d0 and its atexit
// destructor 0x142b9a0b0.
SettingT<GameSettingCollection> fPoisonArmorDmgReductionExp("fPoisonArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b9a0b0

// @f4 0x142b9a0e0
// `dynamic atexit destructor for 'fPoisonArmorFactor''
namespace f4m_142b9a0f0 {
// src: PC_PDB_2019 0x142a22a40: fPoisonArmorFactor. One definition, two functions: its dynamic initializer 0x142a22a40 and its atexit
// destructor 0x142b9a0f0.
SettingT<GameSettingCollection> fPoisonArmorFactor("fPoisonArmorFactor", 1.0f);
}   // namespace f4m_142b9a0f0

// @f4 0x142b9a120
// `dynamic atexit destructor for 'fPoisonDamageBase''
namespace f4m_142b9a130 {
// src: PC_PDB_2019 0x142a22ab0: fPoisonDamageBase. One definition, two functions: its dynamic initializer 0x142a22ab0 and its atexit
// destructor 0x142b9a130.
SettingT<GameSettingCollection> fPoisonDamageBase("fPoisonDamageBase", 0.0f);
}   // namespace f4m_142b9a130

// @f4 0x142b9a160
// `dynamic atexit destructor for 'fPoisonDamageFactor''
namespace f4m_142b9a170 {
// src: PC_PDB_2019 0x142a22b20: fPoisonDamageFactor. One definition, two functions: its dynamic initializer 0x142a22b20 and its atexit
// destructor 0x142b9a170.
SettingT<GameSettingCollection> fPoisonDamageFactor("fPoisonDamageFactor", 1.0f);
}   // namespace f4m_142b9a170

// @f4 0x142b9a1a0
// `dynamic atexit destructor for 'fPoisonMaxDamageReduction''
namespace f4m_142b9a1b0 {
// src: PC_PDB_2019 0x142a22b90: fPoisonMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a22b90 and its atexit
// destructor 0x142b9a1b0.
SettingT<GameSettingCollection> fPoisonMaxDamageReduction("fPoisonMaxDamageReduction", 0.85f);
}   // namespace f4m_142b9a1b0

// @f4 0x142b9a1e0
// `dynamic atexit destructor for 'fPoisonMinDamageReduction''
namespace f4m_142b9a1f0 {
// src: PC_PDB_2019 0x142a22c00: fPoisonMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a22c00 and its atexit
// destructor 0x142b9a1f0.
SettingT<GameSettingCollection> fPoisonMinDamageReduction("fPoisonMinDamageReduction", 0.01f);
}   // namespace f4m_142b9a1f0

// @f4 0x142b9a220
// `dynamic atexit destructor for 'fPowerAttackActionPointsPenalty''
namespace f4m_142b9a230 {
// src: PC_PDB_2019 0x142a22c70: fPowerAttackActionPointsPenalty. One definition, two functions: its dynamic initializer 0x142a22c70 and its atexit
// destructor 0x142b9a230.
SettingT<GameSettingCollection> fPowerAttackActionPointsPenalty("fPowerAttackActionPointsPenalty", 5.0f);
}   // namespace f4m_142b9a230

// @f4 0x142b9a260
// `dynamic atexit destructor for 'fPowerAttackCoolDownTime''
namespace f4m_142b9a270 {
// src: PC_PDB_2019 0x142a22ce0: fPowerAttackCoolDownTime. One definition, two functions: its dynamic initializer 0x142a22ce0 and its atexit
// destructor 0x142b9a270.
SettingT<GameSettingCollection> fPowerAttackCoolDownTime("fPowerAttackCoolDownTime", 2.0f);
}   // namespace f4m_142b9a270

// @f4 0x142b9a2a0
// `dynamic atexit destructor for 'fPowerAttackDefaultBonus''
namespace f4m_142b9a2b0 {
// src: PC_PDB_2019 0x142a22d50: fPowerAttackDefaultBonus. One definition, two functions: its dynamic initializer 0x142a22d50 and its atexit
// destructor 0x142b9a2b0.
SettingT<GameSettingCollection> fPowerAttackDefaultBonus("fPowerAttackDefaultBonus", 3.0f);
}   // namespace f4m_142b9a2b0

// @f4 0x142b9a2e0
// `dynamic atexit destructor for 'fProjectileCollisionImpulseScale''
namespace f4m_142b9a2f0 {
// src: PC_PDB_2019 0x142a22dc0: fProjectileCollisionImpulseScale. One definition, two functions: its dynamic initializer 0x142a22dc0 and its atexit
// destructor 0x142b9a2f0.
SettingT<GameSettingCollection> fProjectileCollisionImpulseScale("fProjectileCollisionImpulseScale", 1.0f);
}   // namespace f4m_142b9a2f0

// @f4 0x142b9a320
// `dynamic atexit destructor for 'fProjectileDeflectionTime''
namespace f4m_142b9a330 {
// src: PC_PDB_2019 0x142a22e30: fProjectileDeflectionTime. One definition, two functions: its dynamic initializer 0x142a22e30 and its atexit
// destructor 0x142b9a330.
SettingT<GameSettingCollection> fProjectileDeflectionTime("fProjectileDeflectionTime", 1.0f);
}   // namespace f4m_142b9a330

// @f4 0x142b9a360
// `dynamic atexit destructor for 'fProjectileInventoryGrenadeFreakoutTime''
namespace f4m_142b9a370 {
// src: PC_PDB_2019 0x142a22ea0: fProjectileInventoryGrenadeFreakoutTime. One definition, two functions: its dynamic initializer 0x142a22ea0 and its atexit
// destructor 0x142b9a370.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime("fProjectileInventoryGrenadeFreakoutTime", 0.5f);
}   // namespace f4m_142b9a370

// @f4 0x142b9a3a0
// `dynamic atexit destructor for 'fProjectileInventoryGrenadeTimer''
namespace f4m_142b9a3b0 {
// src: PC_PDB_2019 0x142a22f10: fProjectileInventoryGrenadeTimer. One definition, two functions: its dynamic initializer 0x142a22f10 and its atexit
// destructor 0x142b9a3b0.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeTimer("fProjectileInventoryGrenadeTimer", 2.0f);
}   // namespace f4m_142b9a3b0

// @f4 0x142b9a3e0
// `dynamic atexit destructor for 'fProjectileKnockMinMass''
namespace f4m_142b9a3f0 {
// src: PC_PDB_2019 0x142a22f80: fProjectileKnockMinMass. One definition, two functions: its dynamic initializer 0x142a22f80 and its atexit
// destructor 0x142b9a3f0.
SettingT<GameSettingCollection> fProjectileKnockMinMass("fProjectileKnockMinMass", 5.0f);
}   // namespace f4m_142b9a3f0

// @f4 0x142b9a420
// `dynamic atexit destructor for 'fProjectileKnockMultBiped''
namespace f4m_142b9a430 {
// src: PC_PDB_2019 0x142a22ff0: fProjectileKnockMultBiped. One definition, two functions: its dynamic initializer 0x142a22ff0 and its atexit
// destructor 0x142b9a430.
SettingT<GameSettingCollection> fProjectileKnockMultBiped("fProjectileKnockMultBiped", 1.75f);
}   // namespace f4m_142b9a430

// @f4 0x142b9a460
// `dynamic atexit destructor for 'fProjectileKnockMultClutter''
namespace f4m_142b9a470 {
// src: PC_PDB_2019 0x142a23060: fProjectileKnockMultClutter. One definition, two functions: its dynamic initializer 0x142a23060 and its atexit
// destructor 0x142b9a470.
SettingT<GameSettingCollection> fProjectileKnockMultClutter("fProjectileKnockMultClutter", 0.15f);
}   // namespace f4m_142b9a470

// @f4 0x142b9a4a0
// `dynamic atexit destructor for 'fProjectileKnockMultProp''
namespace f4m_142b9a4b0 {
// src: PC_PDB_2019 0x142a230d0: fProjectileKnockMultProp. One definition, two functions: its dynamic initializer 0x142a230d0 and its atexit
// destructor 0x142b9a4b0.
SettingT<GameSettingCollection> fProjectileKnockMultProp("fProjectileKnockMultProp", 1.0f);
}   // namespace f4m_142b9a4b0

// @f4 0x142b9a4e0
// `dynamic atexit destructor for 'fProjectileKnockMultTrap''
namespace f4m_142b9a4f0 {
// src: PC_PDB_2019 0x142a23140: fProjectileKnockMultTrap. One definition, two functions: its dynamic initializer 0x142a23140 and its atexit
// destructor 0x142b9a4f0.
SettingT<GameSettingCollection> fProjectileKnockMultTrap("fProjectileKnockMultTrap", 0.05f);
}   // namespace f4m_142b9a4f0

// @f4 0x142b9a520
// `dynamic atexit destructor for 'fProjectileLOSForceMult''
namespace f4m_142b9a530 {
// src: PC_PDB_2019 0x142a231b0: fProjectileLOSForceMult. One definition, two functions: its dynamic initializer 0x142a231b0 and its atexit
// destructor 0x142b9a530.
SettingT<GameSettingCollection> fProjectileLOSForceMult("fProjectileLOSForceMult", 0.75f);
}   // namespace f4m_142b9a530

// @f4 0x142b9a560
// `dynamic atexit destructor for 'fProjectileMaxDistance''
namespace f4m_142b9a570 {
// src: PC_PDB_2019 0x142a23220: fProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a23220 and its atexit
// destructor 0x142b9a570.
SettingT<GameSettingCollection> fProjectileMaxDistance("fProjectileMaxDistance", 32768.0f);
}   // namespace f4m_142b9a570

// @f4 0x142b9a5a0
// `dynamic atexit destructor for 'fRadsArmorBase''
namespace f4m_142b9a5b0 {
// src: PC_PDB_2019 0x142a23290: fRadsArmorBase. One definition, two functions: its dynamic initializer 0x142a23290 and its atexit
// destructor 0x142b9a5b0.
SettingT<GameSettingCollection> fRadsArmorBase("fRadsArmorBase", 0.0f);
}   // namespace f4m_142b9a5b0

// @f4 0x142b9a5e0
// `dynamic atexit destructor for 'fRadsArmorDmgReductionExp''
namespace f4m_142b9a5f0 {
// src: PC_PDB_2019 0x142a23300: fRadsArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23300 and its atexit
// destructor 0x142b9a5f0.
SettingT<GameSettingCollection> fRadsArmorDmgReductionExp("fRadsArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b9a5f0

// @f4 0x142b9a620
// `dynamic atexit destructor for 'fRadsArmorFactor''
namespace f4m_142b9a630 {
// src: PC_PDB_2019 0x142a23370: fRadsArmorFactor. One definition, two functions: its dynamic initializer 0x142a23370 and its atexit
// destructor 0x142b9a630.
SettingT<GameSettingCollection> fRadsArmorFactor("fRadsArmorFactor", 1.0f);
}   // namespace f4m_142b9a630

// @f4 0x142b9a660
// `dynamic atexit destructor for 'fRadsDamageBase''
namespace f4m_142b9a670 {
// src: PC_PDB_2019 0x142a233e0: fRadsDamageBase. One definition, two functions: its dynamic initializer 0x142a233e0 and its atexit
// destructor 0x142b9a670.
SettingT<GameSettingCollection> fRadsDamageBase("fRadsDamageBase", 0.0f);
}   // namespace f4m_142b9a670

// @f4 0x142b9a6a0
// `dynamic atexit destructor for 'fRadsDamageFactor''
namespace f4m_142b9a6b0 {
// src: PC_PDB_2019 0x142a23450: fRadsDamageFactor. One definition, two functions: its dynamic initializer 0x142a23450 and its atexit
// destructor 0x142b9a6b0.
SettingT<GameSettingCollection> fRadsDamageFactor("fRadsDamageFactor", 1.0f);
}   // namespace f4m_142b9a6b0

// @f4 0x142b9a6e0
// `dynamic atexit destructor for 'fRadsMaxDamageReduction''
namespace f4m_142b9a6f0 {
// src: PC_PDB_2019 0x142a234c0: fRadsMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a234c0 and its atexit
// destructor 0x142b9a6f0.
SettingT<GameSettingCollection> fRadsMaxDamageReduction("fRadsMaxDamageReduction", 0.85f);
}   // namespace f4m_142b9a6f0

// @f4 0x142b9a720
// `dynamic atexit destructor for 'fRadsMinDamageReduction''
namespace f4m_142b9a730 {
// src: PC_PDB_2019 0x142a23530: fRadsMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23530 and its atexit
// destructor 0x142b9a730.
SettingT<GameSettingCollection> fRadsMinDamageReduction("fRadsMinDamageReduction", 0.01f);
}   // namespace f4m_142b9a730

// @f4 0x142b9a760
// `dynamic atexit destructor for 'fRicochetMaxChanceMult''
namespace f4m_142b9a770 {
// src: PC_PDB_2019 0x142a235a0: fRicochetMaxChanceMult. One definition, two functions: its dynamic initializer 0x142a235a0 and its atexit
// destructor 0x142b9a770.
SettingT<GameSettingCollection> fRicochetMaxChanceMult("fRicochetMaxChanceMult", 0.25f);
}   // namespace f4m_142b9a770

// @f4 0x142b9a7a0
// `dynamic atexit destructor for 'fRockitDamageBonusWeightMin''
namespace f4m_142b9a7b0 {
// src: PC_PDB_2019 0x142a23610: fRockitDamageBonusWeightMin. One definition, two functions: its dynamic initializer 0x142a23610 and its atexit
// destructor 0x142b9a7b0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMin("fRockitDamageBonusWeightMin", 0.0f);
}   // namespace f4m_142b9a7b0

// @f4 0x142b9a7e0
// `dynamic atexit destructor for 'fRockitDamageBonusWeightMult''
namespace f4m_142b9a7f0 {
// src: PC_PDB_2019 0x142a23680: fRockitDamageBonusWeightMult. One definition, two functions: its dynamic initializer 0x142a23680 and its atexit
// destructor 0x142b9a7f0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMult("fRockitDamageBonusWeightMult", 0.0f);
}   // namespace f4m_142b9a7f0

// @f4 0x142b9a820
// `dynamic atexit destructor for 'fScopeSteadyAPDrainPerSec''
namespace f4m_142b9a830 {
// src: PC_PDB_2019 0x142a236f0: fScopeSteadyAPDrainPerSec. One definition, two functions: its dynamic initializer 0x142a236f0 and its atexit
// destructor 0x142b9a830.
SettingT<GameSettingCollection> fScopeSteadyAPDrainPerSec("fScopeSteadyAPDrainPerSec", 10.0f);
}   // namespace f4m_142b9a830

// @f4 0x142b9a860
// `dynamic atexit destructor for 'fShieldBaseFactor''
namespace f4m_142b9a870 {
// src: PC_PDB_2019 0x142a23760: fShieldBaseFactor. One definition, two functions: its dynamic initializer 0x142a23760 and its atexit
// destructor 0x142b9a870.
SettingT<GameSettingCollection> fShieldBaseFactor("fShieldBaseFactor", 0.08f);
}   // namespace f4m_142b9a870

// @f4 0x142b9a8a0
// `dynamic atexit destructor for 'fShieldBashMax''
namespace f4m_142b9a8b0 {
// src: PC_PDB_2019 0x142a237d0: fShieldBashMax. One definition, two functions: its dynamic initializer 0x142a237d0 and its atexit
// destructor 0x142b9a8b0.
SettingT<GameSettingCollection> fShieldBashMax("fShieldBashMax", 0.5f);
}   // namespace f4m_142b9a8b0

// @f4 0x142b9a8e0
// `dynamic atexit destructor for 'fShieldBashMin''
namespace f4m_142b9a8f0 {
// src: PC_PDB_2019 0x142a23840: fShieldBashMin. One definition, two functions: its dynamic initializer 0x142a23840 and its atexit
// destructor 0x142b9a8f0.
SettingT<GameSettingCollection> fShieldBashMin("fShieldBashMin", 0.1f);
}   // namespace f4m_142b9a8f0

// @f4 0x142b9a920
// `dynamic atexit destructor for 'fShieldBashPCMax''
namespace f4m_142b9a930 {
// src: PC_PDB_2019 0x142a238b0: fShieldBashPCMax. One definition, two functions: its dynamic initializer 0x142a238b0 and its atexit
// destructor 0x142b9a930.
SettingT<GameSettingCollection> fShieldBashPCMax("fShieldBashPCMax", 0.5f);
}   // namespace f4m_142b9a930

// @f4 0x142b9a960
// `dynamic atexit destructor for 'fShieldBashPCMin''
namespace f4m_142b9a970 {
// src: PC_PDB_2019 0x142a23920: fShieldBashPCMin. One definition, two functions: its dynamic initializer 0x142a23920 and its atexit
// destructor 0x142b9a970.
SettingT<GameSettingCollection> fShieldBashPCMin("fShieldBashPCMin", 0.1f);
}   // namespace f4m_142b9a970

// @f4 0x142b9a9a0
// `dynamic atexit destructor for 'fShieldBashSkillUseBase''
namespace f4m_142b9a9b0 {
// src: PC_PDB_2019 0x142a23990: fShieldBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a23990 and its atexit
// destructor 0x142b9a9b0.
SettingT<GameSettingCollection> fShieldBashSkillUseBase("fShieldBashSkillUseBase", 5.0f);
}   // namespace f4m_142b9a9b0

// @f4 0x142b9a9e0
// `dynamic atexit destructor for 'fShieldBashSkillUseMult''
namespace f4m_142b9a9f0 {
// src: PC_PDB_2019 0x142a23a00: fShieldBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a23a00 and its atexit
// destructor 0x142b9a9f0.
SettingT<GameSettingCollection> fShieldBashSkillUseMult("fShieldBashSkillUseMult", 0.0f);
}   // namespace f4m_142b9a9f0

// @f4 0x142b9aa20
// `dynamic atexit destructor for 'fShieldScalingFactor''
namespace f4m_142b9aa30 {
// src: PC_PDB_2019 0x142a23a70: fShieldScalingFactor. One definition, two functions: its dynamic initializer 0x142a23a70 and its atexit
// destructor 0x142b9aa30.
SettingT<GameSettingCollection> fShieldScalingFactor("fShieldScalingFactor", 0.25f);
}   // namespace f4m_142b9aa30

// @f4 0x142b9aa60
// `dynamic atexit destructor for 'fShockArmorBase''
namespace f4m_142b9aa70 {
// src: PC_PDB_2019 0x142a23ae0: fShockArmorBase. One definition, two functions: its dynamic initializer 0x142a23ae0 and its atexit
// destructor 0x142b9aa70.
SettingT<GameSettingCollection> fShockArmorBase("fShockArmorBase", 0.0f);
}   // namespace f4m_142b9aa70

// @f4 0x142b9aaa0
// `dynamic atexit destructor for 'fShockArmorDmgReductionExp''
namespace f4m_142b9aab0 {
// src: PC_PDB_2019 0x142a23b50: fShockArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23b50 and its atexit
// destructor 0x142b9aab0.
SettingT<GameSettingCollection> fShockArmorDmgReductionExp("fShockArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b9aab0

// @f4 0x142b9aae0
// `dynamic atexit destructor for 'fShockArmorFactor''
namespace f4m_142b9aaf0 {
// src: PC_PDB_2019 0x142a23bc0: fShockArmorFactor. One definition, two functions: its dynamic initializer 0x142a23bc0 and its atexit
// destructor 0x142b9aaf0.
SettingT<GameSettingCollection> fShockArmorFactor("fShockArmorFactor", 1.0f);
}   // namespace f4m_142b9aaf0

// @f4 0x142b9ab20
// `dynamic atexit destructor for 'fShockDamageBase''
namespace f4m_142b9ab30 {
// src: PC_PDB_2019 0x142a23c30: fShockDamageBase. One definition, two functions: its dynamic initializer 0x142a23c30 and its atexit
// destructor 0x142b9ab30.
SettingT<GameSettingCollection> fShockDamageBase("fShockDamageBase", 0.0f);
}   // namespace f4m_142b9ab30

// @f4 0x142b9ab60
// `dynamic atexit destructor for 'fShockDamageFactor''
namespace f4m_142b9ab70 {
// src: PC_PDB_2019 0x142a23ca0: fShockDamageFactor. One definition, two functions: its dynamic initializer 0x142a23ca0 and its atexit
// destructor 0x142b9ab70.
SettingT<GameSettingCollection> fShockDamageFactor("fShockDamageFactor", 1.0f);
}   // namespace f4m_142b9ab70

// @f4 0x142b9aba0
// `dynamic atexit destructor for 'fShockMaxDamageReduction''
namespace f4m_142b9abb0 {
// src: PC_PDB_2019 0x142a23d10: fShockMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d10 and its atexit
// destructor 0x142b9abb0.
SettingT<GameSettingCollection> fShockMaxDamageReduction("fShockMaxDamageReduction", 0.85f);
}   // namespace f4m_142b9abb0

// @f4 0x142b9abe0
// `dynamic atexit destructor for 'fShockMinDamageReduction''
namespace f4m_142b9abf0 {
// src: PC_PDB_2019 0x142a23d80: fShockMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d80 and its atexit
// destructor 0x142b9abf0.
SettingT<GameSettingCollection> fShockMinDamageReduction("fShockMinDamageReduction", 0.01f);
}   // namespace f4m_142b9abf0

// @f4 0x142b9ac20
// `dynamic atexit destructor for 'fSneakAttackSkillUsageMelee''
namespace f4m_142b9ac30 {
// src: PC_PDB_2019 0x142a23e30: fSneakAttackSkillUsageMelee. One definition, two functions: its dynamic initializer 0x142a23e30 and its atexit
// destructor 0x142b9ac30.
SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee("fSneakAttackSkillUsageMelee", 20.0f);
}   // namespace f4m_142b9ac30

// @f4 0x142b9ac60
// `dynamic atexit destructor for 'fSneakAttackSkillUsageRanged''
namespace f4m_142b9ac70 {
// src: PC_PDB_2019 0x142a23ea0: fSneakAttackSkillUsageRanged. One definition, two functions: its dynamic initializer 0x142a23ea0 and its atexit
// destructor 0x142b9ac70.
SettingT<GameSettingCollection> fSneakAttackSkillUsageRanged("fSneakAttackSkillUsageRanged", 2.5f);
}   // namespace f4m_142b9ac70

// @f4 0x142b9aca0
// `dynamic atexit destructor for 'fStaggerMaxDuration''
namespace f4m_142b9acb0 {
// src: PC_PDB_2019 0x142a23f10: fStaggerMaxDuration. One definition, two functions: its dynamic initializer 0x142a23f10 and its atexit
// destructor 0x142b9acb0.
SettingT<GameSettingCollection> fStaggerMaxDuration("fStaggerMaxDuration", 3.0f);
}   // namespace f4m_142b9acb0

// @f4 0x142b9ace0
// `dynamic atexit destructor for 'fTargetMovedCoveredMoveRepathLength''
namespace f4m_142b9acf0 {
// src: PC_PDB_2019 0x142a23f80: fTargetMovedCoveredMoveRepathLength. One definition, two functions: its dynamic initializer 0x142a23f80 and its atexit
// destructor 0x142b9acf0.
SettingT<GameSettingCollection> fTargetMovedCoveredMoveRepathLength("fTargetMovedCoveredMoveRepathLength", 256.0f);
}   // namespace f4m_142b9acf0

// @f4 0x142b9ad20
// `dynamic atexit destructor for 'fTargetMovedRepathLength''
namespace f4m_142b9ad30 {
// src: PC_PDB_2019 0x142a23ff0: fTargetMovedRepathLength. One definition, two functions: its dynamic initializer 0x142a23ff0 and its atexit
// destructor 0x142b9ad30.
SettingT<GameSettingCollection> fTargetMovedRepathLength("fTargetMovedRepathLength", 64.0f);
}   // namespace f4m_142b9ad30

// @f4 0x142b9ad60
// `dynamic atexit destructor for 'fTargetMovedRepathLengthLow''
namespace f4m_142b9ad70 {
// src: PC_PDB_2019 0x142a24060: fTargetMovedRepathLengthLow. One definition, two functions: its dynamic initializer 0x142a24060 and its atexit
// destructor 0x142b9ad70.
SettingT<GameSettingCollection> fTargetMovedRepathLengthLow("fTargetMovedRepathLengthLow", 2048.0f);
}   // namespace f4m_142b9ad70

// @f4 0x142b9ada0
// `dynamic atexit destructor for 'fVATSAutomaticMeleeDamageMult''
namespace f4m_142b9adb0 {
// src: PC_PDB_2019 0x142a240d0: fVATSAutomaticMeleeDamageMult. One definition, two functions: its dynamic initializer 0x142a240d0 and its atexit
// destructor 0x142b9adb0.
SettingT<GameSettingCollection> fVATSAutomaticMeleeDamageMult("fVATSAutomaticMeleeDamageMult", 2.0f);
}   // namespace f4m_142b9adb0

// @f4 0x142b9ade0
// `dynamic atexit destructor for 'fVATSBoltActionAnimSpeedMult''
namespace f4m_142b9adf0 {
// src: PC_PDB_2019 0x142a24140: fVATSBoltActionAnimSpeedMult. One definition, two functions: its dynamic initializer 0x142a24140 and its atexit
// destructor 0x142b9adf0.
SettingT<GameSettingCollection> fVATSBoltActionAnimSpeedMult("fVATSBoltActionAnimSpeedMult", 1.3f);
}   // namespace f4m_142b9adf0

// @f4 0x142b9ae20
// `dynamic atexit destructor for 'fVATSCamTransRBDownStart''
namespace f4m_142b9ae30 {
// src: PC_PDB_2019 0x142a241b0: fVATSCamTransRBDownStart. One definition, two functions: its dynamic initializer 0x142a241b0 and its atexit
// destructor 0x142b9ae30.
SettingT<GameSettingCollection> fVATSCamTransRBDownStart("fVATSCamTransRBDownStart", 0.0f);
}   // namespace f4m_142b9ae30

// @f4 0x142b9ae60
// `dynamic atexit destructor for 'fVATSCamTransRBRampDown''
namespace f4m_142b9ae70 {
// src: PC_PDB_2019 0x142a24220: fVATSCamTransRBRampDown. One definition, two functions: its dynamic initializer 0x142a24220 and its atexit
// destructor 0x142b9ae70.
SettingT<GameSettingCollection> fVATSCamTransRBRampDown("fVATSCamTransRBRampDown", 0.0f);
}   // namespace f4m_142b9ae70

// @f4 0x142b9aea0
// `dynamic atexit destructor for 'fVATSCamTransRBRampup''
namespace f4m_142b9aeb0 {
// src: PC_PDB_2019 0x142a24290: fVATSCamTransRBRampup. One definition, two functions: its dynamic initializer 0x142a24290 and its atexit
// destructor 0x142b9aeb0.
SettingT<GameSettingCollection> fVATSCamTransRBRampup("fVATSCamTransRBRampup", 2.0f);
}   // namespace f4m_142b9aeb0

// @f4 0x142b9aee0
// `dynamic atexit destructor for 'fVATSCamTransRBStart''
namespace f4m_142b9aef0 {
// src: PC_PDB_2019 0x142a24300: fVATSCamTransRBStart. One definition, two functions: its dynamic initializer 0x142a24300 and its atexit
// destructor 0x142b9aef0.
SettingT<GameSettingCollection> fVATSCamTransRBStart("fVATSCamTransRBStart", 0.0f);
}   // namespace f4m_142b9aef0

// @f4 0x142b9af20
// `dynamic atexit destructor for 'fVATSCamTransRBStrengthCap''
namespace f4m_142b9af30 {
// src: PC_PDB_2019 0x142a24370: fVATSCamTransRBStrengthCap. One definition, two functions: its dynamic initializer 0x142a24370 and its atexit
// destructor 0x142b9af30.
SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap("fVATSCamTransRBStrengthCap", 0.5f);
}   // namespace f4m_142b9af30

// @f4 0x142b9af60
// `dynamic atexit destructor for 'fVATSCameraAutoMeleeHitTimeSec''
namespace f4m_142b9af70 {
// src: PC_PDB_2019 0x142a243e0: fVATSCameraAutoMeleeHitTimeSec. One definition, two functions: its dynamic initializer 0x142a243e0 and its atexit
// destructor 0x142b9af70.
SettingT<GameSettingCollection> fVATSCameraAutoMeleeHitTimeSec("fVATSCameraAutoMeleeHitTimeSec", 1.0f);
}   // namespace f4m_142b9af70

// @f4 0x142b9afa0
// `dynamic atexit destructor for 'fVATSCameraCutAwayDistance''
namespace f4m_142b9afb0 {
// src: PC_PDB_2019 0x142a24450: fVATSCameraCutAwayDistance. One definition, two functions: its dynamic initializer 0x142a24450 and its atexit
// destructor 0x142b9afb0.
SettingT<GameSettingCollection> fVATSCameraCutAwayDistance("fVATSCameraCutAwayDistance", 30.0f);
}   // namespace f4m_142b9afb0

// @f4 0x142b9afe0
// `dynamic atexit destructor for 'fVATSCameraDollyMin''
namespace f4m_142b9aff0 {
// src: PC_PDB_2019 0x142a244c0: fVATSCameraDollyMin. One definition, two functions: its dynamic initializer 0x142a244c0 and its atexit
// destructor 0x142b9aff0.
SettingT<GameSettingCollection> fVATSCameraDollyMin("fVATSCameraDollyMin", 256.0f);
}   // namespace f4m_142b9aff0

// @f4 0x142b9b020
// `dynamic atexit destructor for 'fVATSCameraDollyTime''
namespace f4m_142b9b030 {
// src: PC_PDB_2019 0x142a24530: fVATSCameraDollyTime. One definition, two functions: its dynamic initializer 0x142a24530 and its atexit
// destructor 0x142b9b030.
SettingT<GameSettingCollection> fVATSCameraDollyTime("fVATSCameraDollyTime", 1.0f);
}   // namespace f4m_142b9b030

// @f4 0x142b9b060
// `dynamic atexit destructor for 'fVATSCameraHitSec''
namespace f4m_142b9b070 {
// src: PC_PDB_2019 0x142a245a0: fVATSCameraHitSec. One definition, two functions: its dynamic initializer 0x142a245a0 and its atexit
// destructor 0x142b9b070.
SettingT<GameSettingCollection> fVATSCameraHitSec("fVATSCameraHitSec", 2.0f);
}   // namespace f4m_142b9b070

// @f4 0x142b9b0a0
// `dynamic atexit destructor for 'fVATSCameraIntroBoltModMaxSec''
namespace f4m_142b9b0b0 {
// src: PC_PDB_2019 0x142a24610: fVATSCameraIntroBoltModMaxSec. One definition, two functions: its dynamic initializer 0x142a24610 and its atexit
// destructor 0x142b9b0b0.
SettingT<GameSettingCollection> fVATSCameraIntroBoltModMaxSec("fVATSCameraIntroBoltModMaxSec", 3.0f);
}   // namespace f4m_142b9b0b0

// @f4 0x142b9b0e0
// `dynamic atexit destructor for 'fVATSCameraIntroMeleeSec''
namespace f4m_142b9b0f0 {
// src: PC_PDB_2019 0x142a24680: fVATSCameraIntroMeleeSec. One definition, two functions: its dynamic initializer 0x142a24680 and its atexit
// destructor 0x142b9b0f0.
SettingT<GameSettingCollection> fVATSCameraIntroMeleeSec("fVATSCameraIntroMeleeSec", 0.0f);
}   // namespace f4m_142b9b0f0

// @f4 0x142b9b120
// `dynamic atexit destructor for 'fVATSCameraIntroShootHitSec''
namespace f4m_142b9b130 {
// src: PC_PDB_2019 0x142a246f0: fVATSCameraIntroShootHitSec. One definition, two functions: its dynamic initializer 0x142a246f0 and its atexit
// destructor 0x142b9b130.
SettingT<GameSettingCollection> fVATSCameraIntroShootHitSec("fVATSCameraIntroShootHitSec", 1.5f);
}   // namespace f4m_142b9b130

// @f4 0x142b9b160
// `dynamic atexit destructor for 'fVATSCameraIntroShootMissSec''
namespace f4m_142b9b170 {
// src: PC_PDB_2019 0x142a24760: fVATSCameraIntroShootMissSec. One definition, two functions: its dynamic initializer 0x142a24760 and its atexit
// destructor 0x142b9b170.
SettingT<GameSettingCollection> fVATSCameraIntroShootMissSec("fVATSCameraIntroShootMissSec", 1.0f);
}   // namespace f4m_142b9b170

// @f4 0x142b9b1a0
// `dynamic atexit destructor for 'fVATSCameraMinTime''
namespace f4m_142b9b1b0 {
// src: PC_PDB_2019 0x142a247d0: fVATSCameraMinTime. One definition, two functions: its dynamic initializer 0x142a247d0 and its atexit
// destructor 0x142b9b1b0.
SettingT<GameSettingCollection> fVATSCameraMinTime("fVATSCameraMinTime", 0.1f);
}   // namespace f4m_142b9b1b0

// @f4 0x142b9b1e0
// `dynamic atexit destructor for 'fVATSCameraMissDist''
namespace f4m_142b9b1f0 {
// src: PC_PDB_2019 0x142a24840: fVATSCameraMissDist. One definition, two functions: its dynamic initializer 0x142a24840 and its atexit
// destructor 0x142b9b1f0.
SettingT<GameSettingCollection> fVATSCameraMissDist("fVATSCameraMissDist", 300.0f);
}   // namespace f4m_142b9b1f0

// @f4 0x142b9b220
// `dynamic atexit destructor for 'fVATSChanceArmConditionBase''
namespace f4m_142b9b230 {
// src: PC_PDB_2019 0x142a248b0: fVATSChanceArmConditionBase. One definition, two functions: its dynamic initializer 0x142a248b0 and its atexit
// destructor 0x142b9b230.
SettingT<GameSettingCollection> fVATSChanceArmConditionBase("fVATSChanceArmConditionBase", 0.2f);
}   // namespace f4m_142b9b230

// @f4 0x142b9b260
// `dynamic atexit destructor for 'fVATSChanceArmConditionMult''
namespace f4m_142b9b270 {
// src: PC_PDB_2019 0x142a24920: fVATSChanceArmConditionMult. One definition, two functions: its dynamic initializer 0x142a24920 and its atexit
// destructor 0x142b9b270.
SettingT<GameSettingCollection> fVATSChanceArmConditionMult("fVATSChanceArmConditionMult", 0.8f);
}   // namespace f4m_142b9b270

// @f4 0x142b9b2a0
// `dynamic atexit destructor for 'fVATSChanceBodyPartMultiplier''
namespace f4m_142b9b2b0 {
// src: PC_PDB_2019 0x142a24990: fVATSChanceBodyPartMultiplier. One definition, two functions: its dynamic initializer 0x142a24990 and its atexit
// destructor 0x142b9b2b0.
SettingT<GameSettingCollection> fVATSChanceBodyPartMultiplier("fVATSChanceBodyPartMultiplier", 0.031f);
}   // namespace f4m_142b9b2b0

// @f4 0x142b9b2e0
// `dynamic atexit destructor for 'fVATSChanceBodyPartOffset''
namespace f4m_142b9b2f0 {
// src: PC_PDB_2019 0x142a24a00: fVATSChanceBodyPartOffset. One definition, two functions: its dynamic initializer 0x142a24a00 and its atexit
// destructor 0x142b9b2f0.
SettingT<GameSettingCollection> fVATSChanceBodyPartOffset("fVATSChanceBodyPartOffset", 0.0f);
}   // namespace f4m_142b9b2f0

// @f4 0x142b9b320
// `dynamic atexit destructor for 'fVATSChanceConeDistanceBonus''
namespace f4m_142b9b330 {
// src: PC_PDB_2019 0x142a24a70: fVATSChanceConeDistanceBonus. One definition, two functions: its dynamic initializer 0x142a24a70 and its atexit
// destructor 0x142b9b330.
SettingT<GameSettingCollection> fVATSChanceConeDistanceBonus("fVATSChanceConeDistanceBonus", 0.8f);
}   // namespace f4m_142b9b330

// @f4 0x142b9b360
// `dynamic atexit destructor for 'fVATSChanceConeDistanceMaxDegrees''
namespace f4m_142b9b370 {
// src: PC_PDB_2019 0x142a24ae0: fVATSChanceConeDistanceMaxDegrees. One definition, two functions: its dynamic initializer 0x142a24ae0 and its atexit
// destructor 0x142b9b370.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMaxDegrees("fVATSChanceConeDistanceMaxDegrees", 20.0f);
}   // namespace f4m_142b9b370

// @f4 0x142b9b3a0
// `dynamic atexit destructor for 'fVATSChanceConeDistanceMult''
namespace f4m_142b9b3b0 {
// src: PC_PDB_2019 0x142a24b50: fVATSChanceConeDistanceMult. One definition, two functions: its dynamic initializer 0x142a24b50 and its atexit
// destructor 0x142b9b3b0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMult("fVATSChanceConeDistanceMult", 400.0f);
}   // namespace f4m_142b9b3b0

// @f4 0x142b9b3e0
// `dynamic atexit destructor for 'fVATSChanceConeDistanceOffset''
namespace f4m_142b9b3f0 {
// src: PC_PDB_2019 0x142a24bc0: fVATSChanceConeDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24bc0 and its atexit
// destructor 0x142b9b3f0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceOffset("fVATSChanceConeDistanceOffset", 300.0f);
}   // namespace f4m_142b9b3f0

// @f4 0x142b9b420
// `dynamic atexit destructor for 'fVATSChanceDistanceMultiplier''
namespace f4m_142b9b430 {
// src: PC_PDB_2019 0x142a24c30: fVATSChanceDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a24c30 and its atexit
// destructor 0x142b9b430.
SettingT<GameSettingCollection> fVATSChanceDistanceMultiplier("fVATSChanceDistanceMultiplier", 1.0f);
}   // namespace f4m_142b9b430

// @f4 0x142b9b460
// `dynamic atexit destructor for 'fVATSChanceDistanceOffset''
namespace f4m_142b9b470 {
// src: PC_PDB_2019 0x142a24ca0: fVATSChanceDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24ca0 and its atexit
// destructor 0x142b9b470.
SettingT<GameSettingCollection> fVATSChanceDistanceOffset("fVATSChanceDistanceOffset", 0.001f);
}   // namespace f4m_142b9b470

// @f4 0x142b9b4a0
// `dynamic atexit destructor for 'fVATSChanceDistanceTermMin''
namespace f4m_142b9b4b0 {
// src: PC_PDB_2019 0x142a24d10: fVATSChanceDistanceTermMin. One definition, two functions: its dynamic initializer 0x142a24d10 and its atexit
// destructor 0x142b9b4b0.
SettingT<GameSettingCollection> fVATSChanceDistanceTermMin("fVATSChanceDistanceTermMin", 0.01f);
}   // namespace f4m_142b9b4b0

// @f4 0x142b9b4e0
// `dynamic atexit destructor for 'fVATSChanceNonActorBodyTerm''
namespace f4m_142b9b4f0 {
// src: PC_PDB_2019 0x142a24d80: fVATSChanceNonActorBodyTerm. One definition, two functions: its dynamic initializer 0x142a24d80 and its atexit
// destructor 0x142b9b4f0.
SettingT<GameSettingCollection> fVATSChanceNonActorBodyTerm("fVATSChanceNonActorBodyTerm", 100.0f);
}   // namespace f4m_142b9b4f0

// @f4 0x142b9b520
// `dynamic atexit destructor for 'fVATSChanceOffset''
namespace f4m_142b9b530 {
// src: PC_PDB_2019 0x142a24df0: fVATSChanceOffset. One definition, two functions: its dynamic initializer 0x142a24df0 and its atexit
// destructor 0x142b9b530.
SettingT<GameSettingCollection> fVATSChanceOffset("fVATSChanceOffset", 0.0f);
}   // namespace f4m_142b9b530

// @f4 0x142b9b560
// `dynamic atexit destructor for 'fVATSChancePartVisibilityMax''
namespace f4m_142b9b570 {
// src: PC_PDB_2019 0x142a24e60: fVATSChancePartVisibilityMax. One definition, two functions: its dynamic initializer 0x142a24e60 and its atexit
// destructor 0x142b9b570.
SettingT<GameSettingCollection> fVATSChancePartVisibilityMax("fVATSChancePartVisibilityMax", 0.8f);
}   // namespace f4m_142b9b570

// @f4 0x142b9b5a0
// `dynamic atexit destructor for 'fVATSChancePerceptionMultiplier''
namespace f4m_142b9b5b0 {
// src: PC_PDB_2019 0x142a24ed0: fVATSChancePerceptionMultiplier. One definition, two functions: its dynamic initializer 0x142a24ed0 and its atexit
// destructor 0x142b9b5b0.
SettingT<GameSettingCollection> fVATSChancePerceptionMultiplier("fVATSChancePerceptionMultiplier", 0.035f);
}   // namespace f4m_142b9b5b0

// @f4 0x142b9b5e0
// `dynamic atexit destructor for 'fVATSChanceVisibilityMultiplier''
namespace f4m_142b9b5f0 {
// src: PC_PDB_2019 0x142a24f40: fVATSChanceVisibilityMultiplier. One definition, two functions: its dynamic initializer 0x142a24f40 and its atexit
// destructor 0x142b9b5f0.
SettingT<GameSettingCollection> fVATSChanceVisibilityMultiplier("fVATSChanceVisibilityMultiplier", 1.0f);
}   // namespace f4m_142b9b5f0

// @f4 0x142b9b620
// `dynamic atexit destructor for 'fVATSChanceWeaponBaseMultiplier''
namespace f4m_142b9b630 {
// src: PC_PDB_2019 0x142a24fb0: fVATSChanceWeaponBaseMultiplier. One definition, two functions: its dynamic initializer 0x142a24fb0 and its atexit
// destructor 0x142b9b630.
SettingT<GameSettingCollection> fVATSChanceWeaponBaseMultiplier("fVATSChanceWeaponBaseMultiplier", 0.007f);
}   // namespace f4m_142b9b630

// @f4 0x142b9b660
// `dynamic atexit destructor for 'fVATSChanceWeaponDistanceMultiplier''
namespace f4m_142b9b670 {
// src: PC_PDB_2019 0x142a25020: fVATSChanceWeaponDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a25020 and its atexit
// destructor 0x142b9b670.
SettingT<GameSettingCollection> fVATSChanceWeaponDistanceMultiplier("fVATSChanceWeaponDistanceMultiplier", 1.0f);
}   // namespace f4m_142b9b670

// @f4 0x142b9b6a0
// `dynamic atexit destructor for 'fVATSChanceWeaponPerceptionOffset''
namespace f4m_142b9b6b0 {
// src: PC_PDB_2019 0x142a25090: fVATSChanceWeaponPerceptionOffset. One definition, two functions: its dynamic initializer 0x142a25090 and its atexit
// destructor 0x142b9b6b0.
SettingT<GameSettingCollection> fVATSChanceWeaponPerceptionOffset("fVATSChanceWeaponPerceptionOffset", 0.0f);
}   // namespace f4m_142b9b6b0

// @f4 0x142b9b6e0
// `dynamic atexit destructor for 'fVATSCommandIntroTime''
namespace f4m_142b9b6f0 {
// src: PC_PDB_2019 0x142a25100: fVATSCommandIntroTime. One definition, two functions: its dynamic initializer 0x142a25100 and its atexit
// destructor 0x142b9b6f0.
SettingT<GameSettingCollection> fVATSCommandIntroTime("fVATSCommandIntroTime", 0.1f);
}   // namespace f4m_142b9b6f0

// @f4 0x142b9b720
// `dynamic atexit destructor for 'fVATSConeOfFireMult''
namespace f4m_142b9b730 {
// src: PC_PDB_2019 0x142a25170: fVATSConeOfFireMult. One definition, two functions: its dynamic initializer 0x142a25170 and its atexit
// destructor 0x142b9b730.
SettingT<GameSettingCollection> fVATSConeOfFireMult("fVATSConeOfFireMult", 0.2f);
}   // namespace f4m_142b9b730

// @f4 0x142b9b760
// `dynamic atexit destructor for 'fVATSConeOfFireMultShotgun''
namespace f4m_142b9b770 {
// src: PC_PDB_2019 0x142a251e0: fVATSConeOfFireMultShotgun. One definition, two functions: its dynamic initializer 0x142a251e0 and its atexit
// destructor 0x142b9b770.
SettingT<GameSettingCollection> fVATSConeOfFireMultShotgun("fVATSConeOfFireMultShotgun", 0.8f);
}   // namespace f4m_142b9b770

// @f4 0x142b9b7a0
// `dynamic atexit destructor for 'fVATSDOFRange''
namespace f4m_142b9b7b0 {
// src: PC_PDB_2019 0x142a25250: fVATSDOFRange. One definition, two functions: its dynamic initializer 0x142a25250 and its atexit
// destructor 0x142b9b7b0.
SettingT<GameSettingCollection> fVATSDOFRange("fVATSDOFRange", 300.0f);
}   // namespace f4m_142b9b7b0

// @f4 0x142b9b7e0
// `dynamic atexit destructor for 'fVATSDestructibleMult''
namespace f4m_142b9b7f0 {
// src: PC_PDB_2019 0x142a252c0: fVATSDestructibleMult. One definition, two functions: its dynamic initializer 0x142a252c0 and its atexit
// destructor 0x142b9b7f0.
SettingT<GameSettingCollection> fVATSDestructibleMult("fVATSDestructibleMult", 1.25f);
}   // namespace f4m_142b9b7f0

// @f4 0x142b9b820
// `dynamic atexit destructor for 'fVATSDistanceFactor''
namespace f4m_142b9b830 {
// src: PC_PDB_2019 0x142a25330: fVATSDistanceFactor. One definition, two functions: its dynamic initializer 0x142a25330 and its atexit
// destructor 0x142b9b830.
SettingT<GameSettingCollection> fVATSDistanceFactor("fVATSDistanceFactor", 2.0f);
}   // namespace f4m_142b9b830

// @f4 0x142b9b860
// `dynamic atexit destructor for 'fVATSH2HWarpDistanceMult''
namespace f4m_142b9b870 {
// src: PC_PDB_2019 0x142a253a0: fVATSH2HWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a253a0 and its atexit
// destructor 0x142b9b870.
SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult("fVATSH2HWarpDistanceMult", 0.5f);
}   // namespace f4m_142b9b870

// @f4 0x142b9b8a0
// `dynamic atexit destructor for 'fVATSHitChanceMult''
namespace f4m_142b9b8b0 {
// src: PC_PDB_2019 0x142a25410: fVATSHitChanceMult. One definition, two functions: its dynamic initializer 0x142a25410 and its atexit
// destructor 0x142b9b8b0.
SettingT<GameSettingCollection> fVATSHitChanceMult("fVATSHitChanceMult", 1.0f);
}   // namespace f4m_142b9b8b0

// @f4 0x142b9b8e0
// `dynamic atexit destructor for 'fVATSImageSpaceTransitionTime''
namespace f4m_142b9b8f0 {
// src: PC_PDB_2019 0x142a25480: fVATSImageSpaceTransitionTime. One definition, two functions: its dynamic initializer 0x142a25480 and its atexit
// destructor 0x142b9b8f0.
SettingT<GameSettingCollection> fVATSImageSpaceTransitionTime("fVATSImageSpaceTransitionTime", 0.15f);
}   // namespace f4m_142b9b8f0

// @f4 0x142b9b920
// `dynamic atexit destructor for 'fVATSMaxChance''
namespace f4m_142b9b930 {
// src: PC_PDB_2019 0x142a254f0: fVATSMaxChance. One definition, two functions: its dynamic initializer 0x142a254f0 and its atexit
// destructor 0x142b9b930.
SettingT<GameSettingCollection> fVATSMaxChance("fVATSMaxChance", 95.0f);
}   // namespace f4m_142b9b930

// @f4 0x142b9b960
// `dynamic atexit destructor for 'fVATSMeleeArmConditionBase''
namespace f4m_142b9b970 {
// src: PC_PDB_2019 0x142a25560: fVATSMeleeArmConditionBase. One definition, two functions: its dynamic initializer 0x142a25560 and its atexit
// destructor 0x142b9b970.
SettingT<GameSettingCollection> fVATSMeleeArmConditionBase("fVATSMeleeArmConditionBase", 0.2f);
}   // namespace f4m_142b9b970

// @f4 0x142b9b9a0
// `dynamic atexit destructor for 'fVATSMeleeArmConditionMult''
namespace f4m_142b9b9b0 {
// src: PC_PDB_2019 0x142a255d0: fVATSMeleeArmConditionMult. One definition, two functions: its dynamic initializer 0x142a255d0 and its atexit
// destructor 0x142b9b9b0.
SettingT<GameSettingCollection> fVATSMeleeArmConditionMult("fVATSMeleeArmConditionMult", 0.8f);
}   // namespace f4m_142b9b9b0

// @f4 0x142b9b9e0
// `dynamic atexit destructor for 'fVATSMeleeChanceMult''
namespace f4m_142b9b9f0 {
// src: PC_PDB_2019 0x142a25640: fVATSMeleeChanceMult. One definition, two functions: its dynamic initializer 0x142a25640 and its atexit
// destructor 0x142b9b9f0.
SettingT<GameSettingCollection> fVATSMeleeChanceMult("fVATSMeleeChanceMult", 1.0f);
}   // namespace f4m_142b9b9f0

// @f4 0x142b9ba20
// `dynamic atexit destructor for 'fVATSMeleeChanceToHit''
namespace f4m_142b9ba30 {
// src: PC_PDB_2019 0x142a256b0: fVATSMeleeChanceToHit. One definition, two functions: its dynamic initializer 0x142a256b0 and its atexit
// destructor 0x142b9ba30.
SettingT<GameSettingCollection> fVATSMeleeChanceToHit("fVATSMeleeChanceToHit", 1.0f);
}   // namespace f4m_142b9ba30

// @f4 0x142b9ba60
// `dynamic atexit destructor for 'fVATSMeleeChanceToSyncKill''
namespace f4m_142b9ba70 {
// src: PC_PDB_2019 0x142a25720: fVATSMeleeChanceToSyncKill. One definition, two functions: its dynamic initializer 0x142a25720 and its atexit
// destructor 0x142b9ba70.
SettingT<GameSettingCollection> fVATSMeleeChanceToSyncKill("fVATSMeleeChanceToSyncKill", 0.2f);
}   // namespace f4m_142b9ba70

// @f4 0x142b9baa0
// `dynamic atexit destructor for 'fVATSMeleeMaxDistance''
namespace f4m_142b9bab0 {
// src: PC_PDB_2019 0x142a25790: fVATSMeleeMaxDistance. One definition, two functions: its dynamic initializer 0x142a25790 and its atexit
// destructor 0x142b9bab0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistance("fVATSMeleeMaxDistance", 400.0f);
}   // namespace f4m_142b9bab0

// @f4 0x142b9bae0
// `dynamic atexit destructor for 'fVATSMeleeMaxDistancePathMult''
namespace f4m_142b9baf0 {
// src: PC_PDB_2019 0x142a25800: fVATSMeleeMaxDistancePathMult. One definition, two functions: its dynamic initializer 0x142a25800 and its atexit
// destructor 0x142b9baf0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistancePathMult("fVATSMeleeMaxDistancePathMult", 1.5f);
}   // namespace f4m_142b9baf0

// @f4 0x142b9bb20
// `dynamic atexit destructor for 'fVATSMeleeReachMult''
namespace f4m_142b9bb30 {
// src: PC_PDB_2019 0x142a25870: fVATSMeleeReachMult. One definition, two functions: its dynamic initializer 0x142a25870 and its atexit
// destructor 0x142b9bb30.
SettingT<GameSettingCollection> fVATSMeleeReachMult("fVATSMeleeReachMult", 2.0f);
}   // namespace f4m_142b9bb30

// @f4 0x142b9bb60
// `dynamic atexit destructor for 'fVATSMeleeValidDistExtension''
namespace f4m_142b9bb70 {
// src: PC_PDB_2019 0x142a258e0: fVATSMeleeValidDistExtension. One definition, two functions: its dynamic initializer 0x142a258e0 and its atexit
// destructor 0x142b9bb70.
SettingT<GameSettingCollection> fVATSMeleeValidDistExtension("fVATSMeleeValidDistExtension", 200.0f);
}   // namespace f4m_142b9bb70

// @f4 0x142b9bba0
// `dynamic atexit destructor for 'fVATSMeleeWarpDistanceMult''
namespace f4m_142b9bbb0 {
// src: PC_PDB_2019 0x142a25950: fVATSMeleeWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a25950 and its atexit
// destructor 0x142b9bbb0.
SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult("fVATSMeleeWarpDistanceMult", 0.5f);
}   // namespace f4m_142b9bbb0

// @f4 0x142b9bbe0
// `dynamic atexit destructor for 'fVATSPlayerDamageMult''
namespace f4m_142b9bbf0 {
// src: PC_PDB_2019 0x142a259c0: fVATSPlayerDamageMult. One definition, two functions: its dynamic initializer 0x142a259c0 and its atexit
// destructor 0x142b9bbf0.
SettingT<GameSettingCollection> fVATSPlayerDamageMult("fVATSPlayerDamageMult", 0.1f);
}   // namespace f4m_142b9bbf0

// @f4 0x142b9bc20
// `dynamic atexit destructor for 'fVATSPlayerMagicTimeSlowdownMult''
namespace f4m_142b9bc30 {
// src: PC_PDB_2019 0x142a25a30: fVATSPlayerMagicTimeSlowdownMult. One definition, two functions: its dynamic initializer 0x142a25a30 and its atexit
// destructor 0x142b9bc30.
SettingT<GameSettingCollection> fVATSPlayerMagicTimeSlowdownMult("fVATSPlayerMagicTimeSlowdownMult", 0.8f);
}   // namespace f4m_142b9bc30

// @f4 0x142b9bc60
// `dynamic atexit destructor for 'fVATSPlayerMenuDamageMult''
namespace f4m_142b9bc70 {
// src: PC_PDB_2019 0x142a25aa0: fVATSPlayerMenuDamageMult. One definition, two functions: its dynamic initializer 0x142a25aa0 and its atexit
// destructor 0x142b9bc70.
SettingT<GameSettingCollection> fVATSPlayerMenuDamageMult("fVATSPlayerMenuDamageMult", 1.0f);
}   // namespace f4m_142b9bc70

// @f4 0x142b9bca0
// `dynamic atexit destructor for 'fVATSRangeSpreadMax''
namespace f4m_142b9bcb0 {
// src: PC_PDB_2019 0x142a25b10: fVATSRangeSpreadMax. One definition, two functions: its dynamic initializer 0x142a25b10 and its atexit
// destructor 0x142b9bcb0.
SettingT<GameSettingCollection> fVATSRangeSpreadMax("fVATSRangeSpreadMax", 2.0f);
}   // namespace f4m_142b9bcb0

// @f4 0x142b9bce0
// `dynamic atexit destructor for 'fVATSRangeSpreadUncertainty''
namespace f4m_142b9bcf0 {
// src: PC_PDB_2019 0x142a25b80: fVATSRangeSpreadUncertainty. One definition, two functions: its dynamic initializer 0x142a25b80 and its atexit
// destructor 0x142b9bcf0.
SettingT<GameSettingCollection> fVATSRangeSpreadUncertainty("fVATSRangeSpreadUncertainty", 0.2f);
}   // namespace f4m_142b9bcf0

// @f4 0x142b9bd20
// `dynamic atexit destructor for 'fVATSSafetyMaxAttackTime''
namespace f4m_142b9bd30 {
// src: PC_PDB_2019 0x142a25bf0: fVATSSafetyMaxAttackTime. One definition, two functions: its dynamic initializer 0x142a25bf0 and its atexit
// destructor 0x142b9bd30.
SettingT<GameSettingCollection> fVATSSafetyMaxAttackTime("fVATSSafetyMaxAttackTime", 8.0f);
}   // namespace f4m_142b9bd30

// @f4 0x142b9bd60
// `dynamic atexit destructor for 'fVATSSafetyMaxReloadTime''
namespace f4m_142b9bd70 {
// src: PC_PDB_2019 0x142a25c60: fVATSSafetyMaxReloadTime. One definition, two functions: its dynamic initializer 0x142a25c60 and its atexit
// destructor 0x142b9bd70.
SettingT<GameSettingCollection> fVATSSafetyMaxReloadTime("fVATSSafetyMaxReloadTime", 4.0f);
}   // namespace f4m_142b9bd70

// @f4 0x142b9bda0
// `dynamic atexit destructor for 'fVATSSafetyMaxSyncAttackTime''
namespace f4m_142b9bdb0 {
// src: PC_PDB_2019 0x142a25cd0: fVATSSafetyMaxSyncAttackTime. One definition, two functions: its dynamic initializer 0x142a25cd0 and its atexit
// destructor 0x142b9bdb0.
SettingT<GameSettingCollection> fVATSSafetyMaxSyncAttackTime("fVATSSafetyMaxSyncAttackTime", 20.0f);
}   // namespace f4m_142b9bdb0

// @f4 0x142b9bde0
// `dynamic atexit destructor for 'fVATSSafetyMaxTime''
namespace f4m_142b9bdf0 {
// src: PC_PDB_2019 0x142a25d40: fVATSSafetyMaxTime. One definition, two functions: its dynamic initializer 0x142a25d40 and its atexit
// destructor 0x142b9bdf0.
SettingT<GameSettingCollection> fVATSSafetyMaxTime("fVATSSafetyMaxTime", 20.0f);
}   // namespace f4m_142b9bdf0

// @f4 0x142b9be20
// `dynamic atexit destructor for 'fVATSSafetyMaxTimeRanged''
namespace f4m_142b9be30 {
// src: PC_PDB_2019 0x142a25db0: fVATSSafetyMaxTimeRanged. One definition, two functions: its dynamic initializer 0x142a25db0 and its atexit
// destructor 0x142b9be30.
SettingT<GameSettingCollection> fVATSSafetyMaxTimeRanged("fVATSSafetyMaxTimeRanged", 6.0f);
}   // namespace f4m_142b9be30

// @f4 0x142b9be60
// `dynamic atexit destructor for 'fVATSScreenPercentFactor''
namespace f4m_142b9be70 {
// src: PC_PDB_2019 0x142a25e20: fVATSScreenPercentFactor. One definition, two functions: its dynamic initializer 0x142a25e20 and its atexit
// destructor 0x142b9be70.
SettingT<GameSettingCollection> fVATSScreenPercentFactor("fVATSScreenPercentFactor", 1.0f);
}   // namespace f4m_142b9be70

// @f4 0x142b9bea0
// `dynamic atexit destructor for 'fVATSSkillFactor''
namespace f4m_142b9beb0 {
// src: PC_PDB_2019 0x142a25e90: fVATSSkillFactor. One definition, two functions: its dynamic initializer 0x142a25e90 and its atexit
// destructor 0x142b9beb0.
SettingT<GameSettingCollection> fVATSSkillFactor("fVATSSkillFactor", 1.0f);
}   // namespace f4m_142b9beb0

// @f4 0x142b9bee0
// `dynamic atexit destructor for 'fVATSSpreadMult''
namespace f4m_142b9bef0 {
// src: PC_PDB_2019 0x142a25f00: fVATSSpreadMult. One definition, two functions: its dynamic initializer 0x142a25f00 and its atexit
// destructor 0x142b9bef0.
SettingT<GameSettingCollection> fVATSSpreadMult("fVATSSpreadMult", 1.0f);
}   // namespace f4m_142b9bef0

// @f4 0x142b9bf20
// `dynamic atexit destructor for 'fVATSStealthMult''
namespace f4m_142b9bf30 {
// src: PC_PDB_2019 0x142a25f70: fVATSStealthMult. One definition, two functions: its dynamic initializer 0x142a25f70 and its atexit
// destructor 0x142b9bf30.
SettingT<GameSettingCollection> fVATSStealthMult("fVATSStealthMult", 0.5f);
}   // namespace f4m_142b9bf30

// @f4 0x142b9bf60
// `dynamic atexit destructor for 'fVATSStrangerDistance''
namespace f4m_142b9bf70 {
// src: PC_PDB_2019 0x142a25fe0: fVATSStrangerDistance. One definition, two functions: its dynamic initializer 0x142a25fe0 and its atexit
// destructor 0x142b9bf70.
SettingT<GameSettingCollection> fVATSStrangerDistance("fVATSStrangerDistance", 256.0f);
}   // namespace f4m_142b9bf70

// @f4 0x142b9bfa0
// `dynamic atexit destructor for 'fVATSStrangerMaxDistance''
namespace f4m_142b9bfb0 {
// src: PC_PDB_2019 0x142a26050: fVATSStrangerMaxDistance. One definition, two functions: its dynamic initializer 0x142a26050 and its atexit
// destructor 0x142b9bfb0.
SettingT<GameSettingCollection> fVATSStrangerMaxDistance("fVATSStrangerMaxDistance", 1000.0f);
}   // namespace f4m_142b9bfb0

// @f4 0x142b9bfe0
// `dynamic atexit destructor for 'fVATSStrangerMaxHPPerc''
namespace f4m_142b9bff0 {
// src: PC_PDB_2019 0x142a260c0: fVATSStrangerMaxHPPerc. One definition, two functions: its dynamic initializer 0x142a260c0 and its atexit
// destructor 0x142b9bff0.
SettingT<GameSettingCollection> fVATSStrangerMaxHPPerc("fVATSStrangerMaxHPPerc", 0.0f);
}   // namespace f4m_142b9bff0

// @f4 0x142b9c020
// `dynamic atexit destructor for 'fVATSTargetMaxNavmeshZOffsetAbove''
namespace f4m_142b9c030 {
// src: PC_PDB_2019 0x142a26130: fVATSTargetMaxNavmeshZOffsetAbove. One definition, two functions: its dynamic initializer 0x142a26130 and its atexit
// destructor 0x142b9c030.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetAbove("fVATSTargetMaxNavmeshZOffsetAbove", 200.0f);
}   // namespace f4m_142b9c030

// @f4 0x142b9c060
// `dynamic atexit destructor for 'fVATSTargetMaxNavmeshZOffsetBelow''
namespace f4m_142b9c070 {
// src: PC_PDB_2019 0x142a261a0: fVATSTargetMaxNavmeshZOffsetBelow. One definition, two functions: its dynamic initializer 0x142a261a0 and its atexit
// destructor 0x142b9c070.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetBelow("fVATSTargetMaxNavmeshZOffsetBelow", 30.0f);
}   // namespace f4m_142b9c070

// @f4 0x142b9c0a0
// `dynamic atexit destructor for 'fVATSThrownWeaponRangeMult''
namespace f4m_142b9c0b0 {
// src: PC_PDB_2019 0x142a26210: fVATSThrownWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a26210 and its atexit
// destructor 0x142b9c0b0.
SettingT<GameSettingCollection> fVATSThrownWeaponRangeMult("fVATSThrownWeaponRangeMult", 2.0f);
}   // namespace f4m_142b9c0b0

// @f4 0x142b9c0e0
// `dynamic atexit destructor for 'fWeaponAccuracyConeOfFireNormalizationMax''
namespace f4m_142b9c0f0 {
// src: PC_PDB_2019 0x142a26280: fWeaponAccuracyConeOfFireNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26280 and its atexit
// destructor 0x142b9c0f0.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMax("fWeaponAccuracyConeOfFireNormalizationMax", 20.0f);
}   // namespace f4m_142b9c0f0

// @f4 0x142b9c120
// `dynamic atexit destructor for 'fWeaponAccuracyConeOfFireNormalizationMin''
namespace f4m_142b9c130 {
// src: PC_PDB_2019 0x142a262f0: fWeaponAccuracyConeOfFireNormalizationMin. One definition, two functions: its dynamic initializer 0x142a262f0 and its atexit
// destructor 0x142b9c130.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMin("fWeaponAccuracyConeOfFireNormalizationMin", 0.0f);
}   // namespace f4m_142b9c130

// @f4 0x142b9c160
// `dynamic atexit destructor for 'fWeaponAccuracyConeOfFireWeight''
namespace f4m_142b9c170 {
// src: PC_PDB_2019 0x142a26360: fWeaponAccuracyConeOfFireWeight. One definition, two functions: its dynamic initializer 0x142a26360 and its atexit
// destructor 0x142b9c170.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireWeight("fWeaponAccuracyConeOfFireWeight", 0.6f);
}   // namespace f4m_142b9c170

// @f4 0x142b9c1a0
// `dynamic atexit destructor for 'fWeaponAccuracyFOVNormalizationMax''
namespace f4m_142b9c1b0 {
// src: PC_PDB_2019 0x142a263d0: fWeaponAccuracyFOVNormalizationMax. One definition, two functions: its dynamic initializer 0x142a263d0 and its atexit
// destructor 0x142b9c1b0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMax("fWeaponAccuracyFOVNormalizationMax", 12.0f);
}   // namespace f4m_142b9c1b0

// @f4 0x142b9c1e0
// `dynamic atexit destructor for 'fWeaponAccuracyFOVNormalizationMin''
namespace f4m_142b9c1f0 {
// src: PC_PDB_2019 0x142a26440: fWeaponAccuracyFOVNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26440 and its atexit
// destructor 0x142b9c1f0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMin("fWeaponAccuracyFOVNormalizationMin", 0.0f);
}   // namespace f4m_142b9c1f0

// @f4 0x142b9c220
// `dynamic atexit destructor for 'fWeaponAccuracyFOVWeight''
namespace f4m_142b9c230 {
// src: PC_PDB_2019 0x142a264b0: fWeaponAccuracyFOVWeight. One definition, two functions: its dynamic initializer 0x142a264b0 and its atexit
// destructor 0x142b9c230.
SettingT<GameSettingCollection> fWeaponAccuracyFOVWeight("fWeaponAccuracyFOVWeight", 0.4f);
}   // namespace f4m_142b9c230

// @f4 0x142b9c260
// `dynamic atexit destructor for 'fWeaponAccuracyRecoilNormalizationMax''
namespace f4m_142b9c270 {
// src: PC_PDB_2019 0x142a26520: fWeaponAccuracyRecoilNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26520 and its atexit
// destructor 0x142b9c270.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMax("fWeaponAccuracyRecoilNormalizationMax", 30.0f);
}   // namespace f4m_142b9c270

// @f4 0x142b9c2a0
// `dynamic atexit destructor for 'fWeaponAccuracyRecoilNormalizationMin''
namespace f4m_142b9c2b0 {
// src: PC_PDB_2019 0x142a26590: fWeaponAccuracyRecoilNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26590 and its atexit
// destructor 0x142b9c2b0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMin("fWeaponAccuracyRecoilNormalizationMin", 0.0f);
}   // namespace f4m_142b9c2b0

// @f4 0x142b9c2e0
// `dynamic atexit destructor for 'fWeaponAccuracyRecoilWeight''
namespace f4m_142b9c2f0 {
// src: PC_PDB_2019 0x142a26600: fWeaponAccuracyRecoilWeight. One definition, two functions: its dynamic initializer 0x142a26600 and its atexit
// destructor 0x142b9c2f0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilWeight("fWeaponAccuracyRecoilWeight", 0.2f);
}   // namespace f4m_142b9c2f0

// @f4 0x142b9c320
// `dynamic atexit destructor for 'fWeaponBashMax''
namespace f4m_142b9c330 {
// src: PC_PDB_2019 0x142a26670: fWeaponBashMax. One definition, two functions: its dynamic initializer 0x142a26670 and its atexit
// destructor 0x142b9c330.
SettingT<GameSettingCollection> fWeaponBashMax("fWeaponBashMax", 0.5f);
}   // namespace f4m_142b9c330

// @f4 0x142b9c360
// `dynamic atexit destructor for 'fWeaponBashMin''
namespace f4m_142b9c370 {
// src: PC_PDB_2019 0x142a266e0: fWeaponBashMin. One definition, two functions: its dynamic initializer 0x142a266e0 and its atexit
// destructor 0x142b9c370.
SettingT<GameSettingCollection> fWeaponBashMin("fWeaponBashMin", 0.1f);
}   // namespace f4m_142b9c370

// @f4 0x142b9c3a0
// `dynamic atexit destructor for 'fWeaponBashPCMax''
namespace f4m_142b9c3b0 {
// src: PC_PDB_2019 0x142a26750: fWeaponBashPCMax. One definition, two functions: its dynamic initializer 0x142a26750 and its atexit
// destructor 0x142b9c3b0.
SettingT<GameSettingCollection> fWeaponBashPCMax("fWeaponBashPCMax", 0.5f);
}   // namespace f4m_142b9c3b0

// @f4 0x142b9c3e0
// `dynamic atexit destructor for 'fWeaponBashPCMin''
namespace f4m_142b9c3f0 {
// src: PC_PDB_2019 0x142a267c0: fWeaponBashPCMin. One definition, two functions: its dynamic initializer 0x142a267c0 and its atexit
// destructor 0x142b9c3f0.
SettingT<GameSettingCollection> fWeaponBashPCMin("fWeaponBashPCMin", 0.1f);
}   // namespace f4m_142b9c3f0

// @f4 0x142b9c420
// `dynamic atexit destructor for 'fWeaponBashSkillUseBase''
namespace f4m_142b9c430 {
// src: PC_PDB_2019 0x142a26830: fWeaponBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26830 and its atexit
// destructor 0x142b9c430.
SettingT<GameSettingCollection> fWeaponBashSkillUseBase("fWeaponBashSkillUseBase", 1.0f);
}   // namespace f4m_142b9c430

// @f4 0x142b9c460
// `dynamic atexit destructor for 'fWeaponBashSkillUseMult''
namespace f4m_142b9c470 {
// src: PC_PDB_2019 0x142a268a0: fWeaponBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a268a0 and its atexit
// destructor 0x142b9c470.
SettingT<GameSettingCollection> fWeaponBashSkillUseMult("fWeaponBashSkillUseMult", 0.0f);
}   // namespace f4m_142b9c470

// @f4 0x142b9c4a0
// `dynamic atexit destructor for 'fWeaponBlockSkillUseBase''
namespace f4m_142b9c4b0 {
// src: PC_PDB_2019 0x142a26910: fWeaponBlockSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26910 and its atexit
// destructor 0x142b9c4b0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseBase("fWeaponBlockSkillUseBase", 0.0f);
}   // namespace f4m_142b9c4b0

// @f4 0x142b9c4e0
// `dynamic atexit destructor for 'fWeaponBlockSkillUseMult''
namespace f4m_142b9c4f0 {
// src: PC_PDB_2019 0x142a26980: fWeaponBlockSkillUseMult. One definition, two functions: its dynamic initializer 0x142a26980 and its atexit
// destructor 0x142b9c4f0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseMult("fWeaponBlockSkillUseMult", 1.0f);
}   // namespace f4m_142b9c4f0

// @f4 0x142b9c520
// `dynamic atexit destructor for 'fWeaponClutterKnockBipedScale''
namespace f4m_142b9c530 {
// src: PC_PDB_2019 0x142a269f0: fWeaponClutterKnockBipedScale. One definition, two functions: its dynamic initializer 0x142a269f0 and its atexit
// destructor 0x142b9c530.
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);
}   // namespace f4m_142b9c530

// @f4 0x142b9c560
// `dynamic atexit destructor for 'fWeaponClutterKnockMaxWeaponMass''
namespace f4m_142b9c570 {
// src: PC_PDB_2019 0x142a26a60: fWeaponClutterKnockMaxWeaponMass. One definition, two functions: its dynamic initializer 0x142a26a60 and its atexit
// destructor 0x142b9c570.
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 5.0f);
}   // namespace f4m_142b9c570

// @f4 0x142b9c5a0
// `dynamic atexit destructor for 'fWeaponClutterKnockMinClutterMass''
namespace f4m_142b9c5b0 {
// src: PC_PDB_2019 0x142a26ad0: fWeaponClutterKnockMinClutterMass. One definition, two functions: its dynamic initializer 0x142a26ad0 and its atexit
// destructor 0x142b9c5b0.
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 15.0f);
}   // namespace f4m_142b9c5b0

// @f4 0x142b9c5e0
// `dynamic atexit destructor for 'fWeaponClutterKnockMult''
namespace f4m_142b9c5f0 {
// src: PC_PDB_2019 0x142a26b40: fWeaponClutterKnockMult. One definition, two functions: its dynamic initializer 0x142a26b40 and its atexit
// destructor 0x142b9c5f0.
SettingT<GameSettingCollection> fWeaponClutterKnockMult("fWeaponClutterKnockMult", 750.0f);
}   // namespace f4m_142b9c5f0

// @f4 0x142b9c620
// `dynamic atexit destructor for 'fWeaponConditionJam10''
namespace f4m_142b9c630 {
// src: PC_PDB_2019 0x142a26bb0: fWeaponConditionJam10. One definition, two functions: its dynamic initializer 0x142a26bb0 and its atexit
// destructor 0x142b9c630.
SettingT<GameSettingCollection> fWeaponConditionJam10("fWeaponConditionJam10", 0.0f);
}   // namespace f4m_142b9c630

// @f4 0x142b9c660
// `dynamic atexit destructor for 'fWeaponConditionJam1''
namespace f4m_142b9c670 {
// src: PC_PDB_2019 0x142a26c20: fWeaponConditionJam1. One definition, two functions: its dynamic initializer 0x142a26c20 and its atexit
// destructor 0x142b9c670.
SettingT<GameSettingCollection> fWeaponConditionJam1("fWeaponConditionJam1", 0.4f);
}   // namespace f4m_142b9c670

// @f4 0x142b9c6a0
// `dynamic atexit destructor for 'fWeaponConditionJam2''
namespace f4m_142b9c6b0 {
// src: PC_PDB_2019 0x142a26c90: fWeaponConditionJam2. One definition, two functions: its dynamic initializer 0x142a26c90 and its atexit
// destructor 0x142b9c6b0.
SettingT<GameSettingCollection> fWeaponConditionJam2("fWeaponConditionJam2", 0.2f);
}   // namespace f4m_142b9c6b0

// @f4 0x142b9c6e0
// `dynamic atexit destructor for 'fWeaponConditionJam3''
namespace f4m_142b9c6f0 {
// src: PC_PDB_2019 0x142a26d00: fWeaponConditionJam3. One definition, two functions: its dynamic initializer 0x142a26d00 and its atexit
// destructor 0x142b9c6f0.
SettingT<GameSettingCollection> fWeaponConditionJam3("fWeaponConditionJam3", 0.1f);
}   // namespace f4m_142b9c6f0

// @f4 0x142b9c720
// `dynamic atexit destructor for 'fWeaponConditionJam4''
namespace f4m_142b9c730 {
// src: PC_PDB_2019 0x142a26d70: fWeaponConditionJam4. One definition, two functions: its dynamic initializer 0x142a26d70 and its atexit
// destructor 0x142b9c730.
SettingT<GameSettingCollection> fWeaponConditionJam4("fWeaponConditionJam4", 0.05f);
}   // namespace f4m_142b9c730

// @f4 0x142b9c760
// `dynamic atexit destructor for 'fWeaponConditionJam5''
namespace f4m_142b9c770 {
// src: PC_PDB_2019 0x142a26de0: fWeaponConditionJam5. One definition, two functions: its dynamic initializer 0x142a26de0 and its atexit
// destructor 0x142b9c770.
SettingT<GameSettingCollection> fWeaponConditionJam5("fWeaponConditionJam5", 0.0f);
}   // namespace f4m_142b9c770

// @f4 0x142b9c7a0
// `dynamic atexit destructor for 'fWeaponConditionJam6''
namespace f4m_142b9c7b0 {
// src: PC_PDB_2019 0x142a26e50: fWeaponConditionJam6. One definition, two functions: its dynamic initializer 0x142a26e50 and its atexit
// destructor 0x142b9c7b0.
SettingT<GameSettingCollection> fWeaponConditionJam6("fWeaponConditionJam6", 0.0f);
}   // namespace f4m_142b9c7b0

// @f4 0x142b9c7e0
// `dynamic atexit destructor for 'fWeaponConditionJam7''
namespace f4m_142b9c7f0 {
// src: PC_PDB_2019 0x142a26ec0: fWeaponConditionJam7. One definition, two functions: its dynamic initializer 0x142a26ec0 and its atexit
// destructor 0x142b9c7f0.
SettingT<GameSettingCollection> fWeaponConditionJam7("fWeaponConditionJam7", 0.0f);
}   // namespace f4m_142b9c7f0

// @f4 0x142b9c820
// `dynamic atexit destructor for 'fWeaponConditionJam8''
namespace f4m_142b9c830 {
// src: PC_PDB_2019 0x142a26f30: fWeaponConditionJam8. One definition, two functions: its dynamic initializer 0x142a26f30 and its atexit
// destructor 0x142b9c830.
SettingT<GameSettingCollection> fWeaponConditionJam8("fWeaponConditionJam8", 0.0f);
}   // namespace f4m_142b9c830

// @f4 0x142b9c860
// `dynamic atexit destructor for 'fWeaponConditionJam9''
namespace f4m_142b9c870 {
// src: PC_PDB_2019 0x142a26fa0: fWeaponConditionJam9. One definition, two functions: its dynamic initializer 0x142a26fa0 and its atexit
// destructor 0x142b9c870.
SettingT<GameSettingCollection> fWeaponConditionJam9("fWeaponConditionJam9", 0.0f);
}   // namespace f4m_142b9c870

// @f4 0x142b9c8a0
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire10''
namespace f4m_142b9c8b0 {
// src: PC_PDB_2019 0x142a27010: fWeaponConditionRateOfFire10. One definition, two functions: its dynamic initializer 0x142a27010 and its atexit
// destructor 0x142b9c8b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire10("fWeaponConditionRateOfFire10", 1.0f);
}   // namespace f4m_142b9c8b0

// @f4 0x142b9c8e0
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire1''
namespace f4m_142b9c8f0 {
// src: PC_PDB_2019 0x142a27080: fWeaponConditionRateOfFire1. One definition, two functions: its dynamic initializer 0x142a27080 and its atexit
// destructor 0x142b9c8f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire1("fWeaponConditionRateOfFire1", 0.5f);
}   // namespace f4m_142b9c8f0

// @f4 0x142b9c920
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire2''
namespace f4m_142b9c930 {
// src: PC_PDB_2019 0x142a270f0: fWeaponConditionRateOfFire2. One definition, two functions: its dynamic initializer 0x142a270f0 and its atexit
// destructor 0x142b9c930.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire2("fWeaponConditionRateOfFire2", 0.55f);
}   // namespace f4m_142b9c930

// @f4 0x142b9c960
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire3''
namespace f4m_142b9c970 {
// src: PC_PDB_2019 0x142a27160: fWeaponConditionRateOfFire3. One definition, two functions: its dynamic initializer 0x142a27160 and its atexit
// destructor 0x142b9c970.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire3("fWeaponConditionRateOfFire3", 0.6f);
}   // namespace f4m_142b9c970

// @f4 0x142b9c9a0
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire4''
namespace f4m_142b9c9b0 {
// src: PC_PDB_2019 0x142a271d0: fWeaponConditionRateOfFire4. One definition, two functions: its dynamic initializer 0x142a271d0 and its atexit
// destructor 0x142b9c9b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire4("fWeaponConditionRateOfFire4", 0.65f);
}   // namespace f4m_142b9c9b0

// @f4 0x142b9c9e0
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire5''
namespace f4m_142b9c9f0 {
// src: PC_PDB_2019 0x142a27240: fWeaponConditionRateOfFire5. One definition, two functions: its dynamic initializer 0x142a27240 and its atexit
// destructor 0x142b9c9f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire5("fWeaponConditionRateOfFire5", 0.7f);
}   // namespace f4m_142b9c9f0

// @f4 0x142b9ca20
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire6''
namespace f4m_142b9ca30 {
// src: PC_PDB_2019 0x142a272b0: fWeaponConditionRateOfFire6. One definition, two functions: its dynamic initializer 0x142a272b0 and its atexit
// destructor 0x142b9ca30.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire6("fWeaponConditionRateOfFire6", 0.75f);
}   // namespace f4m_142b9ca30

// @f4 0x142b9ca60
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire7''
namespace f4m_142b9ca70 {
// src: PC_PDB_2019 0x142a27320: fWeaponConditionRateOfFire7. One definition, two functions: its dynamic initializer 0x142a27320 and its atexit
// destructor 0x142b9ca70.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire7("fWeaponConditionRateOfFire7", 0.8f);
}   // namespace f4m_142b9ca70

// @f4 0x142b9caa0
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire8''
namespace f4m_142b9cab0 {
// src: PC_PDB_2019 0x142a27390: fWeaponConditionRateOfFire8. One definition, two functions: its dynamic initializer 0x142a27390 and its atexit
// destructor 0x142b9cab0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire8("fWeaponConditionRateOfFire8", 0.85f);
}   // namespace f4m_142b9cab0

// @f4 0x142b9cae0
// `dynamic atexit destructor for 'fWeaponConditionRateOfFire9''
namespace f4m_142b9caf0 {
// src: PC_PDB_2019 0x142a27400: fWeaponConditionRateOfFire9. One definition, two functions: its dynamic initializer 0x142a27400 and its atexit
// destructor 0x142b9caf0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire9("fWeaponConditionRateOfFire9", 0.9f);
}   // namespace f4m_142b9caf0

// @f4 0x142b9cb20
// `dynamic atexit destructor for 'fWeaponConditionReloadJam10''
namespace f4m_142b9cb30 {
// src: PC_PDB_2019 0x142a27470: fWeaponConditionReloadJam10. One definition, two functions: its dynamic initializer 0x142a27470 and its atexit
// destructor 0x142b9cb30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam10("fWeaponConditionReloadJam10", 0.0f);
}   // namespace f4m_142b9cb30

// @f4 0x142b9cb60
// `dynamic atexit destructor for 'fWeaponConditionReloadJam1''
namespace f4m_142b9cb70 {
// src: PC_PDB_2019 0x142a274e0: fWeaponConditionReloadJam1. One definition, two functions: its dynamic initializer 0x142a274e0 and its atexit
// destructor 0x142b9cb70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam1("fWeaponConditionReloadJam1", 1.0f);
}   // namespace f4m_142b9cb70

// @f4 0x142b9cba0
// `dynamic atexit destructor for 'fWeaponConditionReloadJam2''
namespace f4m_142b9cbb0 {
// src: PC_PDB_2019 0x142a27550: fWeaponConditionReloadJam2. One definition, two functions: its dynamic initializer 0x142a27550 and its atexit
// destructor 0x142b9cbb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam2("fWeaponConditionReloadJam2", 0.75f);
}   // namespace f4m_142b9cbb0

// @f4 0x142b9cbe0
// `dynamic atexit destructor for 'fWeaponConditionReloadJam3''
namespace f4m_142b9cbf0 {
// src: PC_PDB_2019 0x142a275c0: fWeaponConditionReloadJam3. One definition, two functions: its dynamic initializer 0x142a275c0 and its atexit
// destructor 0x142b9cbf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam3("fWeaponConditionReloadJam3", 0.5f);
}   // namespace f4m_142b9cbf0

// @f4 0x142b9cc20
// `dynamic atexit destructor for 'fWeaponConditionReloadJam4''
namespace f4m_142b9cc30 {
// src: PC_PDB_2019 0x142a27630: fWeaponConditionReloadJam4. One definition, two functions: its dynamic initializer 0x142a27630 and its atexit
// destructor 0x142b9cc30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam4("fWeaponConditionReloadJam4", 0.25f);
}   // namespace f4m_142b9cc30

// @f4 0x142b9cc60
// `dynamic atexit destructor for 'fWeaponConditionReloadJam5''
namespace f4m_142b9cc70 {
// src: PC_PDB_2019 0x142a276a0: fWeaponConditionReloadJam5. One definition, two functions: its dynamic initializer 0x142a276a0 and its atexit
// destructor 0x142b9cc70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam5("fWeaponConditionReloadJam5", 0.1f);
}   // namespace f4m_142b9cc70

// @f4 0x142b9cca0
// `dynamic atexit destructor for 'fWeaponConditionReloadJam6''
namespace f4m_142b9ccb0 {
// src: PC_PDB_2019 0x142a27710: fWeaponConditionReloadJam6. One definition, two functions: its dynamic initializer 0x142a27710 and its atexit
// destructor 0x142b9ccb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam6("fWeaponConditionReloadJam6", 0.0f);
}   // namespace f4m_142b9ccb0

// @f4 0x142b9cce0
// `dynamic atexit destructor for 'fWeaponConditionReloadJam7''
namespace f4m_142b9ccf0 {
// src: PC_PDB_2019 0x142a27780: fWeaponConditionReloadJam7. One definition, two functions: its dynamic initializer 0x142a27780 and its atexit
// destructor 0x142b9ccf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam7("fWeaponConditionReloadJam7", 0.0f);
}   // namespace f4m_142b9ccf0

// @f4 0x142b9cd20
// `dynamic atexit destructor for 'fWeaponConditionReloadJam8''
namespace f4m_142b9cd30 {
// src: PC_PDB_2019 0x142a277f0: fWeaponConditionReloadJam8. One definition, two functions: its dynamic initializer 0x142a277f0 and its atexit
// destructor 0x142b9cd30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam8("fWeaponConditionReloadJam8", 0.0f);
}   // namespace f4m_142b9cd30

// @f4 0x142b9cd60
// `dynamic atexit destructor for 'fWeaponConditionReloadJam9''
namespace f4m_142b9cd70 {
// src: PC_PDB_2019 0x142a27860: fWeaponConditionReloadJam9. One definition, two functions: its dynamic initializer 0x142a27860 and its atexit
// destructor 0x142b9cd70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam9("fWeaponConditionReloadJam9", 0.0f);
}   // namespace f4m_142b9cd70

// @f4 0x142b9cda0
// `dynamic atexit destructor for 'fWeaponConditionSpread10''
namespace f4m_142b9cdb0 {
// src: PC_PDB_2019 0x142a278d0: fWeaponConditionSpread10. One definition, two functions: its dynamic initializer 0x142a278d0 and its atexit
// destructor 0x142b9cdb0.
SettingT<GameSettingCollection> fWeaponConditionSpread10("fWeaponConditionSpread10", 0.0f);
}   // namespace f4m_142b9cdb0

// @f4 0x142b9cde0
// `dynamic atexit destructor for 'fWeaponConditionSpread1''
namespace f4m_142b9cdf0 {
// src: PC_PDB_2019 0x142a27940: fWeaponConditionSpread1. One definition, two functions: its dynamic initializer 0x142a27940 and its atexit
// destructor 0x142b9cdf0.
SettingT<GameSettingCollection> fWeaponConditionSpread1("fWeaponConditionSpread1", 1.0f);
}   // namespace f4m_142b9cdf0

// @f4 0x142b9ce20
// `dynamic atexit destructor for 'fWeaponConditionSpread2''
namespace f4m_142b9ce30 {
// src: PC_PDB_2019 0x142a279b0: fWeaponConditionSpread2. One definition, two functions: its dynamic initializer 0x142a279b0 and its atexit
// destructor 0x142b9ce30.
SettingT<GameSettingCollection> fWeaponConditionSpread2("fWeaponConditionSpread2", 0.8f);
}   // namespace f4m_142b9ce30

// @f4 0x142b9ce60
// `dynamic atexit destructor for 'fWeaponConditionSpread3''
namespace f4m_142b9ce70 {
// src: PC_PDB_2019 0x142a27a20: fWeaponConditionSpread3. One definition, two functions: its dynamic initializer 0x142a27a20 and its atexit
// destructor 0x142b9ce70.
SettingT<GameSettingCollection> fWeaponConditionSpread3("fWeaponConditionSpread3", 0.7f);
}   // namespace f4m_142b9ce70

// @f4 0x142b9cea0
// `dynamic atexit destructor for 'fWeaponConditionSpread4''
namespace f4m_142b9ceb0 {
// src: PC_PDB_2019 0x142a27a90: fWeaponConditionSpread4. One definition, two functions: its dynamic initializer 0x142a27a90 and its atexit
// destructor 0x142b9ceb0.
SettingT<GameSettingCollection> fWeaponConditionSpread4("fWeaponConditionSpread4", 0.6f);
}   // namespace f4m_142b9ceb0

// @f4 0x142b9cee0
// `dynamic atexit destructor for 'fWeaponConditionSpread5''
namespace f4m_142b9cef0 {
// src: PC_PDB_2019 0x142a27b00: fWeaponConditionSpread5. One definition, two functions: its dynamic initializer 0x142a27b00 and its atexit
// destructor 0x142b9cef0.
SettingT<GameSettingCollection> fWeaponConditionSpread5("fWeaponConditionSpread5", 0.5f);
}   // namespace f4m_142b9cef0

// @f4 0x142b9cf20
// `dynamic atexit destructor for 'fWeaponConditionSpread6''
namespace f4m_142b9cf30 {
// src: PC_PDB_2019 0x142a27b70: fWeaponConditionSpread6. One definition, two functions: its dynamic initializer 0x142a27b70 and its atexit
// destructor 0x142b9cf30.
SettingT<GameSettingCollection> fWeaponConditionSpread6("fWeaponConditionSpread6", 0.4f);
}   // namespace f4m_142b9cf30

// @f4 0x142b9cf60
// `dynamic atexit destructor for 'fWeaponConditionSpread7''
namespace f4m_142b9cf70 {
// src: PC_PDB_2019 0x142a27be0: fWeaponConditionSpread7. One definition, two functions: its dynamic initializer 0x142a27be0 and its atexit
// destructor 0x142b9cf70.
SettingT<GameSettingCollection> fWeaponConditionSpread7("fWeaponConditionSpread7", 0.3f);
}   // namespace f4m_142b9cf70

// @f4 0x142b9cfa0
// `dynamic atexit destructor for 'fWeaponConditionSpread8''
namespace f4m_142b9cfb0 {
// src: PC_PDB_2019 0x142a27c50: fWeaponConditionSpread8. One definition, two functions: its dynamic initializer 0x142a27c50 and its atexit
// destructor 0x142b9cfb0.
SettingT<GameSettingCollection> fWeaponConditionSpread8("fWeaponConditionSpread8", 0.2f);
}   // namespace f4m_142b9cfb0

// @f4 0x142b9cfe0
// `dynamic atexit destructor for 'fWeaponConditionSpread9''
namespace f4m_142b9cff0 {
// src: PC_PDB_2019 0x142a27cc0: fWeaponConditionSpread9. One definition, two functions: its dynamic initializer 0x142a27cc0 and its atexit
// destructor 0x142b9cff0.
SettingT<GameSettingCollection> fWeaponConditionSpread9("fWeaponConditionSpread9", 0.1f);
}   // namespace f4m_142b9cff0

// @f4 0x142b9d020
// `dynamic atexit destructor for 'fWeaponTwoHandedAnimationSpeedMult''
namespace f4m_142b9d030 {
// src: PC_PDB_2019 0x142a27d30: fWeaponTwoHandedAnimationSpeedMult. One definition, two functions: its dynamic initializer 0x142a27d30 and its atexit
// destructor 0x142b9d030.
SettingT<GameSettingCollection> fWeaponTwoHandedAnimationSpeedMult("fWeaponTwoHandedAnimationSpeedMult", 1.5f);
}   // namespace f4m_142b9d030

// @f4 0x142b9d060
// `dynamic atexit destructor for 'iAICombatMaxAllySummonCount''
namespace f4m_142b9d070 {
// src: PC_PDB_2019 0x142a27da0: iAICombatMaxAllySummonCount. One definition, two functions: its dynamic initializer 0x142a27da0 and its atexit
// destructor 0x142b9d070.
SettingT<GameSettingCollection> iAICombatMaxAllySummonCount("iAICombatMaxAllySummonCount", 3);
}   // namespace f4m_142b9d070

// @f4 0x142b9d0a0
// `dynamic atexit destructor for 'iAICombatMinDetection''
namespace f4m_142b9d0b0 {
// src: PC_PDB_2019 0x142a27e00: iAICombatMinDetection. One definition, two functions: its dynamic initializer 0x142a27e00 and its atexit
// destructor 0x142b9d0b0.
SettingT<GameSettingCollection> iAICombatMinDetection("iAICombatMinDetection", -50);
}   // namespace f4m_142b9d0b0

// @f4 0x142b9d0e0
// `dynamic atexit destructor for 'iAICombatRestoreHealthPercentage''
namespace f4m_142b9d0f0 {
// src: PC_PDB_2019 0x142a27e60: iAICombatRestoreHealthPercentage. One definition, two functions: its dynamic initializer 0x142a27e60 and its atexit
// destructor 0x142b9d0f0.
SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage("iAICombatRestoreHealthPercentage", 30);
}   // namespace f4m_142b9d0f0

// @f4 0x142b9d120
// `dynamic atexit destructor for 'iAICombatRestoreMagickaPercentage''
namespace f4m_142b9d130 {
// src: PC_PDB_2019 0x142a27ec0: iAICombatRestoreMagickaPercentage. One definition, two functions: its dynamic initializer 0x142a27ec0 and its atexit
// destructor 0x142b9d130.
SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage("iAICombatRestoreMagickaPercentage", 30);
}   // namespace f4m_142b9d130

// @f4 0x142b9d160
// `dynamic atexit destructor for 'iAIFleeMaxHitCount''
namespace f4m_142b9d170 {
// src: PC_PDB_2019 0x142a27f20: iAIFleeMaxHitCount. One definition, two functions: its dynamic initializer 0x142a27f20 and its atexit
// destructor 0x142b9d170.
SettingT<GameSettingCollection> iAIFleeMaxHitCount("iAIFleeMaxHitCount", 3);
}   // namespace f4m_142b9d170

// @f4 0x142b9d1a0
// `dynamic atexit destructor for 'iAINPCRacePowerChance''
namespace f4m_142b9d1b0 {
// src: PC_PDB_2019 0x142a27f80: iAINPCRacePowerChance. One definition, two functions: its dynamic initializer 0x142a27f80 and its atexit
// destructor 0x142b9d1b0.
SettingT<GameSettingCollection> iAINPCRacePowerChance("iAINPCRacePowerChance", 5);
}   // namespace f4m_142b9d1b0

// @f4 0x142b9d1e0
// `dynamic atexit destructor for 'iAimingNumIterations''
namespace f4m_142b9d1f0 {
// src: PC_PDB_2019 0x142a27fe0: iAimingNumIterations. One definition, two functions: its dynamic initializer 0x142a27fe0 and its atexit
// destructor 0x142b9d1f0.
SettingT<GameSettingCollection> iAimingNumIterations("iAimingNumIterations", 10);
}   // namespace f4m_142b9d1f0

// @f4 0x142b9d220
// `dynamic atexit destructor for 'iArmorDamageBootsChance''
namespace f4m_142b9d230 {
// src: PC_PDB_2019 0x142a28040: iArmorDamageBootsChance. One definition, two functions: its dynamic initializer 0x142a28040 and its atexit
// destructor 0x142b9d230.
SettingT<GameSettingCollection> iArmorDamageBootsChance("iArmorDamageBootsChance", 10);
}   // namespace f4m_142b9d230

// @f4 0x142b9d260
// `dynamic atexit destructor for 'iArmorDamageCuirassChance''
namespace f4m_142b9d270 {
// src: PC_PDB_2019 0x142a280a0: iArmorDamageCuirassChance. One definition, two functions: its dynamic initializer 0x142a280a0 and its atexit
// destructor 0x142b9d270.
SettingT<GameSettingCollection> iArmorDamageCuirassChance("iArmorDamageCuirassChance", 25);
}   // namespace f4m_142b9d270

// @f4 0x142b9d2a0
// `dynamic atexit destructor for 'iArmorDamageGauntletsChance''
namespace f4m_142b9d2b0 {
// src: PC_PDB_2019 0x142a28100: iArmorDamageGauntletsChance. One definition, two functions: its dynamic initializer 0x142a28100 and its atexit
// destructor 0x142b9d2b0.
SettingT<GameSettingCollection> iArmorDamageGauntletsChance("iArmorDamageGauntletsChance", 10);
}   // namespace f4m_142b9d2b0

// @f4 0x142b9d2e0
// `dynamic atexit destructor for 'iArmorDamageGreavesChance''
namespace f4m_142b9d2f0 {
// src: PC_PDB_2019 0x142a28160: iArmorDamageGreavesChance. One definition, two functions: its dynamic initializer 0x142a28160 and its atexit
// destructor 0x142b9d2f0.
SettingT<GameSettingCollection> iArmorDamageGreavesChance("iArmorDamageGreavesChance", 15);
}   // namespace f4m_142b9d2f0

// @f4 0x142b9d320
// `dynamic atexit destructor for 'iArmorDamageHelmChance''
namespace f4m_142b9d330 {
// src: PC_PDB_2019 0x142a281c0: iArmorDamageHelmChance. One definition, two functions: its dynamic initializer 0x142a281c0 and its atexit
// destructor 0x142b9d330.
SettingT<GameSettingCollection> iArmorDamageHelmChance("iArmorDamageHelmChance", 10);
}   // namespace f4m_142b9d330

// @f4 0x142b9d360
// `dynamic atexit destructor for 'iArmorDamageShieldChance''
namespace f4m_142b9d370 {
// src: PC_PDB_2019 0x142a28220: iArmorDamageShieldChance. One definition, two functions: its dynamic initializer 0x142a28220 and its atexit
// destructor 0x142b9d370.
SettingT<GameSettingCollection> iArmorDamageShieldChance("iArmorDamageShieldChance", 30);
}   // namespace f4m_142b9d370

// @f4 0x142b9d3a0
// `dynamic atexit destructor for 'iArrowInventoryChance''
namespace f4m_142b9d3b0 {
// src: PC_PDB_2019 0x142a28280: iArrowInventoryChance. One definition, two functions: its dynamic initializer 0x142a28280 and its atexit
// destructor 0x142b9d3b0.
SettingT<GameSettingCollection> iArrowInventoryChance("iArrowInventoryChance", 50);
}   // namespace f4m_142b9d3b0

// @f4 0x142b9d3e0
// `dynamic atexit destructor for 'iArrowMaxCount''
namespace f4m_142b9d3f0 {
// src: PC_PDB_2019 0x142a282e0: iArrowMaxCount. One definition, two functions: its dynamic initializer 0x142a282e0 and its atexit
// destructor 0x142b9d3f0.
SettingT<GameSettingCollection> iArrowMaxCount("iArrowMaxCount", 32);
}   // namespace f4m_142b9d3f0

// @f4 0x142b9d420
// `dynamic atexit destructor for 'iAvoidHurtingNonTargetsResponsibility''
namespace f4m_142b9d430 {
// src: PC_PDB_2019 0x142a28340: iAvoidHurtingNonTargetsResponsibility. One definition, two functions: its dynamic initializer 0x142a28340 and its atexit
// destructor 0x142b9d430.
SettingT<GameSettingCollection> iAvoidHurtingNonTargetsResponsibility("iAvoidHurtingNonTargetsResponsibility", 50);
}   // namespace f4m_142b9d430

// @f4 0x142b9d460
// `dynamic atexit destructor for 'iBallisticProjectilePathPickSegments''
namespace f4m_142b9d470 {
// src: PC_PDB_2019 0x142a283a0: iBallisticProjectilePathPickSegments. One definition, two functions: its dynamic initializer 0x142a283a0 and its atexit
// destructor 0x142b9d470.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments("iBallisticProjectilePathPickSegments", 4);
}   // namespace f4m_142b9d470

// @f4 0x142b9d4a0
// `dynamic atexit destructor for 'iBallisticProjectilePathPickSegmentsPlayer''
namespace f4m_142b9d4b0 {
// src: PC_PDB_2019 0x142a28400: iBallisticProjectilePathPickSegmentsPlayer. One definition, two functions: its dynamic initializer 0x142a28400 and its atexit
// destructor 0x142b9d4b0.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer("iBallisticProjectilePathPickSegmentsPlayer", 32);
}   // namespace f4m_142b9d4b0

// @f4 0x142b9d4e0
// `dynamic atexit destructor for 'iBloodSplatterMaxCount''
namespace f4m_142b9d4f0 {
// src: PC_PDB_2019 0x142a28460: iBloodSplatterMaxCount. One definition, two functions: its dynamic initializer 0x142a28460 and its atexit
// destructor 0x142b9d4f0.
SettingT<GameSettingCollection> iBloodSplatterMaxCount("iBloodSplatterMaxCount", 10);
}   // namespace f4m_142b9d4f0

// @f4 0x142b9d520
// `dynamic atexit destructor for 'iCombatCastDrainMinimumValue''
namespace f4m_142b9d530 {
// src: PC_PDB_2019 0x142a284c0: iCombatCastDrainMinimumValue. One definition, two functions: its dynamic initializer 0x142a284c0 and its atexit
// destructor 0x142b9d530.
SettingT<GameSettingCollection> iCombatCastDrainMinimumValue("iCombatCastDrainMinimumValue", 1);
}   // namespace f4m_142b9d530

// @f4 0x142b9d560
// `dynamic atexit destructor for 'iCombatDismemberPartChance''
namespace f4m_142b9d570 {
// src: PC_PDB_2019 0x142a28520: iCombatDismemberPartChance. One definition, two functions: its dynamic initializer 0x142a28520 and its atexit
// destructor 0x142b9d570.
SettingT<GameSettingCollection> iCombatDismemberPartChance("iCombatDismemberPartChance", 25);
}   // namespace f4m_142b9d570

// @f4 0x142b9d5a0
// `dynamic atexit destructor for 'iCombatExplodePartChance''
namespace f4m_142b9d5b0 {
// src: PC_PDB_2019 0x142a28580: iCombatExplodePartChance. One definition, two functions: its dynamic initializer 0x142a28580 and its atexit
// destructor 0x142b9d5b0.
SettingT<GameSettingCollection> iCombatExplodePartChance("iCombatExplodePartChance", 5);
}   // namespace f4m_142b9d5b0

// @f4 0x142b9d5e0
// `dynamic atexit destructor for 'iCombatHighPriorityModifier''
namespace f4m_142b9d5f0 {
// src: PC_PDB_2019 0x142a285e0: iCombatHighPriorityModifier. One definition, two functions: its dynamic initializer 0x142a285e0 and its atexit
// destructor 0x142b9d5f0.
SettingT<GameSettingCollection> iCombatHighPriorityModifier("iCombatHighPriorityModifier", 100);
}   // namespace f4m_142b9d5f0

// @f4 0x142b9d620
// `dynamic atexit destructor for 'iCombatTargetPlayerSoftCap''
namespace f4m_142b9d630 {
// src: PC_PDB_2019 0x142a28640: iCombatTargetPlayerSoftCap. One definition, two functions: its dynamic initializer 0x142a28640 and its atexit
// destructor 0x142b9d630.
SettingT<GameSettingCollection> iCombatTargetPlayerSoftCap("iCombatTargetPlayerSoftCap", 15);
}   // namespace f4m_142b9d630

// @f4 0x142b9d660
// `dynamic atexit destructor for 'iDebrisMaxCount''
namespace f4m_142b9d670 {
// src: PC_PDB_2019 0x142a286a0: iDebrisMaxCount. One definition, two functions: its dynamic initializer 0x142a286a0 and its atexit
// destructor 0x142b9d670.
SettingT<GameSettingCollection> iDebrisMaxCount("iDebrisMaxCount", 25);
}   // namespace f4m_142b9d670

// @f4 0x142b9d6a0
// `dynamic atexit destructor for 'iDismemberBloodDecalCount''
namespace f4m_142b9d6b0 {
// src: PC_PDB_2019 0x142a28700: iDismemberBloodDecalCount. One definition, two functions: its dynamic initializer 0x142a28700 and its atexit
// destructor 0x142b9d6b0.
SettingT<GameSettingCollection> iDismemberBloodDecalCount("iDismemberBloodDecalCount", 10);
}   // namespace f4m_142b9d6b0

// @f4 0x142b9d6e0
// `dynamic atexit destructor for 'iIronSightsDOFMode''
namespace f4m_142b9d6f0 {
// src: PC_PDB_2019 0x142a28760: iIronSightsDOFMode. One definition, two functions: its dynamic initializer 0x142a28760 and its atexit
// destructor 0x142b9d6f0.
SettingT<GameSettingCollection> iIronSightsDOFMode("iIronSightsDOFMode", 1);
}   // namespace f4m_142b9d6f0

// @f4 0x142b9d720
// `dynamic atexit destructor for 'iKillCamLevelOffset''
namespace f4m_142b9d730 {
// src: PC_PDB_2019 0x142a287c0: iKillCamLevelOffset. One definition, two functions: its dynamic initializer 0x142a287c0 and its atexit
// destructor 0x142b9d730.
SettingT<GameSettingCollection> iKillCamLevelOffset("iKillCamLevelOffset", 4);
}   // namespace f4m_142b9d730

// @f4 0x142b9d760
// `dynamic atexit destructor for 'iLargeProjectilePickCount''
namespace f4m_142b9d770 {
// src: PC_PDB_2019 0x142a28820: iLargeProjectilePickCount. One definition, two functions: its dynamic initializer 0x142a28820 and its atexit
// destructor 0x142b9d770.
SettingT<GameSettingCollection> iLargeProjectilePickCount("iLargeProjectilePickCount", 4);
}   // namespace f4m_142b9d770

// @f4 0x142b9d7a0
// `dynamic atexit destructor for 'iMessCrippledLimbExplodeBonus''
namespace f4m_142b9d7b0 {
// src: PC_PDB_2019 0x142a28880: iMessCrippledLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28880 and its atexit
// destructor 0x142b9d7b0.
SettingT<GameSettingCollection> iMessCrippledLimbExplodeBonus("iMessCrippledLimbExplodeBonus", 50);
}   // namespace f4m_142b9d7b0

// @f4 0x142b9d7e0
// `dynamic atexit destructor for 'iMessIntactLimbDismemberChance''
namespace f4m_142b9d7f0 {
// src: PC_PDB_2019 0x142a288e0: iMessIntactLimbDismemberChance. One definition, two functions: its dynamic initializer 0x142a288e0 and its atexit
// destructor 0x142b9d7f0.
SettingT<GameSettingCollection> iMessIntactLimbDismemberChance("iMessIntactLimbDismemberChance", 75);
}   // namespace f4m_142b9d7f0

// @f4 0x142b9d820
// `dynamic atexit destructor for 'iMessIntactLimbExplodeBonus''
namespace f4m_142b9d830 {
// src: PC_PDB_2019 0x142a28940: iMessIntactLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28940 and its atexit
// destructor 0x142b9d830.
SettingT<GameSettingCollection> iMessIntactLimbExplodeBonus("iMessIntactLimbExplodeBonus", 50);
}   // namespace f4m_142b9d830

// @f4 0x142b9d860
// `dynamic atexit destructor for 'iMessTargetedLimbExplodeBonus''
namespace f4m_142b9d870 {
// src: PC_PDB_2019 0x142a289a0: iMessTargetedLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a289a0 and its atexit
// destructor 0x142b9d870.
SettingT<GameSettingCollection> iMessTargetedLimbExplodeBonus("iMessTargetedLimbExplodeBonus", 50);
}   // namespace f4m_142b9d870

// @f4 0x142b9d8a0
// `dynamic atexit destructor for 'iMessTorsoExplodeChance''
namespace f4m_142b9d8b0 {
// src: PC_PDB_2019 0x142a28a00: iMessTorsoExplodeChance. One definition, two functions: its dynamic initializer 0x142a28a00 and its atexit
// destructor 0x142b9d8b0.
SettingT<GameSettingCollection> iMessTorsoExplodeChance("iMessTorsoExplodeChance", 50);
}   // namespace f4m_142b9d8b0

// @f4 0x142b9d8e0
// `dynamic atexit destructor for 'iMineDisarmExperience''
namespace f4m_142b9d8f0 {
// src: PC_PDB_2019 0x142a28a60: iMineDisarmExperience. One definition, two functions: its dynamic initializer 0x142a28a60 and its atexit
// destructor 0x142b9d8f0.
SettingT<GameSettingCollection> iMineDisarmExperience("iMineDisarmExperience", 0);
}   // namespace f4m_142b9d8f0

// @f4 0x142b9d920
// `dynamic atexit destructor for 'iPartialCrippleAV''
namespace f4m_142b9d930 {
// src: PC_PDB_2019 0x142a28ac0: iPartialCrippleAV. One definition, two functions: its dynamic initializer 0x142a28ac0 and its atexit
// destructor 0x142b9d930.
SettingT<GameSettingCollection> iPartialCrippleAV("iPartialCrippleAV", 30);
}   // namespace f4m_142b9d930

// @f4 0x142b9d960
// `dynamic atexit destructor for 'iPerkAttackDisarmChance''
namespace f4m_142b9d970 {
// src: PC_PDB_2019 0x142a28b20: iPerkAttackDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b20 and its atexit
// destructor 0x142b9d970.
SettingT<GameSettingCollection> iPerkAttackDisarmChance("iPerkAttackDisarmChance", 5);
}   // namespace f4m_142b9d970

// @f4 0x142b9d9a0
// `dynamic atexit destructor for 'iPerkBlockDisarmChance''
namespace f4m_142b9d9b0 {
// src: PC_PDB_2019 0x142a28b80: iPerkBlockDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b80 and its atexit
// destructor 0x142b9d9b0.
SettingT<GameSettingCollection> iPerkBlockDisarmChance("iPerkBlockDisarmChance", 5);
}   // namespace f4m_142b9d9b0

// @f4 0x142b9d9e0
// `dynamic atexit destructor for 'iPerkBlockStaggerChance''
namespace f4m_142b9d9f0 {
// src: PC_PDB_2019 0x142a28be0: iPerkBlockStaggerChance. One definition, two functions: its dynamic initializer 0x142a28be0 and its atexit
// destructor 0x142b9d9f0.
SettingT<GameSettingCollection> iPerkBlockStaggerChance("iPerkBlockStaggerChance", 5);
}   // namespace f4m_142b9d9f0

// @f4 0x142b9da20
// `dynamic atexit destructor for 'iPerkGrenadeTrajectorySplineColor''
namespace f4m_142b9da30 {
// src: PC_PDB_2019 0x142a28c40: iPerkGrenadeTrajectorySplineColor. One definition, two functions: its dynamic initializer 0x142a28c40 and its atexit
// destructor 0x142b9da30.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineColor("iPerkGrenadeTrajectorySplineColor", 7076989);
}   // namespace f4m_142b9da30

// @f4 0x142b9da60
// `dynamic atexit destructor for 'iPerkGrenadeTrajectorySplineSliceCount''
namespace f4m_142b9da70 {
// src: PC_PDB_2019 0x142a28ca0: iPerkGrenadeTrajectorySplineSliceCount. One definition, two functions: its dynamic initializer 0x142a28ca0 and its atexit
// destructor 0x142b9da70.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineSliceCount("iPerkGrenadeTrajectorySplineSliceCount", 12);
}   // namespace f4m_142b9da70

// @f4 0x142b9daa0
// `dynamic atexit destructor for 'iPerkGrenadeTrajectoryStartSegmentCount''
namespace f4m_142b9dab0 {
// src: PC_PDB_2019 0x142a28d00: iPerkGrenadeTrajectoryStartSegmentCount. One definition, two functions: its dynamic initializer 0x142a28d00 and its atexit
// destructor 0x142b9dab0.
SettingT<GameSettingCollection> iPerkGrenadeTrajectoryStartSegmentCount("iPerkGrenadeTrajectoryStartSegmentCount", 10);
}   // namespace f4m_142b9dab0

// @f4 0x142b9dae0
// `dynamic atexit destructor for 'iPerkHandToHandBlockRecoilChance''
namespace f4m_142b9daf0 {
// src: PC_PDB_2019 0x142a28d60: iPerkHandToHandBlockRecoilChance. One definition, two functions: its dynamic initializer 0x142a28d60 and its atexit
// destructor 0x142b9daf0.
SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance("iPerkHandToHandBlockRecoilChance", 25);
}   // namespace f4m_142b9daf0

// @f4 0x142b9db20
// `dynamic atexit destructor for 'iPerkLightArmorMasterMinSum''
namespace f4m_142b9db30 {
// src: PC_PDB_2019 0x142a28dc0: iPerkLightArmorMasterMinSum. One definition, two functions: its dynamic initializer 0x142a28dc0 and its atexit
// destructor 0x142b9db30.
SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum("iPerkLightArmorMasterMinSum", 5);
}   // namespace f4m_142b9db30

// @f4 0x142b9db60
// `dynamic atexit destructor for 'iPerkMarksmanKnockdownChance''
namespace f4m_142b9db70 {
// src: PC_PDB_2019 0x142a28e20: iPerkMarksmanKnockdownChance. One definition, two functions: its dynamic initializer 0x142a28e20 and its atexit
// destructor 0x142b9db70.
SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance("iPerkMarksmanKnockdownChance", 5);
}   // namespace f4m_142b9db70

// @f4 0x142b9dba0
// `dynamic atexit destructor for 'iPerkMarksmanParalyzeChance''
namespace f4m_142b9dbb0 {
// src: PC_PDB_2019 0x142a28e80: iPerkMarksmanParalyzeChance. One definition, two functions: its dynamic initializer 0x142a28e80 and its atexit
// destructor 0x142b9dbb0.
SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance("iPerkMarksmanParalyzeChance", 5);
}   // namespace f4m_142b9dbb0

// @f4 0x142b9dbe0
// `dynamic atexit destructor for 'iPlayerCoverPeekIntervalCount''
namespace f4m_142b9dbf0 {
// src: PC_PDB_2019 0x142a28ee0: iPlayerCoverPeekIntervalCount. One definition, two functions: its dynamic initializer 0x142a28ee0 and its atexit
// destructor 0x142b9dbf0.
SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount("iPlayerCoverPeekIntervalCount", 8);
}   // namespace f4m_142b9dbf0

// @f4 0x142b9dc20
// `dynamic atexit destructor for 'iPlayerCoverPeekOverIntervalCount''
namespace f4m_142b9dc30 {
// src: PC_PDB_2019 0x142a28f40: iPlayerCoverPeekOverIntervalCount. One definition, two functions: its dynamic initializer 0x142a28f40 and its atexit
// destructor 0x142b9dc30.
SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount("iPlayerCoverPeekOverIntervalCount", 2);
}   // namespace f4m_142b9dc30

// @f4 0x142b9dc60
// `dynamic atexit destructor for 'iProjectileMaxRefCount''
namespace f4m_142b9dc70 {
// src: PC_PDB_2019 0x142a28fa0: iProjectileMaxRefCount. One definition, two functions: its dynamic initializer 0x142a28fa0 and its atexit
// destructor 0x142b9dc70.
SettingT<GameSettingCollection> iProjectileMaxRefCount("iProjectileMaxRefCount", 15);
}   // namespace f4m_142b9dc70

// @f4 0x142b9dca0
// `dynamic atexit destructor for 'iProjectileMineShooterCanTrigger''
namespace f4m_142b9dcb0 {
// src: PC_PDB_2019 0x142a29000: iProjectileMineShooterCanTrigger. One definition, two functions: its dynamic initializer 0x142a29000 and its atexit
// destructor 0x142b9dcb0.
SettingT<GameSettingCollection> iProjectileMineShooterCanTrigger("iProjectileMineShooterCanTrigger", 0);
}   // namespace f4m_142b9dcb0

// @f4 0x142b9dce0
// `dynamic atexit destructor for 'iStaggerAttackChance''
namespace f4m_142b9dcf0 {
// src: PC_PDB_2019 0x142a29060: iStaggerAttackChance. One definition, two functions: its dynamic initializer 0x142a29060 and its atexit
// destructor 0x142b9dcf0.
SettingT<GameSettingCollection> iStaggerAttackChance("iStaggerAttackChance", 100);
}   // namespace f4m_142b9dcf0

// @f4 0x142b9dd20
// `dynamic atexit destructor for 'iStaggerBlockOffset''
namespace f4m_142b9dd30 {
// src: PC_PDB_2019 0x142a290c0: iStaggerBlockOffset. One definition, two functions: its dynamic initializer 0x142a290c0 and its atexit
// destructor 0x142b9dd30.
SettingT<GameSettingCollection> iStaggerBlockOffset("iStaggerBlockOffset", 1);
}   // namespace f4m_142b9dd30

// @f4 0x142b9dd60
// `dynamic atexit destructor for 'iVATSCameraHitDist''
namespace f4m_142b9dd70 {
// src: PC_PDB_2019 0x142a29120: iVATSCameraHitDist. One definition, two functions: its dynamic initializer 0x142a29120 and its atexit
// destructor 0x142b9dd70.
SettingT<GameSettingCollection> iVATSCameraHitDist("iVATSCameraHitDist", 100);
}   // namespace f4m_142b9dd70

// @f4 0x142b9dda0
// `dynamic atexit destructor for 'iVATSStrangerMaxHP''
namespace f4m_142b9ddb0 {
// src: PC_PDB_2019 0x142a29180: iVATSStrangerMaxHP. One definition, two functions: its dynamic initializer 0x142a29180 and its atexit
// destructor 0x142b9ddb0.
SettingT<GameSettingCollection> iVATSStrangerMaxHP("iVATSStrangerMaxHP", 50);
}   // namespace f4m_142b9ddb0

// @f4 0x142b9dde0
// `dynamic atexit destructor for 'iWeaponCriticalHitDropChance''
namespace f4m_142b9ddf0 {
// src: PC_PDB_2019 0x142a291e0: iWeaponCriticalHitDropChance. One definition, two functions: its dynamic initializer 0x142a291e0 and its atexit
// destructor 0x142b9ddf0.
SettingT<GameSettingCollection> iWeaponCriticalHitDropChance("iWeaponCriticalHitDropChance", 100);
}   // namespace f4m_142b9ddf0

// @f4 0x142b9de20
// `dynamic atexit destructor for 'sActivateCreatureCalmed''
namespace f4m_142b9de30 {
// src: PC_PDB_2019 0x142a29240: sActivateCreatureCalmed. One definition, two functions: its dynamic initializer 0x142a29240 and its atexit
// destructor 0x142b9de30.
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");
}   // namespace f4m_142b9de30

// @f4 0x142b9de60
// `dynamic atexit destructor for 'sActivateNPCCalmed''
namespace f4m_142b9de70 {
// src: PC_PDB_2019 0x142a292a0: sActivateNPCCalmed. One definition, two functions: its dynamic initializer 0x142a292a0 and its atexit
// destructor 0x142b9de70.
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");
}   // namespace f4m_142b9de70

// @f4 0x142b9dea0
// `dynamic atexit destructor for 'sBloodParticleDefault''
namespace f4m_142b9deb0 {
// src: PC_PDB_2019 0x142a29300: sBloodParticleDefault. One definition, two functions: its dynamic initializer 0x142a29300 and its atexit
// destructor 0x142b9deb0.
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");
}   // namespace f4m_142b9deb0

// @f4 0x142b9dee0
// `dynamic atexit destructor for 'sBloodParticleMeleeDefault''
namespace f4m_142b9def0 {
// src: PC_PDB_2019 0x142a29360: sBloodParticleMeleeDefault. One definition, two functions: its dynamic initializer 0x142a29360 and its atexit
// destructor 0x142b9def0.
SettingT<GameSettingCollection> sBloodParticleMeleeDefault("sBloodParticleMeleeDefault", "Effects\\ImpactMeleeBloodSpray01.nif");
}   // namespace f4m_142b9def0

// @f4 0x142b9df20
// `dynamic atexit destructor for 'sBloodSplatterAlpha01OPTFilename''
namespace f4m_142b9df30 {
// src: PC_PDB_2019 0x142a293c0: sBloodSplatterAlpha01OPTFilename. One definition, two functions: its dynamic initializer 0x142a293c0 and its atexit
// destructor 0x142b9df30.
SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename("sBloodSplatterAlpha01OPTFilename", "Textures\\Gore\\ScreenBloodAlpha01OPT.dds");
}   // namespace f4m_142b9df30

// @f4 0x142b9df60
// `dynamic atexit destructor for 'sBloodSplatterColor01OPTFilename''
namespace f4m_142b9df70 {
// src: PC_PDB_2019 0x142a29420: sBloodSplatterColor01OPTFilename. One definition, two functions: its dynamic initializer 0x142a29420 and its atexit
// destructor 0x142b9df70.
SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename("sBloodSplatterColor01OPTFilename", "Textures\\Gore\\ScreenBloodColor01OPT.dds");
}   // namespace f4m_142b9df70

// @f4 0x142b9dfa0
// `dynamic atexit destructor for 'sBloodSplatterFlare01Filename''
namespace f4m_142b9dfb0 {
// src: PC_PDB_2019 0x142a29480: sBloodSplatterFlare01Filename. One definition, two functions: its dynamic initializer 0x142a29480 and its atexit
// destructor 0x142b9dfb0.
SettingT<GameSettingCollection> sBloodSplatterFlare01Filename("sBloodSplatterFlare01Filename", "Textures\\Effects\\FXBloodFlare.dds");
}   // namespace f4m_142b9dfb0

// @f4 0x142b9dfe0
// `dynamic atexit destructor for 'sBloodTextureDefault''
namespace f4m_142b9dff0 {
// src: PC_PDB_2019 0x142a294e0: sBloodTextureDefault. One definition, two functions: its dynamic initializer 0x142a294e0 and its atexit
// destructor 0x142b9dff0.
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");
}   // namespace f4m_142b9dff0

// @f4 0x142b9e020
// `dynamic atexit destructor for 'sDismemberParticleDefault''
namespace f4m_142b9e030 {
// src: PC_PDB_2019 0x142a29540: sDismemberParticleDefault. One definition, two functions: its dynamic initializer 0x142a29540 and its atexit
// destructor 0x142b9e030.
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");
}   // namespace f4m_142b9e030

// @f4 0x142b9e060
// `dynamic atexit destructor for 'sDismemberRobotParticleDefault''
namespace f4m_142b9e070 {
// src: PC_PDB_2019 0x142a295a0: sDismemberRobotParticleDefault. One definition, two functions: its dynamic initializer 0x142a295a0 and its atexit
// destructor 0x142b9e070.
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");
}   // namespace f4m_142b9e070

// @f4 0x142b9e0a0
// `dynamic atexit destructor for 'sImpactParticleConcreteDefault''
namespace f4m_142b9e0b0 {
// src: PC_PDB_2019 0x142a29600: sImpactParticleConcreteDefault. One definition, two functions: its dynamic initializer 0x142a29600 and its atexit
// destructor 0x142b9e0b0.
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");
}   // namespace f4m_142b9e0b0

// @f4 0x142b9e0e0
// `dynamic atexit destructor for 'sImpactParticleMetalDefault''
namespace f4m_142b9e0f0 {
// src: PC_PDB_2019 0x142a29660: sImpactParticleMetalDefault. One definition, two functions: its dynamic initializer 0x142a29660 and its atexit
// destructor 0x142b9e0f0.
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");
}   // namespace f4m_142b9e0f0

// @f4 0x142b9e120
// `dynamic atexit destructor for 'sImpactParticleWoodDefault''
namespace f4m_142b9e130 {
// src: PC_PDB_2019 0x142a296c0: sImpactParticleWoodDefault. One definition, two functions: its dynamic initializer 0x142a296c0 and its atexit
// destructor 0x142b9e130.
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");
}   // namespace f4m_142b9e130

// @f4 0x142b9e160
// `dynamic atexit destructor for 'sNormalWeaponsResisted''
namespace f4m_142b9e170 {
// src: PC_PDB_2019 0x142a29720: sNormalWeaponsResisted. One definition, two functions: its dynamic initializer 0x142a29720 and its atexit
// destructor 0x142b9e170.
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
}   // namespace f4m_142b9e170
