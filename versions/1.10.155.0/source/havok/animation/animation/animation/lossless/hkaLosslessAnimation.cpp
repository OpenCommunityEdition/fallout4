#include "havok/animation/animation/animation/lossless/hkalosslessanimation.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"

void hkaLosslessCompressedAnimation::sampleTracks(float afValue, hkQsTransformf *apQsTransformf, float *apValue) const {
    samplePartialTracks(afValue, m_numberOfTransformTracks, apQsTransformf, m_numberOfFloatTracks, apValue);
}

int hkaLosslessCompressedAnimation::getNumOriginalFrames() const {
    return m_numFrames;
}
