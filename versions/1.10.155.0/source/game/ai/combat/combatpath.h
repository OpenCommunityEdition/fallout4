#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatPath.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class BSActorPathingMessageQueue;
class BSPathingAvoidNode;
class BSPathingGoal;
class CombatPathController;
template <class T, class U> class CombatPathingRequestGeneric;
class NiPoint3;
class TESObjectREFR;

class CombatPath : public CombatObject {
    friend class CombatPathDestination;
    friend class CombatPathUtilities;

public:
    enum SPEED {
        SPEED_NONE,
        SPEED_WALK,
        SPEED_FAST_WALK,
        SPEED_JOG,
        SPEED_SLOW_RUN,
        SPEED_RUN,
        SPEED_FAST_RUN,
        SPEED_SPRINT,
        SPEED_COUNT,
    };
    enum DIRECTION {
        FORWARD,
        BACKWARD,
        LEFT,
        RIGHT,
        DIRECTION_COUNT,
    };
    enum STATE {
        NONE,
        BUILDING,
        FOLLOWING,
        RETRYING,
        PAUSED,
        COMPLETED,
        FAILED,
        QUEUED,
        BUILT,
        REQUEUING,
        STATE_COUNT,
    };
    enum FLAGS {
        DESTINATION_UPDATED = 1,
        HAS_CHILD_PATH,
        CONTINUOUS = 8,
        QUERY = 16,
        STARTED = 32,
        SPEED_OFFSET = 0,
        SPEED_MASK = 7,
        PARAM_MASK = 0xFFF8,
        FLAG_END = 512,
    };
    typedef CombatFlagsT<__int64> Parameters;
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation &arDestination) const;
protected:
    virtual void *GetPathDestination(unsigned int arDestination) = 0;
public:
    virtual bool GetPathDistance(float &arfPathDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3 &arPathLocation) const;
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &arDebugText) const;
#endif
    virtual void SetSpeed(CombatPath::SPEED aeSpeed);
    virtual void SetSpeed(float aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);
protected:
    virtual void *GetPathRequest(unsigned int) = 0;
public:
    virtual CombatPathingRequest *GetRequest() const = 0;
    virtual BSPathingRequest *GetPathingRequest() const = 0;
    virtual unsigned int GetPathType() const = 0;
    virtual unsigned int GetRequestType() const = 0;
protected:
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;
    virtual bool BuildPath() = 0;
    virtual CombatPathingRequest *CreateRequest() = 0;
    virtual CombatPathingRequest *CloneRequest() = 0;
#ifdef BETAVERSION
    virtual void DisplayRequestDebugText(const CombatDebugText &) const = 0;
    virtual void DisplayDestinationDebugText(const CombatDebugText &) const = 0;
#endif
public:
    CombatPath(Actor *apActor, CombatFlagsT<__int64> aParameters);
    CombatPath() : Flags(0) {}
    virtual ~CombatPath();
    BSPointerHandle<Actor> QActor() const { return hActor; }
    bool QFollowing() const { return eState == FOLLOWING; }
    bool QStarted() const { return eState != NONE; }
    bool QFailed() const { return eState == FAILED; }
    bool QComplete() const { return eState == COMPLETED; }
    bool QBuilding() const { return eState == BUILDING; }
    bool QWaiting() const { return eState == RETRYING || eState == REQUEUING; }
    bool QQueued() const { return eState == QUEUED; }
    bool QRetrying() const { return eState == RETRYING; }
    bool QRequeuing() const { return eState == REQUEUING; }
    bool QBuilt() const { return eState == BUILT; }
    bool QPaused() const { return eState == PAUSED; }
    bool QFinished() const { return eState == COMPLETED || eState == FAILED; }
    bool QFinishedBuilding() const {
        return (eLastState == BUILDING || eLastState == QUEUED) && eState != BUILDING && eState != RETRYING
               && eState != QUEUED && eState != REQUEUING;
    }
    bool QFinishedQueuing() const {
        return eLastState == QUEUED && eState != BUILDING && eState != RETRYING && eState != QUEUED && eState != REQUEUING;
    }
    bool QStartedFollowing() const { return eState == FOLLOWING && eLastState != FOLLOWING; }
    bool QBuildingFailed() const;
    bool QActive() const { return eState >= BUILDING && eState <= PAUSED; }
    void Build();
    void Stop();
    void StopImmediate();
    void Pause();
    void Suspend();
    void Resume();
    void Fail();
    void Restart();
    void Repath();
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    void SetPath(const BSTSmartPointer<BSPathingSolution> &arspPath);
    float GetPathDistance() const {
        float fPathDistance = 0.0f;
        return GetPathDistance(fPathDistance) ? fPathDistance : -1.0f;
    }
    CombatFlagsT<__int64> GetParameters() const { return eSpeed | Flags.GetMasked(PARAM_MASK); }
    void AddAvoidNode(const BSPathingAvoidNode &arAvoidNode);
    CombatPathController *GetPathController(unsigned int auiType) const;
    template <class T> T *GetPathController() const { return static_cast<T *>(GetPathController(T::GetClassType())); }
    void AddPathController(CombatPathController *apPathController);
    void RemovePathController(CombatPathController *apPathController);
    void StartPathControllers();
    void UpdatePathControllers();
    CombatPath::SPEED QSpeed() const { return eSpeed; }
    static float CalculateSpeed(Actor *apActor, CombatPath::SPEED aeSpeed, CombatPath::DIRECTION aeDirection);
    static float CalculateSpeed(Actor *apActor, CombatPath::SPEED aeSpeed);
    float CalculateSpeed(CombatPath::SPEED aeSpeed) const;
    void ResetSpeed();
    static float GetNormalizedSpeed(CombatPath::SPEED aeSpeed);
    void SetSearchRadius(float afRadius);
    void SetSearchDistance(float afDistance);
    void SetRetryTime(float afTime) { RetryTimer.Reset(afTime); }
    float QRetryTime() const;
    template <class T> T *GetPathRequest() { return static_cast<T *>(GetPathRequest(T::GetClassType())); }
    template <class T> T *GetPathDestination() { return static_cast<T *>(GetPathDestination(T::GetClassType())); }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPath");
        return uiclassType;
    }
protected:
    void SetNormalizedSpeed(float afSpeed);
    void GetSpeedName(char *apSpeedName, unsigned int auiLength) const;
    void UpdatePathState();
    void UpdateRequest();
    bool UpdateCurrentRequest();
    bool CanRetryPath() const;
    bool StartRetryWaitTimer();
    void RetryPath();
    void RestartPath();
    void RestartInterruptedPath();
    void StartPath();
    bool StartQueuedPath();
    void StopMoving(float afDecelerationMult);
    void SetState(CombatPath::STATE aeState);
    void SetLastState(CombatPath::STATE aeState);
    CombatPath::STATE QState() const { return eState; }
    CombatPath::STATE QInternalState() const { return eState; }
public:
    static const float DEFAULT_RADIUS;
    static const float SMALL_RADIUS;
protected:
    BSPointerHandle<Actor> hActor;
    CombatPath::STATE eState;
    CombatPath::STATE eLastState;
    CombatPath::SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// A path of class T, which a request of class U finds for a destination of class V.
template <class T, class U, class V>
class CombatPathT : public T, private U, private V {
public:
    CombatPathT() {}
    CombatPathT(Actor *apActor, CombatFlagsT<__int64> aParameters) : T(apActor, aParameters) {}
    CombatPathT(Actor *apActor, const U &arRequest, CombatFlagsT<__int64> aParameters) : T(apActor, aParameters), U(arRequest) {}
    CombatPathT(Actor *apActor, const V &arDestination, CombatFlagsT<__int64> aParameters) : T(apActor, aParameters), V(arDestination) {}
    CombatPathT(Actor *apActor, const U &arRequest, const V &arDestination, CombatFlagsT<__int64> aParameters)
        : T(apActor, aParameters), U(arRequest), V(arDestination) {}
    virtual ~CombatPathT() {
        if (QActive())
            Fail();
    }

    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = T::GetClassType() ^ U::GetClassType() ^ V::GetClassType();
        return uiclassType;
    }

    virtual unsigned int GetPathType() const { return T::GetClassType(); }
    virtual unsigned int GetRequestType() const { return U::GetClassType(); }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

protected:
    virtual void UpdateDestination();
    virtual void SetupDestination() { V::SetupRequest(this); }
    virtual void SetupRequest() { U::SetupRequest(this); }
    virtual bool StartRequest() { return U::Start(this); }
    virtual bool QueueRequest() { return U::Queue(this); }
    virtual bool BuildPath() { return U::Build(this); }
    virtual CombatPathingRequest *GetRequest() const { return U::GetRequest(); }
    virtual BSPathingRequest *GetPathingRequest() const { return U::GetPathingRequest(); }
    virtual CombatPathingRequest *CreateRequest() { return U::CreateRequest(); }
    virtual CombatPathingRequest *CloneRequest() { return U::CloneRequest(); }
    virtual void *GetPathRequest(unsigned int auiType);
    virtual void *GetPathDestination(unsigned int auiType);
#ifdef BETAVERSION
    virtual void DisplayRequestDebugText(const CombatDebugText &arDebugText) const { arDebugText.Print(U::GetRequestType()); }
    virtual void DisplayDestinationDebugText(const CombatDebugText &arDebugText) const { V::DisplayDebugText(arDebugText); }
#endif
};

// Keeps the request of a path. T is the class of the request.
template <class T>
class CombatPathRequest {
public:
    void SetRequest(CombatPathingRequest *apRequest) { spRequest = apRequest; }
    T *GetRequest() const { return static_cast<T *>(spRequest.GetPtr()); }
    T *CreateRequest() {
        SetRequest(new T);
        return GetRequest();
    }

    T *CloneRequest() {
        BSASSERT(295, spRequest, "CloneRequest was called when there is no request to clone");
        T *pNewRequest = new T;
        spRequest->CopyTo(pNewRequest);
        SetRequest(pNewRequest);
        return GetRequest();
    }

    BSPathingRequest *GetPathingRequest() const { return spRequest.GetPtr(); }
    bool Start(CombatPath *apPath);
    bool Queue(CombatPath *apPath);
    bool Build(CombatPath *apPath);
    void SetupRequest(CombatPath *) {}
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

protected:
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// For a request of class T that is not one of the combat AI's own.
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter> {
public:
    typedef BSTSmartPointer<T> TAdaptedRequestSmartPtr;

    CombatPathingRequestAdapter *CreateRequest() {
        SetRequest(new CombatPathingRequestAdapter(new T));
        return GetRequest();
    }

    T *GetAdaptedRequest() const { return static_cast<T *>(GetRequest()->GetAdaptedRequest()); }
    BSPathingRequest *GetPathingRequest() const { return GetAdaptedRequest(); }
    bool Start(CombatPath *apPath);
    bool Queue(CombatPath *apPath);
    bool Build(CombatPath *apPath);
};

class CombatPathRequestStandard : public CombatPathRequest<CombatPathingRequestStandard> {
public:
    static const char *GetRequestType() { return "Path"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestStandard");
        return uiclassType;
    }
};

class CombatPathRequestMultiGoal : public CombatPathRequest<CombatPathingRequestMultiGoal> {
public:
    static const char *GetRequestType() { return "MultiGoalPath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestMultiGoal");
        return uiclassType;
    }
};

class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
    CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &arCostArray);
    CombatPathRequestWeightedMultiGoal();
    void SetupRequest(CombatPath *);
    static const char *GetRequestType() { return "WeightedMultiGoalPath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestWeightedMultiGoal");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSTArray<float> CostArray;
};

class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard> {
public:
    bool Start(CombatPath *apPath);
    bool Queue(CombatPath *apPath) { return Build(apPath); }
    bool Build(CombatPath *apPath);
    static const char *GetRequestType() { return "StraightPath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestStraightPath");
        return uiclassType;
    }
};

class CombatPathRequestRotatePath : public CombatPathRequestStraightPath {
public:
    static const char *GetRequestType() { return "RotatePath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestRotatePath");
        return uiclassType;
    }
};

class CombatPathRequestFlight : public CombatPathRequestAdapter<PathingRequestFly> {
public:
    CombatPathRequestFlight();
    void SetupRequest(CombatPath *apPath);
    static const char *GetRequestType() { return "FlightPath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestFlight");
        return uiclassType;
    }
};

class CombatPathRequestOrbit : public CombatPathRequestAdapter<PathingRequestFlyOrbit> {
public:
    CombatPathRequestOrbit(float afOrbitRadius);
    CombatPathRequestOrbit();
    void SetupRequest(CombatPath *apPath);
    static const char *GetRequestType() { return "OrbitPath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestOrbit");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    float fOrbitRadius;
};

class CombatPathRequestLanding : public CombatPathRequestAdapter<PathingRequestFlyLand> {
public:
    CombatPathRequestLanding(TESObjectREFR *apLandingRef, float afHeading, LANDING_TYPE aeLandingType, float afSearchRadius);
    CombatPathRequestLanding();
    void SetupRequest(CombatPath *apPath);
    static const char *GetRequestType() { return "LandingPath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestLanding");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSPointerHandle<TESObjectREFR> hLandingRef;
    float fHeading;
    LANDING_TYPE eLandingType;
    float fSearchRadius;
};

class CombatPathRequestHover : public CombatPathRequestAdapter<PathingRequestFlyHover> {
public:
    CombatPathRequestHover(const BSScrapArray<BSPathingGoal> &arDestinationArray);
    CombatPathRequestHover();
    void SetupRequest(CombatPath *apPath);
    static const char *GetRequestType() { return "HoverPath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestHover");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSTArray<BSPathingGoal> DestinationArray;
};

class CombatPathRequestFlyingAttack : public CombatPathRequestAdapter<PathingRequestFlyAction> {
public:
    CombatPathRequestFlyingAttack(BSPointerHandle<TESObjectREFR> ahTarget);
    CombatPathRequestFlyingAttack();
    void SetupRequest(CombatPath *apPath);
    static const char *GetRequestType() { return "FlyingAttack"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestFlyingAttack");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSPointerHandle<TESObjectREFR> hTarget;
};

// A request with a policy T for what a goal is and a policy U for the search.
template <class T, class U>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<T, U> > {
public:
    typedef CombatPathRequest<CombatPathingRequestGeneric<T, U> > RequestBase;

    CombatPathRequestGeneric() {}
    CombatPathRequestGeneric(const T &arGoalPolicy, const U &arSearchPolicy) : GoalData(arGoalPolicy), SearchData(arSearchPolicy) {}

    CombatPathingRequest *CreateRequest() {
        this->SetRequest(new CombatPathingRequestGeneric<T, U>(GoalData, SearchData));
        return this->GetRequest();
    }

    CombatPathingRequestGeneric<T, U> *CloneRequest() {
        CombatPathingRequestGeneric<T, U> *prequest = RequestBase::CloneRequest();
        prequest->QGoalPolicy().Update(prequest);
        prequest->QSearchPolicy().Update(prequest);
        return prequest;
    }
    T &QGoalPolicy() { return GoalData; }
    U &QSearchPolicy() { return SearchData; }
    T &QRequestGoalPolicy() { return this->GetRequest()->QGoalPolicy(); }
    U &QRequestSearchPolicy() { return this->GetRequest()->QSearchPolicy(); }

    static const char *GetRequestType() { return "GenericPath"; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType =
            CombatObjectBase::GenerateClassType("CombatPathRequestGeneric") ^ T::GetClassType() ^ U::GetClassType();
        return uiclassType;
    }

    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

protected:
    T GoalData;
    U SearchData;
};

class CombatPathDestination {
public:
    enum UPDATE_RESULT {
        NONE,
        FAILED,
        UPDATED,
    };
    UPDATE_RESULT Update(CombatPath *apPath) {
        return apPath->QState() == CombatPath::FOLLOWING && apPath->QFlag(CombatPath::DESTINATION_UPDATED) ? UPDATED : NONE;
    }
#ifdef BETAVERSION
    void DisplayDebugText(const CombatDebugText &) const {}
#endif
    void SaveGame(BGSSaveGameBuffer *) const {}
    void LoadGame(BGSLoadGameBuffer *) {}
};

class CombatPathDestinationNone : public CombatPathDestination {
public:
    void SetupRequest(CombatPath *apPath) const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationNone");
        return uiclassType;
    }
};

class CombatPathDestinationLocation : public CombatPathDestination {
public:
    CombatPathDestinationLocation() : fRadius(CombatPath::DEFAULT_RADIUS) {}
    CombatPathDestinationLocation(const BGSWorldLocation &arWorldLoc, float afRadius) : Destination(arWorldLoc), fRadius(afRadius) {}
    void SetupRequest(CombatPath *apPath) const;
    void SetLocation(const BGSWorldLocation &arWorldLoc) { Destination = arWorldLoc; }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationLocation");
        return uiclassType;
    }
#ifdef BETAVERSION
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
#endif
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BGSWorldLocation Destination;
    float fRadius;
};

class CombatPathDestinationLocations : public CombatPathDestination {
public:
    CombatPathDestinationLocations(const BSScrapArray<BSTTuple<BGSWorldLocation,
                                   float> > &arDestinationArray) : DestinationArray(arDestinationArray) {}
    CombatPathDestinationLocations() {}
    void SetupRequest(CombatPath *apPath) const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationLocations");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSTArray<BSTTuple<BGSWorldLocation, float>> DestinationArray;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
protected:
    virtual void CalculateRefLocation(const Actor &, TESObjectREFR &, BGSWorldLocation &);
    virtual bool UpdateRef(CombatPath *apPath, TESObjectREFR &arRef);
public:
    CombatPathDestinationRef(TESObjectREFR *apRef, float afRadius);
    CombatPathDestinationRef() {}
    void SetupRequest(CombatPath *apPath);
    CombatPathDestination::UPDATE_RESULT Update(CombatPath *apPath);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationRef");
        return uiclassType;
    }
#ifdef BETAVERSION
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
#endif
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSPointerHandle<TESObjectREFR> hRef;
    AITimer UpdateRefTimer;
};

class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
    CombatPathDestinationRefs(const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR>,
                              float> > &arReferenceArray) : ReferenceArray(arReferenceArray) {}
    CombatPathDestinationRefs() {}
    void SetupRequest(CombatPath *apPath);
    CombatPathDestination::UPDATE_RESULT Update(CombatPath *apPath);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationRefs");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>> ReferenceArray;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor(Actor *apActor, float afRadius);
    CombatPathDestinationActor() : fHeight(0.0f) {}
    void SetupRequest(CombatPath *apPath);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationActor");
        return uiclassType;
    }
#ifdef BETAVERSION
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
#endif
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    virtual void CalculateRefLocation(const Actor &arActor, TESObjectREFR &arRef, BGSWorldLocation &arRefWorldLoc);
    void CalculateActorLocation(Actor &arActor, BGSWorldLocation &arActorWorldLoc);
    float fHeight;
};

class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor(Actor *apActor, float afRadius);
    CombatPathDestinationFollowActor() : fAimHeading(0.0f) {}
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationFollowActor");
        return uiclassType;
    }
#ifdef BETAVERSION
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
#endif
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    virtual void CalculateRefLocation(const Actor &, TESObjectREFR &, BGSWorldLocation &);
    virtual bool UpdateRef(CombatPath *apPath, TESObjectREFR &arRef);
    float fAimHeading;
};

class CombatPathController : public CombatObject {
public:
    virtual void Init(CombatPath *) {}
    virtual void Start(CombatPath *) {}
    virtual void Update(CombatPath *) = 0;
    virtual void Finish(CombatPath *) {}
    virtual void Fail(CombatPath *) {}
    virtual void Shutdown(CombatPath *) {}
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &) const {}
#endif
    CombatPathController *QNextController() const { return spNextController; }
    void SetNextController(CombatPathController *apPathController) { spNextController = apPathController; }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    NiPointer<CombatPathController> spNextController;
};

class CombatPathManager : public BSTSingletonSDM<CombatPathManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct QueuedPathData {
        BSTSmartPointer<BSActorPathingMessageQueue> spQueue;
        BSTSmartPointer<BSPathingRequest> spRequest;
        BSTSmartPointer<BSPathingSolution> spPath;
    };
    CombatPathManager();
    ~CombatPathManager();
    bool QueuePath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest);
    bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest);
    bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
                 const BSTSmartPointer<BSPathingSolution> &arspPath);
    bool GetPath(const CombatPath *apPath, BSTSmartPointer<BSPathingRequest> &arspRequest, BSTSmartPointer<BSPathingSolution> &arspPath);
    bool GetPath(const CombatPath *apPath, BSTSmartPointer<BSPathingSolution> &arspPath);
    CombatPath::STATE UpdatePath(const CombatPath *apPath);
    void RemovePath(const CombatPath *apPath);
protected:
    void SetPathData(const CombatPath *apPath, const CombatPathManager::QueuedPathData &arPathData);
    bool GetPathData(const CombatPath *apPath, CombatPathManager::QueuedPathData &arPathData);
    BSTHashMap<const CombatPath *, CombatPathManager::QueuedPathData> PathMap;
    BSReadWriteLock Lock;
};

class CombatAnimatedPath : public CombatPath {
public:
    CombatAnimatedPath(Actor *apActor, const NiPoint3 &arDestination, CombatFlagsT<__int64> aParameters);
    CombatAnimatedPath() {}
    virtual ~CombatAnimatedPath() {
        if (QActive())
            Fail();
    }
    virtual void Update();
protected:
    virtual void *GetPathDestination(unsigned int arDestination) { return 0; }
public:
    virtual bool GetPathDestination(BSPathingLocation &arDestination) const;
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const { return GetClassType(); }
    virtual unsigned int GetPathType() const { return GetClassType(); }
    virtual unsigned int GetRequestType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatAnimatedPath");
        return uiclassType;
    }
protected:
    virtual CombatPathingRequest *GetRequest() const { return 0; }
    virtual BSPathingRequest *GetPathingRequest() const { return 0; }
    virtual void UpdateDestination() {}
    virtual void SetupDestination() {}
    virtual void SetupRequest() {}
    virtual bool StartRequest() { return false; }
    virtual bool QueueRequest() { return false; }
    virtual bool BuildPath() { return false; }
    virtual CombatPathingRequest *CreateRequest() { return 0; }
    virtual CombatPathingRequest *CloneRequest() { return 0; }
    virtual void *GetPathRequest(unsigned int) { return 0; }
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &) const {}
    virtual void DisplayRequestDebugText(const CombatDebugText &) const {}
    virtual void DisplayDestinationDebugText(const CombatDebugText &) const {}
#endif
    NiPoint3 Destination;
};

#include "game/ai/combat/combatpath.inl"
#include "game/ai/combat/combattunnelpath.h"
