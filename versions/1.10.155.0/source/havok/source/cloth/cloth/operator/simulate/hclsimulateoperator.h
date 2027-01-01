#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBufferUsageTracker;
class hclClothInstance;
class hclOperatorExecutionData;
class hclSimClothInstance;
class hclTransformSetUsageTracker;
class hclWorld;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hclSimulateOperator : public hclOperator {
public:
    struct ParticleInterpolation {
        hkVector4f interpolate(float);
        hkVector4f prev;  // 0x0
        hkVector4f cur;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclSimulateOperator(hkFinishLoadedObjectFlag);
    hclSimulateOperator();
    virtual ~hclSimulateOperator();
    virtual void notifyPreExecution(const hclOperatorExecutionData &) const;
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    virtual unsigned int _getStepTempMemorySize(const hclWorld *, const hclClothInstance *) const;
    virtual unsigned int _prepareStepTempMemory(const hclWorld *, const hclClothInstance *, void *) const;
    virtual unsigned int _getOperatorTempMemorySize(const hclClothInstance *) const;
    virtual unsigned int _prepareOperatorTempMemory(const hclClothInstance *, void *) const;
    hkResult executeCpu(hclClothInstance *, float) const;
    static void executeSpuCollide(const hclOperator *, const hclOperatorExecutionData &);
    void _collideTaskCpu(hclSimClothInstance *) const;
    void _collideAndSolveTaskCpu(const hclClothInstance *, hclSimClothInstance *, float) const;
    void _integrateTaskCpu(hclClothInstance *, hclSimClothInstance *, float) const;
    void _solveTaskCpu(const hclClothInstance *, hclSimClothInstance *, float, unsigned int) const;
    void _solveTaskOrderedCpu(const hclClothInstance *, hclSimClothInstance *, float, unsigned int) const;
    void _updateNormalsCpu(hclSimClothInstance *) const;
    void _computeContactPlanesCpu(hclSimClothInstance *, hkVector4f *) const;
    void _releaseStuckParticlesCpu(hclSimClothInstance *, hkVector4f *) const;
    void _transferMotionTaskCpu(hclSimClothInstance *, const hkTransformf &, const hkTransformf &, float) const;
    void _updateAabbs(hclSimClothInstance *) const;
    static const hkInternalClassMember Members[0];
    unsigned int m_simClothIndex;  // 0x20
    unsigned int m_subSteps;  // 0x24
    int m_numberOfSolveIterations;  // 0x28
    hkArray<int, hkContainerHeapAllocator> m_constraintExecution;  // 0x30
    hkBool m_adaptConstraintStiffness;  // 0x40
};
