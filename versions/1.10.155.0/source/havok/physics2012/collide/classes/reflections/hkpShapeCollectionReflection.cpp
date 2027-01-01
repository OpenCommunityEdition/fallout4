#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"

extern hkClass hkpShapeCollectionClass;

const hkClass &hkpShapeCollection::staticClass() {
    return hkpShapeCollectionClass;
}
