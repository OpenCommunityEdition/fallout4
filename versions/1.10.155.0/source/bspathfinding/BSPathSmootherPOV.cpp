#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bspathsmootherpov.h"
#include "bspathfinding/bspathsmootherpov.local.h"
#include "bspathfinding/bspathsmootherpovdata.h"

SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);

void BSPathSmootherPOVSearch::BuildPOVList() {
    AddStartPOV();
    AddPOVsFromTrianglePath();
    AddGoalPOV();
    AddPOVsFromAvoidNodes();
    AddPOVsFromStaticAvoidNodes();
    AddGoalPOVsForGoalsOnNavMeshEdge();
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

bool BSPathSmootherPOVSearch::IsGoalNode(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *apNode) {
    return apNode->QNodeData().rPOV.eType == BSPathSmootherPOV::POV_TYPE_GOAL;
}
