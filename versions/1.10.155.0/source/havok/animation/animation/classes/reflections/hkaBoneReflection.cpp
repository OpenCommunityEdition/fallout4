#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/rig/hkabone.h"

extern hkClass hkaBoneClass;

const hkClass &hkaBone::staticClass() {
    return hkaBoneClass;
}
