#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintMotor;
struct hkInternalClassMember;

class hkpPositionConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpPositionConstraintMotor);
    static const hkClass &staticClass();
    hkpPositionConstraintMotor(hkFinishLoadedObjectFlag flag) : hkpLimitedForceConstraintMotor(flag) {}
    hkpPositionConstraintMotor(float);
    virtual hkpConstraintMotor *clone() const;
    static const hkInternalClassMember Members[];
    float m_tau;
    float m_damping;
    float m_proportionalRecoveryVelocity;
    float m_constantRecoveryVelocity;
};
