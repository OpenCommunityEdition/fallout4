#include "havok/animation/animation/animation/referencepose/hkareferenceposeanimation.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkaReferencePoseAnimationClass;

const hkClass &hkaReferencePoseAnimation::staticClass() {
    return hkaReferencePoseAnimationClass;
}
