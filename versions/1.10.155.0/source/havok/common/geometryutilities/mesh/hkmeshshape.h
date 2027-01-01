#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMeshMaterial;
class hkMeshTexture;
class hkMeshVertexBuffer;
class hkVector4f;
struct hkInternalClassMember;
struct hkMeshBoneIndexMapping;
struct hkMeshSection;
struct hkResult;
struct hkVertexFormat;

class hkMeshMaterial : public hkReferencedObject {
public:
    virtual hkResult createCompatibleVertexFormat(const hkVertexFormat &, hkVertexFormat &) = 0;
    virtual hkMeshVertexBuffer *createCompatibleVertexBuffer(hkMeshVertexBuffer *) = 0;
    virtual bool isCompatible(const hkMeshVertexBuffer *) = 0;
    virtual bool equals(const hkMeshMaterial *) = 0;
    virtual void setName(const char *) = 0;
    virtual const char *getName() const = 0;
    virtual int getNumTextures() const = 0;
    virtual hkMeshTexture *getTexture(int) const = 0;
    virtual void addTexture(hkMeshTexture *) = 0;
    virtual void setTexture(int, hkMeshTexture *) = 0;
    virtual void getColors(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const = 0;
    virtual void setColors(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &) = 0;
    virtual unsigned __int64 getUserData() const { return 0; }
    virtual void setUserData(unsigned __int64) {}
    virtual float getTesselationFactor() const { return 0.0f; }
    virtual void setTesselationFactor(float) {}
    virtual float getDisplacementAmount() const { return 0.0f; }
    virtual void setDisplacementAmount(float) {}
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMeshMaterial);
    hkMeshMaterial(hkFinishLoadedObjectFlag f) : hkReferencedObject(f) {}
    hkMeshMaterial() {}
    static const hkInternalClassMember Members[];
};

struct hkMeshSection {
    enum MeshSectionIndexType {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32,
    };
    enum PrimitiveType {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP,
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMeshSection);
    static const hkInternalClassMember Members[];
    hkEnum<PrimitiveType, unsigned char> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, unsigned char> m_indexType;
    const void *m_indices;
    hkMeshVertexBuffer *m_vertexBuffer;
    hkMeshMaterial *m_material;
    const hkMeshBoneIndexMapping *m_boneMatrixMap;
    int m_sectionIndex;
};

struct hkMeshSectionCinfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMeshSectionCinfo);
    static const hkClass &staticClass();
    hkMeshSectionCinfo(hkFinishLoadedObjectFlag f) : m_boneMatrixMap(f) {}
    hkMeshSectionCinfo() : m_vertexBuffer(0), m_material(0), m_numPrimitives(0), m_indices(0) {}
    static const hkInternalClassMember Members[];
    hkMeshVertexBuffer *m_vertexBuffer;
    hkMeshMaterial *m_material;
    hkMeshBoneIndexMapping m_boneMatrixMap;
    hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;
    int m_numPrimitives;
    hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;
    const void *m_indices;
    int m_vertexStartIndex;
    int m_transformIndex;
};

class hkMeshShape : public hkReferencedObject {
public:
    enum AccessFlags {
        ACCESS_INDICES = 1,
        ACCESS_VERTEX_BUFFER,
    };
    virtual int getNumSections() const = 0;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const = 0;
    virtual void unlockSection(const hkMeshSection &) const = 0;
    virtual const char *getName() const { return 0; }
    virtual void setName(const char *) {}
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMeshShape);
    hkMeshShape(hkFinishLoadedObjectFlag f) : hkReferencedObject(f) {}
    hkMeshShape() {}
    static const hkInternalClassMember Members[];
};
