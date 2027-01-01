#pragma once
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/geometry/internal/types/hkcdvertex.h"

namespace hkcdGsk {

// The closest points of two convex hulls. The cache has the vertices of the last call to start from, and gets those of this one.
GetClosestPointStatus getClosestPoint(const hkcdVertex *vertsA, int numVertsA, const hkcdVertex *vertsB, int numVertsB,
                                      const GetClosestPointInput &input, Cache *__restrict cache, GetClosestPointOutput &output);

}  // namespace hkcdGsk
