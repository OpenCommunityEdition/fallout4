#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/uuid/hkuuid.h"

extern hkClass hkUuidClass;

const hkClass &hkUuid::staticClass() {
    return hkUuidClass;
}
