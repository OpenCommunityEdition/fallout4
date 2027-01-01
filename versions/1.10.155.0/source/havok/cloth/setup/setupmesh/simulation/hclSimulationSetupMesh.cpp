#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmeshmap.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclSimulationSetupMesh::~hclSimulationSetupMesh() {
    m_originalMesh->removeReference();
    forgetMappings();
}

const hclSimulationSetupMeshMap &hclSimulationSetupMesh::getSimulationMeshMap() const {
    if (!m_mergedMeshMap)
        createMergeMap();
    return *m_mergedMeshMap;
}

const hclSetupMesh *hclSimulationSetupMesh::getOriginalMesh() const {
    return m_originalMesh;
}

const char *hclSimulationSetupMesh::getMeshName() const {
    return m_originalMesh->getMeshName();
}

unsigned int hclSimulationSetupMesh::getNumberOfMeshSections() const {
    return 1;
}

const hclSetupMeshSection *hclSimulationSetupMesh::getSetupMeshSection(unsigned int auiValue) const {
    if (this)
        return this;
    return 0;
}

unsigned int hclSimulationSetupMesh::getNumberOfVertexChannels() const {
    return m_originalMesh->getNumberOfVertexChannels();
}

int hclSimulationSetupMesh::getVertexChannelIndex(const char *apString) const {
    return m_originalMesh->getVertexChannelIndex(apString);
}

hclSetupMesh::VertexChannelType hclSimulationSetupMesh::getVertexChannelType(unsigned int auiValue) const {
    return m_originalMesh->getVertexChannelType(auiValue);
}

const char *hclSimulationSetupMesh::getVertexChannelName(unsigned int auiValue) const {
    return m_originalMesh->getVertexChannelName(auiValue);
}

unsigned int hclSimulationSetupMesh::getNumberOfTriangleChannels() const {
    return m_originalMesh->getNumberOfTriangleChannels();
}

int hclSimulationSetupMesh::getTriangleChannelIndex(const char *apString) const {
    return m_originalMesh->getTriangleChannelIndex(apString);
}

hclSetupMesh::TriangleChannelType hclSimulationSetupMesh::getTriangleChannelType(unsigned int auiValue) const {
    return m_originalMesh->getTriangleChannelType(auiValue);
}

const char *hclSimulationSetupMesh::getTriangleChannelName(unsigned int auiValue) const {
    return m_originalMesh->getTriangleChannelName(auiValue);
}

unsigned int hclSimulationSetupMesh::getNumberOfEdgeChannels() const {
    return m_originalMesh->getNumberOfEdgeChannels();
}

int hclSimulationSetupMesh::getEdgeChannelIndex(const char *apString) const {
    return m_originalMesh->getEdgeChannelIndex(apString);
}

hclSetupMesh::EdgeChannelType hclSimulationSetupMesh::getEdgeChannelType(unsigned int auiValue) const {
    return m_originalMesh->getEdgeChannelType(auiValue);
}

const char *hclSimulationSetupMesh::getEdgeChannelName(unsigned int auiValue) const {
    return m_originalMesh->getEdgeChannelName(auiValue);
}

hkBool hclSimulationSetupMesh::isSkinned() const {
    return m_originalMesh->isSkinned();
}

unsigned int hclSimulationSetupMesh::getNumberOfBones() const {
    return m_originalMesh->getNumberOfBones();
}

const char *hclSimulationSetupMesh::getBoneName(unsigned int auiValue) const {
    return m_originalMesh->getBoneName(auiValue);
}

void hclSimulationSetupMesh::getBoneFromSkinTransform(unsigned int auiValue, hkMatrix4f &arMatrix4f) const {
    m_originalMesh->getBoneFromSkinTransform(auiValue, arMatrix4f);
}

const hclSetupMesh *hclSimulationSetupMesh::getMeshInterface() const {
    return this;
}

unsigned int hclSimulationSetupMesh::getNumberOfVertices() const {
    if (!m_mergedMeshMap)
        createMergeMap();
    return m_mergedMeshMap->m_simulationToOriginalVertexIndexMap.getSize();
}

hkResult hclSimulationSetupMesh::getVertexFloatValue(unsigned int auiValue, unsigned int auiValue2, float &arValue) const {
    if (!m_mergedMeshMap)
        createMergeMap();
    if (!m_originalMeshSections)
        findMeshSections();
    if (!m_haveWorldTransforms)
        getWorldTransforms();
    return (*m_originalMeshSections)[m_mergedMeshMap->m_simulationToOriginalVertexIndexMap[static_cast<int>(auiValue2)].m_section]->getVertexFloatValue(auiValue, m_mergedMeshMap->m_simulationToOriginalVertexIndexMap[static_cast<int>(auiValue2)].m_index, arValue);
}

unsigned int hclSimulationSetupMesh::getNumberOfTriangles() const {
    if (!m_mergedMeshMap)
        createMergeMap();
    return m_mergedMeshMap->m_simulationToOriginalTriangleIndexMap.getSize();
}

unsigned int hclSimulationSetupMesh::getNumberOfBoneInfluences(unsigned int auiValue) const {
    if (!m_mergedMeshMap)
        createMergeMap();
    if (!m_originalMeshSections)
        findMeshSections();
    return (*m_originalMeshSections)[m_mergedMeshMap->m_simulationToOriginalVertexIndexMap[static_cast<int>(auiValue)].m_section]->getNumberOfBoneInfluences(m_mergedMeshMap->m_simulationToOriginalVertexIndexMap[static_cast<int>(auiValue)].m_index);
}

void hclSimulationSetupMesh::getBoneInfluence(unsigned int auiValue, unsigned int auiValue2, unsigned int &arValue, float &arValue2) const {
    if (!m_mergedMeshMap)
        createMergeMap();
    if (!m_originalMeshSections)
        findMeshSections();
    (*m_originalMeshSections)[m_mergedMeshMap->m_simulationToOriginalVertexIndexMap[static_cast<int>(auiValue)].m_section]->getBoneInfluence(m_mergedMeshMap->m_simulationToOriginalVertexIndexMap[static_cast<int>(auiValue)].m_index, auiValue2, arValue, arValue2);
}

const hclSetupMesh *hclSimulationSetupMesh::getWrappedSetupMesh() const {
    return m_originalMesh->getWrappedSetupMesh();
}
