#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobian1dPulleySchema : public hkpJacobianSchemaInfo::Pulley1D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobian1dPulleySchema);
    void init1dPulleySchema();
    hkp2Lin2AngJacobian m_jac;
};
