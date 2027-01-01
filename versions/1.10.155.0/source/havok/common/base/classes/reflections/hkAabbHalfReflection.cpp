#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/geometry/aabb/hkaabbhalf.h"

extern hkClass hkAabbHalfClass;

const hkClass &hkAabbHalf::staticClass() {
    return hkAabbHalfClass;
}
