#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatthreatmap.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSPathingRequest;
class CombatBehaviorContextAvoidThreat;
class CombatDebugText;
class NiPoint3;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
    bool ProcessThreats();
    const NiPointer<CombatThreat> & QThreat() const { return spThreat; }
    bool CheckShouldEvade() const;
    bool CheckShouldDodge() const;
    bool CheckShouldAvoid() const;
    bool CheckShouldUseCover() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatThreat> spThreat;  // 0x0
};

class CombatBehaviorAvoidThreatBase : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat> {
public:
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void RestartInterruptedPath(const NiPoint3 & arStartLocation);
    NiPointer<CombatPath> spPath;  // 0x0
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spInterruptedPath;  // 0x8
};

class CombatBehaviorEvadeThreat : public CombatBehaviorAvoidThreatBase {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatAimController> spAimController;  // 0x10
};

class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatAimController> spAimController;  // 0x10
    AITimer WaitTimer;  // 0x18
    AITimer CheckThreatTimer;  // 0x20
};

class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase {
public:
    CombatBehaviorAvoidThreat() : fThreatScore(0.0f) {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatAimController> spAimController;  // 0x10
    AITimer WaitTimer;  // 0x18
    AITimer CheckThreatTimer;  // 0x20
    float fThreatScore;  // 0x28
};

class CombatBehaviorAvoidThreatCover : public CombatBehaviorAvoidThreatBase {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer WaitTimer;  // 0x10
};
