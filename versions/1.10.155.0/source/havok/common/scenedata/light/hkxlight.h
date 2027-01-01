#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkxLight : public hkReferencedObject {
public:
    enum LightType {
        POINT_LIGHT,
        DIRECTIONAL_LIGHT,
        SPOT_LIGHT,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxLight);
    static const hkClass &staticClass();
    hkxLight(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkxLight();
    static const hkInternalClassMember Members[];
    hkEnum<LightType, signed char> m_type;
    hkVector4f m_position;
    hkVector4f m_direction;
    unsigned int m_color;
    float m_angle;
    float m_range;
    float m_fadeStart;
    float m_fadeEnd;
    short m_decayRate;
    float m_intensity;
    hkBool m_shadowCaster;
};
