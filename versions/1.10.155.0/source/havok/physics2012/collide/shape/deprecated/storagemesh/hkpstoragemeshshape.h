#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/shape/deprecated/mesh/hkpmeshshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpStorageMeshShape : public hkpMeshShape {
public:
    struct SubpartStorage : public hkReferencedObject {
        static const hkClass &staticClass();
        HK_DECLARE_CLASS_ALLOCATOR(SubpartStorage);
        SubpartStorage(hkFinishLoadedObjectFlag);
        SubpartStorage();
        virtual ~SubpartStorage() {}
        static const hkInternalClassMember Members[];
        hkArray<float, hkContainerHeapAllocator> m_vertices;
        hkArray<unsigned short, hkContainerHeapAllocator> m_indices16;
        hkArray<unsigned int, hkContainerHeapAllocator> m_indices32;
        hkArray<unsigned char, hkContainerHeapAllocator> m_materialIndices;
        hkArray<unsigned int, hkContainerHeapAllocator> m_materials;
        hkArray<unsigned short, hkContainerHeapAllocator> m_materialIndices16;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpStorageMeshShape);
    static const hkClass &staticClass();
    hkpStorageMeshShape(hkFinishLoadedObjectFlag);
    hkpStorageMeshShape(const hkpMeshShape *);
    hkpStorageMeshShape(float, int);
    virtual ~hkpStorageMeshShape();
    virtual void addSubpart(const hkpMeshShape::Subpart &);
    static const hkInternalClassMember Members[];
protected:
    hkArray<SubpartStorage *, hkContainerHeapAllocator> m_storage;
};
