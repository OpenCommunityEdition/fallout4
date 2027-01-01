#pragma once
#include <float.h>
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatpath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/bgsworldlocation.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextFlee;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatDebugText;

class CombatBehaviorContextFlee : public CombatBehaviorContext<CombatBehaviorContextFlee> {
public:
    void Enter();
    void Exit();
    bool CheckShouldFlee() const;
    bool StartFlee() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static void AddFleeAvoidNodes(CombatPath * apPath, float afCost);
};

class CombatBehaviorFleeBase : public CombatBehaviorContextAction<CombatBehaviorContextFlee> {
public:
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatAimController> spAimController;  // 0x8
};

class CombatBehaviorFleeToAlly : public CombatBehaviorFleeBase {
public:
    void Enter();
};

class CombatBehaviorFleeThroughDoor : public CombatBehaviorFleeBase {
public:
    void Enter();
};

class CombatBehaviorFleeToCover : public CombatBehaviorFleeBase {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x10
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x18
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;  // 0x20
};

class CombatBehaviorFlee : public CombatBehaviorFleeBase {
public:
    CombatBehaviorFlee(float afAvoidNodeCost = FLT_MAX) : fAvoidNodeCost(afAvoidNodeCost) {}
    void Enter();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    float fAvoidNodeCost;  // 0x10
};

class CombatBehaviorPanic : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
};

class CombatBehaviorHide : public CombatBehaviorContextAction<CombatBehaviorContextFlee> {
public:
    CombatBehaviorHide(float afHideTime = 10000.0f) {
        HideTimer.Reset(afHideTime);
        CheckHideTimer.Reset(1.0f);
    }
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer HideTimer;  // 0x0
    AITimer CheckHideTimer;  // 0x8
};

class CombatBehaviorContextHide : public CombatBehaviorContextFlee {
public:
    CombatBehaviorContextHide() : fUnreachableTargetDistance(0.0f) {}
    void Enter();
    void Update();
    void Exit() {}
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BGSWorldLocation UnreachableTargetWorldLoc;  // 0x0
    float fUnreachableTargetDistance;  // 0x18
};
