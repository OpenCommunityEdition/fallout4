#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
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

extern const char *weaponTypeString[];

class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon,
        public TESEnchantableForm, public BGSDestructibleObjectForm, public BGSEquipType, public BGSPreloadable,
        public BGSMessageIcon, public BGSPickupPutdownSounds, public BGSBlockBashData, public BGSKeywordForm, public TESDescription,
        public BGSInstanceNamingRulesForm {
public:
    struct RangedData {
        RangedData();
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        bool operator==(const TESObjectWEAP::RangedData &arCompare) const;
        bool operator!=(const TESObjectWEAP::RangedData &arCompare) const { return !(*this == arCompare); }
        BGSProjectile *pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
        float fSightedTransitionSeconds;
        unsigned int fRumblePeriod;
        WEAPON_RUMBLE_PATTERN eRumblePattern;
        unsigned char cNumProjectiles;
    };
    struct InstanceData : public TBO_InstanceData {
        InstanceData();
        virtual ~InstanceData();
        const TESObjectWEAP::InstanceData &operator=(const TESObjectWEAP::InstanceData &arData);
        bool operator==(const TESObjectWEAP::InstanceData &arCompare) const;
        bool operator!=(const TESObjectWEAP::InstanceData &) const;
        void Clear();
        void SetupBowData(const TESObjectWEAP::RangedData &arRangedData);
        bool GetFlags(unsigned int auiFlags) const { return (uiFlags & auiFlags) != 0; }
        void SetFlags(unsigned int auiFlags, bool abVal) {
            if (abVal)
                uiFlags |= auiFlags;
            else
                uiFlags &= ~auiFlags;
        }
        virtual BGSKeywordForm *GetKeywordData() const;
        virtual void CreateKeywordData();
        virtual void DeleteKeywordData();
        virtual BGSBlockBashData *GetBlockBashData() const;
        virtual void CreateBlockBashData();
        virtual void DeleteBlockBashData();
        virtual BSTArray<EnchantmentItem *> *GetEnchantmentArray() const;
        virtual void CreateEnchantmentArray();
        virtual void DeleteEnchantmentArray();
        virtual BSTArray<BGSMaterialSwap *> *GetMaterialSwapArray() const;
        virtual void CreateMaterialSwapArray();
        virtual void DeleteMaterialSwapArray();
        virtual float GetWeight() const;
        virtual int GetValue() const;
        virtual float GetColorRemappingIndex() const;
        virtual void PostApplyMods(const TESBoundObject *apObj);
        virtual void PostAttach3D(NiAVObject *ap3D, TESObjectREFR *apRef) const;

        template <class Functor>
        void ForEachDamageType(const Functor &arFunc) const { BGSTypedFormValuePair::ForEachPair(arFunc, pDamageTypesA); }
        template <class Functor>
        void ForEachActorValue(const Functor &arFunc) const { BGSTypedFormValuePair::ForEachPair(arFunc, pActorValuesA); }

        BGSSoundDescriptorForm *pAttackSound;
        BGSSoundDescriptorForm *pAttackSound2D;
        BGSSoundDescriptorForm *pAttackLoop;
        BGSSoundDescriptorForm *pAttackFailSound;
        BGSSoundDescriptorForm *pIdleSound;
        BGSSoundDescriptorForm *pEquipSound;
        BGSSoundDescriptorForm *pUnEquipSound;
        BGSSoundDescriptorForm *pFastEquipSound;
        BGSBlockBashData *pBlockBashData;
        BGSImpactDataSet *pImpactDataSet;
        TESLevItem *pNPCAddAmmoList;
        TESAmmo *pAmmo;
        BGSEquipSlot *pEquipSlot;
        SpellItem *pEffect;
        BGSKeywordForm *pKeywords;
        BGSAimModel *pAimModel;
        BGSZoomData *pZoomData;
        TESObjectWEAP::RangedData *pRangedData;
        BSTArray<EnchantmentItem *> *pEnchantments;
        BSTArray<BGSMaterialSwap *> *pMaterialSwapA;
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *pDamageTypesA;
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *pActorValuesA;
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
        ActorValueInfo *pSkill;
        ActorValueInfo *pResistance;
        unsigned short usAmmoCapacity;
        unsigned short usAttackDamage;
        unsigned short usRank;
        unsigned char cAccuracyBonus;
        char eType;
    };
    struct Data : public TESObjectWEAP::InstanceData {
        void Save() const;
        void Load(TESFile *apFile);
        void LoadCriticalData(TESFile *apFile);
        void Init(TESObjectWEAP *apOwner);
    };
    static bool QAutomaticWeaponCombinationS() { return AutomaticWeaponCombinationS; }
    static void SetAutomaticWeaponCombinationS(bool val) { AutomaticWeaponCombinationS = val; }
    static void RegisterWeaponFiredEvent(BSTEventSink<WeaponFiredEvent> *apSink);
    static void UnregisterWeaponFiredEvent(BSTEventSink<WeaponFiredEvent> *apSink);
    static void SendWeaponFiredEvent(WeaponFiredEvent &arEvt);
    static void EjectShellCasing(TESObjectREFR &arSource, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex);
    TESObjectWEAP();
    virtual ~TESObjectWEAP();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    void CopyHelper(TESObjectWEAP *apCopy);
    void CopyFromTemplate();
    virtual TESFile *GetDescriptionOwnerFile() const { return pTemplate ? pTemplate->GetFile(-1) : GetFile(-1); }
    virtual TBO_InstanceData *CreateInstanceData(const TBO_InstanceData *apCopyFrom) const;
    virtual BGSKeyword *GetDefaultKeyword() const;
    const TESObjectWEAP::InstanceData &QWeaponData() const { return WeaponData; }
    virtual const TESObjectWEAP::InstanceData *GetBaseInstanceData() const { return &WeaponData; }
    virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *apData) const {
        return apData ? static_cast<const TESObjectWEAP::InstanceData *>(apData)->pEquipSlot : BGSEquipType::pEquipSlot;
    }
    unsigned short QAttackDamage(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->usAttackDamage : WeaponData.usAttackDamage;
    }
    void SetAttackDamage(unsigned short ausDamage) { WeaponData.usAttackDamage = ausDamage; }
    unsigned int GetFormValue() const { return WeaponData.uiValue; }
    void SetFormValue(unsigned int auiValue) { WeaponData.uiValue = auiValue; }
    float GetFormWeight() const { return WeaponData.fWeight; }
    void SetFormWeight(float afWeight) { WeaponData.fWeight = afWeight; }
    float GetReloadSpeed(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fReloadSpeed : WeaponData.fReloadSpeed;
    }
    void SetReloadSpeed(float);
    float GetSpeed(const TESObjectWEAP::InstanceData *apData) const { return apData ? apData->fSpeed : WeaponData.fSpeed; }
    void SetSpeed(float afVal) { WeaponData.fSpeed = afVal; }
    float GetAttackDelay(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fAttackDelaySec : WeaponData.fAttackDelaySec;
    }
    void SetAttackDelay(float afVal) { WeaponData.fAttackDelaySec = afVal; }
    float GetAttackDelayTime(const TESObjectWEAP::InstanceData *apData) const {
        return (apData ? apData->fAttackDelaySec : WeaponData.fAttackDelaySec) / (apData ? apData->fSpeed : WeaponData.fSpeed);
    }
    float GetReach(const TESObjectWEAP::InstanceData *apData) const { return apData ? apData->fReach : WeaponData.fReach; }
    void SetReach(float afVal) { WeaponData.fReach = afVal; }
    bool IsAutomaticWeapon(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x8000) ? true : false) : ((WeaponData.uiFlags & 0x8000) ? true : false);
    }
    void SetAutomaticWeapon(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x8000;
        else
            WeaponData.uiFlags &= ~0x8000;
    }
    bool HasScope(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x200000) ? true : false) : ((WeaponData.uiFlags & 0x200000) ? true : false);
    }
    void SetHasScope(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x200000;
        else
            WeaponData.uiFlags &= ~0x200000;
    }
    bool GetCantDrop(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x20000) ? true : false) : ((WeaponData.uiFlags & 0x20000) ? true : false);
    }
    void SetCantDrop(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x20000;
        else
            WeaponData.uiFlags &= ~0x20000;
    }
    bool GetHideBackpack() const { return (WeaponData.uiFlags &0x40000) != 0; }
    void SetHideBackpack(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x40000;
        else
            WeaponData.uiFlags &= ~0x40000;
    }
    bool IsEmbeddedWeapon() const { return (WeaponData.uiFlags >> 19) & 1; }
    void SetEmbeddedWeapon(bool);
    BGSMod::Attachment::Mod *QEmbeddedWeaponMod() const { return pEmbeddedWeaponMod; }
    static TESObjectWEAP *FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod *apMod, BGSEquipSlot *apSlot,
                                                               BSScrapArray<TESObjectWEAP *> *apAllMatchingA);
    unsigned int GetAccuracyBonus(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->cAccuracyBonus : WeaponData.cAccuracyBonus;
    }
    void SetAccuracyBonus(unsigned int auiVal) { WeaponData.cAccuracyBonus = auiVal; }
    float GetAttackActionPointCost(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fAttackActionPointCost : WeaponData.fAttackActionPointCost;
    }
    void SetAttackActionPointCost(float afVal) { WeaponData.fAttackActionPointCost = afVal; }
    float GetFullPowerSeconds(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fFullPowerSeconds : WeaponData.fFullPowerSeconds;
    }
    void SetFullPowerSeconds(float);
    float GetMinPowerPerShot(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fMinPowerPerShot : WeaponData.fMinPowerPerShot;
    }
    void SetMinPowerPerShot(float);
    float GetAttackSeconds(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fAttackSeconds : WeaponData.fAttackSeconds;
    }
    void SetAttackSeconds(float afVal) { WeaponData.fAttackSeconds = afVal; }
    float GetAttackTime(const TESObjectWEAP::InstanceData *apData) const {
        return (apData ? apData->fAttackSeconds : WeaponData.fAttackSeconds) / (apData ? apData->fSpeed : WeaponData.fSpeed);
    }
    float GetFireSeconds(const TESObjectWEAP::InstanceData *apData) const {
        float fseconds = fDefaultFireSeconds;
        if (apData && apData->pRangedData)
            fseconds = apData->pRangedData->fFireSeconds;
        else if (WeaponData.pRangedData)
            fseconds = WeaponData.pRangedData->fFireSeconds;
        return fseconds;
    }
    void SetFireSeconds(float afVal);
    float GetFireTime(const TESObjectWEAP::InstanceData *apData) const {
        float fval = GetFireSeconds(apData);
        return fval / GetSpeed(apData);
    }
    float GetReloadSeconds(const TESObjectWEAP::InstanceData *apData) const {
        float fseconds = 0.0f;
        if (apData && apData->pRangedData)
            fseconds = apData->pRangedData->fReloadSeconds;
        else if (WeaponData.pRangedData)
            fseconds = WeaponData.pRangedData->fReloadSeconds;
        return fseconds;
    }
    void SetReloadSeconds(float afSeconds);
    float GetReloadTime(const TESObjectWEAP::InstanceData *apData) const {
        float fval = GetReloadSeconds(apData);
        return fval / GetReloadSpeed(apData);
    }
    float GetBoltChargeSeconds(const TESObjectWEAP::InstanceData *apData) const {
        return apData &&
               apData->pRangedData ? apData->pRangedData->fBoltChargeSeconds
                       : (WeaponData.pRangedData ? WeaponData.pRangedData->fBoltChargeSeconds : 0.0f);
    }
    void SetBoltChargeSeconds(float afSeconds);
    float GetBoltChargeTime(const TESObjectWEAP::InstanceData *apData) const {
        return GetBoltChargeSeconds(apData) / GetSpeed(apData);
    }
    float GetSightedTransitionSeconds(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? !apData->pRangedData ? WeaponData.pRangedData ? WeaponData.pRangedData->fSightedTransitionSeconds
                : fDefaultSightedTransitionSeconds : apData->pRangedData->fSightedTransitionSeconds
                : (WeaponData.pRangedData ? WeaponData.pRangedData->fSightedTransitionSeconds : fDefaultSightedTransitionSeconds);
    }
    void SetSightedTransitionSeconds(float afSeconds);
    unsigned char GetNumProjectiles(const TESObjectWEAP::InstanceData *apData) const {
        if (apData && apData->pRangedData)
            return apData->pRangedData->cNumProjectiles;
        else if (WeaponData.pRangedData)
            return WeaponData.pRangedData->cNumProjectiles;
        else
            return ucDefaultNumProjectiles;
    }
    void SetNumProjectiles(unsigned char aucProjectiles);
    BGSProjectile *GetOverrideProjectile(const TESObjectWEAP::InstanceData *apData) const {
        if (apData && apData->pRangedData)
            return apData->pRangedData->pOverrideProjectile;
        else if (WeaponData.pRangedData)
            return WeaponData.pRangedData->pOverrideProjectile;
        else
            return 0;
    }
    BGSProjectile *GetProjectile(const TESAmmo *apAmmo, const TESObjectWEAP::InstanceData *apData) const;
    void SetOverrideProjectile(BGSProjectile *apProj);
    float GetIronSightFOV(const TESObjectWEAP::InstanceData *apData) const;
    void SetIronSightFOV(float afVal);
    float CalcSightsAdjustedFOV(float afDefaultFOV, const TESObjectWEAP::InstanceData *apData) const;
    static float QDefaultFOVMult();
    float GetCriticalDamageMult(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fCriticalDamageMult : WeaponData.fCriticalDamageMult;
    }
    void SetCriticalDamageMult(float afVal) { WeaponData.fCriticalDamageMult = afVal; }
    float GetCriticalChargeBonus(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fCriticalChargeBonus : WeaponData.fCriticalChargeBonus;
    }
    void SetCriticalChargeBonus(float afVal) { WeaponData.fCriticalChargeBonus = afVal; }
    SpellItem *GetCriticalEffect(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pEffect : WeaponData.pEffect;
    }
    void SetCriticalEffect(SpellItem *apVal) { WeaponData.pEffect = apVal; }
    bool GetCriticalEffectOnDeath(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x100) ? true : false) : ((WeaponData.uiFlags & 0x100) ? true : false);
    }
    void SetCriticalEffectOnDeath(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x100;
        else
            WeaponData.uiFlags &= ~0x100;
    }
    void CollectSoundKeywords(BSScrapArray<const BGSKeyword *> &arOutArray, const TESObjectWEAP::InstanceData *apData) const;
    BGSSoundDescriptorForm *GetAttackSound(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pAttackSound : WeaponData.pAttackSound;
    }
    void SetAttackSound(BGSSoundDescriptorForm *apSnd) { WeaponData.pAttackSound = apSnd; }
    BGSSoundDescriptorForm *GetAttackSound2D(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pAttackSound2D : WeaponData.pAttackSound2D;
    }
    void SetAttackSound2D(BGSSoundDescriptorForm *apSnd) { WeaponData.pAttackSound2D = apSnd; }
    BGSSoundDescriptorForm *GetAttackLoop(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pAttackLoop : WeaponData.pAttackLoop;
    }
    void SetAttackLoop(BGSSoundDescriptorForm *apSnd) { WeaponData.pAttackLoop = apSnd; }
    BGSSoundDescriptorForm *GetAttackFailSound(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pAttackFailSound : WeaponData.pAttackFailSound;
    }
    void SetAttackFailSound(BGSSoundDescriptorForm *apSnd) { WeaponData.pAttackFailSound = apSnd; }
    BGSSoundDescriptorForm *GetIdleSound(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pIdleSound : WeaponData.pIdleSound;
    }
    void SetIdleSound(BGSSoundDescriptorForm *apSnd) { WeaponData.pIdleSound = apSnd; }
    BGSSoundDescriptorForm *GetEquipSound(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pEquipSound : WeaponData.pEquipSound;
    }
    void SetEquipSound(BGSSoundDescriptorForm *apSnd) { WeaponData.pEquipSound = apSnd; }
    BGSSoundDescriptorForm *GetUnEquipSound(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pUnEquipSound : WeaponData.pUnEquipSound;
    }
    void SetUnEquipSound(BGSSoundDescriptorForm *apSnd) { WeaponData.pUnEquipSound = apSnd; }
    BGSSoundDescriptorForm *GetFastEquipSound(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pFastEquipSound : WeaponData.pFastEquipSound;
    }
    void SetFastEquipSound(BGSSoundDescriptorForm *apSnd) { WeaponData.pFastEquipSound = apSnd; }
    float GetMinRange(const TESObjectWEAP::InstanceData *apData) const { return apData ? apData->fMinRange : WeaponData.fMinRange; }
    void SetMinRange(float afRange) { WeaponData.fMinRange = afRange; }
    float GetMaxRange(const TESObjectWEAP::InstanceData *apData) const { return apData ? apData->fMaxRange : WeaponData.fMaxRange; }
    void SetMaxRange(float afRange) { WeaponData.fMaxRange = afRange; }
    float QOutOfRangeDamageMult(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fOutOfRangeDamageMult : WeaponData.fOutOfRangeDamageMult;
    }
    void SetOutOfRangeDamageMult(float afMult) { WeaponData.fOutOfRangeDamageMult = afMult; }
    float GetFiringRumbleLeftMotorStrength() const {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleLeftMotorStrength : 0.5f;
    }
    void SetFiringRumbleLeftMotorStrength(float afStrength);
    float GetFiringRumbleRightMotorStrength() const {
        return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleRightMotorStrength : 1.0f;
    }
    void SetFiringRumbleRightMotorStrength(float afStrength);
    float GetFiringRumbleDuration() const { return WeaponData.pRangedData ? WeaponData.pRangedData->fFiringRumbleDuration : 0.33f; }
    void SetFiringRumbleDuration(float afDuration);
    unsigned int GetFiringRumblePeriod() const { return WeaponData.pRangedData ? WeaponData.pRangedData->fRumblePeriod : 0; }
    void SetFiringRumblePeriod(unsigned int afRumblePeriod);
    WEAPON_RUMBLE_PATTERN GetRumblePattern() const {
        return WeaponData.pRangedData ? WeaponData.pRangedData->eRumblePattern : RUMBLE_CONSTANT;
    }
    void SetRumblePattern(WEAPON_RUMBLE_PATTERN aeRP);
    BGSImpactDataSet *GetImpactDataSet(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pImpactDataSet : WeaponData.pImpactDataSet;
    }
    void SetImpactDataSet(BGSImpactDataSet *apSet) { WeaponData.pImpactDataSet = apSet; }
    WEAPONHITBEHAVIOR GetHitBehavior(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->eHitBehavior : WeaponData.eHitBehavior;
    }
    void SetHitBehavior(WEAPONHITBEHAVIOR aeHB) { WeaponData.eHitBehavior = aeHB; }
    BGSModelMaterialSwap *Get1stPersonModel() const { return p1stPersonModel; }
    void Set1stPersonModel(BGSModelMaterialSwap *apModel);
    float QColorRemappingIndex() const;
    void SetColorRemappingIndex(float);
    BGSTextureSet *GetDecalTextureSet(unsigned int aehkMatType, const TESObjectWEAP::InstanceData *apData) const;
    BGSImpactData *GetImpactData(unsigned int aehkMatType, const TESObjectWEAP::InstanceData *apData) const;
    int GetDamagePerSecond(TESObjectWEAP::InstanceData *apData) const;
    float GetStaggerArmorRating() const;
    const ActorValueInfo *QWeaponSkill(const TESObjectWEAP::InstanceData *apData) const {
        if (apData)
            return apData->pSkill;
        return WeaponData.pSkill;
    }
    const ActorValueInfo *QWeaponResistance(const TESObjectWEAP::InstanceData *apData) const {
        if (apData)
            return apData->pResistance;
        return WeaponData.pResistance;
    }
    unsigned short QRank(const TESObjectWEAP::InstanceData *) const;
    WEAPON_TYPE QWeaponType() const { return static_cast<WEAPON_TYPE>(WeaponData.eType); }
    void SetWeaponType(WEAPON_TYPE aeType) { WeaponData.eType = aeType; }
    static bool IsTwoHandedWeapon(WEAPON_TYPE aeType) {
        bool bresult = false;
        switch (aeType) {
        case WEAPON_TWO_HAND_SWORD:
        case WEAPON_TWO_HAND_AXE:
        case WEAPON_BOW:
            bresult = true;
            break;
        }
        return bresult;
    }
    bool IsTwoHandedWeapon() const { return IsTwoHandedWeapon(static_cast<WEAPON_TYPE>(WeaponData.eType)); }
    static bool IsOneHandedWeapon(WEAPON_TYPE aeType) {
        bool bresult = false;
        switch (aeType) {
        case WEAPON_HAND_TO_HAND:
        case WEAPON_ONE_HAND_SWORD:
        case WEAPON_ONE_HAND_DAGGER:
        case WEAPON_ONE_HAND_AXE:
        case WEAPON_ONE_HAND_MACE:
        case WEAPON_STAFF:
            bresult = true;
            break;
        }
        return bresult;
    }
    bool IsOneHandedWeapon() const { return IsOneHandedWeapon(static_cast<WEAPON_TYPE>(WeaponData.eType)); }
    static bool IsMeleeWeapon(WEAPON_TYPE aeType) {
        bool bresult = false;
        switch (aeType) {
        case WEAPON_NONE:
        case WEAPON_HAND_TO_HAND:
        case WEAPON_ONE_HAND_SWORD:
        case WEAPON_ONE_HAND_DAGGER:
        case WEAPON_ONE_HAND_AXE:
        case WEAPON_ONE_HAND_MACE:
        case WEAPON_TWO_HAND_SWORD:
        case WEAPON_TWO_HAND_AXE:
            bresult = true;
            break;
        }
        return bresult;
    }
    bool IsMeleeWeapon() const { return IsMeleeWeapon(static_cast<WEAPON_TYPE>(WeaponData.eType)); }
    bool IsRangedWeapon() const {
        return (WeaponData.eType == WEAPON_BOW || WeaponData.eType == WEAPON_STAFF || WeaponData.eType == WEAPON_GUN) ? true : false;
    }
    bool IsGunWeapon() const { return WeaponData.eType == WEAPON_BOW || WeaponData.eType == WEAPON_GUN; }
    bool IsVariablePowerWeapon(const TESObjectWEAP::InstanceData *apData) const {
        return WeaponData.eType == 7 || (apData != 0 ? apData->fFullPowerSeconds : WeaponData.fFullPowerSeconds) > 0.0f;
    }
    bool IsThrownWeapon() const { return WeaponData.eType == WEAPON_GRENADE || WeaponData.eType == WEAPON_MINE; }
    bool GetIgnoreResist(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? (apData->uiFlags &0x4000) ? true : false : (WeaponData.uiFlags &0x4000) ? true : false;
    }
    void SetIgnoreResist(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x4000;
        else
            WeaponData.uiFlags &= ~0x4000;
    }
    virtual bool GetPlayable(const TBO_InstanceData *apData) const {
        return GetIsPlayable(static_cast<const TESObjectWEAP::InstanceData *>(apData));
    }
    bool GetIsPlayable(const TESObjectWEAP::InstanceData *apData) const {
        return !(apData ? ((apData->uiFlags & 0x100000) ? true : false) : ((WeaponData.uiFlags & 0x100000) ? true : false));
    }
    void SetIsPlayable(bool abVal) {
        if (!abVal)
            WeaponData.uiFlags |= 0x100000;
        else
            WeaponData.uiFlags &= ~0x100000;
    }
    bool GetIsPlayerOnly(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x1) ? true : false) : ((WeaponData.uiFlags & 0x1) ? true : false);
    }
    void SetIsPlayerOnly(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 1;
        else
            WeaponData.uiFlags &= ~1;
    }
    bool GetIsMinorCrime(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x10) ? true : false) : ((WeaponData.uiFlags & 0x10) ? true : false);
    }
    void SetIsMinorCrime(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x10;
        else
            WeaponData.uiFlags &= ~0x10;
    }
    bool GetIsRangeFixed(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? (apData->uiFlags &0x20) ? true : false : (WeaponData.uiFlags &0x20) ? true : false;
    }
    void SetIsRangeFixed(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x20;
        else
            WeaponData.uiFlags &= ~0x20;
    }
    bool GetPreventUseInNormalCombat() const { return (WeaponData.uiFlags >> 6) & 1; }
    void SetPreventUseInNormalCombat(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x40;
        else
            WeaponData.uiFlags &= ~0x40;
    }
    bool GetNPCsUseAmmo(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x2) ? true : false) : ((WeaponData.uiFlags & 0x2) ? true : false);
    }
    void SetNPCsUseAmmo(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x2;
        else
            WeaponData.uiFlags &= ~0x2;
    }
    bool GetNoJamAfterReload() const { return (WeaponData.uiFlags &0x4) != 0; }
    void SetNoJamAfterReload(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 4;
        else
            WeaponData.uiFlags &= ~4;
    }
    bool GetOverrideDamageToWeaponMult() const { return (WeaponData.uiFlags &0x80) != 0; }
    void SetOverrideDamageToWeaponMult(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x80;
        else
            WeaponData.uiFlags &= ~0x80;
    }
    bool GetAlternateRumble(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? (apData->uiFlags &0x400) ? true : false : (WeaponData.uiFlags &0x400) ? true : false;
    }
    void SetAlternateRumble(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x400;
        else
            WeaponData.uiFlags &= ~0x400;
    }
    bool GetNonHostile(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x1000) ? true : false) : ((WeaponData.uiFlags & 0x1000) ? true : false);
    }
    void SetNonHostile(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x1000;
        else
            WeaponData.uiFlags &= ~0x1000;
    }
    bool GetBoundWeapon() const { return (WeaponData.uiFlags >> 13) & 1; }
    void SetBoundWeapon(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x2000;
        else
            WeaponData.uiFlags &= ~0x2000;
    }
    float GetDamageToWeaponMult() const { return WeaponData.fDamageToWeaponMult; }
    void SetDamageToWeaponMult(float afNewMult) { WeaponData.fDamageToWeaponMult = afNewMult; }
    STAGGER_MAGNITUDE QStaggerValue(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->eStaggerValue : WeaponData.eStaggerValue;
    }
    void SetStaggerValue(STAGGER_MAGNITUDE aeStagger) { WeaponData.eStaggerValue = aeStagger; }
    SOUND_LEVEL GetSoundLevel(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->eSoundLevel : WeaponData.eSoundLevel;
    }
    int GetSoundLevelValue(const TESObjectWEAP::InstanceData *apData) const;
    float QSoundLevelMult(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fSoundLevelMult : WeaponData.fSoundLevelMult;
    }
    void SetSoundLevel(SOUND_LEVEL aeValue) { WeaponData.eSoundLevel = aeValue; }
    void SetSoundLevelMult(float afMult) { WeaponData.fSoundLevelMult = afMult; }
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const TESObjectWEAP::InstanceData *apData) const;
    WEAPON_ATTACK_TYPE GetWeaponAttackType(const TESObjectWEAP::InstanceData *apData) const;
    const BSFixedString &GetFireNodeName() const;
    NiAVObject *GetFireNode(NiAVObject *apObject, NiAVObject *apWeaponBone, bool abActorShooter) const;
    virtual const char *GetObjectTypeName() const { return weaponTypeString[WeaponData.eType]; }
    float GetSneakAttackMultiplier() const;
    bool IsBoundWeapon() const { return (WeaponData.uiFlags >> 13) & 1; }
    TESObjectWEAP *QTemplate() const;
    unsigned short QAmmoCapacity(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->usAmmoCapacity : WeaponData.usAmmoCapacity;
    }
    void SetAmmoCapacity(unsigned short ausCapacity) { WeaponData.usAmmoCapacity = ausCapacity; }
    BGSAimModel *QAimModel(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pAimModel : WeaponData.pAimModel;
    }
    void SetAimModel(BGSAimModel *apModel) { WeaponData.pAimModel = apModel; }
    BGSZoomData *QZoomData(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pZoomData : WeaponData.pZoomData;
    }
    void SetZoomData(BGSZoomData *apZoomData) { WeaponData.pZoomData = apZoomData; }
    TESAmmo *QAmmo(const TESObjectWEAP::InstanceData *apData) const { return apData ? apData->pAmmo : WeaponData.pAmmo; }
    void SetAmmo(TESAmmo *apAmmo) { WeaponData.pAmmo = apAmmo; }
    TESLevItem *QAddAmmoList(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->pNPCAddAmmoList : WeaponData.pNPCAddAmmoList;
    }
    void SetAddAmmoList(TESLevItem *apAmmoList) { WeaponData.pNPCAddAmmoList = apAmmoList; }
    bool QChargingAttack(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x200) ? true : false) : ((WeaponData.uiFlags & 0x200) ? true : false);
    }
    void SetChargingAttack(bool);
    bool QChargingReload(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x8) ? true : false) : ((WeaponData.uiFlags & 0x8) ? true : false);
    }
    void SetChargingReload(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 8;
        else
            WeaponData.uiFlags &= ~8;
    }
    bool QBoltAction(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x400000) ? true : false) : ((WeaponData.uiFlags & 0x400000) ? true : false);
    }
    void SetBoltAction(bool abVal) {
        if (abVal)
            WeaponData.uiFlags |= 0x400000;
        else
            WeaponData.uiFlags &= ~0x400000;
    }
    bool QDisableShells(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x1000000) ? true : false) : ((WeaponData.uiFlags & 0x1000000) ? true : false);
    }
    void SetDisableShells(bool);
    bool QHoldInputToPower(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x800) ? true : false) : ((WeaponData.uiFlags & 0x800) ? true : false);
    }
    void SetHoldInputToPower(bool);
    bool QRepeatableSingleFire(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x10000) ? true : false) : ((WeaponData.uiFlags & 0x10000) ? true : false);
    }
    void SetRepeatableSingleFire(bool);
    bool QSecondaryWeapon(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? ((apData->uiFlags & 0x800000) ? true : false) : ((WeaponData.uiFlags & 0x800000) ? true : false);
    }
    void SetSecondaryWeapon(bool);
    float QSecondaryDamage(const TESObjectWEAP::InstanceData *apData) const {
        return apData ? apData->fSecondaryDamage : WeaponData.fSecondaryDamage;
    }
    void SetSecondaryDamage(float afDamage) { WeaponData.fSecondaryDamage = afDamage; }
    static float CalculateAttackDamage(const TESObjectWEAP::InstanceData &arData, const TESAmmo *apAmmo);
    float CalculateAttackDamage(const TESAmmo *apAmmo) const { return CalculateAttackDamage(WeaponData, apAmmo); }
    float GetShotsPerSecond(const TESObjectWEAP::InstanceData *apInstanceData) const;
    MELEE_ATTACK_SPEED GetMeleeAttackSpeed() const;
    void SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed);
    static const char *GetMeleeAttackSpeedLabel(MELEE_ATTACK_SPEED aSpeed);
    static void Fire(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, TESObjectREFR *apSource, BGSEquipIndex aEquipIndex, TESAmmo *apAmmo,
                     AlchemyItem *apPoison);
    void SetupBowData(const TESObjectWEAP::RangedData &);
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData *apInstanceData, const TESForm *apUser) const;
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueued,
                                 IO_TASK_PRIORITY aePriority, QueuedFile *apParent, const TBO_InstanceData *apData);
    static bool AutomaticWeaponCombinationS;
public:
    static const unsigned int uiTypeID = WEAP_ID;
    static const float fDefaultAttackSeconds;
    static const float fDefaultFireSeconds;
    static const float fDefaultReloadSeconds;
    static const float fDefaultBoltChargeSeconds;
    static const float fDefaultFiringRumbleLeftMotorStrength;
    static const float fDefaultFiringRumbleRightMotorStrength;
    static const float fDefaultFiringRumbleDuration;
    static const float fDefaultShotsPerSecond;
    static const float fDefaultSightedTransitionSeconds;
    static const unsigned int fDefaultFiringRumblePeriod = 0;
    static const WEAPON_RUMBLE_PATTERN eDefaultFiringRumblePattern = RUMBLE_CONSTANT;
    static const unsigned char ucDefaultNumProjectiles;
private:
    TESObjectWEAP::Data WeaponData;
    BGSModelMaterialSwap *p1stPersonModel;
    TESObjectWEAP *pTemplate;
    BGSMod::Attachment::Mod *pEmbeddedWeaponMod;
    BGSAttachParentArray AttachParents;
};

class WeaponFiredEvent {
    WeaponFiredEvent(const WeaponFiredEvent &);
public:
    WeaponFiredEvent(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const NiPointer<TESObjectREFR> &aspShooter,
                     const BSScrapArray<NiPointer<Projectile> > &arLaunchedProjectileA);
    ~WeaponFiredEvent();
private:
    WeaponFiredEvent &operator=(const WeaponFiredEvent &);
public:
    const BGSObjectInstanceT<TESObjectWEAP> &rWeapon;
    const NiPointer<TESObjectREFR> spShooter;
    const BSScrapArray<NiPointer<Projectile> > &rLaunchedProjectileA;
};
