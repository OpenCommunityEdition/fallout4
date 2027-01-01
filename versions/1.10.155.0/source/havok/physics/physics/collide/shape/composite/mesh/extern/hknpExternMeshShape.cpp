#include "havok/physics/internal/collide/shape/composite/mesh/extern/hknpexternmeshshapeinternals.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"

hknpExternMeshShape::hknpExternMeshShape(const hknpExternMeshShapeGeometry *apHknpExternMeshShapeGeometry,
                                         const hknpExternMeshShapeData *apHknpExternMeshShapeData) {
    init(apHknpExternMeshShapeGeometry, apHknpExternMeshShapeData);
}

int hknpExternMeshShape::calcSize() const {
    return 112;
}
