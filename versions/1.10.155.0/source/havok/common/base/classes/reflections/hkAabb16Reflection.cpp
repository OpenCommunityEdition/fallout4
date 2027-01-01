#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"

extern hkClass hkAabb16Class;

const hkClass &hkAabb16::staticClass() {
    return hkAabb16Class;
}
