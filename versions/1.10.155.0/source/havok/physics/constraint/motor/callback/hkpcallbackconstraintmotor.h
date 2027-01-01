#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpCallbackConstraintMotor(hkFinishLoadedObjectFlag);
    hkpCallbackConstraintMotor(hkpCallbackConstraintMotor::CallbackType, void (*)(const hkpCallbackConstraintMotor &, const hkpConstraintMotorInput *, hkpConstraintMotorOutput *));
    virtual hkpConstraintMotor * clone() const;
    static const hkInternalClassMember Members[0];
    void (*m_callbackFunc)(const hkpCallbackConstraintMotor &, const hkpConstraintMotorInput *, hkpConstraintMotorOutput *);  // 0x20
    hkEnum<hkpCallbackConstraintMotor::CallbackType, unsigned int> m_callbackType;  // 0x28
    unsigned __int64 m_userData0;  // 0x30
    unsigned __int64 m_userData1;  // 0x38
    unsigned __int64 m_userData2;  // 0x40
};
