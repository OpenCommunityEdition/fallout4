#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
    virtual hkMeshVertexBuffer * createCompatibleVertexBuffer(hkMeshVertexBuffer *) = 0;
    virtual bool isCompatible(const hkMeshVertexBuffer *) = 0;
    virtual bool equals(const hkMeshMaterial *) = 0;
    virtual void setName(const char *) = 0;
    virtual const char * getName() const = 0;
    virtual int getNumTextures() const = 0;
    virtual hkMeshTexture * getTexture(int) const = 0;
    virtual void addTexture(hkMeshTexture *) = 0;
    virtual void setTexture(int, hkMeshTexture *) = 0;
    virtual void getColors(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const = 0;
    virtual void setColors(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &) = 0;
    virtual unsigned __int64 getUserData() const;
    virtual void setUserData(unsigned __int64);
    virtual float getTesselationFactor() const;
    virtual void setTesselationFactor(float);
    virtual float getDisplacementAmount() const;
    virtual void setDisplacementAmount(float);
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMeshMaterial(hkFinishLoadedObjectFlag);
    hkMeshMaterial();
    static const hkInternalClassMember Members[0];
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
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;  // 0x0
    int m_numPrimitives;  // 0x4
    int m_numIndices;  // 0x8
    int m_vertexStartIndex;  // 0xc
    int m_transformIndex;  // 0x10
    hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;  // 0x14
    const void * m_indices;  // 0x18
    hkMeshVertexBuffer * m_vertexBuffer;  // 0x20
    hkMeshMaterial * m_material;  // 0x28
    const hkMeshBoneIndexMapping * m_boneMatrixMap;  // 0x30
    int m_sectionIndex;  // 0x38
};

struct hkMeshSectionCinfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMeshSectionCinfo(hkFinishLoadedObjectFlag);
    hkMeshSectionCinfo();
    static const hkInternalClassMember Members[0];
    hkMeshVertexBuffer * m_vertexBuffer;  // 0x0
    hkMeshMaterial * m_material;  // 0x8
    hkMeshBoneIndexMapping m_boneMatrixMap;  // 0x10
    hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;  // 0x20
    int m_numPrimitives;  // 0x24
    hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;  // 0x28
    const void * m_indices;  // 0x30
    int m_vertexStartIndex;  // 0x38
    int m_transformIndex;  // 0x3c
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
    virtual const char * getName() const;
    virtual void setName(const char *);
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMeshShape(hkFinishLoadedObjectFlag);
    hkMeshShape();
    static const hkInternalClassMember Members[0];
};
