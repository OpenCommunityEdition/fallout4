#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/convex/triangle/hkptriangleshape.h"

void hkpTriangleShape::getFirstVertex(hkVector4f &arVector4f) const {
    arVector4f = m_vertexA;
}
