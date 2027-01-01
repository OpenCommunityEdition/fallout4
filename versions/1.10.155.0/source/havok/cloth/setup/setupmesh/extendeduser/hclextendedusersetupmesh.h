#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/matching/hkgeometrymatchingutils.h"

class hclExtendedUserSetupMeshSection;
class hclSceneDataSetupMesh;
class hclSetupMeshSection;
class hkMatrix4f;
struct hkContainerHeapAllocator;

class hclExtendedUserSetupMesh : public hclSetupMesh {
public:
    struct Options {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Options);
        Options();
        const hclSetupMesh *m_userSetupMesh;
        const hclSceneDataSetupMesh *m_sceneDataSetupMesh;
        float m_maxDistanceForMatch;
        hkBool m_useUserSkinData;
        hkBool m_useUserNormalIds;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclExtendedUserSetupMesh);
    static hclExtendedUserSetupMesh *create(const Options &);
    virtual ~hclExtendedUserSetupMesh();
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
protected:
    hclExtendedUserSetupMesh();
    hkGeometryMatchingUtils::FullMap m_fullMap;
    const hclSetupMesh *m_userSetupMesh;
    const hclSceneDataSetupMesh *m_sceneDataSetupMesh;
    hkBool m_useUserSkinData;
    hkArray<hclExtendedUserSetupMeshSection *, hkContainerHeapAllocator> m_meshBuffers;
};
