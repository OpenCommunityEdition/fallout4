#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"

extern hkClass hkcdShapeTypeClass;
extern hkClass hkcdShapeDispatchTypeClass;
extern hkClass hkcdShapeInfoCodecTypeClass;
extern hkClass hkcdShapeClass;

const hkClass &hkcdShape::staticClass() {
    return hkcdShapeClass;
}

const hkClass &hkcdShapeDispatchType::staticClass() {
    return hkcdShapeDispatchTypeClass;
}

const hkClass &hkcdShapeInfoCodecType::staticClass() {
    return hkcdShapeInfoCodecTypeClass;
}

const hkClass &hkcdShapeType::staticClass() {
    return hkcdShapeTypeClass;
}
