#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaSplineCompressedAnimation::~hkaSplineCompressedAnimation() {}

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

int hkaSplineCompressedAnimation::getSizeInBytes() const {
    return m_data.getSize() + static_cast<__int64>(m_floatOffsets.getSize() + m_transformOffsets.getSize() + m_blockOffsets.getSize()) * 4 + 176;
}

int hkaSplineCompressedAnimation::getNumDataChunks(unsigned int auiValue, float afValue) const {
    return 3;
}

int hkaSplineCompressedAnimation::getMaxSizeOfCombinedDataChunks() const {
    int iMaxSize = 0;
    int iEndOffset = m_data.getSize();
    for (int i = m_blockOffsets.getSize() - 1; i >= 0; --i) {
        iEndOffset -= m_blockOffsets[i];
        iMaxSize = iMaxSize > iEndOffset ? iMaxSize : iEndOffset;
        iEndOffset = m_blockOffsets[i];
    }
    return (static_cast<unsigned __int64>(iMaxSize + 15) & 0xFFFFFFFFFFFFFFF0) + 192;
}

void hkaSplineCompressedAnimation::sampleTracks(float afValue, hkQsTransformf *apQsTransformf, float *apValue) const {
    samplePartialTracks(afValue, m_numberOfTransformTracks, apQsTransformf, m_numberOfFloatTracks, apValue);
}
