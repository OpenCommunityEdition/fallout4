#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"

namespace hkcdTriangleUtil {

void calcUnitNormal(const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC, hkVector4f &normal);
void calcUnitPlaneEquation(const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC, hkVector4f &planeEquation);
void calcNonUnitPlaneEquation(const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC, hkVector4f &planeEquation);
hkSimdFloat32 calcDoubleArea(const hkVector4f &vA, const hkVector4f &vB, const hkVector4f &vC);
unsigned int isDegenerate(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, const hkSimdFloat32 &tolerance);
void calcBarycentricCoordinates(const hkVector4f &p, const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, hkVector4f &result);
void calcBarycentricCoordinatesDeprecated(const hkVector4f &p, const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, hkVector4f &result);
int clipWithPlane(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, const hkVector4f &planeEquation, const hkSimdFloat32 &tolerance, hkVector4f *const vertices);
unsigned int checkForFlatConvexQuad(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, const hkVector4f &d, float tolerance);
hkSimdFloat32 calcConvexity(const hkVector4f &normalA, const hkVector4f &normalB, const hkVector4f &edgePoint0, const hkVector4f &edgePoint1);

}  // namespace hkcdTriangleUtil

#include "havok/geometry/collide/algorithms/triangle/hkcdtriangleutil.inl"
