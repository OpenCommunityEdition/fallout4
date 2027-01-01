#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hclSetupMesh;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMemoryAllocator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T> class hkArrayBase;

class hclStorageSetupMeshSection : public hkReferencedObject, public hclSetupMeshSection {
public:
    class SectionVertexChannel : public hkReferencedObject {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(SectionVertexChannel);
        static const hkClass &staticClass();
        SectionVertexChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
        SectionVertexChannel(const SectionVertexChannel &);
        SectionVertexChannel();
        virtual ~SectionVertexChannel() {}
        SectionVertexChannel &operator=(const SectionVertexChannel &);
        static const hkInternalClassMember Members[];
    };
    class SectionVertexSelectionChannel : public SectionVertexChannel {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(SectionVertexSelectionChannel);
        static const hkClass &staticClass();
        SectionVertexSelectionChannel(hkFinishLoadedObjectFlag flag) : SectionVertexChannel(flag), m_vertexIndices(flag) {}
        SectionVertexSelectionChannel(const SectionVertexSelectionChannel &);
        SectionVertexSelectionChannel();
        virtual ~SectionVertexSelectionChannel() {}
        SectionVertexSelectionChannel &operator=(const SectionVertexSelectionChannel &);
        static const hkInternalClassMember Members[];
        hkArray<unsigned int, hkContainerHeapAllocator> m_vertexIndices;
    };
    class SectionVertexFloatChannel : public SectionVertexChannel {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(SectionVertexFloatChannel);
        static const hkClass &staticClass();
        SectionVertexFloatChannel(hkFinishLoadedObjectFlag flag) : SectionVertexChannel(flag), m_vertexFloats(flag) {}
        SectionVertexFloatChannel(const SectionVertexFloatChannel &);
        SectionVertexFloatChannel();
        virtual ~SectionVertexFloatChannel() {}
        SectionVertexFloatChannel &operator=(const SectionVertexFloatChannel &);
        static const hkInternalClassMember Members[];
        hkArray<float, hkContainerHeapAllocator> m_vertexFloats;
    };
    struct SectionEdgeSelectionChannel : public hkReferencedObject {
        HK_DECLARE_CLASS_ALLOCATOR(SectionEdgeSelectionChannel);
        static const hkClass &staticClass();
        SectionEdgeSelectionChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_edgeIndices(flag) {}
        SectionEdgeSelectionChannel(const SectionEdgeSelectionChannel &);
        SectionEdgeSelectionChannel();
        virtual ~SectionEdgeSelectionChannel() {}
        SectionEdgeSelectionChannel &operator=(const SectionEdgeSelectionChannel &);
        static const hkInternalClassMember Members[];
        hkArray<unsigned int, hkContainerHeapAllocator> m_edgeIndices;
    };
    struct SectionTriangleSelectionChannel : public hkReferencedObject {
        HK_DECLARE_CLASS_ALLOCATOR(SectionTriangleSelectionChannel);
        static const hkClass &staticClass();
        SectionTriangleSelectionChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_triangleIndices(flag) {}
        SectionTriangleSelectionChannel(const SectionTriangleSelectionChannel &);
        SectionTriangleSelectionChannel();
        virtual ~SectionTriangleSelectionChannel() {}
        SectionTriangleSelectionChannel &operator=(const SectionTriangleSelectionChannel &);
        static const hkInternalClassMember Members[];
        hkArray<unsigned int, hkContainerHeapAllocator> m_triangleIndices;
    };
    struct BoneInfluences : public hkReferencedObject {
        HK_DECLARE_CLASS_ALLOCATOR(BoneInfluences);
        static const hkClass &staticClass();
        BoneInfluences(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_boneIndices(flag), m_weights(flag) {}
        BoneInfluences(const BoneInfluences &);
        BoneInfluences();
        BoneInfluences &operator=(const BoneInfluences &);
        static const hkInternalClassMember Members[];
        hkArray<unsigned int, hkContainerHeapAllocator> m_boneIndices;
        hkArray<float, hkContainerHeapAllocator> m_weights;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclStorageSetupMeshSection);
    static const hkClass &staticClass();
    hclStorageSetupMeshSection(hkFinishLoadedObjectFlag flag) :
        hkReferencedObject(flag),
        hclSetupMeshSection(flag),
        m_vertices(flag),
        m_normals(flag),
        m_tangents(flag),
        m_bitangents(flag),
        m_triangles(flag),
        m_sectionVertexChannels(flag),
        m_sectionEdgeChannels(flag),
        m_sectionTriangleChannels(flag),
        m_boneInfluences(flag),
        m_normalIDs(flag) {
    }
    hclStorageSetupMeshSection();
    hclStorageSetupMeshSection(const hclSetupMeshSection *, const hclSetupMesh *, unsigned int);
    virtual ~hclStorageSetupMeshSection();
    virtual const hclSetupMesh *getMeshInterface() const;
    virtual hkBool hasNormals() const;
    virtual hkBool hasTangents() const;
    virtual hkBool hasBiTangents() const;
    virtual unsigned int getNumberOfVertices() const;
    virtual hkResult getVertexPosition(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexNormal(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexTangent(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexBiTangent(unsigned int, hkVector4f &) const;
    virtual unsigned int getNumberOfTriangles() const;
    virtual hkResult getTriangle(unsigned int, hclSetupMeshSection::Triangle &) const;
    virtual hkResult getVertexSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual hkResult getVertexFloatValue(unsigned int, unsigned int, float &) const;
    virtual hkResult getEdgeSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual hkResult getTriangleSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual unsigned int getNumberOfBoneInfluences(unsigned int) const;
    virtual void getBoneInfluence(unsigned int, unsigned int, unsigned int &, float &) const;
    virtual hkResult getVertexNormalIDs(hkArray<unsigned short, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    const hclSetupMesh *m_parentSetupMesh;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_normals;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_tangents;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_bitangents;
    hkArray<hclSetupMeshSection::Triangle, hkContainerHeapAllocator> m_triangles;
    hkArray<SectionVertexChannel *, hkContainerHeapAllocator> m_sectionVertexChannels;
    hkArray<SectionEdgeSelectionChannel *, hkContainerHeapAllocator> m_sectionEdgeChannels;
    hkArray<SectionTriangleSelectionChannel *, hkContainerHeapAllocator> m_sectionTriangleChannels;
    hkArray<BoneInfluences *, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_normalIDs;
};
