#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorpackagedata.h"
#include "shared/ai/packagedata.h"
#include "shared/ai/packagedefs.h"

class Actor;
class ActorPackageLoadFormBuffer;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IAIWorldLocation;
class PackageTarget;
template <int T, int U> class BSUntypedPointerHandle;

class GuardPackageData : public TESPackageData {
public:
    GuardPackageData();
    virtual ~GuardPackageData();
    void SetWarningMaxCount(int);
    int GetWarningMaxCount() const;
    void SetTimeBetweenWarnings(float);
    float GetTimeBetweenWarnings() const;
    bool SetGuardLinkedRef() const;
    void SetGuardLinkedRef(bool);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    float fTimeBetweenWarnings;  // 0x8
    int iWarningMaxCount;  // 0xc
    bool bGuardLinkedRef;  // 0x10
};

class GuardActorPackageData : public ActorPackageData {
public:
    enum GUARD_STATE {
        GUARD_STATE_INIT,
        GUARD_STATE_WAIT_TO_ATTACK,
    };
    GuardActorPackageData();
    virtual ~GuardActorPackageData();
    virtual PTYPE GetPackageType();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(ActorPackageLoadFormBuffer * apCustomLoadGameBuffer);
    virtual void InitLoadGame(ActorPackageLoadFormBuffer * apLoadGameBuffer);
    GuardActorPackageData::GUARD_STATE GetState() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetWarnedActor() const;
    int GetWarningCount() const;
    float GetWarningTimer() const;
    bool QInterruptMode() const;
    const IAIWorldLocation * QWarnOnlyArea() const;
    const IAIWorldLocation * QWarnAndAttackArea() const;
    const IAIWorldLocation * QAttackImmediatelyArea() const;
    PackageTarget * QSuspiciousOf() const;
    const IAIWorldLocation * QWarnFromLoc() const;
    bool QWaitingForIdleToFinish() const;
    void SetState(GuardActorPackageData::GUARD_STATE aeState);
    void SetWarnedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void IncWarningCount();
    void IncWarningTimer(float afTime);
    void ResetWarningTimer();
    void ResetWarningCount();
    void SetInterruptMode(bool abmode);
    void SetAreas(const IAIWorldLocation * apWarnOnlyArea, const IAIWorldLocation * apWarnAndAttackArea, const IAIWorldLocation * apAttackImmediatelyArea);
    void SetSuspiciousOf(PackageTarget * apSuspiciousOf);
    void SetWarnFromLoc(const IAIWorldLocation * apWarnFromLoc);
    void SetWaitingForWarnAnimToFinish(bool abVal);
private:
    GuardActorPackageData::GUARD_STATE eState;  // 0x8
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hGuardWarnedActor;  // 0xc
    int iWarningCount;  // 0x10
    float fGuardTimer;  // 0x14
    const IAIWorldLocation * pWarnOnlyArea;  // 0x18
    const IAIWorldLocation * pWarnAndAttackArea;  // 0x20
    const IAIWorldLocation * pAttackImmediatelyArea;  // 0x28
    PackageTarget * pSuspiciousOf;  // 0x30
    const IAIWorldLocation * pWarnFromLoc;  // 0x38
    bool bInterruptMode;  // 0x40
    bool bWaitingForWarnAnimToFinish;  // 0x41
};
