#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinglocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

bool BSPathingLocation::GetNavMeshTriLocation(BSNavmeshTriLocation &arRetLocation) const {
    if (pNavMesh && usTriangle != 0xFFFF) {
        arRetLocation.pNavMeshInfo = const_cast<BSNavmeshInfo *>(pNavMesh);
        arRetLocation.usTriangle = usTriangle;
        arRetLocation.Location = Location;
        return true;
    }
    return false;
}
