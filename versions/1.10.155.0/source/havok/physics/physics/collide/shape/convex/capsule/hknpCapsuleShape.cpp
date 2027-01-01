#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/convex/capsule/hknpcapsuleshape.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

hknpCapsuleShape::hknpCapsuleShape(hkFinishLoadedObjectFlag flag) : hknpConvexPolytopeShape(flag) {
    if (flag.m_finishing)
        m_flags.orWith(0x1C3);
}

int hknpCapsuleShape::calcSize() const {
    return hknpConvexPolytopeShape::calcConvexPolytopeShapeSize(8, 6, 24, 112);
}

int hknpCapsuleShape::getNumberOfSupportVertices() const {
    return 8;
}

float hknpCapsuleShape::calcMinAngleBetweenFaces() const {
    return 1.5707964f;
}
