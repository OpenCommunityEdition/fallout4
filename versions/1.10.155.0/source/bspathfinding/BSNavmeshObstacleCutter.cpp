#include <math.h>
#include "bscore/bsassert.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshobstaclecutter.h"
#include "bspathfinding/bsnavmeshobstaclecutter.local.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#define BS_FILE "BSNavmeshObstacleCutter.cpp"
const unsigned int TRIANGLE_DISABLED = 32;

SettingT<INISettingCollection> fMaxHeightFromNavmeshToObstacleBoxBottomC("fMaxHeightFromNavmeshToObstacleBoxBottom:Pathfinding", 128.0f);
SettingT<INISettingCollection> fMaxHeightFromObstacleBoxTopToNavmeshC("fMaxHeightFromObstacleBoxToToNavmesh:Pathfinding", 16.0f);

namespace {

unsigned short AddVertex(BSNavmesh &arNavmesh, const NiPoint3 &arPos) {
    BSNavmeshVertex kNavmeshVertex;
    kNavmeshVertex.Location = arPos;
    return arNavmesh.AddVertex(kNavmeshVertex);
}

unsigned short GetAdjacentTri(BSNavmesh &arNavmesh, const unsigned short ausTriIndex, const int aiEdgeIndex) {
    unsigned short usresult = 0xFFFF;
    BSNavmeshTriangle *ptri = arNavmesh.GetTriangle(ausTriIndex);
    if (!ptri->EdgeHasExtraInfo(aiEdgeIndex))
        usresult = ptri->GetTri(aiEdgeIndex);
    return usresult;
}

}  // namespace

BSNavmeshObstacleCutter::BSNavmeshObstacleCutter() {}

BSNavmeshObstacleCutter::~BSNavmeshObstacleCutter() {}

float BSNavmeshObstacleCutter::Plane::GetSignedDistanceTo(const NiPoint3 &arPos) const {
    return arPos.y * Normal.y + arPos.x * Normal.x + arPos.z * Normal.z - fDistance;
}

void BSNavmeshObstacleCutter::ReenableTriangle(BSNavmesh &arNavmesh, const unsigned short ausTriIndex) {
    BSASSERT(723, pUndoData, "ERROR: BSNavmeshObstacleCutter running without undo data");
    BSNavmeshTriangle *ptri = arNavmesh.GetTriangle(ausTriIndex);
    if (ptri->GetFlag(TRIANGLE_DISABLED))
        ptri->ClearFlag(TRIANGLE_DISABLED);
}

void BSNavmeshObstacleCutter::AddNewTrianglesToNavMeshGrid(BSNavmesh &arNavmesh) {
    BSASSERT(1157, pUndoData, "ERROR: BSNavmeshObstacleCutter running without undo data");
    if (pUndoData->iAddedTriangleCount)
        arNavmesh.AddTrianglesToGrid(pUndoData->iFirstAddedTriangleIndex, pUndoData->iFirstAddedTriangleIndex + pUndoData->iAddedTriangleCount - 1);
}

void BSNavmeshObstacleCutter::RemoveTrianglesFromNavMeshGrid(BSNavmesh &arNavmesh) {
    BSASSERT(1168, pUndoData, "ERROR: BSNavmeshObstacleCutter running without undo data");
    if (pUndoData->iAddedTriangleCount)
        arNavmesh.RemoveTrianglesFromGrid(pUndoData->iFirstAddedTriangleIndex, pUndoData->iFirstAddedTriangleIndex + pUndoData->iAddedTriangleCount - 1);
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
