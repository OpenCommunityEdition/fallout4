#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

struct hknpSolverInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSolverInfo();
    void setTauAndDamping(float, float);
    void setStepInfo(const hkVector4f &, float, float, int, int);
    void setMaxTimDistance(float);
    hkSimdFloat32 getRhsFactorInv() const;
    float m_tau;  // 0x0
    float m_frictionTau;  // 0x4
    hkSimdFloat32 m_damping;  // 0x10
    hkSimdFloat32 m_deltaTime;  // 0x20
    hkSimdFloat32 m_invDeltaTime;  // 0x30
    hkSimdFloat32 m_subStepDeltaTime;  // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;  // 0x50
    hkSimdFloat32 m_distanceToLinearTim;  // 0x60
    hkSimdFloat32 m_linearTimToDistance;  // 0x70
    hkSimdFloat32 m_collisionTolerance;  // 0x80
    hkSimdFloat32 m_unitScale;  // 0x90
    hkSimdFloat32 m_collisionAccuracy;  // 0xa0
    float m_maxApproachSpeedForHighQualitySolver;  // 0xb0
    int m_numSteps;  // 0xb4
    float m_invNumSteps;  // 0xb8
    int m_numMicroSteps;  // 0xbc
    float m_invNumMicroSteps;  // 0xc0
    float m_nominalGravityLength;  // 0xc4
    float m_expectedDeltaTime;  // 0xc8
    unsigned int m_stepSolveCount;  // 0xcc
    hkVector4f m_globalAccelerationPerSubStep;  // 0xd0
    hkVector4f m_globalAccelerationPerStep;  // 0xe0
    hkVector4f m_integrateVelocityFactor;  // 0xf0
    hkVector4f m_invIntegrateVelocityFactor;  // 0x100
    hkSimdFloat32 m_rhsFactor;  // 0x110
    hkSimdFloat32 m_frictionRhsFactor;  // 0x120
    float m_dampDivTau;  // 0x130
    float m_tauDivDamp;  // 0x134
    float m_dampDivFrictionTau;  // 0x138
    float m_frictionTauDivDamp;  // 0x13c
};
