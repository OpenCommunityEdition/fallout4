#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/quantized/hkaquantizedanimation.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/internal/compression/hkacompression.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkaQuantizedAnimation::sampleIndividualTransformTracks(float afValue, const short *apValue, unsigned int auiValue,
                                                            hkQsTransformf *apQsTransformf) const {}

void hkaQuantizedAnimation::sampleIndividualFloatTracks(float afValue, const short *apValue, unsigned int auiValue,
                                                        float *apValue2) const {}

void hkaQuantizedAnimation::sampleStaticScalars(float *dest, int limit, const unsigned short *indices, const float *values, int count) {
    if (count <= 0)
        return;
    unsigned short index = *indices;
    int valueIndex = 0;
    int i = 0;
    int last = count - 1;
    while (i < last) {
        if (index >= limit)
            break;
        dest[index] = values[valueIndex];
        ++valueIndex;
        ++i;
        index = indices[i];
    }
    if (index < limit)
        dest[index] = values[valueIndex];
}

void hkaQuantizedAnimation::sampleDynamicScalars(float *apValue, int aiValue, const unsigned short *apValue2, const float *apValue3,
                                                 const float *apValue4, const unsigned short *apValue5, int aiValue2) {
    hkaCompression::sampleDynamicScalarsInternal(apValue, aiValue, apValue2, apValue3, apValue4, apValue5, aiValue2);
}

void hkaQuantizedAnimation::sampleFullPose(int aiValue, int aiValue2, hkQsTransformf *apQsTransformf, float *apValue, float *apValue2,
                                           float *apValue3, float afValue, bool abValue, float afValue2) const {
    sampleFullPose(&m_data[0], aiValue, aiValue2, apQsTransformf, apValue, apValue2, apValue3, &m_skeleton->m_referencePose[0],
        &m_skeleton->m_referenceFloats[0], afValue, abValue, afValue2);
}

void hkaQuantizedAnimation::sampleFullPose(int aiValue, int aiValue2, hkQsTransformf *apQsTransformf, float *apValue, float *apValue2,
                                           float *apValue3, hkQsTransformf *apQsTransformf2, hkQsTransformf *apQsTransformf3,
                                           float *apValue4, float *apValue5, float afValue, bool abValue, float afValue2) const {
    sampleFullPose(&m_data[0], aiValue, aiValue2, apQsTransformf, apValue, apValue2, apValue3, &m_skeleton->m_referencePose[0],
        &m_skeleton->m_referenceFloats[0], apQsTransformf2, apQsTransformf3, apValue4, apValue5, afValue, abValue, afValue2);
}

int hkaQuantizedAnimation::getNumDataChunks(unsigned int auiValue, float afValue) const {
    return 4;
}

bool hkaQuantizedAnimation::requiresSkeleton() const {
    return true;
}

const hkaSkeleton *hkaQuantizedAnimation::getSkeleton() const {
    return m_skeleton;
}

void hkaQuantizedAnimation::setSkeleton(const hkaSkeleton *apHkaSkeleton) {
    m_skeleton = apHkaSkeleton;
}
