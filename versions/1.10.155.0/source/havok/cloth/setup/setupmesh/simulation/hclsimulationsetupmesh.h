#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmeshmap.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMemoryAllocator;
class hkVector4f;
struct hclSimulationSetupMeshMap;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hclSimulationSetupMesh : public hclSetupMesh, public hclSetupMeshSection {
public:
    typedef hkArray<const hclSetupMeshSection *, hkContainerHeapAllocator> SetupMeshSectionArray;
    HK_DECLARE_CLASS_ALLOCATOR(hclSimulationSetupMesh);
    static const hkClass &staticClass();
    hclSimulationSetupMesh(hkFinishLoadedObjectFlag flag) : hclSetupMesh(flag), hclSetupMeshSection(flag), m_mergeOptions(flag) {}
    hclSimulationSetupMesh(const hclSetupMesh *, const hclSimulationSetupMeshMapOptions &);
    hclSimulationSetupMesh(const hclSetupMesh *, const hclSimulationSetupMeshMap &);
    virtual ~hclSimulationSetupMesh();
    const hclSimulationSetupMeshMap &getSimulationMeshMap() const;
    const hclSetupMesh *getOriginalMesh() const;
    void forgetMappings() const;
    virtual const char *getMeshName() const;
    virtual void getWorldFromMeshTransform(hkMatrix4f &) const;
    virtual unsigned int getNumberOfMeshSections() const;
    virtual const hclSetupMeshSection *getSetupMeshSection(unsigned int) const;
    virtual unsigned int getNumberOfVertexChannels() const;
    virtual int getVertexChannelIndex(const char *) const;
    virtual hclSetupMesh::VertexChannelType getVertexChannelType(unsigned int) const;
    virtual const char *getVertexChannelName(unsigned int) const;
    virtual unsigned int getNumberOfTriangleChannels() const;
    virtual int getTriangleChannelIndex(const char *) const;
    virtual hclSetupMesh::TriangleChannelType getTriangleChannelType(unsigned int) const;
    virtual const char *getTriangleChannelName(unsigned int) const;
    virtual unsigned int getNumberOfEdgeChannels() const;
    virtual int getEdgeChannelIndex(const char *) const;
    virtual hclSetupMesh::EdgeChannelType getEdgeChannelType(unsigned int) const;
    virtual const char *getEdgeChannelName(unsigned int) const;
    virtual hkBool isSkinned() const;
    virtual unsigned int getNumberOfBones() const;
    virtual const char *getBoneName(unsigned int) const;
    virtual void getBoneFromSkinTransform(unsigned int, hkMatrix4f &) const;
    virtual void setWrappedSetupMesh(const hclSetupMesh *);
    virtual const hclSetupMesh *getWrappedSetupMesh() const;
    virtual const hclSetupMesh *getMeshInterface() const;
    virtual hkBool hasNormals() const;
    virtual hkBool hasTangents() const;
    virtual hkBool hasBiTangents() const;
    virtual unsigned int getNumberOfVertices() const;
    virtual hkResult getVertexPosition(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexNormal(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexTangent(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexBiTangent(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexFloatValue(unsigned int, unsigned int, float &) const;
    virtual hkResult getVertexFloatArray(unsigned int, hkArrayBase<float> &, hkMemoryAllocator &) const;
    virtual hkResult getVertexSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual unsigned int getNumberOfTriangles() const;
    virtual hkResult getTriangle(unsigned int, hclSetupMeshSection::Triangle &) const;
    virtual hkResult getTriangleSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual hkResult getEdgeSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual unsigned int getNumberOfBoneInfluences(unsigned int) const;
    virtual void getBoneInfluence(unsigned int, unsigned int, unsigned int &, float &) const;
    virtual hkResult getVertexNormalIDs(hkArray<unsigned short, hkContainerHeapAllocator> &) const;
protected:
    void findMeshSections() const;
    void createMergeMap() const;
    void getWorldTransforms() const;
public:
    static const hkInternalClassMember Members[];
protected:
    const hclSetupMesh *m_originalMesh;
    hclSimulationSetupMeshMapOptions m_mergeOptions;
    hclSimulationSetupMeshMap *m_mergedMeshMap;
    hkMatrix4f m_worldFromOriginalMesh;
    hkMatrix4f m_worldFromOriginalMeshInvTranspose;
    hkArray<const hclSetupMeshSection *, hkContainerHeapAllocator> *m_originalMeshSections;
    hkBool m_haveWorldTransforms;
};
