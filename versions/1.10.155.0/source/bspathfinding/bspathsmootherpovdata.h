#pragma once
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshprimitives.h"

struct BSPathSmootherPOV;

struct BSPathSmootherPOV {
    enum POV_TYPE {
        POV_TYPE_INVALID = -1,
        POV_TYPE_LEFT_VERTEX,
        POV_TYPE_RIGHT_VERTEX,
        POV_TYPE_START,
        POV_TYPE_GOAL,
        POV_TYPE_AVOIDNODE,
        POV_TYPE_AVOIDNODE_ACTOR,
        POV_TYPE_NAVMESH_START_EDGE_HELPER,
        POV_TYPE_NAVMESH_GOAL_EDGE_HELPER,
        POV_TYPE_AVOIDNODE_START_HELPER,
        POV_TYPE_AVOIDNODE_GOAL_HELPER,
    };
    BSPathSmootherPOV();
    bool QStart() const { return eType == POV_TYPE_START; }
    bool QGoal() const { return eType == POV_TYPE_GOAL; }
    bool QLeftVert() const { return eType == POV_TYPE_LEFT_VERTEX; }
    bool QRightVert() const { return eType == POV_TYPE_RIGHT_VERTEX; }
    bool QVert() const { return static_cast<unsigned int>(eType) <= 1; }
    bool QAvoidNode() const;
    bool QStartEdgeHelper() const { return eType == POV_TYPE_NAVMESH_START_EDGE_HELPER; }
    bool QGoalEdgeHelper() const { return eType == POV_TYPE_NAVMESH_GOAL_EDGE_HELPER; }
    bool QAvoidActor() const { return eType == POV_TYPE_AVOIDNODE_ACTOR; }
    bool QAvoidHelper() const;
    bool QStartAvoidHelper() const { return eType == POV_TYPE_AVOIDNODE_START_HELPER; }
    bool QGoalAvoidHelper() const { return eType == POV_TYPE_AVOIDNODE_GOAL_HELPER; }
    static void * operator new(unsigned __int64 aiSize) { return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(aiSize, 8); }
    static void operator delete(void * apPOV) { MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apPOV); }
    BSPathSmootherPOV::POV_TYPE eType;  // 0x0
    Sphere SphereData;  // 0x4
    BSFastNavmeshEdgeHandle EdgeHandle;  // 0x18
    float fCostFactor;  // 0x30
    BSPathSmootherPOV * pAvoidNode;  // 0x38
};
