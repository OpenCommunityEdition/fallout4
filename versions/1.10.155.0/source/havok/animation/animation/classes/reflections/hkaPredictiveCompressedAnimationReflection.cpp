#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkaPredictiveCompressedAnimationClass;
extern hkClass hkaPredictiveCompressedAnimationTrackCompressionParamsClass;

const hkClass &hkaPredictiveCompressedAnimation::TrackCompressionParams::staticClass() {
    return hkaPredictiveCompressedAnimationTrackCompressionParamsClass;
}

const hkClass &hkaPredictiveCompressedAnimation::staticClass() {
    return hkaPredictiveCompressedAnimationClass;
}
