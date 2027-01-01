#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxattributegroup.h"

extern hkClass hkxAttributeGroupClass;

const hkClass &hkxAttributeGroup::staticClass() {
    return hkxAttributeGroupClass;
}
