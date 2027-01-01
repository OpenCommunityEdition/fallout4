#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclShadowBufferDefinition : public hclBufferDefinition {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclShadowBufferDefinition(hkFinishLoadedObjectFlag);
    hclShadowBufferDefinition();
    virtual hkBool checkBufferValidity(const hclBuffer *) const;
    void _initBufferLayout();
    static const hkInternalClassMember Members[0];
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleIndices;  // 0x48
    hkBool m_shadowPositions;  // 0x58
    hkBool m_shadowNormals;  // 0x59
    hkBool m_shadowTangents;  // 0x5a
    hkBool m_shadowBiTangents;  // 0x5b
};
