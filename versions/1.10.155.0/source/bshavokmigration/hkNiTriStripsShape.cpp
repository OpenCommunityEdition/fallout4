#include "bshavokmigration/hknitristripsshape.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"

hkNiTriStripsShape::~hkNiTriStripsShape() {
}

hkcdShapeType::ShapeTypeEnum hkNiTriStripsShape::getType() const {
    return hkcdShapeType::TRIANGLE_COLLECTION;
}

unsigned int hkNiTriStripsShape::getFirstKey() const {
    return 0;
}
