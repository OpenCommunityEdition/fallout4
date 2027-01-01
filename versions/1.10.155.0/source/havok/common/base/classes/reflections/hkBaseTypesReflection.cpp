#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"

extern hkClass hkFloat16Class;

const hkClass &hkFloat16::staticClass() {
    return hkFloat16Class;
}
