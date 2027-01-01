#include <float.h>
#include "bspathfinding/bsnavmeshgrid.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSNavmeshGrid::BSNavmeshGrid() {
    GridBoundsMin.x = FLT_MAX;
    iGridSize = 0;
    GridData = 0;
}

NiPoint3 BSNavmeshGrid::GetGridPosition(unsigned int aiColumn, unsigned int aiRow) {
    return NiPoint3(static_cast<float>(aiColumn) * fColumnSectionLen + GridBoundsMin.x,
        static_cast<float>(aiRow) * fRowSectionLen + GridBoundsMin.y, GridBoundsMin.z);
}
