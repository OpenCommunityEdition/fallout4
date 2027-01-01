#include "havok/physics2012/collide/shape/convex/convextransform/hkpconvextransformshape.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

const hkpShapeContainer *hkpConvexTransformShape::getContainer() const {
    return &m_childShape;
}
