#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"

extern hkClass hknpMotionPropertiesLibraryClass;

const hkClass &hknpMotionPropertiesLibrary::staticClass() {
    return hknpMotionPropertiesLibraryClass;
}
