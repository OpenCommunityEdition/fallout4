#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
    static const hkClass &staticClass();
    float getFriction() const;
    void setFriction(float);
    float getRestitution() const { return static_cast<float>(m_restitution) * 0.0078125f; }
    void setRestitution(float);
    unsigned __int64 getUserData() const;
    void setUserData(unsigned __int64);
    unsigned int isPotential();
    void setMaxImpulsePerStep(hkUFloat8);
    float getMaxImpulsePerStep();
    void reset() {
        m_friction.m_value = 0;
        m_restitution = 0;
        m_maxImpulse.m_value = 0;
        m_flags = 1;
    }
protected:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContactPointMaterial);
public:
    static const hkInternalClassMember Members[];
protected:
    unsigned __int64 m_userData;
    hkUFloat8 m_friction;
    unsigned char m_restitution;
public:
    hkUFloat8 m_maxImpulse;
    unsigned char m_flags;
};
