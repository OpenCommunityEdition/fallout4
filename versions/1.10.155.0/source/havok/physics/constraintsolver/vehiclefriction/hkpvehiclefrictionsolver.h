#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"

class hkpVelocityAccumulator;

struct hkpVehicleFrictionSolverAxleParams {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpVehicleFrictionSolverAxleParams);
    void initialize();
    hkVector4f m_contactPointWs;
    hkVector4f m_constraintNormalWs;
    hkVector4f m_forwardDirWs;
    hkpVelocityAccumulator *m_groundObject;
    hkpVelocityAccumulator *m_groundObjectAtLastIntegration;
    float m_frictionCoefficient;
    float m_viscosityFrictionCoefficient;
    float m_maxFrictionCoefficient;
    float m_wheelDownForce;
    float m_forwardForce;
    float m_slipVelocityFactor;
    unsigned char m_wheelFixed;
};

struct hkpVehicleFrictionSolverParams {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpVehicleFrictionSolverParams);
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];
    float m_maxVelocityForPositionalFriction;
    hkpVelocityAccumulator m_chassis;
    hkpVelocityAccumulator m_chassisAtLastIntegration;
};
