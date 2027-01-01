#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkIndexedTransformSetCinfo;
struct hkInternalClassMember;
struct hkMeshBoneIndexMapping;

struct hkMeshBoneIndexMapping {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMeshBoneIndexMapping(const hkMeshBoneIndexMapping &);
    hkMeshBoneIndexMapping(hkFinishLoadedObjectFlag);
    hkMeshBoneIndexMapping();
    void operator=(const hkMeshBoneIndexMapping &);
    static const hkInternalClassMember Members[0];
    hkArray<short, hkContainerHeapAllocator> m_mapping;  // 0x0
};

struct hkIndexedTransformSetCinfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkIndexedTransformSetCinfo();
    const hkMatrix4f * m_inverseMatrices;  // 0x0
    const hkMatrix4f * m_matrices;  // 0x8
    const short * m_matricesOrder;  // 0x10
    const hkStringPtr * m_matricesNames;  // 0x18
    int m_numMatrices;  // 0x20
    hkBool m_allTransformsAreAffine;  // 0x24
    const hkMeshBoneIndexMapping * m_indexMappings;  // 0x28
    int m_numIndexMappings;  // 0x30
};

class hkIndexedTransformSet : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkIndexedTransformSet(hkFinishLoadedObjectFlag);
    hkIndexedTransformSet(const hkIndexedTransformSetCinfo &);
    int getNumMatrices() const;
    void setMatrices(int, const hkMatrix4f *, int);
    void setInverseMatrices(int, const hkMatrix4f *, int);
    const hkArray<hkMatrix4f, hkContainerHeapAllocator> & getMatrices() const;
    void getMatrices(int, hkMatrix4f *, int) const;
    const hkArray<hkMatrix4f, hkContainerHeapAllocator> & getInverseMatrices() const;
    void getInverseMatrices(int, hkMatrix4f *, int) const;
    bool hasInverseMatrices() const;
    const hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> & getIndexMappings() const;
    void calculateMatrices(const hkMatrix4f &, hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const;
    void calculateMatrices(hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const;
    void calculateMatrix(const hkMatrix4f &, int, hkMatrix4f &) const;
    void calculateMatrix(int, hkMatrix4f &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;  // 0x10
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseMatrices;  // 0x20
    hkArray<short, hkContainerHeapAllocator> m_matricesOrder;  // 0x30
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_matricesNames;  // 0x40
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_indexMappings;  // 0x50
    hkBool m_allMatricesAreAffine;  // 0x60
};
