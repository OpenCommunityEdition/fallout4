#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/extensions/vehicle/tyremarks/hknptyremarksinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hknpTyremarkPoint &hknpTyremarksWheel::getTyremarkPoint(int aiValue) const {
    return m_tyremarkPoints[(m_currentPosition + aiValue) % m_numPoints];
}

float hknpTyremarkPoint::getTyremarkStrength() const {
    return m_pointRight.m_quad.m128_f32[3];
}
