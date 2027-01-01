#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/gameenums.h"
#include "game/magic/magictarget.h"
#include "shared/magic/magicsystemdefs.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class BGSProjectile;
class BGSSaveFormBuffer;
class BSSoundHandle;
class BSTArrayHeapAllocator;
class CastPermanentMagicFunctor;
class CombatController;
class EffectItem;
class Explosion;
class MagicCaster;
class MagicItem;
class NiNode;
class NiPoint3;
class Projectile;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class bhkPickData;
class bhkWorld;
struct hknpCollisionResult;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;
namespace MagicUtilities { struct QuickReleaseParameters; }

class MagicCaster {
public:
    enum State {
        NO_SPELL,
        REQUEST,
        CHARGE,
        READY,
        CAST,
        RELEASE,
        FIND_TARGETS,
        ERR_SPELL_DISABLED,
        ERR_ALREADY_CASTING,
        ERR_CANNOT_CAST,
    };
    struct FindTargetsInAreaFunctor {
    private:
        FindTargetsInAreaFunctor(const MagicCaster::FindTargetsInAreaFunctor &);
    public:
        FindTargetsInAreaFunctor(MagicCaster & arCaster, MagicTarget * apTarget, bool abLoadCast, EffectItem * apEffectItem, EffectItem * apDominantEffect, MagicItem * apSpell, TESBoundObject * apSource, float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster, const NiPoint3 & arExplosionLocation, bool abSkipAreaCheck, Projectile * apProjectile);
        BSContainer::ForEachResult operator()(TESObjectREFR * apObject);
    private:
        MagicCaster::FindTargetsInAreaFunctor & operator=(const MagicCaster::FindTargetsInAreaFunctor &);
    public:
        MagicCaster & rCaster;  // 0x0
        MagicTarget * pTarget;  // 0x8
        EffectItem * pEffectItem;  // 0x10
        EffectItem * pDominantEffect;  // 0x18
        MagicItem * pSpell;  // 0x20
        TESBoundObject * pSource;  // 0x28
        Actor * pActorCaster;  // 0x30
        float fEffectivenessMult;  // 0x38
        const NiPoint3 & rLocation;  // 0x40
        float fAreaSq;  // 0x48
        Projectile * pProjectile;  // 0x50
        unsigned int uiTargetCount;  // 0x58
        bool bLoadCast;  // 0x5c
        bool bAdjustOnlyHostileEffectiveness;  // 0x5d
        bool bTargetLocationEffectAppliedToCaster;  // 0x5e
        bool bSkipAreaCheck;  // 0x5f
        bool bProjectileCollision;  // 0x60
    };
    struct PostCreationCallback : public MagicTarget::IPostCreationModification {
    private:
        PostCreationCallback(const MagicCaster::PostCreationCallback &);
    public:
        PostCreationCallback(MagicCaster & arCaster, bool abLoadCast, EffectItem * apEffectItem, EffectItem * apDominantEffect, float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster, const NiPoint3 & arExplosionLocation, Projectile * apProjectile);
        virtual void ModifyActiveEffect(ActiveEffect * apActiveEffect);
    private:
        MagicCaster::PostCreationCallback & operator=(const MagicCaster::PostCreationCallback &);
    public:
        MagicCaster & rCaster;  // 0x8
        EffectItem * pEffectItem;  // 0x10
        EffectItem * pDominantEffect;  // 0x18
        Actor * pActorCaster;  // 0x20
        Projectile * pProjectile;  // 0x28
        float fEffectivenessMult;  // 0x30
        const NiPoint3 & rLocation;  // 0x38
        bool bLoadCast;  // 0x40
        bool bAdjustOnlyHostileEffectiveness;  // 0x41
        bool bTargetLocationEffectAppliedToCaster;  // 0x42
        bool bProjectileCollision;  // 0x43
        bool bDualCasting;  // 0x44
    };
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem *, bool, TESObjectREFR *, float, bool, float, Actor *);
    virtual MagicTarget * FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem *);
    virtual bool CheckCast(MagicItem *, bool, float *, MagicSystem::CannotCastReason *, bool);
    virtual TESObjectREFR * GetCasterStatsObject() const;
    virtual Actor * GetCasterAsActor() const;
    virtual TESObjectREFR * GetCasterObjectReference(Actor ** appCasterActor) const;
    virtual NiNode * GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem *);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void PrepareSound(MagicSystem::SoundID aeID, MagicItem * apSpell);
protected:
    virtual void AdjustActiveEffect(ActiveEffect * apActiveEffect, float afEffectStrength, bool abAdjustOnlyHostileEffectiveness);
public:
    MagicCaster();
    bool CastSpell(MagicItem * apSpell, TESObjectREFR * apDesiredTarget, bool abLoadCast);
    void CastAbility(MagicItem * apSpell, bool abLoadCast);
    void CastAddiction(MagicItem * apSpell, bool abLoadCast);
    void CastWornEnchantment(MagicItem * apSpell, TESBoundObject * apSource, bool abLoadCast);
    bool ReleaseCast(TESBoundObject * apSource, bool abPlayReleaseSound);
    void InterruptCast(bool abRefund);
    void ProcessQuickRelease(const MagicUtilities::QuickReleaseParameters & arParams);
    void FindTargets(const NiPoint3 & arLocation, Projectile * apProjectile, TESObjectREFR * apCollidee, float afPowerScale, float afAreaOverride, bool abAreaOverrideInWorldUnits, bool abApplyAll);
    void FindTargets(Explosion * apExplosion, Projectile * apProjectile);
    bool FindTargets(float afEffectivenessMult, unsigned int & aruiTargetCount, TESBoundObject * apSource, bool abLoadCast, bool abAdjustOnlyHostileEffectiveness);
    void DoExplosion(const NiPoint3 & arSourceLoc, TESObjectCELL * apCell, MagicItem * apSpell, EffectItem * apDominantEffect, BSScrapArray<NiPointer<TESObjectREFR> > & arTargetList);
    void ExplodeActor(Actor * apTargetActor, NiPoint3 aSourceLoc, EffectItem * apDominantEffect);
    void ExplodeHitBody(const hknpCollisionResult * apHit, bhkWorld * apWorld, NiPoint3 aSourceLoc, EffectItem * apDominantEffect, float afSpellCost);
    bool CheckWillKill(TESObjectREFR * apTarget, MagicItem * apSpell);
    MagicCaster::State QMagicCasterState() const;
    unsigned int GetMagicCasterFormID();
    static MagicCaster * GetMagicCasterByNumericID(unsigned int aiFormID);
    MagicItem * QCurrentSpell() const;
    void SetCurrentSpell(MagicItem * apSpell);
    void ResetCurrentSpellCost();
    float GetCurrentSpellCost();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDesiredTarget();
    void SetDesiredTarget(TESObjectREFR * apDesiredTarget);
    void SelectSpell();
    void DeselectSpell();
    float QCastingTimer() const;
    bool QCastingTimerExpired() const;
    void ResetCastingTimer();
    void ModCastingTimer(float afDelta);
    void SetNextTargetUpdate();
    float QNextTargetUpdate() const;
    bool GetIsReRelease() const;
    bool QIsCasting() const;
    void FinishCast();
    BSSoundHandle & GetSoundHandle(MagicSystem::SoundID aeID);
    void PrepareCastingSounds(MagicItem * apSpell);
    void StopCastingSounds();
    void PlaySound(MagicSystem::SoundID aeID);
    void StopSound(MagicSystem::SoundID aeID);
    void ReleaseSound(MagicSystem::SoundID aeID);
    void RequestCast();
    void StartCharge();
    void StartReady();
    void StartCast();
    void SetProjectileTimer(float afVal);
    float QProjectileTimer() const;
    static bool RunExplosionLOSPick(const NiPoint3 & arLocation, Actor * apTarget);
    void GetDefaultProjectileOrigin(NiPoint3 & arResult, TESObjectREFR * apCasterREFR);
    void SendCastingDetectionEvent(MagicItem * apSpell);
    float QMagnitudeOverride() const;
protected:
    BGSProjectile * FireProjectileFromSource();
    bool FireProjectile(BGSProjectile * apProjectileBase, TESObjectREFR * apShooter, CombatController * apCombatController, const NiPoint3 & arOrigin, float afZAngle, float afXAngle, int aiArea, const bhkPickData * apPickData);
    bool FireProjectile(EffectItem * apEffect, const NiPoint3 & arOrigin, const bhkPickData * apPickData);
    static bool TestProjectilePlacement(const EffectItem & arEffect, const bhkPickData & arPickData);
    void PlayReleaseSound(MagicItem * apSpell);
    MagicTarget * FindPickTarget(NiPoint3 & atargetLocation, TESObjectCELL ** apTargetCell, bhkPickData & arPickData);
private:
    void CheckPotentialTouchTarget(Actor * apTarget, Actor ** apClosestActor, float * afClosestDelta);
    void FindExplosionTargets(BSScrapArray<NiPointer<TESObjectREFR> > & arActorList, const NiPoint3 & arExplosionLocation, float afRadius, bool abConvertToWorldUnits, bool abIgnoreLOS);
    void SetMagicCasterState(MagicCaster::State aeState);
    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;  // 0x20
    MagicItem * pCurrentSpell;  // 0x28
    MagicCaster::State eState;  // 0x30
    float fCastingTimer;  // 0x34
    float fCurrentSpellCost;  // 0x38
    float fMagnitudeOverride;  // 0x3c
    float fNextTargetUpdate;  // 0x40
    float fProjectileTimer;  // 0x44
};

class CastPermanentMagicFunctor {
public:
    CastPermanentMagicFunctor(MagicCaster & arCaster, TESObjectREFR * apDesiredTarget, bool abLoadCast, void (*apSuccessCallback)(MagicItem &, TESObjectREFR *, unsigned int));
    BSContainer::ForEachResult operator()(MagicItem * apItemToCast);
    bool QWasPerformed() const;
    void SetSingleInclusion(MagicSystem::SpellType aeSpellType);
    MagicSystem::SpellType QSingleInclusion() const;
    void SetSingleExclusion(MagicSystem::SpellType aeSpellType);
    MagicSystem::SpellType QSingleExclusion() const;
    bool ShouldCast(MagicItem * apItemToCast) const;
    static void SpellTypeToChar(MagicSystem::SpellType aeSpellType, unsigned char & arucData);
    static MagicSystem::SpellType CharToSpellType(unsigned char aucData);
private:
    CastPermanentMagicFunctor & operator=(const CastPermanentMagicFunctor &);
    MagicCaster & rCaster;  // 0x0
    TESObjectREFR * pDesiredTarget;  // 0x8
    void (*pSuccessCallback)(MagicItem &, TESObjectREFR *, unsigned int);  // 0x10
    unsigned char ucSingleInclusion;  // 0x18
    unsigned char ucSingleExclusion;  // 0x19
    bool bLoadCast : 1;  // 0x1a
    bool bPerformed : 1;  // 0x1a
    bool bSuccess : 1;  // 0x1a
};
