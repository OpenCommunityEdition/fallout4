#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"

hkBool hkaSplineCompressedAnimation::TrackCompressionParams::validQuantization(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization aeRotationQuantization) {
    return hkBool(aeRotationQuantization >= POLAR32 && aeRotationQuantization <= UNCOMPRESSED);
}

hkBool hkaSplineCompressedAnimation::TrackCompressionParams::validQuantization(hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization aeScalarQuantization) {
    return hkBool(aeScalarQuantization >= BITS8 && aeScalarQuantization <= BITS16);
}

float hkaSplineCompressedAnimation::TrackCompressionParams::approximateQuantizationAccuracy(hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization aeScalarQuantization) {
    switch (aeScalarQuantization) {
    case BITS16:
        return 3.0517578e-05f;
    case BITS8:
        return 0.0078125f;
    }
    return 0.0f;
}

int hkaSplineCompressedAnimation::getNumOriginalFrames() const {
    return m_numFrames;
}

int hkaSplineCompressedAnimation::getNumDataChunks(unsigned int auiValue, float afValue) const {
    return 3;
}

void hkaSplineCompressedAnimation::sampleTracks(float afValue, hkQsTransformf *apQsTransformf, float *apValue) const {
    samplePartialTracks(afValue, m_numberOfTransformTracks, apQsTransformf, m_numberOfFloatTracks, apValue);
}
