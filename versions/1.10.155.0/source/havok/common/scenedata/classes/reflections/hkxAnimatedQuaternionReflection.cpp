#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxanimatedquaternion.h"

extern hkClass hkxAnimatedQuaternionClass;

const hkClass &hkxAnimatedQuaternion::staticClass() {
    return hkxAnimatedQuaternionClass;
}
