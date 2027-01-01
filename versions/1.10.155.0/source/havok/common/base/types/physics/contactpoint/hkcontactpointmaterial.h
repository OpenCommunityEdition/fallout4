#pragma once
#include "havok/common/base/types/hkufloat8.h"

class hkClass;
struct hkInternalClassMember;

class hkContactPointMaterial {
public:
    enum FlagEnum {
        CONTACT_IS_NEW = 1,
        CONTACT_USES_SOLVER_PATH2,
        CONTACT_BREAKOFF_OBJECT_ID_SMALLER = 4,
        CONTACT_IS_DISABLED = 8,
    };
    static const hkClass & staticClass();
    float getFriction() const;
    void setFriction(float);
    float getRestitution() const;
    void setRestitution(float);
    unsigned __int64 getUserData() const;
    void setUserData(unsigned __int64);
    unsigned int isPotential();
    void setMaxImpulsePerStep(hkUFloat8);
    float getMaxImpulsePerStep();
    void reset();
protected:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
public:
    static const hkInternalClassMember Members[0];
protected:
    unsigned __int64 m_userData;  // 0x0
    hkUFloat8 m_friction;  // 0x8
    unsigned char m_restitution;  // 0x9
public:
    hkUFloat8 m_maxImpulse;  // 0xa
    unsigned char m_flags;  // 0xb
};
