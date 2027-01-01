#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/skin/hkxskinbinding.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/source/cloth/setup/setupmesh/scenedata/hclscenedatasetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/scenedata/hclscenedatasetupmeshsection.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"

unsigned int hclSceneDataSetupMesh::getNumberOfMeshSections() const {
    return m_mesh->m_sections.getSize();
}

const hclSetupMeshSection *hclSceneDataSetupMesh::getSetupMeshSection(unsigned int auiValue) const {
    if (m_meshBufferInterfaces[static_cast<int>(auiValue)])
        return m_meshBufferInterfaces[static_cast<int>(auiValue)];
    return 0;
}

unsigned int hclSceneDataSetupMesh::getNumberOfVertexChannels() const {
    return m_vertexChannels.getSize();
}

unsigned int hclSceneDataSetupMesh::getNumberOfTriangleChannels() const {
    return m_triangleChannels.getSize();
}

unsigned int hclSceneDataSetupMesh::getNumberOfEdgeChannels() const {
    return m_edgeChannels.getSize();
}

hkBool hclSceneDataSetupMesh::isSkinned() const {
    return hkBool(m_skinBinding != 0);
}

unsigned int hclSceneDataSetupMesh::getNumberOfBones() const {
    return m_skinBinding->m_nodeNames.getSize();
}
