#include "havok/cloth/setup/setupmesh/storage/hclstoragesetupmesh.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

unsigned int hclStorageSetupMesh::getNumberOfMeshSections() const {
    return m_sections.getSize();
}

const hkArray<hclStorageSetupMesh::VertexChannel, hkContainerHeapAllocator> &hclStorageSetupMesh::getVertexChannels() const {
    return m_vertexChannels;
}

unsigned int hclStorageSetupMesh::getNumberOfVertexChannels() const {
    return m_vertexChannels.getSize();
}

const hkArray<hclStorageSetupMesh::EdgeChannel, hkContainerHeapAllocator> &hclStorageSetupMesh::getEdgeChannels() const {
    return m_edgeChannels;
}

unsigned int hclStorageSetupMesh::getNumberOfEdgeChannels() const {
    return m_edgeChannels.getSize();
}

const hkArray<hclStorageSetupMesh::TriangleChannel, hkContainerHeapAllocator> &hclStorageSetupMesh::getTriangleChannels() const {
    return m_triangleChannels;
}

unsigned int hclStorageSetupMesh::getNumberOfTriangleChannels() const {
    return m_triangleChannels.getSize();
}

hkBool hclStorageSetupMesh::isSkinned() const {
    return m_isSkinned;
}

unsigned int hclStorageSetupMesh::getNumberOfBones() const {
    return m_bones.getSize();
}
