#pragma once
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatpath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextRangedMovement;
class CombatDebugText;

class CombatBehaviorContextRangedMovement : public CombatBehaviorContext<CombatBehaviorContextRangedMovement> {
public:
    CombatBehaviorContextRangedMovement() {}
    ~CombatBehaviorContextRangedMovement();
    void Enter();
    void Exit();
    bool CheckOutOfRange();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatTrackTargetAimController> spAimController;  // 0x0
};

class CombatBehaviorStrafe : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};

class CombatBehaviorCrouch : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer CrouchTimer;  // 0x0
};

class CombatBehaviorCheckRangedTarget : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    AITimer UpdateTimer;  // 0x0
};

class CombatBehaviorMaintainOptimalRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    bool CreatePath();
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckPathTimer;  // 0x8
    NiPoint3 TargetLocation;  // 0x10
};

class CombatBehaviorAcquireOptimalRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement> {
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

class CombatBehaviorAdjustRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};
