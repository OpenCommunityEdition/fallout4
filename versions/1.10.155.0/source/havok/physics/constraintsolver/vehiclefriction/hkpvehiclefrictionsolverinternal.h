#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpVehicleFrictionAxisTmp {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpVehicleFrictionAxisTmp);
    hkp1Lin2AngJacobian m_forwardJac;
    hkp1Lin2AngJacobian m_sideJac;
    float m_forward_vel;
    float m_forwardSlipVel;
    float m_sideSlipVel;
    float m_wheel_down_force;
    float m_sideVirtMass;
    float m_invSideVirtMass;
    float m_wheelForwardVirtMass;
    float m_invWheelForwardVirtMass;
    float m_forwardImpulse;
    float m_sideImpulse;
    float m_maxForwardImpulse;
    float m_maxSideImpulse;
    float m_invMaxForwardImpulse;
    float m_invMaxSideImpulse;
    float m_restForwardSlipImpulse;
};
