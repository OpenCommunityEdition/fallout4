#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"

extern hkClass hknpMotionClass;

const hkClass &hknpMotion::staticClass() {
    return hknpMotionClass;
}
