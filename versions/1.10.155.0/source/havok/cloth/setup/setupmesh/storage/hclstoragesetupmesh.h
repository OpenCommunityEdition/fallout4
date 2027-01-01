#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclStorageSetupMeshSection;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkStorageStringMap;

class hclStorageSetupMesh : public hclSetupMesh {
public:
    struct VertexChannel {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexChannel);
        static const hkClass &staticClass();
        VertexChannel(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        VertexChannel(const char *, hclSetupMesh::VertexChannelType);
        VertexChannel();
        static const hkInternalClassMember Members[];
        hkStringPtr m_name;
        hkEnum<hclSetupMesh::VertexChannelType, unsigned int> m_type;
    };
    struct EdgeChannel {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(EdgeChannel);
        static const hkClass &staticClass();
        EdgeChannel(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        EdgeChannel(const char *, hclSetupMesh::EdgeChannelType);
        EdgeChannel();
        static const hkInternalClassMember Members[];
        hkStringPtr m_name;
        hkEnum<hclSetupMesh::EdgeChannelType, unsigned int> m_type;
    };
    struct TriangleChannel {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TriangleChannel);
        static const hkClass &staticClass();
        TriangleChannel(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        TriangleChannel(const char *, hclSetupMesh::TriangleChannelType);
        TriangleChannel();
        static const hkInternalClassMember Members[];
        hkStringPtr m_name;
        hkEnum<hclSetupMesh::TriangleChannelType, unsigned int> m_type;
    };
    struct Bone {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Bone);
        static const hkClass &staticClass();
        Bone(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        Bone(const char *, const hkMatrix4f &);
        Bone();
        static const hkInternalClassMember Members[];
        hkStringPtr m_name;
        hkMatrix4f m_boneFromSkin;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclStorageSetupMesh);
    static const hkClass &staticClass();
    hclStorageSetupMesh(hkFinishLoadedObjectFlag flag) :
        hclSetupMesh(flag),
        m_name(flag),
        m_sections(flag),
        m_vertexChannels(flag),
        m_edgeChannels(flag),
        m_triangleChannels(flag),
        m_bones(flag) {
    }
    hclStorageSetupMesh();
    hclStorageSetupMesh(const hclSetupMesh *);
    static hclStorageSetupMesh *createSimpleGeometry(const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkArray<hclSetupMeshSection::Triangle, hkContainerHeapAllocator> &, const hkMatrix4f &, const hkArray<unsigned int, hkContainerHeapAllocator> &, const hkArray<unsigned int, hkContainerHeapAllocator> &);
    virtual ~hclStorageSetupMesh();
    virtual const char *getMeshName() const;
    virtual void getWorldFromMeshTransform(hkMatrix4f &) const;
    virtual unsigned int getNumberOfMeshSections() const;
    virtual const hclSetupMeshSection *getSetupMeshSection(unsigned int) const;
    const hkArray<VertexChannel, hkContainerHeapAllocator> &getVertexChannels() const;
    virtual unsigned int getNumberOfVertexChannels() const;
    virtual int getVertexChannelIndex(const char *) const;
    virtual hclSetupMesh::VertexChannelType getVertexChannelType(unsigned int) const;
    virtual const char *getVertexChannelName(unsigned int) const;
    const hkArray<EdgeChannel, hkContainerHeapAllocator> &getEdgeChannels() const;
    virtual unsigned int getNumberOfEdgeChannels() const;
    virtual int getEdgeChannelIndex(const char *) const;
    virtual hclSetupMesh::EdgeChannelType getEdgeChannelType(unsigned int) const;
    virtual const char *getEdgeChannelName(unsigned int) const;
    const hkArray<TriangleChannel, hkContainerHeapAllocator> &getTriangleChannels() const;
    virtual unsigned int getNumberOfTriangleChannels() const;
    virtual int getTriangleChannelIndex(const char *) const;
    virtual hclSetupMesh::TriangleChannelType getTriangleChannelType(unsigned int) const;
    virtual const char *getTriangleChannelName(unsigned int) const;
    virtual hkBool isSkinned() const;
    virtual unsigned int getNumberOfBones() const;
    virtual const char *getBoneName(unsigned int) const;
    virtual void getBoneFromSkinTransform(unsigned int, hkMatrix4f &) const;
    static const hkInternalClassMember Members[];
private:
    hkStringPtr m_name;
    hkMatrix4f m_worldFromMesh;
    hkArray<hclStorageSetupMeshSection *, hkContainerHeapAllocator> m_sections;
    hkArray<VertexChannel, hkContainerHeapAllocator> m_vertexChannels;
    hkArray<EdgeChannel, hkContainerHeapAllocator> m_edgeChannels;
    hkArray<TriangleChannel, hkContainerHeapAllocator> m_triangleChannels;
    hkArray<Bone, hkContainerHeapAllocator> m_bones;
    hkBool m_isSkinned;
    hkStorageStringMap<int, hkContainerHeapAllocator> *m_stringPool;
};
