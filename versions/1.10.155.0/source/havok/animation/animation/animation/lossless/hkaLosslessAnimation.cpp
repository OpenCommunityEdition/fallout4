#include "havok/animation/animation/animation/lossless/hkalosslessanimation.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkaLosslessCompressedAnimation::sampleTracks(float afValue, hkQsTransformf *apQsTransformf, float *apValue) const {
    samplePartialTracks(afValue, m_numberOfTransformTracks, apQsTransformf, m_numberOfFloatTracks, apValue);
}

int hkaLosslessCompressedAnimation::getSizeInBytes() const {
    return (m_rotationTypeAndOffsets.getSize() + (m_floats.getSize() + m_staticScales.getSize() + m_dynamicScales.getSize() + m_staticTranslations.getSize() + m_dynamicTranslations.getSize() + (m_scaleTypeAndOffsets.getSize() + m_translationTypeAndOffsets.getSize() + (static_cast<__int64>(m_staticRotations.getSize() + m_dynamicRotations.getSize()) + 14) * 2) * 2) * 2) * 2;
}

int hkaLosslessCompressedAnimation::getNumOriginalFrames() const {
    return m_numFrames;
}
