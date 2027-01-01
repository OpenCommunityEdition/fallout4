#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

class hkpConstraintQueryStepInfo;

class hkp1dBilateralConstraintStatus {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<float> m_effMass;  // 0x0
};

class hkp1dConstraintMotorInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<float> m_targetPosition;  // 0x0
    hkPadSpu<float> m_targetVelocity;  // 0x4
    hkPadSpu<float> m_maxForce;  // 0x8
    hkPadSpu<float> m_minForce;  // 0xc
    hkPadSpu<float> m_tau;  // 0x10
    hkPadSpu<float> m_damping;  // 0x14
};

class hkpConstraintMotorInput : public hkp1dBilateralConstraintStatus {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<const hkpConstraintQueryStepInfo *> m_stepInfo;  // 0x8
    hkpSolverResults m_lastResults;  // 0x10
    hkPadSpu<float> m_deltaTarget;  // 0x18
    hkPadSpu<float> m_positionError;  // 0x1c
};

class hkpConstraintMotorOutput : public hkp1dConstraintMotorInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
