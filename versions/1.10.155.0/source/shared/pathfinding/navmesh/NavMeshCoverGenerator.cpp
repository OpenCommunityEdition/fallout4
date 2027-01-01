#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmesh/navmeshcovergenerator.h"
#include "shared/tesforms/world/tesobjectcell.h"

namespace {

BSFixedString DebugGeometryName("CoverGenerationDebugGeometry");

unsigned __int64 GetEdgeKey(unsigned int aiNavmeshID, unsigned int auiTriangleIndex, unsigned int auiEdgeIndex) {
    return static_cast<unsigned __int64>(aiNavmeshID) << 32 | auiTriangleIndex << 16 | auiEdgeIndex;
}

}  // namespace














