#pragma once
#include "bscore/bstarray.h"
#include "bsmenu/idebugtextdefs.h"
#include "bssystem/bstaskjobber.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sharedenums.h"

class BSNavmesh;
class BSNavmeshInfo;
class BSNavmeshObstacleData;
class BSTArrayHeapAllocator;
class IDebugText;
class ObstacleTaskNavMeshOperation;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

enum OBSTACLE_TASK_RESULT {
    OBSTACLE_TASK_RESULT_SUCCESS,
    OBSTACLE_TASK_RESULT_FAILLURE,
};

class ObstacleTaskNavMeshOperation {
public:
    ObstacleTaskNavMeshOperation(const NiPointer<BSNavmeshObstacleData> & apObstacle, OBSTACLE_TASK_TYPE aeType, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aspNavMesh);
    ObstacleTaskNavMeshOperation();
    void PrintDebugText(DEBUGTEXT_LOCATION aLoc, IDebugText * apText);
    NiPointer<BSNavmeshObstacleData> spObstacle;  // 0x0
    OBSTACLE_TASK_TYPE eType;  // 0x8
    OBSTACLE_TASK_RESULT eResult;  // 0xc
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavMesh;  // 0x10
};

class ObstacleTaskData : public BSTaskJobber::Task {
public:
    ObstacleTaskData(BSNavmeshInfo * apNavMesh);
    virtual ~ObstacleTaskData();
    bool AddOperation(const NiPointer<BSNavmeshObstacleData> & apObstacle, OBSTACLE_TASK_TYPE aeType);
    static int SortOperationsFunction(const ObstacleTaskNavMeshOperation & apOp1, const ObstacleTaskNavMeshOperation & apOp2);
    void SortOperations();
    virtual void Process();
    bool ReplaceNavMesh();
    bool GetSrcNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aRetNavMeshPtr);
    bool GetNewNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aRetNavMeshPtr);
    BSNavmeshInfo * QNavmeshInfo() { return pInfo; }
    void PrintDebugText(DEBUGTEXT_LOCATION aLoc, IDebugText * apText);
private:
    BSNavmeshInfo * pInfo;  // 0x18
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spSrcMesh;  // 0x20
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNewNavMesh;  // 0x28
    BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> Operations;  // 0x30
};
