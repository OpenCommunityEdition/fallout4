#include "havok/common/base/container/string/hkstringobject.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkStringObjectClass;

const hkClass &hkStringObject::staticClass() {
    return hkStringObjectClass;
}
