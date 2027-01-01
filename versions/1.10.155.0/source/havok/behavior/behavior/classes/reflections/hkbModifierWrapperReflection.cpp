#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/modifier/wrapper/hkbmodifierwrapper.h"

extern hkClass hkbModifierWrapperClass;

const hkClass &hkbModifierWrapper::staticClass() {
    return hkbModifierWrapperClass;
}
