#include "havok/physics2012/collide/shape/compound/collection/extendedmeshshape/hkpextendedmeshshape.h"
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpmeshmaterial.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkpExtendedMeshShape::_getNumChildShapesInShapesSubpart(const hkpExtendedMeshShape::ShapesSubpart &arShapesSubpart) const {
    return arShapesSubpart.m_childShapes.getSize();
}

unsigned int hkpExtendedMeshShape::getCollisionFilterInfo(unsigned int auiValue) const {
    const hkpMeshMaterial *pMeshMaterial = getMeshMaterial(auiValue);
    if (pMeshMaterial)
        return pMeshMaterial->m_filterInfo;
    return m_defaultCollisionFilterInfo;
}

void hkpExtendedMeshShape::assertTrianglesSubpartValidity(const hkpExtendedMeshShape::TrianglesSubpart &arTrianglesSubpart) {}

void hkpExtendedMeshShape::assertShapesSubpartValidity(const hkpExtendedMeshShape::ShapesSubpart &arShapesSubpart) {}

void hkpExtendedMeshShape::freeTriangleSubparts() {}

void hkpExtendedMeshShape::freeShapesSubparts() {}
