#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSetUsageTracker;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBlendSomeVerticesOperator : public hclOperator {
public:
    struct BlendEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BlendEntry);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndex;  // 0x0
        float m_blendWeight;  // 0x4
    };
    enum VectorContext {
        VEC_POSITION,
        VEC_DIRECTION,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclBlendSomeVerticesOperator);
    static const hkClass & staticClass();
    hclBlendSomeVerticesOperator(hkFinishLoadedObjectFlag flag) : hclOperator(flag), m_blendEntries(flag) {}
    hclBlendSomeVerticesOperator() : hclOperator(HCL_OPERATOR_BLEND_SOME_VERTICES) {}
    virtual ~hclBlendSomeVerticesOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &, hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator> m_blendEntries;  // 0x20
    unsigned int m_bufferIdx_A;  // 0x30
    unsigned int m_bufferIdx_B;  // 0x34
    unsigned int m_bufferIdx_C;  // 0x38
    hkBool m_blendNormals;  // 0x3c
    hkBool m_blendTangents;  // 0x3d
    hkBool m_blendBitangents;  // 0x3e
};
