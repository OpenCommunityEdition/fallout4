#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxanimatedfloat.h"

extern hkClass hkxAnimatedFloatClass;

const hkClass &hkxAnimatedFloat::staticClass() {
    return hkxAnimatedFloatClass;
}
