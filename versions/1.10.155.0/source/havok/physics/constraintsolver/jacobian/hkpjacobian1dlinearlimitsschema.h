#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dLinearLimitsSchema : public hkpJacobianSchemaInfo::LinearLimits1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dLinearLimitsSchema);
    void init1dLinearLimits(float, float);
    hkp1Lin2AngJacobian m_jac;
    float m_minRhs;
    float m_maxRhs;
    float m_padding[2];
};
