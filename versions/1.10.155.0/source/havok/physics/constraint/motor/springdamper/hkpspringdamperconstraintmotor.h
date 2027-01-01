#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintMotor;
struct hkInternalClassMember;

class hkpSpringDamperConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpSpringDamperConstraintMotor);
    static const hkClass &staticClass();
    hkpSpringDamperConstraintMotor(hkFinishLoadedObjectFlag flag) : hkpLimitedForceConstraintMotor(flag) {}
    hkpSpringDamperConstraintMotor(float, float, float);
    hkpSpringDamperConstraintMotor();
    virtual hkpConstraintMotor *clone() const;
    static const hkInternalClassMember Members[];
    float m_springConstant;
    float m_springDamping;
};
