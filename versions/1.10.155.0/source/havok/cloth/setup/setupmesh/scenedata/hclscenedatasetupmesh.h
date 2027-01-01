#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hclSceneDataSetupMeshSection;
class hclSetupMeshSection;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkxMesh;
class hkxNode;
class hkxSkinBinding;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclSceneDataSetupMesh : public hclSetupMesh {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclSceneDataSetupMesh);
    static const hkClass &staticClass();
    hclSceneDataSetupMesh(hkFinishLoadedObjectFlag flag) :
        hclSetupMesh(flag),
        m_vertexChannels(flag),
        m_triangleChannels(flag),
        m_edgeChannels(flag),
        m_meshBufferInterfaces(flag) {
    }
    hclSceneDataSetupMesh(const hkxNode *, const hkMatrix4f &);
    virtual ~hclSceneDataSetupMesh();
    virtual const char *getMeshName() const;
    virtual void getWorldFromMeshTransform(hkMatrix4f &) const;
    virtual unsigned int getNumberOfMeshSections() const;
    virtual const hclSetupMeshSection *getSetupMeshSection(unsigned int) const;
    virtual unsigned int getNumberOfVertexChannels() const;
    virtual hclSetupMesh::VertexChannelType getVertexChannelType(unsigned int) const;
    virtual const char *getVertexChannelName(unsigned int) const;
    virtual unsigned int getNumberOfTriangleChannels() const;
    virtual hclSetupMesh::TriangleChannelType getTriangleChannelType(unsigned int) const;
    virtual const char *getTriangleChannelName(unsigned int) const;
    virtual unsigned int getNumberOfEdgeChannels() const;
    virtual hclSetupMesh::EdgeChannelType getEdgeChannelType(unsigned int) const;
    virtual const char *getEdgeChannelName(unsigned int) const;
    virtual hkBool isSkinned() const;
    virtual unsigned int getNumberOfBones() const;
    virtual const char *getBoneName(unsigned int) const;
    virtual void getBoneFromSkinTransform(unsigned int, hkMatrix4f &) const;
    static const hkInternalClassMember Members[];
protected:
    const hkxNode *m_node;
    hkMatrix4f m_worldFromMesh;
    const hkxMesh *m_mesh;
    const hkxSkinBinding *m_skinBinding;
    hkArray<unsigned int, hkContainerHeapAllocator> m_vertexChannels;
    hkArray<unsigned int, hkContainerHeapAllocator> m_triangleChannels;
    hkArray<unsigned int, hkContainerHeapAllocator> m_edgeChannels;
    hkArray<hclSceneDataSetupMeshSection *, hkContainerHeapAllocator> m_meshBufferInterfaces;
};
