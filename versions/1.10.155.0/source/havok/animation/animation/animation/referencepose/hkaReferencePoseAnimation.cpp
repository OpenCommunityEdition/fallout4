#include "havok/animation/animation/animation/referencepose/hkareferenceposeanimation.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"

void hkaReferencePoseAnimation::sampleTracks(float afValue, hkQsTransformf *apQsTransformf, float *apValue) const {
    samplePartialTracks(afValue, m_numberOfTransformTracks, apQsTransformf, m_numberOfFloatTracks, apValue);
}

int hkaReferencePoseAnimation::getNumDataChunks(unsigned int auiValue, float afValue) const {
    return 1;
}

int hkaReferencePoseAnimation::getMaxSizeOfCombinedDataChunks() const {
    return 64;
}
