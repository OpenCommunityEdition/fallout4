#pragma once
#include <float.h>
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatActorHitEvent;
class CombatBehaviorAttackFromCover;
class CombatBehaviorContextCover;
class CombatBehaviorFindCover;
class CombatBehaviorWaitBehindCover;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatDebugText;
class CombatSuppressiveFireRequest;
class NiPoint3;

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    CombatBehaviorContextCover() : ucAttackFromCoverFailedCount(0), bAttackLocationThreatened(false), bAttackLocationInvalid(false) {}
    void Enter();
    void Update();
    void Exit();
    bool CheckCoverLocation(const CombatCoverLocation * apCoverLocation) const;
    void LeaveCoverLocation();
    void EnteredCoverLocation(CombatCoverLocation * apCoverLocation);
    void ChangeCoverStance(ACTOR_STANCE aeNewStance, bool abDirection);
    const NiPointer<CombatCoverLocation> & QCoverLocation() const { return spCoverLocation; }
    float CalcChangeStanceChance() const;
    float CalcChangePositionChance() const;
    float CalcCoverAdvanceChance() const;
    float CalcCoverFlankChance() const;
    float CalcChangeCoverChance() const;
    float CalcCoverPairedRushChance() const;
    float CalcBlindFireChance() const;
    float CalcCoverWaitTime() const;
    bool CanBlindFire() const;
    bool ShouldMoveInCover() const;
    bool UpdateCoverLocationData();
    bool CheckAtCoverLocation() const;
    bool CheckShouldFail() const;
    bool StartAttackFromCover();
    void StopAttackFromCover();
    void SetAttackFromCoverResult(bool abResult);
    bool QAttackFromCoverFailed() const { return ucAttackFromCoverFailedCount > 0; }
    unsigned char QAttackFromCoverFailedCount() const { return ucAttackFromCoverFailedCount; }
    bool IsSuppressing() const;
    bool CheckSuppressiveFireAvailable() const;
    bool RequestSuppressiveFire(const NiPoint3 & arDestination, NiPointer<CombatSuppressiveFireBehavior> & arspBehavior) const;
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest & arRequest) const;
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest & arRequest);
    void StopSuppressiveFireBehavior();
    const NiPointer<CombatSuppressiveFireBehavior> & QSuppressiveFireBehavior() const { return spSuppressiveFireBehavior; }
    float QDuration() const { return UpdateTimer.ElapsedTime(); }
    float GetTimeInCover() const { return fEnteredCoverTimeStamp.ElapsedTime(); }
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void CreateSuppressiveFireRequest(CombatSuppressiveFireRequest &, const NiPoint3 &) const;
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x0
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 0x8
    AITimer UpdateTimer;  // 0x10
    AITimeStamp fEnteredCoverTimeStamp;  // 0x18
    AITimeStamp fAttackedFromCoverTimeStamp;  // 0x1c
    unsigned char ucAttackFromCoverFailedCount;  // 0x20
    bool bAttackLocationThreatened;  // 0x21
    bool bAttackLocationInvalid;  // 0x22
};

class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
protected:
    CombatBehaviorFindCover(CombatBehaviorFindCover & afSearchRadius);
public:
    CombatBehaviorFindCover(float afSearchRadius = -1.0f) : fSearchRadius(afSearchRadius) {}
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    void QueuePath();
    void StartPath();
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x8
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;  // 0x10
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x18
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 0x20
    AITimer CheckCoverLocationTimer;  // 0x28
    float fSearchRadius;  // 0x30
};

class CombatBehaviorCoverAdvance : public CombatBehaviorFindCover {
public:
    void Enter();
};

class CombatBehaviorCoverFlank : public CombatBehaviorFindCover {
public:
    void Enter();
    void Update();
};

class CombatBehaviorCoverRush : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    void StartPath();
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 0x8
    AITimer CheckPathTimer;  // 0x10
};

class CombatBehaviorCoverPairedRush : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    void StartPath();
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckPathTimer;  // 0x8
};

class CombatBehaviorChangeCoverPosition : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x8
    unsigned int uiConnectedCoverDirection;  // 0x10
    AITimer CheckCoverLocationTimer;  // 0x14
};

class CombatBehaviorAttackFromCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>, public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>, public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent> {
public:
    void Enter();
    void Update();
    void Exit();
    void ProcessEvent(const CombatActorHitEvent & arRequest);
    void ProcessEvent(CombatSuppressiveFireRequest & arRequest);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer WaitTimer;  // 0x4
    AITimer AttackTimer;  // 0xc
    NiPointer<CombatPath> spPath;  // 0x18
};

class CombatBehaviorBlindFireFromCover : public CombatBehaviorAttackFromCover {
public:
    void Enter();
    void Update();
};

class CombatBehaviorWaitBehindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>, public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest> {
protected:
    CombatBehaviorWaitBehindCover(CombatBehaviorWaitBehindCover & afTime);
public:
    CombatBehaviorWaitBehindCover(float afTime = -FLT_MAX) : WaitTimer(afTime) {}
    void Enter();
    void Update();
    void ProcessEvent(CombatSuppressiveFireRequest & arRequest);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatAimController> spAimController;  // 0x8
    NiPointer<CombatPath> spPath;  // 0x10
    AITimer WaitTimer;  // 0x18
};

class CombatBehaviorChangeCoverStance : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Enter();
    void Update();
};

class CombatBehaviorChangeCoverDirection : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer WaitTimer;  // 0x0
};
