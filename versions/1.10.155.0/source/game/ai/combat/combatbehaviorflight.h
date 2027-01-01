#pragma once
#include <float.h>
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combattargetselector.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorGroundAttack;
class CombatBehaviorHover;
class CombatBehaviorLand;
class CombatDebugText;
class NiPoint3;
class TESObjectREFR;

class CombatBehaviorTakeoff : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
};

class CombatBehaviorDiveBomb : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};

template <class T>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction {
public:
    CombatBehaviorTrackedFlightAction() { uiActiveCount++; }
    ~CombatBehaviorTrackedFlightAction() { uiActiveCount--; }
    static unsigned int QActiveCount() { return uiActiveCount; }
protected:
    static unsigned int uiActiveCount;
};

class CombatBehaviorHover : public CombatBehaviorTrackedFlightAction<CombatBehaviorHover> {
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
    AITimer HoverTimer;  // 0x10
    AITimer StrafeTimer;  // 0x18
};

class CombatBehaviorOrbit : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer OrbitTimer;  // 0x8
};

class CombatBehaviorGroundAttack : public CombatBehaviorTrackedFlightAction<CombatBehaviorGroundAttack> {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatDisableActionController> spDisableActionController;  // 0x8
    AITimer WaitTimer;  // 0x10
};

class CombatBehaviorLand : public CombatBehaviorTrackedFlightAction<CombatBehaviorLand> {
public:
    CombatBehaviorLand(float afDistance = FLT_MAX) : fDistance(afDistance) {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    bool CheckDistance(TESObjectREFR * apLandMarker, const NiPoint3 & arPoint) const;
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatDisableActionController> spDisableActionController;  // 0x8
    float fDistance;  // 0x10
};

class CombatBehaviorLandNearby : public CombatBehaviorLand {
public:
    CombatBehaviorLandNearby(float afDistance = FLT_MAX) : CombatBehaviorLand(afDistance) {}
    void Enter();
};

class CombatBehaviorPerchAttack : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    bool CheckTargetAngle(TESObjectREFR * apPerch, Actor * apTarget) const;
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatDisableActionController> spDisableActionController;  // 0x8
    AITimer WaitTimer;  // 0x10
    AITimer CheckTargetTimer;  // 0x18
};

class CombatBehaviorFlyingAttack : public CombatBehaviorAction {
public:
    CombatBehaviorFlyingAttack() : TargetLocation(NiPoint3::ZERO) {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatTargetSelectorFixed> spTargetSelector;  // 0x8
    NiPointer<CombatDisableActionController> spDisableActionController;  // 0x10
    NiPoint3 TargetLocation;  // 0x18
    AITimer CheckTargetTimer;  // 0x24
};

class CombatBehaviorOrbitDistant : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};
