#pragma once
#include <limits.h>
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhkcollisionquery.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/gameplay/bgsimpactdatadefs.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class ActorCause;
class AlchemyItem;
class BGSDecalGroup;
class BGSExplosion;
class BGSImpactData;
class BGSImpactDataSet;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSMaterialType;
class BGSProjectile;
class BGSSaveFormBuffer;
class BSMagicShaderParticles;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class CombatController;
class EffectItem;
class EffectSetting;
class Explosion;
class INISettingCollection;
class MagicCaster;
class MagicItem;
class NiAVObject;
class NiLight;
class NiNode;
class Projectile;
class ProjectileBeginUpdateEvent;
class ProjectileLaunchData;
class QueuedFile;
class TBO_InstanceData;
class TESAmmo;
class TESBoundObject;
class TESFaction;
class TESFile;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
class bhkNPCollisionObject;
class bhkPickData;
class bhkWorld;
class hknpAllHitsCollector;
class hknpShape;
class hknpSphereShape;
struct RunAnimationsParams;
struct hknpCollisionResult;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSPointerHandleSmartPointer;
template <class T> class BSTEventSink;
template <class T> class SettingT;
template <class T> class hkRefPtr;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace CELLJobs { struct AnimatedRefJobData; }

namespace InventoryKill {

struct Event {
    Event(const Actor * apTarget, const Actor * apPlacer, const Projectile * apProjectile)
        : pTarget(apTarget), pPlacer(apPlacer), pProjectile(apProjectile) {}
    const Actor * pTarget;  // 0x0
    const Actor * pPlacer;  // 0x8
    const Projectile * pProjectile;  // 0x10
};

}  // namespace InventoryKill

class ProjectileBeginUpdateEvent {
    ProjectileBeginUpdateEvent(ProjectileBeginUpdateEvent & arProjectile);
public:
    ProjectileBeginUpdateEvent(const Projectile & arProjectile) : rProjectile(arProjectile) {}
    const Projectile & QProjectile() const { return rProjectile; }
private:
    ProjectileBeginUpdateEvent & operator=(const ProjectileBeginUpdateEvent &);
    const Projectile & rProjectile;  // 0x0
};

class ProjectileLaunchData {
public:
    ProjectileLaunchData()
        : Origin(NiPoint3::ZERO), ContactNormal(NiPoint3::ZERO), pProjectileBase(0), pShooter(0), pShooterCombatController(0), FromWeapon(0, 0), pFromAmmo(0),
          EquipIndex(UINT_MAX), fZAngle(0.0f), fXAngle(0.0f), fYAngle(0.0f), pHomingTarget(0), pParentCell(0), pSpell(0),
          eCastingSource(MagicSystem::CASTING_SOURCE_COUNT), pPoison(0), iArea(0), fPower(1.0f), fScale(1.0f), fConeOfFireRadiusMult(1.0f),
          eTargetLimb(static_cast<BGSBodyPartDefs::LIMB_ENUM>(-1)), bAlwaysHit(false), bNoDamageOutsideCombat(false), bAutoAim(false),
          bUseOrigin(false), bDeferInitialization(false), bTracer(false), bForceConeOfFire(false), bIntentionalMiss(false), bAllow3D(true),
          bPenetrates(false), bIgnoreNearCollisions(false) {}
    NiPoint3 Origin;  // 0x0
    NiPoint3 ContactNormal;  // 0xc
    BGSProjectile * pProjectileBase;  // 0x18
    TESObjectREFR * pShooter;  // 0x20
    CombatController * pShooterCombatController;  // 0x28
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;  // 0x30
    TESAmmo * pFromAmmo;  // 0x40
    BGSEquipIndex EquipIndex;  // 0x48
    float fZAngle;  // 0x4c
    float fXAngle;  // 0x50
    float fYAngle;  // 0x54
    TESObjectREFR * pHomingTarget;  // 0x58
    TESObjectCELL * pParentCell;  // 0x60
    MagicItem * pSpell;  // 0x68
    MagicSystem::CastingSource eCastingSource;  // 0x70
    AlchemyItem * pPoison;  // 0x78
    int iArea;  // 0x80
    float fPower;  // 0x84
    float fScale;  // 0x88
    float fConeOfFireRadiusMult;  // 0x8c
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;  // 0x90
    bool bAlwaysHit;  // 0x94
    bool bNoDamageOutsideCombat;  // 0x95
    bool bAutoAim;  // 0x96
    bool bUseOrigin;  // 0x97
    bool bDeferInitialization;  // 0x98
    bool bTracer;  // 0x99
    bool bForceConeOfFire;  // 0x9a
    bool bIntentionalMiss;  // 0x9b
    bool bAllow3D;  // 0x9c
    bool bPenetrates;  // 0x9d
    bool bIgnoreNearCollisions;  // 0x9e
};

class Projectile : public TESObjectREFR {
public:
    struct ImpactCreation {
        ImpactCreation(TESObjectREFR * apCollidee, const hknpCollisionResult & arResult, bool abSpellCast);
        ImpactCreation(TESObjectREFR *apCollidee, CFilter aCollisionFilter, hknpBodyId aBodyID, unsigned int aShapeKey, const NiPoint3A &arContactPoint, const NiPoint3A &arContactNormal)
            : ContactPoint(arContactPoint), ContactNormal(arContactNormal), pCollidee(apCollidee), CollisionFilter(aCollisionFilter), CollisionBodyId(aBodyID), iCollisionShapeKey(aShapeKey), bSpellCast(false), bBackface(false),
                  bTrigger(false) {}
        NiPoint3A ContactPoint;  // 0x0
        NiPoint3A ContactNormal;  // 0x10
        TESObjectREFR * pCollidee;  // 0x20
        CFilter CollisionFilter;  // 0x28
        hknpBodyId CollisionBodyId;  // 0x2c
        unsigned int iCollisionShapeKey;  // 0x30
        bool bSpellCast;  // 0x34
        bool bBackface;  // 0x35
        bool bTrigger;  // 0x36
    };
    class ImpactData {
    public:
        ImpactData()
            : kLocation(NiPoint3::ZERO), kNormal(NiPoint3::ZERO), hCollidee(BSUntypedPointerHandle<>::hNull), pMaterialType(0),
                  eDamageLimb(static_cast<BGSBodyPartDefs::LIMB_ENUM>(-1)), eCollisionLayer(static_cast<COL_LAYER>(0)), eResultOverride(static_cast<ImpactResult>(0)), fDecalSize(0.0f),
                  iCollisionShapeKey(0xffffffff), sTargetWorldObjectCount(0), sTargetWorldObjectIndex(0), bProcessed(false), bSpellCast(false),
                  bEffectSpawned(false), bBackface(false) {}
        ~ImpactData();
        void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
        void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
        void InitLoadGame(BGSLoadFormBuffer *);
        void FinishLoadGame(BGSLoadFormBuffer *);
        void FindClosestBone();
        unsigned int GetMaterialID() const;
        NiPoint3 kLocation;  // 0x0
        NiPoint3 kNormal;  // 0xc
        bhkCollisionQueryResultHandle hImpactDecalQuery;  // 0x18
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollidee;  // 0x20
        NiPointer<bhkNPCollisionObject> spColObj;  // 0x28
        BGSMaterialType * pMaterialType;  // 0x30
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;  // 0x38
        COL_LAYER eCollisionLayer;  // 0x3c
        NiPointer<NiNode> spClosestBone;  // 0x40
        ImpactResult eResultOverride;  // 0x48
        float fDecalSize;  // 0x4c
        unsigned int iCollisionShapeKey;  // 0x50
        short sTargetWorldObjectCount;  // 0x54
        short sTargetWorldObjectIndex;  // 0x56
        bool bProcessed;  // 0x58
        bool bSpellCast;  // 0x59
        bool bEffectSpawned;  // 0x5a
        bool bBackface;  // 0x5b
    };
    class FindMatchingProjectileFunctor {
    public:
        FindMatchingProjectileFunctor() {}
        bool operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > & aspProjectile, const ProjectileLaunchData & arLaunchData) const;
    };
    class WobbleControl {
    public:
        WobbleControl(Projectile * apProjectile);
        bool Update();
        bool CalcWobble(float afPower, float & arfWobbleOut) const;
    private:
        NiMatrix3 OriginalRotation;  // 0x0
        BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > hProjectile;  // 0x30
        float fElapsedTime;  // 0x34
    };
    class Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer> {
    public:
        Manager();
        ~Manager();
        static bool IsProjectileCellAttached(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > & aspProjectile);
        void Add(Projectile * apProjectile);
        void Update(RunAnimationsParams & aDelta);
        void Update(float aDelta);

        bool ContainsProjectile(Projectile *apProjectile) const {
            return IsInArray(UnlimitedA, apProjectile) || IsInArray(LimitedA, apProjectile) || IsInArray(PendingA, apProjectile);
        }

        void AddWobbleControl(Projectile * apProjectile);
        void RegisterForProjectileCreated(BSTEventSink<ProjectileBeginUpdateEvent> & arSink);
        void UnregisterForProjectileCreated(BSTEventSink<ProjectileBeginUpdateEvent> & arSink);
        void ForceCleanup();

        // The first projectile for which the functor is true.
        template <class T>
        NiPointer<Projectile> Find(const ProjectileLaunchData &arData, const T &arFunctor) {
            BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(ProjectileLock);
            NiPointer<Projectile> spProjectile;
            unsigned int iindex = ::Find(UnlimitedA, arData, 0, arFunctor);
            if (iindex < UnlimitedA.QSize()) {
                spProjectile = UnlimitedA[iindex];
            } else {
                iindex = ::Find(LimitedA, arData, 0, arFunctor);
                if (iindex < LimitedA.QSize())
                    spProjectile = LimitedA[iindex];
            }

            return spProjectile;
        }

        // Only the projectiles in cells that are attached.
        template <class T>
        void ForEachProjectile(const T &arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending) {
            typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;
            BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autoLock(ProjectileLock);
            auto attachedProjectileFilter = [&](const ProjectilePtr &aspProjectile) -> BSContainer::ForEachResult {
                return IsProjectileCellAttached(aspProjectile) ? arFunctor(aspProjectile) : BSContainer::Continue;
            };
            if (abIncludeUnlimited)
                UnlimitedA.ForEach(attachedProjectileFilter);
            if (abIncludeLimited)
                LimitedA.ForEach(attachedProjectileFilter);
            if (abIncludePending)
                PendingA.ForEach(attachedProjectileFilter);
        }

    private:
        void DeleteProjectile(Projectile & arProjectile);
        void Remove(Projectile *);
        static Projectile::Manager * pInstance;
        BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator> UnlimitedA;  // 0x8
        BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator> LimitedA;  // 0x20
        BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator> PendingA;  // 0x38
        BSSpinLock ProjectileLock;  // 0x50
        BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator> WobbleA;  // 0x58
        BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;  // 0x70
    };
    class KillAllFunctor {
    public:
        KillAllFunctor() {}
        BSContainer::ForEachResult operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > & aspProjectile) const;
    };
    typedef unsigned __int64 ProjectileFlags;
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject * ap3D);
    virtual void UpdateImpl(float) = 0;
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData & arData);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool TurnOff(Actor * apActionActor, bool abSilent);
    virtual bool IsPermanent();
    virtual float GetGravity() const;
    virtual void CleanUpPointersOnDisable();
    virtual bool RunTargetPick();
    virtual bool GetKillOnCollision() const;
    virtual bool ShouldBeLimited() const;
    virtual bool TargetsWholeBody() const;
    virtual bool GetAllowMovement() const;
    virtual unsigned int GetCollisionGroup() const;
    virtual hknpShape * GetCollisionShape();
protected:
    virtual void InitializeImpl();
    virtual void Relaunch();
    virtual unsigned int AddImpact(const Projectile::ImpactCreation & arCData);
    virtual bool HandleHits(const hknpAllHitsCollector & arCollector, const NiPoint3 & arFrom, const NiPoint3 & arTo);
    virtual void OnEnterTrigger();
    virtual void AddInitialVelocity();
    virtual void Handle3DLoaded() {}
    virtual bool ShouldUseDesiredTarget();
public:
    Projectile(const ProjectileLaunchData & arData);
    Projectile();
    virtual ~Projectile();
    static BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > Launch(const ProjectileLaunchData & arData);
    static Projectile * SpawnProjectileInInventory(BGSProjectile * apProjectileBase, TESObjectREFR * apShooter, TESObjectREFR * apTarget, const BGSObjectInstanceT<TESObjectWEAP> & arFromWeapon);
    static bool SetOriginAndDirection(ProjectileLaunchData & arLaunchData);
    void Kill();
    void Initialize();
    void Init3D();
    virtual void InitHavok();
    virtual void MoveHavok(bool);
    virtual bool DetachHavok(NiAVObject * ap3d);
    virtual NiAVObject * Load3D(bool abBackgroundLoading);
    virtual void Set3D(NiAVObject * apObject, bool abQueue3DTasks);
    virtual const Projectile * IsProjectile() const;
    virtual Projectile * IsProjectile();
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL &) const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool HasKeyword(const BGSKeyword * apKeyword, const TBO_InstanceData * apData) const;
    virtual TESModel * GetTESModel() const;
    bool HavokDetached() const;
    void Update(CELLJobs::AnimatedRefJobData & arData);
    void UpdateInstant();
    void UpdateInInventory();
    void Reset();
    bool IsRune() const { return IsMine() && pSpell; }
    virtual bool Load(TESFile * apFile);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    BGSProjectile * GetProjectileBase() const;
    void SetProjectileOrientation(const NiMatrix3 & aRot);
    float QPower() const { return fPower; }
    void SetRange(float afRange) { fRange = afRange; }
    float QRange() const { return fRange; }
    void SetWeaponSource(const BGSObjectInstanceT<TESObjectWEAP> &arSource) { WeaponSource = arSource; }
    const BGSObjectInstanceT<TESObjectWEAP> & QWeaponSource() const { return WeaponSource; }
    void SetAmmoSource(TESAmmo * apSource) { pAmmoSource = apSource; }
    TESAmmo * QAmmoSource() const { return pAmmoSource; }
    void SetEquipIndex(BGSEquipIndex aEquipIndex) { EquipIndex = aEquipIndex; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    void SetDamage(float afDamage) { fDamage = afDamage; }
    float GetDistanceDamageMult(TESObjectREFR * apTarget) const;
    float GetBaseDamage() const { return fDamage; }
    float GetTotalDamage() const;
    void SetAge(float afAge) { fAge = afAge; }
    float QAge() const { return fAge; }
    void SetDesiredTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) { hDesiredTarget = ahRef; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDesiredTarget() const { return hDesiredTarget; }
    void GetDesiredTargetWorldLoc(Actor * apCaster, NiPoint3 & arLocation);
    void SetExplosion(BGSExplosion * apExplosion) { pExplosion = apExplosion; }
    void SetExplosionTimer(float afExplosionTimer) { fExplosionTimer = afExplosionTimer; }
    float GetExplosionTimer() const { return fExplosionTimer; }
    float GetSpeed() const;
    void SetDistanceMoved(float afDist) { fDistanceMoved = afDist; }
    float QDistanceMoved() const { return fDistanceMoved; }
    const NiPoint3 & GetMovementDirection() const { return MovementDirection; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetShooter() const { return hShooter; }
    void SetShooter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahShooter) { hShooter = ahShooter; }
    bool GetIgnoresResist() const;
    void SetSpeedMult(float afSpeedMult) { fSpeedMult = afSpeedMult; }
    float GetSpeedMult() { return fSpeedMult; }
    void SetAlpha(float);
    float GetAlpha() const { return fAlpha; }
    BGSBodyPartDefs::LIMB_ENUM QTargetLimb() const { return eTargetLimb; }
    void SetCollisionController(bhkNPCollisionObject * apColObj);
    bhkNPCollisionObject * QCollisionController() const;
    virtual void SetActorCause(ActorCause * apActorCause);
    virtual ActorCause * GetActorCause() const;
    const Projectile::ImpactData *GetImpactData() const { return ImpactsA.QEmpty() ? 0 : &ImpactsA.GetFirst(); }
    Projectile::ImpactData * GetImpactData(TESObjectREFR * apRef);
    const BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator> & GetImpacts() const { return ImpactsA; }
    bool IsFlagSet(unsigned __int64 aeFlag) const { return (uiFlags & aeFlag) != 0; }

    void SetFlag(unsigned __int64 aeFlag, bool abValue) {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }

    bool GetImpactProcessed() const { return (uiFlags & 0x400000) ? true : false; }
    void SetImpactProcessed(bool abValue) { SetFlag(0x400000, abValue); }
    void AttachLight();
    void UpdateLight();
    void DetachLight();
    void TurnOffTracer();
    void TurnOffParticles(bool abDetach);
    bool IsEditorCreated() const;
    static void GetConeEndpoints(NiPoint3 * apPoints, int aiNumPoints, const NiPoint3 & arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset);
    static NiAVObject * PickSceneGraph(NiAVObject * apObject, const NiPoint3 & arPickFrom, const NiPoint3 & arDirection, float & arfPickLength, bool abIgnoreHead);
    static bool PickSceneGraph(bhkPickData & arPickData, NiAVObject * apObject, bool abIgnoreHead, bool abSort);
    bool TestProjectileInTriggerZone();
    bool FindBlastNodes(NiAVObject * apRoot, NiPoint3 & arBlastPosition);
    bool GetMineReactsToTarget(Actor * apTarget, Actor * apShooterActor, TESFaction * apOwnerFaction);
    static bool ProcessTargetPick(bhkPickData & arPickData, Projectile * apProjectile);
    MagicItem * QSpell() const { return pSpell; }
    MagicSystem::CastingSource QCastingSource() const { return eCastingSource; }
    virtual MagicCaster * GetMagicCaster(MagicSystem::CastingSource);
    MagicCaster * DetermineMagicCaster() const;
    void SetPosition(const NiPoint3 & arLoc);
    void GetPosition(NiPoint3A & aptLoc);
    void SetHeading(float afAngle);
    float GetHeading() const { return data.Angle.z; }
    void SetLooking(float afAngle);
    float GetLooking() const { return data.Angle.x; }
    bool ApplyGravity(const NiPoint3 & arMovementVector, float afTimeDelta);
    void HandleNew3D(NiAVObject * ap3D);

    void RemoveImpacts() {
        ImpactsA.Clear();
        SetFlag(0x8000400000, false);
    }

    bool ShouldBeRemoved() const;
    virtual void GetLinearVelocity(NiPoint3 & arVelocity) const;
    const NiPoint3 & QVelocity() const { return Velocity; }
    void CalcVelocityVector();
    NiAVObject * GetFireNode() const;
    bool GetFireNodePos(NiPoint3 & arPos) const;
    void ApplyDecals(const NiPoint3 & arContactPoint, const NiPoint3 & arContactNormal, unsigned int aeMaterial, bool abPermanent, BGSImpactData * apImpactData, BGSDecalGroup * apDecalGroup, bool abForceAdd, Projectile::ImpactData * apImpactInstance);
    BGSImpactDataSet * GetImpactDataSet();
    NiNode * QMuzzleFlashArt() const { return spMuzzleFlashArt; }
    BGSMaterialType * GetMaterialAtImpact(TESObjectREFR * apTargetRef, const NiPoint3 & arHitLocation, CFilter aCollisionFilter, hknpBodyId aBodyId, unsigned int aShapeKey, NiNode * apClosestBone, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);
    BGSMaterialType * GetMaterialAtImpact(TESObjectREFR * apTargetRef, const NiPoint3 & arHitLocation, const hknpCollisionResult & arResult, NiNode * apClosestBone, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);
    static void PreCacheCollisionShapes();
    static void FreeCachedCollisionShapes();
    static bool IsTriggerBoxCollisionLayer(COL_LAYER aeCollisionLayer);
    void GetCollisionFilter(CFilter & arFilter) const;
    COL_LAYER GetCollisionLayer() const;
    void Move(const NiPoint3 & arFrom, const NiPoint3 & arTo);
    void Move(const NiPoint3 & afDeltaTime);
    void Move(float afDeltaTime);
    void AimProjectile();
    void AimAtPoint(const NiPoint3 & arTargetLocation);
    const NiPointer<NiAVObject> & QTargetLimbObj() const { return spTargetLimbObj; }
    void SetClonePoolKey(NiAVObject * apKey) { pClonePoolKey = apKey; }
    void CombatHit(Actor * apCollidee);
    void Do3DLoaded();
protected:
    void InitializeFromLaunch(const ProjectileLaunchData & arData);
    TESBoundObject * HandleAmmoRefLaunch(const ProjectileLaunchData & arData);
    void DropRef();
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspNewGraph) const;
    static bool IsValidImpact(TESObjectREFR * apCollidee, const CFilter aiFilter, Projectile * apProjectile, hknpBodyId aHitBodyId);
    bool HandleSpellCollision(TESObjectREFR * apTargetRef, const NiPoint3 & arHitLocation, const NiPoint3 & arHitNormal, const COL_LAYER aeCollisionLayer, const unsigned int auiMaterial);
    void CastSpell(TESObjectREFR * apTargetRef, const NiPoint3 & arHitLocation, float afEffectiveness, float afAreaOverride);
    bool CheckTriggerBox(TESObjectREFR * apTarget, COL_LAYER aeCollisionLayer);
    void SetVelocity(const NiPoint3 & arVel) {
        Velocity.x = arVel.x;
        Velocity.y = arVel.y;
        Velocity.z = arVel.z;
    }
    void SetMovementDelta(const NiPoint3 & arDelta, bool abAddDistance);
    void Sync3DWithReference(bool abSyncRotation, bool abDoArcReorientation, NiAVObject * ap3D);
    void GetRotation(NiMatrix3 & arRotation, NiAVObject * apFireNode);
    void SpawnCollisionEffects(TESObjectREFR * apCollidee, const NiPoint3 & arContactPoint, const NiPoint3 & arContactNormal, unsigned int aeMaterial, bool abRotateToProjectileDirection, Projectile::ImpactData * apImpactInstance);
    void SpawnMuzzleFlash();
    void ApplyImpactForce(const NiPoint3 & arContactPoint, const NiPoint3 & arDirection, hknpBodyId aBodyId);
    Explosion * CheckExplosion(float afDelta);
    bool CheckExplosionProximity();
    void ComputeCastInfo(const bhkWorld & arWorld, NiPoint3A & arOrigin, NiPoint3A & arLength, CFilter & arFilter) const;
    void StartCountdownSound();
    void StopCountdownSound();
    void StopMainSound();
    EffectSetting * QSpellAVEffect() const { return pAVEffect; }
    BGSExplosion * QExplosion() const { return pExplosion; }
    bool Check3DLoaded();
    bool GetProjectileArtReady();
    bool HasMuzzleFlash() const;
    bool GetMuzzleFlashReady();
private:
    void RequestArt();
    static void AnimationsLoadedCallback(void * apProjectile);
    void SetPower(float afValue) { fPower = afValue; }
public:
    static const unsigned __int64 HITSCAN_MODE;
    static const unsigned __int64 NO_3D;
    static const unsigned __int64 NO_CHARCONTROLLER;
    static const unsigned __int64 NO_COLLISION;
    static const unsigned __int64 TRACER;
    static const unsigned __int64 FADING;
    static const unsigned __int64 REORIENT;
    static const unsigned __int64 POST_PROCESS;
    static const unsigned __int64 GRAPHICS_LOADED;
    static const unsigned __int64 TURNED_OFF;
    static const unsigned __int64 ACTIVE_IN_INVENTORY;
    static const unsigned __int64 INVENTORY_FREAKOUT;
    static const unsigned __int64 ALWAYS_HIT_TARGET;
    static const unsigned __int64 SPAWN_EXPLOSION_AT_IMPACT;
    static const unsigned __int64 NO_PLAYER_PROXIMITY;
    static const unsigned __int64 KILL_ON_EXPLOSION;
    static const unsigned __int64 PROJECTILE_INITIALIZED;
    static const unsigned __int64 FAKE_SHOT;
    static const unsigned __int64 ADDONS_PENDING;
    static const unsigned __int64 SHOOTER_IN_COMBAT;
    static const unsigned __int64 USE_NO_AMMO;
    static const unsigned __int64 AUTO_AIM;
    static const unsigned __int64 IMPACT_PROCESSED;
    static const unsigned __int64 SUBCLASS_HANDLES_IMPACTS;
    static const unsigned __int64 CRITICAL_HIT;
    static const unsigned __int64 KILLED;
    static const unsigned __int64 TURN_OFF_SFX_IN_VATS;
    static const unsigned __int64 IS_BLOCK_CANDIDATE;
    static const unsigned __int64 DUAL_CAST;
    static const unsigned __int64 USE_ORIGIN;
    static const unsigned __int64 FORCE_EXPLODE;
    static const unsigned __int64 NEAR_TARGET;
    static const unsigned __int64 FIRST_MOVE_COMPLETE;
    static const unsigned __int64 NO_DAMAGE_OUTSIDE_COMBAT;
    static const unsigned __int64 FORCED_MISS;
    static const unsigned __int64 IGNORE_NON_TARGET_ACTORS;
    static const unsigned __int64 RICOCHET;
    static const unsigned __int64 HIT_BY_PROJECTILE;
    static const unsigned __int64 PENETRATES;
    static const unsigned __int64 RESET_IMPACTS;
    static const unsigned __int64 IMPACTED_WATER;
    static const unsigned __int64 IGNORE_NEAR_COLLISIONS;
    static const unsigned __int64 PROJECTILE_INIT_QUEUED;
    static const unsigned int MAX_PENETRATION_IMPACTS;
protected:
    static hkRefPtr<hknpSphereShape> spPreCachedShape1S;
    static hkRefPtr<hknpSphereShape> spPreCachedShape2S;
    static hkRefPtr<hknpSphereShape> spPreCachedShape3S;
    static hkRefPtr<hknpSphereShape> spAtLargeCachedShapeS;
    static SettingT<INISettingCollection> fMostCommonRadius1S;
    static SettingT<INISettingCollection> fMostCommonRadius2S;
    static SettingT<INISettingCollection> fMostCommonRadius3S;
    BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator> ImpactsA;  // 0x110
    NiTransform kFollowOffset;  // 0x130
    NiPointer<bhkNPCollisionObject> spCollisionObject;  // 0x170
    NiPointer<TESObjectREFR> spDroppedRefr;  // 0x178
private:
    NiPoint3 MovementDirection;  // 0x180
    NiPoint3 Velocity;  // 0x18c
    NiPointer<NiLight> spLight;  // 0x198
    NiPointer<ActorCause> spActorCause;  // 0x1a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;  // 0x1a8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;  // 0x1ac
    BSSoundHandle hSndHandle;  // 0x1b0
    BSSoundHandle hSndCountdown;  // 0x1b8
    BGSExplosion * pExplosion;  // 0x1c0
    MagicItem * pSpell;  // 0x1c8
    MagicSystem::CastingSource eCastingSource;  // 0x1d0
    EffectSetting * pAVEffect;  // 0x1d8
    NiPointer<QueuedFile> spProjectileDBFiles;  // 0x1e0
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hMuzzleFlashDBHandle;  // 0x1e8
    NiPointer<NiNode> spMuzzleFlashArt;  // 0x1f0
    BSMagicShaderParticles * pParticles;  // 0x1f8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;  // 0x200
    NiPointer<NiAVObject> spTargetLimbObj;  // 0x208
    NiAVObject * pClonePoolKey;  // 0x210
    float fPower;  // 0x218
    float fSpeedMult;  // 0x21c
    float fRange;  // 0x220
    float fAge;  // 0x224
    float fDamage;  // 0x228
    float fAlpha;  // 0x22c
    float fExplosionTimer;  // 0x230
    float fBlinkTimer;  // 0x234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;  // 0x238
    TESAmmo * pAmmoSource;  // 0x248
    BGSEquipIndex EquipIndex;  // 0x250
    float fDistanceMoved;  // 0x254
    float fMovementDelta;  // 0x258
    float fScale;  // 0x25c
    unsigned __int64 uiFlags;  // 0x260
    bool bArtRequested;  // 0x268
    bool bAnimationsLoaded;  // 0x269
};

class HealthDamageFunctor : public MagicItemTraversalFunctor {
public:
    HealthDamageFunctor(TESObjectREFR *apCaster, TESObjectREFR *apTarget) : pCaster(apCaster), pTarget(apTarget) {}
    virtual BSContainer::ForEachResult operator()(EffectItem * apItem);
    float QDamage() const { return QFloatResult(); }
protected:
    TESObjectREFR * pCaster;  // 0x10
    TESObjectREFR * pTarget;  // 0x18
};
