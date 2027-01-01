#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"

class BSTArrayHeapAllocator;
class MovementNavmeshBoundsManager;
class NavmeshBoundsBuildObstacleOperation;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace VelocityObstacle { class ObstaclePolygon; }

class NavmeshBoundsBuildObstacleOperation : public BSIntrusiveRefCounted {
public:
    enum BUILD_OBSTACLE_RESULT {
        BOR_INVALID = -1,
        BOR_SUCCESS,
        BOR_FAILED,
    };
private:
    NavmeshBoundsBuildObstacleOperation(const NavmeshBoundsBuildObstacleOperation &);
public:
    NavmeshBoundsBuildObstacleOperation();
    ~NavmeshBoundsBuildObstacleOperation();
private:
    const NavmeshBoundsBuildObstacleOperation & operator=(const NavmeshBoundsBuildObstacleOperation &);
public:
    BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> Polygons;  // 0x8
    NavmeshBoundsBuildObstacleOperation::BUILD_OBSTACLE_RESULT eResult;  // 0x2b8
    BSPathingLocation Location;  // 0x2c0
    float fDistance;  // 0x2f0
    float fOffset;  // 0x2f4
};

class MovementNavmeshBoundsManager : public BSTSingletonSDM<MovementNavmeshBoundsManager, BSTSingletonSDMOpStaticBuffer> {
    MovementNavmeshBoundsManager(const MovementNavmeshBoundsManager &);
public:
    MovementNavmeshBoundsManager();
    ~MovementNavmeshBoundsManager();
    bool AddOperation(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> & aspObstacleQuery);
    void RemoveAllPendingOperations();
    void Update();
private:
    const MovementNavmeshBoundsManager & operator=(const MovementNavmeshBoundsManager &);
    bool BuildVOsFromNavmeshEdges(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> & aspObstacleQuery);
    BSSpinLock Lock;  // 0x4
    BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBuildObstacleQueriesA;  // 0x10
};
