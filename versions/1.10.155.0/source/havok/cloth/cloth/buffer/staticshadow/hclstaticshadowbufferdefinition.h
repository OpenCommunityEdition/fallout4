#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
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
    HK_DECLARE_CLASS_ALLOCATOR(hclStaticShadowBufferDefinition);
    static const hkClass & staticClass();

    hclStaticShadowBufferDefinition(hkFinishLoadedObjectFlag flag)
        : hclBufferDefinition(flag), m_staticPositions(flag), m_staticNormals(flag), m_staticTangents(flag), m_staticBiTangents(flag),
          m_triangleIndices(flag) {}

    hclStaticShadowBufferDefinition() {}
    virtual hkBool checkBufferValidity(const hclBuffer *) const;
    void _initBufferLayout();
    static const hkInternalClassMember Members[0];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_staticPositions;  // 0x48
    hkArray<hkVector4f, hkContainerHeapAllocator> m_staticNormals;  // 0x58
    hkArray<hkVector4f, hkContainerHeapAllocator> m_staticTangents;  // 0x68
    hkArray<hkVector4f, hkContainerHeapAllocator> m_staticBiTangents;  // 0x78
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleIndices;  // 0x88
};
