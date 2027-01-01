#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/motor/hkpconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpLimitedForceConstraintMotor);
    static const hkClass &staticClass();
    hkpLimitedForceConstraintMotor(hkFinishLoadedObjectFlag flag) : hkpConstraintMotor(flag) {}
    hkpLimitedForceConstraintMotor();
    void setMaxForce(float maxForce) {
        m_minForce = -maxForce;
        m_maxForce = maxForce;
    }
    void setMinMaxForces(float, float);
    static const hkInternalClassMember Members[];
    float m_minForce;
    float m_maxForce;
};
