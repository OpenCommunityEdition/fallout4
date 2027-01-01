#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkaSplineCompressedAnimationClass;
extern hkClass hkaSplineCompressedAnimationTrackCompressionParamsClass;
extern hkClass hkaSplineCompressedAnimationAnimationCompressionParamsClass;

const hkClass &hkaSplineCompressedAnimation::TrackCompressionParams::staticClass() {
    return hkaSplineCompressedAnimationTrackCompressionParamsClass;
}

const hkClass &hkaSplineCompressedAnimation::AnimationCompressionParams::staticClass() {
    return hkaSplineCompressedAnimationAnimationCompressionParamsClass;
}

const hkClass &hkaSplineCompressedAnimation::staticClass() {
    return hkaSplineCompressedAnimationClass;
}
