#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

extern hkClass hknpStaticCompoundShapeClass;

const hkClass &hknpStaticCompoundShape::staticClass() {
    return hknpStaticCompoundShapeClass;
}
