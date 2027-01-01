#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"

extern hkClass hkxAttributeClass;

const hkClass &hkxAttribute::staticClass() {
    return hkxAttributeClass;
}
