#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"

extern hkClass hkClassEnumItemClass;
extern hkClass hkClassEnumClass;

const hkClass &hkClassEnum::Item::staticClass() {
    return hkClassEnumItemClass;
}

const hkClass &hkClassEnum::staticClass() {
    return hkClassEnumClass;
}
