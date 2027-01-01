#pragma once
#include "havok/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"

class hkVector4f;

namespace {

class hknpConvexPolytopeShapeEx : public hknpConvexPolytopeShape {
public:
    int getSupportingFaceFromNormal(const hkVector4f &) const;
private:
    hknpConvexPolytopeShapeEx();
};

}  // namespace
