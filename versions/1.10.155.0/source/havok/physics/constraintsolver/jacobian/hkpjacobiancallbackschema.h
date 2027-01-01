#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"

class hkpJacobianSetMassSchema : public hkpJacobianSchemaInfo::SetMass {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianSetMassSchema);
    void initSetMass(const hkVector4f &invMass0, const hkVector4f &invMass1) {
        m_invMass0 = invMass0;
        m_invMass1 = invMass1;
        hkpJacobianSchema::setTypeAccurate(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_SET_MASS);
    }
    hkVector4f m_invMass0;
    hkVector4f m_invMass1;
};

class hkpJacobianAddVelocitySchema : public hkpJacobianSchemaInfo::AddVelocity {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianAddVelocitySchema);
    void initAddVelocity(const hkVector4f &deltaVel, int bodyIndex) {
        m_deltaVel = deltaVel;
        m_bodyIndex = bodyIndex;
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_ADD_VELOCITY);
    }
    hkVector4f m_deltaVel;
    int m_bodyIndex;
    int m_padding[3];
};

class hkpJacobianSetCenterOfMassSchema : public hkpJacobianSchemaInfo::SetCenterOfMass {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianSetCenterOfMassSchema);
    void initAddAngularVelocity(const hkMatrix3f &angToLinVelA, const hkMatrix3f &angToLinVelB) {
        m_angToLinVelA = angToLinVelA;
        m_angToLinVelB = angToLinVelB;
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_SET_CENTER_OF_MASS);
    }
    hkMatrix3f m_angToLinVelA;
    hkMatrix3f m_angToLinVelB;
};
