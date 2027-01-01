#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/visualize/shape/hkdisplayaabb.h"

void hkDisplayAABB::setExtents(const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {
    m_minExtent = arVector4f;
    m_maxExtent = arVector4f2;
}

const hkVector4f &hkDisplayAABB::getMinExtent() {
    return m_minExtent;
}

const hkVector4f &hkDisplayAABB::getMaxExtent() {
    return m_maxExtent;
}
