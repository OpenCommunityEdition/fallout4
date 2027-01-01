#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMeshShape;
class hkMeshVertexBuffer;
struct hkContainerHeapAllocator;
struct hkMeshSection;

class hkMeshSectionLockSet {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMeshSectionLockSet);
    ~hkMeshSectionLockSet();
    void addMeshSections(const hkMeshShape *, unsigned char);
    const hkMeshSection &addMeshSection(const hkMeshShape *, int, unsigned char);
    void removeSectionAtIndex(int);
    void clear();
    const hkMeshSection *findSection(const hkMeshShape *, int) const;
    int findSectionIndex(const hkMeshShape *, int) const;
    const hkMeshSection &getSection(int) const;
    const hkMeshShape *getShape(int) const;
    int getNumSections() const;
    const hkMeshSection *getSections() const;
    void findUniqueVertexBuffers(hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator> &);
protected:
    hkArray<hkMeshSection, hkContainerHeapAllocator> m_sections;
    hkArray<const hkMeshShape *, hkContainerHeapAllocator> m_shapes;
};
