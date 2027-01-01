#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/visualize/shape/hkdisplaycone.h"

hkVector4f hkDisplayCone::getPosition() {
    return m_startPos;
}

hkVector4f hkDisplayCone::getAxis() {
    return m_coneAxis;
}

float hkDisplayCone::getHeight() {
    return m_coneHeight;
}

float hkDisplayCone::getAngle() {
    return m_coneAngle;
}

int hkDisplayCone::getNumSegments() {
    return m_numSegments;
}
