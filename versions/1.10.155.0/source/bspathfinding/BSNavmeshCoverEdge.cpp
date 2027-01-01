#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace BSNavmeshCoverUtilities { void GetCoverEdgeVertices(const BSNavmesh *, unsigned short, unsigned short, NiPoint3 &, NiPoint3 &); }

BSNavmeshCoverEdge::BSNavmeshCoverEdge(unsigned short ausLeftVertex, unsigned short ausRightVertex) : uiData(0) {
    usVertexArray[0] = ausLeftVertex;
    usVertexArray[1] = ausRightVertex;
}

void BSNavmeshCoverEdge::SetHeight(unsigned int auiHeight) {
    uiData = auiHeight >> BSNavmeshCoverEdgeBase::HEIGHT_MASK.uiGranularity << BSNavmeshCoverEdgeBase::HEIGHT_MASK.uiPosition | (~BSNavmeshCoverEdgeBase::HEIGHT_MASK.uiMask & uiData);
}

void BSNavmeshCoverEdge::SetData(unsigned int auiData, const BSNavmeshCoverEdgeBase::BitMask &arBitMask) {
    uiData = auiData << arBitMask.uiPosition | (~arBitMask.uiMask & uiData);
}

unsigned short BSNavmeshCoverEdge::GetVertexPositionIndex(float afPosition) {
    return static_cast<unsigned short>(static_cast<__int64>(afPosition * 65535.0f));
}

namespace BSNavmeshCoverUtilities {

void GetCoverEdgeVertices(const BSNavmesh *apNavmesh, unsigned short ausCoverEdgeIndex, NiPoint3 &arLeftVertex, NiPoint3 &arRightVertex) {
    GetCoverEdgeVertices(apNavmesh, ausCoverEdgeIndex, ausCoverEdgeIndex, arLeftVertex, arRightVertex);
}

}  // namespace BSNavmeshCoverUtilities
