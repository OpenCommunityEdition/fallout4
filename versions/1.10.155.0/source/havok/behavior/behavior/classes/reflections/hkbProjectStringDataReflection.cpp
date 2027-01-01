#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"

extern hkClass hkbProjectStringDataClass;

const hkClass &hkbProjectStringData::staticClass() {
    return hkbProjectStringDataClass;
}
