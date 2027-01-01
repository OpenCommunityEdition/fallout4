#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshobstaclecutter.h"
#include "bspathfinding/bsnavmeshobstaclecutter.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> fMaxHeightFromNavmeshToObstacleBoxBottomC("fMaxHeightFromNavmeshToObstacleBoxBottom:Pathfinding", 128.0f);
SettingT<INISettingCollection> fMaxHeightFromObstacleBoxTopToNavmeshC("fMaxHeightFromObstacleBoxToToNavmesh:Pathfinding", 16.0f);

float BSNavmeshObstacleCutter::Plane::GetSignedDistanceTo(const NiPoint3 &arPos) const {
    return arPos.y * Normal.y + arPos.x * Normal.x + arPos.z * Normal.z - fDistance;
}

ObstacleCoverEdgeSegment::ObstacleCoverEdgeSegment(unsigned short ausTriangleIndex, unsigned short ausEdgeIndex, unsigned short ausLeftVertex, unsigned short ausRightVertex, float afStartPosition, float afEndPosition) : usTriangleIndex(ausTriangleIndex), usEdgeIndex(ausEdgeIndex), fStartPosition(afStartPosition), fEndPosition(afEndPosition) {
    usVertexArray[1] = ausRightVertex;
    usVertexArray[0] = ausLeftVertex;
}

bool ObstacleCoverEdgeSegment::operator>(const ObstacleCoverEdgeSegment &arSegment) const {
    return arSegment.fStartPosition < fStartPosition;
}
