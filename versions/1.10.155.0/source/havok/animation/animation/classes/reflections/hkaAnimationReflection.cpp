#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"

extern hkClass hkaAnimationClass;

const hkClass &hkaAnimation::staticClass() {
    return hkaAnimationClass;
}
