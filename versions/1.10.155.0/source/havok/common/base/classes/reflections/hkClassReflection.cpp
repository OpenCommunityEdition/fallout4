#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkClassClass;

const hkClass &hkClass::staticClass() {
    return hkClassClass;
}
