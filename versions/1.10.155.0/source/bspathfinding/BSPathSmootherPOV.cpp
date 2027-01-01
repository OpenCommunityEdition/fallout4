#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bspathsmootherpov.h"
#include "bspathfinding/bspathsmootherpov.local.h"
#include "bspathfinding/bspathsmootherpovdata.h"

SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);

BSPathSmootherPOVSearch::~BSPathSmootherPOVSearch() {
}

namespace {

unsigned __int64 GetKeyForNode(const BSPathSmootherPOV *apPOV, ANGLE_DIRECTION aeDirection) { return reinterpret_cast<unsigned __int64>(apPOV) + aeDirection; }

}  // namespace

void BSPathSmootherPOVSearch::BuildPOVList() {
    AddStartPOV();
    AddPOVsFromTrianglePath();
    AddGoalPOV();
    AddPOVsFromAvoidNodes();
    AddPOVsFromStaticAvoidNodes();
    AddGoalPOVsForGoalsOnNavMeshEdge();
}

void BSPathSmootherPOVSearch::ClearPOVList() {
    BSPathSmootherPOV *pPathSmootherPOV;
    ScrapHeap *pScrapHeap;
    ClearArray(LeftPOVs, true);
    ClearArray(RightPOVs, true);
    ClearArray(AvoidNodePOVs, true);
    ClearArray(StartEdgeHelperPOVs, true);
    ClearArray(GoalEdgeHelperPOVs, true);
    ClearArray(AvoidNodeHelpers, true);
    pPathSmootherPOV = pStartPov;
    pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pScrapHeap->Deallocate(pPathSmootherPOV);
    pPathSmootherPOV = pGoalPov;
    pStartPov = 0;
    pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pScrapHeap->Deallocate(pPathSmootherPOV);
    pGoalPov = 0;
}

PathEdgeVert::PathEdgeVert(const BSFastNavmeshVertHandle &arVert, const BSFastNavmeshEdgeHandle &arEdge) : Vert(arVert) {
    Edge.pNavMesh = arEdge.pNavMesh;
    Edge.usTriangle = arEdge.usTriangle;
    Edge.iEdgeIndex = arEdge.iEdgeIndex;
}

void BSPathSmootherPOVSearch::CheckAndAddNodeConnections(const BSScrapArray<BSPathSmootherPOV *> &arArray,
                                                         const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *apNode,
                                                         BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *,
                                                         12> &arRetNodes) {
    unsigned int uiSize = arArray.QSize();
    for (unsigned int i = 0; i < uiSize; ++i) {
        if (arArray[i] && arArray[i] != &apNode->QNodeData().rPOV)
            CheckAndAddNodeConnection(apNode, *arArray[i], arRetNodes);
    }
}

bool BSPathSmootherPOVSearch::GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *apNode,
    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, 12> &arRetNodes) {
    CheckAndAddNodeConnection(apNode, *pGoalPov, arRetNodes);
    BSPathSmootherPOV::POV_TYPE ePovType = apNode->QNodeData().rPOV.eType;
    if (apNode->QNodeData().rPOV.QLeftVert()) {
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
    } else if (apNode->QNodeData().rPOV.QRightVert()) {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    } else if (apNode->QNodeData().rPOV.QStart()) {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(StartEdgeHelperPOVs, apNode, arRetNodes);
    } else {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }
    CheckAndAddNodeConnections(AvoidNodePOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(GoalEdgeHelperPOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(AvoidNodeHelpers, apNode, arRetNodes);
    return true;
}

namespace {

bool ValidateRotation(const AngleSinCosArc &arArcToTangent) {
    AngleSinCos deltaAngle = arArcToTangent.End;
    deltaAngle -= arArcToTangent.Start;
    int iquadrant = deltaAngle.QQuadrant();
    if (arArcToTangent.Dir == AD_CW)
        iquadrant -= 2;
    return static_cast<unsigned int>(iquadrant) <= 1;
}

}  // namespace

bool BSPathSmootherPOVSearch::IsGoalNode(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *apNode) {
    return apNode->QNodeData().rPOV.eType == BSPathSmootherPOV::POV_TYPE_GOAL;
}
