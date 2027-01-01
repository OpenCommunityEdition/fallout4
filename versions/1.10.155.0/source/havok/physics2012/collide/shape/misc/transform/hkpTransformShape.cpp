#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/physics2012/collide/shape/misc/transform/hkptransformshape.h"

const hkpShapeContainer *hkpTransformShape::getContainer() const {
    return &m_childShape;
}
