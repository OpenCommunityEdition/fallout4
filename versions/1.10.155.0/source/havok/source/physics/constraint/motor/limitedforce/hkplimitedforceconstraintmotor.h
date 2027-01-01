#pragma once
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLimitedForceConstraintMotor(hkFinishLoadedObjectFlag);
    hkpLimitedForceConstraintMotor();
    void setMaxForce(float);
    void setMinMaxForces(float, float);
    static const hkInternalClassMember Members[0];
    float m_minForce;  // 0x18
    float m_maxForce;  // 0x1c
};
