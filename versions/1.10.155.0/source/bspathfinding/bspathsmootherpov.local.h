#pragma once
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshdef.h"

struct PathEdgeVert {
    PathEdgeVert(const BSFastNavmeshVertHandle & arVert, const BSFastNavmeshEdgeHandle & arEdge);
    PathEdgeVert();
    BSFastNavmeshVertHandle Vert;  // 0x0
    BSFastNavmeshEdgeHandle Edge;  // 0x10
};

namespace `anonymous-namespace' {

struct BSPathSmootherPOVTangent {
    AngleSinCos ExitAngle;  // 0x0
    AngleSinCos EntryAngle;  // 0x8
    ANGLE_DIRECTION eDir;  // 0x10
};

}  // namespace `anonymous-namespace'
