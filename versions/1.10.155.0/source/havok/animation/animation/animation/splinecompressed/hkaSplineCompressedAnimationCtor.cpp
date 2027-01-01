#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/animation/internal/compression/signedquaternion/hkasignedquaternion.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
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

void hkaSplineCompressedAnimation::initialize(const hkaInterleavedUncompressedAnimation &raw,
    const hkaSplineCompressedAnimation::TrackCompressionParams &trackParams,
    const hkaSplineCompressedAnimation::AnimationCompressionParams &animationParams) {
    PerTrackCompressionParams ptcp;
    ptcp.m_parameterPalette.pushBack(trackParams);
    ptcp.m_trackIndexToPaletteIndex.setSize(raw.m_numberOfTransformTracks);
    ptcp.m_floatTrackIndexToPaletteIndex.setSize(raw.m_numberOfFloatTracks);
    for (int i = 0; i < raw.m_numberOfTransformTracks; ++i)
        ptcp.m_trackIndexToPaletteIndex[i] = 0;
    for (int j = 0; j < raw.m_numberOfFloatTracks; ++j)
        ptcp.m_floatTrackIndexToPaletteIndex[j] = 0;
    initialize(raw, ptcp, animationParams);
}

void hkaSplineCompressedAnimation::write8(unsigned char aucValue, hkArray<unsigned char, hkContainerHeapAllocator> &arArray) {
    arArray.pushBack(aucValue);
}

void hkaSplineCompressedAnimation::writeZeros(int n, hkArray<unsigned char, hkContainerHeapAllocator> &dataInOut) {
    for (int i = 0; i < n; ++i)
        dataInOut.pushBack(0);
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

void hkaSplineCompressedAnimation::packQuaternion(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization kind,
    const hkQuaternionf *a, unsigned char *b) {
    switch (kind) {
    case TrackCompressionParams::POLAR32:
        hkaSignedQuaternion::packSignedQuaternion32(a, b);
        break;
    case TrackCompressionParams::THREECOMP40:
        hkaSignedQuaternion::packSignedQuaternion40(a, b);
        break;
    case TrackCompressionParams::THREECOMP48:
        hkaSignedQuaternion::packSignedQuaternion48(a, b);
        break;
    case TrackCompressionParams::THREECOMP24:
        hkaSignedQuaternion::packSignedQuaternion24(a, b);
        break;
    case TrackCompressionParams::STRAIGHT16:
        hkaSignedQuaternion::packSignedQuaternion16(a, b);
        break;
    case TrackCompressionParams::UNCOMPRESSED:
        hkaSignedQuaternion::packSignedQuaternion128(a, b);
        break;
    }
}

void hkaSplineCompressedAnimation::Linspace(int m, hkArray<float, hkContainerHeapAllocator> &ub, float a, float b) {
    ub[0] = a;
    ub[m] = b;
    for (int i = 1; i < m; ++i)
        ub[i] = a + i * (1.0f / m) * (b - a);
}
