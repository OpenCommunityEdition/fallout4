#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

void hknpShapeInstance::setShape(const hknpShape *shape) {
    m_shape = shape;
    if (shape)
        m_transform.getColumn(2).setInt24W(const_cast<hknpShape *>(shape)->calcSize());
    else
        m_transform.getColumn(2).setInt24W(0);
}
