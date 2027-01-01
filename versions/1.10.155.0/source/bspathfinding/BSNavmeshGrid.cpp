#include <float.h>
#include <math.h>
#include "bscore/bstarray.h"
#include "bspathfinding/bsnavmeshgrid.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSNavmeshGrid::BSNavmeshGrid() {
    GridBoundsMin.x = FLT_MAX;
    iGridSize = 0;
    GridData = 0;
}

void BSNavmeshGrid::GetTriangleData(const NiPoint3 &aLoc, const BSTArray<unsigned short> *&apArray) const {
    if (aLoc.x < GridBoundsMin.x || aLoc.x > GridBoundsMax.x || aLoc.y < GridBoundsMin.y || aLoc.y > GridBoundsMax.y) {
        apArray = 0;
        return;
    }
    unsigned int icolumn = static_cast<unsigned int>(floorf((aLoc.x - GridBoundsMin.x) / fColumnSectionLen));
    unsigned int irow = static_cast<unsigned int>(floorf((aLoc.y - GridBoundsMin.y) / fRowSectionLen));
    if (icolumn >= iGridSize)
        icolumn = iGridSize - 1;
    if (irow >= iGridSize)
        irow = iGridSize - 1;
    apArray = &GridData[irow * iGridSize + icolumn];
}

NiPoint3 BSNavmeshGrid::GetGridPosition(unsigned int aiColumn, unsigned int aiRow) {
    return NiPoint3(static_cast<float>(aiColumn) * fColumnSectionLen + GridBoundsMin.x,
        static_cast<float>(aiRow) * fRowSectionLen + GridBoundsMin.y, GridBoundsMin.z);
}
