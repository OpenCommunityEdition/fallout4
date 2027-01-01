#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

class hkpJacobianPairContactSchema : public hkpJacobianSchemaInfo::PairContact {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianPairContactSchema);
    void initPairContact(const hkpJacDouble2Bil &, float, int);
    hkpJacDouble2Bil m_jac;
    float m_invJac01;
    float m_padding[3];
};
