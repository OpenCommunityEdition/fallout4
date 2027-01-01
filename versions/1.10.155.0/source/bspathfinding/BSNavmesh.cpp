#include "bscore/bstarray.h"
#include "bspathfinding/bsnavmesh.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

void UnpackPortalEdgeHashID(unsigned int aHashID, unsigned short &arOUTTriIndex, int &arOUTEdgeIndex) {
    arOUTTriIndex = aHashID >> 2;
    arOUTEdgeIndex = aHashID & 3;
}

}  // namespace

bool BSNavmesh::AddTriangleToGrid(unsigned short ausTriangleIndex) {
    return AddTrianglesToGrid(ausTriangleIndex, ausTriangleIndex);
}

bool BSNavmesh::RemoveTriangleFromGrid(unsigned short ausTriangleIndex) {
    return RemoveTrianglesFromGrid(ausTriangleIndex, ausTriangleIndex);
}

void BSNavmesh::GetTrianglesForAABB(const NiPoint3 &arLocStart, const NiPoint3 &arLocEnd,
                                    BSTArray<unsigned short, BSTArrayHeapAllocator> &arReturnArray) const {
    MeshGrid.GetTriangleDataForAABB(arLocStart, arLocEnd, arReturnArray);
}
