#pragma once
#include "bspathfinding/anglesincos.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace BSNavMeshInternal {

enum FIND_INTERSECTION_EDGE {
    FIE_NONE,
    FIE_CORNER,
    FIE_EDGE,
    FIE_INTERSECTION,
};

struct FIEResult {
    BSNavMeshInternal::FIND_INTERSECTION_EDGE eType;  // 0x0
    int iEdge;  // 0x4
    NiPoint3 Intersection;  // 0x8
};

enum FIND_SPHERE_INTERSECTING_EDGE {
    FSIE_NONE,
    FSIE_EDGE,
};

struct FSIEResult {
    BSNavMeshInternal::FIND_SPHERE_INTERSECTING_EDGE eType;  // 0x0
    int iEdge;  // 0x4
    AngleSinCos Angle;  // 0x8
};

}  // namespace BSNavMeshInternal
