#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintMotor;
struct hkInternalClassMember;

class hkpConstraintMotor : public hkReferencedObject {
public:
    enum MotorType {
        TYPE_INVALID,
        TYPE_POSITION,
        TYPE_VELOCITY,
        TYPE_SPRING_DAMPER,
        TYPE_CALLBACK,
        TYPE_MAX,
    };
    virtual hkpConstraintMotor *clone() const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintMotor);
    static const hkClass &staticClass();
    hkpConstraintMotor(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkpConstraintMotor();
    MotorType getType() const { return m_type; }
    static const hkInternalClassMember Members[];
    hkEnum<MotorType, signed char> m_type;
};

class hkpMaxSizeConstraintMotor : public hkpConstraintMotor {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMaxSizeConstraintMotor);
    hkpMaxSizeConstraintMotor();
    virtual hkpConstraintMotor *clone() const;
    unsigned int m_dummy[17];
};
