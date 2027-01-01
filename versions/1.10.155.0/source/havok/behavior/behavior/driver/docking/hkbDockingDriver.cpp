#include <xmmintrin.h>
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/driver/docking/hkbdockingdriver.h"

void hkbDockingDriver::setWorldFromReference(const hkQsTransformf &arQsTransformf) {
    m_worldFromNewReference = arQsTransformf;
    m_worldFromOldReference = arQsTransformf;
}

void hkbDockingDriver::updateWorldFromReference(const hkQsTransformf &arQsTransformf) {
    m_worldFromOldReference = m_worldFromNewReference;
    m_worldFromNewReference = arQsTransformf;
}
