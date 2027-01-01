#include "havok/animation/animation/animation/referencepose/hkareferenceposeanimation.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

void hkaReferencePoseAnimation::sampleTracks(float afValue, hkQsTransformf *apQsTransformf, float *apValue) const {
    samplePartialTracks(afValue, m_numberOfTransformTracks, apQsTransformf, m_numberOfFloatTracks, apValue);
}

void hkaReferencePoseAnimation::sampleIndividualFloatTracks(float time, const short *tracks, unsigned int numTracks, float *out) const {
    for (unsigned int i = 0; i < numTracks; ++i) {
        short track = tracks[i];
        if (track >= 0 && track < m_numberOfFloatTracks)
            out[i] = m_skeleton->m_referenceFloats[track];
    }
}

int hkaReferencePoseAnimation::getNumDataChunks(unsigned int auiValue, float afValue) const {
    return 1;
}

int hkaReferencePoseAnimation::getMaxSizeOfCombinedDataChunks() const {
    return 64;
}
