#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCallbackConstraintMotor;
class hkpConstraintMotor;
class hkpConstraintMotorInput;
class hkpConstraintMotorOutput;
struct hkInternalClassMember;

class hkpCallbackConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    enum CallbackType {
        CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER,
        CALLBACK_MOTOR_TYPE_USER_0,
        CALLBACK_MOTOR_TYPE_USER_1,
        CALLBACK_MOTOR_TYPE_USER_2,
        CALLBACK_MOTOR_TYPE_USER_3,
    };
    typedef void (*CalcMotorDataCallbackFunc)(const hkpCallbackConstraintMotor &, const hkpConstraintMotorInput *, hkpConstraintMotorOutput *);
    HK_DECLARE_CLASS_ALLOCATOR(hkpCallbackConstraintMotor);
    static const hkClass &staticClass();
    hkpCallbackConstraintMotor(hkFinishLoadedObjectFlag flag) : hkpLimitedForceConstraintMotor(flag) {}
    hkpCallbackConstraintMotor(CallbackType, void (*)(const hkpCallbackConstraintMotor &, const hkpConstraintMotorInput *, hkpConstraintMotorOutput *));
    virtual hkpConstraintMotor *clone() const;
    static const hkInternalClassMember Members[];
    void (*m_callbackFunc)(const hkpCallbackConstraintMotor &, const hkpConstraintMotorInput *, hkpConstraintMotorOutput *);
    hkEnum<CallbackType, unsigned int> m_callbackType;
    unsigned __int64 m_userData0;
    unsigned __int64 m_userData1;
    unsigned __int64 m_userData2;
};
