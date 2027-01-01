#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimationctor.local.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

namespace hkaPredictiveCompressedAnimationUtil {

int Remapper::channelFromBone(int aiValue) {
    return aiValue * 9;
}

int Remapper::channelFromFloat(int aiValue) {
    return m_skel.m_bones.getSize() + (aiValue + m_skel.m_bones.getSize() * 8);
}

int Remapper::countChannels() {
    return m_skel.m_bones.getSize() * 9 + m_skel.m_floatSlots.getSize();
}

int Remapper::countBones() {
    return m_skel.m_bones.getSize();
}

int Remapper::countFloats() {
    return m_skel.m_floatSlots.getSize();
}

int Remapper::countFrames() {
    return m_anim.getNumOriginalFrames();
}

bool Remapper::isBoneChannel(int aiValue) {
    return aiValue < m_skel.m_bones.getSize() * 9;
}

}  // namespace hkaPredictiveCompressedAnimationUtil

hkaPredictiveCompressedAnimation::hkaPredictiveCompressedAnimation(const hkaAnimationBinding &apArg2,
    const hkaSkeleton &apArg3) : hkaAnimation(*apArg2.m_animation.val()) {
    CompressionParams kCompressionParams;
    build(apArg2, apArg3, kCompressionParams);
}

hkaPredictiveCompressedAnimation::hkaPredictiveCompressedAnimation(const hkaAnimationBinding &arHkaAnimationBinding,
                                                                   const hkaSkeleton &arHkaSkeleton,
                                                                   const hkaPredictiveCompressedAnimation::CompressionParams &arCompressionParams) : hkaAnimation(*arHkaAnimationBinding.m_animation) {
    build(arHkaAnimationBinding, arHkaSkeleton, arCompressionParams);
}

void hkaPredictiveCompressedAnimation::addArray(const hkArrayBase<unsigned short> &arArrayBase,
                                                hkaPredictiveCompressedAnimation::IntArrayID aeIntArrayID) {
    m_intArrayOffsets[aeIntArrayID] = m_intData.getSize();
    m_intData._append(hkContainerHeapAllocator::s_alloc, &arArrayBase[0], arArrayBase.getSize());
}

void hkaPredictiveCompressedAnimation::addArray(const hkArrayBase<float> &arArrayBase,
                                                hkaPredictiveCompressedAnimation::FloatArrayID aeFloatArrayID) {
    m_floatArrayOffsets[aeFloatArrayID] = m_floatData.getSize();
    m_floatData._append(hkContainerHeapAllocator::s_alloc, &arArrayBase[0], arArrayBase.getSize());
}
