#pragma once
#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hkaAnimationBinding;
class hkaInterleavedUncompressedAnimation;
class hkaSkeleton;
struct hkContainerHeapAllocator;

namespace hkaPredictiveCompressedAnimationUtil {

class Remapper {
public:
    Remapper(const hkaSkeleton &, const hkaAnimationBinding &, const hkaPredictiveCompressedAnimation::CompressionParams &);
    int channelFromBone(int);
    int channelFromFloat(int);
    bool isAnimatedChannel(int);
    int countChannels();
    int countBones();
    int countFloats();
    int countFrames();
    static float getTransformChannel(const hkQsTransformf &, int);
    float getStaticTolerance(int);
    float getDynamicTolerance(int);
    bool isBoneChannel(int);
    bool isRotationChannel(int);
    bool isScaleChannel(int);
    unsigned short getOutputBonePos(int);
    float frameValue(int, int);
    float referenceValue(int);
    const hkaSkeleton & m_skel;  // 0x0
    const hkaAnimationBinding & m_binding;  // 0x8
    const hkaInterleavedUncompressedAnimation & m_anim;  // 0x10
    const hkaPredictiveCompressedAnimation::CompressionParams & m_params;  // 0x18
    hkArray<int, hkContainerHeapAllocator> m_transformTrackFromBone;  // 0x20
    hkArray<int, hkContainerHeapAllocator> m_floatTrackFromSlot;  // 0x30
};

}  // namespace hkaPredictiveCompressedAnimationUtil
