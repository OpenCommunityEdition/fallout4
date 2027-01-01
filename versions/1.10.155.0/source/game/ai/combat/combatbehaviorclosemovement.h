#pragma once
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combattargetmap.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextCloseMovement;
class CombatDebugText;
class CombatTargetLocationSearch;
class CombatTargetLocationSearchResult;

class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement> {
public:
    CombatBehaviorContextCloseMovement() {}
    ~CombatBehaviorContextCloseMovement();
    void Enter();
    bool CheckOutOfRange() const;
    bool CheckOutOfPosition() const;
    bool CheckShouldStop(float afDistance);
    bool CheckShouldFallbackToRanged() const;
    const NiPointer<CombatTrackTargetAimController> & QAimController() const { return spAimController; }
    void SetTargetLocation(CombatTargetLocation * apTargetLocation);
    const NiPointer<CombatTargetLocation> & QTargetLocation() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatTrackTargetAimController> spAimController;  // 0x0
    NiPointer<CombatTargetLocation> spTargetLocation;  // 0x8
};

class CombatBehaviorAdvance : public CombatBehaviorContextAction<CombatBehaviorContextCloseMovement> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatTrackTargetAimController> spAimController;  // 0x8
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;  // 0x10
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;  // 0x18
};

class CombatBehaviorReposition : public CombatBehaviorAdvance {
public:
    void Enter();
};

class CombatBehaviorSurround : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};

class CombatBehaviorFallback : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckPathTimer;  // 0x8
    AITimer WaitTimer;  // 0x10
};

class CombatBehaviorFallbackToRanged : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckPathTimer;  // 0x8
};

class CombatBehaviorCircle : public CombatBehaviorContextAction<CombatBehaviorContextCloseMovement> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckPathTimer;  // 0x8
};

class CombatBehaviorBackoff : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckPathTimer;  // 0x8
};

class CombatBehaviorCircleDistant : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};
