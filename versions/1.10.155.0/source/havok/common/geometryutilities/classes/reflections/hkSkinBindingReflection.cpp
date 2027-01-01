#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinbinding.h"

extern hkClass hkSkinBindingClass;

const hkClass &hkSkinBinding::staticClass() {
    return hkSkinBindingClass;
}
