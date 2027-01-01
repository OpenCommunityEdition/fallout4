#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkcustomattributes.h"

extern hkClass hkCustomAttributesClass;
extern hkClass hkCustomAttributesAttributeClass;

const hkClass &hkCustomAttributes::Attribute::staticClass() {
    return hkCustomAttributesAttributeClass;
}

const hkClass &hkCustomAttributes::staticClass() {
    return hkCustomAttributesClass;
}
