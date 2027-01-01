#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintMotor;
struct hkInternalClassMember;

class hkpVelocityConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpVelocityConstraintMotor(hkFinishLoadedObjectFlag);
    hkpVelocityConstraintMotor(float, float);
    hkpVelocityConstraintMotor();
    virtual hkpConstraintMotor * clone() const;
    static const hkInternalClassMember Members[0];
    float m_tau;  // 0x20
    float m_velocityTarget;  // 0x24
    hkBool m_useVelocityTargetFromConstraintTargets;  // 0x28
};
