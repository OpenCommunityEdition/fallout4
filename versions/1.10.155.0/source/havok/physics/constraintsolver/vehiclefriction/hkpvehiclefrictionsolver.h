#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"

class hkpVelocityAccumulator;

struct hkpVehicleFrictionSolverAxleParams {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initialize();
    hkVector4f m_contactPointWs;  // 0x0
    hkVector4f m_constraintNormalWs;  // 0x10
    hkVector4f m_forwardDirWs;  // 0x20
    hkpVelocityAccumulator * m_groundObject;  // 0x30
    hkpVelocityAccumulator * m_groundObjectAtLastIntegration;  // 0x38
    float m_frictionCoefficient;  // 0x40
    float m_viscosityFrictionCoefficient;  // 0x44
    float m_maxFrictionCoefficient;  // 0x48
    float m_wheelDownForce;  // 0x4c
    float m_forwardForce;  // 0x50
    float m_slipVelocityFactor;  // 0x54
    unsigned char m_wheelFixed;  // 0x58
};

struct hkpVehicleFrictionSolverParams {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];  // 0x0
    float m_maxVelocityForPositionalFriction;  // 0xc0
    hkpVelocityAccumulator m_chassis;  // 0xd0
    hkpVelocityAccumulator m_chassisAtLastIntegration;  // 0x150
};
