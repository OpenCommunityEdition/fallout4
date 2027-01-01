#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/convex/box/hkpboxshape.h"

hkpBoxShape::~hkpBoxShape() {
}

void hkpBoxShape::getFirstVertex(hkVector4f &arVector4f) const {
    arVector4f = m_halfExtents;
}
