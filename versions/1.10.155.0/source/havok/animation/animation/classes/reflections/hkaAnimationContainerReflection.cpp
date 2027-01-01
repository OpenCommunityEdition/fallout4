#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/hkaanimationcontainer.h"

extern hkClass hkaAnimationContainerClass;

const hkClass &hkaAnimationContainer::staticClass() {
    return hkaAnimationContainerClass;
}
