#include "havok/cloth/setup/setupmesh/storage/hclstoragesetupmeshsection.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hclSetupMesh *hclStorageSetupMeshSection::getMeshInterface() const {
    return m_parentSetupMesh;
}

hkBool hclStorageSetupMeshSection::hasNormals() const {
    return hkBool(m_normals.getSize() > 0);
}

hkBool hclStorageSetupMeshSection::hasTangents() const {
    return hkBool(m_tangents.getSize() > 0);
}

hkBool hclStorageSetupMeshSection::hasBiTangents() const {
    return hkBool(m_bitangents.getSize() > 0);
}

unsigned int hclStorageSetupMeshSection::getNumberOfVertices() const {
    return m_vertices.getSize();
}

unsigned int hclStorageSetupMeshSection::getNumberOfTriangles() const {
    return m_triangles.getSize();
}
