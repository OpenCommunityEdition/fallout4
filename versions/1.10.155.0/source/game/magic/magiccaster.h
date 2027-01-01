#pragma once
#include <limits.h>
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
        FindTargetsInAreaFunctor(MagicCaster &arCaster, MagicTarget *apTarget, bool abLoadCast, EffectItem *apEffectItem,
                                 EffectItem *apDominantEffect, MagicItem *apSpell, TESBoundObject *apSource, float afEffectivenessMult,
                                 bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                                 const NiPoint3 &arExplosionLocation, bool abSkipAreaCheck, Projectile *apProjectile);
        BSContainer::ForEachResult operator()(TESObjectREFR *apObject);
    private:
        MagicCaster::FindTargetsInAreaFunctor &operator=(const MagicCaster::FindTargetsInAreaFunctor &);
    public:
        MagicCaster &rCaster;
        MagicTarget *pTarget;
        EffectItem *pEffectItem;
        EffectItem *pDominantEffect;
        MagicItem *pSpell;
        TESBoundObject *pSource;
        Actor *pActorCaster;
        float fEffectivenessMult;
        const NiPoint3 &rLocation;
        float fAreaSq;
        Projectile *pProjectile;
        unsigned int uiTargetCount;
        bool bLoadCast;
        bool bAdjustOnlyHostileEffectiveness;
        bool bTargetLocationEffectAppliedToCaster;
        bool bSkipAreaCheck;
        bool bProjectileCollision;
    };
    struct PostCreationCallback : public MagicTarget::IPostCreationModification {
    private:
        PostCreationCallback(const MagicCaster::PostCreationCallback &);
    public:
        PostCreationCallback(MagicCaster &arCaster, bool abLoadCast, EffectItem *apEffectItem, EffectItem *apDominantEffect,
                             float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                             const NiPoint3 &arExplosionLocation, Projectile *apProjectile);
        virtual void ModifyActiveEffect(ActiveEffect *apActiveEffect);
    private:
        MagicCaster::PostCreationCallback &operator=(const MagicCaster::PostCreationCallback &);
    public:
        MagicCaster &rCaster;
        EffectItem *pEffectItem;
        EffectItem *pDominantEffect;
        Actor *pActorCaster;
        Projectile *pProjectile;
        float fEffectivenessMult;
        const NiPoint3 &rLocation;
        bool bLoadCast;
        bool bAdjustOnlyHostileEffectiveness;
        bool bTargetLocationEffectAppliedToCaster;
        bool bProjectileCollision;
        bool bDualCasting;
    };
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem *, bool, TESObjectREFR *, float, bool, float, Actor *);
    virtual MagicTarget *FindTouchTarget();
    virtual void RequestCastImpl() { StartCharge(); }

    virtual bool StartChargeImpl() {
        StartReady();
        return true;
    }

    virtual void StartReadyImpl() { StartCast(); }
    virtual void StartCastImpl() { ReleaseCast(nullptr, true); }
    virtual void FinishCastImpl() {}
    virtual void InterruptCastImpl(bool) {}
    virtual void SpellCast(bool, unsigned int, MagicItem *) {}
    virtual bool CheckCast(MagicItem *, bool, float *, MagicSystem::CannotCastReason *, bool);
    virtual TESObjectREFR *GetCasterStatsObject() const { return nullptr; }
    virtual Actor *GetCasterAsActor() const;
    virtual TESObjectREFR *GetCasterObjectReference(Actor **appCasterActor) const;
    virtual NiNode *GetMagicNode() { return nullptr; }
    virtual void ClearMagicNode() {}
    virtual void SetCurrentSpellImpl(MagicItem *);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast() {}
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const { return false; }
    virtual void SetDualCasting(bool) {}
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void PrepareSound(MagicSystem::SoundID aeID, MagicItem *apSpell);
protected:
    virtual void AdjustActiveEffect(ActiveEffect *apActiveEffect, float afEffectStrength, bool abAdjustOnlyHostileEffectiveness);
public:
    MagicCaster();
    bool CastSpell(MagicItem *apSpell, TESObjectREFR *apDesiredTarget, bool abLoadCast);
    void CastAbility(MagicItem *apSpell, bool abLoadCast);
    void CastAddiction(MagicItem *apSpell, bool abLoadCast);
    void CastWornEnchantment(MagicItem *apSpell, TESBoundObject *apSource, bool abLoadCast);
    bool ReleaseCast(TESBoundObject *apSource, bool abPlayReleaseSound);
    void InterruptCast(bool abRefund);
    void ProcessQuickRelease(const MagicUtilities::QuickReleaseParameters &arParams);
    void FindTargets(const NiPoint3 &arLocation, Projectile *apProjectile, TESObjectREFR *apCollidee, float afPowerScale,
                     float afAreaOverride, bool abAreaOverrideInWorldUnits, bool abApplyAll);
    void FindTargets(Explosion *apExplosion, Projectile *apProjectile);
    bool FindTargets(float afEffectivenessMult, unsigned int &aruiTargetCount, TESBoundObject *apSource, bool abLoadCast,
                     bool abAdjustOnlyHostileEffectiveness);
    void DoExplosion(const NiPoint3 &arSourceLoc, TESObjectCELL *apCell, MagicItem *apSpell, EffectItem *apDominantEffect,
                     BSScrapArray<NiPointer<TESObjectREFR> > &arTargetList);
    void ExplodeActor(Actor *apTargetActor, NiPoint3 aSourceLoc, EffectItem *apDominantEffect);
    void ExplodeHitBody(const hknpCollisionResult *apHit, bhkWorld *apWorld, NiPoint3 aSourceLoc, EffectItem *apDominantEffect,
                        float afSpellCost);
    bool CheckWillKill(TESObjectREFR *apTarget, MagicItem *apSpell);
    MagicCaster::State QMagicCasterState() const { return eState; }
    unsigned int GetMagicCasterFormID();
    static MagicCaster *GetMagicCasterByNumericID(unsigned int aiFormID);
    MagicItem *QCurrentSpell() const { return pCurrentSpell; }
    void SetCurrentSpell(MagicItem *apSpell);
    void ResetCurrentSpellCost() { fCurrentSpellCost = 1.0f; }
    float GetCurrentSpellCost();
    BSPointerHandle<TESObjectREFR> QDesiredTarget() { return hDesiredTarget; }
#ifdef BETAVERSION
    const char *GetLastSpellCastText() const;
#endif
    void SetDesiredTarget(TESObjectREFR *apDesiredTarget);
    void SelectSpell();
    void DeselectSpell();
    float QCastingTimer() const { return fCastingTimer; }
    bool QCastingTimerExpired() const { return fCastingTimer <= 0.0f; }

    void ResetCastingTimer() {
        fNextTargetUpdate = 0.0f;
        fCastingTimer = 0.0f;
    }

    void ModCastingTimer(float afDelta) { fCastingTimer += afDelta; }
    void SetNextTargetUpdate();
    float QNextTargetUpdate() const { return fNextTargetUpdate; }
    bool GetIsReRelease() const { return fNextTargetUpdate != 0.0f; }
    bool QIsCasting() const { return pCurrentSpell != nullptr; }
    void FinishCast();
    BSSoundHandle &GetSoundHandle(MagicSystem::SoundID aeID);
    void PrepareCastingSounds(MagicItem *apSpell);
    void StopCastingSounds();
    void PlaySound(MagicSystem::SoundID aeID);
    void StopSound(MagicSystem::SoundID aeID);
    void ReleaseSound(MagicSystem::SoundID aeID);
    void RequestCast();
    void StartCharge();
    void StartReady();
    void StartCast();
    void SetProjectileTimer(float afVal) { fProjectileTimer = afVal; }
    float QProjectileTimer() const { return fProjectileTimer; }
    static bool RunExplosionLOSPick(const NiPoint3 &arLocation, Actor *apTarget);
    void GetDefaultProjectileOrigin(NiPoint3 &arResult, TESObjectREFR *apCasterREFR);
    void SendCastingDetectionEvent(MagicItem *apSpell);
    float QMagnitudeOverride() const { return fMagnitudeOverride; }
protected:
    BGSProjectile *FireProjectileFromSource();
    bool FireProjectile(BGSProjectile *apProjectileBase, TESObjectREFR *apShooter, CombatController *apCombatController,
                        const NiPoint3 &arOrigin, float afZAngle, float afXAngle, int aiArea, const bhkPickData *apPickData);
    bool FireProjectile(EffectItem *apEffect, const NiPoint3 &arOrigin, const bhkPickData *apPickData);
    static bool TestProjectilePlacement(const EffectItem &arEffect, const bhkPickData &arPickData);
    void PlayReleaseSound(MagicItem *apSpell);
    MagicTarget *FindPickTarget(NiPoint3 &atargetLocation, TESObjectCELL **apTargetCell, bhkPickData &arPickData);
private:
    void CheckPotentialTouchTarget(Actor *apTarget, Actor **apClosestActor, float *afClosestDelta);
    void FindExplosionTargets(BSScrapArray<NiPointer<TESObjectREFR> > &arActorList, const NiPoint3 &arExplosionLocation, float afRadius,
                              bool abConvertToWorldUnits, bool abIgnoreLOS);
    void SetMagicCasterState(MagicCaster::State aeState) { eState = aeState; }
#ifdef BETAVERSION
protected:
    MagicItem *pLastSpellCast;
private:
#endif
    BSTArray<BSSoundHandle> hSounds;
    BSPointerHandle<TESObjectREFR> hDesiredTarget;
    MagicItem *pCurrentSpell;
    MagicCaster::State eState;
    float fCastingTimer;
    float fCurrentSpellCost;
    float fMagnitudeOverride;
    float fNextTargetUpdate;
    float fProjectileTimer;
};

class CastPermanentMagicFunctor {
public:
    CastPermanentMagicFunctor(MagicCaster &arCaster, TESObjectREFR *apDesiredTarget, bool abLoadCast,
                              void (*apSuccessCallback)(MagicItem &, TESObjectREFR *, unsigned int))
        : rCaster(arCaster), pDesiredTarget(apDesiredTarget), pSuccessCallback(apSuccessCallback), ucSingleInclusion(UCHAR_MAX),
          ucSingleExclusion(UCHAR_MAX), bLoadCast(abLoadCast), bPerformed(false), bSuccess(false) {}

    BSContainer::ForEachResult operator()(MagicItem *apItemToCast);
    bool QWasPerformed() const { return bPerformed; }
    void SetSingleInclusion(MagicSystem::SpellType aeSpellType) { SpellTypeToChar(aeSpellType, ucSingleInclusion); }
    MagicSystem::SpellType QSingleInclusion() const { return CharToSpellType(ucSingleInclusion); }
    void SetSingleExclusion(MagicSystem::SpellType aeSpellType) { SpellTypeToChar(aeSpellType, ucSingleExclusion); }
    MagicSystem::SpellType QSingleExclusion() const { return CharToSpellType(ucSingleExclusion); }
    bool ShouldCast(MagicItem *apItemToCast) const;

    static void SpellTypeToChar(MagicSystem::SpellType aeSpellType, unsigned char &arucData) {
        arucData = static_cast<unsigned char>(aeSpellType);
    }

    static MagicSystem::SpellType CharToSpellType(unsigned char aucData) {
        return aucData == UCHAR_MAX ? MagicSystem::SPELL_TYPE_COUNT : static_cast<MagicSystem::SpellType>(aucData);
    }

private:
    CastPermanentMagicFunctor &operator=(const CastPermanentMagicFunctor &);
    MagicCaster &rCaster;
    TESObjectREFR *pDesiredTarget;
    void (*pSuccessCallback)(MagicItem &, TESObjectREFR *, unsigned int);
    unsigned char ucSingleInclusion;
    unsigned char ucSingleExclusion;
    bool bLoadCast : 1;
    bool bPerformed : 1;
    bool bSuccess : 1;
};
