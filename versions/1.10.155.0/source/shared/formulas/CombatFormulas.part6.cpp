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
