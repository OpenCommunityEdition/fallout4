#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/bgsprocedurecompanionutils.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/misc/handletypes.h"

class Actor;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureRangeExecState;
class BGSProcessContext;
class BGSRangeFormationsSingleton;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BSActorPathingMessageQueue;
class BSPathingRequest;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class CustomActorPackageData;
class IProcedureTreeExecState;
class MovementMessageUpdateRequestImmediate;
class MovementParameters;
class NiNode;
class RangeFollowerInfo;
class RangeLeaderInfo;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];

class BGSProcedureRange : public BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes> {
public:
    BGSProcedureRange();
    virtual ~BGSProcedureRange();
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const;
    virtual void Process(BGSProcessContext & arContext) const;
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext & arContext) const;
    void UpdateLeader(BGSProcessContext & arContext) const;
    void UpdateStartIdlingCooldown(BGSProcessContext & arContext) const;
    bool DoGuidedRanging(BGSProcessContext & arContext) const;
    void DoDynamicRanging(BGSProcessContext & arContext) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext & arContext) const;
    virtual bool GetAllowPreferredSpeed() const { return false; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DetectLeadingTarget(BGSProcessContext &) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
    void UpdateSpeed(BGSProcessContext & arContext, const Actor & arLeader, float afdistToIdealLocSqr, bool aActorWasVisible) const;
    static void InitSDM();
};

class BGSProcedureRangeExecState : public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>, public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
    enum RANGE_STATE {
        RANGE_STATE_RANGING,
        RANGE_STATE_WAITING_FOR_PATH,
        RANGE_STATE_CHECKING_PATH_FROM_LEADER,
        RANGE_STATE_FOLLOW,
        RANGE_STATE_WAYPOINT,
        RANGE_STATE_STAND,
    };
    enum DESTINATION_MODE {
        DESTINATION_MODE_OUT_AHEAD,
        DESTINATION_MODE_WANDER,
        DESTINATION_MODE_IDLE,
        DESTINATION_MODE_LEADER_STOPPED_TURN_TO_LEADER,
        DESTINATION_MODE_LEADER_STOPPED_GO_TO_LEADER,
        DESTINATION_MODE_LEADER_STOPPED_IDLE_AT_LEADER,
    };
    struct WaypointRecord {
        bool operator==(const BGSProcedureRangeExecState::WaypointRecord & arOther) const;
        float fHeuristicScore;  // 0x0
        float fTime;  // 0x4
        BSNavmeshWaypoint Waypoint;  // 0x8
    };
    BGSProcedureRangeExecState();
    virtual ~BGSProcedureRangeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    void AddInvalidWaypoint(const BSNavmeshWaypoint & arWaypoint, const float afCurrentTime);
    bool IsWaypointInvalid(const BSNavmeshWaypoint & arWaypoint) const;
    void UpdateInvalidWaypoints(const float afCurrentTime);
    bool ShouldIdle() const;
    void UpdateDebugRender();
    virtual BSEventNotifyControl ProcessEvent(const MovementMessageUpdateRequestImmediate &, BSTEventSource<MovementMessageUpdateRequestImmediate> *);
    bool SelectBestWaypointForActor(const Actor * const apActor, BSNavmeshWaypoint & arOutWaypoint);
    const BSNavmeshWaypoint &QCurrentWaypoint() const { return CurrentWaypoint; }
    void SetCurrentWaypoint(BSNavmeshWaypoint &arWaypoint) {
        CurrentWaypoint.Position.x = arWaypoint.Position.x;
        CurrentWaypoint.Position.y = arWaypoint.Position.y;
        CurrentWaypoint.Position.z = arWaypoint.Position.z;
        CurrentWaypoint.usTriangleIndex = arWaypoint.usTriangleIndex;
        CurrentWaypoint.uiFlags = arWaypoint.uiFlags;
    }
    bool IsCurrentWaypointValid() const { return CurrentWaypoint.usTriangleIndex != 0xFFFF; }
    void ClearCurrentWaypoint() { CurrentWaypoint.usTriangleIndex = 0xFFFF; }
protected:
    void EnumerateWaypointsWithinCylinderForActor(const Actor * const apActor, const NiPoint3 & arCylinderCenter, const float afCylinderRadius, const float afCylinderHeight);
    float EvalWaypointForActor(const Actor * const apActor, const BSNavmeshWaypoint & arWaypoint) const;
    NiPointer<NiNode> spWaypointGeometry;  // 0x10
    BSPathingLocation CurrentTargetLocation;  // 0x18
    BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints;  // 0x48
    BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator> InvalidWaypoints;  // 0x60
    BSNavmeshWaypoint CurrentWaypoint;  // 0x78
    CompanionWarpUtil WarpUtil;  // 0x8c
    float fLastWaypointEvalTime;  // 0x98
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x9c
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0xa0
    BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> spParameters;  // 0xa8
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;  // 0xb0
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequestFromLeaderToLocation;  // 0xb8
    BGSProcedureRangeExecState::RANGE_STATE eState;  // 0xc0
    BGSProcedureRangeExecState::DESTINATION_MODE eDestination;  // 0xc4
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;  // 0xc8
    int iSpliceStartIndex;  // 0xd0
    int iSpliceEndIndex;  // 0xd4
    AITimeStamp MovementTimer;  // 0xd8
    AITimeStamp GoToLeaderCooldown;  // 0xdc
    AITimeStamp SideSwitchCooldown;  // 0xe0
    NiPoint3 IdleWanderPoint;  // 0xe4
    bool bDoSplice;  // 0xf0
    bool bPreferRightSide;  // 0xf1
    bool RequiresDirectPathFromLeader;  // 0xf2
    bool IsVisible;  // 0xf3
    NiPointer<TESObjectREFR> spLeaderRef;  // 0xf8
};

class RangeFollowerInfo {
public:
    RangeFollowerInfo()
        : iGroup(0),
#ifdef BETAVERSION
          iFollowerArrayIndex(0),
#endif
          fRelativeRowSpacing(0.0f), fAbsoluteRowSpacing(0.0f), fNormalizedSideOffset(1.0f) {}
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    bool QIsSet() const { return fAbsoluteRowSpacing != 0.0f || fNormalizedSideOffset != 1.0f; }
    void Clear() {
        fAbsoluteRowSpacing = 0.0f;
        fNormalizedSideOffset = 1.0f;
    }
    AITimeStamp fExpiration;  // 0x0
    int iGroup;  // 0x4
#ifdef BETAVERSION
    int iFollowerArrayIndex;  // 0x8
#endif
    float fRelativeRowSpacing;  // 0x8
    float fAbsoluteRowSpacing;  // 0xc
    float fNormalizedSideOffset;  // 0x10
};

class RangeLeaderInfo {
public:
    void AddFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahLeader, int aiGroup, float afRowSpacing);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
private:
    void Regroup(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahLeader);
    AITimeStamp fExpiration;  // 0x0
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> FollowersA;  // 0x8
};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    void Update();
    RangeFollowerInfo * QFollowerInfo(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower);
    void AddFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahLeader, int aiGroup, float afRowSpacing);
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
private:
    RangeFollowerInfo & GetOrCreateFollowerInfo(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower);
    BSReadWriteLock MapsLock;  // 0x4
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo *, BSTDefaultScatterTable> FollowerInfoMap;  // 0x10
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeLeaderInfo *, BSTDefaultScatterTable> LeaderInfoMap;  // 0x40
};
