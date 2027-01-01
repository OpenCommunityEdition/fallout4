#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSLines;
class BSPathingAvoidNode;
class BSPathingRequest;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiAVObject;
class NiColorA;
class NiNode;
class NiPoint3;
class PathingDebugGeometryData;
struct AngleSinCos;
struct BSNavmeshSearchDebugData;
struct BSPathSmootherPOVDebugData;

struct PathingDebugEvent {
    enum PATHING_EVENT {
        PATHING_EVENT_NONE = -1,
        PATHING_EVENT_NEW_PATH_REQUEST,
        PATHING_EVENT_NEW_SOLUTION,
        PATHING_EVENT_REQUEST_ROTATE,
        PATHING_EVENT_MOVEMENT_COMPLETE,
        PATHING_EVENT_MOVEMENT_BLOCKED,
        PATHING_EVENT_ACTOR_AVOID_WAIT,
        PATHING_EVENT_ACTOR_AVOID_REPATH,
        PATHING_EVENT_FAILED,
        PATHING_EVENT_WARPED,
        PATHING_EVENT_ROTATION_COMPLETE,
        PATHING_EVENT_SET_LOOKAT_TARGET,
        PATHING_EVENT_CLEAR_LOOKAT_TARGET,
        PATHING_EVENT_STOP_MOVING,
        PATHING_EVENT_MOVE_TO_HIGH,
        PATHING_EVENT_MOVE_TO_LOW,
    };
    PathingDebugEvent(PathingDebugEvent::PATHING_EVENT aeType);
    PathingDebugEvent();
    void PrintEvent(char *apBuffer, unsigned int aiMaxLength);
    PathingDebugEvent::PATHING_EVENT eEventType;
    float fTimeElapsed;
    int iCount;
};

class PathingDebugGeometryData : public NiRefObject {
public:
    PathingDebugGeometryData();
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    bool bActorLocation;
    NiPoint3 ActorLocation;
    bool bActorRotation;
    float fActorRotation;
    bool bLookAtPoint;
    NiPoint3 LookAtPoint;
    bool bTether;
    NiPoint3 TetherLocation;
    bool bRotateGoal;
    float fRotateGoal;
    bool bPathFailed;
    bool bRequestChanged;
    bool bSolutionChanged;
    bool bActorLocationChanged;
    bool bActorRotationChanged;
    bool bLookAtPointChanged;
    bool bTetherChanged;
    bool bRotateGoalChanged;
};

class PathingDebugGeometry : public NiRefObject {
public:
    PathingDebugGeometry();
    virtual ~PathingDebugGeometry();
    static bool IsDebugGeometryRendered();
    bool Create(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateRequest(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateMapMenuPath(const NiPointer<PathingDebugGeometryData> &);
    bool CreateUnloadedPathBefore(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateLoadedPath(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateUnloadedPathAfter(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateLoadedHighLevelPath(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateTether(const NiPointer<PathingDebugGeometryData> &aData);
    static NiPointer<NiAVObject> CreateTarget(const NiPoint3 &aLocation, float afRadius, const NiColorA &abaseColor, const NiColorA &alineColor);
    bool CreateTarget(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateLookAtPoint(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateRotateGoal(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateActorRotation(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateAvoidNodes(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateSearchData(const NiPointer<PathingDebugGeometryData> &aData);
    bool CreateSmoothingData(const NiPointer<PathingDebugGeometryData> &aData);
    void RemoveAll();
    void RemoveRequest();
    void RemoveUnloadedPathBefore();
    void RemoveLoadedPath();
    void RemoveUnloadedPathAfter();
    void RemoveLoadedHighLevelPath();
    void RemoveTether();
    void RemoveTarget();
    void RemoveLookAtPoint();
    void RemoveRotateGoal();
    void RemoveActorRotation();
    void RemoveAvoidNodes();
    void RemoveSearchData();
    void RemoveSmoothingData();
    bool ShouldDrawRequest() const;
    bool ShouldDrawUnloadedPathBefore() const;
    bool ShouldDrawLoadedPath() const;
    bool ShouldDrawTangents() const;
    bool ShouldDrawUnloadedPathAfter() const;
    bool ShouldDrawLoadedHighLevelPath() const;
    bool ShouldDrawTether() const;
    bool ShouldDrawTarget() const;
    bool ShouldDrawLookAtPoint() const;
    bool ShouldDrawRotateGoal() const;
    bool ShouldDrawActorRotation() const;
    bool ShouldDrawAvoidNodes() const;
    int GetDrawSearchDataMode() const;
    int GetDrawHighSearchDataMode() const;
    bool ShouldDrawSmoothingData() const;
    bool Update(const NiPointer<PathingDebugGeometryData> &aData);
    void SetForceUpdate();
    static NiPointer<NiAVObject> CreateDirectionalTarget(const NiPoint3 &aLocation, float afRadius, float afAngle, const NiColorA &abaseColor, const NiColorA &alineColor);
    static NiPointer<NiAVObject> CreateSplineBand(const BSTSmartPointer<BSPathingSolution> &aspSolution, float afLeftRadius, float afRightRadius, const NiColorA &aLeftColor, const NiColorA &aRightColor, bool abCreateSpline, bool abCreateTangents);
    static NiPointer<NiAVObject> CreateFlatArrow(const NiPoint3 &aBase, float afZAngle, float afLength, float afWidth, const NiColorA &aColor);
    static NiPointer<NiAVObject> CreateBadNodeMarker(const NiPoint3 &aLeft, const NiPoint3 &aRight);
    static NiPointer<NiAVObject> CreateAvoidNode(const BSPathingAvoidNode &aAvoidNode);
    static NiPointer<NiAVObject> CreateCoverPoint(const NiPoint3 &aLoc, unsigned int iColor);
    static NiPointer<NiAVObject> CreateCoordinateJack(float afScale, const NiPoint3 &aLocation, const NiColorA &aColor);
    static BSTriShape *MakeDiamond(const NiPoint3 &aLocation, float afDrawSize, const NiColorA &aColor);
    static NiPointer<NiAVObject> MakeSearchData(BSTArray<BSNavmeshSearchDebugData> &aData, int aiWhich);
    static NiPointer<NiAVObject> MakeSmoothingData(BSPathSmootherPOVDebugData &aData);
    static NiPointer<BSLines> MakeArc(const NiPoint3 &aCenter, float afRadius, const AngleSinCos &aStart, const AngleSinCos &aEnd, ANGLE_DIRECTION aDir, NiColorA alineColor);
    static void AttachChild(NiPointer<NiNode> &spParent, NiPointer<NiAVObject> &spChild);
    static void DetachChild(NiPointer<NiAVObject> &spChild);
    float GetLineWidth(const NiPointer<PathingDebugGeometryData> &aData);
    NiColorA GetLineColor(const NiPointer<PathingDebugGeometryData> &aData);
    NiColorA GetBaseColor(const NiPointer<PathingDebugGeometryData> &aData);
    NiPointer<NiNode> spBaseGeometry;
    NiPointer<NiAVObject> spRequest;
    NiPointer<NiAVObject> spUnloadedPathBefore;
    NiPointer<NiAVObject> spLoadedPath;
    NiPointer<NiAVObject> spUnloadedPathAfter;
    NiPointer<NiAVObject> spHighLevelPath;
    NiPointer<NiAVObject> spTether;
    NiPointer<NiAVObject> spTarget;
    NiPointer<NiAVObject> spLookAtPoint;
    NiPointer<NiAVObject> spRotateGoal;
    NiPointer<NiAVObject> spActorRotation;
    NiPointer<NiAVObject> spAvoidNodes;
    NiPointer<NiAVObject> spSearchData;
    NiPointer<NiAVObject> spSmoothingData;
    bool bForceUpdate;
};
