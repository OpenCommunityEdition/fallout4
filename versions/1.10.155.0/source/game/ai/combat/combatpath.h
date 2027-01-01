#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/bgsworldlocation.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class BSActorPathingMessageQueue;
class BSPathingAvoidNode;
class BSPathingGoal;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class CombatPath;
class CombatPathController;
class CombatPathManager;
class CombatPathingRequest;
class CombatPathingRequestAdapter;
class CombatPathingRequestMultiGoal;
class CombatPathingRequestStandard;
class NiPoint3;
class PathingRequestFly;
class PathingRequestFlyAction;
class PathingRequestFlyHover;
class PathingRequestFlyLand;
class PathingRequestFlyOrbit;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class CombatPathingRequestGeneric;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class CombatFlagsT;
template <class T> class CombatPathRequest;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class CombatPath : public CombatObject {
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
        PARAM_MASK = 0xfff8,
        FLAG_END = 512,
    };
    typedef CombatFlagsT<__int64> Parameters;
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation & arDestination) const;
protected:
    virtual void * GetPathDestination(unsigned int arDestination) = 0;
public:
    virtual bool GetPathDistance(float & arfPathDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3 & arPathLocation) const;
    virtual void SetSpeed(CombatPath::SPEED aeSpeed);
    virtual void SetSpeed(float aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);
protected:
    virtual void * GetPathRequest(unsigned int) = 0;
public:
    virtual CombatPathingRequest * GetRequest() const = 0;
    virtual BSPathingRequest * GetPathingRequest() const = 0;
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
    virtual CombatPathingRequest * CreateRequest() = 0;
    virtual CombatPathingRequest * CloneRequest() = 0;
public:
    CombatPath(Actor * apActor, CombatFlagsT<__int64> aParameters);
    CombatPath();
    virtual ~CombatPath();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const;
    bool QFollowing() const { return eState == FOLLOWING; }
    bool QStarted() const { return eState != NONE; }
    bool QFailed() const { return eState == FAILED; }
    bool QComplete() const { return eState == COMPLETED; }
    bool QBuilding() const { return eState == BUILDING; }
    bool QWaiting() const;
    bool QQueued() const { return eState == QUEUED; }
    bool QRetrying() const { return eState == RETRYING; }
    bool QRequeuing() const { return eState == REQUEUING; }
    bool QBuilt() const { return eState == BUILT; }
    bool QPaused() const { return eState == PAUSED; }
    bool QFinished() const { return eState - 5 <= 1; }
    bool QFinishedBuilding() const;
    bool QFinishedQueuing() const;
    bool QStartedFollowing() const;
    bool QBuildingFailed() const;
    bool QActive() const;
    void Build();
    void Stop();
    void StopImmediate();
    void Pause();
    void Suspend();
    void Resume();
    void Fail();
    void Restart();
    void Repath();
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
    void SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    float GetPathDistance() const;
    CombatFlagsT<__int64> GetParameters() const;
    void AddAvoidNode(const BSPathingAvoidNode & arAvoidNode);
    CombatPathController * GetPathController(unsigned int auiType) const;
    void AddPathController(CombatPathController * apPathController);
    void RemovePathController(CombatPathController * apPathController);
    void StartPathControllers();
    void UpdatePathControllers();
    CombatPath::SPEED QSpeed() const { return eSpeed; }
    static float CalculateSpeed(Actor * apActor, CombatPath::SPEED aeSpeed, CombatPath::DIRECTION aeDirection);
    static float CalculateSpeed(Actor * apActor, CombatPath::SPEED aeSpeed);
    float CalculateSpeed(CombatPath::SPEED aeSpeed) const;
    void ResetSpeed();
    static float GetNormalizedSpeed(CombatPath::SPEED aeSpeed);
    void SetSearchRadius(float afRadius);
    void SetSearchDistance(float afDistance);
    void SetRetryTime(float afTime);
    float QRetryTime() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType();
protected:
    void SetNormalizedSpeed(float afSpeed);
    void GetSpeedName(char * apSpeedName, unsigned int auiLength) const;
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
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x10
    CombatPath::STATE eState;  // 0x14
    CombatPath::STATE eLastState;  // 0x18
    CombatPath::SPEED eSpeed;  // 0x1c
    AITimer RetryTimer;  // 0x20
    AITimer WaitTimer;  // 0x28
    NiPointer<CombatPathController> spPathController;  // 0x30
    CombatFlagsT<int> Flags;  // 0x38
};

template <class T, class U, class V>
class CombatPathT : public T, private U, private V {
public:
    CombatPathT(Actor * apActor, const U & arRequest, const V & arDestination, CombatFlagsT<__int64> aParameters);
    CombatPathT(Actor * apActor, const V & arDestination, CombatFlagsT<__int64> aParameters);
    CombatPathT(Actor * apActor, const U & arDestination, CombatFlagsT<__int64> aParameters);
    CombatPathT(Actor *, CombatFlagsT<__int64>);
    CombatPathT();
    virtual ~CombatPathT();
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
    virtual unsigned int GetPathType() const;
    virtual unsigned int GetRequestType() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    virtual void UpdateDestination();
    virtual void SetupDestination();
    virtual void SetupRequest();
    virtual bool StartRequest();
    virtual bool QueueRequest();
    virtual bool BuildPath();
    virtual CombatPathingRequest * GetRequest() const;
    virtual BSPathingRequest * GetPathingRequest() const;
    virtual CombatPathingRequest * CreateRequest();
    virtual CombatPathingRequest * CloneRequest();
    virtual void * GetPathRequest(unsigned int auiType);
    virtual void * GetPathDestination(unsigned int auiType);
};

template <class T>
class CombatPathRequest {
public:
    void SetRequest(CombatPathingRequest * apRequest);
    T * GetRequest() const;
    T * CreateRequest();
    T * CloneRequest();
    BSPathingRequest * GetPathingRequest() const;
    bool Start(CombatPath * apPath);
    bool Queue(CombatPath * apPath);
    bool Build(CombatPath * apPath);
    void SetupRequest(CombatPath *);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter> {
public:
    typedef BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> TAdaptedRequestSmartPtr;
    CombatPathingRequestAdapter * CreateRequest();
    T * GetAdaptedRequest() const;
    BSPathingRequest * GetPathingRequest() const;
    bool Start(CombatPath * apPath);
    bool Queue(CombatPath * apPath);
    bool Build(CombatPath * apPath);
};

class CombatPathRequestStandard : public CombatPathRequest<CombatPathingRequestStandard> {
public:
    static const char * GetRequestType();
    static unsigned int GetClassType();
};

class CombatPathRequestMultiGoal : public CombatPathRequest<CombatPathingRequestMultiGoal> {
public:
    static const char * GetRequestType();
    static unsigned int GetClassType();
};

class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
    CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> & arCostArray);
    CombatPathRequestWeightedMultiGoal();
    void SetupRequest(CombatPath *);
    static const char * GetRequestType();
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSTArray<float, BSTArrayHeapAllocator> CostArray;  // 0x8
};

class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard> {
public:
    bool Start(CombatPath * apPath);
    bool Queue(CombatPath * apPath) { return Build(apPath); }
    bool Build(CombatPath * apPath);
    static const char * GetRequestType();
    static unsigned int GetClassType();
};

class CombatPathRequestRotatePath : public CombatPathRequestStraightPath {
public:
    static const char * GetRequestType();
    static unsigned int GetClassType();
};

class CombatPathRequestFlight : public CombatPathRequestAdapter<PathingRequestFly> {
public:
    CombatPathRequestFlight();
    void SetupRequest(CombatPath * apPath);
    static const char * GetRequestType();
    static unsigned int GetClassType();
};

class CombatPathRequestOrbit : public CombatPathRequestAdapter<PathingRequestFlyOrbit> {
public:
    CombatPathRequestOrbit(float afOrbitRadius);
    CombatPathRequestOrbit();
    void SetupRequest(CombatPath * apPath);
    static const char * GetRequestType();
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    float fOrbitRadius;  // 0x8
};

class CombatPathRequestLanding : public CombatPathRequestAdapter<PathingRequestFlyLand> {
public:
    CombatPathRequestLanding(TESObjectREFR * apLandingRef, float afHeading, LANDING_TYPE aeLandingType, float afSearchRadius);
    CombatPathRequestLanding();
    void SetupRequest(CombatPath * apPath);
    static const char * GetRequestType();
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;  // 0x8
    float fHeading;  // 0xc
    LANDING_TYPE eLandingType;  // 0x10
    float fSearchRadius;  // 0x14
};

class CombatPathRequestHover : public CombatPathRequestAdapter<PathingRequestFlyHover> {
public:
    CombatPathRequestHover(const BSScrapArray<BSPathingGoal> & arDestinationArray);
    CombatPathRequestHover();
    void SetupRequest(CombatPath * apPath);
    static const char * GetRequestType();
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator> DestinationArray;  // 0x8
};

class CombatPathRequestFlyingAttack : public CombatPathRequestAdapter<PathingRequestFlyAction> {
public:
    CombatPathRequestFlyingAttack(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    CombatPathRequestFlyingAttack();
    void SetupRequest(CombatPath * apPath);
    static const char * GetRequestType();
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x8
};

template <class T, class U>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<T, U> > {
public:
    typedef CombatPathRequest<CombatPathingRequestGeneric<T, U> > RequestBase;
    CombatPathRequestGeneric(const T & arGoalPolicy, const U & arSearchPolicy);
    CombatPathRequestGeneric();
    CombatPathingRequest * CreateRequest();
    CombatPathingRequestGeneric<T, U> * CloneRequest();
    T & QGoalPolicy();
    U & QSearchPolicy();
    T & QRequestGoalPolicy();
    U & QRequestSearchPolicy();
    static const char * GetRequestType();
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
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
    CombatPathDestination::UPDATE_RESULT Update(CombatPath * apPath);
    void SaveGame(BGSSaveGameBuffer *) const {}
    void LoadGame(BGSLoadGameBuffer *) {}
};

class CombatPathDestinationNone : public CombatPathDestination {
public:
    void SetupRequest(CombatPath * apPath) const;
    static unsigned int GetClassType();
};

class CombatPathDestinationLocation : public CombatPathDestination {
public:
    CombatPathDestinationLocation(const BGSWorldLocation & arWorldLoc, float afRadius);
    CombatPathDestinationLocation();
    void SetupRequest(CombatPath * apPath) const;
    void SetLocation(const BGSWorldLocation & arWorldLoc);
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BGSWorldLocation Destination;  // 0x0
    float fRadius;  // 0x18
};

class CombatPathDestinationLocations : public CombatPathDestination {
public:
    CombatPathDestinationLocations(const BSScrapArray<BSTTuple<BGSWorldLocation, float> > & arDestinationArray);
    CombatPathDestinationLocations();
    void SetupRequest(CombatPath * apPath) const;
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator> DestinationArray;  // 0x0
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
protected:
    virtual void CalculateRefLocation(const Actor &, TESObjectREFR &, BGSWorldLocation &);
    virtual bool UpdateRef(CombatPath * apPath, TESObjectREFR & arRef);
public:
    CombatPathDestinationRef(TESObjectREFR * apRef, float afRadius);
    CombatPathDestinationRef();
    void SetupRequest(CombatPath * apPath);
    CombatPathDestination::UPDATE_RESULT Update(CombatPath * apPath);
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x28
    AITimer UpdateRefTimer;  // 0x2c
};

class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
    CombatPathDestinationRefs(const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> > & arReferenceArray);
    CombatPathDestinationRefs();
    void SetupRequest(CombatPath * apPath);
    CombatPathDestination::UPDATE_RESULT Update(CombatPath * apPath);
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float>, BSTArrayHeapAllocator> ReferenceArray;  // 0x38
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor(Actor * apActor, float afRadius);
    CombatPathDestinationActor();
    void SetupRequest(CombatPath * apPath);
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    virtual void CalculateRefLocation(const Actor & arActor, TESObjectREFR & arRef, BGSWorldLocation & arRefWorldLoc);
    void CalculateActorLocation(Actor & arActor, BGSWorldLocation & arActorWorldLoc);
    float fHeight;  // 0x38
};

class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor(Actor * apActor, float afRadius);
    CombatPathDestinationFollowActor();
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    virtual void CalculateRefLocation(const Actor &, TESObjectREFR &, BGSWorldLocation &);
    virtual bool UpdateRef(CombatPath * apPath, TESObjectREFR & arRef);
    float fAimHeading;  // 0x40
};

class CombatPathController : public CombatObject {
public:
    virtual void Init(CombatPath *) {}
    virtual void Start(CombatPath *) {}
    virtual void Update(CombatPath *) = 0;
    virtual void Finish(CombatPath *) {}
    virtual void Fail(CombatPath *) {}
    virtual void Shutdown(CombatPath *) {}
    CombatPathController * QNextController() const;
    void SetNextController(CombatPathController * apPathController);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatPathController> spNextController;  // 0x10
};

class CombatPathManager : public BSTSingletonSDM<CombatPathManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct QueuedPathData {
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spQueue;  // 0x0
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x8
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x10
    };
    CombatPathManager();
    ~CombatPathManager();
    bool QueuePath(const CombatPath * apPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
    bool QueueRequest(const CombatPath * apPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
    bool SetPath(const CombatPath * apPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    bool GetPath(const CombatPath * apPath, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    bool GetPath(const CombatPath * apPath, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    CombatPath::STATE UpdatePath(const CombatPath * apPath);
    void RemovePath(const CombatPath * apPath);
protected:
    void SetPathData(const CombatPath * apPath, const CombatPathManager::QueuedPathData & arPathData);
    bool GetPathData(const CombatPath * apPath, CombatPathManager::QueuedPathData & arPathData);
    BSTHashMap<const CombatPath *, CombatPathManager::QueuedPathData, BSTDefaultScatterTable> PathMap;  // 0x8
    BSReadWriteLock Lock;  // 0x38
};

class CombatAnimatedPath : public CombatPath {
public:
    CombatAnimatedPath(Actor * apActor, const NiPoint3 & arDestination, CombatFlagsT<__int64> aParameters);
    CombatAnimatedPath();
    virtual ~CombatAnimatedPath();
    virtual void Update();
protected:
    virtual void * GetPathDestination(unsigned int arDestination) { return 0; }
public:
    virtual bool GetPathDestination(BSPathingLocation & arDestination) const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    virtual unsigned int GetPathType() const;
    virtual unsigned int GetRequestType() const;
    static unsigned int GetClassType();
protected:
    virtual CombatPathingRequest * GetRequest() const { return 0; }
    virtual BSPathingRequest * GetPathingRequest() const { return 0; }
    virtual void UpdateDestination() {}
    virtual void SetupDestination() {}
    virtual void SetupRequest() {}
    virtual bool StartRequest() { return false; }
    virtual bool QueueRequest() { return false; }
    virtual bool BuildPath() { return false; }
    virtual CombatPathingRequest * CreateRequest() { return 0; }
    virtual CombatPathingRequest * CloneRequest() { return 0; }
    virtual void * GetPathRequest(unsigned int) { return 0; }
    NiPoint3 Destination;  // 0x40
};
