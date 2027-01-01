#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

extern const int s_writeAlignQuaternion_mask[6];

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation &arHkaInterleavedUncompressedAnimation) : hkaAnimation(arHkaInterleavedUncompressedAnimation) {
    hkaSplineCompressedAnimation::TrackCompressionParams kTrackCompressionParams;
    hkaSplineCompressedAnimation::AnimationCompressionParams kAnimationCompressionParams;
    initialize(arHkaInterleavedUncompressedAnimation, kTrackCompressionParams, kAnimationCompressionParams);
}

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation &arHkaInterleavedUncompressedAnimation, const hkaSplineCompressedAnimation::TrackCompressionParams &arTrackCompressionParams, const hkaSplineCompressedAnimation::AnimationCompressionParams &arAnimationCompressionParams) : hkaAnimation(arHkaInterleavedUncompressedAnimation) {
    initialize(arHkaInterleavedUncompressedAnimation, arTrackCompressionParams, arAnimationCompressionParams);
}

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation &arHkaInterleavedUncompressedAnimation, const hkaSplineCompressedAnimation::PerTrackCompressionParams &arPerTrackCompressionParams, const hkaSplineCompressedAnimation::AnimationCompressionParams &arAnimationCompressionParams) : hkaAnimation(arHkaInterleavedUncompressedAnimation) {
    initialize(arHkaInterleavedUncompressedAnimation, arPerTrackCompressionParams, arAnimationCompressionParams);
}

void hkaSplineCompressedAnimation::write8(unsigned char aucValue, hkArray<unsigned char, hkContainerHeapAllocator> &arArray) {
    arArray.pushBack(aucValue);
}

void hkaSplineCompressedAnimation::writeAlign(int aiValue, hkArray<unsigned char, hkContainerHeapAllocator> &arArray) {
    while ((arArray.getSize() & (aiValue - 1)) != 0)
        arArray.pushBack(0);
}

void hkaSplineCompressedAnimation::writeAlignQuaternion(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization aeRotationQuantization, hkArray<unsigned char, hkContainerHeapAllocator> &arArray) {
    while ((s_writeAlignQuaternion_mask[aeRotationQuantization] & arArray.getSize()) != 0)
        arArray.pushBack(0);
}

unsigned char hkaSplineCompressedAnimation::packQuantizationTypes(hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization aeScalarQuantization, hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization aeRotationQuantization, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization aeScalarQuantization2) {
    return (aeScalarQuantization2 << 4 | aeRotationQuantization) << 2 | aeScalarQuantization;
}

unsigned char hkaSplineCompressedAnimation::packMaskAndQuantizationType(unsigned char aucValue,
                                                                        hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization aeScalarQuantization) {
    return static_cast<unsigned char>(aeScalarQuantization) + static_cast<unsigned char>(aeScalarQuantization) | aucValue;
}
