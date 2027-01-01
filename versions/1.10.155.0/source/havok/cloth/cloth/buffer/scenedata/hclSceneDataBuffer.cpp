#include "havok/common/scenedata/graph/hkxnode.h"
#include "havok/common/scenedata/scene/hkxsceneutils.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/buffer/scenedata/hclscenedatabuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"

hclSceneDataBuffer::~hclSceneDataBuffer() {
}

hclBufferDefinition *hclSceneDataBuffer::createBufferDefinition(const hkxNode *apHkxNode, unsigned int auiValue) {
    hclBufferDefinition *pHclBufferDefinition = new hclBufferDefinition;
    hkxMesh *pMeshFromNode = hkxSceneUtils::getMeshFromNode(apHkxNode);
    pHclBufferDefinition->m_name = apHkxNode->m_name;
    pHclBufferDefinition->m_type = 5;
    pHclBufferDefinition->m_subType = static_cast<int>(auiValue);
    pHclBufferDefinition->m_numTriangles = pMeshFromNode->m_sections[static_cast<int>(auiValue)]->getNumTriangles();
    pHclBufferDefinition->m_numVertices = pMeshFromNode->m_sections[static_cast<int>(auiValue)]->m_vertexBuffer->getNumVertices();
    getSceneDataBufferLayout(apHkxNode, static_cast<int>(auiValue), pHclBufferDefinition->m_bufferLayout);
    return pHclBufferDefinition;
}
