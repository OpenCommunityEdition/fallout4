#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintData;
struct hkInternalClassMember;

class hknpConstraintCinfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpConstraintCinfo);
    static const hkClass &staticClass();
    hknpConstraintCinfo(hkFinishLoadedObjectFlag flag) : m_constraintData(flag), m_bodyA(flag), m_bodyB(flag) {}
    hknpConstraintCinfo();
    static const hkInternalClassMember Members[];
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;
};
