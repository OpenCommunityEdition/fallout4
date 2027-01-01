#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"

extern hkClass hkaAnimationBindingClass;

const hkClass &hkaAnimationBinding::staticClass() {
    return hkaAnimationBindingClass;
}
