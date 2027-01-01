#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/collide/filter/disablecollision/hknpdisablecollisionfilter.h"

extern hkClass hknpDisableCollisionFilterClass;

const hkClass &hknpDisableCollisionFilter::staticClass() {
    return hknpDisableCollisionFilterClass;
}
