#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"

extern hkClass hknpConvexPolytopeShapeFaceClass;
extern hkClass hknpConvexPolytopeShapeClass;

const hkClass &hknpConvexPolytopeShape::Face::staticClass() {
    return hknpConvexPolytopeShapeFaceClass;
}

const hkClass &hknpConvexPolytopeShape::staticClass() {
    return hknpConvexPolytopeShapeClass;
}
