#include "havok/cloth/setup/setupmesh/extendeduser/hclextendedusersetupmeshsection.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/setup/setupmesh/extendeduser/hclextendedusersetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/source/cloth/setup/setupmesh/scenedata/hclscenedatasetupmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclExtendedUserSetupMesh::Options::Options() {
    m_userSetupMesh = 0;
    m_sceneDataSetupMesh = 0;
    m_maxDistanceForMatch = 0.01f;
    m_useUserSkinData = false;
    m_useUserNormalIds = false;
}

const char *hclExtendedUserSetupMesh::getMeshName() const {
    return m_userSetupMesh->getMeshName();
}

void hclExtendedUserSetupMesh::getWorldFromMeshTransform(hkMatrix4f &arMatrix4f) const {
    m_userSetupMesh->getWorldFromMeshTransform(arMatrix4f);
}

unsigned int hclExtendedUserSetupMesh::getNumberOfMeshSections() const {
    return m_meshBuffers.getSize();
}

const hclSetupMeshSection *hclExtendedUserSetupMesh::getSetupMeshSection(unsigned int auiValue) const {
    if (m_meshBuffers[static_cast<int>(auiValue)])
        return m_meshBuffers[static_cast<int>(auiValue)];
    return 0;
}

unsigned int hclExtendedUserSetupMesh::getNumberOfVertexChannels() const {
    return m_sceneDataSetupMesh->getNumberOfVertexChannels();
}

int hclExtendedUserSetupMesh::getVertexChannelIndex(const char *apString) const {
    return m_sceneDataSetupMesh->getVertexChannelIndex(apString);
}

hclSetupMesh::VertexChannelType hclExtendedUserSetupMesh::getVertexChannelType(unsigned int auiValue) const {
    return m_sceneDataSetupMesh->getVertexChannelType(auiValue);
}

const char *hclExtendedUserSetupMesh::getVertexChannelName(unsigned int auiValue) const {
    return m_sceneDataSetupMesh->getVertexChannelName(auiValue);
}

unsigned int hclExtendedUserSetupMesh::getNumberOfTriangleChannels() const {
    return m_sceneDataSetupMesh->getNumberOfTriangleChannels();
}

int hclExtendedUserSetupMesh::getTriangleChannelIndex(const char *apString) const {
    return m_sceneDataSetupMesh->getTriangleChannelIndex(apString);
}

hclSetupMesh::TriangleChannelType hclExtendedUserSetupMesh::getTriangleChannelType(unsigned int auiValue) const {
    return m_sceneDataSetupMesh->getTriangleChannelType(auiValue);
}

const char *hclExtendedUserSetupMesh::getTriangleChannelName(unsigned int auiValue) const {
    return m_sceneDataSetupMesh->getTriangleChannelName(auiValue);
}

unsigned int hclExtendedUserSetupMesh::getNumberOfEdgeChannels() const {
    return m_sceneDataSetupMesh->getNumberOfEdgeChannels();
}

int hclExtendedUserSetupMesh::getEdgeChannelIndex(const char *apString) const {
    return m_sceneDataSetupMesh->getEdgeChannelIndex(apString);
}

hclSetupMesh::EdgeChannelType hclExtendedUserSetupMesh::getEdgeChannelType(unsigned int auiValue) const {
    return m_sceneDataSetupMesh->getEdgeChannelType(auiValue);
}

const char *hclExtendedUserSetupMesh::getEdgeChannelName(unsigned int auiValue) const {
    return m_sceneDataSetupMesh->getEdgeChannelName(auiValue);
}

hkBool hclExtendedUserSetupMesh::isSkinned() const {
    if (m_useUserSkinData)
        return m_userSetupMesh->isSkinned();
    return m_sceneDataSetupMesh->isSkinned();
}

unsigned int hclExtendedUserSetupMesh::getNumberOfBones() const {
    if (m_useUserSkinData)
        return m_userSetupMesh->getNumberOfBones();
    return m_sceneDataSetupMesh->getNumberOfBones();
}

const char *hclExtendedUserSetupMesh::getBoneName(unsigned int auiValue) const {
    if (m_useUserSkinData)
        return m_userSetupMesh->getBoneName(auiValue);
    return m_sceneDataSetupMesh->getBoneName(auiValue);
}
