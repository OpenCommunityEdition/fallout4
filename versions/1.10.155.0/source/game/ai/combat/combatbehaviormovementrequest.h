#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatBehaviorContextMovementRequest;
class CombatBehaviorWaitForMovementRequest;
class CombatDebugText;
class CombatMovementRequest;
class CombatMovementRequestEvent;
class CombatPath;
template <class T, class U> class CombatBehaviorWaitForEventBase;
template <int T, int U> class BSUntypedPointerHandle;

class CombatBehaviorContextMovementRequest : public CombatBehaviorContext<CombatBehaviorContextMovementRequest> {
public:
    void Exit();
    const NiPointer<CombatMovementRequest> & QRequest() const { return spRequest; }
    void SetRequest(CombatMovementRequest * apRequest);
    bool ClearRequest() {
        SetRequest(0);
        return false;
    }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatMovementRequest> spRequest;  // 0x0
};

class CombatBehaviorWaitForMovementRequest : public CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent> > {
public:
    void ProcessEvent(const CombatMovementRequestEvent & arEvent);
};

class CombatBehaviorMovementRequest : public CombatBehaviorContextAction<CombatBehaviorContextMovementRequest> {
public:
    void Enter();
    void Update();
    void Exit();
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatMovementRequest> spRequest;  // 0x0
};

class CombatMovementRequest : public CombatSharedObject {
public:
    enum STATE {
        NONE,
        ACTIVE,
        COMPLETED,
        FAILED,
        WAITING,
        STATE_COUNT,
    };
    enum PRIORITY {
        LOW,
        MEDIUM,
        HIGH,
        PRIORITY_COUNT,
    };
    virtual void Start() {}
    virtual void Update() {}
    virtual void Clear() {}
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &) const {}
#endif
    CombatMovementRequest::PRIORITY QPriority() const { return static_cast<PRIORITY>(Flags.GetValue(27, 3)); }
    void SetPriority(CombatMovementRequest::PRIORITY aValue) { Flags.SetValue(27, 3, aValue); }
    CombatMovementRequest::STATE QState() const { return static_cast<STATE>(Flags.GetValue(29, 7)); }
    void SetState(CombatMovementRequest::STATE aValue) { Flags.SetValue(29, 7, aValue); }
    CombatMovementRequest(CombatMovementRequest::PRIORITY aePriority) : Flags(0) { SetPriority(aePriority); }
    bool QActive() const { return QState() == ACTIVE; }
    bool QFinished() const { return QState() == COMPLETED || QState() == FAILED; }
    bool QCompleted() const { return QState() == COMPLETED; }
    bool QWaiting() const { return QState() == WAITING; }
    bool QFailed() const { return QState() == FAILED; }
    bool QShared() const { return m_uiRefCount >= 2; }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    CombatFlagsT<int> Flags;  // 0x10
};

class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    CombatMovementRequestFollowActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatPath * apPath, CombatMovementRequest::PRIORITY aePriority);
    CombatMovementRequestFollowActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatMovementRequest::PRIORITY aePriority);
    CombatMovementRequestFollowActor();
    virtual void Start();
    virtual void Update();
    virtual void Clear();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMovementRequestFollowActor");
        return uiclassType;
    }
protected:
    NiPointer<CombatPath> spPath;  // 0x18
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x20
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x24
    float fDistance;  // 0x28
};
