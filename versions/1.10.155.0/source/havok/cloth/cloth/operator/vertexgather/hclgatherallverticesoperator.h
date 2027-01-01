#pragma once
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

class hclGatherAllVerticesOperator : public hclOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclGatherAllVerticesOperator);
    static const hkClass & staticClass();
    hclGatherAllVerticesOperator(hkFinishLoadedObjectFlag flag) : hclOperator(flag), m_vertexInputFromVertexOutput(flag) {}
    hclGatherAllVerticesOperator() : hclOperator(HCL_OPERATOR_GATHER_ALL_VERTICES), m_gatherNormals(false) {}
    virtual ~hclGatherAllVerticesOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
protected:
    void _execute_simd_P(const hclBuffer &, const hclBuffer &) const;
    void _execute_simd_PN(const hclBuffer &, const hclBuffer &) const;
    void _execute_float_P(const hclBuffer &, const hclBuffer &) const;
    void _execute_float_PN(const hclBuffer &, const hclBuffer &) const;
public:
    static const hkInternalClassMember Members[0];
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;  // 0x20
    unsigned int m_inputBufferIdx;  // 0x30
    unsigned int m_outputBufferIdx;  // 0x34
    hkBool m_gatherNormals;  // 0x38
    hkBool m_partialGather;  // 0x39
};
