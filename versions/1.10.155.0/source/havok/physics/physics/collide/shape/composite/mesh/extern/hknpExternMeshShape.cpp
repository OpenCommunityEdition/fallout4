#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/internal/collide/shape/composite/mesh/extern/hknpexternmeshshapeinternals.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

hknpExternMeshShape::hknpExternMeshShape(const hknpExternMeshShapeGeometry *apHknpExternMeshShapeGeometry, bool abValue, float afValue) {
    hknpExternMeshShapeData *pBuildBoundingVolume = buildBoundingVolume(apHknpExternMeshShapeGeometry, abValue, afValue, 0);
    init(apHknpExternMeshShapeGeometry, pBuildBoundingVolume);
    pBuildBoundingVolume->removeReference();
}

hknpExternMeshShape::hknpExternMeshShape(const hknpExternMeshShapeGeometry *apHknpExternMeshShapeGeometry,
                                         const hknpExternMeshShapeData *apHknpExternMeshShapeData) {
    init(apHknpExternMeshShapeGeometry, apHknpExternMeshShapeData);
}

void hknpExternMeshShape::init(const hknpExternMeshShapeGeometry *apHknpExternMeshShapeGeometry,
                               const hknpExternMeshShapeData *apHknpExternMeshShapeData) {
    m_geometry = apHknpExternMeshShapeGeometry;
    apHknpExternMeshShapeGeometry->addReference();
    m_boundingVolumeData = apHknpExternMeshShapeData;
    apHknpExternMeshShapeData->addReference();
    m_numShapeKeyBits = 0;
    int iNumTriangles = m_geometry->getNumTriangles();
    if (iNumTriangles > 0) {
        unsigned char ucNumShapeKeyBits = m_numShapeKeyBits;
        do {
            iNumTriangles >>= 1;
            ++ucNumShapeKeyBits;
        } while (iNumTriangles > 0);
        m_numShapeKeyBits = ucNumShapeKeyBits;
    }
    m_flags.orWith(1536);
}

hknpExternMeshShape::~hknpExternMeshShape() {
    if (hknpExternMeshShape::getMutationSignals())
        hknpExternMeshShape::getMutationSignals()->m_shapeDestroyed.fire();
    if (m_geometry) {
        m_geometry->removeReference();
        m_geometry = 0;
    }
    if (m_boundingVolumeData) {
        m_boundingVolumeData->removeReference();
        m_boundingVolumeData = 0;
    }
}

int hknpExternMeshShape::calcSize() const {
    return 112;
}
