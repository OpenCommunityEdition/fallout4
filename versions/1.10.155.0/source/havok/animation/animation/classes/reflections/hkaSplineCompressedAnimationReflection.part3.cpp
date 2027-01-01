#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142af9440
// `dynamic initializer for 'hkaSplineCompressedAnimationTrackCompressionParamsClass''   hkasplinecompressedanimationreflection.cpp:97
namespace f4m_142af9450 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hkaSplineCompressedAnimationTrackCompressionParamsClass_f;
extern const HkClassEnum hkaSplineCompressedAnimationTrackCompressionParamsEnums[];
extern const HkClassMember hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_f[];

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkaSplineCompressedAnimationTrackCompressionParamsClass()
{
    hkClass_ctor(&hkaSplineCompressedAnimationTrackCompressionParamsClass_f, "hkaSplineCompressedAnimationTrackCompressionParams", 0, 0x1c,
                  0, 0, hkaSplineCompressedAnimationTrackCompressionParamsEnums, 2, hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_f, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142af9450
