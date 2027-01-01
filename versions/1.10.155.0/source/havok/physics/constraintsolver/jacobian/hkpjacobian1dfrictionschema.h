#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dFrictionSchema : public hkpJacobianSchemaInfo::Friction1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dFrictionSchema);
    void init1dFriction(float maxImpulse);
    hkp1Lin2AngJacobian m_jac;
    float m_maxImpulse;
    float m_padding[3];
};
