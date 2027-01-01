#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkStepInfo;
class hkTransformf;
class hkpConstraintInstance;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpSolverResults;
class hkpVelocityAccumulator;
struct hkpSolverInfo;
struct hkpViolatedConstraintArray;

class hkpConstraintQueryStepInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<float> m_subStepDeltaTime;  // 0x0
    hkPadSpu<float> m_microStepDeltaTime;  // 0x4
    hkPadSpu<float> m_subStepInvDeltaTime;  // 0x8
    hkPadSpu<float> m_frameDeltaTime;  // 0xc
    hkPadSpu<float> m_frameInvDeltaTime;  // 0x10
    hkPadSpu<float> m_invNumSteps;  // 0x14
    hkPadSpu<float> m_invNumStepsTimesMicroSteps;  // 0x18
    hkPadSpu<float> m_maxConstraintViolationSqrd;  // 0x1c
    hkPadSpu<float> m_rhsFactor;  // 0x20
    hkPadSpu<float> m_virtMassFactor;  // 0x24
    hkPadSpu<float> m_frictionRhsFactor;  // 0x28
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
    typedef void (*FnBeginConstraints)(const hkpConstraintQueryIn &, hkpConstraintQueryOut &, hkpSolverResults *, int);
    void set(const hkpSolverInfo &, const hkStepInfo &, hkpViolatedConstraintArray *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpConstraintQueryIn(void (*beginConstraintsFunc)(const hkpConstraintQueryIn &, hkpConstraintQueryOut &, hkpSolverResults *, int));
    void beginConstraints(hkpConstraintQueryOut &, hkpSolverResults *, int) const;
    hkPadSpu<const hkpVelocityAccumulator *> m_bodyA;  // 0x30
    hkPadSpu<const hkpVelocityAccumulator *> m_bodyB;  // 0x38
    hkPadSpu<const hkTransformf *> m_transformA;  // 0x40
    hkPadSpu<const hkTransformf *> m_transformB;  // 0x48
    hkPadSpu<float> m_tau;  // 0x50
    hkPadSpu<float> m_damping;  // 0x54
    hkSimdFloat32 m_maxConstraintViolationSqrd;  // 0x60
    hkPadSpu<hkpConstraintInstance *> m_constraintInstance;  // 0x70
    hkPadSpu<hkpViolatedConstraintArray *> m_violatedConstraints;  // 0x78
    hkPadSpu<unsigned int> m_accumulatorAIndex;  // 0x80
    hkPadSpu<unsigned int> m_accumulatorBIndex;  // 0x84
    void (*m_beginConstraints)(const hkpConstraintQueryIn &, hkpConstraintQueryOut &, hkpSolverResults *, int);  // 0x88
};
