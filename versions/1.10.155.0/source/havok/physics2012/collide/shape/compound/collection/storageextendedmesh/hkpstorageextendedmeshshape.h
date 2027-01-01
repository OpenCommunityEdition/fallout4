#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics2012/collide/shape/compound/collection/extendedmeshshape/hkpextendedmeshshape.h"
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpmeshmaterial.h"
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpnamedmeshmaterial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpStorageExtendedMeshShape : public hkpExtendedMeshShape {
public:
    struct Material : public hkpMeshMaterial {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Material);
        static const hkInternalClassMember Members[];
        hkHalf m_restitution;
        hkHalf m_friction;
        unsigned __int64 m_userData;
    };
    struct MeshSubpartStorage : public hkReferencedObject {
        static const hkClass &staticClass();
        HK_DECLARE_CLASS_ALLOCATOR(MeshSubpartStorage);
        MeshSubpartStorage(hkFinishLoadedObjectFlag);
        MeshSubpartStorage();
        virtual ~MeshSubpartStorage() {}
        static const hkInternalClassMember Members[];
        hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
        hkArray<unsigned char, hkContainerHeapAllocator> m_indices8;
        hkArray<unsigned short, hkContainerHeapAllocator> m_indices16;
        hkArray<unsigned int, hkContainerHeapAllocator> m_indices32;
        hkArray<unsigned char, hkContainerHeapAllocator> m_materialIndices;
        hkArray<Material, hkContainerHeapAllocator> m_materials;
        hkArray<hkpNamedMeshMaterial, hkContainerHeapAllocator> m_namedMaterials;
        hkArray<unsigned short, hkContainerHeapAllocator> m_materialIndices16;
    };
    struct ShapeSubpartStorage : public hkReferencedObject {
        static const hkClass &staticClass();
        HK_DECLARE_CLASS_ALLOCATOR(ShapeSubpartStorage);
        ShapeSubpartStorage(hkFinishLoadedObjectFlag);
        ShapeSubpartStorage();
        virtual ~ShapeSubpartStorage() {}
        static const hkInternalClassMember Members[];
        hkArray<unsigned char, hkContainerHeapAllocator> m_materialIndices;
        hkArray<Material, hkContainerHeapAllocator> m_materials;
        hkArray<unsigned short, hkContainerHeapAllocator> m_materialIndices16;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpStorageExtendedMeshShape);
    static const hkClass &staticClass();
    hkpStorageExtendedMeshShape(hkFinishLoadedObjectFlag);
    hkpStorageExtendedMeshShape(const hkpExtendedMeshShape *);
    hkpStorageExtendedMeshShape(float, int);
    virtual ~hkpStorageExtendedMeshShape();
    virtual void addTrianglesSubpart(const hkpExtendedMeshShape::TrianglesSubpart &);
    virtual int addShapesSubpart(const hkpExtendedMeshShape::ShapesSubpart &);
    static const hkInternalClassMember Members[];
protected:
    hkArray<MeshSubpartStorage *, hkContainerHeapAllocator> m_meshstorage;
    hkArray<ShapeSubpartStorage *, hkContainerHeapAllocator> m_shapestorage;
};
