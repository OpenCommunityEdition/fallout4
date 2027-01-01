#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintMotor;
struct hkInternalClassMember;

class hkpVelocityConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpVelocityConstraintMotor);
    static const hkClass &staticClass();
    hkpVelocityConstraintMotor(hkFinishLoadedObjectFlag flag) : hkpLimitedForceConstraintMotor(flag) {}
    hkpVelocityConstraintMotor(float, float);
    hkpVelocityConstraintMotor();
    virtual hkpConstraintMotor *clone() const;
    static const hkInternalClassMember Members[];
    float m_tau;
    float m_velocityTarget;
    hkBool m_useVelocityTargetFromConstraintTargets;
};
