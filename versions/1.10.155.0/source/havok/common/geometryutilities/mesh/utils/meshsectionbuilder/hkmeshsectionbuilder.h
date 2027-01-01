#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

class hkBool;
class hkMeshMaterial;
class hkMeshVertexBuffer;
struct hkContainerHeapAllocator;
struct hkMeshSectionCinfo;
struct hkResult;

class hkMeshSectionBuilder {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMeshSectionBuilder);
    ~hkMeshSectionBuilder();
    void clear();
    void startMeshSection(hkMeshVertexBuffer *, hkMeshMaterial *);
    hkResult concatPrimitives(hkMeshSection::PrimitiveType, const unsigned int *, int, int);
    hkResult concatPrimitives(hkMeshSection::PrimitiveType, const unsigned short *, int, int);
    hkResult concatUnindexed(hkMeshSection::PrimitiveType, int, int);
    void endMeshSection();
    void setVertexBuffer(hkMeshVertexBuffer *);
    void setMaterial(hkMeshMaterial *);
    const hkMeshSectionCinfo *getSections() const { return &m_sections[0]; }
    int getNumSections() const { return m_sections.getSize(); }
    static bool canConcatPrimitives(hkMeshSection::PrimitiveType, hkMeshSection::PrimitiveType);
protected:
    unsigned int *_addIndices32(int);
    unsigned short *_addIndices16(int);
    bool _canConcatPrimitive(hkMeshSection::PrimitiveType);
    void _makeIndices32();
    void _concatIndices(const unsigned int *, int, int);
    void _concatIndices(const unsigned short *, int, int);
    void _concatIndices(int, int);
    hkResult _makeConcatable(hkMeshSection::PrimitiveType);
    hkBool _isIndexed() const;
    hkResult _concatPrimitives(hkMeshSection::PrimitiveType, const unsigned int *, int, int);
    hkResult _concatPrimitives(hkMeshSection::PrimitiveType, const unsigned short *, int, int);
    static bool _needsIndices32(const unsigned short *, int, int);
    int m_indexBase16;
    int m_indexBase32;
    hkArray<hkMeshSectionCinfo, hkContainerHeapAllocator> m_sections;
    hkArray<unsigned short, hkContainerHeapAllocator> m_indices16;
    hkArray<unsigned int, hkContainerHeapAllocator> m_indices32;
};
