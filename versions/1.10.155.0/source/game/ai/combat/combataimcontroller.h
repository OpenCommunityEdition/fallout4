#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatAimController.h"
#ifdef BETAVERSION
class BSGeometryConstructor;
class CombatDebugText;
#endif

class Actor;
class ActorStance;
class BGSEquipIndex;
class BGSLoadGameBuffer;
class BGSObjectInstance;
class BGSProjectile;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class CombatAimController;
class CombatAimControllerBase;
class CombatController;
class CombatMeleeAimController;
class CombatProjectileAimController;
class CombatProjectileDebugData;
class CombatTargetPtrProxy;
class CombatTrackTargetAimController;
class NiAVObject;
class NiPoint3;
class Projectile;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTTuple;
template <class T> class CombatFlagsT;
template <class T> class CombatHandlePtrProxy;
template <int T, int U> class BSUntypedPointerHandle;

class CombatAimControllerBase : public CombatObject {
public:
    CombatAimControllerBase(const CombatAimControllerBase &arCombatAimControllerBase) {}
    CombatAimControllerBase() {}
    virtual ~CombatAimControllerBase();
};

class CombatAimController : public CombatAimControllerBase {
public:
    enum PRIORITY {
        NONE,
        VERY_LOW,
        LOW,
        MEDIUM,
        HIGH,
        VERY_HIGH,
        CRITICAL,
        PRIORITY_COUNT,
    };
    enum FLAGS {
        ACTIVE = 1,
        DISABLED,
        OFFENSIVE = 4,
        LONG_RANGE = 8,
        DISABLE_AIM = 16,
        BLOCKED = 32,
        FIRING = 64,
        AIMED = 128,
        READY = 256,
        IGNORE_AIM = 512,
        CONTINUOUS = 0x400,
        CHECK_AIM = 0x800,
        USE_SUPPRESSIVE_FIRE = 0x1000,
        FORCE_SUPPRESSIVE_FIRE = 0x2000,
        INACTIVE = 0x4000,
        FAILED = 0x8000,
    };
    virtual bool CheckAim(float afMaxAngle);
    virtual bool CheckAim(const NiPoint3 & afMaxAngle);
    virtual bool CheckAim(const NiPoint3 & arLocation, const NiPoint3 & arTargetLocation);
    virtual bool CheckAim(const ActorStance & arLocation, const NiPoint3 & arTargetLocation);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &, TESObjectREFR &);
    virtual bool CheckExactAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    virtual const NiPoint3 & GetTargetLocation() const { return AimLocation; }
    virtual void Update();
    virtual void ClearCombatController() { pCombatController = 0; }
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
    virtual void DisplayDebugTextInternal(const CombatDebugText & arDebugText) const;
    virtual void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
#endif
    virtual CombatAimController * Clone() const;
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    CombatAimController(CombatController * apCombatController, CombatAimController::PRIORITY aePriority, const NiPoint3 & arAimLocation);
    CombatAimController(CombatController * apCombatController, CombatAimController::PRIORITY aePriority);
    CombatAimController() : Flags(0) {}
    virtual ~CombatAimController();
    void SetAim(const NiPoint3 & arAimLocation);
    void ClearAim();
    const NiPoint3 & QAimLocation() const { return AimLocation; }
    bool QActive() const { return QFlag(ACTIVE) && !QFlag(INACTIVE); }
    void SetInactive(bool abInactive) { SetFlag(INACTIVE, abInactive); }
    void SetPriority(CombatAimController::PRIORITY aePriority) {
        ePriority = aePriority;
        eCurrentPriority = aePriority;
    }
    unsigned int GetCurrentPriority() const { return CalculatePriority(eCurrentPriority); }
    unsigned int GetPriority() const { return CalculatePriority(ePriority); }
    unsigned int CalculatePriority(CombatAimController::PRIORITY aePriority) const;
    void Enable() { SetFlag(DISABLED, false); }

    void Disable() {
        SetFlag(DISABLED, true);
        ClearAim();
    }

    void SetEnabled(bool abValue) {
        if (abValue)
            Enable();
        else
            Disable();
    }

    bool QEnabled() const { return !QFlag(DISABLED); }
    bool QAimEnabled() const { return QEnabled() && QActive() && !QFlag(DISABLE_AIM); }
    void SetOwnerID(TESForm *apForm, unsigned int auiID) { uiOwnerID = CalculateOwnerID(apForm, auiID); }
    void SetOwnerID(unsigned int);
    unsigned int QOwnerID() const { return uiOwnerID; }
    BGSEquipIndex QEquipIndex() const { return uiOwnerID & 0xff; }

    void Start() {
        if (CheckShouldUpdate())
            Update();
    }

    bool CheckShouldUpdate() const { return UpdateTimer.Check() && QEnabled(); }
    float QUpdateTime() const { return UpdateTimer.QStartTime(); }
    void SetUpdateTime(float afTime) { UpdateTimer.Reset(afTime); }

    void ForceUpdate() {
        if (UpdateTimer.QStartTime() < AITimer::QTimer())
            Update();
    }

    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return pCombatController ? pCombatController->GetAttacker() : CombatHandlePtrProxy<Actor>(static_cast<Actor *>(0));
    }

    CombatTargetPtrProxy GetTarget() const {
        return hTarget ? CombatTargetPtrProxy(hTarget)
                       : pCombatController ? CombatTargetPtrProxy(pCombatController->GetTarget()) : CombatTargetPtrProxy();
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargetHandle() const {
        return hTarget ? hTarget
                       : BSPointerHandle<TESObjectREFR>(pCombatController ? pCombatController->QTargetHandle()
                                                                          : BSPointerHandle<Actor>(BSUntypedPointerHandle<>::hNull));
    }

    bool IsCombatTarget() const { return !hTarget || (pCombatController && pCombatController->QTargetHandle() == hTarget); }
    void SetTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) { hTarget = ahTarget; }
    bool HasTargetLOS(float afTime) const;
    bool HasTargetLOS() const;
    bool IsTargetKnown(float afTime) const;
    bool IsTargetSuspected(float afTime) const;
    bool IsTargetObstructed() const;
    bool IsTargetSeen() const;
    bool GetTargetLastSeenLocation(NiPoint3 & arLocation) const;
    bool GetTargetLastVisibleLocation(NiPoint3 & arLocation) const;
    bool GetTargetLastAttackLocation(NiPoint3 & arLocation) const;
    bool GetTargetLastKnownLocation(NiPoint3 & arLocation) const;
    bool GetTargetLastSuspectedLocation(NiPoint3 & arLocation) const;
    bool GetTargetLastDetectedEventLocation(NiPoint3 & arLocation) const;
    float GetTargetDistanceSquared() const;
    void TargetChanged();
    void Register();
    void Unregister();
    void SetCombatController(CombatController * apCombatController) { pCombatController = apCombatController; }
    CombatController * QCombatController() const { return pCombatController; }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatAimController");
        return uiclassType;
    }
    static unsigned int CalculateOwnerID(TESForm *apForm, unsigned int auiID) {
        BSASSERT(142, auiID < 255, "Invalid ID calculating for CombatAimController");
        return (apForm ? apForm->GetFormID() << 8 : 0) | auiID;
    }
protected:
    CombatController * pCombatController;  // 0x10
    NiPoint3 AimLocation;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x24
    CombatAimController::PRIORITY ePriority;  // 0x28
    CombatAimController::PRIORITY eCurrentPriority;  // 0x2c
    unsigned int uiOwnerID;  // 0x30
    CombatFlagsT<int> Flags;  // 0x34
    AITimer UpdateTimer;  // 0x38
};

class CombatTrackTargetAimController : public CombatAimController {
public:
    CombatTrackTargetAimController(CombatController * apCombatController, CombatAimController::PRIORITY aePriority, float afMaxDistance, bool abTrackLastSeen);
    CombatTrackTargetAimController() {}
    virtual void Update();
    virtual CombatTrackTargetAimController * Clone() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
    virtual void DisplayDebugTextInternal(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTrackTargetAimController");
        return uiclassType;
    }
protected:
    float fMaxDistance;  // 0x40
    bool bTrackLastSeen;  // 0x44
};

class CombatMeleeAimController : public CombatTrackTargetAimController {
public:
    CombatMeleeAimController(CombatController * apCombatController, CombatAimController::PRIORITY aePriority, float afMinDistance, float afMaxDistance);
    CombatMeleeAimController() {}
    virtual void Update();
    virtual bool CheckAim(const NiPoint3 & arLocation, const NiPoint3 & arTargetLocation);
    virtual bool CheckAim(const NiPoint3 & arLocation);
    virtual CombatMeleeAimController * Clone() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMeleeAimController");
        return uiclassType;
    }
protected:
    float fMinDistance;  // 0x48
};

class CombatProjectileAimController : public CombatAimController {
public:
    CombatProjectileAimController(CombatController * apCombatController, BGSProjectile * apProjectile, const BGSObjectInstance & arItem, NiAVObject * apFireNode, float afMaxRange, CombatAimController::PRIORITY aePriority);
    CombatProjectileAimController() : Range(0.0f, 0.0f) {}
    virtual void Update();
    void SetAim(const NiPoint3 & arAimLocation);
    bool CheckRange();
    bool CheckFiringArc(float afMaxAngle);
    virtual bool CheckAim(const ActorStance & arStance, const NiPoint3 & arLocation, TESObjectREFR & arTargetLocation);
    virtual bool CheckAim(const ActorStance & arStance, const NiPoint3 & arLocation, const NiPoint3 & arTargetLocation);
    virtual bool CheckAim(const ActorStance & arLocation, const NiPoint3 & arTargetLocation);
    virtual bool CheckAim(const NiPoint3 & arLocation, const NiPoint3 & arTargetLocation);
    virtual bool CheckAim(const NiPoint3 & afMaxAngle);
    virtual bool CheckAim(float afMaxAngle);
    bool CheckExactAim(Actor & arAttacker, TESObjectREFR & arTarget, const ActorStance & arStance, const NiPoint3 & arLocation, const NiPoint3 & arRotation, const NiPoint3 & arTargetAimLocation);
    virtual bool CheckExactAim(const ActorStance & arStance, const NiPoint3 & arLocation, const NiPoint3 & arRotation, const NiPoint3 & arTargetAimLocation);
    bool CheckProjectileAim(Actor * apAttacker, TESObjectREFR * apTarget, const NiPoint3 & arFireLocation, const NiPoint3 & arAimLocation, const NiPoint3 & arTargetLocation) const;
    virtual const NiPoint3 & GetTargetLocation() const { return TargetLocation; }
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
    virtual void DisplayDebugTextInternal(const CombatDebugText & arDebugText) const;
    virtual void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
#endif
    void SetFireTime(float afFireTime) { fFireTime = afFireTime; }
    float QFireTime() const { return fFireTime; }
    const NiPoint3 & QImpactLocation() const { return TargetLocation; }
    float QImpactTime() const { return fImpactTime; }
    void SetProjectileSpeed(float);
    void SetProjectileDelay(float afDelay) { fProjectileDelay = afDelay; }
    void SetAimVariance(float afValue) { fAimVariance = afValue; }
    void SetMinRange(float afValue) { Range.SetMinRange(afValue); }
    void SetMaxRange(float afValue) { Range.SetMaxRange(afValue); }
    const CombatRange & QRange() const { return Range; }
    void StartFiring();
    void StopFiring();

    void SetReady(bool abReady) {
        SetFlag(READY, abReady);
        if (!abReady)
            SetFlag(FIRING, false);
    }

    float QBlockedTime() const { return fBlockedTimeStamp.IsSet() ? fBlockedTimeStamp.ElapsedTime() : 0.0f; }
protected:
    void CalculateFireLocation(Actor * apActor, const NiPoint3 & arActorLocation, const NiPoint3 & arActorRotation, const NiPoint2 & arAimAngles, NiPoint3 & arFireLocation) const;
public:
    static bool CalculateFireLocation(const Actor * apActor, BGSEquipIndex aEquipIndex, const ActorStance & arStance, const NiPoint3 & arActorLocation, const NiPoint3 & arActorRotation, const NiPoint2 & arAimLocation, NiPoint3 & arFireLocation);
    static bool CalculateFireLocation(const Actor * apActor, BGSEquipIndex aEquipIndex, const ActorStance & arStance, const NiPoint3 & arActorLocation, const NiPoint3 & arActorRotation, const NiPoint3 & arAimLocation, NiPoint3 & arFireLocation);
    static bool CalculateFireLocationOffset(const Actor * apActor, BGSEquipIndex aEquipIndex, const ActorStance & arStance, const NiPoint2 & arAimAngles, NiPoint3 & arFireLocationOffset);
    virtual CombatProjectileAimController * Clone() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatProjectileAimController");
        return uiclassType;
    }
protected:
    void CalculateAimLocation(const NiPoint3 & arFireLocation, const NiPoint3 & arTargetAimLocation, NiPoint3 & arAimLocation);
    void CalculateAimLocation(const NiPoint3 & arFireLocation, TESObjectREFR & arTarget, const NiPoint3 & arTargetLocationOffset, bool abAnticipateTargetLocation, NiPoint3 & arTargetLocation, NiPoint3 & arAimLocation, float & arfImpactTime);
    void CalculateAimLocation();
    void CalculateSuppressiveFireLocation();
    void CalculateAimOffset(Actor * apTarget, const NiPoint3 & arTargetAttackOffset, ACTOR_LOS_LOCATION aeLOSLocation);
    BGSProjectile * pProjectile;  // 0x40
    float fProjectileSpeed;  // 0x48
    float fProjectileRadius;  // 0x4c
    float fProjectileDelay;  // 0x50
    NiPoint3 AnticipatedLocation;  // 0x54
    NiPoint3 AnticipatedRotation;  // 0x60
    NiPoint2 AnticipatedAimAngles;  // 0x6c
    NiPoint3 AnticipatedFireLocation;  // 0x74
    NiPoint3 TargetLocation;  // 0x80
    NiPoint3 TargetLocationOffset;  // 0x8c
    NiPoint3 AimOffset;  // 0x98
    float fImpactTime;  // 0xa4
    float fFireTime;  // 0xa8
    CombatRange Range;  // 0xac
    float fAimVariance;  // 0xb4
    NiPointer<NiAVObject> spFireNode;  // 0xb8
    AITimeStamp fBlockedTimeStamp;  // 0xc0
    BSFixedString FireNodeName;  // 0xc8
};

class CombatDisableAimController : public CombatAimController {
public:
    enum FLAGS {
        DISABLE_WHILE_ATTACKING = 0x40000000,
        DISABLE_ATTACKING = -2147483648,
    };
    CombatDisableAimController(CombatController * apCombatController, CombatAimController::PRIORITY aePriority, CombatFlagsT<int> aFlags);
    CombatDisableAimController() {}
    virtual ~CombatDisableAimController();
    virtual void Update();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    void SetAttackingDisabled(bool abValue);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatDisableAimController");
        return uiclassType;
    }
};

class CombatMatchTargetAimController : public CombatAimController {
public:
    CombatMatchTargetAimController(CombatController * apCombatController, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, CombatAimController::PRIORITY aePriority);
    CombatMatchTargetAimController() {}
    virtual void Update();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMatchTargetAimController");
        return uiclassType;
    }
};

class CombatProjectileDebugData : public CombatObject {
public:
    enum STATUS {
        PENDING,
        HIT,
        MISSED,
        STATUS_COUNT,
    };
    struct ProjectileData {
        typedef BSTTuple<NiPoint3, NiPoint3> Location;
        ProjectileData(const CombatProjectileDebugData * apProjectileDebugData, Projectile * apProjectile);
        ProjectileData();
        ~ProjectileData();
        void Update(const CombatProjectileDebugData * apProjectileDebugData);
        void AddLocation(const CombatProjectileDebugData * apProjectileDebugData, const NiPoint3 & arLocation);
        BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator> LocationArray;  // 0x0
        NiPointer<Projectile> spProjectile;  // 0x18
        CombatProjectileDebugData::STATUS eStatus;  // 0x20
        AITimer UpdateTimer;  // 0x24
    };
    CombatProjectileDebugData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahAttacker, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, const NiPoint3 & arAnticipatedAttackerLocation, const NiPoint3 & arAnticipatedAttackerRotation, const NiPoint2 & arAnticipatedAimAngles, const NiPoint3 & arAnticipatedFireLocation, const NiPoint3 & arAnticipatedTargetLocation, const NiPoint3 & arAimLocation, const NiPoint3 & arImpactLocation, float afFireTime, float afImpactTime);
    CombatProjectileDebugData() {}
    virtual ~CombatProjectileDebugData() { ClearArray(ProjectileArray, true); }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatProjectileDebugData");
        return uiclassType;
    }

#ifdef BETAVERSION
    void Update();
    void AddProjectile(Actor *apAttacker, Projectile *apProjectile);
    float GetHitPercent() const;

    unsigned int QProjectileCount() const { return ProjectileArray.QSize(); }
    const CombatProjectileDebugData::ProjectileData *QProjectileData(unsigned int auiIndex) const { return ProjectileArray.GetAt(auiIndex); }
    BSPointerHandle<TESObjectREFR> QTarget() const { return hTarget; }
    const NiPoint3 &QAttackerLocation() const { return AttackerLocation; }
    const NiPoint3 &QAttackerRotation() const { return AttackerRotation; }
    const NiPoint2 &QAttackerAimAngles() const { return AttackerAimAngles; }
    const NiPoint3 &QAnticipatedAttackerLocation() const { return AnticipatedAttackerLocation; }
    const NiPoint3 &QAnticipatedFireLocation() const { return AnticipatedFireLocation; }
    const NiPoint3 &QAnticipatedAttackerRotation() const { return AnticipatedAttackerRotation; }
    const NiPoint2 &QAnticipatedAttackerAimAngles() const { return AnticipatedAttackerAimAngles; }
    const NiPoint3 &QActualAttackerLocation() const { return ActualAttackerLocation; }
    const NiPoint3 &QActualFireLocation() const { return ActualFireLocation; }
    const NiPoint3 &QActualAttackerRotation() const { return ActualAttackerRotation; }
    const NiPoint2 &QActualAttackerAimAngles() const { return ActualAttackerAimAngles; }
    const NiPoint3 &QTargetLocation() const { return TargetLocation; }
    const NiPoint3 &QAnticipatedTargetLocation() const { return AnticipatedTargetLocation; }
    const NiPoint3 &QActualTargetLocation() const { return ActualTargetLocation; }
    float QAnticipatedFireTime() const { return fAnticipatedFireTime; }
    float QAnticipatedImpactTime() const { return fAnticipatedImpactTime; }
    float QActualFireTime() const { return fActualFireTime; }
    float QActualImpactTime() const { return fActualImpactTime; }
    AITimeStamp QTimeStamp() const { return fTimeStamp; }
#endif

protected:
    BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator> ProjectileArray;  // 0x10
    NiPoint3 AttackerLocation;  // 0x28
    NiPoint3 AnticipatedAttackerLocation;  // 0x34
    NiPoint3 AnticipatedFireLocation;  // 0x40
    NiPoint3 ActualAttackerLocation;  // 0x4c
    NiPoint3 ActualFireLocation;  // 0x58
    NiPoint3 TargetLocation;  // 0x64
    NiPoint3 AnticipatedTargetLocation;  // 0x70
    NiPoint3 ActualTargetLocation;  // 0x7c
    NiPoint3 AimLocation;  // 0x88
    NiPoint3 ImpactLocation;  // 0x94
    NiPoint3 AttackerRotation;  // 0xa0
    NiPoint3 AnticipatedAttackerRotation;  // 0xac
    NiPoint3 ActualAttackerRotation;  // 0xb8
    NiPoint2 AttackerAimAngles;  // 0xc4
    NiPoint2 AnticipatedAttackerAimAngles;  // 0xcc
    NiPoint2 ActualAttackerAimAngles;  // 0xd4
    float fAnticipatedFireTime;  // 0xdc
    float fAnticipatedImpactTime;  // 0xe0
    float fActualFireTime;  // 0xe4
    float fActualImpactTime;  // 0xe8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0xec
    AITimeStamp fTimeStamp;  // 0xf0
#ifdef BETAVERSION
public:
    const NiPoint3 &QAimLocation() const;
    const NiPoint3 &QImpactLocation() const;
#endif
};
