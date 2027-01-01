#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dAngularLimitsSchema : public hkpJacobianSchemaInfo::AngularLimits1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dAngularLimitsSchema);
    void init1dAngularLimits(float minRhs, float maxRhs, float tau);
    hkp2AngJacobian m_jac;
    float m_minRhs;
    float m_maxRhs;
    float m_tau;
    float m_padding;
};
