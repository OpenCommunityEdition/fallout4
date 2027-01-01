#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
    virtual hkpConstraintMotor * clone() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpConstraintMotor(hkFinishLoadedObjectFlag);
    hkpConstraintMotor();
    hkpConstraintMotor::MotorType getType() const;
    static const hkInternalClassMember Members[0];
    hkEnum<hkpConstraintMotor::MotorType, signed char> m_type;  // 0x10
};

class hkpMaxSizeConstraintMotor : public hkpConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpMaxSizeConstraintMotor();
    virtual hkpConstraintMotor * clone() const;
    unsigned int m_dummy[17];  // 0x18
};
