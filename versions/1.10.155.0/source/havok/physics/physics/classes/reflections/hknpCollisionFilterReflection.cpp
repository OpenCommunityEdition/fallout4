#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"

extern hkClass hknpCollisionFilterClass;

const hkClass &hknpCollisionFilter::staticClass() {
    return hknpCollisionFilterClass;
}
