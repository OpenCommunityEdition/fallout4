#include "bscore/bsassert.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshobstaclecutter.h"
#include "bspathfinding/bsnavmeshobstaclecutter.local.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#define BS_FILE "BSNavmeshObstacleCutter.cpp"

SettingT<INISettingCollection> fMaxHeightFromNavmeshToObstacleBoxBottomC("fMaxHeightFromNavmeshToObstacleBoxBottom:Pathfinding", 128.0f);
SettingT<INISettingCollection> fMaxHeightFromObstacleBoxTopToNavmeshC("fMaxHeightFromObstacleBoxToToNavmesh:Pathfinding", 16.0f);

namespace {

unsigned short AddVertex(BSNavmesh &arNavmesh, const NiPoint3 &arPos) {
    BSNavmeshVertex kNavmeshVertex;
    kNavmeshVertex.Location = arPos;
    return arNavmesh.AddVertex(kNavmeshVertex);
}

}  // namespace

BSNavmeshObstacleCutter::BSNavmeshObstacleCutter() {}

BSNavmeshObstacleCutter::~BSNavmeshObstacleCutter() {}

float BSNavmeshObstacleCutter::Plane::GetSignedDistanceTo(const NiPoint3 &arPos) const {
    return arPos.y * Normal.y + arPos.x * Normal.x + arPos.z * Normal.z - fDistance;
}

ObstacleCoverEdgeSegment::ObstacleCoverEdgeSegment(unsigned short ausTriangleIndex, unsigned short ausEdgeIndex,
                                                   unsigned short ausLeftVertex, unsigned short ausRightVertex, float afStartPosition,
                                                   float afEndPosition) : usTriangleIndex(ausTriangleIndex), usEdgeIndex(ausEdgeIndex),
                                                   fStartPosition(afStartPosition), fEndPosition(afEndPosition) {
    BSASSERT(1178, afStartPosition <= afEndPosition, "Invalid obstacle cover edge segment generated %.2f / %.2f", afStartPosition,
        afEndPosition);
    usVertexArray[0] = ausLeftVertex;
    usVertexArray[1] = ausRightVertex;
}

bool ObstacleCoverEdgeSegment::operator>(const ObstacleCoverEdgeSegment &arSegment) const {
    return arSegment.fStartPosition < fStartPosition;
}
