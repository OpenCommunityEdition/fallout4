#pragma once
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMeshMaterial;
class hkMeshVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMeshSectionCinfo;

extern const hkClass hkMemoryMeshShapeClass;

class hkMemoryMeshShape : public hkMeshShape {
public:
    struct Section {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Section);
        static const hkClass &staticClass();
        Section(hkFinishLoadedObjectFlag f) : m_vertexBuffer(f), m_material(f), m_boneMatrixMap(f) {}
        Section() : m_numPrimitives(0), m_indexBufferOffset(0) {}
        static const hkInternalClassMember Members[];
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        hkRefPtr<hkMeshMaterial> m_material;
        hkMeshBoneIndexMapping m_boneMatrixMap;
        hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;
        int m_numPrimitives;
        hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;
        int m_vertexStartIndex;
        int m_transformIndex;
        int m_indexBufferOffset;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryMeshShape);
    static const hkClass &staticClass();
    hkMemoryMeshShape(hkFinishLoadedObjectFlag);
    hkMemoryMeshShape(const hkMeshSectionCinfo *, int);
    virtual ~hkMemoryMeshShape();
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;
    virtual void unlockSection(const hkMeshSection &) const;
    virtual const hkClass *getClassType() const { return &hkMemoryMeshShapeClass; }
    virtual const char *getName() const { return m_name; }
    virtual void setName(const char *name) { m_name = name; }
    static const hkInternalClassMember Members[];
protected:
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<unsigned short, hkContainerHeapAllocator> m_indices16;
    hkArray<unsigned int, hkContainerHeapAllocator> m_indices32;
    hkStringPtr m_name;
};
