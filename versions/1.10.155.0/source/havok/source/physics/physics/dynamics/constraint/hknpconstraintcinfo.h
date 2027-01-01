#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintData;
struct hkInternalClassMember;

class hknpConstraintCinfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpConstraintCinfo(hkFinishLoadedObjectFlag);
    hknpConstraintCinfo();
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkpConstraintData> m_constraintData;  // 0x0
    hknpBodyId m_bodyA;  // 0x8
    hknpBodyId m_bodyB;  // 0xc
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;  // 0x10
};
