#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkStepInfo;
class hkTransformf;
class hkpConstraintInstance;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpSolverResults;
class hkpVelocityAccumulator;
struct hkpSolverInfo;
struct hkpViolatedConstraintArray;

class __declspec(align(16)) hkpConstraintQueryStepInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintQueryStepInfo);
    hkPadSpu<float> m_subStepDeltaTime;
    hkPadSpu<float> m_microStepDeltaTime;
    hkPadSpu<float> m_subStepInvDeltaTime;
    hkPadSpu<float> m_frameDeltaTime;
    hkPadSpu<float> m_frameInvDeltaTime;
    hkPadSpu<float> m_invNumSteps;
    hkPadSpu<float> m_invNumStepsTimesMicroSteps;
    hkPadSpu<float> m_maxConstraintViolationSqrd;
    hkPadSpu<float> m_rhsFactor;
    hkPadSpu<float> m_virtMassFactor;
    hkPadSpu<float> m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
    typedef void (*FnBeginConstraints)(const hkpConstraintQueryIn &, hkpConstraintQueryOut &, hkpSolverResults *, int);
    void set(const hkpSolverInfo &, const hkStepInfo &, hkpViolatedConstraintArray *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintQueryIn);
    hkpConstraintQueryIn(void (*beginConstraintsFunc)(const hkpConstraintQueryIn &, hkpConstraintQueryOut &, hkpSolverResults *, int)) : m_beginConstraints(beginConstraintsFunc) {}
    void beginConstraints(hkpConstraintQueryOut &out, hkpSolverResults *resultsOut, int numSolverResults) const {
        m_beginConstraints(*this, out, resultsOut, numSolverResults);
    }
    hkPadSpu<const hkpVelocityAccumulator *> m_bodyA;
    hkPadSpu<const hkpVelocityAccumulator *> m_bodyB;
    hkPadSpu<const hkTransformf *> m_transformA;
    hkPadSpu<const hkTransformf *> m_transformB;
    hkPadSpu<float> m_tau;
    hkPadSpu<float> m_damping;
    hkSimdFloat32 m_maxConstraintViolationSqrd;
    hkPadSpu<hkpConstraintInstance *> m_constraintInstance;
    hkPadSpu<hkpViolatedConstraintArray *> m_violatedConstraints;
    hkPadSpu<unsigned int> m_accumulatorAIndex;
    hkPadSpu<unsigned int> m_accumulatorBIndex;
    void (*m_beginConstraints)(const hkpConstraintQueryIn &, hkpConstraintQueryOut &, hkpSolverResults *, int);
};
