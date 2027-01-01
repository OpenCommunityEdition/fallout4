#include "havok/source/physics/physics/collide/shape/convex/capsule/hknpcapsuleshape.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"

int hknpCapsuleShape::calcSize() const {
    return hknpConvexPolytopeShape::calcConvexPolytopeShapeSize(8, 6, 24, 112);
}

int hknpCapsuleShape::getNumberOfSupportVertices() const {
    return 8;
}

float hknpCapsuleShape::calcMinAngleBetweenFaces() const {
    return 1.5707964f;
}
