#pragma once
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclStaticShadowBufferDefinition : public hclBufferDefinition {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclStaticShadowBufferDefinition(hkFinishLoadedObjectFlag);
    hclStaticShadowBufferDefinition();
    virtual hkBool checkBufferValidity(const hclBuffer *) const;
    void _initBufferLayout();
    static const hkInternalClassMember Members[0];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_staticPositions;  // 0x48
    hkArray<hkVector4f, hkContainerHeapAllocator> m_staticNormals;  // 0x58
    hkArray<hkVector4f, hkContainerHeapAllocator> m_staticTangents;  // 0x68
    hkArray<hkVector4f, hkContainerHeapAllocator> m_staticBiTangents;  // 0x78
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleIndices;  // 0x88
};
