#pragma once
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpVehicleFrictionAxisTmp {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkp1Lin2AngJacobian m_forwardJac;  // 0x0
    hkp1Lin2AngJacobian m_sideJac;  // 0x30
    float m_forward_vel;  // 0x60
    float m_forwardSlipVel;  // 0x64
    float m_sideSlipVel;  // 0x68
    float m_wheel_down_force;  // 0x6c
    float m_sideVirtMass;  // 0x70
    float m_invSideVirtMass;  // 0x74
    float m_wheelForwardVirtMass;  // 0x78
    float m_invWheelForwardVirtMass;  // 0x7c
    float m_forwardImpulse;  // 0x80
    float m_sideImpulse;  // 0x84
    float m_maxForwardImpulse;  // 0x88
    float m_maxSideImpulse;  // 0x8c
    float m_invMaxForwardImpulse;  // 0x90
    float m_invMaxSideImpulse;  // 0x94
    float m_restForwardSlipImpulse;  // 0x98
};
