#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float m_linearVelocityThresholdInv;  // 0x0
        float m_angularVelocityThresholdInv;  // 0x4
        float m_slowObjectVelocityMultiplier;  // 0x8
        float m_relativeSleepVelocityThreshold;  // 0xc
        float m_maxDistSqrd[2];  // 0x10
        float m_maxRotSqrd[2];  // 0x18
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setTauAndDamping(float, float);
    void incrementDeactivationFlags();
    float m_padding;  // 0x0
    float m_tau;  // 0x4
    float m_damping;  // 0x8
    float m_frictionTau;  // 0xc
    hkVector4f m_globalAccelerationPerSubStep;  // 0x10
    hkVector4f m_globalAccelerationPerStep;  // 0x20
    hkVector4f m_integrateVelocityFactor;  // 0x30
    hkVector4f m_invIntegrateVelocityFactor;  // 0x40
    float m_dampDivTau;  // 0x50
    float m_tauDivDamp;  // 0x54
    float m_dampDivFrictionTau;  // 0x58
    float m_frictionTauDivDamp;  // 0x5c
    float m_contactRestingVelocity;  // 0x60
    hkpSolverInfo::DeactivationInfo m_deactivationInfo[6];  // 0x64
    float m_deltaTime;  // 0x124
    float m_invDeltaTime;  // 0x128
    int m_numSteps;  // 0x12c
    int m_numMicroSteps;  // 0x130
    float m_invNumMicroSteps;  // 0x134
    float m_invNumSteps;  // 0x138
    hkBool m_forceCoherentConstraintOrderingInSolver;  // 0x13c
    unsigned char m_deactivationNumInactiveFramesSelectFlag[2];  // 0x13d
    unsigned char m_deactivationIntegrateCounter;  // 0x13f
    float m_maxConstraintViolationSqrd;  // 0x140
};

struct hkp1dMotorSolverInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    float m_maxImpulsePerSubstep;  // 0x0
    float m_minImpulsePerSubstep;  // 0x4
    float m_velocity;  // 0x8
    float m_tau;  // 0xc
    float m_damping;  // 0x10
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    int getState(int) const;
    void setState(int, int);
    unsigned char m_broken;  // 0x0
    hkp1dMotorSolverInfo m_motorInfos[3];  // 0x4
};

struct hkpViolatedConstraintArray {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpViolatedConstraintArray();
    void reset();
    unsigned int m_nextFreeElement;  // 0x0
    hkpConstraintInstance * m_constraints[128];  // 0x8
};
