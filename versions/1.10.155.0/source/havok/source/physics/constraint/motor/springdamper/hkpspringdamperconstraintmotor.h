#pragma once
#include "havok/source/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintMotor;
struct hkInternalClassMember;

class hkpSpringDamperConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpSpringDamperConstraintMotor(hkFinishLoadedObjectFlag);
    hkpSpringDamperConstraintMotor(float, float, float);
    hkpSpringDamperConstraintMotor();
    virtual hkpConstraintMotor * clone() const;
    static const hkInternalClassMember Members[0];
    float m_springConstant;  // 0x20
    float m_springDamping;  // 0x24
};
