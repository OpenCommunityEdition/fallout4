#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics2012/collide/shape/convex/capsule/hkpcapsuleshape.h"

void hkpCapsuleShape::getFirstVertex(hkVector4f &arVector4f) const {
    arVector4f = m_vertexB;
}
