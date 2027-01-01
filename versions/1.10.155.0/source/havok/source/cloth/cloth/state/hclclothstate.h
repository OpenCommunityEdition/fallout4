#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclClothState : public hkReferencedObject {
public:
    struct BufferAccess {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned int m_bufferIndex;  // 0x0
        hclBufferUsage m_bufferUsage;  // 0x4
        unsigned int m_shadowBufferIndex;  // 0xc
    };
    struct TransformSetAccess {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransformSetAccess);
        static const hkClass & staticClass();
        TransformSetAccess(hkFinishLoadedObjectFlag flag) : m_transformSetUsage(flag) {}
        TransformSetAccess();
        static const hkInternalClassMember Members[0];
        unsigned int m_transformSetIndex;  // 0x0
        hclTransformSetUsage m_transformSetUsage;  // 0x8
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclClothState);
    static const hkClass & staticClass();

    hclClothState(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_name(flag), m_operators(flag), m_usedBuffers(flag), m_usedTransformSets(flag),
          m_usedSimCloths(flag) {}

    hclClothState(const char *);
    virtual ~hclClothState() {}
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    hkArray<unsigned int, hkContainerHeapAllocator> m_operators;  // 0x18
    hkArray<hclClothState::BufferAccess, hkContainerHeapAllocator> m_usedBuffers;  // 0x28
    hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator> m_usedTransformSets;  // 0x38
    hkArray<unsigned int, hkContainerHeapAllocator> m_usedSimCloths;  // 0x48
};
