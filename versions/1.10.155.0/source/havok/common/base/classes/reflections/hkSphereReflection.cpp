#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"

extern hkClass hkSphereClass;

const hkClass &hkSphere::staticClass() {
    return hkSphereClass;
}
