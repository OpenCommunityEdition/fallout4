#include "bspathfinding/bsnavmeshbounds.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void BSNavmeshBounds::SetBoundingBox(const NiPoint3 &aBoxMin, const NiPoint3 &aboxMax) {
    BoundingBoxMin = aBoxMin;
    BoundingBoxMax = aboxMax;
}
