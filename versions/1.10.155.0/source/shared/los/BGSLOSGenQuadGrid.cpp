#include "bsmain/bsgeometryconstructor.h"
#include "shared/los/bgslosgenquadgrid.h"

BGSLOSGenQuadGrid::BGSLOSGenQuadGrid() : pQuadGrid(0) {
    Clear();
    bDrawExtentDebugGeometry = true;
    bDrawQuadDebugGeometry = true;
    ucQuadHeightPercent = 15;
}

void BGSLOSGenQuadGrid::Init() {
    FindCells();
    iQuadSize = bInterior ? 64 : 128;
    FindExtents();
}

void BGSLOSGenQuadGrid::CreateDebugGeometry(BSGeometryConstructor &arConstructor) const {
    if (bDrawExtentDebugGeometry)
        CreateExtentDebugGeometry(arConstructor);
    if (bDrawQuadDebugGeometry)
        CreateQuadDebugGeometry(arConstructor);
}
