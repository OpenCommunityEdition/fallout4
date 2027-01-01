#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimationctor.local.h"
#include "havok/source/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
