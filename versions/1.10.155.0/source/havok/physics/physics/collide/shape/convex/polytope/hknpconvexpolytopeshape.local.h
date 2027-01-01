#pragma once
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"

class hkVector4f;

namespace `anonymous-namespace' {

class hknpConvexPolytopeShapeEx : public hknpConvexPolytopeShape {
public:
    int getSupportingFaceFromNormal(const hkVector4f &) const;
private:
    hknpConvexPolytopeShapeEx();
};

}  // namespace `anonymous-namespace'
