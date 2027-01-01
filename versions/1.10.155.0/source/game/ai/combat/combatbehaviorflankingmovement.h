#pragma once
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextFlankingMovement;
class CombatDebugText;
class CombatDisableAimController;
class CombatFlankingSearchData;
class CombatPath;
class CombatTargetLocation;
class CombatTargetLocationSearch;
class CombatTargetLocationSearchResult;
class CombatTrackTargetAimController;

class CombatBehaviorContextFlankingMovement : public CombatBehaviorContext<CombatBehaviorContextFlankingMovement> {
public:
    bool CheckShouldStalk() const;
    bool CheckShouldStop(float afDistance);
    bool CheckShouldDistract() const;
    void SetTargetLocation(CombatTargetLocation * apTargetLocation);
    const NiPointer<CombatTargetLocation> & QTargetLocation() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatTargetLocation> spTargetLocation;  // 0x0
};

class CombatBehaviorFlank : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatDisableAimController> spAimController;  // 0x8
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;  // 0x10
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;  // 0x18
};

class CombatBehaviorChase : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;  // 0x8
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;  // 0x10
    NiPointer<CombatTrackTargetAimController> spAimController;  // 0x18
};

class CombatBehaviorStalk : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer StalkTimer;  // 0x8
    NiPointer<CombatTrackTargetAimController> spAimController;  // 0x10
};

class CombatBehaviorFlankDistant : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatDisableAimController> spAimController;  // 0x8
};

class CombatBehaviorDistract : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatDisableAimController> spAimController;  // 0x8
    NiPointer<CombatFlankingSearchData> spSearchData;  // 0x10
    AITimer UpdateTimer;  // 0x18
};
