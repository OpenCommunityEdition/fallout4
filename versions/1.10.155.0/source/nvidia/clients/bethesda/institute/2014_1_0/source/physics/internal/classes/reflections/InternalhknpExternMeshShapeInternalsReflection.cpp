#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/internal/collide/shape/composite/mesh/extern/hknpexternmeshshapeinternals.h"

extern hkClass hknpExternMeshShapeDataClass;

const hkClass &hknpExternMeshShapeData::staticClass() {
    return hknpExternMeshShapeDataClass;
}
