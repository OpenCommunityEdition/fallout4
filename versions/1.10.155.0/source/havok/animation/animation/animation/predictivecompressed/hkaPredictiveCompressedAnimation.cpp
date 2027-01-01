#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/rig/hkabone.h"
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

hkaPredictiveCompressedAnimation::CompressionParams::CompressionParams() {
    m_parameterPalette.pushBack(TrackCompressionParams());
}

int hkaPredictiveCompressedAnimation::getNumDataChunks(unsigned int auiValue, float afValue) const {
    return 4;
}

int hkaPredictiveCompressedAnimation::getMaxSizeOfCombinedDataChunks() const {
    unsigned __int64 uiSize = static_cast<unsigned __int64>(m_maxCompressedBytesPerFrame + 31) & 0xFFFFFFFFFFFFFFF0;
    uiSize += static_cast<unsigned __int64>(m_floatData.getSize()) * 4 + 15 & 0xFFFFFFFFFFFFFFF0;
    uiSize += static_cast<unsigned __int64>(m_intData.getSize()) * 2 + 15 & 0xFFFFFFFFFFFFFFF0;
    return uiSize + 192;
}

int hkaPredictiveCompressedAnimation::getMaxDecompressionTempBytes() const {
    int boneCount = m_skeleton->m_bones.getSize() + 3 & -4;
    int floatSlotCount = m_skeleton->m_floatSlots.getSize() + 3 & -4;
    int scales = boneCount + (boneCount + 8) * 2;
    int transforms = floatSlotCount + scales * 4;
    int iValue = (floatSlotCount + 15 & -16) + transforms * 4 + (boneCount + 15 & -16);
    return iValue + static_cast<unsigned __int64>(2 * boneCount) * 48;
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
