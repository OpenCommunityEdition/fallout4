#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathinglocation.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatpath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/bgsworldlocation.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextSearch;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatDebugText;
class CombatSearchLocation;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class CombatBehaviorContextSearch : public CombatBehaviorContext<CombatBehaviorContextSearch> {
public:
    CombatBehaviorContextSearch() : uiCurrentSearchPriority(0) {}
    void Enter();
    void Exit();
    bool FindSearchLocation(CombatSearchLocation & arSearchLocation);

    bool CheckForNewSearchLocation() {
        CombatSearchLocation searchLocation;
        return FindSearchLocation(searchLocation);
    }

    unsigned int QCurrentSearchPriority() const { return uiCurrentSearchPriority; }

    void SetCurrentSearchPriority(unsigned int auiPriority) {
        uiCurrentSearchPriority = auiPriority;
        fCurrentSearchStartTimeStamp = AITimer::QTimer();
    }

    void SetCoverLocation(CombatCoverLocation * apCoverLocation);
    void SetInvestigateLocation(const BGSWorldLocation &arInvestigateLocation) { InvestigateLocation = arInvestigateLocation; }
    const BGSWorldLocation & QInvestigateLocation() const { return InvestigateLocation; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x0
    BGSWorldLocation InvestigateLocation;  // 0x8
    AITimer CheckInterruptTimer;  // 0x20
    AITimeStamp fCurrentSearchStartTimeStamp;  // 0x28
    unsigned int uiCurrentSearchPriority;  // 0x2c
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority);
    CombatBehaviorSearchAction() {}
    unsigned int GetSearchPriority() { return GetContext()->QCurrentSearchPriority(); }
    void SetSearchPriority(unsigned int auiPriority) { GetContext()->SetCurrentSearchPriority(auiPriority); }
};

class CombatBehaviorSearch : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearch(unsigned int auiPriority);
    CombatBehaviorSearch() {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckTimer;  // 0x8
};

class CombatBehaviorSearchWander : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchWander(unsigned int auiPriority);
    CombatBehaviorSearchWander() {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};

class CombatBehaviorSearchLocation : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchLocation(unsigned int auiPriority);
    CombatBehaviorSearchLocation() {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    bool CheckSearchLocationSeen(Actor * apAttacker);
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x8
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;  // 0x10
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x18
    NiPointer<CombatAimController> spAimController;  // 0x20
    AITimer CheckTimer;  // 0x28
    CombatSearchLocation SearchLocation;  // 0x30
    BSPathingLocation SearchPathingLocation;  // 0x60
};

class CombatBehaviorSearchCenter : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchCenter(unsigned int auiPriority);
    CombatBehaviorSearchCenter() {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};

class CombatBehaviorSearchInvestigateDoor : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSearchDoor;  // 0x8
    AITimer FadeTimer;  // 0xc
};

class CombatBehaviorSearchInvestigateFromCover : public CombatBehaviorIdle {
public:
    CombatBehaviorSearchInvestigateFromCover(float afTime = 0.25f) : CombatBehaviorIdle(afTime) {}
    void Enter();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatAimController> spAimController;  // 0x8
};

class CombatBehaviorSearchTakeCover : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x8
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;  // 0x10
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x18
    NiPointer<CombatAimController> spAimController;  // 0x20
    AITimer WaitTimer;  // 0x28
};
