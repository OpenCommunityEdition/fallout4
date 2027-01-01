#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpdefaultexternmeshshapegeometry.h"

extern hkClass hknpDefaultExternMeshShapeGeometryClass;

const hkClass &hknpDefaultExternMeshShapeGeometry::staticClass() {
    return hknpDefaultExternMeshShapeGeometryClass;
}
