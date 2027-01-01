#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/visualize/shape/hkdisplaysemicircle.h"

hkVector4f hkDisplaySemiCircle::getNormal() {
    return m_normal;
}

hkVector4f hkDisplaySemiCircle::getPerp() {
    return m_perp;
}

float hkDisplaySemiCircle::getThetaMin() {
    return m_thetaMin;
}

float hkDisplaySemiCircle::getThetaMax() {
    return m_thetaMax;
}

float hkDisplaySemiCircle::getRadius() {
    return m_radius;
}

int hkDisplaySemiCircle::getNumSegments() {
    return m_numSegments;
}

hkVector4f hkDisplaySemiCircle::getCenter() {
    return m_center;
}
