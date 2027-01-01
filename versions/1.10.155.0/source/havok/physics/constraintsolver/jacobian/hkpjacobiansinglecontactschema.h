#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobianSingleContactSchema : public hkpJacobianSchemaInfo::SingleContact {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianSingleContactSchema);
    void initSingleContact(const hkp1Lin2AngJacobian &, int);
    hkp1Lin2AngJacobian m_jac;
};
