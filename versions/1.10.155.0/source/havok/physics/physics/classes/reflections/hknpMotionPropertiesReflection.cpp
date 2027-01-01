#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"

extern hkClass hknpMotionPropertiesClass;

const hkClass &hknpMotionProperties::staticClass() {
    return hknpMotionPropertiesClass;
}
