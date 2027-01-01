#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpConstraintInstance;

struct hkpSolverInfo {
    enum DeactivationClass {
        DEACTIVATION_CLASS_INVALID,
        DEACTIVATION_CLASS_OFF,
        DEACTIVATION_CLASS_LOW,
        DEACTIVATION_CLASS_MEDIUM,
        DEACTIVATION_CLASS_HIGH,
        DEACTIVATION_CLASS_AGGRESSIVE,
        DEACTIVATION_CLASSES_END,
    };
    struct DeactivationInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DeactivationInfo);
        float m_linearVelocityThresholdInv;
        float m_angularVelocityThresholdInv;
        float m_slowObjectVelocityMultiplier;
        float m_relativeSleepVelocityThreshold;
        float m_maxDistSqrd[2];
        float m_maxRotSqrd[2];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolverInfo);
    void setTauAndDamping(float, float);
    void incrementDeactivationFlags();
    float m_padding;
    float m_tau;
    float m_damping;
    float m_frictionTau;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
    float m_contactRestingVelocity;
    DeactivationInfo m_deactivationInfo[6];
    float m_deltaTime;
    float m_invDeltaTime;
    int m_numSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_invNumSteps;
    hkBool m_forceCoherentConstraintOrderingInSolver;
    unsigned char m_deactivationNumInactiveFramesSelectFlag[2];
    unsigned char m_deactivationIntegrateCounter;
    float m_maxConstraintViolationSqrd;
};

struct hkp1dMotorSolverInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1dMotorSolverInfo);
    float m_maxImpulsePerSubstep;
    float m_minImpulsePerSubstep;
    float m_velocity;
    float m_tau;
    float m_damping;
};

struct hkp3dAngularMotorSolverInfo {
    enum MotorState {
        MOTOR_NOT_BROKEN,
        MOTOR_BROKEN_MAX_BREACHED,
        MOTOR_BROKEN_MIN_BREACHED = 3,
        MOTOR_DISABLED = 2,
    };
    enum Mask {
        ANGULAR_1ST = 3,
        ANGULAR_2ND = 12,
        ANGULAR_3RD = 48,
    };
    typedef unsigned char Status;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp3dAngularMotorSolverInfo);
    int getState(int) const;
    void setState(int, int);
    unsigned char m_broken;
    hkp1dMotorSolverInfo m_motorInfos[3];
};

struct hkpViolatedConstraintArray {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpViolatedConstraintArray);
    hkpViolatedConstraintArray();
    void reset();
    unsigned int m_nextFreeElement;
    hkpConstraintInstance *m_constraints[128];
};
