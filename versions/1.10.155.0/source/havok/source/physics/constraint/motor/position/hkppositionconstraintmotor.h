#pragma once
#include "havok/source/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintMotor;
struct hkInternalClassMember;

class hkpPositionConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpPositionConstraintMotor(hkFinishLoadedObjectFlag);
    hkpPositionConstraintMotor(float);
    virtual hkpConstraintMotor * clone() const;
    static const hkInternalClassMember Members[0];
    float m_tau;  // 0x20
    float m_damping;  // 0x24
    float m_proportionalRecoveryVelocity;  // 0x28
    float m_constantRecoveryVelocity;  // 0x2c
};
