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
    int GetWarningMaxCount() const { return iWarningMaxCount; }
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
    virtual PTYPE GetPackageType() { return PTYPE_GUARD; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(ActorPackageLoadFormBuffer * apCustomLoadGameBuffer);
    virtual void InitLoadGame(ActorPackageLoadFormBuffer * apLoadGameBuffer);
    GuardActorPackageData::GUARD_STATE GetState() const { return eState; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetWarnedActor() const { return hGuardWarnedActor; }
    int GetWarningCount() const { return iWarningCount; }
    float GetWarningTimer() const { return fGuardTimer; }
    bool QInterruptMode() const { return bInterruptMode; }
    const IAIWorldLocation * QWarnOnlyArea() const { return pWarnOnlyArea; }
    const IAIWorldLocation * QWarnAndAttackArea() const { return pWarnAndAttackArea; }
    const IAIWorldLocation * QAttackImmediatelyArea() const { return pAttackImmediatelyArea; }
    PackageTarget * QSuspiciousOf() const { return pSuspiciousOf; }
    const IAIWorldLocation * QWarnFromLoc() const { return pWarnFromLoc; }
    bool QWaitingForIdleToFinish() const { return bWaitingForWarnAnimToFinish; }
    void SetState(GuardActorPackageData::GUARD_STATE aeState) { eState = aeState; }
    void SetWarnedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void IncWarningCount() { ++iWarningCount; }
    void IncWarningTimer(float afTime) { fGuardTimer = afTime + fGuardTimer; }
    void ResetWarningTimer() { fGuardTimer = 0; }
    void ResetWarningCount() { iWarningCount = 0; }
    void SetInterruptMode(bool abmode) { bInterruptMode = abmode; }
    void SetAreas(const IAIWorldLocation * apWarnOnlyArea, const IAIWorldLocation * apWarnAndAttackArea, const IAIWorldLocation * apAttackImmediatelyArea);
    void SetSuspiciousOf(PackageTarget * apSuspiciousOf);
    void SetWarnFromLoc(const IAIWorldLocation * apWarnFromLoc);
    void SetWaitingForWarnAnimToFinish(bool abVal) { bWaitingForWarnAnimToFinish = abVal; }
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
