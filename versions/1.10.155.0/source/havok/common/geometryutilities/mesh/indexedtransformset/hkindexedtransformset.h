#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkIndexedTransformSetCinfo;
struct hkInternalClassMember;
struct hkMeshBoneIndexMapping;

struct hkMeshBoneIndexMapping {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMeshBoneIndexMapping);
    static const hkClass &staticClass();
    hkMeshBoneIndexMapping(const hkMeshBoneIndexMapping &);
    hkMeshBoneIndexMapping(hkFinishLoadedObjectFlag f) : m_mapping(f) {}
    hkMeshBoneIndexMapping() {}
    void operator=(const hkMeshBoneIndexMapping &other) {
        m_mapping.clear();
        m_mapping.append(other.m_mapping.begin(), other.m_mapping.getSize());
    }

    static const hkInternalClassMember Members[];
    hkArray<short, hkContainerHeapAllocator> m_mapping;
};

struct hkIndexedTransformSetCinfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkIndexedTransformSetCinfo);
    hkIndexedTransformSetCinfo();
    const hkMatrix4f *m_inverseMatrices;
    const hkMatrix4f *m_matrices;
    const short *m_matricesOrder;
    const hkStringPtr *m_matricesNames;
    int m_numMatrices;
    hkBool m_allTransformsAreAffine;
    const hkMeshBoneIndexMapping *m_indexMappings;
    int m_numIndexMappings;
};

class hkIndexedTransformSet : public hkReferencedObject {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkIndexedTransformSet);
    hkIndexedTransformSet(hkFinishLoadedObjectFlag);
    hkIndexedTransformSet(const hkIndexedTransformSetCinfo &);
    int getNumMatrices() const { return m_matrices.getSize(); }
    void setMatrices(int, const hkMatrix4f *, int);
    void setInverseMatrices(int, const hkMatrix4f *, int);
    const hkArray<hkMatrix4f, hkContainerHeapAllocator> &getMatrices() const;
    void getMatrices(int, hkMatrix4f *, int) const;
    const hkArray<hkMatrix4f, hkContainerHeapAllocator> &getInverseMatrices() const;
    void getInverseMatrices(int, hkMatrix4f *, int) const;
    bool hasInverseMatrices() const { return m_inverseMatrices.getSize() > 0; }
    const hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> &getIndexMappings() const { return m_indexMappings; }
    void calculateMatrices(const hkMatrix4f &, hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const;
    void calculateMatrices(hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const;
    void calculateMatrix(const hkMatrix4f &, int, hkMatrix4f &) const;
    void calculateMatrix(int, hkMatrix4f &) const;
    static const hkInternalClassMember Members[];
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseMatrices;
    hkArray<short, hkContainerHeapAllocator> m_matricesOrder;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_indexMappings;
    hkBool m_allMatricesAreAffine;
};
