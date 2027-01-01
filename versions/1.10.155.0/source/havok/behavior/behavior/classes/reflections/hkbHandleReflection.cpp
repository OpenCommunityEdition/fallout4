#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"

extern hkClass hkbHandleClass;

const hkClass &hkbHandle::staticClass() {
    return hkbHandleClass;
}
