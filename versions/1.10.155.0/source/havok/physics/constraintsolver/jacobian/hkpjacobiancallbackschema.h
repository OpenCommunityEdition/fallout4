#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobianSetMassSchema : public hkpJacobianSchemaInfo::SetMass {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianSetMassSchema);
    void initSetMass(const hkVector4f &, const hkVector4f &);
    hkVector4f m_invMass0;
    hkVector4f m_invMass1;
};

class hkpJacobianAddVelocitySchema : public hkpJacobianSchemaInfo::AddVelocity {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianAddVelocitySchema);
    void initAddVelocity(const hkVector4f &, int);
    hkVector4f m_deltaVel;
    int m_bodyIndex;
    int m_padding[3];
};

class hkpJacobianSetCenterOfMassSchema : public hkpJacobianSchemaInfo::SetCenterOfMass {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianSetCenterOfMassSchema);
    void initAddAngularVelocity(const hkMatrix3f &, const hkMatrix3f &);
    hkMatrix3f m_angToLinVelA;
    hkMatrix3f m_angToLinVelB;
};
