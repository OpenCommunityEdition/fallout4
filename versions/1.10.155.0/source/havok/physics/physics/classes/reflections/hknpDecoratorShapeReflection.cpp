#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"

extern hkClass hknpDecoratorShapeClass;

const hkClass &hknpDecoratorShape::staticClass() {
    return hknpDecoratorShapeClass;
}
