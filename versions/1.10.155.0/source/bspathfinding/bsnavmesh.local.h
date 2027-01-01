#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsnavmeshdef.h"

struct SphereEdgeIntersection;
template <class T, class U> class BSTSet;
template <class T> struct BSTScatterTableDefaultHashPolicy;

struct NavMeshTriangleEdge {
    unsigned short usTriangle;  // 0x0
    int iEdge;  // 0x4
    float fsqrdist;  // 0x8
};

struct SphereEdgeIntersection {
    bool operator>(const SphereEdgeIntersection & aIntersection) const;
    int iEdgeIndex;  // 0x0
    AngleSinCos Angle;  // 0x4
    AngleSinCos StartAngle;  // 0xc
    ANGLE_DIRECTION Dir;  // 0x14
};

namespace `anonymous-namespace' {

struct OrphanVertexArray {
    OrphanVertexArray(const BSTSet<unsigned short, BSTScatterTableDefaultHashPolicy> &);
    BSContainer::ForEachResult operator()(unsigned short);
    BSScrapArray<unsigned short> Array;  // 0x0
};

}  // namespace `anonymous-namespace'
