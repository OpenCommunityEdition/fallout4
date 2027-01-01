#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshsearch.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

extern SettingT<INISettingCollection> fPreferredTriangleMultiplierSC;

SettingT<INISettingCollection> fMaxFitnessMultiplierSC("fMaxFitnessMultiplier:Pathfinding", 2.0f);

BSNavmeshSearch::BSNavmeshSearch() : pFilters(0), fPreferredTriangleMultiplier(fPreferredTriangleMultiplierSC.uValue.f) {
}

BSNavmeshSearch::~BSNavmeshSearch() {}

bool BSNavmeshSearch::IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *apNode) {
    return apNode->QNodeData().pNavMesh == GoalNode.pNavMesh && apNode->QNodeData().usTriangle == GoalNode.usTriangle;
}

void BSNavmeshSearch::DrawSearch(int aiWhich, NiPointer<NiNode> &aspNode) {}
