#pragma once
#include "bsmain/iomanagerdef.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgsblockbashdata.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgsinstancenamingrulesform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"

class ActorValueInfo;
class AlchemyItem;
class BGSAimModel;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSImpactData;
class BGSImpactDataSet;
class BGSKeyword;
class BGSMaterialSwap;
class BGSProjectile;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class BGSZoomData;
class BSFixedString;
class BSTArrayHeapAllocator;
class EnchantmentItem;
class NiAVObject;
class Projectile;
class QueuedFile;
class SpellItem;
class TESAmmo;
class TESFile;
class TESForm;
class TESLevItem;
class TESObjectREFR;
class TESObjectWEAP;
class WeaponFiredEvent;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> class BGSObjectInstanceT;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BGSTypedFormValuePair { union SharedVal; }
namespace BSStreamer { class ScrapStreamer; }

class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon, public TESEnchantableForm, public BGSDestructibleObjectForm, public BGSEquipType, public BGSPreloadable, public BGSMessageIcon, public BGSPickupPutdownSounds, public BGSBlockBashData, public BGSKeywordForm, public TESDescription, public BGSInstanceNamingRulesForm {
public:
    struct RangedData {
        RangedData();
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        bool operator==(const TESObjectWEAP::RangedData & arCompare) const;
        bool operator!=(const TESObjectWEAP::RangedData & arCompare) const;
        BGSProjectile * pOverrideProjectile;  // 0x0
        float fFireSeconds;  // 0x8
        float fFiringRumbleLeftMotorStrength;  // 0xc
        float fFiringRumbleRightMotorStrength;  // 0x10
        float fFiringRumbleDuration;  // 0x14
        float fReloadSeconds;  // 0x18
        float fBoltChargeSeconds;  // 0x1c
        float fSightedTransitionSeconds;  // 0x20
        unsigned int fRumblePeriod;  // 0x24
        WEAPON_RUMBLE_PATTERN eRumblePattern;  // 0x28
        unsigned char cNumProjectiles;  // 0x2c
    };
    struct InstanceData : public TBO_InstanceData {
        InstanceData();
        virtual ~InstanceData();
        const TESObjectWEAP::InstanceData & operator=(const TESObjectWEAP::InstanceData & arData);
        bool operator==(const TESObjectWEAP::InstanceData & arCompare) const;
        bool operator!=(const TESObjectWEAP::InstanceData &) const;
        void Clear();
        void SetupBowData(const TESObjectWEAP::RangedData & arRangedData);
        bool GetFlags(unsigned int auiFlags) const;
        void SetFlags(unsigned int auiFlags, bool abVal);
        virtual BGSKeywordForm * GetKeywordData() const;
        virtual void CreateKeywordData();
        virtual void DeleteKeywordData();
        virtual BGSBlockBashData * GetBlockBashData() const;
        virtual void CreateBlockBashData();
        virtual void DeleteBlockBashData();
        virtual BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> * GetEnchantmentArray() const;
        virtual void CreateEnchantmentArray();
        virtual void DeleteEnchantmentArray();
        virtual BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> * GetMaterialSwapArray() const;
        virtual void CreateMaterialSwapArray();
        virtual void DeleteMaterialSwapArray();
        virtual float GetWeight() const;
        virtual int GetValue() const;
        virtual float GetColorRemappingIndex() const;
        virtual void PostApplyMods(const TESBoundObject * apObj);
        virtual void PostAttach3D(NiAVObject * ap3D, TESObjectREFR * apRef) const;
        BGSSoundDescriptorForm * pAttackSound;  // 0x10
        BGSSoundDescriptorForm * pAttackSound2D;  // 0x18
        BGSSoundDescriptorForm * pAttackLoop;  // 0x20
        BGSSoundDescriptorForm * pAttackFailSound;  // 0x28
        BGSSoundDescriptorForm * pIdleSound;  // 0x30
        BGSSoundDescriptorForm * pEquipSound;  // 0x38
        BGSSoundDescriptorForm * pUnEquipSound;  // 0x40
        BGSSoundDescriptorForm * pFastEquipSound;  // 0x48
        BGSBlockBashData * pBlockBashData;  // 0x50
        BGSImpactDataSet * pImpactDataSet;  // 0x58
        TESLevItem * pNPCAddAmmoList;  // 0x60
        TESAmmo * pAmmo;  // 0x68
        BGSEquipSlot * pEquipSlot;  // 0x70
        SpellItem * pEffect;  // 0x78
        BGSKeywordForm * pKeywords;  // 0x80
        BGSAimModel * pAimModel;  // 0x88
        BGSZoomData * pZoomData;  // 0x90
        TESObjectWEAP::RangedData * pRangedData;  // 0x98
        BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> * pEnchantments;  // 0xa0
        BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> * pMaterialSwapA;  // 0xa8
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pDamageTypesA;  // 0xb0
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pActorValuesA;  // 0xb8
        float fAttackSeconds;  // 0xc0
        float fReloadSpeed;  // 0xc4
        float fSpeed;  // 0xc8
        float fReach;  // 0xcc
        float fMinRange;  // 0xd0
        float fMaxRange;  // 0xd4
        float fAttackDelaySec;  // 0xd8
        float fDamageToWeaponMult;  // 0xdc
        float fOutOfRangeDamageMult;  // 0xe0
        float fSecondaryDamage;  // 0xe4
        float fCriticalChargeBonus;  // 0xe8
        float fWeight;  // 0xec
        float fSoundLevelMult;  // 0xf0
        float fAttackActionPointCost;  // 0xf4
        float fFullPowerSeconds;  // 0xf8
        float fMinPowerPerShot;  // 0xfc
        float fColorRemappingIndex;  // 0x100
        float fCriticalDamageMult;  // 0x104
        STAGGER_MAGNITUDE eStaggerValue;  // 0x108
        unsigned int uiValue;  // 0x10c
        unsigned int uiFlags;  // 0x110
        SOUND_LEVEL eSoundLevel;  // 0x114
        WEAPONHITBEHAVIOR eHitBehavior;  // 0x118
        ActorValueInfo * pSkill;  // 0x120
        ActorValueInfo * pResistance;  // 0x128
        unsigned short usAmmoCapacity;  // 0x130
        unsigned short usAttackDamage;  // 0x132
        unsigned short usRank;  // 0x134
        unsigned char cAccuracyBonus;  // 0x136
        char eType;  // 0x137
    };
    struct Data : public TESObjectWEAP::InstanceData {
        void Save() const;
        void Load(TESFile * apFile);
        void LoadCriticalData(TESFile * apFile);
        void Init(TESObjectWEAP * apOwner);
    };
    static bool QAutomaticWeaponCombinationS();
    static void SetAutomaticWeaponCombinationS(bool val);
    static void RegisterWeaponFiredEvent(BSTEventSink<WeaponFiredEvent> * apSink);
    static void UnregisterWeaponFiredEvent(BSTEventSink<WeaponFiredEvent> * apSink);
    static void SendWeaponFiredEvent(WeaponFiredEvent & arEvt);
    static void EjectShellCasing(TESObjectREFR & arSource, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    TESObjectWEAP();
    virtual ~TESObjectWEAP();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    void CopyHelper(TESObjectWEAP * apCopy);
    void CopyFromTemplate();
    virtual TESFile * GetDescriptionOwnerFile() const;
    virtual TBO_InstanceData * CreateInstanceData(const TBO_InstanceData * apCopyFrom) const;
    virtual BGSKeyword * GetDefaultKeyword() const;
    const TESObjectWEAP::InstanceData & QWeaponData() const;
    virtual const TESObjectWEAP::InstanceData * GetBaseInstanceData() const;
    virtual BGSEquipSlot * GetEquipSlot(const TBO_InstanceData * apData) const;
    unsigned short QAttackDamage(const TESObjectWEAP::InstanceData * apData) const;
    void SetAttackDamage(unsigned short ausDamage);
    unsigned int GetFormValue() const;
    void SetFormValue(unsigned int auiValue);
    float GetFormWeight() const;
    void SetFormWeight(float afWeight);
    float GetReloadSpeed(const TESObjectWEAP::InstanceData * apData) const;
    void SetReloadSpeed(float);
    float GetSpeed(const TESObjectWEAP::InstanceData * apData) const;
    void SetSpeed(float afVal);
    float GetAttackDelay(const TESObjectWEAP::InstanceData * apData) const;
    void SetAttackDelay(float afVal);
    float GetAttackDelayTime(const TESObjectWEAP::InstanceData * apData) const;
    float GetReach(const TESObjectWEAP::InstanceData * apData) const;
    void SetReach(float afVal);
    bool IsAutomaticWeapon(const TESObjectWEAP::InstanceData * apData) const;
    void SetAutomaticWeapon(bool abVal);
    bool HasScope(const TESObjectWEAP::InstanceData * apData) const;
    void SetHasScope(bool abVal);
    bool GetCantDrop(const TESObjectWEAP::InstanceData * apData) const;
    void SetCantDrop(bool abVal);
    bool GetHideBackpack() const;
    void SetHideBackpack(bool abVal);
    bool IsEmbeddedWeapon() const;
    void SetEmbeddedWeapon(bool);
    BGSMod::Attachment::Mod * QEmbeddedWeaponMod() const;
    static TESObjectWEAP * FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod * apMod, BGSEquipSlot * apSlot, BSScrapArray<TESObjectWEAP *> * apAllMatchingA);
    unsigned int GetAccuracyBonus(const TESObjectWEAP::InstanceData * apData) const;
    void SetAccuracyBonus(unsigned int auiVal);
    float GetAttackActionPointCost(const TESObjectWEAP::InstanceData * apData) const;
    void SetAttackActionPointCost(float afVal);
    float GetFullPowerSeconds(const TESObjectWEAP::InstanceData * apData) const;
    void SetFullPowerSeconds(float);
    float GetMinPowerPerShot(const TESObjectWEAP::InstanceData * apData) const;
    void SetMinPowerPerShot(float);
    float GetAttackSeconds(const TESObjectWEAP::InstanceData * apData) const;
    void SetAttackSeconds(float afVal);
    float GetAttackTime(const TESObjectWEAP::InstanceData * apData) const;
    float GetFireSeconds(const TESObjectWEAP::InstanceData * apData) const;
    void SetFireSeconds(float afVal);
    float GetFireTime(const TESObjectWEAP::InstanceData * apData) const;
    float GetReloadSeconds(const TESObjectWEAP::InstanceData * apData) const;
    void SetReloadSeconds(float afSeconds);
    float GetReloadTime(const TESObjectWEAP::InstanceData * apData) const;
    float GetBoltChargeSeconds(const TESObjectWEAP::InstanceData * apData) const;
    void SetBoltChargeSeconds(float afSeconds);
    float GetBoltChargeTime(const TESObjectWEAP::InstanceData * apData) const;
    float GetSightedTransitionSeconds(const TESObjectWEAP::InstanceData * apData) const;
    void SetSightedTransitionSeconds(float afSeconds);
    unsigned char GetNumProjectiles(const TESObjectWEAP::InstanceData * apData) const;
    void SetNumProjectiles(unsigned char aucProjectiles);
    BGSProjectile * GetOverrideProjectile(const TESObjectWEAP::InstanceData * apData) const;
    BGSProjectile * GetProjectile(const TESAmmo * apAmmo, const TESObjectWEAP::InstanceData * apData) const;
    void SetOverrideProjectile(BGSProjectile * apProj);
    float GetIronSightFOV(const TESObjectWEAP::InstanceData * apData) const;
    void SetIronSightFOV(float afVal);
    float CalcSightsAdjustedFOV(float afDefaultFOV, const TESObjectWEAP::InstanceData * apData) const;
    static float QDefaultFOVMult();
    float GetCriticalDamageMult(const TESObjectWEAP::InstanceData * apData) const;
    void SetCriticalDamageMult(float afVal);
    float GetCriticalChargeBonus(const TESObjectWEAP::InstanceData * apData) const;
    void SetCriticalChargeBonus(float afVal);
    SpellItem * GetCriticalEffect(const TESObjectWEAP::InstanceData * apData) const;
    void SetCriticalEffect(SpellItem * apVal);
    bool GetCriticalEffectOnDeath(const TESObjectWEAP::InstanceData * apData) const;
    void SetCriticalEffectOnDeath(bool abVal);
    void CollectSoundKeywords(BSScrapArray<const BGSKeyword *> & arOutArray, const TESObjectWEAP::InstanceData * apData) const;
    BGSSoundDescriptorForm * GetAttackSound(const TESObjectWEAP::InstanceData * apData) const;
    void SetAttackSound(BGSSoundDescriptorForm * apSnd);
    BGSSoundDescriptorForm * GetAttackSound2D(const TESObjectWEAP::InstanceData * apData) const;
    void SetAttackSound2D(BGSSoundDescriptorForm * apSnd);
    BGSSoundDescriptorForm * GetAttackLoop(const TESObjectWEAP::InstanceData * apData) const;
    void SetAttackLoop(BGSSoundDescriptorForm * apSnd);
    BGSSoundDescriptorForm * GetAttackFailSound(const TESObjectWEAP::InstanceData * apData) const;
    void SetAttackFailSound(BGSSoundDescriptorForm * apSnd);
    BGSSoundDescriptorForm * GetIdleSound(const TESObjectWEAP::InstanceData * apData) const;
    void SetIdleSound(BGSSoundDescriptorForm * apSnd);
    BGSSoundDescriptorForm * GetEquipSound(const TESObjectWEAP::InstanceData * apData) const;
    void SetEquipSound(BGSSoundDescriptorForm * apSnd);
    BGSSoundDescriptorForm * GetUnEquipSound(const TESObjectWEAP::InstanceData * apData) const;
    void SetUnEquipSound(BGSSoundDescriptorForm * apSnd);
    BGSSoundDescriptorForm * GetFastEquipSound(const TESObjectWEAP::InstanceData * apData) const;
    void SetFastEquipSound(BGSSoundDescriptorForm * apSnd);
    float GetMinRange(const TESObjectWEAP::InstanceData * apData) const;
    void SetMinRange(float afRange);
    float GetMaxRange(const TESObjectWEAP::InstanceData * apData) const;
    void SetMaxRange(float afRange);
    float QOutOfRangeDamageMult(const TESObjectWEAP::InstanceData * apData) const;
    void SetOutOfRangeDamageMult(float afMult);
    float GetFiringRumbleLeftMotorStrength() const;
    void SetFiringRumbleLeftMotorStrength(float afStrength);
    float GetFiringRumbleRightMotorStrength() const;
    void SetFiringRumbleRightMotorStrength(float afStrength);
    float GetFiringRumbleDuration() const;
    void SetFiringRumbleDuration(float afDuration);
    unsigned int GetFiringRumblePeriod() const;
    void SetFiringRumblePeriod(unsigned int afRumblePeriod);
    WEAPON_RUMBLE_PATTERN GetRumblePattern() const;
    void SetRumblePattern(WEAPON_RUMBLE_PATTERN aeRP);
    BGSImpactDataSet * GetImpactDataSet(const TESObjectWEAP::InstanceData * apData) const;
    void SetImpactDataSet(BGSImpactDataSet * apSet);
    WEAPONHITBEHAVIOR GetHitBehavior(const TESObjectWEAP::InstanceData * apData) const;
    void SetHitBehavior(WEAPONHITBEHAVIOR aeHB);
    BGSModelMaterialSwap * Get1stPersonModel() const;
    void Set1stPersonModel(BGSModelMaterialSwap * apModel);
    float QColorRemappingIndex() const;
    void SetColorRemappingIndex(float);
    BGSTextureSet * GetDecalTextureSet(unsigned int aehkMatType, const TESObjectWEAP::InstanceData * apData) const;
    BGSImpactData * GetImpactData(unsigned int aehkMatType, const TESObjectWEAP::InstanceData * apData) const;
    int GetDamagePerSecond(TESObjectWEAP::InstanceData * apData) const;
    float GetStaggerArmorRating() const;
    const ActorValueInfo * QWeaponSkill(const TESObjectWEAP::InstanceData * apData) const;
    const ActorValueInfo * QWeaponResistance(const TESObjectWEAP::InstanceData * apData) const;
    unsigned short QRank(const TESObjectWEAP::InstanceData *) const;
    WEAPON_TYPE QWeaponType() const;
    void SetWeaponType(WEAPON_TYPE aeType);
    static bool IsTwoHandedWeapon(WEAPON_TYPE aeType);
    bool IsTwoHandedWeapon() const;
    static bool IsOneHandedWeapon(WEAPON_TYPE aeType);
    bool IsOneHandedWeapon() const;
    static bool IsMeleeWeapon(WEAPON_TYPE aeType);
    bool IsMeleeWeapon() const;
    bool IsRangedWeapon() const;
    bool IsGunWeapon() const;
    bool IsVariablePowerWeapon(const TESObjectWEAP::InstanceData * apData) const;
    bool IsThrownWeapon() const;
    bool GetIgnoreResist(const TESObjectWEAP::InstanceData * apData) const;
    void SetIgnoreResist(bool abVal);
    virtual bool GetPlayable(const TBO_InstanceData * apData) const;
    bool GetIsPlayable(const TESObjectWEAP::InstanceData * apData) const;
    void SetIsPlayable(bool abVal);
    bool GetIsPlayerOnly(const TESObjectWEAP::InstanceData * apData) const;
    void SetIsPlayerOnly(bool abVal);
    bool GetIsMinorCrime(const TESObjectWEAP::InstanceData * apData) const;
    void SetIsMinorCrime(bool abVal);
    bool GetIsRangeFixed(const TESObjectWEAP::InstanceData * apData) const;
    void SetIsRangeFixed(bool abVal);
    bool GetPreventUseInNormalCombat() const;
    void SetPreventUseInNormalCombat(bool abVal);
    bool GetNPCsUseAmmo(const TESObjectWEAP::InstanceData * apData) const;
    void SetNPCsUseAmmo(bool abVal);
    bool GetNoJamAfterReload() const;
    void SetNoJamAfterReload(bool abVal);
    bool GetOverrideDamageToWeaponMult() const;
    void SetOverrideDamageToWeaponMult(bool abVal);
    bool GetAlternateRumble(const TESObjectWEAP::InstanceData * apData) const;
    void SetAlternateRumble(bool abVal);
    bool GetNonHostile(const TESObjectWEAP::InstanceData * apData) const;
    void SetNonHostile(bool abVal);
    bool GetBoundWeapon() const;
    void SetBoundWeapon(bool abVal);
    float GetDamageToWeaponMult() const;
    void SetDamageToWeaponMult(float afNewMult);
    STAGGER_MAGNITUDE QStaggerValue(const TESObjectWEAP::InstanceData * apData) const;
    void SetStaggerValue(STAGGER_MAGNITUDE aeStagger);
    SOUND_LEVEL GetSoundLevel(const TESObjectWEAP::InstanceData * apData) const;
    int GetSoundLevelValue(const TESObjectWEAP::InstanceData * apData) const;
    float QSoundLevelMult(const TESObjectWEAP::InstanceData * apData) const;
    void SetSoundLevel(SOUND_LEVEL aeValue);
    void SetSoundLevelMult(float afMult);
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const TESObjectWEAP::InstanceData * apData) const;
    WEAPON_ATTACK_TYPE GetWeaponAttackType(const TESObjectWEAP::InstanceData * apData) const;
    const BSFixedString & GetFireNodeName() const;
    NiAVObject * GetFireNode(NiAVObject * apObject, NiAVObject * apWeaponBone, bool abActorShooter) const;
    virtual const char * GetObjectTypeName() const;
    float GetSneakAttackMultiplier() const;
    bool IsBoundWeapon() const;
    TESObjectWEAP * QTemplate() const;
    unsigned short QAmmoCapacity(const TESObjectWEAP::InstanceData * apData) const;
    void SetAmmoCapacity(unsigned short ausCapacity);
    BGSAimModel * QAimModel(const TESObjectWEAP::InstanceData * apData) const;
    void SetAimModel(BGSAimModel * apModel);
    BGSZoomData * QZoomData(const TESObjectWEAP::InstanceData * apData) const;
    void SetZoomData(BGSZoomData * apZoomData);
    TESAmmo * QAmmo(const TESObjectWEAP::InstanceData * apData) const;
    void SetAmmo(TESAmmo * apAmmo);
    TESLevItem * QAddAmmoList(const TESObjectWEAP::InstanceData * apData) const;
    void SetAddAmmoList(TESLevItem * apAmmoList);
    bool QChargingAttack(const TESObjectWEAP::InstanceData * apData) const;
    void SetChargingAttack(bool);
    bool QChargingReload(const TESObjectWEAP::InstanceData * apData) const;
    void SetChargingReload(bool abVal);
    bool QBoltAction(const TESObjectWEAP::InstanceData * apData) const;
    void SetBoltAction(bool abVal);
    bool QDisableShells(const TESObjectWEAP::InstanceData * apData) const;
    void SetDisableShells(bool);
    bool QHoldInputToPower(const TESObjectWEAP::InstanceData * apData) const;
    void SetHoldInputToPower(bool);
    bool QRepeatableSingleFire(const TESObjectWEAP::InstanceData * apData) const;
    void SetRepeatableSingleFire(bool);
    bool QSecondaryWeapon(const TESObjectWEAP::InstanceData * apData) const;
    void SetSecondaryWeapon(bool);
    float QSecondaryDamage(const TESObjectWEAP::InstanceData * apData) const;
    void SetSecondaryDamage(float afDamage);
    static float CalculateAttackDamage(const TESObjectWEAP::InstanceData & arData, const TESAmmo * apAmmo);
    float CalculateAttackDamage(const TESAmmo * apAmmo) const;
    float GetShotsPerSecond(const TESObjectWEAP::InstanceData * apInstanceData) const;
    MELEE_ATTACK_SPEED GetMeleeAttackSpeed() const;
    void SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed);
    static const char * GetMeleeAttackSpeedLabel(MELEE_ATTACK_SPEED aSpeed);
    static void Fire(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, TESObjectREFR * apSource, BGSEquipIndex aEquipIndex, TESAmmo * apAmmo, AlchemyItem * apPoison);
    void SetupBowData(const TESObjectWEAP::RangedData &);
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData * apInstanceData, const TESForm * apUser) const;
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> & arQueued, IO_TASK_PRIORITY aePriority, QueuedFile * apParent, const TBO_InstanceData * apData);
    static bool AutomaticWeaponCombinationS;
public:
    static const unsigned int uiTypeID;
    static const float fDefaultAttackSeconds;
    static const float fDefaultFireSeconds;
    static const float fDefaultReloadSeconds;
    static const float fDefaultBoltChargeSeconds;
    static const float fDefaultFiringRumbleLeftMotorStrength;
    static const float fDefaultFiringRumbleRightMotorStrength;
    static const float fDefaultFiringRumbleDuration;
    static const float fDefaultShotsPerSecond;
    static const float fDefaultSightedTransitionSeconds;
    static const unsigned int fDefaultFiringRumblePeriod;
    static const WEAPON_RUMBLE_PATTERN eDefaultFiringRumblePattern;
    static const unsigned char ucDefaultNumProjectiles;
private:
    TESObjectWEAP::Data WeaponData;  // 0x198
    BGSModelMaterialSwap * p1stPersonModel;  // 0x2d0
    TESObjectWEAP * pTemplate;  // 0x2d8
    BGSMod::Attachment::Mod * pEmbeddedWeaponMod;  // 0x2e0
    BGSAttachParentArray AttachParents;  // 0x2e8
};

class WeaponFiredEvent {
    WeaponFiredEvent(const WeaponFiredEvent &);
public:
    WeaponFiredEvent(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, const NiPointer<TESObjectREFR> & aspShooter, const BSScrapArray<NiPointer<Projectile> > & arLaunchedProjectileA);
    ~WeaponFiredEvent();
private:
    WeaponFiredEvent & operator=(const WeaponFiredEvent &);
public:
    const BGSObjectInstanceT<TESObjectWEAP> & rWeapon;  // 0x0
    const NiPointer<TESObjectREFR> spShooter;  // 0x8
    const BSScrapArray<NiPointer<Projectile> > & rLaunchedProjectileA;  // 0x10
};
