#pragma once
#include "havok/physics/physics/collide/shape/convex/hknpconvexshape.h"

inline void hknpShapeUtil::calcScalingParameters(const hknpConvexShape &convexShape, hknpShape::ScaleMode mode, hkVector4f *__restrict scaleInOut, float *__restrict radiusInOut, hkVector4f *__restrict offsetOut) {
    const hkRelArray<hkcdVertex> &vertices = convexShape.getVertices();
    calcScalingParameters(convexShape.getType(), vertices.begin(), vertices.getSize(), mode, scaleInOut, radiusInOut, offsetOut);
}
