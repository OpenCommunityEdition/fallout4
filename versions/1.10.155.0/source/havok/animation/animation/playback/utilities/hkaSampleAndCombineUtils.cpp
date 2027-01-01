#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/playback/utilities/hkasampleandcombineutils.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkaSampleAndCombineUtils::copyReferencePose(hkQsTransformf *apQsTransformf, float *apValue, const hkaSkeleton *apHkaSkeleton) {
    copyReferencePose(apQsTransformf, apValue, &apHkaSkeleton->m_referencePose[0], apHkaSkeleton->m_bones.getSize(),
        &apHkaSkeleton->m_referenceFloats[0], apHkaSkeleton->m_floatSlots.getSize());
}
