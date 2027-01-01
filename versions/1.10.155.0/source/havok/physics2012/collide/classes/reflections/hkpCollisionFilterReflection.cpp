#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics2012/collide/filter/hkpcollisionfilter.h"

extern hkClass hkpCollisionFilterClass;

const hkClass &hkpCollisionFilter::staticClass() {
    return hkpCollisionFilterClass;
}
