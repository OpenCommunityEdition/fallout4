#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/collide/filter/group/hknpgroupcollisionfilter.h"

extern hkClass hknpGroupCollisionFilterClass;

const hkClass &hknpGroupCollisionFilter::staticClass() {
    return hknpGroupCollisionFilterClass;
}
