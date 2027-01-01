#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/visualize/shape/hkdisplayplane.h"

hkVector4f &hkDisplayPlane::getNormal() {
    return m_normal;
}

hkVector4f &hkDisplayPlane::getCenter() {
    return m_center;
}

hkVector4f &hkDisplayPlane::getPerpToNormal() {
    return m_perpToNormal;
}

hkVector4f &hkDisplayPlane::getExtents() {
    return m_extent;
}

void hkDisplayPlane::setParameters(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkVector4f &arVector4f3,
                                   const hkVector4f &arVector4f4) {
    m_normal = arVector4f;
    m_center = arVector4f3;
    m_perpToNormal = arVector4f2;
    m_extent = arVector4f4;
}
