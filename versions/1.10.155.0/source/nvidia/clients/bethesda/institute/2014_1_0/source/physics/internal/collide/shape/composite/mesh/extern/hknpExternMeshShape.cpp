#include "havok/physics/internal/collide/shape/composite/mesh/extern/hknpexternmeshshapeinternals.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

hknpShapeSignals *hknpExternMeshShape::getMutationSignals() {
    if (m_boundingVolumeData->m_buildContext)
        return &m_boundingVolumeData->m_buildContext->m_signals;
    return 0;
}
