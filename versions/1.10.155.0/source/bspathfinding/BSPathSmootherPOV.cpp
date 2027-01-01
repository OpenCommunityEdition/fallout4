#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bspathsmootherpov.local.h"

SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);

PathEdgeVert::PathEdgeVert(const BSFastNavmeshVertHandle &arVert, const BSFastNavmeshEdgeHandle &arEdge) : Vert(arVert) {
    Edge.pNavMesh = arEdge.pNavMesh;
    Edge.usTriangle = arEdge.usTriangle;
    Edge.iEdgeIndex = arEdge.iEdgeIndex;
}
