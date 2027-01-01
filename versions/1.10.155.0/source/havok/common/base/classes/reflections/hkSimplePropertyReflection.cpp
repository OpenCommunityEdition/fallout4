#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"

extern hkClass hkSimplePropertyClass;
extern hkClass hkSimplePropertyValueClass;

const hkClass &hkSimpleProperty::staticClass() {
    return hkSimplePropertyClass;
}

const hkClass &hkSimplePropertyValue::staticClass() {
    return hkSimplePropertyValueClass;
}
