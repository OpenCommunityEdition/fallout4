#include "havok/cloth/cloth/collide/shape/convexheightfield/hclconvexheightfieldshape.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclConvexHeightFieldShapeClass;

const hkClass &hclConvexHeightFieldShape::staticClass() {
    return hclConvexHeightFieldShapeClass;
}
