#include <xmmintrin.h>
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

void hkQsTransformf::setFromTransformNoScale(const hkTransformf &source) {
    m_rotation.set(source.getRotation());
    m_translation.m_quad = source.getColumn<3>().m_quad;
    m_scale.m_quad = g_vectorfConstants[3];
}

void hkQsTransformf::copyToTransformNoScale(hkTransformf &arTransformf) const {
    arTransformf.getRotation().set(m_rotation);
    arTransformf.getTranslation() = m_translation;
}
