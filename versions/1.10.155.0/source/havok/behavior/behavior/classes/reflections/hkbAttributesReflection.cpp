#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern hkClass hkbRoleAttributeClass;

const hkClass &hkbRoleAttribute::staticClass() {
    return hkbRoleAttributeClass;
}
