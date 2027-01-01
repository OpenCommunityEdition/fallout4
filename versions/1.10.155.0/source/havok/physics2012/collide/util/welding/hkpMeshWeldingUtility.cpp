#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/util/welding/hkpmeshweldingutility.local.h"

hkBool operator<(const hkEntry &a, const hkEntry &b) {
    return hkBool(a.m_value < b.m_value);
}
