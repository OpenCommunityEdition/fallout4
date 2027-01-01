#include "bspathfinding/bsnavmesh.h"

namespace {

unsigned int MakeUniqueID(const BSNavmesh *apNavmesh, unsigned short ausTriangle) {
    return apNavmesh->QNavmeshID() << 16 | ausTriangle;
}

}  // namespace
