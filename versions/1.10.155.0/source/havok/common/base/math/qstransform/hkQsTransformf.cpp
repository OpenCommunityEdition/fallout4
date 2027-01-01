#include <xmmintrin.h>
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

void hkQsTransformf::copyToTransformNoScale(hkTransformf &arTransformf) const {
    arTransformf.getRotation().set(m_rotation);
    arTransformf.getTranslation() = m_translation;
}
