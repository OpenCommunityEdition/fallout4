#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf3b0
// finishLoadedObjecthkaSplineCompressedAnimation   hkasplinecompressedanimationreflection.cpp:214
namespace f4m_141ddf3c0 {
extern void* DAT_142e46528[]; // ??_7hkaSplineCompressedAnimation@@6B@

// src: RTTI (hkaSplineCompressedAnimation, finished in place after loading)
struct hkaSplineCompressedAnimation_141ddf3c0
{
    void** vtable;
};

void hkaSplineCompressedAnimation_handleEndian(hkaSplineCompressedAnimation_141ddf3c0* animation, int32_t flag); // finishes the base

void finishLoadedObjecthkaSplineCompressedAnimation_f(hkaSplineCompressedAnimation_141ddf3c0* animation, int32_t flag)
{
    if (animation)
    {
        animation->vtable = DAT_142e46528;
        if (flag)
            hkaSplineCompressedAnimation_handleEndian(animation, flag);
    }
}
}   // namespace f4m_141ddf3c0

// @f4 0x141ddf430
// hkaSplineCompressedAnimation::hkaSplineCompressedAnimation   hkasplinecompressedanimation.h:190
namespace f4m_141ddf440 {
uint64_t hkaSplineCompressedAnimation_handleEndian();

extern unsigned char DAT_142e46528[];

uint64_t hkaSplineCompressedAnimation_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e46528);
    if (static_cast<uint32_t>(arg2) == 0) {
        return arg1;
    }
    hkaSplineCompressedAnimation_handleEndian();
    return arg1;
}
}   // namespace f4m_141ddf440

// @f4 0x142af9510
// `dynamic initializer for 'hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members''   hkasplinecompressedanimationreflection.cpp:78
namespace f4m_142af9520 {
extern void* hkaSplineCompressedAnimationTrackCompressionParamsRotationQuantizationEnum;
extern void* hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
extern void* DAT_143855ce0;
extern void* DAT_143855d08;
extern void* DAT_143855d30;
extern void* DAT_143855d58;

void* init_hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members()
{
    DAT_143855ce0 = hkaSplineCompressedAnimationTrackCompressionParamsRotationQuantizationEnum;
    DAT_143855d08 = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    DAT_143855d30 = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    DAT_143855d58 = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    return hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
}
}   // namespace f4m_142af9520
