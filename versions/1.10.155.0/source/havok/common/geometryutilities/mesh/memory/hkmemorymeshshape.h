#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMeshMaterial;
class hkMeshVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMeshSectionCinfo;

class hkMemoryMeshShape : public hkMeshShape {
public:
    struct Section {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Section(hkFinishLoadedObjectFlag);
        Section();
        static const hkInternalClassMember Members[0];
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;  // 0x0
        hkRefPtr<hkMeshMaterial> m_material;  // 0x8
        hkMeshBoneIndexMapping m_boneMatrixMap;  // 0x10
        hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;  // 0x20
        int m_numPrimitives;  // 0x24
        hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;  // 0x28
        int m_vertexStartIndex;  // 0x2c
        int m_transformIndex;  // 0x30
        int m_indexBufferOffset;  // 0x34
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMemoryMeshShape(hkFinishLoadedObjectFlag);
    hkMemoryMeshShape(const hkMeshSectionCinfo *, int);
    virtual ~hkMemoryMeshShape();
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;
    virtual void unlockSection(const hkMeshSection &) const;
    virtual const hkClass * getClassType() const;
    virtual const char * getName() const;
    virtual void setName(const char *);
    static const hkInternalClassMember Members[0];
protected:
    hkArray<hkMemoryMeshShape::Section, hkContainerHeapAllocator> m_sections;  // 0x10
    hkArray<unsigned short, hkContainerHeapAllocator> m_indices16;  // 0x20
    hkArray<unsigned int, hkContainerHeapAllocator> m_indices32;  // 0x30
    hkStringPtr m_name;  // 0x40
};
