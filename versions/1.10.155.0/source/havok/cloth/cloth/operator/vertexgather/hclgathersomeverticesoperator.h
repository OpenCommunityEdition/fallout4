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

class hclGatherSomeVerticesOperator : public hclOperator {
public:
    struct VertexPair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_indexInput;  // 0x0
        unsigned short m_indexOutput;  // 0x2
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclGatherSomeVerticesOperator(hkFinishLoadedObjectFlag);
    hclGatherSomeVerticesOperator();
    virtual ~hclGatherSomeVerticesOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(const hclBuffer &, hclBuffer &) const;
protected:
    void _execute_float_P(const hclBuffer &, const hclBuffer &) const;
    void _execute_float_PN(const hclBuffer &, const hclBuffer &) const;
    void _execute_simd_P(const hclBuffer &, const hclBuffer &) const;
    void _execute_simd_PN(const hclBuffer &, const hclBuffer &) const;
public:
    static const hkInternalClassMember Members[0];
    hkArray<hclGatherSomeVerticesOperator::VertexPair, hkContainerHeapAllocator> m_vertexPairs;  // 0x20
    unsigned int m_inputBufferIdx;  // 0x30
    unsigned int m_outputBufferIdx;  // 0x34
    hkBool m_gatherNormals;  // 0x38
};
