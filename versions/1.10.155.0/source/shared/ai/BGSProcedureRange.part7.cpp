#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140015280
// BGSProcedureRange::DoGuidedRanging   bgsprocedurerange.cpp:566
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140015280 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSPathingRequest;
class BSPathingAvoidNodeArray;

// The shared interfaces omit GetLinearVelocity and leave pathing slot 2 unnamed.
struct ReferenceMethods {
  void *beforeVelocity[172];
  void (*GetLinearVelocity)(const TESObjectREFR *, NiPoint3 &);
};
struct MovementMethods {
  void *beforePathingLocation[2];
  void (*GetPathingLocation)(const IMovementState *, BSPathingLocation &);
};

// The actor is the implicit first argument of these calls.
// The returned pointer is compared to the active request and released with it.
extern bool Actor_GetCurrentPathingRequest(const Actor *, void *);
extern bool Actor_DidPathingFail(const Actor *);
extern float Actor_GetNormalizedAcceleration(const Actor *);
extern float Actor_GetNormalizedDeceleration(const Actor *);
extern float Actor_GetNormalizedAngleAcceleration(const Actor *);
extern void Actor_BuildRequest(Actor *, void *, BSPathingLocation &, float,
                          BSPathingAvoidNodeArray *, bool);
extern bool Actor_SetPathfindingGoal(Actor *, void *);

struct BSNavmeshWaypoint {
  NiPoint3 Position;
  unsigned short usTriangleIndex;
  unsigned int uiFlags;
};

// Both locations are constructed in place and destroyed in reverse order.
extern void BSPathingLocation_ctor(BSPathingLocation *);
extern void BSPathingLocation_ctor_2(BSPathingLocation *, const NiPoint3 &, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct PathLocation : BSPathingLocation {
  PathLocation() { BSPathingLocation_ctor(this); }
  PathLocation(const NiPoint3 &position, const BSPathingLocation &origin) {
    BSPathingLocation_ctor_2(this, position, origin);
  }
  ~PathLocation() { BSPathingLocation_dtor(this); }
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (_InterlockedExchangeAdd(reinterpret_cast<long *>(&uiRefCount), -1) - 1 == 0)
      delete this;
  }
};
class MovementParameters : public IMovementParameters {
public:
  NiPoint3 MaxRotationSpeedMult;
  float fMaxSpeed, fAcceleration, fDeceleration, fAngleAcceleration;
};
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  BSTSmartPointer(T *p) : pObject(p) {
    if (p)
      p->IncRef();
  }
  ~BSTSmartPointer() {
    T *obj = pObject;
    if (obj)
      obj->DecRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    T *old = pObject;
    if (p.pObject != old) {
      if (p.pObject)
        p.pObject->IncRef();
      pObject = p.pObject;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  T *operator->() const { return pObject; }
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char pathingData[0x100 - 0xc];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char searchData[0x38];
  void DecRef() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) == 0)
      delete this;
  }
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  static void *operator new(size_t);
};
extern void *op_new(size_t);
inline void *PathingRequest::operator new(size_t size) {
  return op_new(size);
}

class BSPathingSolution;
class IProcedureTreeExecState {};
class BGSProcedureRangeExecState : public IProcedureTreeExecState {
public:
  char execState[0x18];
  BSPathingLocation CurrentTargetLocation;
  char ValidWaypoints[0x18];
  char InvalidWaypoints[0x18];
  BSNavmeshWaypoint CurrentWaypoint;
  char WarpUtil[0xc];
  float fLastWaypointEvalTime;
  unsigned hActor;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<MovementParameters> spParameters;
  void *spMessageQueue;
  BSPathingRequest *spRequestFromLeaderToLocation;
  enum RANGE_STATE { Unset, Guided = 4 } eState;
  unsigned eDestination;
  BSPathingSolution *spSolution;
  int iSpliceStartIndex, iSpliceEndIndex;
  float MovementTimer, GoToLeaderCooldown, SideSwitchCooldown;
  NiPoint3 IdleWanderPoint;
  bool bDoSplice, bPreferRightSide, RequiresDirectPathFromLeader, IsVisible;
  TESObjectREFR *spLeaderRef;
};

class BGSProcessParams {
public:
  Actor &rProcessingActor;
};
class BGSProcessContext {
public:
  BGSProcessParams &rParams;
  IProcedureTreeExecState &rExecState;
};
class BGSProcedureRange {
public:
  bool DoGuidedRanging(BGSProcessContext &arContext) const;
};

extern Actor *pPlayer;
extern float DAT_14371c608, DAT_145b5b6d0, DAT_1436cc300, DAT_1436cc450,
    DAT_1436cc330;
extern float DAT_142c4b198;
extern uint64_t DAT_145b5b6d8;
extern NiPoint3 DefaultRotationSpeedMultS;

// Member calls pass the state or location first.
extern bool BGSProcedureRangeExecState_ShouldIdle(BGSProcedureRangeExecState const *);
extern bool IsPlayerInDialogue();
extern void BGSProcedureRangeExecState_UpdateInvalidWaypoints(BGSProcedureRangeExecState *, float);
extern void BGSProcedureRangeExecState_AddInvalidWaypoint(BGSProcedureRangeExecState *,
                          BSNavmeshWaypoint const &, float);
extern bool BGSProcedureRangeExecState_SelectBestWaypointForActor(BGSProcedureRangeExecState *, Actor const *,
                          BSNavmeshWaypoint &);
extern bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation *);
extern BSPathingLocation &BSPathingLocation_op_assign(BSPathingLocation *,
                                        BSPathingLocation const &);
// These assignments receive the smart pointer by address and discard its returned reference.
extern void *BSTSmartPointer_op_assign(void *, BSPathingRequest *);
extern void *BSTSmartPointer_op_assign_2(void *, BSPathingSolution *);

static inline float LengthSquared(const NiPoint3 &p) {
  return p.Dot(p);
}

// src: PC_PDB_2019 0x140015280
bool BGSProcedureRange::DoGuidedRanging(BGSProcessContext &arContext) const
    {
  BGSProcedureRangeExecState &state =
      static_cast<BGSProcedureRangeExecState &>(arContext.rExecState);
  bool guided = false;
  TESObjectREFR *ref = state.spLeaderRef;
  Actor *leader =
      ref ? (ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0) : 0;
  if (leader) {
    Actor *actor = &arContext.rParams.rProcessingActor;
    if (BGSProcedureRangeExecState_ShouldIdle(&state) &&
        (leader != pPlayer || !IsPlayerInDialogue())) {
      guided = false;
    } else {
      NiPoint3 actorPos = actor->data.Location;
      NiPoint3 leaderPos = leader->data.Location;
      NiPoint3 leaderVel;
      const ReferenceMethods *methods = *reinterpret_cast<const ReferenceMethods *const *>(leader);
      methods->GetLinearVelocity(leader, leaderVel);
      float speedSquared = LengthSquared(leaderVel);

      leaderPos += leaderVel * (DAT_145b5b6d0 * DAT_14371c608);
      leaderPos -= actorPos;
      if (LengthSquared(leaderPos) <
          4.f * DAT_1436cc300 * DAT_1436cc300) {
        float currentTime = static_cast<float>(DAT_145b5b6d8) * 0.001f;
        BGSProcedureRangeExecState_UpdateInvalidWaypoints(&state, currentTime);
        BSTSmartPointer<BSPathingRequest> spcurrentRequest;
        Actor_GetCurrentPathingRequest(actor, &spcurrentRequest);
        if (spcurrentRequest.pObject &&
            state.spRequest.pObject == spcurrentRequest.pObject &&
            Actor_DidPathingFail(actor) &&
            state.CurrentWaypoint.usTriangleIndex != 0xffff)
          BGSProcedureRangeExecState_AddInvalidWaypoint(&state, state.CurrentWaypoint, currentTime);
        if (state.CurrentWaypoint.usTriangleIndex != 0xffff &&
            state.spRequest.pObject &&
            !(speedSquared > DAT_142c4b198 &&
              currentTime - state.fLastWaypointEvalTime > DAT_1436cc450) &&
            currentTime - state.fLastWaypointEvalTime < 3.f) {
          guided = true;
        } else {
          BSNavmeshWaypoint targetWaypoint;
          if (BGSProcedureRangeExecState_SelectBestWaypointForActor(&state, actor, targetWaypoint)) {
            if (!state.spRequest.pObject ||
                targetWaypoint.usTriangleIndex !=
                    state.CurrentWaypoint.usTriangleIndex ||
                !(LengthSquared(targetWaypoint.Position -
                                state.CurrentWaypoint.Position) <
                  DAT_142c4b198) ||
                state.eState != state.Guided) {
              state.CurrentWaypoint = targetWaypoint;
              NiPoint3 newTargetPos(targetWaypoint.Position);
              PathLocation currentLoc;
              const IMovementState *movement = actor;
              const MovementMethods *movementMethods =
                  *reinterpret_cast<const MovementMethods *const *>(movement);
              movementMethods->GetPathingLocation(movement, currentLoc);
              PathLocation targetLocation(newTargetPos, currentLoc);
              BSPathingLocation_ResolveNavMeshInfo(&targetLocation);
              BSPathingLocation_op_assign(&state.CurrentTargetLocation, targetLocation);
              BSTSmartPointer_op_assign(&state.spRequest, new PathingRequest);
              state.spParameters->fMaxSpeed = 2.5f;
              state.spParameters->MaxRotationSpeedMult = DefaultRotationSpeedMultS;
              state.spParameters->fAcceleration = Actor_GetNormalizedAcceleration(actor);
              state.spParameters->fDeceleration = Actor_GetNormalizedDeceleration(actor);
              state.spParameters->fAngleAcceleration = Actor_GetNormalizedAngleAcceleration(actor);
              state.bDoSplice = false;
              BSTSmartPointer_op_assign_2(&state.spSolution, 0);
              Actor_BuildRequest(actor, &state.spRequest, state.CurrentTargetLocation,
                            DAT_1436cc330, 0, false);
              state.spRequest->spDefaultParameters = state.spParameters.pObject;
              Actor_SetPathfindingGoal(actor, &state.spRequest);
              state.eState = state.Guided;
            }
            guided = true;
          } else {
            state.CurrentWaypoint.usTriangleIndex = 0xffff;
          }
        }
      }
    }
  }
  if (!guided && state.eState == state.Guided) {
    state.eState = state.Unset;
    state.eDestination = 0;
    state.RequiresDirectPathFromLeader = false;
    state.IsVisible = (arContext.rParams.rProcessingActor.nVisFlags & 1) != 0;
    state.fLastWaypointEvalTime = -FLT_MAX;
  }
  return guided;
}
}   // namespace f4m_140015280
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
