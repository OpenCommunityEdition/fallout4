#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/collide/filter/pair/hknppaircollisionfilter.h"

extern hkClass hknpPairCollisionFilterClass;
extern hkClass hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass;

const hkClass &hknpPairCollisionFilter::MapPairFilterKeyOverrideType::staticClass() {
    return hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass;
}

const hkClass &hknpPairCollisionFilter::staticClass() {
    return hknpPairCollisionFilterClass;
}
