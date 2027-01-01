#include "havok/animation/animation/animation/lossless/hkalosslessanimation.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkaLosslessCompressedAnimationClass;

const hkClass &hkaLosslessCompressedAnimation::staticClass() {
    return hkaLosslessCompressedAnimationClass;
}
