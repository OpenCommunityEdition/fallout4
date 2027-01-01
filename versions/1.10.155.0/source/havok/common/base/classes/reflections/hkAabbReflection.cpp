#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

extern hkClass hkAabbClass;
extern hkClass hkAabbUint32Class;

const hkClass &hkAabb::staticClass() {
    return hkAabbClass;
}

const hkClass &hkAabbUint32::staticClass() {
    return hkAabbUint32Class;
}
