#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/deprecated/convexlist/hkpconvexlistshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapebuffer.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkpConvexListShape::getFirstVertex(hkVector4f &arVector4f) const {
    m_childShapes[0]->getFirstVertex(arVector4f);
}

int hkpConvexListShape::getNumCollisionSpheres() const {
    unsigned int uiValue = 0;
    for (int i = 0; i < m_childShapes.getSize(); ++i) {
        int iNumCollisionSpheres = m_childShapes[i]->getNumCollisionSpheres();
        uiValue += iNumCollisionSpheres;
    }
    return uiValue;
}

const hkSphere *hkpConvexListShape::getCollisionSpheres(hkSphere *apSphere) const {
    hkSphere *pSphere = apSphere;
    for (int i = 0; i < m_childShapes.getSize(); ++i) {
        const hkpConvexShape *pConvexShape = m_childShapes[i];
        pConvexShape->getCollisionSpheres(pSphere);
        int iNumCollisionSpheres = pConvexShape->getNumCollisionSpheres();
        pSphere = &pSphere[iNumCollisionSpheres];
    }
    return apSphere;
}

bool hkpConvexListShape::getUseCachedAabb() {
    return m_useCachedAabb;
}

int hkpConvexListShape::getNumChildShapes() const {
    return m_childShapes.getSize();
}

unsigned int hkpConvexListShape::getFirstKey() const {
    return 0;
}

unsigned int hkpConvexListShape::getNextKey(unsigned int auiValue) const {
    return static_cast<int>(auiValue + 1) < m_childShapes.getSize() ? auiValue + 1 : -1;
}

const hkpShape *hkpConvexListShape::getChildShape(unsigned int auiValue, hkpShapeBufferStorage &arShapeBufferStorage) const {
    return m_childShapes[static_cast<int>(auiValue)];
}

unsigned int hkpConvexListShape::getCollisionFilterInfo(unsigned int auiValue) const {
    return 0;
}

const hkpShapeContainer *hkpConvexListShape::getContainer() const {
    if (this)
        return this;
    return 0;
}
