#include "havok/animation/internal/compression/signedquaternion/hkasignedquaternion.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/source/animation/animation/animation/quantized/hkaquantizedanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaQuantizedAnimation::~hkaQuantizedAnimation() {}

void hkaQuantizedAnimationBuilder::getRange(hkaQuantizedAnimationBuilder::Range &arRange, const float *apValue, int aiValue, int aiValue2) {
    getRange(arRange.m_minimum, arRange.m_span, apValue, aiValue, aiValue2);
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
