#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"

extern hkClass hknpMotionCinfoClass;

const hkClass &hknpMotionCinfo::staticClass() {
    return hknpMotionCinfoClass;
}
