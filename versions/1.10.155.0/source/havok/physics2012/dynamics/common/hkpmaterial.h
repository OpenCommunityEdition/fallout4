#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpMaterial {
public:
    enum ResponseType {
        RESPONSE_INVALID,
        RESPONSE_SIMPLE_CONTACT,
        RESPONSE_REPORTING,
        RESPONSE_NONE,
        RESPONSE_MAX_ID,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMaterial);
    static const hkClass &staticClass();
    hkpMaterial(hkFinishLoadedObjectFlag) {}
    hkpMaterial() : m_friction(0.5f), m_restitution(0.4f) { m_rollingFrictionMultiplier.setZero(); }
    float getFriction() const { return m_friction; }
    float getRestitution() const { return m_restitution; }
    float getRollingFrictionMultiplier() const;
    void setFriction(float);
    void setRestitution(float);
    void setRollingFrictionMultiplier(float);
    static float getCombinedFriction(float, float);
    static float getCombinedRestitution(float, float);
    static float getCombinedRollingFrictionMultiplier(float, float);
    void setResponseType(ResponseType);
    ResponseType getResponseType() const;
    static const hkInternalClassMember Members[];
private:
    hkEnum<ResponseType, signed char> m_responseType;
    hkHalf m_rollingFrictionMultiplier;
    float m_friction;
    float m_restitution;
};
