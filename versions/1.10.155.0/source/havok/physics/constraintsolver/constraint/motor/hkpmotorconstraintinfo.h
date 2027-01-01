#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkpConstraintQueryStepInfo;

class hkp1dBilateralConstraintStatus {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dBilateralConstraintStatus);
    hkPadSpu<float> m_effMass;
};

class hkp1dConstraintMotorInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dConstraintMotorInfo);
    hkPadSpu<float> m_targetPosition;
    hkPadSpu<float> m_targetVelocity;
    hkPadSpu<float> m_maxForce;
    hkPadSpu<float> m_minForce;
    hkPadSpu<float> m_tau;
    hkPadSpu<float> m_damping;
};

class hkpConstraintMotorInput : public hkp1dBilateralConstraintStatus {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintMotorInput);
    hkPadSpu<const hkpConstraintQueryStepInfo *> m_stepInfo;
    hkpSolverResults m_lastResults;
    hkPadSpu<float> m_deltaTarget;
    hkPadSpu<float> m_positionError;
};

class hkpConstraintMotorOutput : public hkp1dConstraintMotorInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintMotorOutput);
};
