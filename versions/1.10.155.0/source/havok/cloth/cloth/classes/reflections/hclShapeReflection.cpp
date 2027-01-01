#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"

extern hkClass hclShapeClass;

const hkClass &hclShape::staticClass() {
    return hclShapeClass;
}
