#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/source/cloth/setup/setupmesh/named/hclnamedsetupmesh.h"

hclNamedSetupMesh::~hclNamedSetupMesh() {
    if (m_setupMesh)
        m_setupMesh->removeReference();
}

void hclNamedSetupMesh::setName(const char *apString) {
    m_name = apString;
}

void hclNamedSetupMesh::setMeshName(const char *apString) {
    m_meshName = apString;
}

void hclNamedSetupMesh::setWrappedSetupMesh(const hclSetupMesh *apHclSetupMesh) {
    if (apHclSetupMesh)
        apHclSetupMesh->addReference();
    if (m_setupMesh)
        m_setupMesh->removeReference();
    m_setupMesh = apHclSetupMesh;
}

const hclSetupMesh *hclNamedSetupMesh::getWrappedSetupMesh() const {
    return m_setupMesh;
}

void hclNamedSetupMesh::getWorldFromMeshTransform(hkMatrix4f &arMatrix4f) const {
    if (m_setupMesh)
        m_setupMesh->getWorldFromMeshTransform(arMatrix4f);
}

unsigned int hclNamedSetupMesh::getNumberOfMeshSections() const {
    if (m_setupMesh)
        return m_setupMesh->getNumberOfMeshSections();
    return 0;
}

const hclSetupMeshSection *hclNamedSetupMesh::getSetupMeshSection(unsigned int auiValue) const {
    if (m_setupMesh)
        return m_setupMesh->getSetupMeshSection(auiValue);
    return 0;
}

unsigned int hclNamedSetupMesh::getNumberOfVertexChannels() const {
    if (m_setupMesh)
        return m_setupMesh->getNumberOfVertexChannels();
    return 0;
}

int hclNamedSetupMesh::getVertexChannelIndex(const char *apString) const {
    if (m_setupMesh)
        return m_setupMesh->getVertexChannelIndex(apString);
    return -1;
}

hclSetupMesh::VertexChannelType hclNamedSetupMesh::getVertexChannelType(unsigned int auiValue) const {
    if (m_setupMesh)
        return m_setupMesh->getVertexChannelType(auiValue);
    return hclSetupMesh::HCL_VERTEX_CHANNEL_INVALID;
}

const char *hclNamedSetupMesh::getVertexChannelName(unsigned int auiValue) const {
    if (m_setupMesh)
        return m_setupMesh->getVertexChannelName(auiValue);
    return 0;
}

unsigned int hclNamedSetupMesh::getNumberOfTriangleChannels() const {
    if (m_setupMesh)
        return m_setupMesh->getNumberOfTriangleChannels();
    return 0;
}

int hclNamedSetupMesh::getTriangleChannelIndex(const char *apString) const {
    if (m_setupMesh)
        return m_setupMesh->getTriangleChannelIndex(apString);
    return 0;
}

hclSetupMesh::TriangleChannelType hclNamedSetupMesh::getTriangleChannelType(unsigned int auiValue) const {
    if (m_setupMesh)
        return m_setupMesh->getTriangleChannelType(auiValue);
    return hclSetupMesh::HCL_TRIANGLE_CHANNEL_INVALID;
}

const char *hclNamedSetupMesh::getTriangleChannelName(unsigned int auiValue) const {
    if (m_setupMesh)
        return m_setupMesh->getTriangleChannelName(auiValue);
    return 0;
}

unsigned int hclNamedSetupMesh::getNumberOfEdgeChannels() const {
    if (m_setupMesh)
        return m_setupMesh->getNumberOfEdgeChannels();
    return 0;
}

int hclNamedSetupMesh::getEdgeChannelIndex(const char *apString) const {
    if (m_setupMesh)
        return m_setupMesh->getEdgeChannelIndex(apString);
    return 0;
}

hclSetupMesh::EdgeChannelType hclNamedSetupMesh::getEdgeChannelType(unsigned int auiValue) const {
    if (m_setupMesh)
        return m_setupMesh->getEdgeChannelType(auiValue);
    return hclSetupMesh::HCL_EDGE_CHANNEL_INVALID;
}

const char *hclNamedSetupMesh::getEdgeChannelName(unsigned int auiValue) const {
    if (m_setupMesh)
        return m_setupMesh->getEdgeChannelName(auiValue);
    return 0;
}

unsigned int hclNamedSetupMesh::getNumberOfBones() const {
    if (m_setupMesh)
        return m_setupMesh->getNumberOfBones();
    return 0;
}

const char *hclNamedSetupMesh::getBoneName(unsigned int auiValue) const {
    if (m_setupMesh)
        return m_setupMesh->getBoneName(auiValue);
    return 0;
}

void hclNamedSetupMesh::getBoneFromSkinTransform(unsigned int auiValue, hkMatrix4f &arMatrix4f) const {
    if (m_setupMesh)
        m_setupMesh->getBoneFromSkinTransform(auiValue, arMatrix4f);
}
