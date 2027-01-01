#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclScratchBufferDefinition : public hclBufferDefinition {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclScratchBufferDefinition);
    static const hkClass & staticClass();
    hclScratchBufferDefinition(hkFinishLoadedObjectFlag flag) : hclBufferDefinition(flag), m_triangleIndices(flag) {}
    hclScratchBufferDefinition() : m_storeNormals(false), m_storeTangentsAndBiTangents(false) {}
    virtual hkBool checkBufferValidity(const hclBuffer *) const;
    void _initBufferLayout();
    static const hkInternalClassMember Members[0];
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleIndices;  // 0x48
    hkBool m_storeNormals;  // 0x58
    hkBool m_storeTangentsAndBiTangents;  // 0x59
};
