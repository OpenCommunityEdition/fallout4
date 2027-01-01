#pragma once
#include <float.h>
#include "bscore/bsthashmap.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handletypes.h"

class AITimeStamp;
class Actor;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatAreaChangedEvent;
class CombatBehaviorCheckUnreachableTarget;
class CombatBehaviorFollowPath;
class CombatBlackboardFlag;
class CombatDebugText;
class CombatDisableAimController;
class CombatTrackTargetAimController;
class CombatUnreachableTargetAddedEvent;
class NiPoint3;
class TESObjectREFR;
template <class T, class U> struct BSTDefaultScatterTable;
template <int T, int U> class BSUntypedPointerHandle;

class CombatBehaviorMovementIdle : public CombatBehaviorIdle {
public:
    CombatBehaviorMovementIdle(float afTime = 0.25f) : CombatBehaviorIdle(afTime) {}
    void Enter();
};

class CombatBehaviorTrackTarget : public CombatBehaviorAction {
public:
    CombatBehaviorTrackTarget(float afMaxDistance = FLT_MAX, bool abTrackLastSeen = true);
    ~CombatBehaviorTrackTarget();
    void Update() {}
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatTrackTargetAimController> spAimController;  // 0x0
};

class CombatBehaviorWatchTarget : public CombatBehaviorMovementIdle {
public:
    CombatBehaviorWatchTarget(float afTime = 0.25f, float afMaxDistance = FLT_MAX, bool abWatchLastSeen = false);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatTrackTargetAimController> spAimController;  // 0x8
};

class CombatBehaviorFaceAngle : public CombatBehaviorAction {
public:
    CombatBehaviorFaceAngle(float afAngle = 0.0f, bool abRelative = false);
    ~CombatBehaviorFaceAngle();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatAimController> spAimController;  // 0x0
    float fAngle;  // 0x8
};

class CombatBehaviorDisableAim : public CombatBehaviorAction {
public:
    CombatBehaviorDisableAim(unsigned int auiPriority);
    ~CombatBehaviorDisableAim();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatDisableAimController> spAimController;  // 0x0
};

class CombatBehaviorEnableBlackboardFlag : public CombatBehaviorBranch {
public:
    CombatBehaviorEnableBlackboardFlag(const CombatBlackboardFlag * apFlag);
    CombatBehaviorEnableBlackboardFlag() {}
    void Enter();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    const CombatBlackboardFlag * pFlag;  // 0x0
};

class CombatBehaviorSetBlackboardFlag : public CombatBehaviorAction {
public:
    CombatBehaviorSetBlackboardFlag(const CombatBlackboardFlag * apFlag, bool abValue);
    CombatBehaviorSetBlackboardFlag() {}
};

class CombatBehaviorSetBlackboardData : public CombatBehaviorAction {
public:
    CombatBehaviorSetBlackboardData() {}
    template <class T, class U>
    CombatBehaviorSetBlackboardData(const CombatBlackboardKey<T> *apKey, const U &arData) {
        GetCombatController()->QCombatBlackboard()->Set(*apKey, arData);
    }
};

class CombatBehaviorCheckUnreachableTarget : public CombatBehaviorAction, public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatUnreachableTargetAddedEvent>, public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatAreaChangedEvent> {
public:
    CombatBehaviorCheckUnreachableTarget() {}
    ~CombatBehaviorCheckUnreachableTarget();
    void Enter();
    void Update();
    void ProcessEvent(const CombatAreaChangedEvent & arEvent);
    void ProcessEvent(const CombatUnreachableTargetAddedEvent & arEvent);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, AITimeStamp, BSTDefaultScatterTable> UnreachableTargetMap;  // 0x8
    NiPointer<CombatPath> spPath;  // 0x38
    AITimer WaitTimer;  // 0x40
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentTarget;  // 0x48
};

class CombatBehaviorFollowPath : public CombatBehaviorAction {
protected:
    CombatBehaviorFollowPath(CombatBehaviorFollowPath & arspPath);
public:
    CombatBehaviorFollowPath(const NiPointer<CombatPath> & arspPath);
    CombatBehaviorFollowPath();
    ~CombatBehaviorFollowPath();
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};

class CombatBehaviorMoveToLocation : public CombatBehaviorFollowPath {
public:
    CombatBehaviorMoveToLocation(const NiPoint3 & arLocation, float afRadius);
    CombatBehaviorMoveToLocation();
};

class CombatBehaviorMoveToReference : public CombatBehaviorFollowPath {
public:
    CombatBehaviorMoveToReference(TESObjectREFR * apRef, float afRadius);
    CombatBehaviorMoveToReference() {}
};

class CombatBehaviorReturnToCombatArea : public CombatBehaviorAction {
public:
    CombatBehaviorReturnToCombatArea() {}
    ~CombatBehaviorReturnToCombatArea();
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatArea> spCombatArea;  // 0x8
};

class CombatBehaviorFindValidLocation : public CombatBehaviorAction {
public:
    CombatBehaviorFindValidLocation() {}
    ~CombatBehaviorFindValidLocation();
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
};

class CombatBehaviorFindValidLocationLargeActor : public CombatBehaviorFindValidLocation {
public:
    void Enter();
    void Exit();
};

class CombatBehaviorFindValidLocationOnNavmesh : public CombatBehaviorFindValidLocation {
public:
    void Enter();
    void Exit();
};

class CombatDisableActionController : public CombatObject {
public:
    CombatDisableActionController(Actor * apActor);
    CombatDisableActionController() {}
    virtual ~CombatDisableActionController();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatDisableActionController");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x10
};
