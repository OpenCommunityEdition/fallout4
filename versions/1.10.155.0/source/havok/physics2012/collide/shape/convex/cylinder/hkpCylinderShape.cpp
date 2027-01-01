#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/convex/cylinder/hkpcylindershape.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"

float hkpCylinderShape::getCylinderRadius() const {
    return m_cylRadius;
}

void hkpCylinderShape::setCylinderRadius(float afValue) {
    m_cylRadius = afValue;
    m_vertexA.m_quad.m128_f32[3] = afValue + m_radius;
    m_vertexB.m_quad.m128_f32[3] = afValue + m_radius;
}

void hkpCylinderShape::getFirstVertex(hkVector4f &arVector4f) const {
    arVector4f = m_vertexB;
}
