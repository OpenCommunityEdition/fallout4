#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/source/cloth/setup/setupmesh/scenedata/hclscenedatasetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/scenedata/hclscenedatasetupmeshsection.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

hclSceneDataSetupMeshSection::~hclSceneDataSetupMeshSection() {
}

const hclSetupMesh *hclSceneDataSetupMeshSection::getMeshInterface() const {
    return m_setupMesh;
}

unsigned int hclSceneDataSetupMeshSection::getNumberOfVertices() const {
    return m_meshSection->m_vertexBuffer->getNumVertices();
}

hkResult hclSceneDataSetupMeshSection::getVertexPosition(unsigned int auiValue, hkVector4f &arVector4f) const {
    return _getVertexVector(hkxVertexDescription::HKX_DU_POSITION, auiValue, arVector4f);
}

hkResult hclSceneDataSetupMeshSection::getVertexNormal(unsigned int auiValue, hkVector4f &arVector4f) const {
    return _getVertexVector(hkxVertexDescription::HKX_DU_NORMAL, auiValue, arVector4f);
}

hkResult hclSceneDataSetupMeshSection::getVertexTangent(unsigned int auiValue, hkVector4f &arVector4f) const {
    return _getVertexVector(hkxVertexDescription::HKX_DU_TANGENT, auiValue, arVector4f);
}

hkResult hclSceneDataSetupMeshSection::getVertexBiTangent(unsigned int auiValue, hkVector4f &arVector4f) const {
    return _getVertexVector(hkxVertexDescription::HKX_DU_BINORMAL, auiValue, arVector4f);
}

unsigned int hclSceneDataSetupMeshSection::getNumberOfTriangles() const {
    return m_meshSection->getNumTriangles();
}

hkResult hclSceneDataSetupMeshSection::getTriangle(unsigned int auiValue, hclSetupMeshSection::Triangle &arTriangle) const {
    m_meshSection->getTriangleIndices(auiValue, *arTriangle.m_indices, arTriangle.m_indices[1], arTriangle.m_indices[2]);
    return hkResult(HK_SUCCESS);
}

unsigned int hclSceneDataSetupMeshSection::getNumberOfBoneInfluences(unsigned int auiValue) const {
    return m_skinnedSection ? 4 : 0;
}
