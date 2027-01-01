#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/hitdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actionpoints.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

class Actor;
class ActorMagicCaster;
class BGSCameraPath;
class BGSCameraShot;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSLight;
class BSTArrayHeapAllocator;
class MagicItem;
class NiAVObject;
class NiPoint3;
class Projectile;
class ProjectileBeginUpdateEvent;
class ProjectileLaunchData;
class SpellItem;
class TESActionData;
class TESHitEvent;
class TESIdleForm;
class TESObjectREFR;
class TESObjectWEAP;
class VATS;
class VATSCameraContext;
class VATSCommand;
class WeaponFiredEvent;
struct TESDeathEvent;
template <class T, class U> class BSPointerHandle;
template <class T> class BSSimpleList;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class VATSCommand : public BSIntrusiveRefCounted {
public:

    unsigned int DecRef() {
        if (QRefCount() == 2 && hitData.QVATSCommand() == this)
            hitData.ClearVATSCommand();
        return BSIntrusiveRefCounted::DecRef();
    }

    VATSCommand(const VATSCommand & arCommand);
    VATSCommand();
    ~VATSCommand();
    void Initialize();

    void DecFireShot() {
        if (ucFireShots)
            --ucFireShots;
    }

    ActionPoints::Action eAction;  // 0x4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x8
    BGSBodyPartDefs::LIMB_ENUM eLimb;  // 0xc
    NiPointer<NiAVObject> spAimAtObj;  // 0x10
    HitData hitData;  // 0x20
    SpellItem * pMeleeImpactEffect;  // 0x100
    float fActionPointCost;  // 0x108
    float fMinActionTime;  // 0x10c
    float fActionExecuteDelay;  // 0x110
    float fFakeShotFrequency;  // 0x114
    float fDamageMult;  // 0x118
    unsigned int uiLoadedAmmoCount;  // 0x11c
    unsigned char ucFireShots;  // 0x120
    bool bStranger : 1;  // 0x121
    bool bParalyzingPalm : 1;  // 0x121
    bool bLeftHandCast : 1;  // 0x121
    bool bExecuteAction : 1;  // 0x121
    bool bActionExecuteSuccess : 1;  // 0x121
    bool bNextShotCausesCritical : 1;  // 0x121
    bool bSpendCriticalCharge : 1;  // 0x121
    bool bAttackChanceHit : 1;  // 0x121
    bool bShotFired : 1;  // 0x122
    bool bCriticalAttack : 1;  // 0x122
    bool bSyncedAnim : 1;  // 0x122
    bool bAttemptChain : 1;  // 0x122
    bool bAllowWarp : 1;  // 0x122
    bool bMeleeSneakAttack : 1;  // 0x122
};

class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<ProjectileBeginUpdateEvent>, public BSTEventSink<TESHitEvent>, public BSTEventSink<TESDeathEvent> {
public:
    enum VATS_MODE_ENUM {
        VATS_MODE_NONE,
        VATS_PLAYBACK,
        VATS_MODE_COUNT,
    };
    VATS();
    virtual ~VATS();
#ifdef BETAVERSION
    float GetDynamicCamCutTime() const;
    float GetDynamicCamShotTimer() const;
#endif
    static void InitializeCommand(VATSCommand & arCommand, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, ActionPoints::Action aeAction);
    static float PredictCommandDamage(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspCommand);
    static void AimActorAtObject(Actor & arActor, NiPointer<NiAVObject> & aspObject, bool abMelee);
    static bool IsValidForCritical(const VATSCommand & arCommand);

    template <class T>
    void ForEachCommand(const T &arFunc) const {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(kSpinLock);
        CommandsA.ForEach(arFunc);
    }

    static bool IsValidGoalLocation(const TESObjectREFR * apTarget, float & arNavmeshZ);
    static void SetupSightedCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspSightCommand, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, const NiPointer<NiAVObject> & aspAimObj);
    static void SetupReloadCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspReloadCommand, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, const NiPointer<NiAVObject> & aspAimObj);
    void InitVATSActor(Actor * apActor);
    void ClearVATSActors();
    VATS::VATS_MODE_ENUM GetMode() const { return eMode; }
    void SetMode(VATS::VATS_MODE_ENUM aeMode);
    bool IsInVats() const { return eMode != VATS_MODE_NONE; }
    float QPlaybackTimer() const { return fVATSPlaybackTimer; }
    int QCameraAction() const;
    BGSCameraPath * QCameraPath() const;
    float GetPlayerDamageTakenMult() const;
    BGSBodyPartDefs::LIMB_ENUM GetTargetLimb();
    unsigned int GetQueuedTargetCountUnique() const;
    void SetForce1stPerson(bool abForce1st);
    void ProcessAttack(bool abForceVATS, TESObjectREFR * apTarget);
    void ProcessSpell(ActorMagicCaster & arCaster);
    void DoVATSPlayback(VATSCommand & arCommand, bool abForce);
    void InitPlayerDeath();
    void QueueAction(VATSCommand & arCommand);
    void QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback, bool abForceQuitNow);
    bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspCommand) const;
    bool GetConditionFunctionAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspCommand);
    void Update();
    unsigned int QCount() const { return CommandsA.QSize(); }
    void GetTargetPos(NiPoint3 & arPos) const;
    void SetFirstProjectile(const NiPointer<Projectile> & aspProjectile);
    Projectile * GetFirstProjectile() const { return spFirstProjectile; }
    void SetLastProjectile(const NiPointer<Projectile> & aspProjectile);
    Projectile * GetLastProjectile() const { return spLastProjectile; }
    void UpdateFollowCameraLocation(Projectile * apProjectile);
    void SetForceCameraPath(BGSCameraPath * apPath);
    void SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult);
    float QMagicTimeSlowdown() const { return fMagicTimeSlowdown; }
    float QPlayerMagicTimeSlowdown() const { return fPlayerMagicTimeSlowdown; }
    float GetPlayerUpdateMult() const;
    void SetDebugPlayerTimeMultiplier(float afMultiplier) const;
    float GetTargetUpdateMult(const TESObjectREFR * apUpdatingRef) const;
    float GetUpdateMult(const TESObjectREFR * apUpdatingRef) const;
    void ClearCommandList();
    void RemoveLastCommand();
    BSSimpleList<BGSCameraShot *> * GetCameraList() const;
    BGSCameraShot * GetCurrentCamera() const;
    float GetCurrentCameraTimer() const;
    float GetCurrentCameraMinTimer() const;
    const NiPointer<Actor> & QAttacker() const { return spVATSAttacker; }
    const NiPointer<Actor> & QStranger() const { return spStranger; }
    const NiPointer<TESObjectREFR> & QTarget() const { return spVATSTarget; }
    bool CanActivateCriticals() const;
    void IncrementKillCount() { ++iKillCount; }
    int QKillCount() const { return iKillCount; }
    bool ApplyCritical();
    void SetProjectileLaunchData(ProjectileLaunchData & arLaunchData, NiAVObject * apFireObject);
    void CreateVATSLight();
    void DestroyVATSLight();
    void UpdateVATSLight(const NiPoint3 & arAttackerPos, const NiPointer<TESObjectREFR> & aspVictim);
    virtual BSEventNotifyControl ProcessEvent(const TESDeathEvent &, BSTEventSource<TESDeathEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent &, BSTEventSource<TESHitEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ProjectileBeginUpdateEvent &, BSTEventSource<ProjectileBeginUpdateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent &, BSTEventSource<WeaponFiredEvent> *);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    void FreeHeadAction();
    void PrepareCommandQueue(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspCommand);
    void EvaluateCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspCommand);
    bool UseNextCamera();
    void SetupAttackerWarp(VATSCommand & arCommand);
    bool CanPlayerStartVATS() const;
    TESObjectREFR * PredictRangedAttackCollision(TESObjectREFR & arTarget, MagicItem * apSpell, MagicSystem::CastingSource aeSource);
    void KillPredictionProjectile();
    bool CalculateProbableKillShot(Actor * apTarget);
    bool DoVATSRangedKillCamera(Actor * apAttacker, Actor * apTarget, TESObjectWEAP * apWeapon);
    void ClearCurrentCamera();
    void ForceDefaultCamera();
    void SetNextAttackAsCritical();
    void QueryCommandAction(Actor & arActor, VATSCommand & arCommand, TESActionData & arActionData);
    void ExecuteCommandAction(Actor & arActor, VATSCommand & arCommand, TESActionData & arActionData);
    BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;  // 0x28
    VATS::VATS_MODE_ENUM eMode;  // 0x40
    VATSCameraContext & rCameraContext;  // 0x48
    float fCastingAfterKillDelay;  // 0x50
    NiPointer<Projectile> spFirstProjectile;  // 0x58
    NiPointer<Projectile> spLastProjectile;  // 0x60
    float fFakeShotCounter;  // 0x68
    TESIdleForm * pMeleeAttack;  // 0x70
    NiPointer<BSLight> spVATSLight;  // 0x78
    int iKillCount;  // 0x80
    float fMagicTimeSlowdown;  // 0x84
    float fPlayerMagicTimeSlowdown;  // 0x88
    NiPointer<TESObjectREFR> spVATSTarget;  // 0x90
    NiPointer<Actor> spVATSAttacker;  // 0x98
    NiPointer<Actor> spStranger;  // 0xa0
    NiPointer<Projectile> spPredictionProjectile;  // 0xa8
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spReloadCommand;  // 0xb0
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spSightedCommand;  // 0xb8
    float fVATSPlaybackTimer;  // 0xc0
    float fVATSCommandTimer;  // 0xc4
    bool bProjectileNearTarget;  // 0xc8
    bool bApplyCritical;  // 0xc9
    bool bFirstAttackExecuted;  // 0xca
    bool bFirstAttackFired;  // 0xcb
    bool bReadyForShutdown;  // 0xcc
    bool bWantsStranger;  // 0xcd
    mutable BSSpinLock kSpinLock;  // 0xd0
#ifdef BETAVERSION
public:
    void DrawPath(const unsigned int) const;
#endif
};

namespace VATSEvents {

struct ModeChange {
    VATS::VATS_MODE_ENUM eOldMode;  // 0x0
    VATS::VATS_MODE_ENUM eNewMode;  // 0x4
};

}  // namespace VATSEvents
