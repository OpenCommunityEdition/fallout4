#include "havok/animation/internal/compression/signedquaternion/hkasignedquaternion.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/animation/quantized/hkaquantizedanimation.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkaQuantizedAnimation::hkaQuantizedAnimation(const hkaAnimationBinding &binding, const hkaSkeleton &skeleton,
    hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator> transformParamsPerTrack,
    hkArray<hkaQuantizedAnimation::TrackCompressionParams,
    hkContainerHeapAllocator> floatParamsPerTrack) : hkaAnimation(*binding.m_animation.val()) {
    hkaQuantizedAnimationBuilder builder(*this);
    builder.initialize(binding, skeleton, transformParamsPerTrack, floatParamsPerTrack);
}

hkaQuantizedAnimation::~hkaQuantizedAnimation() {}

void hkaQuantizedAnimationBuilder::getRange(hkaQuantizedAnimationBuilder::Range &arRange, const float *apValue, int aiValue, int aiValue2) {
    getRange(arRange.m_minimum, arRange.m_span, apValue, aiValue, aiValue2);
}

hkaQuantizedAnimation::TrackCompressionParams::TrackCompressionParams() : m_floatingTolerance(0.0001f) {
    m_scaleTolerance = 0.0001f;
    m_translationTolerance = 0.0001f;
    m_rotationTolerance = 0.0001f;
}

void hkaQuantizedAnimationBuilder::appendData(const unsigned int &arValue) {
    align(4);
    appendData(&arValue, 4);
}

void hkaQuantizedAnimationBuilder::appendElements(const hkArray<hkaQuantizedAnimationBuilder::StaticScalar,
                                                  hkContainerHeapAllocator> &arArray) {
    align(2);
    for (int i = 0; i < arArray.getSize(); ++i)
        appendData(arArray[i].m_boneElement);
}

void hkaQuantizedAnimationBuilder::appendElements(const hkArray<hkaQuantizedAnimationBuilder::StaticRotation,
                                                  hkContainerHeapAllocator> &arArray) {
    align(2);
    for (int i = 0; i < arArray.getSize(); ++i)
        appendData(arArray[i].m_boneElement);
}

void hkaQuantizedAnimationBuilder::appendElements(const hkArray<hkaQuantizedAnimationBuilder::DynamicScalar,
                                                  hkContainerHeapAllocator> &arArray) {
    align(2);
    for (int i = 0; i < arArray.getSize(); ++i)
        appendData(arArray[i].m_boneElement);
}

void hkaQuantizedAnimationBuilder::appendElements(const hkArray<hkaQuantizedAnimationBuilder::DynamicRotation,
                                                  hkContainerHeapAllocator> &arArray) {
    align(2);
    for (int i = 0; i < arArray.getSize(); ++i)
        appendData(arArray[i].m_boneElement);
}

void hkaQuantizedAnimationBuilder::appendValues(const hkArray<hkaQuantizedAnimationBuilder::StaticRotation,
    hkContainerHeapAllocator> &list) {
    for (int i = 0; i < list.getSize(); ++i) {
        unsigned short buffer[4];
        quantizeQuaternion(buffer, list[i].m_value);
        appendData(buffer[0]);
        appendData(buffer[1]);
        appendData(buffer[2]);
    }
}

void hkaQuantizedAnimationBuilder::appendRangeMinimums(const hkArray<hkaQuantizedAnimationBuilder::DynamicScalar,
    hkContainerHeapAllocator> &data) {
    align(4);
    for (int i = 0; i < data.getSize(); ++i) {
        float minimum = data[i].m_range.m_minimum.getReal();
        appendData(minimum);
    }
}

void hkaQuantizedAnimationBuilder::appendValues(const hkArray<hkaQuantizedAnimationBuilder::DynamicRotation,
    hkContainerHeapAllocator> &list, const hkQuaternionf *vertices) {
    for (int i = 0; i < list.getSize(); ++i) {
        unsigned short index = list[i].m_trackElement;
        unsigned short buffer[4];
        quantizeQuaternion(buffer, vertices[index]);
        appendData(buffer[0]);
        appendData(buffer[1]);
        appendData(buffer[2]);
    }
}

void hkaQuantizedAnimationBuilder::align(unsigned int &arValue, int aiValue) {
    arValue = aiValue - 1 + arValue & ~(aiValue - 1);
}

void hkaQuantizedAnimationBuilder::appendData(const unsigned short &arValue) {
    appendData(&arValue, 2);
}

void hkaQuantizedAnimationBuilder::appendData(const float &arValue) {
    float fValue = arValue;
    appendData(&fValue, 4);
}

void hkaQuantizedAnimationBuilder::quantizeQuaternion(unsigned short *apValue, const hkQuaternionf &arQuaternionf) {
    hkaSignedQuaternion::packSignedQuaternion48(&arQuaternionf, reinterpret_cast<unsigned char *>(apValue));
}

int hkaQuantizedAnimation::getSizeInBytes() const {
    return static_cast<__int64>(m_data.getSize()) + 88;
}
