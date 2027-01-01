#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclSimClothInstance;
class hclTransformSetUsageTracker;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclMoveParticlesOperator : public hclOperator {
public:
    enum ForceUpgrade610 {
        HCL_FORCE_UPGRADE610,
    };
    struct VertexParticlePair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexParticlePair);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_vertexIndex;  // 0x0
        unsigned short m_particleIndex;  // 0x2
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclMoveParticlesOperator);
    static const hkClass & staticClass();
    hclMoveParticlesOperator(hkFinishLoadedObjectFlag flag) : hclOperator(flag), m_vertexParticlePairs(flag) {}
    hclMoveParticlesOperator() : hclOperator(HCL_OPERATOR_MOVE_SOME_PARTICLES) {}
    virtual ~hclMoveParticlesOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(hclSimClothInstance *, const hclBuffer &) const;
protected:
    void _execute_simd(hclSimClothInstance *, const hclBuffer &) const;
    void _execute_float(hclSimClothInstance *, const hclBuffer &) const;
public:
    static const hkInternalClassMember Members[0];
    hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator> m_vertexParticlePairs;  // 0x20
    unsigned int m_simClothIndex;  // 0x30
    unsigned int m_refBufferIdx;  // 0x34
};
