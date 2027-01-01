#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/animation/quantized/hkaquantizedanimation.h"

extern hkClass hkaQuantizedAnimationClass;
extern hkClass hkaQuantizedAnimationTrackCompressionParamsClass;

const hkClass &hkaQuantizedAnimation::TrackCompressionParams::staticClass() {
    return hkaQuantizedAnimationTrackCompressionParamsClass;
}

const hkClass &hkaQuantizedAnimation::staticClass() {
    return hkaQuantizedAnimationClass;
}
