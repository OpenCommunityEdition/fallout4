#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/types/hkcdvertex.h"
#include "havok/geometry/internal/types/hkcdwingededge.h"
#include "havok/physics2012/internal/collide/gjk/penetration/hkpconvexpenetrationutil.h"

class hkContactPoint;
class hkpConvexShape;

struct hkCalcMultiPenetrationDepthWork {
    hkpConvexPenetrationUtil m_util;
    hkcdVertex m_pointsAinA[4];
    hkcdVertex m_pointsBinB[4];
    hkVector4f m_simplex[4];
    const hkpConvexShape *m_shapeB;
    hkContactPoint *m_pointOut;
    hkcdWingedEdge m_wingedEdge;
    hkcdWingedEdge::Triangle *m_nearestTriangle;
};
