#pragma once
#include "bshavok/bhkcharactercontroller.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class Actor;
class BGSAttackData;
class BGSExplosion;
class BSTArrayHeapAllocator;
class Explosion;
class HitData;
class NiPoint3;
class NiPoint3A;
class Projectile;
class SpellItem;
class TESAmmo;
class TESForm;
class TESObjectREFR;
class TESObjectWEAP;
class TrapData;
class VATSCommand;
class bhkNPCollisionObject;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSTypedFormValuePair { union SharedVal; }

class HitData {
public:
    enum Flag {
        HD_BLOCKED = 1,
        HD_BLOCK_WITH_WEAPON,
        HD_BLOCK_CANDIDATE = 4,
        HD_CRITICAL = 8,
        HD_CRITICAL_ON_DEATH = 16,
        HD_FATAL = 32,
        HD_DISMEMBER_LIMB = 64,
        HD_EXPLODE_LIMB = 128,
        HD_CRIPPLE_LIMB = 256,
        HD_DISARM = 512,
        HD_DISABLE_WEAPON = 0x400,
        HD_SNEAK_ATTACK = 0x800,
        HD_IGNORE_CRITICAL = 0x1000,
        HD_PREDICT_DAMAGE = 0x2000,
        HD_PREDICT_BASE_DAMAGE = 0x4000,
        HD_BASH = 0x8000,
        HD_TIMED_BASH = 0x10000,
        HD_POWER_ATTACK = 0x20000,
        HD_MELEE_ATTACK = 0x40000,
        HD_RICOCHET = 0x80000,
        HD_EXPLOSION = 0x100000,
    };
    HitData(const HitData & arThat);
    HitData();
    ~HitData();

    HitData &operator=(const HitData &arThat) {
        Copy(arThat);
        return *this;
    }

    void ClearData();
    void InitializeHitData(Actor * apAggressor, Actor * apTarget, float apProjectile);
    void InitializeHitData(Actor * apAggressor, Actor * apTarget, Projectile * apProjectile);
    void InitializeHitData(Actor * apAggressor, Actor * apTarget, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex, bool abMeleeAttack);
    void InitializeHitData(TrapData & arTrapData, Actor * apTarget);
    void InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspVATSCommand);
    void InitializeExplosionData(Actor * apExplosionOwner, Actor * apTarget, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSExplosion & arExplosion, float afDamage, float afPower);
    void InitializeExplosionData(Actor * apExplosionOwner, Actor * apTarget, Explosion & arExplosion, float afPower);
    void InitializeImpactData(TESObjectREFR *, Actor *, float, DamageImpactData *);
    void SetAllDamageToZero();
    static float PredictVATSCommandHealthDamage(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspVATSCommand);
    static float PredictBaseDamage(Actor * apAggressor, Actor * apTarget, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, const TESAmmo * apAmmo);
    static bool IsPredictingBaseDamage() { return bPredictingBaseDamage; }
    STAGGER_MAGNITUDE CalculateStagger(Actor * apAggressor, Actor * apTarget);
    void ApplyTypedDamageToDestructibleRef(TESObjectREFR * apTarget, float afDamageMultiplier);
    bool IsFlagSet(HitData::Flag aeFlag) const { return (uiFlags & aeFlag) != 0; }

    void SetFlag(HitData::Flag aeFlag, bool abValue) {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }

    BGSBodyPartDefs::LIMB_ENUM QDamageLimb() const { return eDamageLimb; }
    void SetDamageLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) { eDamageLimb = aeLimb; }
    float QHealthDamage() const { return fHealthDamage; }
    void SetHealthDamage(float afVal) { fHealthDamage = afVal; }
    float QTotalDamage() const { return fTotalDamage; }
    void SetTotalDamage(float afVal) { fTotalDamage = afVal; }
    float QTargetedLimbDamage() const { return fTargetedLimbDamage; }
    void SetTargetedLimbDamage(float afVal) { fTargetedLimbDamage = afVal; }
    void MultLimbDamage();
    float QPercentBlocked() const { return fPercentBlocked; }
    void SetPercentBlocked(float);
    float QResistedPhysicalDamage() const;
    float QResistedTypedDamage() const;
    float GetAllResistedDamage() const;
    STAGGER_MAGNITUDE QStagger() const { return eStagger; }
    void SetStagger(STAGGER_MAGNITUDE aeValue) { eStagger = aeValue; }
    const BGSObjectInstanceT<TESObjectWEAP> & QWeapon() const { return Weapon; }
    void SetWeapon(const BGSObjectInstanceT<TESObjectWEAP> &);
    const NiPoint3A &QHitLocation() const { return ImpactData.kLocation; }
    void SetHitLocation(const NiPoint3 & arVal) {
        ImpactData.kLocation.x = arVal.x;
        ImpactData.kLocation.y = arVal.y;
        ImpactData.kLocation.z = arVal.z;
    }
    const NiPoint3A & QHitDirection() const { return ImpactData.kNormal; }
    void SetHitDirection(const NiPoint3 & arVal) {
        ImpactData.kNormal.x = arVal.x;
        ImpactData.kNormal.y = arVal.y;
        ImpactData.kNormal.z = arVal.z;
    }
    const NiPoint3A & QHitVelocity() const { return ImpactData.kVelocity; }
    void SetHitVelocity(const NiPoint3 & arVal) {
        ImpactData.kVelocity.x = arVal.x;
        ImpactData.kVelocity.y = arVal.y;
        ImpactData.kVelocity.z = arVal.z;
    }
    const NiPointer<bhkNPCollisionObject> & QHitBody() const { return ImpactData.spColObj; }
    void SetHitBody(bhkNPCollisionObject * apColObj);
    SpellItem * QCriticalEffect() const { return pCriticalEffect; }
    void SetCriticalEffect(SpellItem *);
    SpellItem * QHitEffect() const;
    void SetHitEffect(SpellItem *);
    const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & QVATSCommand() const { return spVATSCommand; }
    void ClearVATSCommand();
    unsigned int QMaterialType() const { return uiMaterial; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QAggressor() const { return hAggressor; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QTarget() const { return hTarget; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QSourceRef() const { return hSourceRef; }
    float QSneakAttackBonus() const { return fSneakAttackBonus; }
    const NiPointer<BGSAttackData> & QAttackData() const { return spAttackData; }
    void SetAttackData(const NiPointer<BGSAttackData> & arspAttackData);
    float QPushBack() const { return fPushBack; }
    void SetPushBack(float);
    float QReflectedDamage() const { return fReflectedDamage; }
    const TESAmmo * QAmmo() const { return pAmmo; }
    void SetAmmo(const TESAmmo * apAmmo) { pAmmo = apAmmo; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }

    template <class Functor> void ForEachDamageType(const Functor &arFunc) const { BGSTypedFormValuePair::ForEachPairFloat(arFunc, pDamageTypesA); }

protected:
    void SetAggressor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) { hAggressor = ahActor; }
    void SetTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) { hTarget = ahActor; }
    void SetSourceRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) { hSourceRef = ahRef; }
    void SetVATSCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspVATSCommand);
private:
    void Copy(const HitData & arSource);
    void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, float afDamageMult);
    void ReduceDamage(bool abIgnoreBlocking);
    void SetTargetedLimb(Projectile * apProjectile);
    void AdjustAttackDamage();
    void DetermineOutcome();
    float DetermineCriticalDamage();
    static __declspec(thread) bool bPredictingBaseDamage;
    DamageImpactData ImpactData;  // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;  // 0x40
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x44
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;  // 0x48
    NiPointer<BGSAttackData> spAttackData;  // 0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;  // 0x58
    SpellItem * pCriticalEffect;  // 0x68
    SpellItem * pHitEffect;  // 0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;  // 0x78
    const TESAmmo * pAmmo;  // 0x80
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pDamageTypesA;  // 0x88
    float fHealthDamage;  // 0x90
    float fTotalDamage;  // 0x94
    float fPhysicalDamage;  // 0x98
    float fTargetedLimbDamage;  // 0x9c
    float fPercentBlocked;  // 0xa0
    float fResistedPhysicalDamage;  // 0xa4
    float fResistedTypedDamage;  // 0xa8
    STAGGER_MAGNITUDE eStagger;  // 0xac
    float fSneakAttackBonus;  // 0xb0
    float fBonusHealthDamageMult;  // 0xb4
    float fPushBack;  // 0xb8
    float fReflectedDamage;  // 0xbc
    float fCriticalDamageMult;  // 0xc0
    unsigned int uiFlags;  // 0xc4
    BGSEquipIndex EquipIndex;  // 0xc8
    unsigned int uiMaterial;  // 0xcc
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;  // 0xd0
};
