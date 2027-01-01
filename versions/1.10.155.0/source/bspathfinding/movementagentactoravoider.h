#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bstarray.h"
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementavoidancepriority.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IMovementControllerRegisterInterface;
class MovementPlannerAgentReturnDataSmallDelta;
struct AvoidActorInfo;
struct BSTObjectArenaScrapAlloc;
struct IPipelineStageInterface;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
template <class T, class U, int V> class BSTObjectArena;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace VelocityObstacle { class ObstacleMovingSphere; }

class IMovementQueryActorAvoidance : public IMovementInterface {
public:
    virtual bool AreActorsToAvoidCloseBy(float) const = 0;
    virtual bool GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> &) const = 0;
    IMovementQueryActorAvoidance() {}
    virtual ~IMovementQueryActorAvoidance();
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};

class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryActorAvoidance
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
{
public:
    enum STATE {
        FULL_AVOIDANCE,
        ADD_AVOID_NODES_ONLY,
    };
    MovementAgentActorAvoider();
    virtual ~MovementAgentActorAvoider();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead & arInitStream);
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual const BSFixedString & GetPlannerAgentType() const;
    virtual const BSFixedString & GetPathManagerAgentType() const;
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &);
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData & arUpdateData, MovementPathManagerAgentReturnData & arReturnData);
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual void OnPathComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual void ClearPath();
    virtual bool AreActorsToAvoidCloseBy(float afDistance) const;
    virtual bool GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> & arMovingSphereObstacles) const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
private:
    void UpdateAvoidActors(float afTimeDelta);
    bool IsActorOverlappingPath(const AvoidActorInfo & arInfo) const;
    unsigned int MyID;  // 0x30
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x38
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x40
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;  // 0x48
    MovementAvoidancePriority Priority;  // 0x60
    MovementAgentActorAvoider::STATE eState;  // 0x68
#ifdef BETAVERSION
    NiPointer<NiNode> spDebugGeometry;
#endif
#ifdef BETAVERSION
private:
    void ClearDebugGeometry();
    void CreateDebugGeometry();
#endif
};
