#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaPredictiveCompressedAnimation::TrackCompressionParams::TrackCompressionParams() : m_staticTranslationTolerance(0.0001f),
                                                                                 m_staticRotationTolerance(0.0001f),
                                                                                 m_staticScaleTolerance(0.0001f),
                                                                                 m_staticFloatTolerance(0.0001f),
                                                                                 m_dynamicTranslationTolerance(0.0001f),
                                                                                 m_dynamicRotationTolerance(0.0f),
                                                                                 m_dynamicScaleTolerance(0.0001f),
                                                                                 m_dynamicFloatTolerance(0.0001f) {}

int hkaPredictiveCompressedAnimation::getNumDataChunks(unsigned int auiValue, float afValue) const {
    return 4;
}

void hkaPredictiveCompressedAnimation::sampleIndividualFloatTracks(float afValue, const short *apValue, unsigned int auiValue,
                                                                   float *apValue2) const {}

void hkaPredictiveCompressedAnimation::sampleIndividualTransformTracks(float afValue, const short *apValue, unsigned int auiValue,
                                                                       hkQsTransformf *apQsTransformf) const {}

int hkaPredictiveCompressedAnimation::getNumOriginalFrames() const {
    return m_numFrames;
}

int hkaPredictiveCompressedAnimation::getSizeInBytes() const {
    return m_compressedData.getSize() + (m_intData.getSize() + (static_cast<__int64>(m_floatData.getSize()) + 48) * 2) * 2;
}

bool hkaPredictiveCompressedAnimation::requiresSkeleton() const {
    return true;
}

const hkaSkeleton *hkaPredictiveCompressedAnimation::getSkeleton() const {
    return m_skeleton;
}

void hkaPredictiveCompressedAnimation::setSkeleton(const hkaSkeleton *apHkaSkeleton) {
    m_skeleton = apHkaSkeleton;
}
