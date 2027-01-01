#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapebuffer.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

unsigned int hkpShapeContainer::getCollisionFilterInfo(unsigned int auiValue) const {
    return 0;
}

const hkpShape *hkpSingleShapeContainer::getChildShape(unsigned int auiValue, hkpShapeBufferStorage &arShapeBufferStorage) const {
    return m_childShape;
}
