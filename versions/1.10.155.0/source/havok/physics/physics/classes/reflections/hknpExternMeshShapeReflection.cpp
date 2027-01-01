#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"

extern hkClass hknpExternMeshShapeGeometryClass;
extern hkClass hknpExternMeshShapeClass;

const hkClass &hknpExternMeshShape::staticClass() {
    return hknpExternMeshShapeClass;
}

const hkClass &hknpExternMeshShapeGeometry::staticClass() {
    return hknpExternMeshShapeGeometryClass;
}
