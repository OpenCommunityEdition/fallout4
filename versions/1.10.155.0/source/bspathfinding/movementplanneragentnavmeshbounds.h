#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class MovementPlannerAgentReturnDataSmallDelta;
class NavmeshBoundsBuildObstacleOperation;
class NiPoint3;
struct IPipelineStageInterface;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementPlannerAgentNavmeshBounds : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
{
public:
    enum OBSTACLE_STATE {
        OS_INVALID = -1,
        OS_BUILDING,
        OS_TESTING,
    };
    MovementPlannerAgentNavmeshBounds();
    virtual ~MovementPlannerAgentNavmeshBounds();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual const BSFixedString & GetPlannerAgentType() const;
    virtual const BSFixedString & GetPathManagerAgentType() const;
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &);
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData & arUpdateData, MovementPathManagerAgentReturnData & arReturnData);
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual void ClearPath();
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
private:
    bool RequestObstacleSet(BSPathingLocation & arLocation, float afDistance);
    bool CheckVelocity(BSPathingLocation &, const NiPoint3 &, float, float, float);
    bool CheckPathAgainstPolygon(BSPathingLocation & arLocation, float afDistance, const VelocityObstacle::ObstaclePolygon & arPolygon);
    unsigned int MyID;  // 0x28
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x30
    BSReadWriteLock Lock;  // 0x38
#ifdef BETAVERSION
    NiPointer<NiNode> spDebugGeometry;
#endif
    MovementPlannerAgentNavmeshBounds::OBSTACLE_STATE eState;  // 0x40
    float fNormalizedDeceleration;  // 0x44
    float fTimeSinceLastRequest;  // 0x48
    BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> spPendingObstacles;  // 0x50
    BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> CurrentObstacles;  // 0x58
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x308
    float fNormalizedPathSpeed;  // 0x310
#ifdef BETAVERSION
private:
    void ClearDebugGeometry();
    void CreateDebugGeometry();
#endif
};
